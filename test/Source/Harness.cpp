#include "Harness.h"

static constexpr int nameCell { 0 };
static constexpr int fixtureCell { 1 };
static constexpr int commandCell { 2 };
static constexpr int stdinCell { 3 };
static constexpr int exitCell { 4 };

static jam::String getStubFileName (std::string_view name)
{
#if JAM_WINDOWS
    return jam::String { name } + ".cmd";
#else
    return jam::String { name };
#endif
}

static jam::String getStubBody (std::string_view name, bool isCast)
{
#if JAM_WINDOWS
    const jam::String finalLine { isCast ? "\"%CAST_TEST_BINARY%\" %*\r\n" : "exit /b 0\r\n" };
    return jam::String { "@echo off\r\necho " } + name + " %* >> \"%CAST_TEST_LOG%\"\r\n" + finalLine;
#else
    const jam::String finalLine { isCast ? "exec \"$CAST_TEST_BINARY\" \"$@\"\n" : "exit 0\n" };
    return jam::String { "#!/bin/sh\necho \"" } + name + " $*\" >> \"$CAST_TEST_LOG\"\n" + finalLine;
#endif
}

static void setStub (const jam::File& binDirectory, std::string_view name, bool isCast)
{
    const auto stubFile { binDirectory.getChildFile (getStubFileName (name)) };
    const auto writeResult { stubFile.replaceWithText (getStubBody (name, isCast)) };
    EXPECT (writeResult.wasOk());
#if !JAM_WINDOWS
    std::filesystem::permissions (stubFile.getFullPathName().c_str(), std::filesystem::perms::owner_all | std::filesystem::perms::group_read | std::filesystem::perms::group_exec | std::filesystem::perms::others_read | std::filesystem::perms::others_exec);
#endif
}

static bool isInteger (std::string_view text)
{
    const size_t digitBegin { (not text.empty() and text.front() == '-') ? size_t { 1 } : size_t { 0 } };
    bool isDigits { text.size() > digitBegin };

    for (size_t index { digitBegin }; index < text.size(); ++index)
        isDigits = isDigits and text.at (index) >= '0' and text.at (index) <= '9';
    return isDigits;
}

static jam::Strings getCells (std::string_view row)
{
    jam::Strings cells;
    size_t cellBegin { row.find ('|') + 1 };
    size_t cellEnd { row.find ('|', cellBegin) };

    while (cellEnd != std::string_view::npos)
    {
        cells.add (jam::String { row.substr (cellBegin, cellEnd - cellBegin) }.trim());
        cellBegin = cellEnd + 1;
        cellEnd = row.find ('|', cellBegin);
    }

    return cells;
}

static jam::MemoryBlock getBlock (std::string_view text)
{
    return { text.data(), text.size() };
}

static jam::Span<const uint8_t> getBytes (const jam::MemoryBlock& block)
{
    return { static_cast<const uint8_t*> (block.getData()), block.getSize() };
}

static jam::String replaceRoot (std::string_view text, const jam::File& directory, std::string_view token)
{
    const jam::String rawPath { directory.getFullPathName() };
    const jam::String canonicalPath { std::filesystem::canonical (rawPath.c_str()).c_str() };
    return jam::String { text }.replace (rawPath, token).replace (canonicalPath, token);
}

Harness::Harness (const jam::File& castBinaryFile, const jam::File& testDirectoryFile, bool isRecordMode)
    : castBinary (castBinaryFile)
    , testDirectory (testDirectoryFile)
    , recordMode (isRecordMode)
    , sessionDirectory (jam::File::getOrCreateDirectory (jam::File::getTempDirectory(), jam::String ("cast-test-") + jam::String (jam::UUID {}.value)))
{
}

int Harness::run ()
{
    setStubs();
    jam::File::getOrCreateDirectory (sessionDirectory, "home");
    jam::File::getOrCreateDirectory (sessionDirectory, "log");

    const auto caseLines { jam::Strings::fromLines (testDirectory.getChildFile ("cases.md").loadFileAsString()) };
    int passedCount { 0 };
    int totalCount { 0 };

    for (int index { 0 }; index < caseLines.size(); ++index)
    {
        const auto cells { getCells (caseLines.getView (index)) };

        if (cells.size() > exitCell and isInteger (cells.getView (exitCell)))
        {
            ++totalCount;
            passedCount += runCase (cells) ? 1 : 0;
        }
    }

    printf ("%d of %d passed\n", passedCount, totalCount);
    sessionDirectory.deleteRecursively();
    return passedCount == totalCount ? 0 : 1;
}

void Harness::setStubs () const
{
    static constexpr std::string_view stubNames[] { "cmake", "ninja", "doxygen", "gh", "sh", "bash", "python3" };
    const auto binDirectory { jam::File::getOrCreateDirectory (sessionDirectory, "bin") };

    for (const auto stubName : stubNames)
        setStub (binDirectory, stubName, false);

    setStub (binDirectory, "cast", true);
}

bool Harness::runCase (const jam::Strings& cells) const
{
    const auto caseName { cells.at (nameCell) };
    const auto workRoot { jam::File::getOrCreateDirectory (sessionDirectory, caseName) };
    setWorkRoot (workRoot, cells.getView (fixtureCell));

    TreeSnapshot before;
    before.capture (workRoot);
    sessionDirectory.getChildFile ("log").getChildFile ("toolchain.log").deleteFile();

    const auto stdinBlock { getStdin (cells.getView (stdinCell)) };
    ProcessRunner runner;
    runner.run (getArguments (cells), workRoot, getBytes (stdinBlock), getEnvironment());

    TreeSnapshot after;
    after.capture (workRoot);
    const Entries observed { getObserved (runner, before, after, workRoot) };

    const int expectedExit { jam::String { cells.getView (exitCell) }.getIntValue() };
    const bool isExitMatching { runner.getExitCode() == expectedExit or (recordMode and expectedExit < 0) };
    const auto caseBaseline { testDirectory.getChildFile ("baseline").getChildFile (caseName) };

    if (recordMode)
        setBaseline (caseBaseline, observed);

    if (not isExitMatching)
        printf ("%s: exit %d, expected %d\n", caseName.c_str(), runner.getExitCode(), expectedExit);

    workRoot.deleteRecursively();
    return isExitMatching and (recordMode or isSameEntries (observed, getBaseline (caseBaseline, ""), caseName));
}

void Harness::setWorkRoot (const jam::File& workRoot, std::string_view fixture) const
{
    const bool isLive { jam::String { fixture }.compare ("live") == 0 };

    if (not fixture.empty())
        TreeSnapshot::cloneTree (isLive ? getOrCreateLiveStage() : testDirectory.getChildFile ("fixtures").getChildFile (fixture), workRoot);
}

jam::Strings Harness::getArguments (const jam::Strings& cells) const
{
    auto arguments (jam::Strings::fromTokens (cells.getView (commandCell), false));
    arguments.insert (0, castBinary.getFullPathName());
    return arguments;
}

jam::Array<std::pair<jam::String, jam::String>> Harness::getEnvironment () const
{
    jam::Array<std::pair<jam::String, jam::String>> environment;
    environment.add (std::pair<jam::String, jam::String> { "PATH", sessionDirectory.getChildFile ("bin").getFullPathName() + ":/usr/bin:/bin" });
    environment.add (std::pair<jam::String, jam::String> { "CAST_TEST_LOG", sessionDirectory.getChildFile ("log").getFullPathName() + "/toolchain.log" });
    environment.add (std::pair<jam::String, jam::String> { "CAST_TEST_BINARY", castBinary.getFullPathName() });
    environment.add (std::pair<jam::String, jam::String> { "HOME", sessionDirectory.getChildFile ("home").getFullPathName() });
    return environment;
}

jam::File Harness::getOrCreateLiveStage () const
{
    const auto liveStage { sessionDirectory.getChildFile ("live-stage") };

    if (not liveStage.isDirectory())
        TreeSnapshot::stageLiveSnapshot (testDirectory.getParentDirectory().getParentDirectory().getParentDirectory(), liveStage);

    return liveStage;
}

jam::MemoryBlock Harness::getStdin (std::string_view stdinName) const
{
    return stdinName.empty() ? jam::MemoryBlock {} : testDirectory.getChildFile ("stdin").getChildFile (stdinName).loadFileAsData();
}

Harness::Entries Harness::getObserved (const ProcessRunner& runner, const TreeSnapshot& before, const TreeSnapshot& after, const jam::File& workRoot) const
{
    Entries observed;
    observed.set (jam::String { "exit" }, getBlock (jam::String { runner.getExitCode() } + "\n"));
    observed.set (jam::String { "stdout" }, getBlock (getNormalizedText (runner.getStdout().getView(), workRoot)));
    observed.set (jam::String { "stderr" }, getBlock (getNormalizedText (runner.getStderr().getView(), workRoot)));
    observed.set (jam::String { "toolchain" }, getBlock (getNormalizedText (sessionDirectory.getChildFile ("log").getChildFile ("toolchain.log").loadFileAsData().getView(), workRoot)));

    const jam::Strings changes { before.getChangedFiles (after) };
    jam::String changesText;

    for (int index { 0 }; index < changes.size(); ++index)
    {
        const auto relativePath { changes.at (index) };
        const auto changeKind { before.getChangeKind (after, relativePath) };
        const auto file { workRoot.getChildFile (relativePath) };
        changesText += changeKind + " " + relativePath + "\n";

        if (changeKind.compare ("D") != 0)
        {
            const bool isArchive { file.getFileName().endsWith (".zip") or file.getFileName().endsWith (".dmg") };
            observed.set (jam::String { "files/" } + relativePath, isArchive ? TreeSnapshot::getArchiveDigest (file) : file.loadFileAsData());
        }
    }

    observed.set (jam::String { "changes" }, getBlock (changesText));
    return observed;
}

jam::String Harness::getNormalizedText (std::string_view text, const jam::File& workRoot) const
{
    const jam::String withRoot { replaceRoot (text, workRoot, "<root>") };
    const jam::String withBin { replaceRoot (withRoot, sessionDirectory.getChildFile ("bin"), "<bin>") };
    const jam::String withLog { replaceRoot (withBin, sessionDirectory.getChildFile ("log"), "<log>") };
    return replaceRoot (withLog, sessionDirectory.getChildFile ("home"), "<home>");
}

Harness::Entries Harness::getBaseline (const jam::File& directory, const jam::String& prefix) const
{
    Entries baseline;

    for (const auto& entry : jam::RangedDirectoryIterator (directory))
    {
        const jam::String entryName { entry.getName() };
        const jam::String entryKey { prefix + entryName };
        const auto entryFile { directory.getChildFile (entryName) };

        if (entry.isDirectory())
        {
            for (const auto& [childKey, childBlock] : getBaseline (entryFile, entryKey + "/"))
                baseline.set (childKey, childBlock);
        }
        else
        {
            baseline.set (entryKey, entryFile.loadFileAsData());
        }
    }

    return baseline;
}

bool Harness::isEntrySame (const Entries& baseline, const jam::String& entryKey, const jam::MemoryBlock& entryBlock)
{
    const auto found { baseline.find (entryKey) };

    if (found == baseline.end())
        return false;
    const auto& [baselineKey, baselineBlock] = *found;
    return baselineBlock.matches (entryBlock.getData(), entryBlock.getSize());
}

bool Harness::isSameEntries (const Entries& observed, const Entries& baseline, const jam::String& caseName) const
{
    bool isSame { observed.size() == baseline.size() };

    if (not isSame)
        printf ("%s: entry count mismatch\n", caseName.c_str());

    for (const auto& [entryKey, entryBlock] : observed)
    {
        if (not isEntrySame (baseline, entryKey, entryBlock))
        {
            printf ("%s: mismatch %s\n", caseName.c_str(), entryKey.c_str());
            isSame = false;
        }
    }

    return isSame;
}

void Harness::setBaseline (const jam::File& caseBaseline, const Entries& observed) const
{
    caseBaseline.deleteRecursively();

    for (const auto& [entryKey, entryBlock] : observed)
    {
        const auto entryFile { caseBaseline.getChildFile (entryKey) };
        entryFile.getParentDirectory().createDirectory();
        const auto writeResult { entryFile.replaceWithData (getBytes (entryBlock)) };
        EXPECT (writeResult.wasOk());
    }
}

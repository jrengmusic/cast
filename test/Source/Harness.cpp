#include "Harness.h"
#include "../../Source/Jobs.h"

static constexpr std::string_view homeDirectoryName { "home" };
static constexpr std::string_view logDirectoryName { "log" };
static constexpr std::string_view binDirectoryName { "bin" };
static constexpr std::string_view testLogVariable { "CAST_TEST_LOG" };
static constexpr std::string_view testBinaryVariable { "CAST_TEST_BINARY" };
static constexpr std::string_view searchPathVariable { "PATH" };
static constexpr std::string_view homeVariable { "HOME" };
static constexpr std::string_view sessionPrefix { "cast-test-" };
#if JAM_WINDOWS
static constexpr char searchPathSeparator { static_cast<char> (Chars::semicolon) };
#else
static constexpr char searchPathSeparator { static_cast<char> (Chars::colon) };
#endif

static jam::String getStubFileName (std::string_view name)
{
#if JAM_WINDOWS
    static constexpr std::string_view stubExtension { ".cmd" };
    return jam::String { name } + stubExtension;
#else
    return jam::String { name };
#endif
}

static jam::String getSystemSearchPath()
{
#if JAM_WINDOWS
    return jam::File::getSpecialLocation (jam::File::SpecialLocationType::windowsSystemDirectory).getFullPathName();
#else
    static constexpr std::string_view systemSearchPath { "/usr/bin:/bin" };
    return jam::String { systemSearchPath };
#endif
}

static jam::String getStubBody (std::string_view name, bool isCast)
{
#if JAM_WINDOWS
    const jam::String finalLine { isCast ? jam::String { "\"%" } + testBinaryVariable + "%\" %*\r\n" : jam::String { "exit /b 0\r\n" } };
    return jam::String { "@echo off\r\necho " } + name + " %* >> \"%" + testLogVariable + "%\"\r\n" + finalLine;
#else
    const jam::String finalLine { isCast ? jam::String { "exec \"$" } + testBinaryVariable + "\" \"$@\"" + static_cast<char> (Chars::newline) : jam::String { "exit 0" } + static_cast<char> (Chars::newline) };
    return jam::String { "#!/bin/sh\necho \"" } + name + " $*\" >> \"$" + testLogVariable + "\"" + static_cast<char> (Chars::newline) + finalLine;
#endif
}

static void setStub (const jam::File& binDirectory, std::string_view name, bool isCast)
{
    const auto stubFile { binDirectory.getChildFile (getStubFileName (name)) };
    const auto writeResult { stubFile.replaceWithText (getStubBody (name, isCast)) };
    EXPECT (writeResult.wasOk());
#if !JAM_WINDOWS
    [[maybe_unused]] const auto isExecutable { stubFile.setExecutePermission (true) };
    EXPECT (isExecutable);
#endif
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
    return jam::String { text }.replace (directory.getFullPathName(), token);
}

static jam::String getTextWithoutBanners (std::string_view text)
{
    jam::String result;
    size_t cursor { 0 };
    size_t bannerBegin { text.find (Chars::sgrForeground, cursor) };

    while (bannerBegin != std::string_view::npos)
    {
        const size_t resetPosition { text.find (Chars::sgrReset, bannerBegin) };
        const size_t bannerEnd { resetPosition != std::string_view::npos ? text.find (static_cast<char> (Chars::newline), resetPosition) : std::string_view::npos };

        if (bannerEnd != std::string_view::npos)
        {
            result += text.substr (cursor, bannerBegin - cursor);
            cursor = bannerEnd + 1;
            bannerBegin = text.find (Chars::sgrForeground, cursor);
        }
        else
        {
            bannerBegin = std::string_view::npos;
        }
    }

    result += text.substr (cursor);
    return result;
}

static jam::String getVersionLine (const jam::File& castBinary, bool shouldStripDebugBanners)
{
    static constexpr std::string_view versionFlag { "--version" };

    jam::ChildProcess process;
    [[maybe_unused]] const auto isStarted { process.start (jam::Strings { castBinary.getFullPathName(), versionFlag }, castBinary.getParentDirectory(), jam::Array<std::pair<jam::String, jam::String>> {}) };
    EXPECT (isStarted);
    const auto [outputBytes, errorBytes] { process.readAllProcessOutputs (jam::Span<const uint8_t> {}) };
    process.waitForProcessToFinish (jam::ChildProcess::waitForever);
    const auto outputText { shouldStripDebugBanners ? getTextWithoutBanners (outputBytes.getView()) : jam::String { outputBytes.getView() } };
    static constexpr char newlineChar { static_cast<char> (Chars::newline) };
    const auto versionLine { outputText.upTo (std::string_view { &newlineChar, 1 }) };
    EXPECT (versionLine.contains (static_cast<char> (Chars::openParen)));
    return versionLine;
}

static jam::String getCommitTokenLine (const jam::String& versionLine)
{
    static constexpr std::string_view commitToken { "<commit>" };
    static constexpr char openParenChar { static_cast<char> (Chars::openParen) };
    return versionLine.upToLast (std::string_view { &openParenChar, 1 }, true) + commitToken + static_cast<char> (Chars::closeParen);
}

Harness::Harness (const jam::File& castBinaryFile, const jam::File& testDirectoryFile, bool shouldRecord, bool shouldStripDebugBanners)
    : castBinary (castBinaryFile)
    , testDirectory (testDirectoryFile)
    , isRecordMode (shouldRecord)
    , isDebugBannerMode (shouldStripDebugBanners)
    , versionLine (getVersionLine (castBinaryFile, shouldStripDebugBanners))
    , sessionDirectory (jam::File::getOrCreateDirectory (jam::File::getTempDirectory(), jam::String { sessionPrefix } + jam::String { jam::UUID {}.value }))
{
}

int Harness::run() const
{
    setStubs();
    jam::File::getOrCreateDirectory (sessionDirectory, homeDirectoryName);
    jam::File::getOrCreateDirectory (sessionDirectory, logDirectoryName);
    getOrCreateLiveStage();

    const auto caseText { testDirectory.getChildFile (caseFileName).loadFileAsString() };
    const auto caseDocument { jam::MarkdownDocument::parse (caseText) };
    EXPECT (caseDocument != nullptr);
    const auto caseTables (caseDocument->getTables());
    EXPECT (not caseTables.isEmpty());
    const auto caseRows (caseDocument->getTableRows (*caseTables.at (0)));

    jam::Array<jam::Strings> reports;
    reports.resize (caseRows.size());
    Jobs::run (caseRows.size(), [this, &caseDocument, &caseRows, &reports] (int index) { reports.set (index, runCase (*caseDocument, *caseRows.at (index))); });

    int passedCount { 0 };

    for (const auto& report : reports)
    {
        for (const auto& line : report)
            printf ("%s\n", line.c_str());

        passedCount += report.isEmpty() ? 1 : 0;
    }

    printf ("%d of %d passed\n", passedCount, caseRows.size());
    sessionDirectory.deleteRecursively();
    return passedCount == caseRows.size() ? 0 : 1;
}

void Harness::setStubs() const
{
    static constexpr std::string_view stubNames[] { "cmake", "ninja", "doxygen", "gh", "sh", "bash", "python3" };
    static constexpr std::string_view castStubName { "cast" };
    const auto binDirectory { jam::File::getOrCreateDirectory (sessionDirectory, binDirectoryName) };

    for (const auto stubName : stubNames)
        setStub (binDirectory, stubName, false);

    setStub (binDirectory, castStubName, true);
}

jam::Strings Harness::runCase (const jam::MarkdownDocument& document, const jam::Document::Element& row) const
{
    static constexpr std::string_view fixtureColumn { "fixture" };
    static constexpr std::string_view stdinColumn { "stdin" };
    static constexpr std::string_view exitColumn { "exit" };
    static constexpr std::string_view logExtension { ".log" };
    static constexpr std::string_view exitMismatchText { ": exit " };
    static constexpr std::string_view expectedExitText { ", expected " };

    const auto caseName { document.getTableValue (row, Id::name) };
    const auto fixtureName { document.getTableValue (row, jam::Identifier { fixtureColumn }) };
    const auto command { document.getTableValue (row, Id::command) };
    const auto stdinName { document.getTableValue (row, jam::Identifier { stdinColumn }) };
    const auto exitText { document.getTableValue (row, jam::Identifier { exitColumn }) };
    const auto workRoot { jam::File::getOrCreateDirectory (sessionDirectory, caseName) };
    const auto homeDirectory { jam::File::getOrCreateDirectory (sessionDirectory.getChildFile (homeDirectoryName), caseName) };
    const auto toolchainLog { sessionDirectory.getChildFile (logDirectoryName).getChildFile (caseName + logExtension) };
    setWorkRoot (workRoot, fixtureName);

    const TreeSnapshot before { getFixtureDirectory (fixtureName, workRoot) };

    const auto stdinBlock { getStdin (stdinName) };
    jam::ChildProcess process;
    [[maybe_unused]] const auto isStarted { process.start (getArguments (command), workRoot, getEnvironment (sessionDirectory.getChildFile (binDirectoryName).getFullPathName() + searchPathSeparator + getSystemSearchPath(), castBinary, homeDirectory.getFullPathName(), toolchainLog)) };
    EXPECT (isStarted);
    const auto [outputBytes, errorBytes] { process.readAllProcessOutputs (getBytes (stdinBlock)) };
    process.waitForProcessToFinish (jam::ChildProcess::waitForever);
    const int exitCode { static_cast<int> (process.getExitCode()) };

    const TreeSnapshot after { workRoot };
    const Entries observed (getObserved (exitCode, outputBytes, errorBytes, before, after, workRoot, toolchainLog));
    workRoot.deleteRecursively();

    const int expectedExit { exitText.getIntValue() };
    const bool isExitMatching { exitCode == expectedExit or (isRecordMode and expectedExit < 0) };
    const auto caseBaseline { testDirectory.getChildFile (TreeSnapshot::baselineDirectoryName).getChildFile (caseName) };

    if (isRecordMode)
        setBaseline (caseBaseline, observed);

    if (not isExitMatching)
        return jam::Strings { caseName + exitMismatchText + jam::String { exitCode } + expectedExitText + jam::String { expectedExit } };

    return isRecordMode ? jam::Strings {} : getMismatches (observed, getBaseline (caseBaseline, ""), caseName);
}

void Harness::setWorkRoot (const jam::File& workRoot, std::string_view fixture) const
{
    if (not fixture.empty())
        TreeSnapshot::cloneTree (getFixtureDirectory (fixture, workRoot), workRoot);
}

jam::File Harness::getFixtureDirectory (std::string_view fixture, const jam::File& workRoot) const
{
    static constexpr std::string_view fixturesDirectoryName { "fixtures" };
    static constexpr std::string_view liveFixtureName { "live" };

    if (fixture.empty()) return workRoot;
    if (jam::String { fixture }.compare (liveFixtureName) == 0) return getOrCreateLiveStage();
    return testDirectory.getChildFile (fixturesDirectoryName).getChildFile (fixture);
}

jam::Strings Harness::getArguments (std::string_view command) const
{
    auto arguments (jam::Strings::fromTokens (command, false));
    arguments.insert (0, castBinary.getFullPathName());
    return arguments;
}

jam::Array<std::pair<jam::String, jam::String>> Harness::getEnvironment (const jam::String& searchPath, const jam::File& binary, const jam::String& homePath, const jam::File& toolchainLog) const
{
    jam::Array<std::pair<jam::String, jam::String>> environment;
    environment.add (std::pair<jam::String, jam::String> { jam::String { searchPathVariable }, searchPath });
    environment.add (std::pair<jam::String, jam::String> { jam::String { testLogVariable }, toolchainLog.getFullPathName() });
    environment.add (std::pair<jam::String, jam::String> { jam::String { testBinaryVariable }, binary.getFullPathName() });
    environment.add (std::pair<jam::String, jam::String> { jam::String { homeVariable }, homePath });
    return environment;
}

jam::File Harness::getOrCreateLiveStage() const
{
    static constexpr std::string_view liveStageName { "live-stage" };
    const auto liveStage { sessionDirectory.getChildFile (liveStageName) };

    if (not liveStage.isDirectory())
        TreeSnapshot::stageLiveSnapshot (testDirectory.getParentDirectory().getParentDirectory().getParentDirectory(), liveStage);

    return liveStage;
}

bool Harness::runManifest (const jam::File& binary, const jam::File& projectDirectory, const jam::Array<std::pair<jam::String, jam::String>>& environment) const
{
    static constexpr std::string_view manifestPath { "cast/spell.md" };
    static constexpr std::string_view debugFlag { "--debug" };

    jam::ChildProcess process;
    [[maybe_unused]] const auto isStarted { process.start (jam::Strings { binary.getFullPathName(), manifestPath, debugFlag }, projectDirectory, environment) };
    EXPECT (isStarted);
    const auto [outputBytes, errorBytes] { process.readAllProcessOutputs (jam::Span<const uint8_t> {}) };
    process.waitForProcessToFinish (jam::ChildProcess::waitForever);
    const int exitCode { static_cast<int> (process.getExitCode()) };
    const bool isPassed { exitCode == 0 };

    if (not isPassed)
        printf ("%s: exit %d\n%s%s", projectDirectory.getFullPathName().c_str(), exitCode,
            jam::String { outputBytes.getView() }.c_str(), jam::String { errorBytes.getView() }.c_str());

    return isPassed;
}

jam::Strings Harness::getDifferences (const jam::File& candidateRoot, const jam::File& pristineRoot) const
{
    static constexpr std::string_view jamGeneratedPath { "dev/jam/generated" };
    static constexpr std::string_view cmakeListsName { "CMakeLists.txt" };

    const TreeSnapshot pristine { pristineRoot.getChildFile (jamGeneratedPath) };
    const TreeSnapshot candidate { candidateRoot.getChildFile (jamGeneratedPath) };

    jam::Strings differences;

    for (const auto& changed : pristine.getChangedFiles (candidate))
        differences.add (jam::String { jamGeneratedPath } + static_cast<char> (Chars::slash) + changed);

    if (not candidateRoot.getChildFile (TreeSnapshot::castProjectPath).getChildFile (cmakeListsName).hasIdenticalContentTo (pristineRoot.getChildFile (TreeSnapshot::castProjectPath).getChildFile (cmakeListsName)))
        differences.add (jam::String { TreeSnapshot::castProjectPath } + static_cast<char> (Chars::slash) + cmakeListsName);

    return differences;
}

int Harness::runSelfBuild (const jam::File& pristineBinary) const
{
    static constexpr std::string_view toolchainLogName { "toolchain.log" };
    static constexpr std::string_view pristineStageName { "pristine-stage" };
#if JAM_WINDOWS
    static constexpr std::string_view candidateBinaryPath { "Builds/Debug/cast.exe" };
#else
    static constexpr std::string_view candidateBinaryPath { "Builds/Debug/cast" };
#endif
    static constexpr std::string_view passedText { "ok" };
    static constexpr std::string_view failedText { "failed" };

    setStubs();
    jam::File::getOrCreateDirectory (sessionDirectory, homeDirectoryName);
    jam::File::getOrCreateDirectory (sessionDirectory, logDirectoryName);

    const auto candidateStage { getOrCreateLiveStage() };
    const auto pristineStage { sessionDirectory.getChildFile (pristineStageName) };
    TreeSnapshot::cloneTree (candidateStage, pristineStage);

    const auto homePath { sessionDirectory.getChildFile (homeDirectoryName).getFullPathName() };
    const auto toolchainLog { sessionDirectory.getChildFile (logDirectoryName).getChildFile (toolchainLogName) };
    const auto stubPath { sessionDirectory.getChildFile (binDirectoryName).getFullPathName() + searchPathSeparator + getSystemSearchPath() };
    const auto candidateEnvironment (getEnvironment (castBinary.getParentDirectory().getFullPathName() + searchPathSeparator + jam::SystemStats::getEnvironmentVariable (searchPathVariable), castBinary, jam::SystemStats::getEnvironmentVariable (homeVariable), toolchainLog));

    const bool isPristinePassed { runManifest (pristineBinary, pristineStage.getChildFile (TreeSnapshot::castProjectPath), getEnvironment (pristineBinary.getParentDirectory().getFullPathName() + searchPathSeparator + stubPath, pristineBinary, homePath, toolchainLog)) };
    const bool isCandidatePassed { isPristinePassed and runManifest (castBinary, candidateStage.getChildFile (TreeSnapshot::castProjectPath), candidateEnvironment) };
    const auto differences (getDifferences (candidateStage, pristineStage));

    for (const auto& difference : differences)
        printf ("differs: %s\n", difference.c_str());

    const bool isCarolinePassed { isCandidatePassed and runManifest (castBinary, candidateStage.getChildFile (TreeSnapshot::carolineProjectPath), candidateEnvironment) };
    const int suiteResult { isCandidatePassed ? Harness { candidateStage.getChildFile (TreeSnapshot::castProjectPath).getChildFile (candidateBinaryPath), testDirectory, false, isDebugBannerMode }.run() : 1 };

    printf ("self-build: pristine %s, candidate %s, differences %d, caroline %s, suite %d\n", (isPristinePassed ? passedText : failedText).data(), (isCandidatePassed ? passedText : failedText).data(), static_cast<int> (differences.size()), (isCarolinePassed ? passedText : failedText).data(), suiteResult);

    sessionDirectory.deleteRecursively();
    return isPristinePassed and isCandidatePassed and isCarolinePassed and differences.isEmpty() and suiteResult == 0 ? 0 : 1;
}

jam::MemoryBlock Harness::getStdin (std::string_view stdinName) const
{
    static constexpr std::string_view stdinDirectoryName { "stdin" };
    return stdinName.empty() ? jam::MemoryBlock {} : testDirectory.getChildFile (stdinDirectoryName).getChildFile (stdinName).loadFileAsData();
}

Harness::Entries Harness::getObserved (int exitCode, const jam::MemoryBlock& outputBytes, const jam::MemoryBlock& errorBytes, const TreeSnapshot& before, const TreeSnapshot& after, const jam::File& workRoot, const jam::File& toolchainLog) const
{
    static constexpr std::string_view exitEntry { "exit" };
    static constexpr std::string_view stdoutEntry { "stdout" };
    static constexpr std::string_view stderrEntry { "stderr" };
    static constexpr std::string_view toolchainEntry { "toolchain" };
    static constexpr std::string_view changesEntry { "changes" };
    static constexpr std::string_view filesEntry { "files" };

    Entries observed;
    observed.set (jam::String { exitEntry }, getBlock (jam::String { exitCode } + static_cast<char> (Chars::newline)));
    const auto outputText { isDebugBannerMode ? getTextWithoutBanners (outputBytes.getView()) : jam::String { outputBytes.getView() } };
    const auto errorText { isDebugBannerMode ? getTextWithoutBanners (errorBytes.getView()) : jam::String { errorBytes.getView() } };
    observed.set (jam::String { stdoutEntry }, getBlock (getNormalizedText (outputText, workRoot)));
    observed.set (jam::String { stderrEntry }, getBlock (getNormalizedText (errorText, workRoot)));
    observed.set (jam::String { toolchainEntry }, getBlock (getNormalizedText (toolchainLog.loadFileAsData().getView(), workRoot)));

    const jam::Strings changes (before.getChangedFiles (after));
    jam::String changesText;

    for (int index { 0 }; index < changes.size(); ++index)
    {
        const auto relativePath { changes.at (index) };
        const auto changeType { before.getChangeType (after, relativePath) };
        const auto file { workRoot.getChildFile (relativePath) };
        changesText += jam::String { TreeSnapshot::changeMarks.at (static_cast<size_t> (changeType)) } + " " + relativePath + static_cast<char> (Chars::newline);

        if (changeType != TreeSnapshot::ChangeType::deleted)
        {
            const bool isArchive { TreeSnapshot::isArchive (file) };
            observed.set (jam::String { filesEntry } + static_cast<char> (Chars::slash) + relativePath, isArchive ? TreeSnapshot::getArchiveDigest (file) : file.loadFileAsData());
        }
    }

    observed.set (jam::String { changesEntry }, getBlock (changesText));
    return observed;
}

jam::String Harness::getNormalizedText (std::string_view text, const jam::File& workRoot) const
{
    static constexpr std::string_view rootToken { "<root>" };
    static constexpr std::string_view binToken { "<bin>" };
    static constexpr std::string_view logToken { "<log>" };
    static constexpr std::string_view homeToken { "<home>" };

    const jam::String withRoot { replaceRoot (text, workRoot, rootToken) };
    const jam::String withBin { replaceRoot (withRoot, sessionDirectory.getChildFile (binDirectoryName), binToken) };
    const jam::String withLog { replaceRoot (withBin, sessionDirectory.getChildFile (logDirectoryName), logToken) };
    const jam::String withHome { replaceRoot (withLog, sessionDirectory.getChildFile (homeDirectoryName), homeToken) };
    return withHome.replace (versionLine, getCommitTokenLine (versionLine));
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
            auto childEntries (getBaseline (entryFile, entryKey + static_cast<char> (Chars::slash)));

            for (auto& [childKey, childBlock] : childEntries)
                baseline.set (childKey, std::move (childBlock));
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
    const auto& [baselineKey, baselineBlock] { *found };
    return baselineBlock.matches (entryBlock.getData(), entryBlock.getSize());
}

jam::Strings Harness::getMismatches (const Entries& observed, const Entries& baseline, const jam::String& caseName)
{
    static constexpr std::string_view entryCountMismatchText { ": entry count mismatch" };
    static constexpr std::string_view entryMismatchText { ": mismatch " };

    jam::Strings mismatches;

    if (observed.size() != baseline.size())
        mismatches.add (caseName + entryCountMismatchText);

    for (const auto& [entryKey, entryBlock] : observed)
    {
        if (not isEntrySame (baseline, entryKey, entryBlock))
            mismatches.add (caseName + entryMismatchText + entryKey);
    }

    return mismatches;
}

void Harness::setBaseline (const jam::File& caseBaseline, const Entries& observed) const
{
    caseBaseline.deleteRecursively();

    for (const auto& [entryKey, entryBlock] : observed)
    {
        const auto entryFile { caseBaseline.getChildFile (entryKey) };
        [[maybe_unused]] const auto created { entryFile.getParentDirectory().createDirectory() };
        EXPECT (created.wasOk());
        const auto writeResult { entryFile.replaceWithData (entryBlock) };
        EXPECT (writeResult.wasOk());
    }
}

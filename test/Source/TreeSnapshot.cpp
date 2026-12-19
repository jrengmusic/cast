#include "TreeSnapshot.h"

static constexpr std::string_view zipExtension { ".zip" };
static constexpr std::string_view dmgExtension { ".dmg" };
static constexpr std::string_view entryHeaderPrefix { "== " };

static bool isExcludedDirectoryName (const jam::File& parentDirectory, std::string_view name)
{
    static constexpr std::array<std::string_view, 8> excludedDirectoryNames { "Builds", "docs", ".git", ".cache", "cli-backup", TreeSnapshot::baselineDirectoryName, "test262", "Resources" };
    static constexpr std::string_view liblldbDirectoryName { "liblldb" };
    static constexpr std::array<std::string_view, 2> liblldbExcludedNames { "src", "build" };

    for (const auto excludedName : excludedDirectoryNames)
        if (name.compare (excludedName) == 0) return true;

    const auto parentName { parentDirectory.getFileName() };

    if (std::string_view { parentName }.compare (liblldbDirectoryName) == 0)
        for (const auto excludedName : liblldbExcludedNames)
            if (name.compare (excludedName) == 0) return true;

    return false;
}

static std::pair<int64_t, int64_t> getFingerprint (const jam::File& file)
{
    return { file.getSize(), file.getLastModificationTime().toMilliseconds() };
}

static void copyTree (const jam::File& sourceDirectory, const jam::File& targetDirectory)
{
    [[maybe_unused]] const auto created { targetDirectory.createDirectory() };
    EXPECT (created.wasOk());

    for (const auto& entry : jam::RangedDirectoryIterator (sourceDirectory))
    {
        const auto sourceChild { sourceDirectory.getChildFile (entry.getName()) };
        const auto targetChild { targetDirectory.getChildFile (entry.getName()) };
        const auto isCopiedDirectory { entry.isDirectory() and not entry.isSymbolicLink() and not isExcludedDirectoryName (sourceDirectory, entry.getName()) };
        const auto isCopiedFile { not entry.isDirectory() and not entry.isSymbolicLink() };

        if (isCopiedDirectory)
            copyTree (sourceChild, targetChild);

        if (isCopiedFile)
        {
            [[maybe_unused]] const auto copied { sourceChild.copyFileTo (targetChild) };
            EXPECT (copied);
        }
    }
}

static jam::String getModeText (const jam::ZipFile::ZipEntry& entry)
{
    static constexpr uint32_t unixModeShift { 16 };
    static constexpr uint32_t fileTypeMask { 0170000 };
    static constexpr uint32_t symbolicLinkMode { 0120000 };
    static constexpr uint32_t directoryMode { 0040000 };
    static constexpr size_t modeTextSize { 10 };
    static constexpr std::array<std::pair<uint32_t, char>, 9> permissionBits { { { 0400, static_cast<char> (Chars::lowerR) }, { 0200, static_cast<char> (Chars::lowerW) }, { 0100, static_cast<char> (Chars::lowerX) }, { 040, static_cast<char> (Chars::lowerR) }, { 020, static_cast<char> (Chars::lowerW) }, { 010, static_cast<char> (Chars::lowerX) }, { 04, static_cast<char> (Chars::lowerR) }, { 02, static_cast<char> (Chars::lowerW) }, { 01, static_cast<char> (Chars::lowerX) } } };

    const uint32_t unixMode { entry.externalFileAttributes >> unixModeShift };
    const uint32_t fileType { unixMode & fileTypeMask };
    const char typeCharacter { (entry.isSymbolicLink or fileType == symbolicLinkMode) ? static_cast<char> (Chars::lowerL) : ((fileType == directoryMode) ? static_cast<char> (Chars::lowerD) : static_cast<char> (Chars::dash)) };
    std::array<char, modeTextSize> modeText {};
    modeText.at (0) = typeCharacter;
    size_t index { 1 };

    for (const auto& [permissionBit, permissionCharacter] : permissionBits)
    {
        modeText.at (index) = (unixMode & permissionBit) != 0 ? permissionCharacter : static_cast<char> (Chars::dash);
        ++index;
    }

    return jam::String { std::string_view { modeText.data(), modeText.size() } };
}

static void addZipEntry (jam::MemoryBlock& digest, jam::ZipFile& archive, int index)
{
    static constexpr std::string_view modePrefix { "mode " };

    const auto& entry { *archive.getEntry (index) };
    const auto header { jam::String { entryHeaderPrefix } + entry.filename + static_cast<char> (Chars::newline) };
    const auto mode { jam::String { modePrefix } + getModeText (entry) + static_cast<char> (Chars::newline) };
    const auto stream { archive.createStreamForEntry (index) };
    EXPECT (stream != nullptr);
    const auto content { stream->readIntoMemoryBlock() };
    const std::string_view headerBytes { header };
    const std::string_view modeBytes { mode };
    digest.append (headerBytes.data(), headerBytes.size());
    digest.append (modeBytes.data(), modeBytes.size());
    digest.append (content.getData(), content.getSize());
}

static jam::MemoryBlock getZipDigest (const jam::File& archiveFile)
{
    jam::ZipFile archive { archiveFile };
    EXPECT (archive.getStatus().wasOk());
    archive.sortEntriesByFilename();
    jam::MemoryBlock digest {};

    for (int index { 0 }; index < archive.getNumEntries(); ++index)
        addZipEntry (digest, archive, index);

    return digest;
}

#if JAM_MAC
static void addMountedEntry (jam::MemoryBlock& digest, const jam::File& mountPoint, const jam::File& child)
{
    static constexpr std::string_view linkPrefix { "-> " };

    const auto header { jam::String { entryHeaderPrefix } + child.getRelativePathFrom (mountPoint) + static_cast<char> (Chars::newline) };
    const std::string_view headerBytes { header };
    digest.append (headerBytes.data(), headerBytes.size());

    if (child.isSymbolicLink())
    {
        const auto target { jam::String { linkPrefix } + child.getNativeLinkedTarget() + static_cast<char> (Chars::newline) };
        const std::string_view targetBytes { target };
        digest.append (targetBytes.data(), targetBytes.size());
    }
    else if (not child.isDirectory())
    {
        const auto data { child.loadFileAsData() };
        digest.append (data.getData(), data.getSize());
    }
}

static void addMountedDirectory (jam::MemoryBlock& digest, const jam::File& mountPoint, const jam::File& directory)
{
    jam::Strings names {};

    for (const auto& entry : jam::RangedDirectoryIterator (directory))
        names.add (entry.getName());

    names.sort();

    for (int index { 0 }; index < names.size(); ++index)
    {
        const auto child { directory.getChildFile (names.at (index)) };
        addMountedEntry (digest, mountPoint, child);

        if (child.isDirectory() and not child.isSymbolicLink())
            addMountedDirectory (digest, mountPoint, child);
    }
}

static jam::MemoryBlock runTool (const jam::Strings& arguments, const jam::File& workingDirectory)
{
    jam::ChildProcess process;
    [[maybe_unused]] const auto isStarted { process.start (arguments, workingDirectory, jam::Array<std::pair<jam::String, jam::String>> {}) };
    [[maybe_unused]] auto [outputBytes, errorBytes] { process.readAllProcessOutputs (jam::Span<const uint8_t> {}) };
    process.waitForProcessToFinish (jam::ChildProcess::waitForever);
    EXPECT (isStarted and process.getExitCode() == 0);
    return std::move (outputBytes);
}

static jam::MemoryBlock getDiskImageDigest (const jam::File& archiveFile)
{
    static constexpr std::string_view mountPrefix { "tree-snapshot-" };
    static constexpr std::string_view hdiutilPath { "/usr/bin/hdiutil" };
    static constexpr std::array<std::string_view, 4> attachOptions { "attach", "-nobrowse", "-readonly", "-mountpoint" };
    static constexpr std::array<std::string_view, 2> detachOptions { "detach", "-force" };

    const auto archivePath { archiveFile.getFullPathName() };
    const auto mountName { jam::String { mountPrefix } + jam::String { static_cast<int64_t> (jam::Hash<std::string_view> {} (std::string_view { archivePath })) } };
    const auto mountPoint { jam::File::getTempDirectory().getChildFile (mountName) };
    const auto mountPath { mountPoint.getFullPathName() };

    [[maybe_unused]] const auto created { mountPoint.createDirectory() };
    EXPECT (created.wasOk());

    runTool (jam::Strings { hdiutilPath, attachOptions.at (0), attachOptions.at (1), attachOptions.at (2), attachOptions.at (3), mountPath, archivePath }, archiveFile.getParentDirectory());
    jam::MemoryBlock digest {};
    addMountedDirectory (digest, mountPoint, mountPoint);
    runTool (jam::Strings { hdiutilPath, detachOptions.at (0), detachOptions.at (1), mountPath }, archiveFile.getParentDirectory());

    [[maybe_unused]] const auto removed { mountPoint.deleteRecursively() };
    EXPECT (removed);
    return digest;
}
#endif

TreeSnapshot::TreeSnapshot (const jam::File& newRootDirectory)
    : rootDirectory { newRootDirectory }
{
    walkDirectory (rootDirectory, jam::String {});
}

void TreeSnapshot::walkDirectory (const jam::File& currentDirectory, const jam::String& prefix)
{
    for (const auto& entry : jam::RangedDirectoryIterator (currentDirectory))
    {
        const auto child { currentDirectory.getChildFile (entry.getName()) };
        const auto relativePath { prefix + entry.getName() };
        const auto isWalkedDirectory { entry.isDirectory() and not entry.isSymbolicLink() };
        const auto isRecordedFile { not entry.isDirectory() and not entry.isSymbolicLink() };

        if (isWalkedDirectory)
            walkDirectory (child, relativePath + static_cast<char> (Chars::slash));

        if (isRecordedFile)
            entries.set (relativePath, getFingerprint (child));
    }
}

TreeSnapshot::ChangeType TreeSnapshot::getChangeType (const TreeSnapshot& after, const jam::String& relativePath) const
{
    const auto beforeEntry { entries.find (relativePath) };
    const auto afterEntry { after.entries.find (relativePath) };
    const auto isInBefore { beforeEntry != entries.end() };
    const auto isInAfter { afterEntry != after.entries.end() };

    if (isInBefore and isInAfter)
    {
        const auto& [beforeKey, beforeFingerprint] { *beforeEntry };
        const auto& [afterKey, afterFingerprint] { *afterEntry };
        const bool isSameFile { beforeFingerprint == afterFingerprint or rootDirectory.getChildFile (relativePath).hasIdenticalContentTo (after.rootDirectory.getChildFile (relativePath)) };
        return isSameFile ? ChangeType::unchanged : ChangeType::modified;
    }

    if (isInAfter)
        return ChangeType::added;

    EXPECT (isInBefore);
    return ChangeType::deleted;
}

jam::Strings TreeSnapshot::getChangedFiles (const TreeSnapshot& after) const
{
    jam::Strings changedFiles {};

    for (const auto& [relativePath, fingerprint] : entries)
        if (getChangeType (after, relativePath) != ChangeType::unchanged)
            changedFiles.add (relativePath);

    for (const auto& [relativePath, fingerprint] : after.entries)
        if (not entries.contains (relativePath))
            changedFiles.add (relativePath);

    changedFiles.sort();
    return changedFiles;
}

void TreeSnapshot::stageLiveSnapshot (const jam::File& poemsRoot, const jam::File& stageRoot)
{
    static constexpr std::array<std::string_view, 16> liveTreeNames { "dev/archetype", TreeSnapshot::carolineProjectPath, TreeSnapshot::castProjectPath, "dev/end", "dev/eve", "dev/ggwp", "dev/jam", "dev/js", "dev/ling", "dev/saw", "dev/scout", "dev/stamp", "dev/tit", "dev/whatdbg", "kuassa/jreng-filter-strip", "kuassa/user_modules" };

    for (const auto liveTreeName : liveTreeNames)
        copyTree (poemsRoot.getChildFile (liveTreeName), stageRoot.getChildFile (liveTreeName));
}

void TreeSnapshot::cloneTree (const jam::File& sourceDirectory, const jam::File& targetDirectory)
{
    [[maybe_unused]] const auto copied { sourceDirectory.copyDirectoryTo (targetDirectory) };
    EXPECT (copied);
}

jam::MemoryBlock TreeSnapshot::getArchiveDigest (const jam::File& archiveFile)
{
    if (archiveFile.hasFileExtension (zipExtension))
        return getZipDigest (archiveFile);

#if JAM_MAC
    EXPECT (archiveFile.hasFileExtension (dmgExtension));
    return getDiskImageDigest (archiveFile);
#else
    EXPECT_FALSE;
    return {};
#endif
}

bool TreeSnapshot::isArchive (const jam::File& file)
{
    return file.hasFileExtension (zipExtension) or file.hasFileExtension (dmgExtension);
}

#include "TreeSnapshot.h"
#include "ProcessRunner.h"

static constexpr std::array<std::string_view, 8> excludedDirectoryNames { "Builds", "docs", ".git", ".cache", "cli-backup", "baseline", "test262", "Resources" };

static constexpr std::array<std::string_view, 16> liveTreeNames { "dev/archetype", "dev/caroline", "dev/cast", "dev/end", "dev/eve", "dev/ggwp", "dev/jam", "dev/js", "dev/ling", "dev/saw", "dev/scout", "dev/stamp", "dev/tit", "dev/whatdbg", "kuassa/jreng-filter-strip", "kuassa/user_modules" };

static bool isExcludedDirectoryName (const jam::File& parentDirectory, std::string_view name)
{
    for (const auto excludedName : excludedDirectoryNames)
        if (name.compare (excludedName) == 0) return true;

    const auto parentName (parentDirectory.getFileName());

    if (std::string_view { parentName }.compare ("liblldb") == 0)
        return name.compare ("src") == 0 or name.compare ("build") == 0;

    return false;
}

static void addBytes (jam::MemoryBlock& block, std::string_view bytes)
{
    block.append (bytes.data(), bytes.size());
}

static std::pair<int64_t, uint64_t> getFingerprint (const jam::File& file)
{
    const auto bytes (file.loadFileAsData());
    return { file.getSize(), jam::Hash<std::string_view> {} (bytes.getView()) };
}

static void copyTree (const jam::File& sourceDirectory, const jam::File& targetDirectory, bool (*isSkippedDirectoryName) (const jam::File&, std::string_view))
{
    [[maybe_unused]] const auto created (targetDirectory.createDirectory());
    EXPECT (created.wasOk());

    for (const auto& entry : jam::RangedDirectoryIterator (sourceDirectory))
    {
        const auto sourceChild (sourceDirectory.getChildFile (entry.getName()));
        const auto targetChild (targetDirectory.getChildFile (entry.getName()));
        const auto isCopiedDirectory (entry.isDirectory() and not entry.isSymbolicLink() and not isSkippedDirectoryName (sourceDirectory, entry.getName()));
        const auto isCopiedFile (not entry.isDirectory() and not entry.isSymbolicLink());

        if (isCopiedDirectory)
            copyTree (sourceChild, targetChild, isSkippedDirectoryName);

        if (isCopiedFile)
        {
            [[maybe_unused]] const auto copied (sourceChild.copyFileTo (targetChild));
            EXPECT (copied);
        }
    }
}

static jam::MemoryBlock runTool (const jam::Strings& arguments, const jam::File& workingDirectory)
{
    ProcessRunner runner;
    const jam::Array<std::pair<jam::String, jam::String>> environment {};
    [[maybe_unused]] const auto didRun (runner.run (arguments, workingDirectory, jam::Span<const uint8_t> {}, environment));
    EXPECT (didRun and runner.getExitCode() == 0);
    return runner.getStdout();
}

static jam::Strings getArguments (std::initializer_list<std::string_view> values)
{
    jam::Strings arguments {};

    for (const auto value : values)
        arguments.add (value);

    return arguments;
}

static void addZipEntry (jam::MemoryBlock& digest, const jam::File& archiveFile, const jam::String& entryName)
{
    const auto header (jam::String { "== " } + entryName + "\n");
    const auto content (runTool (getArguments ({ "/usr/bin/unzip", "-p", archiveFile.getFullPathName(), entryName }), archiveFile.getParentDirectory()));
    addBytes (digest, header);
    addBytes (digest, content.getView());
}

static jam::MemoryBlock getZipDigest (const jam::File& archiveFile)
{
    const auto listing (runTool (getArguments ({ "/usr/bin/unzip", "-Z1", archiveFile.getFullPathName() }), archiveFile.getParentDirectory()));
    jam::Strings entryNames {};
    entryNames.addLines (listing.getView());
    entryNames.removeEmptyStrings();
    entryNames.sort();

    jam::MemoryBlock digest {};

    for (int index = 0; index < entryNames.size(); ++index)
        addZipEntry (digest, archiveFile, entryNames.at (index));

    return digest;
}

#if JAM_MAC
static bool isSymbolicLink (const jam::File& file)
{
    const auto targetPath (file.getLinkedTarget().getFullPathName());
    return std::string_view { targetPath }.compare (file.getFullPathName()) != 0;
}

static void addMountedEntry (jam::MemoryBlock& digest, const jam::File& mountPoint, const jam::File& child)
{
    const auto header (jam::String { "== " } + child.getRelativePathFrom (mountPoint) + "\n");
    addBytes (digest, header);

    if (isSymbolicLink (child))
    {
        const auto target (jam::String { "-> " } + child.getLinkedTarget().getRelativePathFrom (mountPoint) + "\n");
        addBytes (digest, target);
    }
    else if (not child.isDirectory())
        addBytes (digest, child.loadFileAsData().getView());
}

static void addMountedDirectory (jam::MemoryBlock& digest, const jam::File& mountPoint, const jam::File& directory)
{
    jam::Strings names {};

    for (const auto& entry : jam::RangedDirectoryIterator (directory))
        names.add (entry.getName());

    names.sort();

    for (int index = 0; index < names.size(); ++index)
    {
        const auto child (directory.getChildFile (names.at (index)));
        addMountedEntry (digest, mountPoint, child);

        if (child.isDirectory() and not isSymbolicLink (child))
            addMountedDirectory (digest, mountPoint, child);
    }
}

static jam::MemoryBlock getDiskImageDigest (const jam::File& archiveFile)
{
    const auto archivePath (archiveFile.getFullPathName());
    const auto mountName (jam::String { "tree-snapshot-" } + jam::String { static_cast<int64_t> (jam::Hash<std::string_view> {} (std::string_view { archivePath })) });
    const auto mountPoint (jam::File::getTempDirectory().getChildFile (mountName));
    const auto mountPath (mountPoint.getFullPathName());

    [[maybe_unused]] const auto created (mountPoint.createDirectory());
    EXPECT (created.wasOk());

    runTool (getArguments ({ "/usr/bin/hdiutil", "attach", "-nobrowse", "-readonly", "-mountpoint", mountPath, archivePath }), archiveFile.getParentDirectory());
    jam::MemoryBlock digest {};
    addMountedDirectory (digest, mountPoint, mountPoint);
    runTool (getArguments ({ "/usr/bin/hdiutil", "detach", "-force", mountPath }), archiveFile.getParentDirectory());

    [[maybe_unused]] const auto removed (mountPoint.deleteRecursively());
    EXPECT (removed);
    return digest;
}
#endif

void TreeSnapshot::capture (const jam::File& rootDirectory)
{
    entries.clear();
    walkDirectory (rootDirectory, jam::String {});
}

void TreeSnapshot::walkDirectory (const jam::File& currentDirectory, const jam::String& prefix)
{
    for (const auto& entry : jam::RangedDirectoryIterator (currentDirectory))
    {
        const auto child (currentDirectory.getChildFile (entry.getName()));
        const auto relativePath (prefix + entry.getName());
        const auto isWalkedDirectory (entry.isDirectory() and not entry.isSymbolicLink());
        const auto isRecordedFile (not entry.isDirectory() and not entry.isSymbolicLink());

        if (isWalkedDirectory)
            walkDirectory (child, relativePath + "/");

        if (isRecordedFile)
            entries.set (relativePath, getFingerprint (child));
    }
}

jam::String TreeSnapshot::getChangeKind (const TreeSnapshot& after, const jam::String& relativePath) const
{
    const auto beforeEntry (entries.find (relativePath));
    const auto afterEntry (after.entries.find (relativePath));
    const auto isInBefore (beforeEntry != entries.end());
    const auto isInAfter (afterEntry != after.entries.end());

    if (isInBefore and isInAfter)
    {
        const auto& [beforeKey, beforeFingerprint] = *beforeEntry;
        const auto& [afterKey, afterFingerprint] = *afterEntry;
        return jam::String { beforeFingerprint == afterFingerprint ? "" : "M" };
    }

    if (isInAfter)
        return jam::String { "A" };

    if (isInBefore)
        return jam::String { "D" };

    return jam::String {};
}

jam::Strings TreeSnapshot::getChangedFiles (const TreeSnapshot& after) const
{
    jam::Strings changedFiles {};

    for (const auto& [relativePath, fingerprint] : entries)
        if (getChangeKind (after, relativePath).isNotEmpty())
            changedFiles.add (relativePath);

    for (const auto& [relativePath, fingerprint] : after.entries)
        if (not entries.contains (relativePath))
            changedFiles.add (relativePath);

    changedFiles.sort();
    return changedFiles;
}

void TreeSnapshot::stageLiveSnapshot (const jam::File& poemsRoot, const jam::File& stageRoot)
{
    for (const auto liveTreeName : liveTreeNames)
        copyTree (poemsRoot.getChildFile (liveTreeName), stageRoot.getChildFile (liveTreeName), isExcludedDirectoryName);
}

void TreeSnapshot::cloneTree (const jam::File& sourceDirectory, const jam::File& targetDirectory)
{
#if JAM_MAC
    [[maybe_unused]] const auto created (targetDirectory.createDirectory());
    EXPECT (created.wasOk());

    const auto sourceContents (jam::String { sourceDirectory.getFullPathName() } + "/.");
    runTool (getArguments ({ "/bin/cp", "-cR", sourceContents, targetDirectory.getFullPathName() }), sourceDirectory.getParentDirectory());
#else
    copyTree (sourceDirectory, targetDirectory, [] (const jam::File&, std::string_view) { return false; });
#endif
}

jam::MemoryBlock TreeSnapshot::getArchiveDigest (const jam::File& archiveFile)
{
    if (archiveFile.getFileName().endsWith (".zip"))
        return getZipDigest (archiveFile);

#if JAM_MAC
    EXPECT (archiveFile.getFileName().endsWith (".dmg"));
    return getDiskImageDigest (archiveFile);
#else
    EXPECT_FALSE;
    return {};
#endif
}

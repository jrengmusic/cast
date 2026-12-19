/**
 * @file TreeSnapshot.h
 * @brief Snapshot of the regular files under one directory, for the change list of a conformance case.
 */

#pragma once

#include <jam.h>

/**
 * @class TreeSnapshot
 * @brief Records the size and modification time of each regular file under a root directory.
 *
 * Two snapshots give the files that were added, modified or deleted between them. The static members
 * stage and clone the trees that the harness runs on, and digest archives so that a baseline compares
 * their content and not their bytes.
 */
class TreeSnapshot
{
public:
    /** @brief Change of one file between two snapshots. */
    enum class ChangeType { unchanged, modified, added, deleted };
    /** @brief Mark of each `ChangeType` in the change list, in enumerator order. */
    static constexpr std::array<std::string_view, 4> changeMarks { "", "M", "A", "D" };
    /** @brief Name of the baseline directory in the test directory; never staged. */
    static constexpr std::string_view baselineDirectoryName { "baseline" };
    /** @brief Path of the cast project, relative to the Poems root. */
    static constexpr std::string_view castProjectPath { "dev/cast" };
    /** @brief Path of the caroline project, relative to the Poems root. */
    static constexpr std::string_view carolineProjectPath { "dev/caroline" };

    /**
     * @brief Records every regular file under @p newRootDirectory; symbolic links are not followed or recorded.
     * @param newRootDirectory  Root directory of the snapshot.
     */
    explicit TreeSnapshot (const jam::File& newRootDirectory);
    ~TreeSnapshot() = default;

    /**
     * @brief Returns the sorted relative paths of the files that differ between this snapshot and @p after.
     * @param after  Later snapshot.
     * @return Paths of the modified, deleted and added files.
     */
    jam::Strings getChangedFiles (const TreeSnapshot& after) const;

    /**
     * @brief Returns the change of @p relativePath between this snapshot and @p after.
     *
     * A file with a different size or time is unchanged when its content is identical.
     * @param after         Later snapshot.
     * @param relativePath  Path in either snapshot.
     * @return Change of the file.
     */
    ChangeType getChangeType (const TreeSnapshot& after, const jam::String& relativePath) const;

    /**
     * @brief Copies the live project trees from @p poemsRoot into @p stageRoot, without build, docs, git and baseline directories.
     * @param poemsRoot  Poems root directory.
     * @param stageRoot  Stage directory.
     */
    static void stageLiveSnapshot (const jam::File& poemsRoot, const jam::File& stageRoot);

    /**
     * @brief Copies @p sourceDirectory, with every file and link, to @p targetDirectory.
     * @param sourceDirectory  Directory to copy.
     * @param targetDirectory  Destination directory.
     */
    static void cloneTree (const jam::File& sourceDirectory, const jam::File& targetDirectory);

    /**
     * @brief Returns the digest of a `.zip` or `.dmg`: the name, mode or link target, and content of each entry, in sorted order.
     *
     * A `.dmg` is mounted read-only with `hdiutil`, and only on macOS.
     * @param archiveFile  Archive to digest.
     * @return Digest bytes.
     */
    static jam::MemoryBlock getArchiveDigest (const jam::File& archiveFile);

    /**
     * @brief Returns true when @p file has the `.zip` or `.dmg` extension.
     * @param file  File to test.
     * @return True for an archive.
     */
    static bool isArchive (const jam::File& file);

private:
    /**
     * @brief Records each regular file under @p currentDirectory, keyed by @p prefix plus its name.
     * @param currentDirectory  Directory to walk.
     * @param prefix            Relative path of @p currentDirectory, with a trailing slash.
     */
    void walkDirectory (const jam::File& currentDirectory, const jam::String& prefix);

    /** @brief Root directory of the snapshot. */
    jam::File rootDirectory;
    /** @brief Size and modification time in milliseconds of each file, keyed by relative path. */
    jam::HashMap<jam::String, std::pair<int64_t, int64_t>> entries;

    TreeSnapshot (const TreeSnapshot&) = delete;
    TreeSnapshot& operator= (const TreeSnapshot&) = delete;
};

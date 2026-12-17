#pragma once

#include <jam.h>

class TreeSnapshot
{
public:
    TreeSnapshot () = default;
    ~TreeSnapshot () = default;

    void capture (const jam::File& rootDirectory);
    jam::Strings getChangedFiles (const TreeSnapshot& after) const;
    jam::String getChangeKind (const TreeSnapshot& after, const jam::String& relativePath) const;

    static void stageLiveSnapshot (const jam::File& poemsRoot, const jam::File& stageRoot);
    static void cloneTree (const jam::File& sourceDirectory, const jam::File& targetDirectory);
    static jam::MemoryBlock getArchiveDigest (const jam::File& archiveFile);

private:
    void walkDirectory (const jam::File& currentDirectory, const jam::String& prefix);

    jam::HashMap<jam::String, std::pair<int64_t, uint64_t>> entries;

    TreeSnapshot (const TreeSnapshot&) = delete;
    TreeSnapshot& operator= (const TreeSnapshot&) = delete;
};

#pragma once
#include <jam.h>
#include "ProcessRunner.h"
#include "TreeSnapshot.h"

class Harness
{
public:
    Harness (const jam::File& castBinaryFile, const jam::File& testDirectoryFile, bool isRecordMode);

    int run ();

private:
    using Entries = jam::HashMap<jam::String, jam::MemoryBlock>;

    bool runCase (const jam::Strings& cells) const;
    void setStubs () const;
    void setWorkRoot (const jam::File& workRoot, std::string_view fixture) const;
    void setBaseline (const jam::File& caseBaseline, const Entries& observed) const;
    jam::Strings getArguments (const jam::Strings& cells) const;
    jam::Array<std::pair<jam::String, jam::String>> getEnvironment () const;
    jam::File getOrCreateLiveStage () const;
    jam::MemoryBlock getStdin (std::string_view stdinName) const;
    Entries getObserved (const ProcessRunner& runner, const TreeSnapshot& before, const TreeSnapshot& after, const jam::File& workRoot) const;
    jam::String getNormalizedText (std::string_view text, const jam::File& workRoot) const;
    Entries getBaseline (const jam::File& directory, const jam::String& prefix) const;
    static bool isEntrySame (const Entries& baseline, const jam::String& entryKey, const jam::MemoryBlock& entryBlock);
    bool isSameEntries (const Entries& observed, const Entries& baseline, const jam::String& caseName) const;

    jam::File castBinary;
    jam::File testDirectory;
    bool recordMode;
    jam::File sessionDirectory;
};

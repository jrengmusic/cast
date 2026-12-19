/**
 * @file Harness.h
 * @brief Conformance harness: runs each `cases.md` row against a cast binary and compares the result with its baseline.
 */

#pragma once
#include <jam.h>
#include "TreeSnapshot.h"

/**
 * @class Harness
 * @brief Runs the conformance cases of one test directory against one cast binary.
 *
 * Each case runs in its own work root under a session directory, with stub tools on `PATH`. The harness
 * records the exit code, stdout, stderr, the toolchain log and every changed file, and compares them with
 * the case baseline, or writes the baseline in record mode.
 */
class Harness
{
public:
    /**
     * @brief Creates the harness and its session directory in the temporary directory.
     * @param castBinaryFile           cast binary under test.
     * @param testDirectoryFile        Directory that holds `cases.md`, `fixtures/`, `stdin/` and `baseline/`.
     * @param shouldRecord             True to write each observed result as the new baseline.
     * @param shouldStripDebugBanners  True to remove the Debug banners from stdout and stderr before the comparison.
     */
    Harness (const jam::File& castBinaryFile, const jam::File& testDirectoryFile, bool shouldRecord, bool shouldStripDebugBanners);

    /**
     * @brief Runs every case in parallel, prints each mismatch and the pass count, and deletes the session directory.
     * @return 0 when every case passed, otherwise 1.
     */
    int run() const;

    /**
     * @brief Builds cast from a staged copy of the live tree with @p pristineBinary and with the binary under test.
     *
     * Compares the generated JAM sources and `CMakeLists.txt` of the two builds, builds caroline with the
     * binary under test, and runs the case suite with the newly built cast.
     * @param pristineBinary  Reference cast binary.
     * @return 0 when both builds, caroline and the suite passed and no file differs, otherwise 1.
     */
    int runSelfBuild (const jam::File& pristineBinary) const;

    /** @brief Name of the case table in the test directory. */
    static constexpr std::string_view caseFileName { "cases.md" };

private:
    /** @brief Observed or baseline entries, keyed by entry path. */
    using Entries = jam::HashMap<jam::String, jam::MemoryBlock>;

    /**
     * @brief Runs one case row in its own work root and compares the result with its baseline.
     * @param document  Parsed `cases.md`.
     * @param row       Case row.
     * @return One line for each mismatch; empty when the case passed.
     */
    jam::Strings runCase (const jam::MarkdownDocument& document, const jam::Document::Element& row) const;

    /** @brief Writes the stub tools into the session `bin` directory; the `cast` stub runs the binary under test. */
    void setStubs() const;

    /**
     * @brief Copies the fixture tree into @p workRoot; does nothing when @p fixture is empty.
     * @param workRoot  Work root of the case.
     * @param fixture   Fixture name from the case row.
     */
    void setWorkRoot (const jam::File& workRoot, std::string_view fixture) const;

    /**
     * @brief Returns the directory of @p fixture: @p workRoot when empty, the live stage for `live`, else `fixtures/<fixture>`.
     * @param fixture   Fixture name from the case row.
     * @param workRoot  Work root of the case.
     * @return Fixture directory.
     */
    jam::File getFixtureDirectory (std::string_view fixture, const jam::File& workRoot) const;

    /**
     * @brief Replaces the case baseline with one file for each observed entry.
     * @param caseBaseline  Baseline directory of the case.
     * @param observed      Observed entries.
     */
    void setBaseline (const jam::File& caseBaseline, const Entries& observed) const;

    /**
     * @brief Splits @p command into arguments and puts the path of the binary under test first.
     * @param command  Command column of the case row.
     * @return Argument list of the child process.
     */
    jam::Strings getArguments (std::string_view command) const;

    /**
     * @brief Returns the child environment: `PATH`, `CAST_TEST_LOG`, `CAST_TEST_BINARY` and `HOME`.
     * @param searchPath    Value of `PATH`.
     * @param binary        Value of `CAST_TEST_BINARY`, the binary that the `cast` stub runs.
     * @param homePath      Value of `HOME`.
     * @param toolchainLog  Value of `CAST_TEST_LOG`, the file where each stub writes its command line.
     * @return Name and value pairs.
     */
    jam::Array<std::pair<jam::String, jam::String>> getEnvironment (const jam::String& searchPath, const jam::File& binary, const jam::String& homePath, const jam::File& toolchainLog) const;

    /**
     * @brief Returns the session live stage, and stages the live tree into it when it does not exist.
     * @return Live stage directory.
     */
    jam::File getOrCreateLiveStage() const;

    /**
     * @brief Returns the content of `stdin/<stdinName>`, or an empty block when @p stdinName is empty.
     * @param stdinName  Stdin column of the case row.
     * @return Bytes for the child's stdin.
     */
    jam::MemoryBlock getStdin (std::string_view stdinName) const;

    /**
     * @brief Collects the observed entries of one case: exit, stdout, stderr, toolchain, changes and each changed file.
     *
     * Archives are recorded as their digest. Paths are normalized with `getNormalizedText()`.
     * @param exitCode      Exit code of the child.
     * @param outputBytes   Stdout of the child.
     * @param errorBytes    Stderr of the child.
     * @param before        Snapshot of the fixture before the run.
     * @param after         Snapshot of the work root after the run.
     * @param workRoot      Work root of the case.
     * @param toolchainLog  Log that the stubs wrote.
     * @return Observed entries.
     */
    Entries getObserved (int exitCode, const jam::MemoryBlock& outputBytes, const jam::MemoryBlock& errorBytes, const TreeSnapshot& before, const TreeSnapshot& after, const jam::File& workRoot, const jam::File& toolchainLog) const;

    /**
     * @brief Replaces the work root and the session `bin`, `log` and `home` paths with `<root>`, `<bin>`, `<log>` and `<home>`.
     * @param text      Text to normalize.
     * @param workRoot  Work root of the case.
     * @return Text with no session-specific path.
     */
    jam::String getNormalizedText (std::string_view text, const jam::File& workRoot) const;

    /**
     * @brief Reads every file under @p directory, recursively, into entries keyed by @p prefix plus the relative path.
     * @param directory  Baseline directory.
     * @param prefix     Key prefix of the entries in @p directory.
     * @return Baseline entries.
     */
    Entries getBaseline (const jam::File& directory, const jam::String& prefix) const;

    /**
     * @brief Returns true when @p baseline holds @p entryKey with the same bytes as @p entryBlock.
     * @param baseline    Baseline entries.
     * @param entryKey    Entry key.
     * @param entryBlock  Observed bytes.
     * @return True on a byte-identical match.
     */
    static bool isEntrySame (const Entries& baseline, const jam::String& entryKey, const jam::MemoryBlock& entryBlock);

    /**
     * @brief Lists an entry count mismatch and each observed entry that differs from @p baseline.
     * @param observed  Observed entries.
     * @param baseline  Baseline entries.
     * @param caseName  Case name, the prefix of each line.
     * @return One line for each mismatch.
     */
    static jam::Strings getMismatches (const Entries& observed, const Entries& baseline, const jam::String& caseName);

    /**
     * @brief Runs `<binary> cast/spell.md --debug` in @p projectDirectory and prints its output when it fails.
     * @param binary            cast binary to run.
     * @param projectDirectory  Project directory.
     * @param environment       Child environment.
     * @return True when the exit code is 0.
     */
    bool runManifest (const jam::File& binary, const jam::File& projectDirectory, const jam::Array<std::pair<jam::String, jam::String>>& environment) const;

    /**
     * @brief Lists each file under `dev/jam/generated` and the cast `CMakeLists.txt` that differ between the two stages.
     * @param candidateRoot  Stage built by the binary under test.
     * @param pristineRoot   Stage built by the pristine binary.
     * @return Relative path of each different file.
     */
    jam::Strings getDifferences (const jam::File& candidateRoot, const jam::File& pristineRoot) const;

    /** @brief cast binary under test. */
    jam::File castBinary;
    /** @brief Test directory. */
    jam::File testDirectory;
    /** @brief True when each observed result becomes the baseline. */
    bool isRecordMode;
    /** @brief True when Debug banners are removed from stdout and stderr. */
    bool isDebugBannerMode;
    /** @brief Version line of the binary under test; normalization replaces its commit with `<commit>`. */
    jam::String versionLine;
    /** @brief Temporary directory of this run: stubs, logs, homes, stages and work roots. */
    jam::File sessionDirectory;
};

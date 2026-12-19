/**
 * @file CastAppProcessor.h
 * @brief `jam::TerminalAppProcessor` orchestrating manifest formatting, codegen, and PTY toolchain runs.
 */

#pragma once
#include <jam.h>
#include "generated/Generated.h"
#include "CastModel.h"
#include "Processor.h"

/**
 * @class CastAppProcessor
 * @brief Runs CAST manifest preparation on a single-thread `jam::ThreadPool`, executes matched
 *        `## toolchain` rows sequentially inside `jam::RunProcessor`, tracks `[n/N]` build progress
 *        and diagnostic counts, and auto-exits on clean success or holds open on warnings/errors.
 */
class CastAppProcessor
    : public jam::TerminalAppProcessor
    , private jam::Properties::Listener
    , private jam::AsyncUpdater
{
public:
    /**
     * @brief Constructs the processor for one manifest invocation.
     * @param documentFileToUse       Manifest file path.
     * @param shouldSkipFormatToUse   True when `--no-format` skips `Processor::format()`.
     * @param outputDirectoryToUse    Output directory override, or empty for the manifest directory.
     * @param toolchainArgumentToUse  Selected `--<arg>` toolchain group, or empty for default rows.
     * @param lineWrapToUse           Explicit `--line-wrap` width, or `<= 0` to inherit from `.cast-format`.
     */
    CastAppProcessor (const jam::File& documentFileToUse,
                      bool shouldSkipFormatToUse,
                      const jam::String& outputDirectoryToUse,
                      const jam::String& toolchainArgumentToUse,
                      int lineWrapToUse);

    /** @brief Stops background jobs and releases terminal resources. */
    ~CastAppProcessor() override;

    /** @brief Loads `~/.config/cast/` overlays, seeds initial header/footer state, and starts `console`. */
    void prepare() override;

    /** @brief Joins worker jobs, detaches listeners, and closes `console`. */
    void releaseResources() override;

    /** @brief Returns the owned `CastModel`. */
    jam::Model& getModel() noexcept override;

    /** @brief Creates the root `CastView`. */
    std::unique_ptr<jam::Component> createView() override;

    /** @brief Closes active PTY sessions, publishes `Id::exitCode`, and requests application exit. */
    void systemRequestedQuit() override;

    /** @brief Returns `console.userInterfaceGetters` for `jam::ConsoleView`. */
    jam::TerminalProcessor::Getters& getConsoleGetters() noexcept;

    /** @brief Returns `console.chainEvents` for `jam::ConsoleView`. */
    jam::Registry::Events& getConsoleEvents() noexcept;

    /** @brief Reloads `~/.config/cast/` keybindings and theme overlays into `CastModel`. */
    void reloadConfig();

    /**
     * @brief Reports whether @p commandId is currently active.
     * @param commandId  Key of `map::CommandId`.
     * @return True when the command can be performed in the current run state.
     */
    bool isCommandActive (jam::CommandID commandId) const;

    /**
     * @brief Executes @p commandId when registered.
     * @param commandId  Key of `map::CommandId`.
     */
    void perform (jam::CommandID commandId);

private:
    /** @brief Stops queued jobs, resets the console, pending rows and run counters, and queues `prepareManifest()` on `pool`. */
    void startRun();

    /**
     * @brief Formats and generates the manifest on the worker thread, then collects its matched `## toolchain` rows.
     *
     * Publishes `preparedResult` and triggers an async update, unless the run was cancelled.
     */
    void prepareManifest();

    /** @brief Shows the project name in the header; prints the preparation failure, or starts the first toolchain row. */
    void startToolchain();

    /** @brief Runs the first pending toolchain row in `console`, or finishes the run when no row is pending. */
    void runNextRow();

    /** @brief Closes the exited row, records its exit code and status, drops the remaining rows on failure, and runs the next row. */
    void advanceToolchain();

    /** @brief Counts the warnings and errors that the run wrote to the console, publishes them, and presents the result. */
    void finishRun();

    /**
     * @brief Quits when `Id::closeWhenFinished` is set and the run is clean; otherwise prints the done or failed line.
     * @param exitCode       Exit code of the last toolchain row.
     * @param totalWarnings  Warnings counted in the run output.
     * @param totalErrors    Errors counted in the run output.
     */
    void presentFinishResult (int exitCode, int32_t totalWarnings, int32_t totalErrors);

    /** @brief Stops the worker job and the running row, prints the aborted line, and publishes a failed result. */
    void cancelRun();

    /** @brief Publishes the status text (working directory and diagnostic counts) and the footer text for the run state. */
    void setHeaderAndFooter();

    /** @brief Adds the quit, cancel and rerun actions to `commands`. */
    void registerCommands();

    /** @brief Starts the first run on the first update; starts the toolchain on each later update once preparation is done. */
    void handleAsyncUpdate() override;

    /**
     * @brief Advances the toolchain when a console shell exits; triggers the first run when the console has a valid size.
     * @param tree      Changed properties tree.
     * @param property  Changed property.
     */
    void propertyChanged (jam::Properties& tree, const jam::Identifier& property) override;

    /**
     * @brief Returns the full path of @p directory, with the home directory replaced by `text::Tokens::homePrefix`.
     * @param directory  Directory to show.
     * @return Path text for the status line.
     */
    static jam::String getDisplayPath (const jam::File& directory);

    /** @brief One worker thread: manifest preparation runs one at a time. */
    static constexpr int numWorkerThreads { 1 };
    /** @brief Time to wait for the worker job to stop, in milliseconds. */
    static constexpr int jobStopTimeoutMs { 2000 };
    /** @brief `Id::progress` value when no row reports progress. */
    static constexpr float noProgress { -1.0f };

    /** @brief Manifest file. */
    const jam::File documentFile;
    /** @brief True when `--no-format` skips `Processor::format()`. */
    const bool shouldSkipFormat;
    /** @brief Output directory override, or empty for the manifest directory. */
    const jam::String outputDirectory;
    /** @brief Selected toolchain argument, or empty for the default rows. */
    const jam::String toolchainArgument;
    /** @brief Explicit `--line-wrap` width, or `<= 0` to use `.cast-format`. */
    const int lineWrap;
    /** @brief Properties type of the cast run state. */
    const jam::Identifier castTag { jam::Identifier::toType (Id::cast) };
    /** @brief Properties type of the console state. */
    const jam::Identifier consoleTag { jam::Identifier::toType (Id::console) };
    /** @brief Model of the run state, configuration and console. */
    jam::SharedInstance<CastModel> model { std::in_place };
    /** @brief Runs each toolchain row in a PTY and keeps the console history. */
    jam::RunProcessor console { *model, Id::console };
    /** @brief Worker pool that runs `prepareManifest()`. */
    jam::ThreadPool pool { numWorkerThreads };
    /** @brief Result of the last preparation, read by `startToolchain()`. */
    jam::Result preparedResult { jam::Result::ok() };
    /** @brief Project name of the prepared manifest. */
    jam::String preparedProjectName;
    /** @brief Commands of the toolchain rows that have not run. */
    jam::Strings pendingPrograms;
    /** @brief Flags of the toolchain rows that have not run. */
    jam::Strings pendingFlags;
    /** @brief Working directories of the toolchain rows that have not run. */
    jam::Strings pendingDirectories;
    /** @brief Console line where the current run starts; `finishRun()` counts diagnostics from it. */
    int64_t runStartLine { 0 };
    /** @brief Console line of the running row's echo, or `jam::ConsoleView::noCommandLine`. */
    int activeCommandLine { jam::ConsoleView::noCommandLine };
    /** @brief Set by the worker when `preparedResult` is ready. */
    std::atomic<bool> isPrepared { false };
    /** @brief Tells the worker to discard its result. */
    std::atomic<bool> isCancelled { false };
    /** @brief True after the first run starts. */
    bool hasStarted { false };
    /** @brief Actions keyed by `map::CommandId`. */
    jam::Function::Map<jam::CommandID, jam::Function::pointerCapacity, void ()> commands;

    JAM_DECLARE_NON_COPYABLE (CastAppProcessor)
};

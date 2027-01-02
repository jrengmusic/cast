/**
 * @file CastAppProcessor.h
 * @brief `jam::TerminalAppProcessor` orchestrating asynchronous codegen and PTY toolchain execution.
 */

#pragma once
#include <jam.h>
#include "generated/Generated.h"
#include "CastModel.h"
#include "Processor.h"

/**
 * @class CastAppProcessor
 * @brief Orchestrates manifest preparation on a worker thread and sequential `## toolchain` PTY runs for the TUI.
 *
 * Exists so the terminal UI stays responsive while `Processor` parses, formats, and writes manifest
 * outputs, and while external build tools (`cmake`, `ninja`, `makensis`) stream output and Ninja
 * `[n/N]` progress. Manifest preparation runs on a single-thread `jam::ThreadPool` and hands its
 * result back to the message thread through `jam::AsyncUpdater`. Toolchain rows then execute one at
 * a time inside `jam::RunProcessor`, updating `CastModel` atomic parameters for live progress and
 * final warning/error counts. When `closeWhenFinished` is enabled and a run finishes with exit code
 * `0`, zero warnings, and zero errors, the processor exits automatically; otherwise it holds the
 * console open for inspection, cancellation, or rerun.
 *
 * Constructed exclusively by `CastApplication::createProcessor()` on the message thread. For
 * headless CLI builds use `Processor` + `Toolchain`, and for stdio JSON-RPC builds use `ToolServer`.
 *
 * @code{.cpp}
 * auto processor { std::make_unique<CastAppProcessor> (manifestFile, false, jam::String {}, jam::String {}, 0) };
 * processor->prepare();
 * auto rootView { processor->createView() };
 * @endcode
 *
 * @see CastApplication, CastModel, CastView, Processor
 */
class CastAppProcessor
    : public jam::TerminalAppProcessor
    , private jam::Properties::Listener
    , private jam::AsyncUpdater
{
public:
    /**
     * @brief Constructs the TUI processor for one manifest run and registers `quit`, `cancel`, and `rerun` commands.
     *
     * @param documentFileToUse       Validated manifest file to format, generate, and build.
     * @param shouldSkipFormatToUse   True when `--no-format` skips `Processor::format()`.
     * @param outputDirectoryToUse    Output directory override, or empty for the manifest parent directory.
     * @param toolchainArgumentToUse  Selected `## toolchain` group name, or empty for default rows.
     * @param lineWrapToUse           Positive `--line-wrap` override, or `0` or negative to inherit `.cast-format`.
     */
    CastAppProcessor (const jam::File& documentFileToUse,
                      bool shouldSkipFormatToUse,
                      const jam::String& outputDirectoryToUse,
                      const jam::String& toolchainArgumentToUse,
                      int lineWrapToUse);

    /** @brief Cancels in-flight jobs, closes the PTY runner, and detaches model listeners via `releaseResources()`. */
    ~CastAppProcessor() override;

    /**
     * @brief Loads `~/.config/cast/` user overlays, seeds header/footer properties, and prepares `jam::RunProcessor`.
     *
     * Must run on the message thread before the window becomes visible. The first build starts once
     * the PTY reports a valid terminal `winsize` in `propertyChanged()`.
     */
    void prepare() override;

    /**
     * @brief Signals cancellation, drains the worker pool, detaches listeners, and closes `console`.
     *
     * Safe to call on teardown before destruction so background threads cannot touch destroyed members.
     */
    void releaseResources() override;

    /**
     * @brief Provides the shared `CastModel` state container to `jam::TerminalApp` and `CastView`.
     *
     * @return Reference to the owned `CastModel` instance, valid for the lifetime of this processor.
     */
    jam::Model& getModel() noexcept override;

    /**
     * @brief Materializes the stateless root `CastView` bound to this processor and its console streams.
     *
     * @return Newly allocated `CastView` transferred to the `jam::TerminalWindow` host.
     */
    std::unique_ptr<jam::Component> createView() override;

    /**
     * @brief Closes any active PTY child, records `Id::exitCode` on `jam::ApplicationBase`, and quits the loop.
     */
    void systemRequestedQuit() override;

    /**
     * @brief Exposes read-side terminal getters from `console` so `CastView` can wire `jam::ConsoleView`.
     *
     * @return Reference to `console.userInterfaceGetters`, valid for the lifetime of this processor.
     */
    jam::TerminalProcessor::Getters& getConsoleGetters() noexcept;

    /**
     * @brief Exposes console chain events so `jam::ConsoleView` receives scroll, repaint, and selection callbacks.
     *
     * @return Reference to `console.chainEvents`, valid for the lifetime of this processor.
     */
    jam::Registry::Events& getConsoleEvents() noexcept;

    /**
     * @brief Re-reads `~/.config/cast/settings.md` and `theme.md` onto `CastModel` when `CastView` detects an edit.
     */
    void reloadConfig();

    /**
     * @brief Reports whether @p commandId is currently enabled in the TUI command manager.
     *
     * `rerun` is active only when `Id::isRunning` is `0`; `quit` and `cancel` remain active in all states.
     *
     * @param commandId Command identifier from `map::CommandId`.
     * @return True when @p commandId is registered and permitted in the current run state.
     */
    bool isCommandActive (jam::CommandID commandId) const;

    /**
     * @brief Dispatches @p commandId through `commands` on the message thread.
     *
     * @param commandId Command identifier from `map::CommandId` (`quit`, `cancel`, or `rerun`).
     */
    void perform (jam::CommandID commandId);

private:
    /** @brief Cancels any prior job, resets console history and diagnostic counters, and queues `prepareManifest()` on `pool`. */
    void startRun();

    /**
     * @brief Worker-thread job that formats origin tables, writes generated files, and collects matched `## toolchain` rows.
     *
     * Stores `preparedResult` and `preparedProjectName` before setting `isPrepared` with release
     * ordering and triggering `AsyncUpdater`, unless `isCancelled` was raised.
     */
    void prepareManifest();

    /** @brief Publishes the prepared project title on the message thread and either prints a fatal diagnostic or starts row 0. */
    void startToolchain();

    /** @brief Pops and launches the next pending `## toolchain` command in `console`, or calls `finishRun()` when empty. */
    void runNextRow();

    /** @brief Reaps the exited PTY child, marks its command header succeeded or failed, aborts remaining rows on non-zero exit, and advances. */
    void advanceToolchain();

    /** @brief Scans console lines since `runStartLine` for compiler/linker warnings and errors, updates `CastModel`, and presents completion. */
    void finishRun();

    /**
     * @brief Auto-closes the window on clean success when `Id::closeWhenFinished` is active, or appends the completion banner.
     *
     * @param exitCode      Exit status of the last executed toolchain row (`0` on success).
     * @param totalWarnings Total warning diagnostics counted across console output lines of this run.
     * @param totalErrors   Total error diagnostics counted across console output lines of this run.
     */
    void presentFinishResult (int exitCode, int32_t totalWarnings, int32_t totalErrors);

    /** @brief Cancels worker preparation, terminates any active PTY child, records an aborted error state, and refreshes labels. */
    void cancelRun();

    /** @brief Formats the working directory, diagnostic summary, and keybinding hint into `Id::status` and `Id::footer`. */
    void setHeaderAndFooter();

    /** @brief Populates `commands` with `quit`, `cancel` (abort while running, quit while idle), and `rerun` actions. */
    void registerCommands();

    /** @brief Message-thread callback starting the initial run after terminal sizing or transitioning from worker preparation to toolchain PTYs. */
    void handleAsyncUpdate() override;

    /**
     * @brief Reacts to `console` subtree property notifications for PTY shell exits and initial terminal `winsize`.
     *
     * @param tree     Modified `jam::Properties` subtree.
     * @param property Identifier of the changed property (`Id::numShellExits` or `Id::winsize`).
     */
    void propertyChanged (jam::Properties& tree, const jam::Identifier& property) override;

    /**
     * @brief Formats @p directory for the top-right status label, substituting `~` for the user home prefix.
     *
     * @param directory Directory whose full path is displayed.
     * @return Display path string with `~` home abbreviation when applicable.
     */
    static jam::String getDisplayPath (const jam::File& directory);

    /** @brief Single worker thread capacity serializing manifest preparation runs. */
    static constexpr int numWorkerThreads { 1 };
    /** @brief Millisecond timeout when joining an active `prepareManifest()` job during cancellation or shutdown. */
    static constexpr int jobStopTimeoutMs { 2000 };
    /** @brief Sentinel stored in `Id::progress` when no `[n/N]` progress bar should be drawn. */
    static constexpr float noProgress { -1.0f };

    /** @brief Manifest file under execution. */
    const jam::File documentFile;
    /** @brief True when `--no-format` skips `Processor::format()`. */
    const bool shouldSkipFormat;
    /** @brief Output directory override, or empty for the manifest parent directory. */
    const jam::String outputDirectory;
    /** @brief Selected `--<arg>` toolchain group, or empty for default rows. */
    const jam::String toolchainArgument;
    /** @brief Positive `--line-wrap` width override, or `0` or negative to inherit `.cast-format`. */
    const int lineWrap;
    /** @brief Root `Properties` type identifier for `cast` run parameters. */
    const jam::Identifier castTag { jam::Identifier::toType (Id::cast) };
    /** @brief Child `Properties` type identifier for `console` PTY state. */
    const jam::Identifier consoleTag { jam::Identifier::toType (Id::console) };
    /** @brief Shared `CastModel` owning all TUI parameters, console state, and user config trees. */
    jam::SharedInstance<CastModel> model { std::in_place };
    /** @brief PTY command runner streaming child output into `console` history. */
    jam::RunProcessor console { *model, Id::console };
    /** @brief Single-thread worker pool running `prepareManifest()` off the message thread. */
    jam::ThreadPool pool { numWorkerThreads };
    /** @brief Result written by `prepareManifest()` and consumed by `startToolchain()` after `isPrepared` acquire. */
    jam::Result preparedResult { jam::Result::ok() };
    /** @brief Project name extracted during `prepareManifest()` for the pane top-left title. */
    jam::String preparedProjectName;
    /** @brief Queued executable names for remaining `## toolchain` rows of the current run. */
    jam::Strings pendingPrograms;
    /** @brief Queued flag strings paired by index with `pendingPrograms`. */
    jam::Strings pendingFlags;
    /** @brief Queued working directory paths paired by index with `pendingPrograms`. */
    jam::Strings pendingDirectories;
    /** @brief Starting console line index of the active run for `finishRun()` diagnostic scanning. */
    int64_t runStartLine { 0 };
    /** @brief Console line index of the currently running command echo, or `jam::ConsoleView::noCommandLine`. */
    int activeCommandLine { jam::ConsoleView::noCommandLine };
    /** @brief Release/acquire handoff flag set when `prepareManifest()` finishes populating `preparedResult`. */
    std::atomic<bool> isPrepared { false };
    /** @brief Cancellation flag telling an in-flight `prepareManifest()` worker to discard its output. */
    std::atomic<bool> isCancelled { false };
    /** @brief Latches true once the initial terminal `winsize` triggers the first `startRun()`. */
    bool hasStarted { false };
    /** @brief Fixed-signature dispatch map binding `map::CommandId` ordinals to message-thread handlers. */
    jam::Function::Map<jam::CommandID, jam::Function::pointerCapacity, void ()> commands;

    JAM_DECLARE_NON_COPYABLE (CastAppProcessor)
};

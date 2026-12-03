/**
 * @file CastAppProcessor.h
 * @brief `jam::TerminalAppProcessor` orchestrating manifest formatting, codegen, and PTY toolchain runs.
 */

#pragma once
#include <JuceHeader.h>
#include "generated/Generated.h"
#include "CastModel.h"
#include "CastConsoleDocument.h"
#include "Processor.h"

/**
 * @class CastAppProcessor
 * @brief Runs CAST manifest preparation on a single-thread `juce::ThreadPool`, executes matched
 *        `## toolchain` rows sequentially inside `jam::RunProcessor`, tracks `[n/N]` build progress
 *        and diagnostic counts, and auto-exits on clean success or holds open on warnings/errors.
 */
class CastAppProcessor
    : public jam::TerminalAppProcessor
    , private juce::ValueTree::Listener
    , private juce::AsyncUpdater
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
    CastAppProcessor (const juce::File& documentFileToUse,
                      bool shouldSkipFormatToUse,
                      const juce::String& outputDirectoryToUse,
                      const juce::String& toolchainArgumentToUse,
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
    std::unique_ptr<juce::Component> createView() override;

    /** @brief Closes active PTY sessions, publishes `Id::exitCode`, and requests application exit. */
    void systemRequestedQuit() override;

    /** @brief Returns `console.userInterfaceGetters` for `jam::ConsoleView`. */
    jam::Registry::Getters& getConsoleGetters() noexcept;

    /** @brief Returns `console.chainEvents` for `jam::ConsoleView`. */
    jam::Registry::Events& getConsoleEvents() noexcept;

    /** @brief Reloads `~/.config/cast/` keybindings and theme overlays into `CastModel`. */
    void reloadConfig();

    /**
     * @brief Reports whether @p commandId is currently active.
     * @param commandId  Key of `map::CommandId`.
     * @return True when the command can be performed in the current run state.
     */
    bool isCommandActive (juce::CommandID commandId) const;

    /**
     * @brief Executes @p commandId when registered.
     * @param commandId  Key of `map::CommandId`.
     */
    void perform (juce::CommandID commandId);

private:
    void startRun();
    void prepareManifest();
    void startToolchain();
    void runNextRow();
    void advanceToolchain();
    void finishRun();
    void presentFinishResult (int exitCode, int32_t totalWarnings, int32_t totalErrors);
    void cancelRun();
    void setHeaderAndFooter();
    void registerCommands();
    void handleAsyncUpdate() override;
    void valueTreePropertyChanged (juce::ValueTree& tree, const juce::Identifier& property) override;
    static juce::String getDisplayPath (const juce::File& directory);

    static constexpr int numWorkerThreads { 1 };
    static constexpr int jobStopTimeoutMs { 2000 };
    static constexpr float noProgress { -1.0f };

    const juce::File documentFile;
    const bool shouldSkipFormat;
    const juce::String outputDirectory;
    const juce::String toolchainArgument;
    const int lineWrap;
    const juce::Identifier castTag { jam::Format::toType (Id::cast) };
    const juce::Identifier consoleTag { jam::Format::toType (Id::console) };
    jam::SharedInstance<CastModel> model { std::in_place };
    jam::RunProcessor console { *model, Id::console };
    juce::ThreadPool pool { numWorkerThreads };
    juce::Result preparedResult { juce::Result::ok() };
    juce::String preparedProjectName;
    juce::StringArray pendingPrograms;
    juce::StringArray pendingFlags;
    juce::StringArray pendingDirectories;
    int64_t runStartLine { 0 };
    int activeCommandLine { jam::TextEditor::noCommandLine };
    std::atomic<bool> isPrepared { false };
    std::atomic<bool> isCancelled { false };
    bool hasStarted { false };
    jam::Function::Map<juce::CommandID, jam::Function::pointerCapacity, void ()> commands;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (CastAppProcessor)
};

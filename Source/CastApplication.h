/**
 * @file CastApplication.h
 * @brief `jam::TerminalApp` host for interactive CAST toolchain runs.
 */

#pragma once
#include <JuceHeader.h>
#include "CastAppProcessor.h"

/**
 * @class CastApplication
 * @brief Launches `CastAppProcessor` inside a `jam::TerminalWindow` and sets `CAST_HEADLESS=1`
 *        in its child environment so nested `cast` invocations stay headless.
 */
class CastApplication : public jam::TerminalApp
{
public:
    /** @brief Parameters forwarded from CLI parsing to an interactive TUI run. */
    struct LaunchOptions
    {
        juce::File documentFile;
        bool shouldSkipFormat { false };
        juce::String outputDirectory;
        juce::String toolchainArgument;
        int lineWrap { 0 };
    };

    /**
     * @brief Constructs the terminal application with @p optionsToUse.
     * @param optionsToUse  Validated manifest path and CLI flags.
     */
    explicit CastApplication (LaunchOptions optionsToUse);

    /** @brief Default destructor. */
    ~CastApplication() override = default;

    /** @brief Returns whether the `CAST_HEADLESS` environment variable disables nested TUI launches. */
    static bool isHeadlessEnvironment() noexcept;

    /** @brief Returns whether `stdin` is a TTY and `CAST_HEADLESS` is unset. */
    static bool isInteractiveInput() noexcept;

    /**
     * @brief Enters the JUCE application loop for one interactive CAST TUI run.
     * @param argc     CLI argument count.
     * @param argv     CLI argument vector.
     * @param options  Validated launch options for `CastAppProcessor`.
     * @return Process exit code reported by `CastAppProcessor`.
     */
    static int run (int argc, char* argv[], LaunchOptions options);

    /** @brief Returns `ProjectInfo::projectName`. */
    const juce::String getApplicationName() override;

    /** @brief Returns `ProjectInfo::versionString`. */
    const juce::String getApplicationVersion() override;

protected:
    bool shouldRunWindow (const juce::StringArray& arguments) const override;
    void prepareEnvironment() override;
    std::unique_ptr<jam::TerminalAppProcessor> createProcessor() override;
    int runCommandLine (const juce::StringArray& arguments) override;

private:
    const LaunchOptions options;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (CastApplication)
};

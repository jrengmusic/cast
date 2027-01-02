/**
 * @file CastApplication.h
 * @brief `jam::TerminalApp` host for interactive CAST TUI manifest runs.
 */

#pragma once
#include <jam.h>
#include "CastAppProcessor.h"

/**
 * @class CastApplication
 * @brief Hosts `CastAppProcessor` inside a `jam::TerminalWindow` when both standard streams are terminals.
 *
 * Exists to wrap full manifest builds (`cast <manifest>`) in an interactive terminal user interface
 * while keeping nested or redirected runs headless. Before launching the processor,
 * `prepareEnvironment()` sets `CAST_HEADLESS=1` in the process environment so any child `cast`
 * spawned by a `## toolchain` row runs headless instead of opening a second TUI on the same TTY.
 *
 * Call `isInteractiveInput()` and `jam::TerminalApp::isTerminalOutput()` from `main()` before
 * entering `CastApplication::run()`. Use `CastApplication` only for interactive manifest builds;
 * non-interactive CLI lanes run directly in `main()`, and `cast --mcp` runs `ToolServer`.
 *
 * @code{.cpp}
 * if (CastApplication::isInteractiveInput() and jam::TerminalApp::isTerminalOutput())
 *     return CastApplication::run (argc, argv, manifestFile, false, {}, {}, 0);
 * @endcode
 *
 * @see CastAppProcessor, CastView, ToolServer
 */
class CastApplication : public jam::TerminalApp
{
public:
    /**
     * @brief Captures the validated manifest path and CLI options for the TUI session.
     *
     * @param documentFileToUse       Validated manifest file to format, generate, and build.
     * @param shouldSkipFormatToUse   True when `--no-format` skips origin Markdown formatting.
     * @param outputDirectoryToUse    Explicit output directory path, or empty to use the manifest parent directory.
     * @param toolchainArgumentToUse  Toolchain group selector without leading `--`, or empty for default rows.
     * @param lineWrapToUse           Positive `--line-wrap` column override, or `0` to inherit `.cast-format`.
     */
    CastApplication (const jam::File& documentFileToUse, bool shouldSkipFormatToUse, const jam::String& outputDirectoryToUse, const jam::String& toolchainArgumentToUse, int lineWrapToUse);

    /** @brief Destroys the application host after `jam::ApplicationBase` tears down the window and processor. */
    ~CastApplication() override = default;

    /**
     * @brief Checks whether `CAST_HEADLESS` is set to a non-empty value in the process environment.
     *
     * Prevents nested `cast` invocations inside `## toolchain` rows and automated test suites from
     * attaching to the controlling terminal.
     *
     * @return True when `CAST_HEADLESS` is defined and non-empty; false otherwise.
     */
    static bool isHeadlessEnvironment() noexcept;

    /**
     * @brief Checks whether standard input is an interactive terminal and `CAST_HEADLESS` is unset.
     *
     * Combine with `jam::TerminalApp::isTerminalOutput()` in `main()` to decide between TUI mode
     * and headless stream mode, or check alone when rejecting piped input on manifest lanes.
     *
     * @return True when `stdin` is a TTY and `isHeadlessEnvironment()` is false.
     */
    static bool isInteractiveInput() noexcept;

    /**
     * @brief Instantiates `CastApplication` and runs the `jam::ApplicationBase::main` event loop.
     *
     * Must be called on the main thread only after verifying interactive terminal input and output.
     *
     * @param argc              Process argument count forwarded to `jam::ApplicationBase::main`.
     * @param argv              Process argument vector forwarded to `jam::ApplicationBase::main`.
     * @param documentFile      Validated manifest file to execute.
     * @param shouldSkipFormat  True when `--no-format` skips origin Markdown formatting.
     * @param outputDirectory   Output directory override, or empty for the manifest directory.
     * @param toolchainArgument Toolchain selector word, or empty for default rows.
     * @param lineWrap          Positive `--line-wrap` column width, or `0` to inherit `.cast-format`.
     * @return Process exit code published by `CastAppProcessor` (`0` on clean build, non-zero on failure or abort).
     */
    static int run (int argc, char* argv[], const jam::File& documentFile, bool shouldSkipFormat, const jam::String& outputDirectory, const jam::String& toolchainArgument, int lineWrap);

    /**
     * @brief Supplies the canonical product name to `jam::ApplicationBase`.
     *
     * @return `ProjectInfo::projectName` (`"cast"`).
     */
    const jam::String getApplicationName() override;

    /**
     * @brief Supplies the canonical product version to `jam::ApplicationBase`.
     *
     * @return `ProjectInfo::versionString`.
     */
    const jam::String getApplicationVersion() override;

protected:
    /**
     * @brief Confirms to `jam::TerminalApp` that the interactive terminal window should open.
     *
     * @param arguments Parsed CLI arguments supplied by `jam::TerminalApp`; unused because `main()` pre-parses flags.
     * @return True when both standard input and standard output are terminals and `CAST_HEADLESS` is unset.
     */
    bool shouldRunWindow (const jam::Strings& arguments) const override;

    /**
     * @brief Exports `CAST_HEADLESS=1` into the process environment before any child toolchain process starts.
     */
    void prepareEnvironment() override;

    /**
     * @brief Creates the `CastAppProcessor` configured with this session's manifest and CLI options.
     *
     * Ownership transfers to `jam::TerminalApp` for the lifetime of the window loop.
     *
     * @return Newly constructed `CastAppProcessor` owning the session model, worker pool, and PTY runner.
     */
    std::unique_ptr<jam::TerminalAppProcessor> createProcessor() override;

    /**
     * @brief Unreachable command-line fallback required by `jam::TerminalApp`.
     *
     * `main()` dispatches headless CLI lanes directly and enters `CastApplication::run()` only when
     * `shouldRunWindow()` holds, so reaching this override triggers `EXPECT_FALSE`.
     *
     * @param arguments Unused CLI argument list.
     * @return `EXIT_FAILURE`.
     */
    int runCommandLine (const jam::Strings& arguments) override;

private:
    /** @brief Validated manifest file passed to `CastAppProcessor`. */
    const jam::File documentFile;
    /** @brief True when `--no-format` suppresses the Markdown format pass. */
    const bool shouldSkipFormat;
    /** @brief Explicit output directory override, or empty for the manifest directory. */
    const jam::String outputDirectory;
    /** @brief Selected `## toolchain` argument group, or empty for default rows. */
    const jam::String toolchainArgument;
    /** @brief Positive `--line-wrap` width override, or `0` or negative to inherit `.cast-format`. */
    const int lineWrap;

    JAM_DECLARE_NON_COPYABLE (CastApplication)
};

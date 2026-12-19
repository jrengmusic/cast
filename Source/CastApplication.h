/**
 * @file CastApplication.h
 * @brief `jam::TerminalApp` host for interactive CAST toolchain runs.
 */

#pragma once
#include <jam.h>
#include "CastAppProcessor.h"

/**
 * @class CastApplication
 * @brief Runs `CastAppProcessor` in a `jam::TerminalWindow` when input and output are
 *        terminals. Before the run, it sets `CAST_HEADLESS` in the process environment, so
 *        each nested `cast` that a toolchain row starts runs headless.
 */
class CastApplication : public jam::TerminalApp
{
public:
    /**
     * @brief Constructs the terminal application with the validated manifest path and CLI flags.
     * @param documentFileToUse       Validated manifest path.
     * @param shouldSkipFormatToUse   Whether the format pass is skipped.
     * @param outputDirectoryToUse    Output directory of the run.
     * @param toolchainArgumentToUse  Toolchain selector argument.
     * @param lineWrapToUse           Line-wrap width.
     */
    CastApplication (const jam::File& documentFileToUse, bool shouldSkipFormatToUse, const jam::String& outputDirectoryToUse, const jam::String& toolchainArgumentToUse, int lineWrapToUse);

    /** @brief Default destructor. */
    ~CastApplication() override = default;

    /** @brief Returns true when the `CAST_HEADLESS` environment variable is set and not empty. */
    static bool isHeadlessEnvironment() noexcept;

    /** @brief Returns true when `stdin` is a terminal and the environment is not headless. */
    static bool isInteractiveInput() noexcept;

    /**
     * @brief Enters `jam::ApplicationBase::main` for one interactive CAST TUI run.
     * @param argc                    CLI argument count.
     * @param argv                    CLI argument vector.
     * @param documentFile            Validated manifest path for `CastAppProcessor`.
     * @param shouldSkipFormat        Whether the format pass is skipped.
     * @param outputDirectory         Output directory of the run.
     * @param toolchainArgument       Toolchain selector argument.
     * @param lineWrap                Line-wrap width.
     * @return Process exit code reported by `CastAppProcessor`.
     */
    static int run (int argc, char* argv[], const jam::File& documentFile, bool shouldSkipFormat, const jam::String& outputDirectory, const jam::String& toolchainArgument, int lineWrap);

    /** @brief Returns `ProjectInfo::projectName`. */
    const jam::String getApplicationName() override;

    /** @brief Returns `ProjectInfo::versionString`. */
    const jam::String getApplicationVersion() override;

protected:
    /**
     * @brief Returns true when input and output are terminals and the environment is not headless.
     * @param arguments  Command-line arguments; not read.
     * @return True to run the TUI window.
     */
    bool shouldRunWindow (const jam::Strings& arguments) const override;

    /** @brief Sets `CAST_HEADLESS` through `Toolchain::setHeadless()`, so each nested `cast` runs headless. */
    void prepareEnvironment() override;

    /** @brief Creates the `CastAppProcessor` for the manifest and flags of this run. */
    std::unique_ptr<jam::TerminalAppProcessor> createProcessor() override;

    /**
     * @brief Never called: `main()` calls `run()` only when `shouldRunConsole()` is true.
     * @param arguments  Command-line arguments; not read.
     * @return `EXIT_FAILURE`, after the assertion fails.
     */
    int runCommandLine (const jam::Strings& arguments) override;

private:
    /** @brief Manifest file. */
    const jam::File documentFile;
    /** @brief True when `--no-format` skips the format pass. */
    const bool shouldSkipFormat;
    /** @brief Output directory override, or empty for the manifest directory. */
    const jam::String outputDirectory;
    /** @brief Selected toolchain argument, or empty for the default rows. */
    const jam::String toolchainArgument;
    /** @brief Explicit `--line-wrap` width, or `<= 0` to use `.cast-format`. */
    const int lineWrap;

    JAM_DECLARE_NON_COPYABLE (CastApplication)
};

#pragma once
#include <jam.h>
#include "generated/Generated.h"

/**
 * @struct Toolchain
 * @brief Tokenizes the cells of a @c ## toolchain row into an argv array
 *        and runs child processes.
 *
 * Toolchain keeps no state.
 */
struct Toolchain
{
    /**
     * @brief Tokenizes @p command and @p flag into one argv array.
     *
     * The @p flag text splits on white space. A span in double quotes stays
     * one argument. The function removes the quote marks and drops empty
     * tokens. The @p command text is not split.
     *
     * @param command The toolchain row's own @c command, placed at
     *                argument index zero.
     * @param flag    The toolchain row's own @c flag, tokenized after
     *                @p command.
     * @returns @p command followed by the arguments of @p flag.
     */
    static jam::Strings getToolchainArguments (std::string_view command, std::string_view flag);

    /**
     * @brief Runs @p arguments as a child process in @p workingDirectory,
     *        streaming its output to stdout and blocking until it exits.
     *
     * @param arguments        The process argv, index zero the executable.
     * @param workingDirectory The folder the child process runs in.
     * @param diagnosticLine   The command line named in a failure, when the
     *                         process exits non-zero.
     * @param depth            Nesting depth used to prefix output lines with tree guides.
     * @returns jam::Result::ok() when the process exits zero, or a
     *          failure naming @p diagnosticLine.
     */
    static jam::Result runProcess (const jam::Strings& arguments, const jam::File& workingDirectory, std::string_view diagnosticLine, int depth = 0);

    /**
     * @brief Returns the current toolchain nesting depth from the `CAST_DEPTH` environment variable.
     * @returns Non-negative nesting depth (`0` when unset or invalid).
     */
    static int getDepth() noexcept;

    /**
     * @brief Stores @p depth (clamped to zero or greater) in the `CAST_DEPTH` environment variable.
     * @param depth  Nesting depth to publish to child processes.
     */
    static void setDepth (int depth);

    /**
     * @brief Returns the terminal width for child processes from the `CAST_COLS` environment variable.
     * @returns The width, or `defaultCols` when unset or not positive.
     */
    static int getCols() noexcept;

    /**
     * @brief Stores @p cols (clamped to `minChildCols` or greater) in the `CAST_COLS` environment variable.
     * @param cols  Terminal width to publish to child processes.
     */
    static void setCols (int cols);

    /** @brief Sets the CAST_HEADLESS environment variable to enable headless mode. */
    static void setHeadless();

    /**
     * @brief Builds the box-drawing tree guide prefix for @p depth nesting levels.
     * @param depth  Number of nesting levels.
     * @returns UTF-8 prefix string of repeated vertical guide units.
     */
    static jam::String getTreeGuide (int depth);

    /**
     * @brief Formats an echoed command line prefixed with the tree guide for @p depth and prompt marker.
     * @param depth        Number of nesting levels.
     * @param commandLine  Command string to echo.
     * @returns Formatted UTF-8 echo line.
     */
    static jam::String getEchoLine (int depth, std::string_view commandLine);

    JAM_DECLARE_NON_COPYABLE (Toolchain)
};

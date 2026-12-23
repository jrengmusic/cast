#pragma once
#include <jam.h>
#include "generated/Generated.h"

/**
 * @struct Toolchain
 * @brief The rules that make a toolchain row run the same way at each nesting level.
 *
 * A toolchain row can start `cast` again, directly or through CMake, and that run
 * can start one more. No level knows how many levels are above it. Each level
 * therefore does only its own part: it adds one tree guide to the output of its
 * child, and it tells the child its depth and width through the environment. The
 * complete hierarchy on the screen is the sum of these parts, so the depth has no
 * limit and no other program between two levels must cooperate.
 *
 * The state between two levels is the environment of the child process. Toolchain
 * itself keeps none.
 */
struct Toolchain
{
    /**
     * @brief Gives the argv of a toolchain row.
     *
     * A row holds its flags as one text, because the author writes them as on a
     * command line. A path or a definition can contain a space, so double quotes
     * keep a span together. The marks are syntax of the row and not part of the
     * value: `-DNAME="a b"` must reach the program as `-DNAME=a b`.
     *
     * @param command The @c command cell. It is a program name or path, so a space
     *                in it does not split it.
     * @param flag    The @c flag cell.
     * @returns The program at index zero, then its arguments with no quote marks.
     */
    static jam::Strings getToolchainArguments (std::string_view command, std::string_view flag);

    /**
     * @brief Gives the flag text that a pseudo-terminal splits back into @p arguments.
     *
     * jam::TerminalTTY::open() takes one text and splits it on white space. A plain
     * join would lose the borders of an argument that contains a space, and an
     * empty argument would disappear. Only these two get quote marks. The others
     * stay as they are, because a mark before a backslash at the end of a Windows
     * path would change the argument.
     *
     * Use it wherever an argv goes to a pseudo-terminal: in runProcess() and in the
     * console of the TUI. One rule for both makes a row run the same in each.
     *
     * @param arguments The argv of getToolchainArguments(). Index zero is the
     *                  program and is not part of the text.
     * @returns The arguments after the program, in one text.
     */
    static jam::String getFlagText (const jam::Strings& arguments);

    /**
     * @brief Runs a child process and shows its output below the tree guide of this level.
     *
     * The child runs in a pseudo-terminal and not in a pipe. Compilers and build
     * tools then keep their colours and their progress lines, and they write each
     * line at once.
     *
     * A pseudo-terminal ends each line with a carriage return and a newline. At N
     * levels the text passes N pseudo-terminals, and each one adds one more carriage
     * return. A terminal emulator that counts them shows empty lines. This function
     * therefore gives the line end back as the child wrote it. A carriage return
     * with no newline is a progress line that the child draws again, so it passes,
     * and the guide follows it.
     *
     * The child gets its depth, its width and the headless mark in its own
     * environment. The environment of this process does not change, so rows that
     * run one after the other all start from the same values.
     *
     * The call blocks until the child exits, because a row can depend on the files
     * of the row before it.
     *
     * @param arguments        The argv, with the program at index zero.
     * @param workingDirectory The folder that the child starts in.
     * @param diagnosticLine   The command as the author wrote it. A failure names it,
     *                         so that the author can find the row.
     * @param depth            The depth of this level. The default is for a caller
     *                         whose output a parent `cast` already puts below a guide.
     * @returns jam::Result::ok() when the child exits with zero, or a failure that
     *          names @p diagnosticLine.
     */
    static jam::Result runProcess (const jam::Strings& arguments, const jam::File& workingDirectory, std::string_view diagnosticLine, int depth = 0);

    /**
     * @brief Tells how many `cast` runs are above this one.
     *
     * Read it to decide how to show output. A root run marks a command with the
     * prompt prefix. A nested run draws a tree guide.
     *
     * @returns Zero for a root run. Text in `CAST_DEPTH` that is not a positive
     *          number also gives zero, because a user can set the variable by hand.
     */
    static int getDepth() noexcept;

    /**
     * @brief Sets the depth that each later child of this process inherits.
     *
     * Only the TUI needs it. Its console starts the rows itself and does not go
     * through runProcess(), so the environment of the process is its only way to
     * tell a child that a parent exists. A headless run gives the value to each
     * child in runProcess().
     *
     * @param depth The depth of the children.
     */
    static void setDepth (int depth);

    /**
     * @brief Gives the number of columns that the output of this run can use.
     *
     * A nested run cannot ask its terminal alone: the guides of the levels above
     * take columns that only those levels know. The parent subtracts its own guide
     * and passes the rest, so each level reads a value that is already correct.
     *
     * @returns The columns from the parent, or a usual console width when no parent
     *          set them, as in a pipe or a log file.
     */
    static int getCols() noexcept;

    /**
     * @brief Sets the columns that each later child of this process inherits.
     *
     * The TUI calls it before each row and not one time at the start, because the
     * user can change the size of the window between two rows.
     *
     * @param cols The columns of the console.
     */
    static void setCols (int cols);

    /**
     * @brief Marks each later child of this process as headless.
     *
     * A child of the TUI also has a terminal on both sides. Without the mark it
     * would start a second TUI inside the first one.
     */
    static void setHeadless();

    /**
     * @brief Gives the guide that this level puts before each line of its output.
     *
     * The result is one unit at each depth above zero, and never one unit for each
     * level. The parent adds its own unit when it passes the text on. Two units
     * here would show the same level two times.
     *
     * The unit has the width of jam::ConsoleDocument::promptPrefix, so the text of
     * a nested run starts below the text of the command that started it.
     *
     * @param depth The depth of this level.
     * @returns The guide, or an empty text for a root run.
     */
    static jam::String getTreeGuide (int depth);

    /**
     * @brief Gives the line that shows a command before it runs.
     *
     * jam::ConsoleDocument finds a command by its look, because the console gets
     * only text. At the root, the mark is the prompt prefix, which the console
     * replaces with a status icon. Below a guide, the mark is bold text, because the
     * guide already uses the columns of the prefix.
     *
     * @param depth       The depth of this level.
     * @param commandLine The command as the author wrote it.
     * @returns The line with no line end, because the console and a stream end a
     *          line in different ways.
     */
    static jam::String getEchoLine (int depth, std::string_view commandLine);

    JAM_DECLARE_NON_COPYABLE (Toolchain)
};

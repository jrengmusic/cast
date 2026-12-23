#pragma once
#include <jam.h>
#include "generated/Generated.h"
#include "Model.h"
#include "Validator.h"
#include "Toolchain.h"
#include "Writer.h"
#include "JsonWriter.h"

/**
 * @struct Processor
 * @brief Owns the parsed Model, the pool of parsed template files in its
 *        TemplateDocument, and the Writer for one manifest, and drives
 *        generation, origin-file canonicalization, and the tables output
 *        through them.
 *
 * Processor parses the manifest and its declared template files once at
 * construction. generate() then validates the manifest and writes its
 * declared outputs; format() re-canonicalizes every origin file the
 * manifest declares, in parallel, write-if-different. getText() returns the
 * manifest origin's canonical text through a formatter, or its own tables as
 * JSON through a JsonWriter, and writes nothing. The toolchain rows run
 * through Toolchain.
 */
struct Processor
{
    /**
     * @brief Builds the Model from @p text and @p documentFile through
     *        Model::fromString, then the TemplateDocument over that Model, and
     *        the Writer that renders through both.
     *
     * @param text         The manifest text to parse.
     * @param documentFile The manifest file that @p text belongs to. Its parent
     *                     directory resolves every path the manifest declares,
     *                     and its file name is the manifest origin.
     * @param reflowWidths The style's own @c name/@c width pairs, stamped
     *                     onto the parsed Model at creation.
     */
    Processor (const jam::String& text, const jam::File& documentFile, jam::HashMap<jam::Identifier, double> reflowWidths);

    /**
     * @brief Validates the parsed manifest's full structure through
     *        Validator::isValid(), stamps every wrapper's chain through
     *        Model::addChains(), writes its declared outputs through the
     *        Writer, then runs every selected @c ## toolchain row through
     *        run().
     *
     * @param output             A path resolved against the manifest's own
     *                           directory, giving the directory every
     *                           declared output file is written under;
     *                           empty resolves to the manifest's own
     *                           directory.
     * @param toolchainArgument  The CLI-selected toolchain group, passed
     *                           through to run().
     * @returns jam::Result::ok() when validation, writes, and toolchain succeed, or the first failure.
     */
    jam::Result generate (const jam::String& output = {}, const jam::String& toolchainArgument = {});
    /**
     * @brief Validates the manifest, stamps chains, and writes declared outputs without running toolchain rows.
     * @param output  Output directory path relative to the manifest directory, or empty for the manifest directory.
     * @returns jam::Result::ok() when validation and all output writes succeed, or the first failure.
     */
    jam::Result generateOutputs (const jam::String& output = {});

    /**
     * @brief Invokes @p callback for every `## toolchain` row matching @p toolchainArgument.
     * @param toolchainArgument  Selected toolchain group argument, or empty for default rows.
     * @param callback           Visitor receiving verbatim `(command, flag, workingDirectory)` and returning `jam::Result`.
     * @returns jam::Result::ok() when all matched rows succeed, or the first callback/lookup failure.
     */
    jam::Result applyToolchainRows (const jam::String& toolchainArgument,
                                    const jam::FixedSizeFunction<jam::Function::pointerCapacity, jam::Result (const jam::String&, const jam::String&, const jam::File&)>& callback) const;

    /**
     * @brief Returns the unquoted `projectName` value from `## project info`, or the manifest filename if absent.
     * @returns Project display name.
     */
    jam::String getProjectName() const;

    /**
     * @brief Walks @p directory and its ancestors for the nearest `.cast-format` or `_cast-format` style file.
     * @param directory  Starting directory for the upward walk.
     * @returns Matching style file, or an empty `jam::File` when none exists.
     */
    static jam::File getNearestStyleFile (const jam::File& directory);

    /**
     * @brief Re-canonicalizes every origin file the manifest declares,
     *        rewriting each one, in parallel, whose canonical text
     *        differs from what is currently on disk.
     *
     * @param formatter The formatter every changed origin's canonical text
     *                  is read from.
     * @returns jam::Result::ok() when the manifest's own markdown
     *          validates and every changed file writes successfully, or a
     *          failure naming every file that failed to write.
     */
    jam::Result format (const jam::MarkdownWriter& formatter);

    /**
     * @brief Returns the manifest origin's own canonical text, paired with
     *        the result of the markdown validation that gates it.
     *
     * @param formatter The formatter the manifest origin's canonical text
     *                  is read from.
     * @returns jam::Result::ok() paired with the canonical text when the
     *          markdown validation passes, or the failure paired with an
     *          empty string.
     */
    std::pair<jam::Result, jam::String> getText (const jam::MarkdownWriter& formatter) const;

    /**
     * @brief Returns the manifest origin's own tables as JSON text, encoded
     *        through @p tablesWriter, paired with the validation that gates
     *        them.
     *
     * The markdown validation of format() runs first, then the Model-only
     * checks of Validator::isValid(const Model&). Either failure returns
     * that failure paired with an empty string.
     *
     * @param tablesWriter The writer that encodes the tables.
     * @param file         The file name written into the JSON output.
     * @returns jam::Result::ok() paired with the JSON text when both checks
     *          pass, or the first failing check's result paired with an
     *          empty string.
     */
    std::pair<jam::Result, jam::String> getText (const JsonWriter& tablesWriter, const jam::String& file) const;

private:
    /**
     * @brief Runs the toolchain rows of one group, in row order.
     *
     * The rows are the build steps of a project: each one can use the files of the
     * row before it. The run therefore waits for each child and stops at the first
     * failure, because a later step would work on old or missing files.
     *
     * This is the headless path. The TUI reads the same rows through
     * applyToolchainRows() and runs them in its own console, so that the user can
     * scroll while a child runs.
     *
     * The command shows before its child starts. A slow step then has a name on the
     * screen while it runs.
     *
     * @param toolchainArgument The word of the group. An empty word selects the
     *                          default rows, whose @c argument cell is empty. A word
     *                          with no row is a failure, because it is almost always
     *                          a typing error on the command line.
     * @returns jam::Result::ok() when each selected row exits with zero, or the first
     *          failure.
     */
    jam::Result run (const jam::String& toolchainArgument);

    /**
     * @brief Returns every spliced block's own origin file, deduplicated.
     *
     * @returns Every distinct origin path found across the master
     *          document's root children, in discovery order.
     */
    jam::Strings getOrigins() const;

    /**
     * @brief Rewrites @p origin's own file with @p formatter's own
     *        canonical text, when that text differs from what is
     *        currently on disk.
     *
     * @param origin    The origin path to canonicalize, resolved against
     *                  the manifest's own directory.
     * @param formatter The formatter @p origin's canonical text is read
     *                  from.
     * @returns @p origin's own resolved file's full path when it needed
     *          rewriting and the write failed, or an empty string when
     *          @p origin's text was already canonical or wrote
     *          successfully.
     */
    jam::String writeOriginIfChanged (const jam::String& origin, const jam::MarkdownWriter& formatter) const;

    /**
     * @brief Collects @p formatFailures' own non-empty entries into one
     *        failure result.
     *
     * @param formatFailures Every output-file group's own writeOriginIfChanged()
     *                       result, one per origin, empty when that origin
     *                       wrote successfully or needed no write.
     * @returns jam::Result::ok() when every entry is empty, or a failure
     *          naming every file that failed to write.
     */
    jam::Result getWriteResult (const jam::Array<jam::String>& formatFailures) const;


    //==============================================================================
    /** The parsed manifest, spliced into one addressable document. */
    std::unique_ptr<Model> model;
    /** Every @c .cast template file the manifest's index declares, parsed once. */
    TemplateDocument templateDocument;
    /** Renders the manifest's declared outputs through model and templateDocument. */
    Writer writer;
    /** Validates an origin file's own markdown structure during format(). */
    const jam::MarkdownValidator validator;
    //==============================================================================
    JAM_DECLARE_NON_COPYABLE (Processor)
};

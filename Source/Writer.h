#pragma once
#include <jam.h>
#include "Items.h"
#include "Jobs.h"
#include "Model.h"
#include "Shapes.h"
#include "TemplateDocument.h"

/**
 * @struct Writer
 * @brief Renders every output table's rows into their declared files and
 *        writes them, one table at a time, one jam::ThreadPool job per
 *        output file.
 *
 * Each table's rows are grouped by their declared output file, and each
 * group dispatches through Jobs::run(), one job per output-file group,
 * blocking until every file has written.
 */
struct Writer : jam::Document::Writer
{
    /** @brief Brings the `jam::Document::Writer::toFile` overloads into scope. */
    using jam::Document::Writer::toFile;

    /**
     * @brief Constructs a Writer bound to @p newModel's rows and
     *        @p newTemplateDocument's shapes.
     *
     * @param newModel            The model whose output tables are written.
     * @param newTemplateDocument The template document rows are rendered
     *                            against.
     */
    Writer (const Model& newModel, const TemplateDocument& newTemplateDocument);

    /**
     * @brief Returns @p document's root subtree text, verbatim.
     *
     * @param document The document whose text is returned.
     * @returns @p document's root subtree text.
     */
    jam::String getText (const jam::Document& document) const override;

    /**
     * @brief Renders every output table in @ref model under @p outputPath,
     *        writing each file only when its rendered content changes.
     *
     * @param outputPath Root directory against which declared output paths resolve.
     * @returns `jam::Result::ok()` paired with every path written to disk, or
     *          the first write error.
     */
    std::pair<jam::Result, jam::Strings> toFile (const jam::File& outputPath) const;

private:
    /** The model whose declared outputs are rendered. */
    const Model& model;
    /** The template document each output row's shapes are read from. */
    const TemplateDocument& templateDocument;

    /**
     * @brief Returns the index of @p rows' first row in every run of
     *        consecutive rows sharing the same declared output file.
     *
     * @param rows The rows searched for output-file group boundaries.
     * @returns Every group's first index, in @p rows' own order.
     */
    jam::Array<int> getGroupStarts (const jam::Array<const Model::Element*>& rows) const;

    /**
     * @brief Resolves every output-file group's own file -- each
     *        @p groupStarts' own row's declared @c file, resolved against
     *        @p outputPath. A whole-file group's own file is created when
     *        absent; a region group's own file is resolved
     *        without creating it -- the row does not create the file it
     *        patches, and Validator::isRegionFilePresent()
     *        has already established that it exists.
     *
     * @param outputPath   The directory output files are resolved against.
     * @param rows         The table's own rows, read for each group's own
     *                     declared @c file.
     * @param groupStarts  Each group's own first index into @p rows.
     * @returns Each group's own resolved output file, in @p groupStarts'
     *          own order.
     */
    jam::Array<jam::File> getOutputFiles (const jam::File& outputPath,
        const jam::Array<const Model::Element*>& rows, const jam::Array<int>& groupStarts) const;

    /**
     * @brief Renders and writes one output-file group identified by @p index.
     *
     * Dispatches to toRegionFile() for region-patch groups or renders the full
     * file with banner and body for whole-file groups, writing only on change.
     *
     * @param rows        All data rows belonging to the active output table.
     * @param tables      All model tables available for nested `list` expansion.
     * @param groupStarts Start indices of each consecutive output-file group.
     * @param outputFiles Resolved destination files parallel to @p groupStarts.
     * @param index       Index of the group to render within @p groupStarts.
     * @returns Pair of `(errorMessage, writtenPath)`; `second` is non-empty only
     *          when the destination file was modified.
     */
    std::pair<jam::String, jam::String> toFile (const jam::Array<const Model::Element*>& rows,
        const jam::Array<const Model::Element*>& tables, const jam::Array<int>& groupStarts,
        const jam::Array<jam::File>& outputFiles, int index) const;

    /**
     * @brief Finds the end of the run of consecutive region rows that
     *        resolve the same @c \[begin\] and @c \[end\] values as the
     *        row at @p runStart.
     *
     * @param rows       The table's own rows.
     * @param runStart   The index of the run's own first row in @p rows.
     * @param groupEnd   The index one past the file group's own last row in
     *                   @p rows.
     * @param beginValue The run's own resolved @c \[begin\] value.
     * @param endValue   The run's own resolved @c \[end\] value.
     * @returns The index one past the run's own last row.
     */
    int getRunEnd (const jam::Array<const Model::Element*>& rows, int runStart, int groupEnd,
        const jam::String& beginValue, const jam::String& endValue) const;

    /**
     * @brief Splices the rendered shape of one run of region rows into
     *        @p lines, between the run's own delimiter lines.
     *
     * @param lines      The region file's own content, split into lines.
     * @param tables     The tables searched when a nested @c list token
     *                   expands.
     * @param rows       The table's own rows.
     * @param runStart   The index of the run's own first row in @p rows.
     * @param runEnd     The index one past the run's own last row in
     *                   @p rows.
     * @param extension  The target file extension the shape renders for.
     * @param beginValue The run's own resolved @c \[begin\] value.
     * @param endValue   The run's own resolved @c \[end\] value.
     * @returns @p lines with the run's own region replaced by the rendered
     *          shape.
     */
    jam::Strings getSplicedLines (const jam::Strings& lines, const jam::Array<const Model::Element*>& tables,
        const jam::Array<const Model::Element*>& rows, int runStart, int runEnd, const jam::String& extension,
        const jam::String& beginValue, const jam::String& endValue) const;

    /**
     * @brief Splices every region run in `rows[start, groupEnd)` into
     *        @p outputFile and writes the file only if its content changed.
     *
     * @param rows       All data rows belonging to the active output table.
     * @param tables     All model tables available for nested `list` expansion.
     * @param start      First row index of this file group in @p rows.
     * @param groupEnd   One-past-last row index of this file group in @p rows.
     * @param outputFile Existing target file whose delimited regions are patched.
     * @param extension  Target file extension used for comment/shape transforms.
     * @returns Pair of `(errorMessage, writtenPath)`; `second` is non-empty only
     *          when @p outputFile changed on disk.
     */
    std::pair<jam::String, jam::String> toRegionFile (const jam::Array<const Model::Element*>& rows,
        const jam::Array<const Model::Element*>& tables, int start, int groupEnd,
        const jam::File& outputFile, const jam::String& extension) const;

    /**
     * @brief Renders and writes every output-file group in one @p table in
     *        parallel through Jobs::run().
     *
     * @param table      Output table element whose rows are grouped and rendered.
     * @param outputPath Root directory against which declared output paths resolve.
     * @returns Pair of `(errors, writtenPaths)` collected across all groups in @p table.
     */
    std::pair<jam::Strings, jam::Strings> toFile (const Model::Element& table, const jam::File& outputPath) const;

    /**
     * @brief Resolves @p firstRow's separator column's row join, when it
     *        declares one.
     *
     * @param firstRow The output-file group's own first row, whose
     *                 separator column's row join is resolved.
     * @returns The resolved row-join text, or an empty string when
     *          @p firstRow's separator column declares no row join.
     */
    jam::String getRowJoin (const Model::Element& firstRow) const;

    /**
     * @brief Resolves @p firstRow's own file-header description -- @p firstRow's
     *        structure-column @c description binding, paired with its own first
     *        shape line, read as a wired table address when its value is
     *        @-sigiled. A plain-text @c description binding at that position is
     *        the item-prose channel, never file documentation,
     *        and resolves empty here.
     *
     * @pre When @p firstRow's @c description binding is @-sigiled, it resolves
     *      to a table -- established once by Validator::isReference()
     *      before the writer ever runs.
     *
     * @param firstRow The output-file group's own first row, whose
     *                 @c description binding is resolved.
     * @param file     The group's own output file, matched against the
     *                 addressed table's @c file column when @p firstRow's
     *                 @c description binding is a table address.
     * @returns The resolved description text, or an empty string when
     *          @p firstRow declares no @-sigiled @c description binding, or the
     *          addressed table carries no row for @p file.
     */
    jam::String getFileDescription (const Model::Element& firstRow, const jam::String& file) const;

    /**
     * @brief Renders @p rows' own [@p index, @p groupEnd) slice through
     *        Shapes::getShape(), then appends the rendered text and a
     *        trailing newline as text children of @p output's root.
     *
     * @param output    The document the rendered text is appended to.
     * @param tables    The tables searched when a nested @c list token
     *                  expands.
     * @param rows      The output-file group's own rows.
     * @param index     The group's own first index into @p rows.
     * @param groupEnd  The index one past the group's own last row in
     *                  @p rows.
     * @param extension The target file extension a description value is
     *                  commented for.
     */
    void apply (jam::MarkdownDocument& output, const jam::Array<const Model::Element*>& tables,
               const jam::Array<const Model::Element*>& rows, int index, int groupEnd,
               const jam::String& extension) const;

    /**
     * @brief Composes the output body from @p shapeText and @p banner --
     *        @p banner substituted at a @c :::\[banner\]::: marker
     *        authored anywhere in @p shapeText, or, absent one, prepended
     *        before it. When @p banner is empty and a marker is authored,
     *        the marker's own line is dropped rather than left blank.
     *
     * @param shapeText The rendered shape text @p banner is composed into.
     * @param banner    The rendered banner text, or an empty string when
     *                  no banner renders.
     * @returns @p shapeText framed by @p banner.
     */
    static jam::String getBody (const jam::String& shapeText, const jam::String& banner);

    /**
     * @brief Renders the cast-output banner for @p extension, framed by
     *        @p extension's own @c Id::bannerOpen / @c Id::bannerClose
     *        when declared, or wrapped line-by-line through
     *        Transforms::toCommentBlock() when @p extension declares no
     *        banner frame, followed by @p description when it is not empty.
     *        The result carries no trailing newline -- the caller
     *        supplies its own separator before the shape text that
     *        follows.
     *
     * @param extension The target file extension the banner is framed
     *                  for.
     * @param description The file's own header description, appended after the
     *                  banner when not empty.
     * @returns The rendered banner, or an empty string when the parsed
     *          banner document declares no @c banner code block.
     */
    jam::String getBanner (const jam::String& extension, const jam::String& description) const;

    //==============================================================================
    JAM_DECLARE_NON_COPYABLE (Writer)
};

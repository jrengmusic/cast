#pragma once
#include <jam.h>
#include "Model.h"

/**
 * @struct JsonWriter
 * @brief Encodes the tables of one origin file as JSON text, the output of
 *        the tables request.
 *
 * JsonWriter keeps no state. It walks the root blocks of a Model, and reads
 * each cell through Model::getAuthoredText(), so the JSON carries the
 * authored text and no format transform or escape.
 */
struct JsonWriter
{
    /**
     * @struct Filter
     * @brief Selects which tables, rows, and columns JsonWriter::getText() emits.
     *
     * An empty Filter passes every table, row, and column unchanged. Each
     * populated field narrows the encoded JSON in place without mutating the
     * parsed Model, so both CLI `--tables` and MCP `tables` queries share one
     * filtering contract.
     *
     * @code{.cpp}
     * JsonWriter::Filter filter;
     * filter.table = "toolchain";
     * filter.column = "argument";
     * filter.value = "debug";
     * filter.limit = 10;
     * const auto json = writer.getText (model, originPath, fileName, filter);
     * @endcode
     */
    struct Filter
    {
        /** Optional heading text that a table must match; empty selects all tables. */
        jam::String table;
        /** Optional column name tested against @ref value; empty skips row filtering. */
        jam::String column;
        /** Target value compared against the cell in @ref column. */
        jam::String value;
        /** Row comparison mode (`exact`, `contains`, or `prefix`); empty defaults to `exact`. */
        jam::String match;
        /** Optional whitelist of column names to project; empty keeps all columns. */
        jam::Strings columns;
        /** Maximum number of matching rows emitted per table; `0` means unlimited. */
        int limit { 0 };

        /**
         * @brief Reports whether a table under @p heading passes the table filter.
         *
         * @param heading Preceding heading text for the table, or empty if none.
         * @returns `true` when @ref table is empty or matches @p heading.
         */
        bool isTableMatch (const jam::String& heading) const;

        /**
         * @brief Reports whether @p row satisfies the @ref column / @ref value predicate.
         *
         * @param model     The model used to read each cell's authored text.
         * @param headerRow The header row defining column names for @p row.
         * @param row       The data row to test.
         * @returns `true` when @ref column is empty or the matching cell satisfies @ref value under @ref match.
         */
        bool isRowMatch (const Model& model, const Model::Element& headerRow, const Model::Element& row) const;

        /**
         * @brief Reports whether @p columnName is included in the projected column set.
         *
         * @param columnName Header cell text for the candidate column.
         * @returns `true` when @ref columns is empty or contains @p columnName.
         */
        bool isColumnMatch (const jam::String& columnName) const;
    };

    /**
     * @brief Encodes every table @p origin declares in @p model as one JSON
     *        object, with @p file as its file member.
     *
     * Each table takes the heading text of the most recent heading block of
     * @p origin that precedes it, or an empty string when no heading precedes
     * it.
     * Tables that another file declares are not encoded.
     *
     * @param model  The parsed model whose root blocks are walked.
     * @param origin The file whose tables are encoded, compared against each
     *               block's own path.
     * @param file   The file name written into the object's file member.
     * @param filter Table, row, column, and limit filter applied during encoding.
     * @returns A JSON object with a file member and a tables member holding
     *          one object per matching table.
     */
    jam::String getText (const Model& model, const jam::String& origin, const jam::String& file, const Filter& filter) const;

private:
    /**
     * @brief Appends @p table to @p json as one JSON object: its name, its
     *        columns, and one object per matching row.
     *
     * @param json    The JSON text that receives the object.
     * @param model   The model the rows are read through.
     * @param table   The table encoded. Its header row names the columns.
     * @param heading The most recent heading block that precedes @p table,
     *                or @c nullptr when none precedes it.
     * @param filter  Row, column, and limit filter applied to @p table.
     */
    static void appendTable (jam::String& json, const Model& model, const Model::Element& table, const Model::Element* heading, const Filter& filter);

    /**
     * @brief Appends @p row to @p json as one JSON object, keyed by each
     *        selected header cell's text and valued by that cell's authored text.
     *
     * @param json      The JSON text that receives the object.
     * @param model     The model the authored text is read through.
     * @param headerRow The header row of @p row's table.
     * @param row       The row encoded.
     * @param filter    Column projection filter applied to @p row.
     */
    static void appendRow (jam::String& json, const Model& model, const Model::Element& headerRow, const Model::Element& row, const Filter& filter);
};

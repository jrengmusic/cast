#include "JsonWriter.h"

bool JsonWriter::Filter::isTableMatch (const jam::String& heading) const
{
    return table.isEmpty() or heading.compare (table) == 0;
}

bool JsonWriter::Filter::isColumnMatch (const jam::String& columnName) const
{
    return columns.isEmpty() or columns.contains (columnName, false);
}

bool JsonWriter::Filter::isRowMatch (const Model& model, const Model::Element& headerRow, const Model::Element& row) const
{
    if (value.isEmpty() and match.isEmpty())
        return true;

    for (auto* cell : row)
    {
        const auto* headerCell { headerRow.getChildByID (cell->id) };
        const auto columnName { headerCell->getAllSubText() };

        if (column.isEmpty() or columnName.compare (column) == 0)
        {
            const auto cellText { model.getAuthoredText (*headerCell, row, *cell) };
            const auto isValueOk { value.isEmpty() or cellText.compare (value) == 0 };
            const auto isMatchOk { match.isEmpty() or cellText.containsIgnoreCase (match) };

            if (isValueOk and isMatchOk)
                return true;
        }
    }

    return false;
}

jam::String JsonWriter::getText (const Model& model, const jam::String& origin, const jam::String& file, const Filter& filter) const
{
    jam::String json;
    const Model::Element* heading { nullptr };

    jam::JsonWriter::appendObject (json, [&model, &origin, &file, &heading, &filter] (jam::String& object)
    {
        jam::JsonWriter::appendKey (object, Id::file);
        jam::JsonWriter::appendString (object, file);
        jam::JsonWriter::appendKey (object, Id::tables);

        jam::JsonWriter::appendArray (object, [&model, &origin, &heading, &filter] (jam::String& tables)
        {
            for (auto* block : *model.getRoot())
                if (block->get<jam::String> (Id::path)->compare (origin) == 0)
                {
                    if (*block->get<int> (Id::type) == map::BlockType::heading)
                        heading = block;

                    if (Model::isTable (*block))
                    {
                        const auto tableName { heading != nullptr ? *heading->get<jam::String> (Id::id) : jam::String {} };

                        if (filter.isTableMatch (tableName))
                        {
                            jam::JsonWriter::appendSeparator (tables);
                            appendTable (tables, model, *block, heading, filter);
                        }
                    }
                }
        });
    });

    return json;
}

void JsonWriter::appendTable (jam::String& json, const Model& model, const Model::Element& table, const Model::Element* heading, const Filter& filter)
{
    const auto* headerRow { Model::getTableHeaderRow (table) };

    jam::JsonWriter::appendObject (json, [&model, &table, heading, headerRow, &filter] (jam::String& object)
    {
        jam::JsonWriter::appendKey (object, Id::name);
        jam::JsonWriter::appendString (object, heading != nullptr ? *heading->get<jam::String> (Id::id) : jam::String {});
        jam::JsonWriter::appendKey (object, Id::columns);

        jam::JsonWriter::appendArray (object, [headerRow, &filter] (jam::String& columns)
        {
            for (auto* headerCell : *headerRow)
            {
                const auto columnName { headerCell->getAllSubText() };

                if (filter.isColumnMatch (columnName))
                {
                    jam::JsonWriter::appendSeparator (columns);
                    jam::JsonWriter::appendString (columns, columnName);
                }
            }
        });

        jam::JsonWriter::appendKey (object, Id::rows);

        jam::JsonWriter::appendArray (object, [&model, &table, headerRow, &filter] (jam::String& rows)
        {
            int numRows { 0 };

            for (auto* row : model.getTableRows (table))
                if ((filter.limit <= 0 or numRows < filter.limit) and filter.isRowMatch (model, *headerRow, *row))
                {
                    jam::JsonWriter::appendSeparator (rows);
                    appendRow (rows, model, *headerRow, *row, filter);
                    ++numRows;
                }
        });
    });
}

void JsonWriter::appendRow (jam::String& json, const Model& model, const Model::Element& headerRow, const Model::Element& row, const Filter& filter)
{
    jam::JsonWriter::appendObject (json, [&model, &headerRow, &row, &filter] (jam::String& object)
    {
        for (auto* cell : row)
        {
            const auto* headerCell { headerRow.getChildByID (cell->id) };
            const auto columnName { headerCell->getAllSubText() };

            if (filter.isColumnMatch (columnName))
            {
                jam::JsonWriter::appendKey (object, columnName);
                jam::JsonWriter::appendString (object, model.getAuthoredText (*headerCell, row, *cell));
            }
        }
    });
}

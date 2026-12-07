#include "JsonWriter.h"

jam::String JsonWriter::getText (const Model& model, const jam::String& origin, const jam::String& file) const
{
    jam::String json;
    const Model::Element* heading { nullptr };

    jam::JsonWriter::appendObject (json, [&model, &origin, &file, &heading] (jam::String& object)
    {
        jam::JsonWriter::appendKey (object, Id::file);
        jam::JsonWriter::appendString (object, file);
        jam::JsonWriter::appendKey (object, Id::tables);

        jam::JsonWriter::appendArray (object, [&model, &origin, &heading] (jam::String& tables)
        {
            for (auto* block : *model.getRoot())
                if (block->get<jam::String> (Id::path)->compare (origin) == 0)
                {
                    if (*block->get<int> (Id::type) == map::BlockType::heading)
                        heading = block;

                    if (Model::isTable (*block))
                    {
                        jam::JsonWriter::appendSeparator (tables);
                        appendTable (tables, model, *block, heading);
                    }
                }
        });
    });

    return json;
}

void JsonWriter::appendTable (jam::String& json, const Model& model, const Model::Element& table, const Model::Element* heading)
{
    const auto* headerRow { Model::getTableHeaderRow (table) };

    jam::JsonWriter::appendObject (json, [&model, &table, heading, headerRow] (jam::String& object)
    {
        jam::JsonWriter::appendKey (object, Id::name);
        jam::JsonWriter::appendString (object, heading != nullptr ? *heading->get<jam::String> (Id::id) : jam::String {});
        jam::JsonWriter::appendKey (object, Id::columns);

        jam::JsonWriter::appendArray (object, [headerRow] (jam::String& columns)
        {
            for (auto* headerCell : *headerRow)
            {
                jam::JsonWriter::appendSeparator (columns);
                jam::JsonWriter::appendString (columns, headerCell->getAllSubText());
            }
        });

        jam::JsonWriter::appendKey (object, Id::rows);

        jam::JsonWriter::appendArray (object, [&model, &table, headerRow] (jam::String& rows)
        {
            for (auto* row : model.getTableRows (table))
            {
                jam::JsonWriter::appendSeparator (rows);
                appendRow (rows, model, *headerRow, *row);
            }
        });
    });
}

void JsonWriter::appendRow (jam::String& json, const Model& model, const Model::Element& headerRow, const Model::Element& row)
{
    jam::JsonWriter::appendObject (json, [&model, &headerRow, &row] (jam::String& object)
    {
        for (auto* cell : row)
        {
            const auto* headerCell { headerRow.getChildByID (cell->id) };

            jam::JsonWriter::appendKey (object, headerCell->getAllSubText());
            jam::JsonWriter::appendString (object, model.getAuthoredText (*headerCell, row, *cell));
        }
    });
}

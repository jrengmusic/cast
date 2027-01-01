#include "Writer.h"

Writer::Writer (const Model& newModel, const TemplateDocument& newTemplateDocument)
    : model (newModel)
    , templateDocument (newTemplateDocument)
{
}

jam::String Writer::getText (const jam::Document& document) const
{
    return document.getRoot()->getAllSubText();
}

std::pair<jam::Result, jam::Strings> Writer::toFile (const jam::File& outputPath) const
{
    static const auto newlineText { jam::String::charToString (Chars::newline) };

    jam::Strings failures;
    jam::Strings writtenFiles;
    const auto tables (model.getTables());

    for (auto* table : tables)
    {
        if (model.isOutputTable (*table))
        {
            const auto [tableFailures, tableWritten] { toFile (*table, outputPath) };
            failures.addArray (tableFailures, 0, -1);
            writtenFiles.addArray (tableWritten, 0, -1);
        }
    }

    if (failures.size() > 0)
        return { jam::Result::fail (failures.joinIntoString (newlineText, 0, -1)), {} };

    return { jam::Result::ok(), std::move (writtenFiles) };
}

jam::Array<int> Writer::getGroupStarts (const jam::Array<const Model::Element*>& rows) const
{
    jam::Array<int> groupStarts;

    for (int index { 0 }; index < rows.size(); ++index)
        if (index == 0
            or model.getValue (*rows.at (index), Id::file)
                   .compare (model.getValue (*rows.at (index - 1), Id::file)) != 0)
            groupStarts.add (index);

    return groupStarts;
}

jam::Array<jam::File> Writer::getOutputFiles (const jam::File& outputPath,
    const jam::Array<const Model::Element*>& rows, const jam::Array<int>& groupStarts) const
{
    jam::Array<jam::File> outputFiles;
    outputFiles.resize (groupStarts.size());

    for (int index { 0 }; index < groupStarts.size(); ++index)
    {
        const auto& firstRow { *rows.at (groupStarts.at (index)) };
        const auto& file { model.getValue (firstRow, Id::file) };

        if (model.isRegionRow (firstRow))
            outputFiles.at (index) = outputPath.getChildFile (file);
        else
        {
            outputFiles.at (index) = jam::File::getOrCreate (outputPath, file);
            outputFiles.at (index).getParentDirectory().createDirectory();
        }
    }

    return outputFiles;
}

std::pair<jam::String, jam::String> Writer::toFile (const jam::Array<const Model::Element*>& rows,
    const jam::Array<const Model::Element*>& tables, const jam::Array<int>& groupStarts,
    const jam::Array<jam::File>& outputFiles, int index) const
{
    static const auto dotText { jam::String::charToString (Chars::dot) };

    const auto start { groupStarts.at (index) };
    const auto& outputFile { outputFiles.at (index) };
    const auto groupEnd { index + 1 < groupStarts.size() ? groupStarts.at (index + 1) : rows.size() };

    auto* firstLine { Shapes::getFirstLine (model, *rows.at (start)) };
    const auto fencePrefix { Transforms::getFencePrefix (*firstLine->get<jam::String> (Id::info)) };
    const auto extension { fencePrefix.isNotEmpty() and fencePrefix.compare (Id::noBanner.toStringView()) != 0
                                ? dotText + fencePrefix
                                : Transforms::getCommentSyntaxKey (outputFile.getFileName()) };

    if (model.isRegionRow (*rows.at (start)))
        return toRegionFile (rows, tables, start, groupEnd, outputFile, extension);

    auto description { getFileDescription (*rows.at (start), outputFile.getFileName()) };

    if (description.isNotEmpty())
        description = Transforms::toCommentBlock (description, extension);

    const Model::Element* noBannerLine { nullptr };

    for (int rowIndex { start }; rowIndex < groupEnd and noBannerLine == nullptr; ++rowIndex)
        for (const auto& column : { Id::structure, Id::separator, Id::list })
            if (auto* structureScope { model.getTableCell (*rows.at (rowIndex), column) })
                structureScope->applyFunctionRecursively (
                    [&noBannerLine] (const Model::Element& candidate) -> bool
                    {
                        if (noBannerLine == nullptr and candidate.contains (Id::templatePath)
                            and Transforms::getFencePrefix (*candidate.get<jam::String> (Id::info))
                                    .compare (Id::noBanner.toStringView()) == 0)
                            noBannerLine = &candidate;

                        return noBannerLine == nullptr;
                    });

    const auto banner { noBannerLine != nullptr ? jam::String {} : getBanner (extension, description) };

    jam::MarkdownDocument rendered;
    apply (rendered, tables, rows, start, groupEnd, extension);

    const auto current (outputFile.loadFileAsString());
    const auto canonical { getBody (getText (rendered), banner) };

    if (canonical.compare (current) != 0)
    {
        if (toFile (canonical, outputFile))
            return { {}, outputFile.getFullPathName() };

        return { outputFile.getFullPathName() + Id::diagnosticSeparator + text::Diagnostics::failOutputWrite, {} };
    }

    return { {}, {} };
}

int Writer::getRunEnd (const jam::Array<const Model::Element*>& rows, int runStart, int groupEnd,
    const jam::String& beginValue, const jam::String& endValue) const
{
    auto runEnd { runStart + 1 };

    while (runEnd < groupEnd
           and Shapes::getRegionValue (model, templateDocument, *rows.at (runEnd), Id::begin)
                   .compare (beginValue) == 0
           and Shapes::getRegionValue (model, templateDocument, *rows.at (runEnd), Id::end)
                   .compare (endValue) == 0)
        ++runEnd;

    return runEnd;
}

jam::Strings Writer::getSplicedLines (const jam::Strings& lines, const jam::Array<const Model::Element*>& tables,
    const jam::Array<const Model::Element*>& rows, int runStart, int runEnd, const jam::String& extension,
    const jam::String& beginValue, const jam::String& endValue) const
{
    const auto [beginLine, endLine] { Transforms::getDelimiterLines (lines, beginValue, endValue) };

    jam::MarkdownDocument rendered;
    apply (rendered, tables, rows, runStart, runEnd, extension);

    jam::Strings renderedLines;
    renderedLines.addLines (getText (rendered).trimEnd());

    return Transforms::getSplicedLines (lines, beginLine, endLine, renderedLines, 0, renderedLines.size());
}

std::pair<jam::String, jam::String> Writer::toRegionFile (const jam::Array<const Model::Element*>& rows,
    const jam::Array<const Model::Element*>& tables, int start, int groupEnd,
    const jam::File& outputFile, const jam::String& extension) const
{
    static const auto newlineText { jam::String::charToString (Chars::newline) };

    const jam::String current { outputFile.loadFileAsString() };
    auto lines (jam::Strings::fromLines (current));
    auto runStart { start };

    while (runStart < groupEnd)
    {
        const auto beginValue { Shapes::getRegionValue (model, templateDocument, *rows.at (runStart), Id::begin) };
        const auto endValue { Shapes::getRegionValue (model, templateDocument, *rows.at (runStart), Id::end) };
        const auto runEnd { getRunEnd (rows, runStart, groupEnd, beginValue, endValue) };
        lines = getSplicedLines (lines, tables, rows, runStart, runEnd, extension, beginValue, endValue);
        runStart = runEnd;
    }

    const auto canonical { Transforms::getJoinedText (lines, current) };

    if (canonical.compare (current) != 0)
    {
        if (outputFile.replaceWithText (canonical, newlineText).failed())
            return { outputFile.getFullPathName() + Id::diagnosticSeparator + text::Diagnostics::failOutputWrite, {} };

        return { {}, outputFile.getFullPathName() };
    }

    return { {}, {} };
}

std::pair<jam::Strings, jam::Strings> Writer::toFile (const Model::Element& table, const jam::File& outputPath) const
{
    jam::Strings failures;
    jam::Strings writtenFiles;
    const auto tables (model.getTables());
    const auto rows (model.getTableRows (table));
    const auto groupStarts (getGroupStarts (rows));
    const auto outputFiles (getOutputFiles (outputPath, rows, groupStarts));

    jam::Array<std::pair<jam::String, jam::String>> groupResults;
    groupResults.resize (groupStarts.size());

    Jobs::run (groupStarts.size(),
        [this, &rows, &groupStarts, &tables, &groupResults, &outputFiles] (int index)
        { groupResults.at (index) = toFile (rows, tables, groupStarts, outputFiles, index); });

    for (const auto& [failedFile, writtenFile] : groupResults)
    {
        if (failedFile.isNotEmpty())
            failures.add (failedFile);

        if (writtenFile.isNotEmpty())
            writtenFiles.add (writtenFile);
    }

    return { std::move (failures), std::move (writtenFiles) };
}

jam::String Writer::getRowJoin (const Model::Element& firstRow) const
{
    auto* rowJoinLine { model.getRowJoin (firstRow) };

    if (rowJoinLine != nullptr)
        return templateDocument.getValue (
            model, firstRow, *rowJoinLine->get<jam::String> (Id::value));

    return {};
}

jam::String Writer::getFileDescription (const Model::Element& firstRow, const jam::String& file) const
{
    auto* firstLine { Shapes::getFirstLine (model, firstRow) };

    static const auto descriptionMarker { Model::getReservedName (Id::description) };

    auto* descriptionBinding { model.getBinding (firstRow, Id::structure, *firstLine, descriptionMarker) };

    if (descriptionBinding != nullptr)
    {
        const auto& descriptionValue { *descriptionBinding->get<jam::String> (Id::value) };

        if (Model::isAddress (descriptionValue))
        {
            auto* headerTable { model.getTable (firstRow, descriptionValue) };

            const auto fileName { jam::String::toFileName (file) };
            const auto column { model.isColumnAddress (firstRow, descriptionValue)
                                     ? model.getColumn (firstRow, descriptionValue)
                                     : Id::description };

            for (auto* headerRow : model.getTableRows (*headerTable))
            {
                auto* fileCell { model.getTableCell (*headerRow, Id::file) };

                if (fileCell != nullptr
                    and model.getFileName (*fileCell->get<jam::String> (Id::value))
                            .compare (fileName)
                        == 0)
                    if (auto* headerDescriptionCell { model.getTableCell (*headerRow, column) })
                        return *headerDescriptionCell->get<jam::String> (Id::value);
            }
        }
    }

    return {};
}

void Writer::apply (jam::MarkdownDocument& output, const jam::Array<const Model::Element*>& tables,
           const jam::Array<const Model::Element*>& rows, int index, int groupEnd,
           const jam::String& extension) const
{
    static const auto newlineText { jam::String::charToString (Chars::newline) };

    auto* firstRow { rows.at (index) };
    const auto rowJoinValue { getRowJoin (*firstRow) };
    const auto joinText { rowJoinValue.isNotEmpty()
                              ? newlineText
                                    + static_cast<char> (Chars::newline) + rowJoinValue
                                    + static_cast<char> (Chars::newline)
                                    + static_cast<char> (Chars::newline)
                              : newlineText };

    jam::Array<const Model::Element*> groupRows;
    jam::Array<const Model::Element*> groupLines;

    for (; index < groupEnd; ++index)
    {
        auto* row { rows.at (index) };
        groupRows.add (row);
        groupLines.add (Shapes::getFirstLine (model, *row));
    }

    output.addChild (*output.getRoot(), Id::text)
        ->add<jam::String> (Id::text,
            Shapes::getShape (model, templateDocument, tables, groupRows, groupLines, joinText,
                0, extension));

    output.addChild (*output.getRoot(), Id::text)
        ->add<jam::String> (Id::text, newlineText);
}

jam::String Writer::getBody (const jam::String& shapeText, const jam::String& banner)
{
    static const auto newlineText { jam::String::charToString (Chars::newline) };
    static const auto bannerMarker { Model::getReservedName (Id::banner) };

    const auto marker { Items::getMarker (shapeText, bannerMarker) };

    if (marker.isEmpty())
        return banner.isNotEmpty() ? banner + static_cast<char> (Chars::newline)
                                         + static_cast<char> (Chars::newline)
                                         + shapeText
                                   : shapeText;

    const auto substituted { jam::String::replacePlaceholder (shapeText,
        marker.substring (Id::tripleColon.toString().size(), marker.size() - Id::tripleColon.toString().size()),
        banner) };

    if (banner.isNotEmpty())
        return substituted;

    const auto shapeLines { jam::Strings::fromLines (shapeText) };
    const auto substitutedLines { jam::Strings::fromLines (substituted) };
    jam::Strings bodyLines;

    for (int lineIndex { 0 }; lineIndex < substitutedLines.size(); ++lineIndex)
        if (not (shapeLines.at (lineIndex).contains (marker)
                 and substitutedLines.at (lineIndex).trim().isEmpty()))
            bodyLines.add (substitutedLines.at (lineIndex));

    return bodyLines.joinIntoString (newlineText, 0, -1);
}

jam::String Writer::getBanner (const jam::String& extension, const jam::String& description) const
{
    static const auto document { jam::MarkdownDocument::parse (
        BinaryData::getString (files::castOutput)) };

    static const jam::SharedInstance<map::CommentSyntax> commentSyntax { std::in_place };

    const auto& syntax { *commentSyntax->at (extension) };
    jam::String banner;

    if (auto* bannerBlock { document->getCodeBlock (Id::banner) })
    {
        banner += (syntax.get (Id::bannerOpen).isNotEmpty()
                       ? syntax.get (Id::bannerOpen)
                             + static_cast<char> (Chars::newline)
                             + bannerBlock->getAllSubText()
                             + static_cast<char> (Chars::newline)
                             + syntax.get (Id::bannerClose)
                       : Transforms::toCommentBlock (bannerBlock->getAllSubText(), extension));

        if (description.isNotEmpty())
            banner += jam::String::charToString (Chars::newline) + jam::String::charToString (Chars::newline) + description;
    }

    return banner;
}

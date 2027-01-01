#include "Processor.h"

Processor::Processor (const jam::String& text, const jam::File& documentFile, jam::HashMap<jam::Identifier, double> reflowWidths)
    : model { Model::fromString (text, documentFile, std::move (reflowWidths)) }
    , templateDocument { *model }
    , writer { *model, templateDocument }
{
}

std::pair<jam::Result, jam::Strings> Processor::generateOutputs (const jam::String& output)
{
    if (const auto validation { Validator::isValid (*model, templateDocument) }; not validation.wasOk())
        return { validation, {} };

    model->addChains ([this] (const Model::Element& wrapper)
                      { return Items::getNextShapeLine (*model, templateDocument, wrapper); });

    return writer.toFile (model->getFile (output));
}

jam::Result Processor::generate (const jam::String& output, const jam::String& toolchainArgument)
{
    if (const auto [writtenResult, writtenFiles] { generateOutputs (output) }; not writtenResult.wasOk())
        return writtenResult;

    return run (toolchainArgument);
}

jam::Result Processor::applyToolchainRows (const jam::String& toolchainArgument,
                                           const jam::FixedSizeFunction<jam::Function::pointerCapacity, jam::Result (const jam::String&, const jam::String&, const jam::File&)>& callback) const
{
    const auto isToolchainArgumentGiven { toolchainArgument.isNotEmpty() };
    auto hasMatchedToolchainRow { false };

    for (auto* table : model->getTables (Id::toolchain))
    {
        for (auto* row : model->getTableRows (*table))
        {
            const auto argument { model->getColumnValue (*row, Id::argument) };

            if (argument.compare (toolchainArgument) == 0)
            {
                hasMatchedToolchainRow = true;

                const auto& command { model->getValue (*row, Id::command) };
                const auto& flag { model->getValue (*row, Id::flag) };
                const auto workingDirectory { model->getFile (*row).getParentDirectory() };

                if (const auto result { callback (command, flag, workingDirectory) }; not result.wasOk())
                    return result;
            }
        }
    }

    if (isToolchainArgumentGiven and not hasMatchedToolchainRow)
        return jam::Result::fail (toolchainArgument + Id::diagnosticSeparator
                                  + text::Diagnostics::failToolchainArgument);

    return jam::Result::ok();
}

jam::String Processor::getProjectName() const
{
    for (auto* table : model->getTables (Id::projectInfo))
    {
        for (auto* row : model->getTableRows (*table))
        {
            if (model->getColumnValue (*row, Id::name).compare (Id::projectName.toStringView()) == 0)
            {
                if (const auto value { model->getColumnValue (*row, Id::value) }; value.isNotEmpty())
                    return value.unquoted();
            }
        }
    }

    return model->getFile (model->getManifestOrigin()).getFileName();
}

jam::File Processor::getNearestStyleFile (const jam::File& directory)
{
    static const jam::Strings styleNames { files::castFormat, files::castFormatAlternate };

    for (auto current { directory }; ; current = current.getParentDirectory())
    {
        for (const auto& name : styleNames)
            if (const auto file { current.getChildFile (name) }; file.existsAsFile())
                return file;

        if (current.isRoot())
            return jam::File {};
    }
}

std::pair<jam::Result, jam::Strings> Processor::format (const jam::MarkdownWriter& formatter)
{
    if (const auto result { validator.isValid (*model) }; not result.wasOk())
        return { result, {} };

    if (const auto result { Validator::isFrontmatterFormat (*model) }; not result.wasOk())
        return { result, {} };

    const auto origins (getOrigins());
    jam::Array<std::pair<jam::String, jam::String>> writeResults;
    writeResults.resize (origins.size());

    Jobs::run (origins.size(),
        [this, &origins, &writeResults, &formatter] (int index)
        {
            writeResults.at (index) = writeOriginIfChanged (origins.at (index), formatter);
        });

    return getWriteResult (writeResults);
}

std::pair<jam::Result, jam::String> Processor::getText (const jam::MarkdownWriter& formatter) const
{
    if (const auto result { validator.isValid (*model) }; not result.wasOk())
        return { result, {} };

    if (const auto result { Validator::isFrontmatterFormat (*model) }; not result.wasOk())
        return { result, {} };

    return { jam::Result::ok(), formatter.getText (*model, model->getManifestOrigin()) };
}

std::pair<jam::Result, jam::String> Processor::getText (const JsonWriter& tablesWriter, const jam::String& file, const JsonWriter::Filter& filter) const
{
    if (const auto result { validator.isValid (*model) }; not result.wasOk())
        return { result, {} };

    if (const auto result { Validator::isValid (*model) }; not result.wasOk())
        return { result, {} };

    return { jam::Result::ok(), tablesWriter.getText (*model, model->getManifestOrigin(), file, filter) };
}

jam::Result Processor::run (const jam::String& toolchainArgument)
{
    const auto depth { Toolchain::getDepth() };

    return applyToolchainRows (toolchainArgument, [depth] (const jam::String& command, const jam::String& flag, const jam::File& workingDirectory)
    {
        const auto arguments (Toolchain::getToolchainArguments (command, flag));
        const auto diagnosticLine { flag.isNotEmpty() ? command + static_cast<char> (Chars::space) + flag : command };
        const auto echoLine { Toolchain::getEchoLine (depth, diagnosticLine) + static_cast<char> (Chars::newline) };

        fwrite (echoLine.data(), sizeof (char), echoLine.size(), stdout);
        fflush (stdout);
        return Toolchain::runProcess (arguments, workingDirectory, diagnosticLine, depth);
    });
}

jam::Strings Processor::getOrigins() const
{
    jam::Strings origins;

    for (auto* block : *model->getRoot())
    {
        const auto& origin { *block->get<jam::String> (Id::path) };
        origins.addIfNotAlreadyThere (origin, false);
    }

    return origins;
}

std::pair<jam::String, jam::String> Processor::writeOriginIfChanged (const jam::String& origin, const jam::MarkdownWriter& formatter) const
{
    static const auto newlineText { jam::String::charToString (Chars::newline) };

    const auto file { model->getFile (origin) };
    const jam::String current { file.loadFileAsString() };

    if (const auto canonical { formatter.getText (*model, origin) }; canonical.compare (current) != 0)
    {
        if (file.replaceWithText (canonical, newlineText).failed())
            return { file.getFullPathName(), {} };

        return { {}, file.getFullPathName() };
    }

    return { {}, {} };
}

std::pair<jam::Result, jam::Strings> Processor::getWriteResult (const jam::Array<std::pair<jam::String, jam::String>>& writeResults) const
{
    static const auto newlineText { jam::String::charToString (Chars::newline) };

    jam::Strings failures;
    jam::Strings writtenFiles;

    for (const auto& [failedFile, writtenFile] : writeResults)
    {
        if (failedFile.isNotEmpty())
            failures.add (failedFile + Id::diagnosticSeparator + text::Diagnostics::failOutputWrite);

        if (writtenFile.isNotEmpty())
            writtenFiles.add (writtenFile);
    }

    if (failures.size() > 0)
        return { jam::Result::fail (failures.joinIntoString (newlineText, 0, -1)), {} };

    return { jam::Result::ok(), std::move (writtenFiles) };
}

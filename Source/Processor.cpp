#include "Processor.h"

Processor::Processor (const jam::String& text, const juce::File& documentFile, jam::HashMap<jam::Identifier, double> reflowWidths)
    : model { Model::fromString (text, documentFile, std::move (reflowWidths)) }
    , templateDocument { *model }
    , writer { *model, templateDocument }
{
}

juce::Result Processor::generateOutputs (const jam::String& output)
{
    if (const auto validation { Validator::isValid (*model, templateDocument) }; not validation.wasOk())
        return validation;

    model->addChains ([this] (const Model::Element& wrapper)
                      { return Items::getNextShapeLine (*model, templateDocument, wrapper); });

    return writer.toFile (model->getFile (output));
}

juce::Result Processor::generate (const jam::String& output, const jam::String& toolchainArgument)
{
    if (const auto written { generateOutputs (output) }; not written.wasOk())
        return written;

    return run (toolchainArgument);
}

juce::Result Processor::applyToolchainRows (const jam::String& toolchainArgument,
                                            const std::function<juce::Result (const jam::String&, const jam::String&, const juce::File&)>& callback) const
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
        return juce::Result::fail ((toolchainArgument + Id::diagnosticSeparator
                                   + text::Diagnostics::failToolchainArgument).toJuceString());

    return juce::Result::ok();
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

    return jam::String { model->getFile (model->getManifestOrigin()).getFileName() };
}

juce::File Processor::getNearestStyleFile (const juce::File& directory)
{
    static const jam::Strings styleNames { files::castFormat, files::castFormatAlternate };

    for (auto current { directory }; ; current = current.getParentDirectory())
    {
        for (const auto& name : styleNames)
            if (const auto file { current.getChildFile (name.toJuceString()) }; file.existsAsFile())
                return file;

        if (current.isRoot())
            return juce::File {};
    }
}

juce::Result Processor::format (const jam::MarkdownWriter& formatter)
{
    if (const auto result { validator.isValid (*model) }; not result.wasOk())
        return result;

    if (const auto result { Validator::isFrontmatterFormat (*model) }; not result.wasOk())
        return result;

    const auto origins { getOrigins() };
    jam::Array<jam::String> formatFailures;
    formatFailures.resize (origins.size());

    Jobs::run (origins.size(),
        [this, &origins, &formatFailures, &formatter] (int index)
        {
            formatFailures.at (index) = writeOriginIfChanged (origins.at (index), formatter);
        });

    return getWriteResult (formatFailures);
}

std::pair<juce::Result, jam::String> Processor::getText (const jam::MarkdownWriter& formatter) const
{
    if (const auto result { validator.isValid (*model) }; not result.wasOk())
        return { result, {} };

    if (const auto result { Validator::isFrontmatterFormat (*model) }; not result.wasOk())
        return { result, {} };

    return { juce::Result::ok(), formatter.getText (*model, model->getManifestOrigin()) };
}

std::pair<juce::Result, jam::String> Processor::getText (const JsonWriter& tablesWriter, const jam::String& file) const
{
    if (const auto result { validator.isValid (*model) }; not result.wasOk())
        return { result, {} };

    if (const auto result { Validator::isValid (*model) }; not result.wasOk())
        return { result, {} };

    return { juce::Result::ok(), tablesWriter.getText (*model, model->getManifestOrigin(), file) };
}

juce::Result Processor::run (const jam::String& toolchainArgument)
{
    const auto depth { Toolchain::getDepth() };
    const auto guideDepth { depth > 0 ? 1 : 0 };

    Toolchain::setDepth (1);
    Toolchain::setHeadless();

    const auto result { applyToolchainRows (toolchainArgument, [guideDepth] (const jam::String& command, const jam::String& flag, const juce::File& workingDirectory)
    {
        const auto arguments { Toolchain::getToolchainArguments (command, flag) };
        const auto diagnosticLine { flag.isNotEmpty() ? command + static_cast<char> (Chars::space) + flag : command };
        const auto echoLine { Toolchain::getEchoLine (guideDepth, diagnosticLine) + static_cast<char> (Chars::newline) };

        fwrite (echoLine.data(), sizeof (char), echoLine.size(), stdout);
        fflush (stdout);
        return Toolchain::runProcess (arguments, workingDirectory, diagnosticLine, guideDepth);
    }) };
    Toolchain::setDepth (depth);
    return result;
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

jam::String Processor::writeOriginIfChanged (const jam::String& origin, const jam::MarkdownWriter& formatter) const
{
    static const auto newlineText { jam::String::charToString (Chars::newline) };

    const auto file { model->getFile (origin) };
    const jam::String current { file.loadFileAsString() };

    if (const auto canonical { formatter.getText (*model, origin) }; canonical.compare (current) != 0)
        if (not file.replaceWithText (canonical.toJuceString(),
            false,
            false,
            newlineText.c_str()))
            return jam::String { file.getFullPathName() };

    return {};
}

juce::Result Processor::getWriteResult (const jam::Array<jam::String>& formatFailures) const
{
    static const auto newlineText { jam::String::charToString (Chars::newline) };

    jam::Strings failures;

    for (const auto& failedFile : formatFailures)
        if (failedFile.isNotEmpty())
            failures.add (failedFile + Id::diagnosticSeparator + text::Diagnostics::failOutputWrite);

    if (failures.size() > 0)
        return juce::Result::fail (failures.joinIntoString (newlineText, 0, -1).toJuceString());

    return juce::Result::ok();
}


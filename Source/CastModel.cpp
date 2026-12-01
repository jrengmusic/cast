#include "CastModel.h"

static void setStyleTree (juce::ValueTree& target, const juce::ValueTree& source)
{
    for (int index { 0 }; index < source.getNumProperties(); ++index)
    {
        const auto name { source.getPropertyName (index) };
        target.setProperty (name, source.getProperty (name), nullptr);
    }

    for (const auto& child : source)
    {
        if (auto existing { target.getChildWithName (child.getType()) }; existing.isValid())
            setStyleTree (existing, child);
        else
            target.appendChild (child.createCopy(), nullptr);
    }
}

CastModel* CastModel::getInstance() noexcept
{
    return jam::SharedInstance<CastModel>::getInstance();
}

CastModel::CastModel()
    : jam::Model (jam::Format::toType (Id::cast))
{
    jam::ModelLayout::addParameters (*this, *jam::MarkdownDocument::getOrCreate (juce::Identifier { files::parameters }));

    auto consoleRow { getOrCreateChildWithName (jam::Format::toType (Id::console)) };
    createAndAddParameter<jam::Parameter<int>> (consoleRow, Id::shellExited, 1);
    createAndAddParameter<jam::Parameter<int>> (consoleRow, Id::numShellExits, 0);
    createAndAddParameter<jam::Parameter<int64_t>> (consoleRow, Id::winsize, int64_t { 0 });
}

juce::File CastModel::getConfigFile (const juce::String& fileName)
{
    static constexpr const char* configDirectoryName { ".config" };
    const auto directory { juce::File::getSpecialLocation (juce::File::userHomeDirectory)
                               .getChildFile (configDirectoryName)
                               .getChildFile (ProjectInfo::projectName) };
    return fileName.isEmpty() ? directory : directory.getChildFile (fileName);
}

juce::ValueTree CastModel::getConfigTable (const jam::ConfigDocument& document, const juce::Identifier& tableId)
{
    auto tables { document.getValueTree (jam::Format::toType (Id::config)) };
    auto table { tables.getChildWithName (jam::Format::toType (tableId)) };

    tables.removeChild (table, nullptr);
    return table;
}

juce::ValueTree CastModel::getKeysTree (const jam::ConfigDocument& document)
{
    const auto table { getConfigTable (document, Id::keys) };
    const auto defaultTable { getConfigTable (*jam::ConfigDocument::getOrCreate (juce::Identifier { files::settings }), Id::keys) };
    const jam::SharedInstance<map::CommandId> commandIds { std::in_place };
    juce::ValueTree keys { jam::Format::toType (Id::keys) };

    for (const auto& child : jam::TextEditor::getDefaultKeys())
        keys.appendChild (child.createCopy(), nullptr);

    for (const auto commandId : { map::CommandId::quit, map::CommandId::rerun, map::CommandId::cancel })
    {
        const auto keyType { jam::Format::toType (commandIds->get (commandId)) };

        if (table.hasProperty (keyType))
            keys.appendChild (juce::ValueTree { keyType, { { Id::value, table.getProperty (keyType) } } }, nullptr);
        else if (defaultTable.hasProperty (keyType))
            keys.appendChild (juce::ValueTree { keyType, { { Id::value, defaultTable.getProperty (keyType) } } }, nullptr);
    }

    return keys;
}

juce::ValueTree CastModel::getDefaultStyleTree()
{
    return jam::CssDocument::getOrCreate (juce::Identifier { files::styleSheet })
        ->getValueTree (jam::Format::toType (Id::config), jam::CssDocument::getSheetType (files::styleSheet));
}

juce::ValueTree CastModel::getStyleTree (const jam::ConfigDocument& document)
{
    auto merged { getDefaultStyleTree() };
    setStyleTree (merged, jam::CssDocument::parse (jam::CssWriter {}.getText (document))
                              ->getValueTree (jam::Format::toType (Id::config), jam::CssDocument::getSheetType (files::styleSheet)));
    return merged;
}

const juce::String& CastModel::getOrCreateDefaultThemeText()
{
    static const juce::String defaultText { BinaryData::getString (files::theme) + juce::String::charToString (Chars::newline)
                                            + jam::MarkdownWriter {}.getText (jam::ConfigDocument::toDocument (*jam::CssDocument::getOrCreate (juce::Identifier { files::styleSheet }))) };
    return defaultText;
}

juce::ValueTree CastModel::getOrCreateConfigTree (const juce::File& file,
                                                  const jam::ConfigDocument& defaultDocument,
                                                  const std::function<juce::String()>& getDefaultText,
                                                  const std::function<juce::ValueTree (const jam::ConfigDocument&)>& getTree,
                                                  juce::ValueTree defaultTree)
{
    if (const auto fileDocument { jam::ConfigDocument::getOrCreateFileDocument (file, defaultDocument, getDefaultText) }; fileDocument != nullptr)
    {
        jam::Document::Validator::Rules rules {};
        jam::ConfigValidator::addRules (rules, defaultDocument);
        jam::ConfigValidator::addTableRules (rules, defaultDocument);

        if (jam::Document::Validator::isValid (rules, *fileDocument).wasOk())
            return getTree (*fileDocument);
    }

    return defaultTree;
}

void CastModel::loadFromPath()
{
    const auto& userDocument { *jam::ConfigDocument::getOrCreate (juce::Identifier { files::settings }) };
    const auto& themeDocument { *jam::ConfigDocument::getOrCreate (juce::Identifier { files::theme }, getOrCreateDefaultThemeText()) };

    const auto keys { getOrCreateConfigTree (getConfigFile (files::settings), userDocument,
                                             [] { return BinaryData::getString (files::settings); },
                                             getKeysTree, getKeysTree (userDocument)) };
    const auto theme { getOrCreateConfigTree (getConfigFile (files::theme), themeDocument,
                                              getOrCreateDefaultThemeText,
                                              getStyleTree, getDefaultStyleTree()) };

    setChild (keys);
    setChild (theme);
}

void CastModel::setChild (juce::ValueTree child)
{
    state.removeChild (state.getChildWithName (child.getType()), nullptr);
    state.appendChild (child, nullptr);
}

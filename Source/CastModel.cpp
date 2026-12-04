#include "CastModel.h"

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

juce::ValueTree CastModel::getUserTree (const jam::ConfigDocument& document)
{
    const auto& defaultDocument { *jam::ConfigDocument::getOrCreate (juce::Identifier { files::settings }) };
    const auto keysTable { getConfigTable (document, Id::keys) };
    const auto defaultKeysTable { getConfigTable (defaultDocument, Id::keys) };
    const jam::SharedInstance<map::CommandId> commandIds { std::in_place };
    juce::ValueTree keys { jam::Format::toType (Id::keys) };

    for (const auto& child : jam::TextEditor::getDefaultKeys())
        keys.appendChild (child.createCopy(), nullptr);

    for (const auto commandId : { map::CommandId::quit, map::CommandId::rerun, map::CommandId::cancel })
    {
        const auto keyType { jam::Format::toType (commandIds->get (commandId)) };

        if (keysTable.hasProperty (keyType))
            keys.appendChild (juce::ValueTree { keyType, { { Id::value, keysTable.getProperty (keyType) } } }, nullptr);
        else if (defaultKeysTable.hasProperty (keyType))
            keys.appendChild (juce::ValueTree { keyType, { { Id::value, defaultKeysTable.getProperty (keyType) } } }, nullptr);
    }

    auto preferences { getConfigTable (document, Id::preferences) };
    const auto defaultPreferences { getConfigTable (defaultDocument, Id::preferences) };
    const auto closeKey { jam::Format::toType (Id::closeWhenFinished) };

    if (not preferences.isValid())
        preferences = defaultPreferences;
    else if (not preferences.hasProperty (closeKey) and defaultPreferences.hasProperty (closeKey))
        preferences.setProperty (closeKey, defaultPreferences.getProperty (closeKey), nullptr);

    return juce::ValueTree { jam::Format::toType (Id::config), {}, { keys, preferences } };
}

juce::ValueTree CastModel::getDefaultStyleTree()
{
    return jam::CssDocument::getOrCreate (juce::Identifier { files::styleSheet })
        ->getValueTree (jam::Format::toType (Id::config), jam::CssDocument::getSheetType (files::styleSheet));
}

juce::ValueTree CastModel::getStyleTree (const jam::ConfigDocument& document)
{
    auto merged { getDefaultStyleTree() };
    const auto disk { jam::CssDocument::parse (jam::CssWriter {}.getText (document))
                          ->getValueTree (jam::Format::toType (Id::config), jam::CssDocument::getSheetType (files::styleSheet)) };
    jam::Model::setValuesFrom (merged, disk);
    jam::Model::addChildrenFrom (merged, disk);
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

    auto userTree { getOrCreateConfigTree (getConfigFile (files::settings), userDocument,
                                           [] { return BinaryData::getString (files::settings); },
                                           getUserTree, getUserTree (userDocument)) };
    const auto theme { getOrCreateConfigTree (getConfigFile (files::theme), themeDocument,
                                              getOrCreateDefaultThemeText,
                                              getStyleTree, getDefaultStyleTree()) };
    auto keys { userTree.getChildWithName (jam::Format::toType (Id::keys)) };
    const auto preferences { userTree.getChildWithName (jam::Format::toType (Id::preferences)) };

    userTree.removeChild (keys, nullptr);
    setChild (keys);
    setChild (theme);
    storeValue (jam::Format::toType (Id::cast), Id::closeWhenFinished,
                static_cast<bool> (preferences.getProperty (jam::Format::toType (Id::closeWhenFinished), false)) ? 1 : 0);
}

void CastModel::setChild (juce::ValueTree child)
{
    state.removeChild (state.getChildWithName (child.getType()), nullptr);
    state.appendChild (child, nullptr);
}

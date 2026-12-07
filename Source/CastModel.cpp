#include "CastModel.h"

CastModel* CastModel::getInstance() noexcept
{
    return jam::SharedInstance<CastModel>::getInstance();
}

CastModel::CastModel()
    : jam::Model (jam::Identifier::toType (Id::cast))
{
    jam::ModelLayout::addParameters (*this, *jam::MarkdownDocument::getOrCreate (files::parameters));

    auto consoleRow { getOrCreateChildWithName (jam::Identifier::toType (Id::console)) };
    createAndAddParameter<jam::Parameter<int>> (consoleRow, Id::shellExited, 1);
    createAndAddParameter<jam::Parameter<int>> (consoleRow, Id::numShellExits, 0);
    createAndAddParameter<jam::Parameter<int64_t>> (consoleRow, Id::winsize, int64_t { 0 });
}

juce::File CastModel::getConfigFile (const jam::String& fileName)
{
    static constexpr const char* configDirectoryName { ".config" };
    const auto directory { juce::File::getSpecialLocation (juce::File::userHomeDirectory)
                               .getChildFile (configDirectoryName)
                               .getChildFile (ProjectInfo::projectName) };
    return fileName.isEmpty() ? directory : directory.getChildFile (fileName.toJuceString());
}

juce::ValueTree CastModel::getConfigTable (const jam::ConfigDocument& document, const jam::Identifier& tableId)
{
    auto tables { document.getValueTree (jam::Identifier::toType (Id::config)) };
    auto table { tables.getChildWithName (jam::Identifier::toType (tableId).toJuceIdentifier()) };
    tables.removeChild (table, nullptr);
    return table;
}

juce::ValueTree CastModel::getUserTree (const jam::ConfigDocument& document)
{
    const auto& defaultDocument { *jam::ConfigDocument::getOrCreate (files::settings) };
    const auto keysTable { getConfigTable (document, Id::keys) };
    const auto defaultKeysTable { getConfigTable (defaultDocument, Id::keys) };
    const jam::SharedInstance<map::CommandId> commandIds { std::in_place };
    juce::ValueTree keys { jam::Identifier::toType (Id::keys).toJuceIdentifier() };

    for (const auto& child : jam::TextEditor::getDefaultKeys())
        keys.appendChild (child.createCopy(), nullptr);

    for (const auto commandId : { map::CommandId::quit, map::CommandId::rerun, map::CommandId::cancel })
    {
        const auto keyType { jam::Identifier::toType (commandIds->get (commandId)).toJuceIdentifier() };

        if (keysTable.hasProperty (keyType))
            keys.appendChild (juce::ValueTree { keyType, { { Id::value.toJuceIdentifier(), keysTable.getProperty (keyType) } } }, nullptr);
        else if (defaultKeysTable.hasProperty (keyType))
            keys.appendChild (juce::ValueTree { keyType, { { Id::value.toJuceIdentifier(), defaultKeysTable.getProperty (keyType) } } }, nullptr);
    }

    auto preferences { getConfigTable (document, Id::preferences) };
    const auto defaultPreferences { getConfigTable (defaultDocument, Id::preferences) };
    const auto closeKey { jam::Identifier::toType (Id::closeWhenFinished).toJuceIdentifier() };

    if (not preferences.isValid())
        preferences = defaultPreferences;
    else if (not preferences.hasProperty (closeKey) and defaultPreferences.hasProperty (closeKey))
        preferences.setProperty (closeKey, defaultPreferences.getProperty (closeKey), nullptr);

    return juce::ValueTree { jam::Identifier::toType (Id::config).toJuceIdentifier(), {}, { keys, preferences } };
}

juce::ValueTree CastModel::getDefaultStyleTree()
{
    return jam::CssDocument::getOrCreate (files::styleSheet)
        ->getValueTree (jam::Identifier::toType (Id::config), jam::CssDocument::getSheetType (files::styleSheet));
}
juce::ValueTree CastModel::getStyleTree (const jam::ConfigDocument& document)
{
    auto merged { getDefaultStyleTree() };
    const auto disk { jam::CssDocument::parse (jam::CssWriter {}.getText (document))
                          ->getValueTree (jam::Identifier::toType (Id::config), jam::CssDocument::getSheetType (files::styleSheet)) };
    jam::Model::setValuesFrom (merged, disk);
    jam::Model::addChildrenFrom (merged, disk);
    return merged;
}

const jam::String& CastModel::getOrCreateDefaultThemeText()
{
    static const jam::String defaultText { BinaryData::getString (files::theme) + jam::String::charToString (Chars::newline)
                                           + jam::MarkdownWriter {}.getText (jam::ConfigDocument::toDocument (*jam::CssDocument::getOrCreate (files::styleSheet))) };
    return defaultText;
}

juce::ValueTree CastModel::getOrCreateConfigTree (const juce::File& file,
                                                  const jam::ConfigDocument& defaultDocument,
                                                  const std::function<jam::String()>& getDefaultText,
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
    const auto& userDocument { *jam::ConfigDocument::getOrCreate (files::settings) };
    const auto& themeDocument { *jam::ConfigDocument::getOrCreate (files::theme, getOrCreateDefaultThemeText()) };

    auto userTree { getOrCreateConfigTree (getConfigFile (files::settings.toString()), userDocument,
                                           [] { return BinaryData::getString (files::settings); },
                                           getUserTree, getUserTree (userDocument)) };
    const auto themeFile { getConfigFile (files::theme.toString()) };
    auto theme { getOrCreateConfigTree (themeFile, themeDocument,
                                        getOrCreateDefaultThemeText,
                                        getStyleTree, getDefaultStyleTree()) };
    jam::StyleManager::setFlex (theme, themeFile.getParentDirectory());

    auto keys { userTree.getChildWithName (jam::Identifier::toType (Id::keys).toJuceIdentifier()) };
    const auto preferences { userTree.getChildWithName (jam::Identifier::toType (Id::preferences).toJuceIdentifier()) };

    userTree.removeChild (keys, nullptr);
    setChild (keys);
    setChild (theme);
    storeValue (jam::Identifier::toType (Id::cast), Id::closeWhenFinished,
                static_cast<bool> (preferences.getProperty (jam::Identifier::toType (Id::closeWhenFinished).toJuceIdentifier(), false)) ? 1 : 0);
}

void CastModel::setChild (juce::ValueTree child)
{
    state.removeChild (state.getChildWithName (child.getType()), nullptr);
    state.appendChild (child, nullptr);
}

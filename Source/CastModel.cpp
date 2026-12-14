#include "CastModel.h"

CastModel* CastModel::getInstance() noexcept
{
    return jam::SharedInstance<CastModel>::getInstance();
}

CastModel::CastModel()
    : jam::Model { jam::Identifier::toType (Id::cast) }
{
    jam::ModelLayout::addParameters (*this, *jam::MarkdownDocument::getOrCreate (files::parameters));

    const auto consoleTag { jam::Identifier::toType (Id::console) };
    addInt (consoleTag, Id::shellExited, 1);
    addInt (consoleTag, Id::numShellExits, 0);
    addInt64 (consoleTag, Id::winsize, int64_t { 0 });
}

juce::File CastModel::getConfigFile (const jam::String& fileName)
{
    static constexpr const char* configDirectoryName { ".config" };
    const auto directory { juce::File::getSpecialLocation (juce::File::userHomeDirectory)
                               .getChildFile (configDirectoryName)
                               .getChildFile (ProjectInfo::projectName) };
    return fileName.isEmpty() ? directory : directory.getChildFile (fileName.toJuceString());
}

jam::Properties CastModel::getConfigTable (const jam::ConfigDocument& document, const jam::Identifier& tableId)
{
    auto tables { document.getProperties (jam::Identifier::toType (Id::config)) };
    auto table { tables.getChildWithName (jam::Identifier::toType (tableId)) };
    tables.removeChild (table, nullptr);
    return table;
}

jam::Properties CastModel::getUserTree (const jam::ConfigDocument& document)
{
    const auto& defaultDocument { *jam::ConfigDocument::getOrCreate (files::settings) };
    const auto keysTable { getConfigTable (document, Id::keys) };
    const auto defaultKeysTable { getConfigTable (defaultDocument, Id::keys) };
    const jam::SharedInstance<map::CommandId> commandIds { std::in_place };
    jam::Properties keys { jam::Identifier::toType (Id::keys) };

    for (const auto& child : jam::TextEditor::getDefaultKeys())
        keys.appendChild (child.createCopy(), nullptr);

    for (const auto commandId : { map::CommandId::quit, map::CommandId::rerun, map::CommandId::cancel })
    {
        const auto keyType { jam::Identifier::toType (commandIds->get (commandId)) };

        if (keysTable.hasProperty (keyType))
        {
            jam::Properties entry { keyType };
            entry.setProperty (Id::value, keysTable.getProperty (keyType), nullptr);
            keys.appendChild (entry, nullptr);
        }
        else if (defaultKeysTable.hasProperty (keyType))
        {
            jam::Properties entry { keyType };
            entry.setProperty (Id::value, defaultKeysTable.getProperty (keyType), nullptr);
            keys.appendChild (entry, nullptr);
        }
    }

    auto preferences { getConfigTable (document, Id::preferences) };
    const auto defaultPreferences { getConfigTable (defaultDocument, Id::preferences) };
    const auto closeKey { jam::Identifier::toType (Id::closeWhenFinished) };

    if (not preferences.isValid())
        preferences = defaultPreferences;
    else if (not preferences.hasProperty (closeKey) and defaultPreferences.hasProperty (closeKey))
        preferences.setProperty (closeKey, defaultPreferences.getProperty (closeKey), nullptr);

    jam::Properties config { jam::Identifier::toType (Id::config) };
    config.appendChild (keys, nullptr);
    config.appendChild (preferences, nullptr);
    return config;
}

jam::Properties CastModel::getDefaultStyleTree()
{
    return jam::CssDocument::getOrCreate (files::styleSheet)
        ->getProperties (jam::Identifier::toType (Id::config), jam::CssDocument::getSheetType (files::styleSheet));
}

jam::Properties CastModel::getStyleTree (const jam::ConfigDocument& document)
{
    auto merged { getDefaultStyleTree() };
    const auto disk { jam::CssDocument::parse (jam::CssWriter {}.getText (document))
                          ->getProperties (jam::Identifier::toType (Id::config), jam::CssDocument::getSheetType (files::styleSheet)) };
    jam::Properties::setValuesFrom (merged, disk);
    jam::Properties::addChildrenFrom (merged, disk);
    return merged;
}

const jam::String& CastModel::getOrCreateDefaultThemeText()
{
    static const jam::String defaultText { BinaryData::getString (files::theme) + jam::String::charToString (Chars::newline)
                                           + jam::MarkdownWriter {}.getText (jam::ConfigDocument::toDocument (*jam::CssDocument::getOrCreate (files::styleSheet))) };
    return defaultText;
}

jam::Properties CastModel::getOrCreateConfigTree (const juce::File& file,
                                                  const jam::ConfigDocument& defaultDocument,
                                                  const std::function<jam::String()>& getDefaultText,
                                                  const std::function<jam::Properties (const jam::ConfigDocument&)>& getTree,
                                                  jam::Properties defaultTree)
{
    if (const auto fileDocument { jam::ConfigDocument::getOrCreateFileDocument (jam::File { file.getFullPathName().toRawUTF8() }, defaultDocument, getDefaultText) }; fileDocument != nullptr)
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
    jam::StyleSheet::setFlex (theme, themeFile.getParentDirectory());

    auto keys { userTree.getChildWithName (jam::Identifier::toType (Id::keys)) };
    const auto preferences { userTree.getChildWithName (jam::Identifier::toType (Id::preferences)) };

    userTree.removeChild (keys, nullptr);
    setChild (keys);
    setChild (theme);
    storeValue (jam::Identifier::toType (Id::cast), Id::closeWhenFinished,
                jam::PropertyConvert::toBool (preferences.getProperty (jam::Identifier::toType (Id::closeWhenFinished), false)) ? 1 : 0);
}

void CastModel::setChild (jam::Properties child)
{
    auto& root { getProperties() };
    root.removeChild (root.getChildWithName (child.getType()), nullptr);
    root.appendChild (child, nullptr);
}

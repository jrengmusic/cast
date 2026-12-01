/*******************************************************************************
                        Codegen Annotated Source of Truth
————————————————————————————————————————————————————————————————————————————————

            ░░████████████░░████████████░░████████████░░████████████
            ░░████  ░░████░░████  ░░████░░████  ░░████    ░░████
            ░░████        ░░████  ░░████░░████            ░░████
            ░░████        ░░████████████░░████████████    ░░████
            ░░████        ░░████  ░░████        ░░████    ░░████
            ░░████  ░░████░░████  ░░████░░████  ░░████    ░░████
            ░░████████████░░████  ░░████░░████████████    ░░████

————————————————————————————————————————————————————————————————————————————————
                         FOR YOUR EYES ONLY, DO NOT EDIT
********************************************************************************/

/**
 * @file Identifiers.h
 * @brief CAST's identifier and transform-name vocabulary.
 */

#pragma once

namespace Id
{
/*_____________________________________________________________________________*/

/**
 * @brief Identifier and transform-name constants CAST stamps and reads.
 *
 * juce::Identifier entries are the provenance and state keys the engine
 * stamps at parse and reads by name (§11.1). juce::String entries name the
 * transform operations a format cell may declare (§8).
 */

extern const juce::Identifier argument;        ///< Toolchain table argument column.
extern const juce::Identifier assumeFilename;  ///< --assume-filename CLI flag word — stdin style search start.
extern const juce::String     backgroundPrefix;///< Dmg background image file-name prefix.
extern const juce::Identifier banner;          ///< Banner artwork key.
extern const juce::Identifier bannerClose;
extern const juce::Identifier bannerOpen;
extern const juce::Identifier begin;
extern const juce::Identifier blockClose;
extern const juce::Identifier blockLine;       ///< Block-comment continuation-line glyph key.
extern const juce::Identifier blockOpen;
extern const juce::Identifier bundleColumn;    ///< --pack layout option word.
extern const juce::Identifier chain;           ///< Owning wrapper's shape ordinal of a private element.
extern const juce::Identifier date;            ///< Reserved date token name.
extern const juce::String     dmg;             ///< Dmg archive extension.
extern const juce::Identifier doubleDash;      ///< Double-dash delimiter.
extern const juce::String     dsStore;         ///< Finder layout file name.
extern const juce::Identifier firstRow;        ///< --pack layout option word.
extern const juce::String     hdiutil;         ///< Dmg image tool command.
extern const juce::Identifier help;
extern const juce::Identifier iconSize;        ///< --pack layout option word.
extern const juce::Identifier linkColumn;      ///< --pack layout option word.
extern const juce::Identifier p;
extern const juce::Identifier pack;            ///< --pack CLI flag word.
extern const juce::Identifier rowSpacing;      ///< --pack layout option word.
extern const juce::Identifier syncBoundary;    ///< Sync identity-row boundary column key.
extern const juce::Identifier brief;           ///< Brief documentation key.
extern const juce::Identifier filePrefix;      ///< Sync composed identity key — file-name prefix.
extern const juce::Identifier flag;            ///< Toolchain table flag column.
extern const juce::String     fromCodepoint;   ///< Codepoint decode operation.
extern const juce::String     fromUTF8;        ///< UTF-8 decode operation.
extern const juce::Identifier identity;        ///< Sync info-file identity table name.
extern const juce::Identifier ignore;          ///< Sync info-file ignore table name.
extern const juce::Identifier inPlace;         ///< -i CLI flag word — format in place.
extern const juce::String     join;            ///< Join text operation.
extern const juce::Identifier kernel;          ///< Sync module-row class keyword — a walked directory.
extern const juce::Identifier lineWrap;        ///< Prose reflow width CLI flag word.
extern const juce::Identifier list;            ///< Reserved expansion token name.
extern const juce::Identifier macroPrefix;     ///< Sync composed identity key — macro-name prefix.
extern const juce::Identifier noBanner;        ///< Banner-suppressing fence-prefix marker.
extern const juce::Identifier noFormat;        ///< Formatless-column marker.
extern const juce::Identifier owner;           ///< Wrapper's parent shape ordinal.
extern const juce::Identifier placeholder;     ///< Placeholder token name.
extern const juce::Identifier rows;            ///< --tables JSON output key.
extern const juce::Identifier separator;       ///< Separator column key.
extern const juce::Identifier cast;            ///< Sync info-file cast table name.
extern const juce::Identifier patch;           ///< Sync info-file patch table name.
extern const juce::Identifier resources;       ///< Sync info-file resources table name.
extern const juce::Identifier submodule;       ///< Sync info-file submodule table name.
extern const juce::Identifier symbol;          ///< Index symbol column key.
extern const juce::Identifier sync;            ///< --sync CLI flag word.
extern const juce::Identifier tables;          ///< --tables CLI flag word and JSON output key.
extern const juce::Identifier templatePath;    ///< Template file path stamp.
extern const juce::String     toCamel;         ///< camelCase operation.
extern const juce::String     toCodepoint;     ///< Codepoint encode operation.
extern const juce::Identifier toComment;
extern const juce::Identifier toCommentBlock;
extern const juce::String     toFileName;      ///< File-name transform operation.
extern const juce::String     toHex;           ///< Hex encode operation.
extern const juce::String     toKebab;         ///< kebab-case operation.
extern const juce::Identifier tokenModule;
extern const juce::String     toLiteral;       ///< Literal delimiting/escaping operation.
extern const juce::Identifier toolchain;       ///< Reserved toolchain manifest table.
extern const juce::String     toPascal;        ///< PascalCase operation.
extern const juce::String     toScreamingSnake;///< SCREAMING_SNAKE_CASE operation.
extern const juce::String     toSnake;         ///< snake_case operation.
extern const juce::String     toTitle;         ///< Title Case operation.
extern const juce::String     toUpper;         ///< UPPERCASE operation.
extern const juce::String     toUTF8;          ///< UTF-8 encode operation.
extern const juce::Identifier windowLeft;      ///< --pack layout option word.
extern const juce::Identifier windowTop;       ///< --pack layout option word.
extern const juce::Identifier console;         ///< TUI console subtree key.
extern const juce::Identifier errorCount;      ///< TUI error counter key.
extern const juce::Identifier exitCode;        ///< TUI toolchain exit code key.
extern const juce::Identifier footer;          ///< TUI footer text key.
extern const juce::Identifier header;          ///< TUI header container key.
extern const juce::Identifier isRunning;       ///< TUI active toolchain flag key.
extern const juce::Identifier minColumns;      ///< TUI minimum terminal columns metric key.
extern const juce::Identifier minRows;         ///< TUI minimum terminal rows metric key.
extern const juce::Identifier progress;        ///< TUI build progress fraction key.
extern const juce::Identifier projectInfo;     ///< Project info manifest table key.
extern const juce::Identifier projectName;     ///< Project display name key.
extern const juce::Identifier warningCount;    ///< TUI warning counter key.
extern const juce::Identifier wiring;          ///< Manifest wiring-table classification.
extern const juce::Identifier word;            ///< Sync identity-row boundary keyword — whole-word matching.
extern const juce::String     zip;             ///< Zip archive extension.

/**______________________________END OF NAMESPACE______________________________*/
}// namespace Id
namespace map
{
/*_____________________________________________________________________________*/

/** @brief Command-id to command-name map for CAST TUI. */
struct CommandId : public jam::Bimap<int, juce::Identifier>
{
    CommandId() : jam::Bimap<int, juce::Identifier> { {
            { quit,   juce::Identifier { "quit" } },
            { rerun,  juce::Identifier { "rerun" } },
            { cancel, juce::Identifier { "cancel" } },
    } } {}

    enum value : int
    {
        quit   = 0x4b00001,
        rerun  = 0x4b00002,
        cancel = 0x4b00003,
    };

    static CommandId* getInstance() noexcept
    {
        return jam::SharedInstance<CommandId>::getInstance();
    }
};
/** @brief Build and compiler diagnostic keywords for CastConsoleDocument. */
struct ConsoleKeyword : public jam::Bimap<int>
{
    ConsoleKeyword() : jam::Bimap<int> { {
            { tokenError,       juce::String::fromUTF8 ("error") },
            { tokenFatal,       juce::String::fromUTF8 ("fatal") },
            { tokenFailed,      juce::String::fromUTF8 ("FAILED") },
            { tokenWarning,     juce::String::fromUTF8 ("warning") },
            { tokenWarn,        juce::String::fromUTF8 ("WARN") },
            { tokenNote,        juce::String::fromUTF8 ("note") },
            { tokenBuilding,    juce::String::fromUTF8 ("Building") },
            { tokenLinking,     juce::String::fromUTF8 ("Linking") },
            { tokenGenerating,  juce::String::fromUTF8 ("Generating") },
            { tokenConfiguring, juce::String::fromUTF8 ("Configuring") },
    } } {}

    enum value : int
    {
        tokenError       = 1,
        tokenFatal       = 2,
        tokenFailed      = 3,
        tokenWarning     = 4,
        tokenWarn        = 5,
        tokenNote        = 6,
        tokenBuilding    = 7,
        tokenLinking     = 8,
        tokenGenerating  = 9,
        tokenConfiguring = 10,
    };

    static ConsoleKeyword* getInstance() noexcept
    {
        return jam::SharedInstance<ConsoleKeyword>::getInstance();
    }
};

/**______________________________END OF NAMESPACE______________________________*/
}// namespace map

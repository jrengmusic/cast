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

/** @brief Identifier and transform-name constants CAST stamps and reads. */

extern const jam::Identifier argument;         ///< Toolchain table argument column.
extern const jam::Identifier assumeFilename;   ///< --assume-filename CLI flag word — stdin style search start.
extern const jam::Identifier backgroundPrefix; ///< Dmg background image file-name prefix.
extern const jam::Identifier banner;           ///< Banner artwork key.
extern const jam::Identifier bannerClose;      ///< Banner closing delimiter key.
extern const jam::Identifier bannerOpen;       ///< Banner opening delimiter key.
extern const jam::Identifier begin;            ///< Block or range opening marker key.
extern const jam::Identifier blockClose;       ///< Block-comment closing delimiter key.
extern const jam::Identifier blockLine;        ///< Block-comment continuation-line glyph key.
extern const jam::Identifier blockOpen;        ///< Block-comment opening delimiter key.
extern const jam::Identifier bundleColumn;     ///< --pack layout option word.
extern const jam::Identifier chain;            ///< Owning wrapper's shape ordinal of a private element.
extern const jam::Identifier date;             ///< Reserved date token name.
extern const jam::Identifier dmg;              ///< Dmg archive extension.
extern const jam::Identifier doubleDash;       ///< Double-dash delimiter.
extern const jam::Identifier dsStore;          ///< Finder layout file name.
extern const jam::Identifier firstRow;         ///< --pack layout option word.
extern const jam::Identifier hdiutil;          ///< Dmg image tool command.
extern const jam::Identifier help;             ///< --help CLI flag word.
extern const jam::Identifier iconSize;         ///< --pack layout option word.
extern const jam::Identifier linkColumn;       ///< --pack layout option word.
extern const jam::Identifier p;                ///< -p CLI short flag word.
extern const jam::Identifier pack;             ///< --pack CLI flag word.
extern const jam::Identifier binary;           ///< --binary CLI flag word.
extern const jam::Identifier header;           ///< --header CLI option word for --binary.
extern const jam::Identifier icns;             ///< --icon output extension word, icns.
extern const jam::Identifier ico;              ///< --icon output extension word, ico.
extern const jam::Identifier namespaceName;    ///< --namespace CLI option word for --binary.
extern const jam::Identifier rowSpacing;       ///< --pack layout option word.
extern const jam::Identifier syncBoundary;     ///< Sync identity-row boundary column key.
extern const jam::Identifier brief;            ///< Brief documentation key.
extern const jam::Identifier filePrefix;       ///< Sync composed identity key — file-name prefix.
extern const jam::Identifier flag;             ///< Toolchain table flag column.
extern const jam::Identifier fromCodepoint;    ///< Codepoint decode operation.
extern const jam::Identifier fromUTF8;         ///< UTF-8 decode operation.
extern const jam::Identifier identity;         ///< Sync info-file identity table name.
extern const jam::Identifier ignore;           ///< Sync info-file ignore table name.
extern const jam::Identifier inPlace;          ///< -i CLI flag word — format in place.
extern const jam::Identifier join;             ///< Join text operation.
extern const jam::Identifier kernel;           ///< Sync module-row class keyword — a walked directory.
extern const jam::Identifier list;             ///< Reserved expansion token name.
extern const jam::Identifier macroPrefix;      ///< Sync composed identity key — macro-name prefix.
extern const jam::Identifier noBanner;         ///< Banner-suppressing fence-prefix marker.
extern const jam::Identifier noFormat;         ///< Formatless-column marker.
extern const jam::Identifier owner;            ///< Wrapper's parent shape ordinal.
extern const jam::Identifier placeholder;      ///< Placeholder token name.
extern const jam::Identifier rows;             ///< --tables JSON output key.
extern const jam::Identifier separator;        ///< Separator column key.
extern const jam::Identifier cast;             ///< Sync info-file cast table name.
extern const jam::Identifier patch;            ///< Sync info-file patch table name.
extern const jam::Identifier resources;        ///< Sync info-file resources table name.
extern const jam::Identifier submodule;        ///< Sync info-file submodule table name.
extern const jam::Identifier symbol;           ///< Index symbol column key.
extern const jam::Identifier sync;             ///< --sync CLI flag word.
extern const jam::Identifier tables;           ///< --tables CLI flag word and JSON output key.
extern const jam::Identifier templatePath;     ///< Template file path stamp.
extern const jam::Identifier toCamel;          ///< camelCase operation.
extern const jam::Identifier toCodepoint;      ///< Codepoint encode operation.
extern const jam::Identifier toComment;        ///< Line-comment formatting operation.
extern const jam::Identifier toCommentBlock;   ///< Block-comment formatting operation.
extern const jam::Identifier toFileName;       ///< File-name transform operation.
extern const jam::Identifier toHex;            ///< Hex encode operation.
extern const jam::Identifier toKebab;          ///< kebab-case operation.
extern const jam::Identifier tokenModule;      ///< Reserved module token name.
extern const jam::Identifier toolchain;        ///< Toolchain command table key.
extern const jam::Identifier toLiteral;        ///< Literal delimiting/escaping operation.
extern const jam::Identifier toPascal;         ///< PascalCase operation.
extern const jam::Identifier toScreamingSnake; ///< SCREAMING_SNAKE_CASE operation.
extern const jam::Identifier toSnake;          ///< snake_case operation.
extern const jam::Identifier toTitle;          ///< Title Case operation.
extern const jam::Identifier toUpper;          ///< UPPERCASE operation.
extern const jam::Identifier toUTF8;           ///< UTF-8 encode operation.
extern const jam::Identifier windowLeft;       ///< --pack layout option word.
extern const jam::Identifier windowTop;        ///< --pack layout option word.
extern const jam::Identifier console;          ///< TUI console subtree key.
extern const jam::Identifier errorCount;       ///< TUI error counter key.
extern const jam::Identifier exitCode;         ///< TUI toolchain exit code key.
extern const jam::Identifier footer;           ///< TUI footer text key.
extern const jam::Identifier isRunning;        ///< TUI active toolchain flag key.
extern const jam::Identifier minColumns;       ///< TUI minimum terminal columns metric key.
extern const jam::Identifier minRows;          ///< TUI minimum terminal rows metric key.
extern const jam::Identifier progress;         ///< TUI build progress fraction key.
extern const jam::Identifier projectInfo;      ///< Project info manifest table key.
extern const jam::Identifier projectName;      ///< Project display name key.
extern const jam::Identifier warningCount;     ///< TUI warning counter key.
extern const jam::Identifier wiring;           ///< Manifest wiring-table classification.
extern const jam::Identifier word;             ///< Sync identity-row boundary keyword — whole-word matching.
extern const jam::Identifier zip;              ///< Zip archive extension.
extern const jam::Identifier closeWhenFinished;///< TUI preference to close console on clean finish.
extern const jam::Identifier preferences;      ///< User settings preferences table key.
extern const jam::Identifier mcp;              ///< --mcp CLI flag word.
extern const jam::Identifier generate;         ///< --generate CLI flag word and MCP generate tool name.
extern const jam::Identifier build;            ///< MCP build tool name.
extern const jam::Identifier files;            ///< MCP tables and generate file-list key.
extern const jam::Identifier column;           ///< MCP tables row-filter column key.
extern const jam::Identifier match;            ///< MCP tables case-insensitive substring filter key.
extern const jam::Identifier limit;            ///< MCP tables maximum rows per table key.
extern const jam::Identifier styleFile;        ///< MCP optional explicit style file path key.
extern const jam::Identifier formatOnly;       ///< MCP generate format-only mode flag key.
extern const jam::Identifier skipFormat;       ///< MCP generate and build skip-format flag key.
extern const jam::Identifier outputDirectory;  ///< MCP generate output directory override key.
extern const jam::Identifier sourceRoot;       ///< MCP generate sync source root key.
extern const jam::Identifier targetRoot;       ///< MCP generate sync target root key.
extern const jam::Identifier writtenFiles;     ///< MCP generate written file paths output key.
extern const jam::Identifier diagnostics;      ///< MCP build verbatim diagnostic output key.

/**______________________________END OF NAMESPACE______________________________*/
}// namespace Id
namespace map
{
/*_____________________________________________________________________________*/

/** @brief Command-id to command-name map for CAST TUI. */
struct CommandId : public jam::Bimap<int, jam::Identifier>
{
    CommandId() : jam::Bimap<int, jam::Identifier> { {
            { quit,   jam::Identifier { "quit" } },
            { rerun,  jam::Identifier { "rerun" } },
            { cancel, jam::Identifier { "cancel" } },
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

/**______________________________END OF NAMESPACE______________________________*/
}// namespace map

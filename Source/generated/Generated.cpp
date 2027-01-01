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

#include <jam.h>
#include "Generated.h"

namespace Id
{
/*_____________________________________________________________________________*/

/** @brief Identifier and transform-name constants CAST stamps and reads. */

    const jam::Identifier argument          { "argument" };
    const jam::Identifier assumeFilename    { "assume-filename" };
    const jam::Identifier backgroundPrefix  { ".background" };
    const jam::Identifier banner            { "banner" };
    const jam::Identifier bannerClose       { "bannerClose" };
    const jam::Identifier bannerOpen        { "bannerOpen" };
    const jam::Identifier begin             { "begin" };
    const jam::Identifier blockClose        { "blockClose" };
    const jam::Identifier blockLine         { "blockLine" };
    const jam::Identifier blockOpen         { "blockOpen" };
    const jam::Identifier bundleColumn      { "bundle-column" };
    const jam::Identifier chain             { "chain" };
    const jam::Identifier date              { "date" };
    const jam::Identifier dmg               { "dmg" };
    const jam::Identifier doubleDash        { "--" };
    const jam::Identifier dsStore           { ".DS_Store" };
    const jam::Identifier firstRow          { "first-row" };
    const jam::Identifier hdiutil           { "hdiutil" };
    const jam::Identifier help              { "help" };
    const jam::Identifier iconSize          { "icon-size" };
    const jam::Identifier linkColumn        { "link-column" };
    const jam::Identifier p                 { "p" };
    const jam::Identifier pack              { "pack" };
    const jam::Identifier binary            { "binary" };
    const jam::Identifier header            { "header" };
    const jam::Identifier icns              { "icns" };
    const jam::Identifier ico               { "ico" };
    const jam::Identifier namespaceName     { "namespace" };
    const jam::Identifier rowSpacing        { "row-spacing" };
    const jam::Identifier syncBoundary      { "boundary" };
    const jam::Identifier brief             { "brief" };
    const jam::Identifier filePrefix        { "filePrefix" };
    const jam::Identifier flag              { "flag" };
    const jam::Identifier fromCodepoint     { "from codepoint" };
    const jam::Identifier fromUTF8          { "from UTF8" };
    const jam::Identifier identity          { "identity" };
    const jam::Identifier ignore            { "ignore" };
    const jam::Identifier inPlace           { "i" };
    const jam::Identifier join              { "join" };
    const jam::Identifier kernel            { "kernel" };
    const jam::Identifier list              { "list" };
    const jam::Identifier macroPrefix       { "macroPrefix" };
    const jam::Identifier noBanner          { "no-banner" };
    const jam::Identifier noFormat          { "no-format" };
    const jam::Identifier owner             { "owner" };
    const jam::Identifier placeholder       { "placeholder" };
    const jam::Identifier rows              { "rows" };
    const jam::Identifier separator         { "separator" };
    const jam::Identifier cast              { "cast" };
    const jam::Identifier patch             { "patch" };
    const jam::Identifier resources         { "resources" };
    const jam::Identifier submodule         { "submodule" };
    const jam::Identifier symbol            { "symbol" };
    const jam::Identifier sync              { "sync" };
    const jam::Identifier tables            { "tables" };
    const jam::Identifier templatePath      { "template" };
    const jam::Identifier toCamel           { "to camel" };
    const jam::Identifier toCodepoint       { "to codepoint" };
    const jam::Identifier toComment         { "toComment" };
    const jam::Identifier toCommentBlock    { "toCommentBlock" };
    const jam::Identifier toFileName        { "to file name" };
    const jam::Identifier toHex             { "to hex" };
    const jam::Identifier toKebab           { "to kebab" };
    const jam::Identifier tokenModule       { "modules" };
    const jam::Identifier toolchain         { "toolchain" };
    const jam::Identifier toLiteral         { "to literal" };
    const jam::Identifier toPascal          { "to pascal" };
    const jam::Identifier toScreamingSnake  { "to screaming snake" };
    const jam::Identifier toSnake           { "to snake" };
    const jam::Identifier toTitle           { "to title" };
    const jam::Identifier toUpper           { "to upper" };
    const jam::Identifier toUTF8            { "to UTF8" };
    const jam::Identifier windowLeft        { "window-left" };
    const jam::Identifier windowTop         { "window-top" };
    const jam::Identifier console           { "console" };
    const jam::Identifier errorCount        { "errorCount" };
    const jam::Identifier exitCode          { "exitCode" };
    const jam::Identifier footer            { "footer" };
    const jam::Identifier isRunning         { "isRunning" };
    const jam::Identifier minColumns        { "minColumns" };
    const jam::Identifier minRows           { "minRows" };
    const jam::Identifier progress          { "progress" };
    const jam::Identifier projectInfo       { "project_info" };
    const jam::Identifier projectName       { "projectName" };
    const jam::Identifier warningCount      { "warningCount" };
    const jam::Identifier wiring            { "wiring" };
    const jam::Identifier word              { "word" };
    const jam::Identifier zip               { "zip" };
    const jam::Identifier closeWhenFinished { "closeWhenFinished" };
    const jam::Identifier preferences       { "preferences" };
    const jam::Identifier mcp               { "mcp" };
    const jam::Identifier generate          { "generate" };
    const jam::Identifier build             { "build" };
    const jam::Identifier files             { "files" };
    const jam::Identifier column            { "column" };
    const jam::Identifier match             { "match" };
    const jam::Identifier limit             { "limit" };
    const jam::Identifier styleFile         { "styleFile" };
    const jam::Identifier formatOnly        { "formatOnly" };
    const jam::Identifier skipFormat        { "skipFormat" };
    const jam::Identifier outputDirectory   { "outputDirectory" };
    const jam::Identifier sourceRoot        { "sourceRoot" };
    const jam::Identifier targetRoot        { "targetRoot" };
    const jam::Identifier writtenFiles      { "writtenFiles" };
    const jam::Identifier diagnostics       { "diagnostics" };

/**______________________________END OF NAMESPACE______________________________*/
}// namespace Id
namespace files
{
/*_____________________________________________________________________________*/

/** @brief File and directory names CAST reads and writes: manifest, help, banner, style files, stdin name, sync info. */

const jam::Identifier castDirectory       { "cast" };
const jam::Identifier castFormat          { ".cast-format" };
const jam::Identifier castFormatAlternate { "_cast-format" };
const jam::Identifier castHelp            { "HELP.frame" };
const jam::Identifier castOutput          { "cast-output.md" };
const jam::Identifier configDirectory     { ".config" };
const jam::Identifier standardInput       { "<stdin>" };
const jam::Identifier parameters          { "parameters.md" };
const jam::Identifier settings            { "settings.md" };
const jam::Identifier modulesInfo         { "modules.md" };
const jam::Identifier castTools           { "tools.json" };

/**______________________________END OF NAMESPACE______________________________*/
}// namespace files
namespace map
{
/*_____________________________________________________________________________*/

const jam::HashMap<jam::String, jam::String> banner
{
    { jam::String { "blueMana"         }, jam::String { "\xe2\x96\x88\xe2\x96\x88\xe2\x96\x88\xe2\x96\x88\xe2\x96\x88\xe2\x96\x88\xe2\x96\x88\xe2\x96\x88\xe2\x96\x88\xe2\x96\x88\xe2\x96\x88\xe2\x96\x88  \xe2\x96\x88\xe2\x96\x88\xe2\x96\x88\xe2\x96\x88\xe2\x96\x88\xe2\x96\x88\xe2\x96\x88\xe2\x96\x88\xe2\x96\x88\xe2\x96\x88\xe2\x96\x88\xe2\x96\x88  \xe2\x96\x88\xe2\x96\x88\xe2\x96\x88\xe2\x96\x88\xe2\x96\x88\xe2\x96\x88\xe2\x96\x88\xe2\x96\x88\xe2\x96\x88\xe2\x96\x88\xe2\x96\x88\xe2\x96\x88  \xe2\x96\x88\xe2\x96\x88\xe2\x96\x88\xe2\x96\x88\xe2\x96\x88\xe2\x96\x88\xe2\x96\x88\xe2\x96\x88\xe2\x96\x88\xe2\x96\x88\xe2\x96\x88\xe2\x96\x88" } },
    { jam::String { "helloSummer"      }, jam::String { "\xe2\x96\x88\xe2\x96\x88\xe2\x96\x88\xe2\x96\x88\xe2\x96\x91\xe2\x96\x91\xe2\x96\x91\xe2\x96\x91\xe2\x96\x88\xe2\x96\x88\xe2\x96\x88\xe2\x96\x88  \xe2\x96\x88\xe2\x96\x88\xe2\x96\x88\xe2\x96\x88\xe2\x96\x91\xe2\x96\x91\xe2\x96\x91\xe2\x96\x91\xe2\x96\x88\xe2\x96\x88\xe2\x96\x88\xe2\x96\x88  \xe2\x96\x88\xe2\x96\x88\xe2\x96\x88\xe2\x96\x88\xe2\x96\x91\xe2\x96\x91\xe2\x96\x91\xe2\x96\x91\xe2\x96\x88\xe2\x96\x88\xe2\x96\x88\xe2\x96\x88  \xe2\x96\x91\xe2\x96\x91\xe2\x96\x91\xe2\x96\x91\xe2\x96\x88\xe2\x96\x88\xe2\x96\x88\xe2\x96\x88\xe2\x96\x91\xe2\x96\x91\xe2\x96\x91\xe2\x96\x91" } },
    { jam::String { "highBlue"         }, jam::String { "\xe2\x96\x88\xe2\x96\x88\xe2\x96\x88\xe2\x96\x88    \xe2\x96\x91\xe2\x96\x91\xe2\x96\x91\xe2\x96\x91  \xe2\x96\x88\xe2\x96\x88\xe2\x96\x88\xe2\x96\x88    \xe2\x96\x88\xe2\x96\x88\xe2\x96\x88\xe2\x96\x88  \xe2\x96\x88\xe2\x96\x88\xe2\x96\x88\xe2\x96\x88    \xe2\x96\x91\xe2\x96\x91\xe2\x96\x91\xe2\x96\x91      \xe2\x96\x88\xe2\x96\x88\xe2\x96\x88\xe2\x96\x88    " } },
    { jam::String { "aquarius"         }, jam::String { "\xe2\x96\x88\xe2\x96\x88\xe2\x96\x88\xe2\x96\x88          \xe2\x96\x88\xe2\x96\x88\xe2\x96\x88\xe2\x96\x88\xe2\x96\x88\xe2\x96\x88\xe2\x96\x88\xe2\x96\x88\xe2\x96\x88\xe2\x96\x88\xe2\x96\x88\xe2\x96\x88  \xe2\x96\x88\xe2\x96\x88\xe2\x96\x88\xe2\x96\x88\xe2\x96\x88\xe2\x96\x88\xe2\x96\x88\xe2\x96\x88\xe2\x96\x88\xe2\x96\x88\xe2\x96\x88\xe2\x96\x88      \xe2\x96\x88\xe2\x96\x88\xe2\x96\x88\xe2\x96\x88    " } },
    { jam::String { "homeworld"        }, jam::String { "\xe2\x96\x88\xe2\x96\x88\xe2\x96\x88\xe2\x96\x88          \xe2\x96\x88\xe2\x96\x88\xe2\x96\x88\xe2\x96\x88\xe2\x96\x91\xe2\x96\x91\xe2\x96\x91\xe2\x96\x91\xe2\x96\x88\xe2\x96\x88\xe2\x96\x88\xe2\x96\x88  \xe2\x96\x91\xe2\x96\x91\xe2\x96\x91\xe2\x96\x91\xe2\x96\x91\xe2\x96\x91\xe2\x96\x91\xe2\x96\x91\xe2\x96\x88\xe2\x96\x88\xe2\x96\x88\xe2\x96\x88      \xe2\x96\x88\xe2\x96\x88\xe2\x96\x88\xe2\x96\x88    " } },
    { jam::String { "oceanBlue"        }, jam::String { "\xe2\x96\x88\xe2\x96\x88\xe2\x96\x88\xe2\x96\x88    \xe2\x96\x88\xe2\x96\x88\xe2\x96\x88\xe2\x96\x88  \xe2\x96\x88\xe2\x96\x88\xe2\x96\x88\xe2\x96\x88    \xe2\x96\x88\xe2\x96\x88\xe2\x96\x88\xe2\x96\x88  \xe2\x96\x88\xe2\x96\x88\xe2\x96\x88\xe2\x96\x88    \xe2\x96\x88\xe2\x96\x88\xe2\x96\x88\xe2\x96\x88      \xe2\x96\x88\xe2\x96\x88\xe2\x96\x88\xe2\x96\x88    " } },
    { jam::String { "swimmer"          }, jam::String { "\xe2\x96\x88\xe2\x96\x88\xe2\x96\x88\xe2\x96\x88\xe2\x96\x88\xe2\x96\x88\xe2\x96\x88\xe2\x96\x88\xe2\x96\x88\xe2\x96\x88\xe2\x96\x88\xe2\x96\x88  \xe2\x96\x88\xe2\x96\x88\xe2\x96\x88\xe2\x96\x88    \xe2\x96\x88\xe2\x96\x88\xe2\x96\x88\xe2\x96\x88  \xe2\x96\x88\xe2\x96\x88\xe2\x96\x88\xe2\x96\x88\xe2\x96\x88\xe2\x96\x88\xe2\x96\x88\xe2\x96\x88\xe2\x96\x88\xe2\x96\x88\xe2\x96\x88\xe2\x96\x88      \xe2\x96\x88\xe2\x96\x88\xe2\x96\x88\xe2\x96\x88    " } },
    { jam::String { "wayBeyondTheBlue" }, jam::String { "\xe2\x96\x91\xe2\x96\x91\xe2\x96\x91\xe2\x96\x91\xe2\x96\x91\xe2\x96\x91\xe2\x96\x91\xe2\x96\x91\xe2\x96\x91\xe2\x96\x91\xe2\x96\x91\xe2\x96\x91  \xe2\x96\x91\xe2\x96\x91\xe2\x96\x91\xe2\x96\x91    \xe2\x96\x91\xe2\x96\x91\xe2\x96\x91\xe2\x96\x91  \xe2\x96\x91\xe2\x96\x91\xe2\x96\x91\xe2\x96\x91\xe2\x96\x91\xe2\x96\x91\xe2\x96\x91\xe2\x96\x91\xe2\x96\x91\xe2\x96\x91\xe2\x96\x91\xe2\x96\x91      \xe2\x96\x91\xe2\x96\x91\xe2\x96\x91\xe2\x96\x91    " } },
};
const jam::HashMap<jam::String, jam::String> manifestSyntax
{
    { "CMakeLists.txt", ".cmake" },
    { "bunfig.toml",    ".toml" },
    { "Cargo.toml",     ".toml" },
    { "go.mod",         ".mod" },
};
const jam::HashMap<jam::String, jam::String> datePatterns
{
    { "yyyy", "%Y" },
    { "yy",   "%y" },
    { "mm",   "%m" },
    { "dd",   "%d" },
};

/**______________________________END OF NAMESPACE______________________________*/
}// namespace map

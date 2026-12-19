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
 * @file HashMaps.h
 * @brief CAST's banner palette and per-extension comment-syntax tables.
 */

#pragma once

namespace map
{
/*_____________________________________________________________________________*/

extern const jam::HashMap<jam::String, jam::String> banner;

//==============================================================================

/**
 * @brief C-family comment syntax — the delimiters for a clang-style target.
 *
 * Carries every frame the `:::[description]:::` marker renders into for a C-like
 * file: the single-line trailing marker (`Id::comment`, `///<`), the block
 * brief marker (`Id::brief`, `@brief`), the block delimiters (`Id::blockOpen`
 * / `Id::blockClose`), and the banner frame (`Id::bannerOpen` /
 * `Id::bannerClose`). Transforms.h and Writer.h read these keys to wrap
 * authored documentation in the output language's own syntax.
 */
struct ClangComment : public jam::HashMap<jam::Identifier, jam::String>
{
    ClangComment() : jam::HashMap<jam::Identifier, jam::String> {
    { Id::comment,     "///<" },
    { Id::brief,       "@brief" },
    { Id::blockOpen,   "/**" },
    { Id::blockLine,   " *" },
    { Id::blockClose,  "*/" },
    { Id::bannerOpen,  "/*******************************************************************************" },
    { Id::bannerClose, "********************************************************************************/" },
    } {}

    static const ClangComment* getInstance() noexcept
    {
        static const ClangComment instance;
        return &instance;
    }
};

//==============================================================================

/**
 * @brief CMake comment syntax.
 *
 * Carries the single-line marker (`Id::comment`, `#`) and the bracket-comment
 * block frame (`#[[` / `]]`), which also serves as the banner frame for
 * CMakeLists.txt and `.cmake` outputs.
 */
struct CmakeComment : public jam::HashMap<jam::Identifier, jam::String>
{
    CmakeComment() : jam::HashMap<jam::Identifier, jam::String> {
    { Id::comment,     "#" },
    { Id::blockOpen,   "#[[" },
    { Id::blockClose,  "]]" },
    { Id::bannerOpen,  "#[[*****************************************************************************" },
    { Id::bannerClose, "******************************************************************************]]" },
    } {}

    static const CmakeComment* getInstance() noexcept
    {
        static const CmakeComment instance;
        return &instance;
    }
};

//==============================================================================

/**
 * @brief CSS comment syntax.
 *
 * Carries the block frame (`Id::blockOpen` / `Id::blockClose`) and the banner
 * frame (`Id::bannerOpen` / `Id::bannerClose`) for a `.css` output. CSS has
 * no single-line marker, so `Id::comment` is absent and documentation renders
 * as a block.
 */
struct CssComment : public jam::HashMap<jam::Identifier, jam::String>
{
    CssComment() : jam::HashMap<jam::Identifier, jam::String> {
    { Id::blockOpen,   "/*" },
    { Id::blockClose,  "*/" },
    { Id::bannerOpen,  "/*******************************************************************************" },
    { Id::bannerClose, "********************************************************************************/" },
    } {}

    static const CssComment* getInstance() noexcept
    {
        static const CssComment instance;
        return &instance;
    }
};

//==============================================================================

/**
 * @brief go.mod comment syntax.
 *
 * Carries only the single-line marker (`Id::comment`, `//`); go.mod has no
 * block comment, so documentation renders inline only.
 */
struct GomodComment : public jam::HashMap<jam::Identifier, jam::String>
{
    GomodComment() : jam::HashMap<jam::Identifier, jam::String> {
    { Id::comment, "//" },
    } {}

    static const GomodComment* getInstance() noexcept
    {
        static const GomodComment instance;
        return &instance;
    }
};

//==============================================================================

/**
 * @brief HTML/XML comment syntax.
 *
 * Carries the block frame (`<!--` / `-->`), which doubles as the banner frame
 * for HTML and XML outputs; neither language has a distinct single-line or
 * banner marker, so both keys map to the same delimiters.
 */
struct HtmlComment : public jam::HashMap<jam::Identifier, jam::String>
{
    HtmlComment() : jam::HashMap<jam::Identifier, jam::String> {
    { Id::blockOpen,   "<!--" },
    { Id::blockClose,  "-->" },
    { Id::bannerOpen,  "<!--" },
    { Id::bannerClose, "-->" },
    } {}

    static const HtmlComment* getInstance() noexcept
    {
        static const HtmlComment instance;
        return &instance;
    }
};

//==============================================================================

/**
 * @brief Lua comment syntax.
 *
 * Carries the single-line marker (`Id::comment`, `---`) and the long-bracket
 * block frame (`--[[` / `]]`), which also serves as the banner frame for
 * `.lua` outputs.
 */
struct LuaComment : public jam::HashMap<jam::Identifier, jam::String>
{
    LuaComment() : jam::HashMap<jam::Identifier, jam::String> {
    { Id::comment,     "---" },
    { Id::blockOpen,   "--[[" },
    { Id::blockClose,  "]]" },
    { Id::bannerOpen,  "--[[" },
    { Id::bannerClose, "]]" },
    } {}

    static const LuaComment* getInstance() noexcept
    {
        static const LuaComment instance;
        return &instance;
    }
};

//==============================================================================

/**
 * @brief Mermaid comment syntax.
 *
 * Carries only the single-line marker (`Id::comment`, `%%`); Mermaid has no
 * block comment, so documentation renders inline only.
 */
struct MermaidComment : public jam::HashMap<jam::Identifier, jam::String>
{
    MermaidComment() : jam::HashMap<jam::Identifier, jam::String> {
    { Id::comment, "%%" },
    } {}

    static const MermaidComment* getInstance() noexcept
    {
        static const MermaidComment instance;
        return &instance;
    }
};

//==============================================================================

/**
 * @brief Python comment syntax.
 *
 * Carries the single-line marker (`Id::comment`, `#`) and the docstring block
 * frame (`"""` / `"""`), which also serves as the banner frame for `.py`
 * outputs.
 */
struct PythonComment : public jam::HashMap<jam::Identifier, jam::String>
{
    PythonComment() : jam::HashMap<jam::Identifier, jam::String> {
    { Id::comment,     "#" },
    { Id::blockOpen,   "\"\"\"" },
    { Id::blockClose,  "\"\"\"" },
    { Id::bannerOpen,  "\"\"\"" },
    { Id::bannerClose, "\"\"\"" },
    } {}

    static const PythonComment* getInstance() noexcept
    {
        static const PythonComment instance;
        return &instance;
    }
};

//==============================================================================

/**
 * @brief Ruby comment syntax.
 *
 * Carries the single-line marker (`Id::comment`, `#`) and the `=begin` /
 * `=end` block frame, which also serves as the banner frame for `.rb`
 * outputs.
 */
struct RubyComment : public jam::HashMap<jam::Identifier, jam::String>
{
    RubyComment() : jam::HashMap<jam::Identifier, jam::String> {
    { Id::comment,     "#" },
    { Id::blockOpen,   "=begin" },
    { Id::blockClose,  "=end" },
    { Id::bannerOpen,  "=begin" },
    { Id::bannerClose, "=end" },
    } {}

    static const RubyComment* getInstance() noexcept
    {
        static const RubyComment instance;
        return &instance;
    }
};

//==============================================================================

/**
 * @brief Shell comment syntax.
 *
 * Carries the single-line marker (`Id::comment`, `#`) alone; shell has no
 * block comment, so Transforms::toCommentBlock() renders a multi-line value
 * one `#`-marked line at a time, with no opening and no closing frame line.
 */
struct ShellComment : public jam::HashMap<jam::Identifier, jam::String>
{
    ShellComment() : jam::HashMap<jam::Identifier, jam::String> {
    { Id::comment, "#" },
    } {}

    static const ShellComment* getInstance() noexcept
    {
        static const ShellComment instance;
        return &instance;
    }
};

//==============================================================================

/**
 * @brief SQL comment syntax.
 *
 * Carries the single-line marker (`Id::comment`, `--`) and the C-style block
 * frame, which also serves as the banner frame for `.sql` outputs.
 */
struct SqlComment : public jam::HashMap<jam::Identifier, jam::String>
{
    SqlComment() : jam::HashMap<jam::Identifier, jam::String> {
    { Id::comment,     "--" },
    { Id::blockOpen,   "/*" },
    { Id::blockClose,  "*/" },
    { Id::bannerOpen,  "/*" },
    { Id::bannerClose, "*/" },
    } {}

    static const SqlComment* getInstance() noexcept
    {
        static const SqlComment instance;
        return &instance;
    }
};

//==============================================================================

/**
 * @brief File extension to comment-syntax table.
 *
 * Maps an output file's extension to the comment frame the `:::[description]:::`
 * marker renders in. Transforms.h reads one row per output file to wrap
 * authored documentation, and Writer.h reads it to frame the banner. Each
 * extension keys one of the `ClangComment`, `CmakeComment`, `CssComment`,
 * `GomodComment`, `HtmlComment`, `LuaComment`, `MermaidComment`,
 * `PythonComment`, `RubyComment`, `ShellComment` or `SqlComment` maps above.
 * An extension absent from this table falls back to `ClangComment`.
 */
struct CommentSyntax : public jam::HashMap<jam::String, const jam::HashMap<jam::Identifier, jam::String>*>
{
    CommentSyntax() : jam::HashMap<jam::String, const jam::HashMap<jam::Identifier, jam::String>*> {
    { ".h",       ClangComment::getInstance() },
    { ".cpp",     ClangComment::getInstance() },
    { ".c",       ClangComment::getInstance() },
    { ".js",      ClangComment::getInstance() },
    { ".ts",      ClangComment::getInstance() },
    { ".jsx",     ClangComment::getInstance() },
    { ".tsx",     ClangComment::getInstance() },
    { ".java",    ClangComment::getInstance() },
    { ".go",      ClangComment::getInstance() },
    { ".rs",      ClangComment::getInstance() },
    { ".rust",    ClangComment::getInstance() },
    { ".cmake",   CmakeComment::getInstance() },
    { ".css",     CssComment::getInstance() },
    { ".mod",     GomodComment::getInstance() },
    { ".html",    HtmlComment::getInstance() },
    { ".xml",     HtmlComment::getInstance() },
    { ".lua",     LuaComment::getInstance() },
    { ".mmd",     MermaidComment::getInstance() },
    { ".mermaid", MermaidComment::getInstance() },
    { ".py",      PythonComment::getInstance() },
    { ".python",  PythonComment::getInstance() },
    { ".rb",      RubyComment::getInstance() },
    { ".ruby",    RubyComment::getInstance() },
    { ".sh",      ShellComment::getInstance() },
    { ".bash",    ShellComment::getInstance() },
    { ".shell",   ShellComment::getInstance() },
    { ".toml",    ShellComment::getInstance() },
    { ".sql",     SqlComment::getInstance() },
    { ".yaml",    ShellComment::getInstance() },
    { ".yml",     ShellComment::getInstance() },
    } {}

    static const CommentSyntax* getInstance() noexcept
    {
        static const CommentSyntax instance;
        return &instance;
    }
};

//==============================================================================

extern const jam::HashMap<jam::String, jam::String> manifestSyntax;

//==============================================================================

extern const jam::HashMap<jam::String, jam::String> datePatterns;

/**______________________________END OF NAMESPACE______________________________*/
}// namespace map

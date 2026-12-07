## clang comment

```
@brief C-family comment syntax — the delimiters for a clang-style target.

Carries every frame the `:::[description]:::` marker renders into for a C-like
file: the single-line trailing marker (`Id::comment`, `///<`), the block
brief marker (`Id::brief`, `@brief`), the block delimiters (`Id::blockOpen`
/ `Id::blockClose`), and the banner frame (`Id::bannerOpen` /
`Id::bannerClose`). Transforms.h and Writer.h read these keys to wrap
authored documentation in the output language's own syntax.
```

+-----------------+-------------------------------------------------------------------------------------+
| key             | value                                                                               |
+=================+=====================================================================================+
| Id::comment     | `///<`                                                                              |
| Id::brief       | `@brief`                                                                            |
| Id::blockOpen   | `/**`                                                                               |
| Id::blockLine   | ` *`                                                                                |
| Id::blockClose  | `*/`                                                                                |
| Id::bannerOpen  | `/*******************************************************************************`  |
| Id::bannerClose | `********************************************************************************/` |
+-----------------+-------------------------------------------------------------------------------------+

## cmake comment

```
@brief CMake comment syntax.

Carries the single-line marker (`Id::comment`, `#`) and the bracket-comment
block frame (`#[[` / `]]`), which also serves as the banner frame for
CMakeLists.txt and `.cmake` outputs.
```

+-----------------+------------------------------------------------------------------------------------+
| key             | value                                                                              |
+=================+====================================================================================+
| Id::comment     | `#`                                                                                |
| Id::blockOpen   | `#[[`                                                                              |
| Id::blockClose  | `]]`                                                                               |
| Id::bannerOpen  | `#[[*****************************************************************************` |
| Id::bannerClose | `******************************************************************************]]` |
+-----------------+------------------------------------------------------------------------------------+

## css comment

```
@brief CSS comment syntax.

Carries the block frame (`Id::blockOpen` / `Id::blockClose`) and the banner
frame (`Id::bannerOpen` / `Id::bannerClose`) for a `.css` output. CSS has
no single-line marker, so `Id::comment` is absent and documentation renders
as a block.
```

+-----------------+-------------------------------------------------------------------------------------+
| key             | value                                                                               |
+=================+=====================================================================================+
| Id::blockOpen   | `/*`                                                                                |
| Id::blockClose  | `*/`                                                                                |
| Id::bannerOpen  | `/*******************************************************************************`  |
| Id::bannerClose | `********************************************************************************/` |
+-----------------+-------------------------------------------------------------------------------------+

## gomod comment

```
@brief go.mod comment syntax.

Carries only the single-line marker (`Id::comment`, `//`); go.mod has no
block comment, so documentation renders inline only.
```

+-------------+-------+
| key         | value |
+=============+=======+
| Id::comment | `//`  |
+-------------+-------+

## html comment

```
@brief HTML/XML comment syntax.

Carries the block frame (`<!--` / `-->`), which doubles as the banner frame
for HTML and XML outputs; neither language has a distinct single-line or
banner marker, so both keys map to the same delimiters.
```

+-----------------+--------+
| key             | value  |
+=================+========+
| Id::blockOpen   | `<!--` |
| Id::blockClose  | `-->`  |
| Id::bannerOpen  | `<!--` |
| Id::bannerClose | `-->`  |
+-----------------+--------+

## lua comment

```
@brief Lua comment syntax.

Carries the single-line marker (`Id::comment`, `---`) and the long-bracket
block frame (`--[[` / `]]`), which also serves as the banner frame for
`.lua` outputs.
```

+-----------------+--------+
| key             | value  |
+=================+========+
| Id::comment     | `---`  |
| Id::blockOpen   | `--[[` |
| Id::blockClose  | `]]`   |
| Id::bannerOpen  | `--[[` |
| Id::bannerClose | `]]`   |
+-----------------+--------+

## mermaid comment

```
@brief Mermaid comment syntax.

Carries only the single-line marker (`Id::comment`, `%%`); Mermaid has no
block comment, so documentation renders inline only.
```

+-------------+-------+
| key         | value |
+=============+=======+
| Id::comment | `%%`  |
+-------------+-------+

## python comment

```
@brief Python comment syntax.

Carries the single-line marker (`Id::comment`, `#`) and the docstring block
frame (`"""` / `"""`), which also serves as the banner frame for `.py`
outputs.
```

+-----------------+-------+
| key             | value |
+=================+=======+
| Id::comment     | `#`   |
| Id::blockOpen   | `"""` |
| Id::blockClose  | `"""` |
| Id::bannerOpen  | `"""` |
| Id::bannerClose | `"""` |
+-----------------+-------+

## ruby comment

```
@brief Ruby comment syntax.

Carries the single-line marker (`Id::comment`, `#`) and the `=begin` /
`=end` block frame, which also serves as the banner frame for `.rb`
outputs.
```

+-----------------+----------+
| key             | value    |
+=================+==========+
| Id::comment     | `#`      |
| Id::blockOpen   | `=begin` |
| Id::blockClose  | `=end`   |
| Id::bannerOpen  | `=begin` |
| Id::bannerClose | `=end`   |
+-----------------+----------+

## shell comment

```
@brief Shell comment syntax.

Carries the single-line marker (`Id::comment`, `#`) alone; shell has no
block comment, so Transforms::toCommentBlock() renders a multi-line value
one `#`-marked line at a time, with no opening and no closing frame line.
```

+-------------+-------+
| key         | value |
+=============+=======+
| Id::comment | `#`   |
+-------------+-------+

## sql comment

```
@brief SQL comment syntax.

Carries the single-line marker (`Id::comment`, `--`) and the C-style block
frame, which also serves as the banner frame for `.sql` outputs.
```

+-----------------+-------+
| key             | value |
+=================+=======+
| Id::comment     | `--`  |
| Id::blockOpen   | `/*`  |
| Id::blockClose  | `*/`  |
| Id::bannerOpen  | `/*`  |
| Id::bannerClose | `*/`  |
+-----------------+-------+

## comment syntax

```
@brief File extension to comment-syntax table.

Maps an output file's extension to the comment frame the `:::[description]:::`
marker renders in. Transforms.h reads one row per output file to wrap
authored documentation, and Writer.h reads it to frame the banner. Each
extension keys one of the `ClangComment`, `CmakeComment`, `CssComment`,
`GomodComment`, `HtmlComment`, `LuaComment`, `MermaidComment`,
`PythonComment`, `RubyComment`, `ShellComment` or `SqlComment` maps above.
An extension absent from this table falls back to `ClangComment`.
```

+------------+-------------------------------+
| key        | value                         |
+============+===============================+
| `.h`       | ClangComment::getInstance()   |
| `.cpp`     | ClangComment::getInstance()   |
| `.c`       | ClangComment::getInstance()   |
| `.js`      | ClangComment::getInstance()   |
| `.ts`      | ClangComment::getInstance()   |
| `.jsx`     | ClangComment::getInstance()   |
| `.tsx`     | ClangComment::getInstance()   |
| `.java`    | ClangComment::getInstance()   |
| `.go`      | ClangComment::getInstance()   |
| `.rs`      | ClangComment::getInstance()   |
| `.rust`    | ClangComment::getInstance()   |
| `.cmake`   | CmakeComment::getInstance()   |
| `.css`     | CssComment::getInstance()     |
| `.mod`     | GomodComment::getInstance()   |
| `.html`    | HtmlComment::getInstance()    |
| `.xml`     | HtmlComment::getInstance()    |
| `.lua`     | LuaComment::getInstance()     |
| `.mmd`     | MermaidComment::getInstance() |
| `.mermaid` | MermaidComment::getInstance() |
| `.py`      | PythonComment::getInstance()  |
| `.python`  | PythonComment::getInstance()  |
| `.rb`      | RubyComment::getInstance()    |
| `.ruby`    | RubyComment::getInstance()    |
| `.sh`      | ShellComment::getInstance()   |
| `.bash`    | ShellComment::getInstance()   |
| `.shell`   | ShellComment::getInstance()   |
| `.toml`    | ShellComment::getInstance()   |
| `.sql`     | SqlComment::getInstance()     |
| `.yaml`    | ShellComment::getInstance()   |
| `.yml`     | ShellComment::getInstance()   |
+------------+-------------------------------+

## manifest syntax

```
@brief Manifest file name to comment-syntax key table.

Build-manifest files carry deterministic names whose extensions do not name
their language — `CMakeLists.txt` is CMake, not text. The comment-syntax key
reads this table first, by exact output file name; a hit replaces the
extension as the `commentSyntax` key. Every other output falls through to
its extension.
```

+------------------+----------+
| key              | value    |
+==================+==========+
| `CMakeLists.txt` | `.cmake` |
| `bunfig.toml`    | `.toml`  |
| `Cargo.toml`     | `.toml`  |
| `go.mod`         | `.mod`   |
+------------------+----------+

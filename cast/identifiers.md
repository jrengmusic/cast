## index

+---------+------------------+
| alias   | symbol           |
+=========+==================+
| @id     | juce::Identifier |
| @string | juce::String     |
+---------+------------------+

## identifiers

```
@brief Identifier and transform-name constants CAST stamps and reads.

juce::Identifier entries are the provenance and state keys the engine
stamps at parse and reads by name (§11.1). juce::String entries name the
transform operations a format cell may declare (§8).
```

+---------+------------------+----------------------+-------------------------------------------------------------+
| type    | name             | value                | description                                                 |
+=========+==================+======================+=============================================================+
| @id     | argument         | `argument`           | Toolchain table argument column.                            |
| @id     | assumeFilename   | `assume-filename`    | --assume-filename CLI flag word — stdin style search start. |
| @string | backgroundPrefix | `.background`        | Dmg background image file-name prefix.                      |
| @id     | banner           | `banner`             | Banner artwork key.                                         |
| @id     | bannerClose      | `bannerClose`        |                                                             |
| @id     | bannerOpen       | `bannerOpen`         |                                                             |
| @id     | begin            | `begin`              |                                                             |
| @id     | blockClose       | `blockClose`         |                                                             |
| @id     | blockLine        | `blockLine`          | Block-comment continuation-line glyph key.                  |
| @id     | blockOpen        | `blockOpen`          |                                                             |
| @id     | bundleColumn     | `bundle-column`      | --pack layout option word.                                  |
| @id     | chain            | `chain`              | Owning wrapper's shape ordinal of a private element.        |
| @id     | date             | `date`               | Reserved date token name.                                   |
| @string | dmg              | `dmg`                | Dmg archive extension.                                      |
| @id     | doubleDash       | `--`                 | Double-dash delimiter.                                      |
| @string | dsStore          | `.DS_Store`          | Finder layout file name.                                    |
| @id     | firstRow         | `first-row`          | --pack layout option word.                                  |
| @string | hdiutil          | `hdiutil`            | Dmg image tool command.                                     |
| @id     | help             | `help`               |                                                             |
| @id     | iconSize         | `icon-size`          | --pack layout option word.                                  |
| @id     | linkColumn       | `link-column`        | --pack layout option word.                                  |
| @id     | p                | `p`                  |                                                             |
| @id     | pack             | `pack`               | --pack CLI flag word.                                       |
| @id     | rowSpacing       | `row-spacing`        | --pack layout option word.                                  |
| @id     | syncBoundary     | `boundary`           | Sync identity-row boundary column key.                      |
| @id     | brief            | `brief`              | Brief documentation key.                                    |
| @id     | filePrefix       | `filePrefix`         | Sync composed identity key — file-name prefix.              |
| @id     | flag             | `flag`               | Toolchain table flag column.                                |
| @string | fromCodepoint    | `from codepoint`     | Codepoint decode operation.                                 |
| @string | fromUTF8         | `from UTF8`          | UTF-8 decode operation.                                     |
| @id     | identity         | `identity`           | Sync info-file identity table name.                         |
| @id     | ignore           | `ignore`             | Sync info-file ignore table name.                           |
| @id     | inPlace          | `i`                  | -i CLI flag word — format in place.                         |
| @string | join             | `join`               | Join text operation.                                        |
| @id     | kernel           | `kernel`             | Sync module-row class keyword — a walked directory.         |
| @id     | lineWrap         | `line-wrap`          | Prose reflow width CLI flag word.                           |
| @id     | list             | `list`               | Reserved expansion token name.                              |
| @id     | macroPrefix      | `macroPrefix`        | Sync composed identity key — macro-name prefix.             |
| @id     | noBanner         | `no-banner`          | Banner-suppressing fence-prefix marker.                     |
| @id     | noFormat         | `no-format`          | Formatless-column marker.                                   |
| @id     | owner            | `owner`              | Wrapper's parent shape ordinal.                             |
| @id     | placeholder      | `placeholder`        | Placeholder token name.                                     |
| @id     | rows             | `rows`               | --tables JSON output key.                                   |
| @id     | separator        | `separator`          | Separator column key.                                       |
| @id     | cast             | `cast`               | Sync info-file cast table name.                             |
| @id     | patch            | `patch`              | Sync info-file patch table name.                            |
| @id     | resources        | `resources`          | Sync info-file resources table name.                        |
| @id     | submodule        | `submodule`          | Sync info-file submodule table name.                        |
| @id     | symbol           | `symbol`             | Index symbol column key.                                    |
| @id     | sync             | `sync`               | --sync CLI flag word.                                       |
| @id     | tables           | `tables`             | --tables CLI flag word and JSON output key.                 |
| @id     | templatePath     | `template`           | Template file path stamp.                                   |
| @string | toCamel          | `to camel`           | camelCase operation.                                        |
| @string | toCodepoint      | `to codepoint`       | Codepoint encode operation.                                 |
| @id     | toComment        | `toComment`          |                                                             |
| @id     | toCommentBlock   | `toCommentBlock`     |                                                             |
| @string | toFileName       | `to file name`       | File-name transform operation.                              |
| @string | toHex            | `to hex`             | Hex encode operation.                                       |
| @string | toKebab          | `to kebab`           | kebab-case operation.                                       |
| @id     | tokenModule      | `module`             |                                                             |
| @string | toLiteral        | `to literal`         | Literal delimiting/escaping operation.                      |
| @id     | toolchain        | `toolchain`          | Reserved toolchain manifest table.                          |
| @string | toPascal         | `to pascal`          | PascalCase operation.                                       |
| @string | toScreamingSnake | `to screaming snake` | SCREAMING_SNAKE_CASE operation.                             |
| @string | toSnake          | `to snake`           | snake_case operation.                                       |
| @string | toTitle          | `to title`           | Title Case operation.                                       |
| @string | toUpper          | `to upper`           | UPPERCASE operation.                                        |
| @string | toUTF8           | `to UTF8`            | UTF-8 encode operation.                                     |
| @id     | windowLeft       | `window-left`        | --pack layout option word.                                  |
| @id     | windowTop        | `window-top`         | --pack layout option word.                                  |
| @id     | console          | `console`            | TUI console subtree key.                                    |
| @id     | errorCount       | `errorCount`         | TUI error counter key.                                      |
| @id     | exitCode         | `exitCode`           | TUI toolchain exit code key.                                |
| @id     | footer           | `footer`             | TUI footer text key.                                        |
| @id     | header           | `header`             | TUI header container key.                                   |
| @id     | isRunning        | `isRunning`          | TUI active toolchain flag key.                              |
| @id     | minColumns       | `minColumns`         | TUI minimum terminal columns metric key.                    |
| @id     | minRows          | `minRows`            | TUI minimum terminal rows metric key.                       |
| @id     | progress         | `progress`           | TUI build progress fraction key.                            |
| @id     | projectInfo      | `project_info`       | Project info manifest table key.                            |
| @id     | projectName      | `projectName`        | Project display name key.                                   |
| @id     | warningCount     | `warningCount`       | TUI warning counter key.                                    |
| @id     | wiring           | `wiring`             | Manifest wiring-table classification.                       |
| @id     | word             | `word`               | Sync identity-row boundary keyword — whole-word matching.   |
| @string | zip              | `zip`                | Zip archive extension.                                      |
+---------+------------------+----------------------+-------------------------------------------------------------+

## CommandId

```
@brief Command-id to command-name map for CAST TUI.
```

+--------+-----------+----------+
| name   | key       | value    |
+========+===========+==========+
| quit   | 0x4b00001 | `quit`   |
| rerun  | 0x4b00002 | `rerun`  |
| cancel | 0x4b00003 | `cancel` |
+--------+-----------+----------+

## ConsoleKeyword

```
@brief Build and compiler diagnostic keywords for CastConsoleDocument.
```

+------------------+-----+---------------+
| name             | key | value         |
+==================+=====+===============+
| tokenError       | 1   | `error`       |
| tokenFatal       | 2   | `fatal`       |
| tokenFailed      | 3   | `FAILED`      |
| tokenWarning     | 4   | `warning`     |
| tokenWarn        | 5   | `WARN`        |
| tokenNote        | 6   | `note`        |
| tokenBuilding    | 7   | `Building`    |
| tokenLinking     | 8   | `Linking`     |
| tokenGenerating  | 9   | `Generating`  |
| tokenConfiguring | 10  | `Configuring` |
+------------------+-----+---------------+

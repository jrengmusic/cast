## identifiers

```
@brief Identifier and transform-name constants CAST stamps and reads.
```

+-------------------+----------------------+-------------------------------------------------------------+
| name              | value                | description                                                 |
+===================+======================+=============================================================+
| argument          | `argument`           | Toolchain table argument column.                            |
| assumeFilename    | `assume-filename`    | --assume-filename CLI flag word — stdin style search start. |
| backgroundPrefix  | `.background`        | Dmg background image file-name prefix.                      |
| banner            | `banner`             | Banner artwork key.                                         |
| bannerClose       | `bannerClose`        | Banner closing delimiter key.                               |
| bannerOpen        | `bannerOpen`         | Banner opening delimiter key.                               |
| begin             | `begin`              | Block or range opening marker key.                          |
| blockClose        | `blockClose`         | Block-comment closing delimiter key.                        |
| blockLine         | `blockLine`          | Block-comment continuation-line glyph key.                  |
| blockOpen         | `blockOpen`          | Block-comment opening delimiter key.                        |
| bundleColumn      | `bundle-column`      | --pack layout option word.                                  |
| chain             | `chain`              | Owning wrapper's shape ordinal of a private element.        |
| date              | `date`               | Reserved date token name.                                   |
| dmg               | `dmg`                | Dmg archive extension.                                      |
| doubleDash        | `--`                 | Double-dash delimiter.                                      |
| dsStore           | `.DS_Store`          | Finder layout file name.                                    |
| firstRow          | `first-row`          | --pack layout option word.                                  |
| hdiutil           | `hdiutil`            | Dmg image tool command.                                     |
| help              | `help`               | --help CLI flag word.                                       |
| iconSize          | `icon-size`          | --pack layout option word.                                  |
| linkColumn        | `link-column`        | --pack layout option word.                                  |
| p                 | `p`                  | -p CLI short flag word.                                     |
| pack              | `pack`               | --pack CLI flag word.                                       |
| binary            | `binary`             | --binary CLI flag word.                                     |
| header            | `header`             | --header CLI option word for --binary.                      |
| icns              | `icns`               | --icon output extension word, icns.                         |
| ico               | `ico`                | --icon output extension word, ico.                          |
| namespaceName     | `namespace`          | --namespace CLI option word for --binary.                   |
| rowSpacing        | `row-spacing`        | --pack layout option word.                                  |
| syncBoundary      | `boundary`           | Sync identity-row boundary column key.                      |
| brief             | `brief`              | Brief documentation key.                                    |
| filePrefix        | `filePrefix`         | Sync composed identity key — file-name prefix.              |
| flag              | `flag`               | Toolchain table flag column.                                |
| fromCodepoint     | `from codepoint`     | Codepoint decode operation.                                 |
| fromUTF8          | `from UTF8`          | UTF-8 decode operation.                                     |
| identity          | `identity`           | Sync info-file identity table name.                         |
| ignore            | `ignore`             | Sync info-file ignore table name.                           |
| inPlace           | `i`                  | -i CLI flag word — format in place.                         |
| join              | `join`               | Join text operation.                                        |
| kernel            | `kernel`             | Sync module-row class keyword — a walked directory.         |
| list              | `list`               | Reserved expansion token name.                              |
| macroPrefix       | `macroPrefix`        | Sync composed identity key — macro-name prefix.             |
| noBanner          | `no-banner`          | Banner-suppressing fence-prefix marker.                     |
| noFormat          | `no-format`          | Formatless-column marker.                                   |
| owner             | `owner`              | Wrapper's parent shape ordinal.                             |
| placeholder       | `placeholder`        | Placeholder token name.                                     |
| rows              | `rows`               | --tables JSON output key.                                   |
| separator         | `separator`          | Separator column key.                                       |
| cast              | `cast`               | Sync info-file cast table name.                             |
| patch             | `patch`              | Sync info-file patch table name.                            |
| resources         | `resources`          | Sync info-file resources table name.                        |
| submodule         | `submodule`          | Sync info-file submodule table name.                        |
| symbol            | `symbol`             | Index symbol column key.                                    |
| sync              | `sync`               | --sync CLI flag word.                                       |
| tables            | `tables`             | --tables CLI flag word and JSON output key.                 |
| templatePath      | `template`           | Template file path stamp.                                   |
| toCamel           | `to camel`           | camelCase operation.                                        |
| toCodepoint       | `to codepoint`       | Codepoint encode operation.                                 |
| toComment         | `toComment`          | Line-comment formatting operation.                          |
| toCommentBlock    | `toCommentBlock`     | Block-comment formatting operation.                         |
| toFileName        | `to file name`       | File-name transform operation.                              |
| toHex             | `to hex`             | Hex encode operation.                                       |
| toKebab           | `to kebab`           | kebab-case operation.                                       |
| tokenModule       | `modules`            | Reserved module token name.                                 |
| toolchain         | `toolchain`          | Toolchain command table key.                                |
| toLiteral         | `to literal`         | Literal delimiting/escaping operation.                      |
| toPascal          | `to pascal`          | PascalCase operation.                                       |
| toScreamingSnake  | `to screaming snake` | SCREAMING_SNAKE_CASE operation.                             |
| toSnake           | `to snake`           | snake_case operation.                                       |
| toTitle           | `to title`           | Title Case operation.                                       |
| toUpper           | `to upper`           | UPPERCASE operation.                                        |
| toUTF8            | `to UTF8`            | UTF-8 encode operation.                                     |
| windowLeft        | `window-left`        | --pack layout option word.                                  |
| windowTop         | `window-top`         | --pack layout option word.                                  |
| console           | `console`            | TUI console subtree key.                                    |
| errorCount        | `errorCount`         | TUI error counter key.                                      |
| exitCode          | `exitCode`           | TUI toolchain exit code key.                                |
| footer            | `footer`             | TUI footer text key.                                        |
| isRunning         | `isRunning`          | TUI active toolchain flag key.                              |
| minColumns        | `minColumns`         | TUI minimum terminal columns metric key.                    |
| minRows           | `minRows`            | TUI minimum terminal rows metric key.                       |
| progress          | `progress`           | TUI build progress fraction key.                            |
| projectInfo       | `project_info`       | Project info manifest table key.                            |
| projectName       | `projectName`        | Project display name key.                                   |
| warningCount      | `warningCount`       | TUI warning counter key.                                    |
| wiring            | `wiring`             | Manifest wiring-table classification.                       |
| word              | `word`               | Sync identity-row boundary keyword — whole-word matching.   |
| zip               | `zip`                | Zip archive extension.                                      |
| closeWhenFinished | `closeWhenFinished`  | TUI preference to close console on clean finish.            |
| preferences       | `preferences`        | User settings preferences table key.                        |
| mcp               | `mcp`                | --mcp CLI flag word.                                        |
| generate          | `generate`           | --generate CLI flag word and MCP generate tool name.        |
| build             | `build`              | MCP build tool name.                                        |
| files             | `files`              | MCP tables and generate file-list key.                      |
| column            | `column`             | MCP tables row-filter column key.                           |
| match             | `match`              | MCP tables case-insensitive substring filter key.           |
| limit             | `limit`              | MCP tables maximum rows per table key.                      |
| styleFile         | `styleFile`          | MCP optional explicit style file path key.                  |
| formatOnly        | `formatOnly`         | MCP generate format-only mode flag key.                     |
| skipFormat        | `skipFormat`         | MCP generate and build skip-format flag key.                |
| outputDirectory   | `outputDirectory`    | MCP generate output directory override key.                 |
| sourceRoot        | `sourceRoot`         | MCP generate sync source root key.                          |
| targetRoot        | `targetRoot`         | MCP generate sync target root key.                          |
| writtenFiles      | `writtenFiles`       | MCP generate written file paths output key.                 |
| diagnostics       | `diagnostics`        | MCP build verbatim diagnostic output key.                   |
+-------------------+----------------------+-------------------------------------------------------------+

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

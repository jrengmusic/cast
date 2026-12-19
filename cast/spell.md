## index

+------------------+---------------------------------------------------+
| alias            | symbol                                            |
+==================+===================================================+
| @identifiers     | identifiers.md                                    |
| @text            | text.md                                           |
| @binaryFiles     | files.md                                          |
| @source          | source.cast                                       |
| @banner          | banner.md                                         |
| @comments        | comments.md                                       |
| @code            | ../../jam/cast/code.cast                          |
| @project-info    | ../project-info.md                                |
| @modules         | ../../jam/modules.md                              |
| @jam             | ../../jam/cast/jam.cast                           |
| @signing         | signing.md                                        |
| @Identifiers     | ../Source/generated/Identifiers.h                 |
| @Text            | ../Source/generated/Text.h                        |
| @Files           | ../Source/generated/Files.h                       |
| @HashMaps        | ../Source/generated/HashMaps.h                    |
| @GeneratedSource | ../Source/generated/Generated.cpp                 |
| @Generated       | ../Source/generated/Generated.h                   |
| @ProjectInfo     | ../Source/generated/ProjectInfo.h                 |
| @id              | jam::Identifier                                   |
| @string          | jam::String                                       |
| @commentMap      | const jam::HashMap<jam::Identifier, jam::String>* |
| @cmake           | cmake.cast                                        |
| @CMakeLists      | ../CMakeLists.txt                                 |
| @Entitlements    | ../entitlements.plist                             |
| @semicolon       | ;                                                 |
| @installer       | installer.cast                                    |
| @Distribution    | installer/mac/distribution.xml                    |
| @Installer       | installer/win/installer.nsi                       |
| @Gh              | ../gh.cmake                                       |
| @Release         | ../RELEASE.md                                     |
| @bimap           | jam::Bimap<int>                                   |
| @bimapIdentifier | jam::Bimap<int, jam::Identifier>                  |
+------------------+---------------------------------------------------+

## output

+-----------------------------------------------+---------------------------+--------------------------------------------------+------------------+
| list                                          | separator                 | structure                                        | file             |
+===============================================+===========================+==================================================+==================+
| - [list]: @project-info:cmake                 | - [list]: @semicolon      | @cmake:cmake                                     | @CMakeLists      |
| - [list]: @project-info:project info          |                           |                                                  |                  |
| - [list]: @signing:signing                    |                           |                                                  |                  |
| - [list]: @modules:framework                  |                           |                                                  |                  |
| - [list]: @project-info:release:stage=        | - [list]: @semicolon      | - [list]: @cmake:mac                             |                  |
| - [list]: @project-info:release:stage=linker  | - [list]: @semicolon      | - [list]: @cmake:mac                             |                  |
| - [list]: @project-info:debug:stage=          | - [list]: @semicolon      | - [list]: @cmake:mac                             |                  |
| - [list]: @project-info:release:stage=        | - [list]: @semicolon      | - [list]: @cmake:win                             |                  |
| - [list]: @project-info:release:stage=linker  | - [list]: @semicolon      | - [list]: @cmake:win                             |                  |
| - [list]: @project-info:debug:stage=          | - [list]: @semicolon      | - [list]: @cmake:win                             |                  |
| - [list]: @project-info:release:stage=        | - [list]: @semicolon      | - [list]: @cmake:mac                             |                  |
| - [list]: @project-info:release:stage=linker  | - [list]: @semicolon      | - [list]: @cmake:win                             |                  |
| - [list]: @project-info:debug:stage=          | - [list]: @semicolon      | - [list]: @cmake:mac                             |                  |
| - [list]: @project-info:modules               |                           | - [list]: @jam:module                            |                  |
| - [list]: @project-info:modules               |                           | - [list]: @jam:module-link                       |                  |
| - [list]: @project-info:source glob           |                           | - [list]: @cmake:glob-pattern                    |                  |
| - [list]: @project-info:macro                 |                           | - [list]: @cmake:value                           |                  |
| - [list]: @project-info:include               |                           | - [list]: @cmake:value                           |                  |
| - [list]: @project-info:modules               |                           | - [list]: @cmake:link                            |                  |
| - [list]: @project-info:library               |                           | - [list]: @cmake:value                           |                  |
| - [list]: @project-info:modules               |                           | - [list]: @cmake:link                            |                  |
| - [list]: @project-info:library               |                           | - [list]: @cmake:value                           |                  |
| - [list]: @modules:source flag                |                           | - [list]: @jam:source-flag                       |                  |
| - [list]: @project-info:help                  |                           | - [list]: @cmake:value                           |                  |
| - [list]: @project-info:library               |                           | - [list]: @cmake:value                           |                  |
| - [list]: @project-info:binary                |                           | - [list]: @cmake:value                           |                  |
| - [list]: @project-info:pack                  |                           | - [list]: @cmake:pack-value                      |                  |
|                                               |                           | - strip: @cmake:strip                            |                  |
|                                               |                           | - codesign: @cmake:codesign                      |                  |
|                                               |                           | - notarize: @cmake:notarize                      |                  |
|                                               |                           | - install: @jam:install                          |                  |
|                                               |                           | - postinstall: @cmake:postinstall                |                  |
|                                               |                           | - xattr: @cmake:xattr                            |                  |
|                                               |                           | - verify: @cmake:verify                          |                  |
|                                               |                           | - pkg-staging: @cmake:pkg-staging                |                  |
|                                               |                           | - pkgbuild: @cmake:pkgbuild                      |                  |
|                                               |                           | - productsign: @cmake:productsign                |                  |
|                                               |                           | - staple: @cmake:staple                          |                  |
|                                               |                           | - productbuild: @cmake:productbuild              |                  |
|                                               |                           | - makensis: @cmake:makensis                      |                  |
|                                               |                           | - module-libraries: @jam:module-libraries        |                  |
| - [list]: @modules:library                    |                           | - [list]: @jam:module-library                    |                  |
|                                               |                           | - console-app: @jam:console-app                  |                  |
|                                               |                           | - app-header: @jam:framework-header              |                  |
|                                               |                           | - target: ${PROJECT_NAME}                        |                  |
| - [list]: @project-info:modules               |                           | - [list]: @cmake:link                            |                  |
|                                               |                           | - help-frames: @jam:help-frames                  |                  |
|                                               |                           | - help-header: @jam:framework-header             |                  |
|                                               |                           | - target: ${PROJECT_NAME}_HelpFrames             |                  |
| - [list]: @project-info:modules               |                           | - [list]: @cmake:link                            |                  |
|                                               |                           | - help-binary: @jam:binary-data                  |                  |
|                                               |                           | - target: ${PROJECT_NAME}_HelpDocuments          |                  |
|                                               |                           | - namespace: BinaryData                          |                  |
|                                               |                           | - header: BinaryData.h                           |                  |
| > - [list]: @project-info:help binary         |                           | > - [list]: @cmake:value                         |                  |
| > - [list]: @project-info:help binary         |                           | > - [list]: @cmake:value                         |                  |
|                                               |                           |                                                  |                  |
|                                               |                           | - app-binary: @jam:binary-data                   |                  |
|                                               |                           | - target: ${PROJECT_NAME}_BinaryData             |                  |
|                                               |                           | - namespace: BinaryData                          |                  |
|                                               |                           | - header: BinaryData.h                           |                  |
| > - [list]: @project-info:app binary          |                           | > - [list]: @cmake:value                         |                  |
| > - [list]: @project-info:app binary          |                           | > - [list]: @cmake:value                         |                  |
+-----------------------------------------------+---------------------------+--------------------------------------------------+------------------+
| - [list]: @project-info:cmake                 |                           | @installer:distribution                          | @Distribution    |
| - [list]: @project-info:project info          |                           |                                                  |                  |
+-----------------------------------------------+---------------------------+--------------------------------------------------+------------------+
| - [list]: @project-info:project info          |                           | @installer:installer                             | @Installer       |
| - [list]: @project-info:cmake                 |                           |                                                  |                  |
| - [list]: @signing:signing                    |                           |                                                  |                  |
+-----------------------------------------------+---------------------------+--------------------------------------------------+------------------+
| - [list]: @project-info:cmake                 |                           | @cmake:gh                                        | @Gh              |
| - [list]: @project-info:project info          |                           | - [list]: @cmake:pack-value                      |                  |
| - [list]: @project-info:pack                  |                           |                                                  |                  |
+-----------------------------------------------+---------------------------+--------------------------------------------------+------------------+
| - [list]: @project-info:cmake                 |                           | @installer:[no-banner]release                    | @Release         |
| - [list]: @project-info:release notes         |                           | - [list]: @installer:note                        |                  |
+-----------------------------------------------+---------------------------+--------------------------------------------------+------------------+
| > - [list]: @signing:signing:type=entitlement |                           | @code:[xml]entitlements                          | @Entitlements    |
|                                               |                           | > - [list]: @code:entitlement                    |                  |
+-----------------------------------------------+---------------------------+--------------------------------------------------+------------------+
| > - [list]: @project-info:project info        |                           | @code:namespace                                  | @ProjectInfo     |
|                                               |                           | - macro: #pragma once                            |                  |
|                                               |                           | - name: ProjectInfo                              |                  |
|                                               |                           | - [description]: @headers:brief                  |                  |
|                                               |                           | > - [list]: @code:constant                       |                  |
+-----------------------------------------------+---------------------------+--------------------------------------------------+------------------+
| - [list]: @identifiers:identifiers            |                           | @code:namespace                                  | @Identifiers     |
|                                               |                           | - macro: #pragma once                            |                  |
|                                               |                           | - name: Id                                       |                  |
|                                               |                           | - [description]: @headers:brief                  |                  |
|                                               |                           | - [list]: @code:identifier                       |                  |
+-----------------------------------------------+---------------------------+--------------------------------------------------+------------------+
| > > > - [list]: @identifiers:CommandId        | - [list]: @code:linebreak | @code:namespace                                  | @Identifiers     |
|                                               |                           | - name: map                                      |                  |
| > > - [list]: @identifiers:CommandId          |                           |                                                  |                  |
|                                               |                           | @code:bimap                                      |                  |
|                                               |                           | - name: CommandId                                |                  |
|                                               |                           | - [description]: Command-id to command-name map. |                  |
|                                               |                           | - base: @bimapIdentifier                         |                  |
|                                               |                           | - keyType: int                                   |                  |
|                                               |                           | - valueType: jam::Identifier                     |                  |
|                                               |                           | > > > - [list]: @code:identifier-entry           |                  |
|                                               |                           | > > - [list]: @code:enum-entry                   |                  |
+-----------------------------------------------+---------------------------+--------------------------------------------------+------------------+
| > - [list]: @identifiers:identifiers          |                           | @source:source                                   | @GeneratedSource |
|                                               |                           | - file: Generated.h                              |                  |
| - [list]: @modules:framework                  |                           |                                                  |                  |
| - [list]:                                     |                           | @code:namespace                                  |                  |
|                                               |                           | - name: Id                                       |                  |
|                                               |                           | > - [list]: @code:identifier-definition          |                  |
+-----------------------------------------------+---------------------------+--------------------------------------------------+------------------+
| - [list]: @binaryFiles:files                  |                           | @code:namespace                                  | @GeneratedSource |
|                                               |                           | - name: files                                    |                  |
|                                               |                           | - [list]: @code:identifier-definition            |                  |
+-----------------------------------------------+---------------------------+--------------------------------------------------+------------------+
| > - [list]: @banner:banner                    | - [list]: @code:linebreak | @code:namespace                                  | @GeneratedSource |
|                                               |                           | - name: map                                      |                  |
|                                               |                           |                                                  |                  |
|                                               |                           | @code:hash-map-definition                        |                  |
|                                               |                           | - name: banner                                   |                  |
|                                               |                           | - keyType: @string                               |                  |
|                                               |                           | - valueType: @string                             |                  |
|                                               |                           | > - [list]: @code:utf8-entry                     |                  |
+-----------------------------------------------+---------------------------+--------------------------------------------------+------------------+
| > - [list]: @comments:manifest syntax         | - [list]: @code:linebreak | @code:namespace                                  | @GeneratedSource |
|                                               |                           | - name: map                                      |                  |
|                                               |                           |                                                  |                  |
|                                               |                           | @code:hash-map-definition                        |                  |
|                                               |                           | - name: manifestSyntax                           |                  |
|                                               |                           | - keyType: @string                               |                  |
|                                               |                           | - valueType: @string                             |                  |
|                                               |                           | > - [list]: @code:map-entry                      |                  |
+-----------------------------------------------+---------------------------+--------------------------------------------------+------------------+
| > - [list]: @text:date patterns               | - [list]: @code:linebreak | @code:namespace                                  | @GeneratedSource |
|                                               |                           | - name: map                                      |                  |
|                                               |                           |                                                  |                  |
|                                               |                           | @code:hash-map-definition                        |                  |
|                                               |                           | - name: datePatterns                             |                  |
|                                               |                           | - keyType: @string                               |                  |
|                                               |                           | - valueType: @string                             |                  |
|                                               |                           | > - [list]: @code:map-entry                      |                  |
+-----------------------------------------------+---------------------------+--------------------------------------------------+------------------+
| > - [list]: @text:diagnostics                 |                           | @code:namespace                                  | @Text            |
|                                               |                           | - macro: #pragma once                            |                  |
|                                               |                           | - name: text                                     |                  |
|                                               |                           | - [description]: @headers:brief                  |                  |
|                                               |                           |                                                  |                  |
|                                               |                           | @code:struct                                     |                  |
|                                               |                           | - name: Diagnostics                              |                  |
|                                               |                           | > - [list]: @code:char                           |                  |
+-----------------------------------------------+---------------------------+--------------------------------------------------+------------------+
| > - [list]: @text:tokens                      |                           | @code:namespace                                  | @Text            |
|                                               |                           | - macro: #pragma once                            |                  |
|                                               |                           | - name: text                                     |                  |
|                                               |                           | - [description]: @headers:brief                  |                  |
|                                               |                           |                                                  |                  |
|                                               |                           | @code:struct                                     |                  |
|                                               |                           | - name: Tokens                                   |                  |
|                                               |                           | > - [list]: @code:constant                       |                  |
+-----------------------------------------------+---------------------------+--------------------------------------------------+------------------+
| - [list]: @binaryFiles:files                  |                           | @code:namespace                                  | @Files           |
|                                               |                           | - macro: #pragma once                            |                  |
|                                               |                           | - name: files                                    |                  |
|                                               |                           | - [description]: @headers:brief                  |                  |
|                                               |                           | - [list]: @code:identifier                       |                  |
+-----------------------------------------------+---------------------------+--------------------------------------------------+------------------+
|                                               | - [list]: @code:linebreak | @code:namespace                                  | @HashMaps        |
|                                               |                           | - macro: #pragma once                            |                  |
|                                               |                           | - name: map                                      |                  |
|                                               |                           | - [description]: @headers:brief                  |                  |
|                                               |                           |                                                  |                  |
|                                               |                           | @code:hash-map                                   |                  |
|                                               |                           | - name: banner                                   |                  |
|                                               |                           | - keyType: @string                               |                  |
|                                               |                           | - valueType: @string                             |                  |
+-----------------------------------------------+---------------------------+--------------------------------------------------+------------------+
| > - [list]: @comments:clang comment           | - [list]: @code:linebreak | @code:namespace                                  | @HashMaps        |
|                                               |                           | - macro: #pragma once                            |                  |
|                                               |                           | - name: map                                      |                  |
|                                               |                           | - [description]: @headers:brief                  |                  |
|                                               |                           |                                                  |                  |
|                                               |                           | @code:shared-hash-map                            |                  |
|                                               |                           | - name: ClangComment                             |                  |
|                                               |                           | - keyType: @id                                   |                  |
|                                               |                           | - valueType: @string                             |                  |
|                                               |                           | > - [list]: @code:map-entry                      |                  |
+-----------------------------------------------+---------------------------+--------------------------------------------------+------------------+
| > - [list]: @comments:cmake comment           | - [list]: @code:linebreak | @code:namespace                                  | @HashMaps        |
|                                               |                           | - macro: #pragma once                            |                  |
|                                               |                           | - name: map                                      |                  |
|                                               |                           | - [description]: @headers:brief                  |                  |
|                                               |                           |                                                  |                  |
|                                               |                           | @code:shared-hash-map                            |                  |
|                                               |                           | - name: CmakeComment                             |                  |
|                                               |                           | - keyType: @id                                   |                  |
|                                               |                           | - valueType: @string                             |                  |
|                                               |                           | > - [list]: @code:map-entry                      |                  |
+-----------------------------------------------+---------------------------+--------------------------------------------------+------------------+
| > - [list]: @comments:css comment             | - [list]: @code:linebreak | @code:namespace                                  | @HashMaps        |
|                                               |                           | - macro: #pragma once                            |                  |
|                                               |                           | - name: map                                      |                  |
|                                               |                           | - [description]: @headers:brief                  |                  |
|                                               |                           |                                                  |                  |
|                                               |                           | @code:shared-hash-map                            |                  |
|                                               |                           | - name: CssComment                               |                  |
|                                               |                           | - keyType: @id                                   |                  |
|                                               |                           | - valueType: @string                             |                  |
|                                               |                           | > - [list]: @code:map-entry                      |                  |
+-----------------------------------------------+---------------------------+--------------------------------------------------+------------------+
| > - [list]: @comments:gomod comment           | - [list]: @code:linebreak | @code:namespace                                  | @HashMaps        |
|                                               |                           | - macro: #pragma once                            |                  |
|                                               |                           | - name: map                                      |                  |
|                                               |                           | - [description]: @headers:brief                  |                  |
|                                               |                           |                                                  |                  |
|                                               |                           | @code:shared-hash-map                            |                  |
|                                               |                           | - name: GomodComment                             |                  |
|                                               |                           | - keyType: @id                                   |                  |
|                                               |                           | - valueType: @string                             |                  |
|                                               |                           | > - [list]: @code:map-entry                      |                  |
+-----------------------------------------------+---------------------------+--------------------------------------------------+------------------+
| > - [list]: @comments:html comment            | - [list]: @code:linebreak | @code:namespace                                  | @HashMaps        |
|                                               |                           | - macro: #pragma once                            |                  |
|                                               |                           | - name: map                                      |                  |
|                                               |                           | - [description]: @headers:brief                  |                  |
|                                               |                           |                                                  |                  |
|                                               |                           | @code:shared-hash-map                            |                  |
|                                               |                           | - name: HtmlComment                              |                  |
|                                               |                           | - keyType: @id                                   |                  |
|                                               |                           | - valueType: @string                             |                  |
|                                               |                           | > - [list]: @code:map-entry                      |                  |
+-----------------------------------------------+---------------------------+--------------------------------------------------+------------------+
| > - [list]: @comments:lua comment             | - [list]: @code:linebreak | @code:namespace                                  | @HashMaps        |
|                                               |                           | - macro: #pragma once                            |                  |
|                                               |                           | - name: map                                      |                  |
|                                               |                           | - [description]: @headers:brief                  |                  |
|                                               |                           |                                                  |                  |
|                                               |                           | @code:shared-hash-map                            |                  |
|                                               |                           | - name: LuaComment                               |                  |
|                                               |                           | - keyType: @id                                   |                  |
|                                               |                           | - valueType: @string                             |                  |
|                                               |                           | > - [list]: @code:map-entry                      |                  |
+-----------------------------------------------+---------------------------+--------------------------------------------------+------------------+
| > - [list]: @comments:mermaid comment         | - [list]: @code:linebreak | @code:namespace                                  | @HashMaps        |
|                                               |                           | - macro: #pragma once                            |                  |
|                                               |                           | - name: map                                      |                  |
|                                               |                           | - [description]: @headers:brief                  |                  |
|                                               |                           |                                                  |                  |
|                                               |                           | @code:shared-hash-map                            |                  |
|                                               |                           | - name: MermaidComment                           |                  |
|                                               |                           | - keyType: @id                                   |                  |
|                                               |                           | - valueType: @string                             |                  |
|                                               |                           | > - [list]: @code:map-entry                      |                  |
+-----------------------------------------------+---------------------------+--------------------------------------------------+------------------+
| > - [list]: @comments:python comment          | - [list]: @code:linebreak | @code:namespace                                  | @HashMaps        |
|                                               |                           | - macro: #pragma once                            |                  |
|                                               |                           | - name: map                                      |                  |
|                                               |                           | - [description]: @headers:brief                  |                  |
|                                               |                           |                                                  |                  |
|                                               |                           | @code:shared-hash-map                            |                  |
|                                               |                           | - name: PythonComment                            |                  |
|                                               |                           | - keyType: @id                                   |                  |
|                                               |                           | - valueType: @string                             |                  |
|                                               |                           | > - [list]: @code:map-entry                      |                  |
+-----------------------------------------------+---------------------------+--------------------------------------------------+------------------+
| > - [list]: @comments:ruby comment            | - [list]: @code:linebreak | @code:namespace                                  | @HashMaps        |
|                                               |                           | - macro: #pragma once                            |                  |
|                                               |                           | - name: map                                      |                  |
|                                               |                           | - [description]: @headers:brief                  |                  |
|                                               |                           |                                                  |                  |
|                                               |                           | @code:shared-hash-map                            |                  |
|                                               |                           | - name: RubyComment                              |                  |
|                                               |                           | - keyType: @id                                   |                  |
|                                               |                           | - valueType: @string                             |                  |
|                                               |                           | > - [list]: @code:map-entry                      |                  |
+-----------------------------------------------+---------------------------+--------------------------------------------------+------------------+
| > - [list]: @comments:shell comment           | - [list]: @code:linebreak | @code:namespace                                  | @HashMaps        |
|                                               |                           | - macro: #pragma once                            |                  |
|                                               |                           | - name: map                                      |                  |
|                                               |                           | - [description]: @headers:brief                  |                  |
|                                               |                           |                                                  |                  |
|                                               |                           | @code:shared-hash-map                            |                  |
|                                               |                           | - name: ShellComment                             |                  |
|                                               |                           | - keyType: @id                                   |                  |
|                                               |                           | - valueType: @string                             |                  |
|                                               |                           | > - [list]: @code:map-entry                      |                  |
+-----------------------------------------------+---------------------------+--------------------------------------------------+------------------+
| > - [list]: @comments:sql comment             | - [list]: @code:linebreak | @code:namespace                                  | @HashMaps        |
|                                               |                           | - macro: #pragma once                            |                  |
|                                               |                           | - name: map                                      |                  |
|                                               |                           | - [description]: @headers:brief                  |                  |
|                                               |                           |                                                  |                  |
|                                               |                           | @code:shared-hash-map                            |                  |
|                                               |                           | - name: SqlComment                               |                  |
|                                               |                           | - keyType: @id                                   |                  |
|                                               |                           | - valueType: @string                             |                  |
|                                               |                           | > - [list]: @code:map-entry                      |                  |
+-----------------------------------------------+---------------------------+--------------------------------------------------+------------------+
| > - [list]: @comments:comment syntax          | - [list]: @code:linebreak | @code:namespace                                  | @HashMaps        |
|                                               |                           | - macro: #pragma once                            |                  |
|                                               |                           | - name: map                                      |                  |
|                                               |                           | - [description]: @headers:brief                  |                  |
|                                               |                           |                                                  |                  |
|                                               |                           | @code:shared-hash-map                            |                  |
|                                               |                           | - name: CommentSyntax                            |                  |
|                                               |                           | - keyType: @string                               |                  |
|                                               |                           | - valueType: @commentMap                         |                  |
|                                               |                           | > - [list]: @code:map-entry                      |                  |
+-----------------------------------------------+---------------------------+--------------------------------------------------+------------------+
|                                               | - [list]: @code:linebreak | @code:namespace                                  | @HashMaps        |
|                                               |                           | - macro: #pragma once                            |                  |
|                                               |                           | - name: map                                      |                  |
|                                               |                           |                                                  |                  |
|                                               |                           | @code:hash-map                                   |                  |
|                                               |                           | - name: manifestSyntax                           |                  |
|                                               |                           | - keyType: @string                               |                  |
|                                               |                           | - valueType: @string                             |                  |
+-----------------------------------------------+---------------------------+--------------------------------------------------+------------------+
|                                               | - [list]: @code:linebreak | @code:namespace                                  | @HashMaps        |
|                                               |                           | - macro: #pragma once                            |                  |
|                                               |                           | - name: map                                      |                  |
|                                               |                           |                                                  |                  |
|                                               |                           | @code:hash-map                                   |                  |
|                                               |                           | - name: datePatterns                             |                  |
|                                               |                           | - keyType: @string                               |                  |
|                                               |                           | - valueType: @string                             |                  |
+-----------------------------------------------+---------------------------+--------------------------------------------------+------------------+

## headers

+---------------+----------------------------------------------------------------------------+------------------------------------------+
| file          | brief                                                                      | description                              |
+===============+============================================================================+==========================================+
| ProjectInfo.h | ```                                                                        | Product name, version, and source        |
|               | @file ProjectInfo.h                                                        |  commit.                                 |
|               | @brief Project metadata — the generated ProjectInfo namespace.             |                                          |
|               | ```                                                                        |                                          |
+---------------+----------------------------------------------------------------------------+------------------------------------------+
| Identifiers.h | ```                                                                        | Every Id:: name and transform-operation  |
|               | @file Identifiers.h                                                        |  name.                                   |
|               | @brief CAST's identifier and transform-name vocabulary.                    |                                          |
|               | ```                                                                        |                                          |
+---------------+----------------------------------------------------------------------------+------------------------------------------+
| Text.h        | ```                                                                        | One string per fatal, plus the success   |
|               | @file Text.h                                                               |  line.                                   |
|               | @brief Engine message strings — one constant per fatal, one for success.   |                                          |
|               | ```                                                                        |                                          |
+---------------+----------------------------------------------------------------------------+------------------------------------------+
| Files.h       | ```                                                                        | File and directory names the engine      |
|               | @file Files.h                                                              |  reads and writes.                       |
|               | @brief CAST's own file and directory names, referenced by the engine.      |                                          |
|               | ```                                                                        |                                          |
+---------------+----------------------------------------------------------------------------+------------------------------------------+
| HashMaps.h    | ```                                                                        | Banner palette and per-extension comment |
|               | @file HashMaps.h                                                           |  syntax.                                 |
|               | @brief CAST's banner palette and per-extension comment-syntax tables.      |                                          |
|               | ```                                                                        |                                          |
+---------------+----------------------------------------------------------------------------+------------------------------------------+
| Generated.h   | ```                                                                        | Include umbrella for every generated     |
|               | @file Generated.h                                                          |  header.                                 |
|               | @brief CAST's generated-header umbrella — includes every generated header. |                                          |
|               | ```                                                                        |                                          |
+---------------+----------------------------------------------------------------------------+------------------------------------------+

## output index

+--------------------+-----------+-------------------------+------------+
| list               | separator | structure               | file       |
+====================+===========+=========================+============+
| - [list]: @headers |           | @code:line              | @Generated |
|                    |           | - macro: #pragma once   |            |
|                    |           |                         |            |
|                    |           | - [list]: @code:include |            |
+--------------------+-----------+-------------------------+------------+

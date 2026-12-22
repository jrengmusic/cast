# Spell

## index

| alias            | symbol                            |
| ---------------- | --------------------------------- |
| @code            | ../../../../jam/cast/code.cast    |
| @jam             | ../../../../jam/cast/jam.cast     |
| @modules         | ../../../../jam/modules.md        |
| @cmake           | cmake.cast                        |
| @project-info    | ../project-info.md                |
| @ProjectInfo     | ../Source/generated/ProjectInfo.h |
| @CMakeLists      | ../CMakeLists.txt                 |
| @InfoPlist       | ../Info.plist                     |
| @VersionResource | ../resources.rc                   |

## headers

+---------------+----------------------------------------------------------------+------------------------------------------+
| file          | brief                                                          | description                              |
+===============+================================================================+==========================================+
| ProjectInfo.h | ```                                                            | Product name, version, and company info. |
|               | @file ProjectInfo.h                                            |                                          |
|               | @brief Project metadata — the generated ProjectInfo namespace. |                                          |
|               | ```                                                            |                                          |
+---------------+----------------------------------------------------------------+------------------------------------------+

## output

+---------------------------------------------------+-----------+-------------------------------------------+------------------+
| list                                              | separator | structure                                 | file             |
+===================================================+===========+===========================================+==================+
| > - [list]: @project-info:project info            |           | @code:namespace                           | @ProjectInfo     |
|                                                   |           | - macro: #pragma once                     |                  |
|                                                   |           | - name: ProjectInfo                       |                  |
|                                                   |           | - [description]: @headers:brief           |                  |
|                                                   |           | > - [list]: @code:constant                |                  |
+---------------------------------------------------+-----------+-------------------------------------------+------------------+
| - [list]: @project-info:cmake                     |           | @cmake:cmake                              | @CMakeLists      |
| - [list]: @project-info:project info              |           |                                           |                  |
| - [list]: @project-info:property list             |           |                                           |                  |
| - [list]: @modules:framework                      |           |                                           |                  |
| - [list]: @project-info:modules                   |           | - [list]: @jam:module                     |                  |
| - [list]: @project-info:modules                   |           | - [list]: @jam:module-link                |                  |
| - [list]: @project-info:source glob               |           | - [list]: @cmake:glob-pattern             |                  |
| - [list]: @project-info:modules                   |           | - [list]: @cmake:link                     |                  |
|                                                   |           | - module-libraries: @jam:module-libraries |                  |
| - [list]: @modules:library                        |           | - [list]: @jam:module-library             |                  |
|                                                   |           | - gui-app: @jam:gui-app                   |                  |
|                                                   |           | - bundle: @jam:bundle                     |                  |
|                                                   |           | - target: ${PROJECT_NAME}                 |                  |
| - [list]: @project-info:icons                     |           | - [list]: @cmake:value                    |                  |
|                                                   |           | - app-header: @jam:framework-header       |                  |
|                                                   |           | - target: ${PROJECT_NAME}                 |                  |
| - [list]: @project-info:modules                   |           | - [list]: @cmake:link                     |                  |
+---------------------------------------------------+-----------+-------------------------------------------+------------------+
| - [list]: @project-info:property list:type=string |           | @code:[xml]property-list                  | @InfoPlist       |
|                                                   |           | - [list]: @code:property                  |                  |
| - [list]: @project-info:property list:type=bool   |           | - [list]: @code:entitlement               |                  |
|                                                   |           | - documentTypes: @code:document-types     |                  |
|                                                   |           | - documentType: @code:document-type       |                  |
|                                                   |           | - extensions: @code:document-extensions   |                  |
| - [list]: @project-info:document extensions       |           | - [list]: @code:document-extension        |                  |
| - [list]: @project-info:document type             |           | - [list]: @code:property                  |                  |
+---------------------------------------------------+-----------+-------------------------------------------+------------------+
| - [list]: @project-info:cmake                     |           | @code:version-resource                    | @VersionResource |
| - [list]: @project-info:version resource          |           | - [list]: @code:version-value             |                  |
|                                                   |           | - iconResource: @code:icon-resource       |                  |
+---------------------------------------------------+-----------+-------------------------------------------+------------------+

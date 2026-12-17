## index

+---------------+-----------------------------------+
| alias         | symbol                            |
+===============+===================================+
| @code         | ../../../jam/cast/code.cast       |
| @modules      | ../../../jam/modules.md           |
| @juce         | ../../../jam/cast/juce.cast       |
| @cmake        | cmake.cast                        |
| @project-info | ../project-info.md                |
| @ProjectInfo  | ../Source/generated/ProjectInfo.h |
| @CMakeLists   | ../CMakeLists.txt                 |
| @semicolon    | ;                                 |
+---------------+-----------------------------------+

## headers

+---------------+----------------------------------------------------------------+---------------------------+
| file          | brief                                                          | description               |
+===============+================================================================+===========================+
| ProjectInfo.h | ```                                                            | Product name and version. |
|               | @file ProjectInfo.h                                            |                           |
|               | @brief Project metadata — the generated ProjectInfo namespace. |                           |
|               | ```                                                            |                           |
+---------------+----------------------------------------------------------------+---------------------------+

## output

+----------------------------------------+----------------------+------------------------------------+--------------+
| list                                   | separator            | structure                          | file         |
+========================================+======================+====================================+==============+
| - [list]: @project-info:cmake          | - [list]: @semicolon | @cmake:cmake                       | @CMakeLists  |
| - [list]: @project-info:project info   |                      |                                    |              |
| - [list]: @project-info:release        | - [list]: @semicolon | - [list]: @cmake:mac               |              |
| - [list]: @project-info:debug          | - [list]: @semicolon | - [list]: @cmake:mac               |              |
| - [list]: @project-info:user module    |                      | - [list]: @cmake:module            |              |
| - [list]: @project-info:source glob    |                      | - [list]: @cmake:glob-pattern      |              |
| - [list]: @project-info:macro          |                      | - [list]: @cmake:value             |              |
| - [list]: @project-info:include        |                      | - [list]: @cmake:value             |              |
| - [list]: @project-info:juce module    |                      | - [list]: @cmake:value             |              |
| - [list]: @project-info:user module    |                      | - [list]: @cmake:link              |              |
|                                        |                      | - patched-juce: @juce:patched-juce |              |
| - [list]: @modules:patch               |                      | - [list]: @juce:patch              |              |
+----------------------------------------+----------------------+------------------------------------+--------------+
| > - [list]: @project-info:project info |                      | @code:namespace                    | @ProjectInfo |
|                                        |                      | - macro: #pragma once              |              |
|                                        |                      | - name: ProjectInfo                |              |
|                                        |                      | - [description]: @headers:brief    |              |
|                                        |                      | > - [list]: @code:constant         |              |
+----------------------------------------+----------------------+------------------------------------+--------------+

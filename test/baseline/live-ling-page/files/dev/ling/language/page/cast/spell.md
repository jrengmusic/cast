## index

| alias         | symbol                            |
| ------------- | --------------------------------- |
| @code         | ../../../../jam/cast/code.cast    |
| @project-info | ../project-info.md                |
| @ProjectInfo  | ../Source/generated/ProjectInfo.h |
| @page         | page.cast                         |
| @cmake        | cmake.cast                        |
| @juce         | ../../../../jam/cast/juce.cast    |
| @modules      | ../../../../jam/modules.md        |
| @Source       | ../Source/page.cpp                |
| @CMakeLists   | ../CMakeLists.txt                 |
| @JuceHeader   | ../Source/JuceHeader.h            |

## headers

+---------------+-----------------------------------------------------------------+-------------------------------------------+
| file          | brief                                                           | description                               |
+===============+=================================================================+===========================================+
| ProjectInfo.h | ```                                                             | Product name, version, and source commit. |
|               | @file ProjectInfo.h                                             |                                           |
|               | @brief Project metadata — the ProjectInfo namespace, generated. |                                           |
|               | ```                                                             |                                           |
+---------------+-----------------------------------------------------------------+-------------------------------------------+

## output

+----------------------------------------+-----------+------------------------------------+--------------+
| list                                   | separator | structure                          | file         |
+========================================+===========+====================================+==============+
|                                        |           | @cmake:cmake                       | @CMakeLists  |
|                                        |           | - patched-juce: @juce:patched-juce |              |
| - [list]: @modules:patch               |           | - [list]: @juce:patch              |              |
| - [list]: @project-info:pack           |           | - [list]: @cmake:pack-value        |              |
+----------------------------------------+-----------+------------------------------------+--------------+
|                                        |           | @page:source                       | @Source      |
+----------------------------------------+-----------+------------------------------------+--------------+
|                                        |           | @page:juce-header                  | @JuceHeader  |
+----------------------------------------+-----------+------------------------------------+--------------+
| > - [list]: @project-info:project info |           | @code:namespace                    | @ProjectInfo |
|                                        |           | - macro: #pragma once              |              |
|                                        |           | - name: ProjectInfo                |              |
|                                        |           | - [description]: @headers:brief    |              |
|                                        |           | > - [list]: @code:constant         |              |
+----------------------------------------+-----------+------------------------------------+--------------+

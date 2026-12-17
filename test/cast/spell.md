# Spell

## index

| alias         | symbol                     |
| ------------- | -------------------------- |
| @jam          | ../../../jam/cast/jam.cast |
| @modules      | ../../../jam/modules.md    |
| @cmake        | cmake.cast                 |
| @project-info | ../project-info.md         |
| @CMakeLists   | ../CMakeLists.txt          |

## output

+--------------------------------------+-----------+-------------------------------------------+-------------+
| list                                 | separator | structure                                 | file        |
+======================================+===========+===========================================+=============+
| - [list]: @project-info:cmake        |           | @cmake:cmake                              | @CMakeLists |
| - [list]: @project-info:project info |           |                                           |             |
| - [list]: @modules:framework         |           |                                           |             |
| - [list]: @project-info:modules      |           | - [list]: @jam:module                     |             |
| - [list]: @project-info:modules      |           | - [list]: @jam:module-link                |             |
| - [list]: @project-info:source glob  |           | - [list]: @cmake:glob-pattern             |             |
| - [list]: @project-info:modules      |           | - [list]: @cmake:link                     |             |
|                                      |           | - module-libraries: @jam:module-libraries |             |
| - [list]: @modules:library           |           | - [list]: @jam:module-library             |             |
|                                      |           | - console-app: @jam:console-app           |             |
|                                      |           | - app-header: @jam:framework-header       |             |
|                                      |           | - target: ${PROJECT_NAME}                 |             |
| - [list]: @project-info:modules      |           | - [list]: @cmake:link                     |             |
+--------------------------------------+-----------+-------------------------------------------+-------------+

# Project Info

## index

+--------------+----------------------------------------------+
| alias        | symbol                                       |
+==============+==============================================+
| @char        | const char* const                            |
| @module-path | ${CMAKE_CURRENT_SOURCE_DIR}/../../jam        |
| @source      | ${CMAKE_CURRENT_SOURCE_DIR}/Source           |
| @generated   | ${CMAKE_CURRENT_SOURCE_DIR}/Source/generated |
| @productName | eve-cygwinPTY                                |
+--------------+----------------------------------------------+

## project info

```
@brief Project metadata — the ProjectInfo namespace, generated.

Every field is a complete literal; nothing downstream derives, concatenates, or restates a value.
```

+------------------+-------+--------------------------------------------------+-----------+--------------------------------+
| name             | type  | value                                            | format    | description                    |
+==================+=======+==================================================+===========+================================+
| projectName      | @char | @productName                                     | toLiteral | Product name.                  |
| companyName      | @char | JRENG                                            | toLiteral | Company name.                  |
| legalCompanyName | @char | Jubilant Research of Eclectic Novelty Generation | toLiteral | Full legal company name.       |
| versionString    | @char | 0.0.1                                            | toLiteral | Product version string.        |
| versionNumber    | int   | 0x1                                              |           | Product version, hex encoding. |
| productWebsite   | @char | `https://jrengmusic.com`                         |           | Product website URL.           |
| companyEmail     | @char | info@jrengmusic.com                              | toLiteral | Company contact email.         |
+------------------+-------+--------------------------------------------------+-----------+--------------------------------+

## cmake

+-----------------------------+-----------------------------------------+------------------------------------+
| key                         | value                                   | description                        |
+=============================+=========================================+====================================+
| projectDescription          | MSYS2 and Cygwin pty helper of EVE      | Project description, single line   |
+-----------------------------+-----------------------------------------+------------------------------------+
| minimumVersion              | 3.25                                    | CMake minimum version              |
+-----------------------------+-----------------------------------------+------------------------------------+
| cxxStandard                 | 17                                      | C++ language standard              |
+-----------------------------+-----------------------------------------+------------------------------------+
| msvcRuntime                 | `MultiThreaded$<$<CONFIG:Debug>:Debug>` | MSVC runtime library selection     |
+-----------------------------+-----------------------------------------+------------------------------------+
| modulePath                  | @module-path                            | Module root                        |
+-----------------------------+-----------------------------------------+------------------------------------+
| targetName                  | @productName                            | CMake target name                  |
+-----------------------------+-----------------------------------------+------------------------------------+
| productName                 | @productName                            | Product name                       |
+-----------------------------+-----------------------------------------+------------------------------------+
| interproceduralOptimization | ON                                      | CMAKE_INTERPROCEDURAL_OPTIMIZATION |
+-----------------------------+-----------------------------------------+------------------------------------+
| compileJobMemory            | 1280                                    | Compile pool RAM per job, MiB      |
+-----------------------------+-----------------------------------------+------------------------------------+

## modules

+--------------+---------------------+---------------------------------------------------+------------------------------------------------------------------------------+
| root         | name                | dependencies                                      | description                                                                  |
+==============+=====================+===================================================+==============================================================================+
| @module-path | jam_core            | Threads::Threads                                  | JAM Core                                                                     |
| @module-path | jam_events          | jam_core                                          | Clean-room MessageManager, Timer, MessageUpdater, ChangeBroadcaster, and IPC |
| @module-path | jam_data_structures | jam_core jam_events                               | Properties management and data model utilities — model, parameters           |
| @module-path | jam_document        | jam_core                                          | Universal line break and reflow over jam::Document (UAX #14)                 |
| @module-path | jam_style           | jam_core                                          | JAM Style — colour, font, icon and metric ids                                |
| @module-path | jam_graphics        | jam_core jam_data_structures jam_events jam_style | Graphics utilities, blur, shadows, colours, fonts, mesh                      |
| @module-path | jam_terminal        | jam_core jam_events jam_data_structures           | VT read-side engine, TTY, protocol                                           |
+--------------+---------------------+---------------------------------------------------+------------------------------------------------------------------------------+

## source glob

+---------+-----------+-------------------------------------+
| path    | extension | description                         |
+=========+===========+=====================================+
| @source | cpp       | Source .cpp files                   |
| @source | h         | Source headers, including generated |
+---------+-----------+-------------------------------------+

## macro

+---------------------+-------------------------------------------------------+------------------------------------+
| name                | value                                                 | description                        |
+=====================+=======================================================+====================================+
| crtSecureNoWarnings | `$<$<PLATFORM_ID:Windows>:_CRT_SECURE_NO_WARNINGS=1>` | C runtime deprecation warnings off |
+---------------------+-------------------------------------------------------+------------------------------------+
| winver              | `$<$<PLATFORM_ID:Windows>:WINVER=_WIN32_WINNT_WIN10>` | Windows API version                |
+---------------------+-------------------------------------------------------+------------------------------------+
| win32Ie             | `$<$<PLATFORM_ID:Windows>:_WIN32_IE=0x0A00>`          | Windows IE platform version        |
+---------------------+-------------------------------------------------------+------------------------------------+

## include

+-----------+------------+-------------------+
| name      | value      | description       |
+===========+============+===================+
| generated | @generated | Generated headers |
+-----------+------------+-------------------+

## toolchain

+----------+---------+------------------------------------------------------------+
| argument | command | flag                                                       |
+==========+=========+============================================================+
|          | cast    | ../../jam/cast/spell.md                                    |
+----------+---------+------------------------------------------------------------+
|          | cmake   | -S . -B Builds/Release -G Ninja -DCMAKE_BUILD_TYPE=Release |
+----------+---------+------------------------------------------------------------+
|          | ninja   | -C Builds/Release                                          |
+----------+---------+------------------------------------------------------------+
| debug    | cast    | ../../jam/cast/spell.md                                    |
+----------+---------+------------------------------------------------------------+
| debug    | cmake   | -S . -B Builds/Debug -G Ninja -DCMAKE_BUILD_TYPE=Debug     |
+----------+---------+------------------------------------------------------------+
| debug    | ninja   | -C Builds/Debug                                            |
+----------+---------+------------------------------------------------------------+

## compile option

+-------------------------+---------------+----------------+--------------------------------+------------------------------------------------------------------------------+
| name                    | configuration | msvc           | clang                          | description                                                                  |
+=========================+===============+================+================================+==============================================================================+
| shadow                  | all           | /wd4456        | -Wno-shadow                    | Lambda captures / declarations may shadow intentionally                      |
+-------------------------+---------------+----------------+--------------------------------+------------------------------------------------------------------------------+
| unusedParameter         | all           | /wd4100        | -Wno-unused-parameter          | Debug/template code may not use all parameters                               |
+-------------------------+---------------+----------------+--------------------------------+------------------------------------------------------------------------------+
| signConversion          | all           |                | -Wno-sign-conversion           | Array indexing, safe in this context                                         |
+-------------------------+---------------+----------------+--------------------------------+------------------------------------------------------------------------------+
| floatToDoubleConversion | all           | /wd4244        | -Wno-implicit-float-conversion | Double/float conversions                                                     |
+-------------------------+---------------+----------------+--------------------------------+------------------------------------------------------------------------------+
| permissiveMinus         | all           | /permissive-   |                                | Standards conformance matching clang                                         |
+-------------------------+---------------+----------------+--------------------------------+------------------------------------------------------------------------------+
| rvalueCast              | all           | /Zc:rvalueCast |                                | Off by default, not implied by /permissive- — needed for correct T deduction |
+-------------------------+---------------+----------------+--------------------------------+------------------------------------------------------------------------------+
| warningLevel4           | all           | /W4            |                                | Warning level 4                                                              |
+-------------------------+---------------+----------------+--------------------------------+------------------------------------------------------------------------------+
| fullPathInPdb           | all           | /FC            |                                | Full path in PDB, required for debugger source-line resolution               |
+-------------------------+---------------+----------------+--------------------------------+------------------------------------------------------------------------------+
| fullOptimization        | Release       | /O2            | /clang:-O3                     | Full optimization                                                            |
+-------------------------+---------------+----------------+--------------------------------+------------------------------------------------------------------------------+
| linkTimeOptimization    | Release       | /GL            | -flto=thin                     | Link-time optimization codegen                                               |
+-------------------------+---------------+----------------+--------------------------------+------------------------------------------------------------------------------+
| noOptimization          | Debug         | /Od            |                                | No optimization                                                              |
+-------------------------+---------------+----------------+--------------------------------+------------------------------------------------------------------------------+

## link option

+----------------------+----------+---------------------------------------+
| name                 | value    | description                           |
+======================+==========+=======================================+
| linkTimeCodegen      | /LTCG    | Whole-program link-time codegen       |
+----------------------+----------+---------------------------------------+
| deadCodeStripping    | /OPT:REF | Strip unreferenced functions and data |
+----------------------+----------+---------------------------------------+
| identicalCodeFolding | /OPT:ICF | Fold identical COMDATs                |
+----------------------+----------+---------------------------------------+

## pack

+----------+-------------------+-----------------------------------+
| name     | value             | description                       |
+==========+===================+===================================+
| folder   | ../Source/windows | Archive folder                    |
+----------+-------------------+-----------------------------------+
| format   | zip               | Archive format                    |
+----------+-------------------+-----------------------------------+
| platform | Windows           | Platform word in the archive name |
+----------+-------------------+-----------------------------------+

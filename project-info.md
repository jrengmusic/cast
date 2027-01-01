# Project Info

## index

+--------------+----------------------------------------------+
| alias        | symbol                                       |
+==============+==============================================+
| @char        | const char* const                            |
| @module-path | ${CMAKE_CURRENT_SOURCE_DIR}/../jam           |
| @source      | ${CMAKE_CURRENT_SOURCE_DIR}/Source           |
| @generated   | ${CMAKE_CURRENT_SOURCE_DIR}/Source/generated |
+--------------+----------------------------------------------+

## root

+------+--------------+--------------------+
| name | value        | description        |
+======+==============+====================+
| jam  | @module-path | JAM framework root |
+------+--------------+--------------------+

## project info

```
@brief Project metadata — the ProjectInfo namespace, generated.

Every field is a complete literal; nothing downstream derives, concatenates, or restates a value.
```

+------------------+-------+--------------------------------------------------+-----------+-----------------------------------+
| name             | type  | value                                            | format    | description                       |
+==================+=======+==================================================+===========+===================================+
| projectName      | @char | cast                                             | toLiteral | Codegen Annotated Source of Truth |
| companyName      | @char | JRENG                                            | toLiteral | Company name.                     |
| legalCompanyName | @char | Jubilant Research of Eclectic Novelty Generation | toLiteral | Full legal company name.          |
| versionString    | @char | 0.0.1                                            | toLiteral | Product version string.           |
| versionNumber    | int   | 0x1                                              |           | Product version, hex encoding.    |
| productWebsite   | @char | `https://jrengmusic.com`                         |           | Product website URL.              |
| companyEmail     | @char | info@jrengmusic.com                              | toLiteral | Company contact email.            |
+------------------+-------+--------------------------------------------------+-----------+-----------------------------------+

## cmake

+-----------------------------+----------------------------------------------------------------------+-------------------------------------+
| key                         | value                                                                | description                         |
+=============================+======================================================================+=====================================+
| projectDescription          | Codegen Annotated Source of Truth                                    | Project description, single line    |
+-----------------------------+----------------------------------------------------------------------+-------------------------------------+
| minimumVersion              | 3.25                                                                 | CMake minimum version               |
+-----------------------------+----------------------------------------------------------------------+-------------------------------------+
| cxxStandard                 | 17                                                                   | C++ language standard               |
+-----------------------------+----------------------------------------------------------------------+-------------------------------------+
| deploymentTarget            | `11.0`                                                               | Minimum macOS deployment target     |
+-----------------------------+----------------------------------------------------------------------+-------------------------------------+
| architecture                | ${CAST_HOST_PROCESSOR}                                               | macOS architectures                 |
+-----------------------------+----------------------------------------------------------------------+-------------------------------------+
| msvcRuntime                 | `MultiThreaded$<$<CONFIG:Debug>:Debug>`                              | MSVC runtime library selection      |
+-----------------------------+----------------------------------------------------------------------+-------------------------------------+
| modulePath                  | @module-path                                                         | User module root                    |
+-----------------------------+----------------------------------------------------------------------+-------------------------------------+
| installDirectory            | $<IF:$<PLATFORM_ID:Windows>,$ENV{USERPROFILE},$ENV{HOME}>/.local/bin | Installed binary directory          |
+-----------------------------+----------------------------------------------------------------------+-------------------------------------+
| bundleIdentifier            | com.jrengmusic.cast                                                  | Bundle identifier                   |
+-----------------------------+----------------------------------------------------------------------+-------------------------------------+
| targetName                  | cast                                                                 | CMake target name                   |
+-----------------------------+----------------------------------------------------------------------+-------------------------------------+
| companyCopyright            | © 2026 JRENG                                                         | Company copyright                   |
+-----------------------------+----------------------------------------------------------------------+-------------------------------------+
| productName                 | cast                                                                 | Product name                        |
+-----------------------------+----------------------------------------------------------------------+-------------------------------------+
| buildVersion                | 0.0.1                                                                | Build version                       |
+-----------------------------+----------------------------------------------------------------------+-------------------------------------+
| interproceduralOptimization | ON                                                                   | CMAKE_INTERPROCEDURAL_OPTIMIZATION  |
+-----------------------------+----------------------------------------------------------------------+-------------------------------------+
| compileJobMemory            | 1280                                                                 | Compile pool RAM per job, MiB       |
+-----------------------------+----------------------------------------------------------------------+-------------------------------------+
| repository                  | jrengmusic/cast                                                      | GitHub repository of the release    |
+-----------------------------+----------------------------------------------------------------------+-------------------------------------+
| installerResourceDirectory  | ${CMAKE_SOURCE_DIR}/cast/installer/resources                         | Installer artwork directory         |
+-----------------------------+----------------------------------------------------------------------+-------------------------------------+
| installDirectoryWindows     | $PROFILE\\.local\\bin                                                | Windows installer default directory |
+-----------------------------+----------------------------------------------------------------------+-------------------------------------+

## modules

| root         | name                       | dependencies                                                                                              | description                                                                                      |
| ------------ | -------------------------- | --------------------------------------------------------------------------------------------------------- | ------------------------------------------------------------------------------------------------ |
| @module-path | jam_core                   | Threads::Threads                                                                                          | JAM Core                                                                                         |
| @module-path | jam_events                 | jam_core                                                                                                  | Clean-room MessageManager, Timer, MessageUpdater, ChangeBroadcaster, and IPC                     |
| @module-path | jam_document               | jam_core                                                                                                  | Universal line break and reflow (UAX #14)                                                        |
| @module-path | jam_markdown               | jam_core jam_document jam_web                                                                             | Clean-room native CommonMark + GFM markdown parsing and rendering                                |
| @module-path | jam_graphics               | jam_core jam_data_structures jam_events jam_style                                                         | Graphics utilities, blur, shadows, colours, fonts, mesh                                          |
| @module-path | jam_data_structures        | jam_core jam_events                                                                                       | Properties tree, lock-free Parameters, and the Model over both                                   |
| @module-path | jam_web                    | jam_core                                                                                                  | HTML authored-subset and CSS Syntax Level 3 subset tokenizers and parsers                        |
| @module-path | jam_style                  | jam_core                                                                                                  | JAM Style — colour, font, icon and metric ids                                                    |
| @module-path | jam_gui_basics             | jam_core jam_events jam_graphics jam_data_structures jam_style jam_document                               | GUI foundation — Component, Window, widgets and style                                            |
| @module-path | jam_mermaid_diagram        | jam_core jam_document jam_web                                                                             | Clean-room native mermaid diagram parsing over jam::Document producing the semantic Element tree |
| @module-path | jam_markdown_graphics      | jam_core jam_document jam_graphics jam_gui_basics jam_markdown jam_mermaid_diagram jam_style jam_terminal | Markdown and mermaid materialisation, layout and view component                                  |
| @module-path | jam_syntax_tree            | jam_core                                                                                                  | Module header aggregating all jam_syntax_tree submodule includes.                                |
| @module-path | jam_terminal               | jam_core jam_events jam_data_structures                                                                   | VT read-side engine, TTY, protocol vocabulary, keyboard encoding                                 |
| @module-path | jam_tui                    | jam_core jam_events jam_graphics jam_style jam_markdown jam_markdown_graphics jam_gui_basics jam_terminal | Terminal user interface components, painted through the terminal graphics context                |
| @module-path | jam_audio_basics           | jam_core                                                                                                  | Clean-room audio buffers, MIDI, decibels, and load measurement                                   |
| @module-path | jam_audio_devices          | jam_core jam_events jam_data_structures jam_audio_basics                                                  | JAM Audio Device Abstractions                                                                    |
| @module-path | jam_model_context_protocol | jam_core jam_events jam_data_structures jam_terminal                                                      | JSON-RPC 2.0 Model Context Protocol stdio server                                                 |

## source glob

+---------+-----------+-------------------------------------+
| path    | extension | description                         |
+=========+===========+=====================================+
| @source | cpp       | Source .cpp files                   |
| @source | h         | Source headers, including generated |
+---------+-----------+-------------------------------------+

## macro

+------------------+---------------------------------------------------+--------------------------------------------------+
| name             | value                                             | description                                      |
+==================+===================================================+==================================================+
| win32LeanAndMean | `$<$<PLATFORM_ID:Windows>:WIN32_LEAN_AND_MEAN=1>` | Exclude rarely used Windows headers              |
| nominmax         | `$<$<PLATFORM_ID:Windows>:NOMINMAX=1>`            | No Windows min/max macros                        |
| win32Ie          | `$<$<PLATFORM_ID:Windows>:_WIN32_IE=0x0A00>`      | Windows IE platform version                      |
| haveFreetype     | HAVE_FREETYPE                                     | FreeType font backend, consumed by jam_graphics  |
| haveUnistdH      | `$<$<NOT:$<PLATFORM_ID:Windows>>:HAVE_UNISTD_H>`  | POSIX unistd.h present, non-Windows              |
| jamLeakDetector  | `JAM_LEAK_DETECTOR=$<IF:$<CONFIG:Debug>,1,0>`     | Deterministic heap leak detector in Debug builds |
| debugConfig      | `$<$<CONFIG:Debug>:DEBUG=1;_DEBUG=1>`             | Enable JAM_DEBUG in Debug builds                 |
| releaseConfig    | `$<$<NOT:$<CONFIG:Debug>>:NDEBUG=1>`              | Disable assertions in Release builds             |
+------------------+---------------------------------------------------+--------------------------------------------------+

## include

+------------+--------------+-------------------------------------------+
| name       | value        | description                               |
+============+==============+===========================================+
| modulePath | @module-path | User module root, for #include resolution |
| generated  | @generated   | Generated headers                         |
+------------+--------------+-------------------------------------------+

## help

+------------+-------------------------------+------------------------------------+
| name       | value                         | description                        |
+============+===============================+====================================+
| help       | Source/HELP.md                | Help document source               |
| styleSheet | ../jam/jam_tui/page/style.css | Stylesheet, embedded as BinaryData |
+------------+-------------------------------+------------------------------------+

## binary

| name       | value                           | description                                        |
| ---------- | ------------------------------- | -------------------------------------------------- |
| castOutput | Source/resources/cast-output.md | Output document resource                           |
| styleSheet | Source/style.css                | Stylesheet, embedded as BinaryData                 |
| settings   | Source/settings.md              | Default keybindings, embedded as BinaryData        |
| theme      | Source/theme.md                 | Default theme header, embedded as BinaryData       |
| parameters | Source/parameters.md            | TUI model parameter schema, embedded as BinaryData |
| scrollbar  | Source/resources/scrollbar.svg  | Default flex scrollbar, embedded as BinaryData     |
| tools      | Source/tools.json               | MCP tool manifest, embedded as BinaryData          |

## help binary

| name | value              | description                      |
| ---- | ------------------ | -------------------------------- |
| help | ${CAST_HELP_FILES} | Help documents BinaryData inputs |

## app binary

| name   | value                                    | description                        |
| ------ | ---------------------------------------- | ---------------------------------- |
| binary | ${CAST_FRAME_FILES} ${CAST_BINARY_FILES} | Application BinaryData input files |

## library

+---------+------------------------------------------------------------+------------------------------------+
| name    | value                                                      | description                        |
+=========+============================================================+====================================+
| dbghelp | `$<$<AND:$<PLATFORM_ID:Windows>,$<CONFIG:Debug>>:DbgHelp>` | Windows symbolization for          |
|         |                                                            |  jam::debug::LeakDetector in Debug |
+---------+------------------------------------------------------------+------------------------------------+

## toolchain

+----------+---------+----------------------------------------------------------------------------+
| argument | command | flag                                                                       |
+==========+=========+============================================================================+
|          | cast    | ../jam/cast/spell.md                                                       |
+----------+---------+----------------------------------------------------------------------------+
|          | cmake   | -S . -B Builds/Release -G Ninja -DCMAKE_BUILD_TYPE=Release -DCAST_SIGN=ON  |
+----------+---------+----------------------------------------------------------------------------+
|          | ninja   | -C Builds/Release                                                          |
+----------+---------+----------------------------------------------------------------------------+
|          | cmake   | -P gh.cmake                                                                |
+----------+---------+----------------------------------------------------------------------------+
| debug    | cast    | ../jam/cast/spell.md                                                       |
+----------+---------+----------------------------------------------------------------------------+
| debug    | cmake   | -S . -B Builds/Debug -G Ninja -DCMAKE_BUILD_TYPE=Debug                     |
+----------+---------+----------------------------------------------------------------------------+
| debug    | ninja   | -C Builds/Debug                                                            |
+----------+---------+----------------------------------------------------------------------------+
| no-sign  | cast    | ../jam/cast/spell.md                                                       |
+----------+---------+----------------------------------------------------------------------------+
| no-sign  | cmake   | -S . -B Builds/Release -G Ninja -DCMAKE_BUILD_TYPE=Release -DCAST_SIGN=OFF |
+----------+---------+----------------------------------------------------------------------------+
| no-sign  | ninja   | -C Builds/Release                                                          |
+----------+---------+----------------------------------------------------------------------------+

## pack

+----------+----------------------------------+------------+-----------------------------------+
| name     | mac                              | win        | description                       |
+==========+==================================+============+===================================+
| folder   | ../Release                       | ../Release | Archive folder                    |
| format   | pkg                              | exe        | Archive format                    |
| platform | macOS ${CMAKE_OSX_ARCHITECTURES} | Windows    | Platform word in the archive name |
+----------+----------------------------------+------------+-----------------------------------+

## release notes

+---------------------------------------------------------------------------------------------------------------------+
| note                                                                                                                |
+=====================================================================================================================+
| Release lane: a signed macOS pkg and Windows x64 and arm64 installers, uploaded to the GitHub release.              |
+---------------------------------------------------------------------------------------------------------------------+
| cast --sync syncs submodules deterministically from the submodule and region tables; a file can carry many regions. |
+---------------------------------------------------------------------------------------------------------------------+
| Signing data lives in cast/signing.md, and entitlements.plist is generated from it.                                 |
+---------------------------------------------------------------------------------------------------------------------+
| description is the reserved documentation column; an unknown bracketed name is a fatal diagnostic.                  |
+---------------------------------------------------------------------------------------------------------------------+

## release

+-------------------------+--------------------------------+----------------+--------+-----------------------------------------+
| name                    | mac                            | win            | stage  | description                             |
+=========================+================================+================+========+=========================================+
| shadow                  | -Wno-shadow                    | /wd4456        |        | Lambda captures / declarations may      |
|                         |                                |                |        |  shadow intentionally                   |
+-------------------------+--------------------------------+----------------+--------+-----------------------------------------+
| unusedParameter         | -Wno-unused-parameter          | /wd4100        |        | Debug/template code may not use all     |
|                         |                                |                |        |  parameters                             |
+-------------------------+--------------------------------+----------------+--------+-----------------------------------------+
| floatEqual              | -Wno-float-equal               |                |        | DSP exact float comparisons for bypass  |
|                         |                                |                |        |  detection                              |
+-------------------------+--------------------------------+----------------+--------+-----------------------------------------+
| signConversion          | -Wno-sign-conversion           |                |        | Array indexing, safe in this context    |
+-------------------------+--------------------------------+----------------+--------+-----------------------------------------+
| switchEnum              | -Wno-switch-enum               |                |        | Not every filter type needs every case  |
|                         |                                |                |        |  handled                                |
+-------------------------+--------------------------------+----------------+--------+-----------------------------------------+
| floatToDoubleConversion | -Wno-implicit-float-conversion | /wd4244        |        | DSP double/float conversions            |
+-------------------------+--------------------------------+----------------+--------+-----------------------------------------+
| permissiveMinus         |                                | /permissive-   |        | Standards conformance matching clang —  |
|                         |                                |                |        | Function::Map identity-cast deduction   |
|                         |                                |                |        |  needs it                               |
+-------------------------+--------------------------------+----------------+--------+-----------------------------------------+
| rvalueCast              |                                | /Zc:rvalueCast |        | Off by default, not implied by /        |
|                         |                                |                |        | permissive- — needed for correct T      |
|                         |                                |                |        |  deduction                              |
+-------------------------+--------------------------------+----------------+--------+-----------------------------------------+
| warningLevel4           |                                | /W4            |        | Warning level 4                         |
+-------------------------+--------------------------------+----------------+--------+-----------------------------------------+
| fullPathInPdb           |                                | /FC            |        | Full path in PDB, required for debugger |
|                         |                                |                |        |  source-line resolution                 |
+-------------------------+--------------------------------+----------------+--------+-----------------------------------------+
| optimization            | -O3                            | /O2            |        | Full optimization                       |
+-------------------------+--------------------------------+----------------+--------+-----------------------------------------+
| linkTimeOptimization    | -flto=thin                     | /GL            |        | Link-time optimization codegen          |
+-------------------------+--------------------------------+----------------+--------+-----------------------------------------+
| linkTimeCodegen         |                                | /LTCG          | linker | MSVC whole-program link-time codegen    |
+-------------------------+--------------------------------+----------------+--------+-----------------------------------------+
| deadCodeStripping       | -dead_strip                    | /OPT:REF       | linker | Strip unreferenced functions and data   |
+-------------------------+--------------------------------+----------------+--------+-----------------------------------------+
| deadDylibStripping      | -Wl,-dead_strip_dylibs         |                | linker | Drop the libraries that no live code    |
|                         |                                |                |        |  references.                            |
+-------------------------+--------------------------------+----------------+--------+-----------------------------------------+
| exportedSymbols         | -Wl,-exported_symbol,_main     |                | linker | Export the entry point only.            |
+-------------------------+--------------------------------+----------------+--------+-----------------------------------------+
| identicalCodeFolding    |                                | /OPT:ICF       | linker | Fold identical COMDATs                  |
+-------------------------+--------------------------------+----------------+--------+-----------------------------------------+

## debug

+-------------------------+--------------------------------+----------------+-------+-----------------------------------------+
| name                    | mac                            | win            | stage | description                             |
+=========================+================================+================+=======+=========================================+
| shadow                  | -Wno-shadow                    | /wd4456        |       | Lambda captures / declarations may      |
|                         |                                |                |       |  shadow intentionally                   |
+-------------------------+--------------------------------+----------------+-------+-----------------------------------------+
| unusedParameter         | -Wno-unused-parameter          | /wd4100        |       | Debug/template code may not use all     |
|                         |                                |                |       |  parameters                             |
+-------------------------+--------------------------------+----------------+-------+-----------------------------------------+
| floatEqual              | -Wno-float-equal               |                |       | DSP exact float comparisons for bypass  |
|                         |                                |                |       |  detection                              |
+-------------------------+--------------------------------+----------------+-------+-----------------------------------------+
| signConversion          | -Wno-sign-conversion           |                |       | Array indexing, safe in this context    |
+-------------------------+--------------------------------+----------------+-------+-----------------------------------------+
| switchEnum              | -Wno-switch-enum               |                |       | Not every filter type needs every case  |
|                         |                                |                |       |  handled                                |
+-------------------------+--------------------------------+----------------+-------+-----------------------------------------+
| floatToDoubleConversion | -Wno-implicit-float-conversion | /wd4244        |       | DSP double/float conversions            |
+-------------------------+--------------------------------+----------------+-------+-----------------------------------------+
| permissiveMinus         |                                | /permissive-   |       | Standards conformance matching clang —  |
|                         |                                |                |       | Function::Map identity-cast deduction   |
|                         |                                |                |       |  needs it                               |
+-------------------------+--------------------------------+----------------+-------+-----------------------------------------+
| rvalueCast              |                                | /Zc:rvalueCast |       | Off by default, not implied by /        |
|                         |                                |                |       | permissive- — needed for correct T      |
|                         |                                |                |       |  deduction                              |
+-------------------------+--------------------------------+----------------+-------+-----------------------------------------+
| warningLevel4           |                                | /W4            |       | Warning level 4                         |
+-------------------------+--------------------------------+----------------+-------+-----------------------------------------+
| fullPathInPdb           |                                | /FC            |       | Full path in PDB, required for debugger |
|                         |                                |                |       |  source-line resolution                 |
+-------------------------+--------------------------------+----------------+-------+-----------------------------------------+
| optimization            | -O0                            | /Od            |       | No optimization                         |
+-------------------------+--------------------------------+----------------+-------+-----------------------------------------+
| debugSymbols            | -g                             | /Zi            |       | Debug symbols                           |
+-------------------------+--------------------------------+----------------+-------+-----------------------------------------+

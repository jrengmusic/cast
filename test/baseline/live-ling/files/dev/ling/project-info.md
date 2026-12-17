# Project Info

## index

+--------------+----------------------------------------------+
| alias        | symbol                                       |
+==============+==============================================+
| @char        | const char* const                            |
| @juce-path   | ${CMAKE_CURRENT_SOURCE_DIR}/../../JUCE       |
| @user-module | ${CMAKE_CURRENT_SOURCE_DIR}/../jam           |
| @source      | ${CMAKE_CURRENT_SOURCE_DIR}/Source           |
| @generated   | ${CMAKE_CURRENT_SOURCE_DIR}/Source/generated |
+--------------+----------------------------------------------+

## project info

```
@brief Project metadata — the ProjectInfo namespace, generated.

Every field is a complete literal; nothing downstream derives, concatenates, or restates a value.
```

+------------------+-------+--------------------------------------------------+-----------+--------------------------------------------------+
| name             | type  | value                                            | format    | description                                      |
+==================+=======+==================================================+===========+==================================================+
| projectName      | @char | ling                                             | toLiteral | Language Index Navigation Graph                  |
| companyName      | @char | JRENG                                            | toLiteral | Company name.                                    |
| legalCompanyName | @char | Jubilant Research of Eclectic Novelty Generation | toLiteral | Full legal company name.                         |
| versionString    | @char | 0.0.1                                            | toLiteral | Product version string.                          |
| versionNumber    | int   | 0x1                                              |           | Product version, JUCE hex encoding.              |
| productWebsite   | @char | `https://jrengmusic.com`                         |           | Product website URL.                             |
| companyEmail     | @char | info@jrengmusic.com                              | toLiteral | Company contact email.                           |
| presetExtension  | @char | ling                                             | toLiteral | Preset file extension, without the leading dot.  |
| presetDefault    | @char | INIT                                             | toLiteral | Default init preset name, without the extension. |
+------------------+-------+--------------------------------------------------+-----------+--------------------------------------------------+

## cmake

+-----------------------------+----------------------------------------------+--------------------------------------------------+
| key                         | value                                        | description                                      |
+=============================+==============================================+==================================================+
| projectDescription          | Language Index Navigation Graph              | Project description, single line                 |
+-----------------------------+----------------------------------------------+--------------------------------------------------+
| banner                      | ling                                         | Banner artwork, printed at configure time        |
+-----------------------------+----------------------------------------------+--------------------------------------------------+
| minimumVersion              | 3.25                                         | CMake minimum version                            |
+-----------------------------+----------------------------------------------+--------------------------------------------------+
| juceTargetFunction          | juce_add_console_app                         | JUCE target-creation function                    |
+-----------------------------+----------------------------------------------+--------------------------------------------------+
| juceVersion                 | 8.0.17                                       | Required JUCE version, exact                     |
+-----------------------------+----------------------------------------------+--------------------------------------------------+
| cxxStandard                 | 17                                           | C++ language standard                            |
+-----------------------------+----------------------------------------------+--------------------------------------------------+
| deploymentTarget            | `11.0`                                       | Minimum macOS deployment target                  |
+-----------------------------+----------------------------------------------+--------------------------------------------------+
| architecture                | x86_64;arm64                                 | macOS architectures                              |
+-----------------------------+----------------------------------------------+--------------------------------------------------+
| msvcRuntime                 | `MultiThreaded$<$<CONFIG:Debug>:Debug>`      | MSVC runtime library selection                   |
+-----------------------------+----------------------------------------------+--------------------------------------------------+
| jucePath                    | @juce-path                                   | JUCE root                                        |
+-----------------------------+----------------------------------------------+--------------------------------------------------+
| userModulePath              | @user-module                                 | User module root                                 |
+-----------------------------+----------------------------------------------+--------------------------------------------------+
| installDirectory            | $ENV{HOME}/.local/bin                        | Installed binary directory                       |
+-----------------------------+----------------------------------------------+--------------------------------------------------+
| bundleIdentifier            | com.jrengmusic.ling                          | JUCE BUNDLE_ID                                   |
+-----------------------------+----------------------------------------------+--------------------------------------------------+
| targetName                  | ling                                         | CMake target name                                |
+-----------------------------+----------------------------------------------+--------------------------------------------------+
| companyCopyright            | © 2026 JRENG                                 | JUCE COMPANY_COPYRIGHT                           |
+-----------------------------+----------------------------------------------+--------------------------------------------------+
| productName                 | ling                                         | JUCE PRODUCT_NAME                                |
+-----------------------------+----------------------------------------------+--------------------------------------------------+
| buildVersion                | 0.0.1                                        | JUCE BUILD_VERSION                               |
+-----------------------------+----------------------------------------------+--------------------------------------------------+
| documentExtensions          | ling                                         | JUCE DOCUMENT_EXTENSIONS                         |
+-----------------------------+----------------------------------------------+--------------------------------------------------+
| binaryDataNamespace         | BinaryData                                   | juce_add_binary_data NAMESPACE                   |
+-----------------------------+----------------------------------------------+--------------------------------------------------+
| needsCurl                   | OFF                                          | JUCE NEEDS_CURL                                  |
+-----------------------------+----------------------------------------------+--------------------------------------------------+
| needsWebBrowser             | OFF                                          | JUCE NEEDS_WEB_BROWSER                           |
+-----------------------------+----------------------------------------------+--------------------------------------------------+
| needsWebview2               | OFF                                          | JUCE NEEDS_WEBVIEW2                              |
+-----------------------------+----------------------------------------------+--------------------------------------------------+
| needsStoreKit               | OFF                                          | JUCE NEEDS_STORE_KIT                             |
+-----------------------------+----------------------------------------------+--------------------------------------------------+
| interproceduralOptimization | ON                                           | CMAKE_INTERPROCEDURAL_OPTIMIZATION               |
+-----------------------------+----------------------------------------------+--------------------------------------------------+
| compileJobMemory            | 1280                                         | Compile pool RAM per job, MiB                    |
+-----------------------------+----------------------------------------------+--------------------------------------------------+
| precompiledHeader           | JuceHeader.h                                 | Project-source precompiled header                |
+-----------------------------+----------------------------------------------+--------------------------------------------------+
| repository                  | jrengmusic/ling                              | GitHub repository of the release                 |
+-----------------------------+----------------------------------------------+--------------------------------------------------+
| installerResourceDirectory  | ${CMAKE_SOURCE_DIR}/cast/installer/resources | Installer artwork directory                      |
+-----------------------------+----------------------------------------------+--------------------------------------------------+
| installDirectoryWindows     | $PROFILE\\.local\\bin                        | Windows installer default directory              |
+-----------------------------+----------------------------------------------+--------------------------------------------------+
| languageManifest            | language/cLang/cast/spell.md                 | Manifest of the language ling carries            |
+-----------------------------+----------------------------------------------+--------------------------------------------------+
| languageCoreManifest        | language/core/cast/spell.md                  | Manifest of the carried library of the languages |
+-----------------------------+----------------------------------------------+--------------------------------------------------+
| pageManifest                | language/page/cast/spell.md                  | Manifest of the carried page library             |
+-----------------------------+----------------------------------------------+--------------------------------------------------+
| tokensManifest              | language/tokens/cast/spell.md                | Manifest of the carried token library            |
+-----------------------------+----------------------------------------------+--------------------------------------------------+

## juce module

+-----------------+-----------------------+
| name            | value                 |
+=================+=======================+
| core            | juce_core             |
| dataStructures  | juce_data_structures  |
| events          | juce_events           |
| graphics        | juce_graphics         |
| guiBasics       | juce_gui_basics       |
| cryptography    | juce_cryptography     |
| audioProcessors | juce_audio_processors |
+-----------------+-----------------------+

## user module

+--------------+-----------------------+--------------------------------------------------------------------------------------------------+
| root         | name                  | description                                                                                      |
+==============+=======================+==================================================================================================+
| @user-module | jam_core              | JAM Core                                                                                         |
| @user-module | jam_events            | Clean-room MessageManager, Timer, MessageUpdater, ChangeBroadcaster, and IPC                     |
| @user-module | jam_json              | Clean-room RFC 8259 JSON parser, validator, writer, and optional jq filter                       |
| @user-module | jam_document          | Universal line break and reflow (UAX #14)                                                        |
| @user-module | jam_markdown          | Clean-room native CommonMark + GFM markdown parsing and rendering                                |
| @user-module | jam_graphics          | Graphics utilities, blur, shadows, colours, fonts, mesh                                          |
| @user-module | jam_data_structures   | ValueTree management and data model utilities — model, parameters                                |
| @user-module | jam_web               | HTML authored-subset and CSS Syntax Level 3 subset tokenizers and parsers                        |
| @user-module | jam_style             | JAM Style — colour, font, icon and metric ids                                                    |
| @user-module | jam_gui               | GUI foundation — Component, Window, widgets and style                                            |
| @user-module | jam_mermaid_diagram   | Clean-room native mermaid diagram parsing over jam::Document producing the semantic Element tree |
| @user-module | jam_markdown_graphics | Markdown and mermaid materialisation, layout and view component                                  |
| @user-module | jam_terminal          | VT read-side engine, TTY, protocol vocabulary, keyboard encoding                                 |
| @user-module | jam_tui               | Terminal user interface components, painted through the terminal graphics context                |
| @user-module | jam_profiler          | Profiler zones and samples                                                                       |
+--------------+-----------------------+--------------------------------------------------------------------------------------------------+

## program module

+-------------------------+----------------------------+
| name                    | value                      |
+=========================+============================+
| core                    | juce_core                  |
| dataStructures          | juce_data_structures       |
| events                  | juce_events                |
| graphics                | juce_graphics              |
| guiBasics               | juce_gui_basics            |
| cryptography            | juce_cryptography          |
| jamCore                 | jam_core                   |
| jamJson                 | jam_json                   |
| jamDocument             | jam_document               |
| jamMarkdown             | jam_markdown               |
| jamWeb                  | jam_web                    |
| jamMermaidDiagram       | jam_mermaid_diagram        |
| jamGraphics             | jam_graphics               |
| jamStyle                | jam_style                  |
| jamEvents               | jam_events                 |
| jamDataStructures       | jam_data_structures        |
| jamTerminal             | jam_terminal               |
| jamSyntaxTree           | jam_syntax_tree            |
| jamSubprocess           | jam_subprocess             |
| jamFuzzy                | jam_fuzzy                  |
| jamProfiler             | jam_profiler               |
| jamModelContextProtocol | jam_model_context_protocol |
+-------------------------+----------------------------+

## program user module

+--------------+----------------------------+-------------------------------------------------------------------------------------------------------+
| root         | name                       | description                                                                                           |
+==============+============================+=======================================================================================================+
| @user-module | jam_syntax_tree            | Programming-language tokenizers and parsers over jam::Document                                        |
| @user-module | jam_subprocess             | JUCE-based subprocess launcher with streaming output and byte-cap truncation                          |
| @user-module | jam_fuzzy                  | Fuzzy search (Levenshtein) and fzf-algorithm matching engine                                          |
| @user-module | jam_model_context_protocol | Model Context Protocol server over stdio: newline framing, JSON Schema 2020-12 validation, tool calls |
+--------------+----------------------------+-------------------------------------------------------------------------------------------------------+

## source glob

+---------+-----------+-------------------------------------+
| path    | extension | description                         |
+=========+===========+=====================================+
| @source | cpp       | Source .cpp files                   |
| @source | h         | Source headers, including generated |
+---------+-----------+-------------------------------------+

## macro

+------------------------------------+----------------------------------------------------------------------+---------------------------------------------------------------+
| name                               | value                                                                | description                                                   |
+====================================+======================================================================+===============================================================+
| useJuceNamespace                   | DONT_SET_USING_JUCE_NAMESPACE=1                                      | No using namespace juce in JuceHeader.h                       |
| declareProjectInfo                 | JUCE_DONT_DECLARE_PROJECTINFO=1                                      | No auto-generated ProjectInfo namespace                       |
| juceStrictRefCountedPointer        | JUCE_STRICT_REFCOUNTEDPOINTER=1                                      | Strict ReferenceCountedObjectPtr casting                      |
| juceWebBrowser                     | JUCE_WEB_BROWSER=0                                                   | WebBrowserComponent support                                   |
| juceUseCurl                        | JUCE_USE_CURL=0                                                      | libcurl for http on Linux                                     |
| win32LeanAndMean                   | `$<$<PLATFORM_ID:Windows>:WIN32_LEAN_AND_MEAN=1>`                    | Exclude rarely used Windows headers                           |
| nominmax                           | `$<$<PLATFORM_ID:Windows>:NOMINMAX=1>`                               | No Windows min/max macros                                     |
| win32Ie                            | `$<$<PLATFORM_ID:Windows>:_WIN32_IE=0x0A00>`                         | Windows IE platform version                                   |
| juceCoreIncludeNativeHeaders       | `$<$<PLATFORM_ID:Windows>:JUCE_CORE_INCLUDE_NATIVE_HEADERS=1>`       | Native platform headers in juce_core                          |
| juceGraphicsIncludeDirect2dHelpers | `$<$<PLATFORM_ID:Windows>:JUCE_GRAPHICS_INCLUDE_DIRECT2D_HELPERS=1>` | Direct2D helper visibility, from the framework patch          |
| juceCoreIncludeComSmartPtr         | `$<$<PLATFORM_ID:Windows>:JUCE_CORE_INCLUDE_COM_SMART_PTR=1>`        | Windows COM smart pointer helpers                             |
| haveFreetype                       | HAVE_FREETYPE                                                        | FreeType font backend, consumed by juce_graphics_Harfbuzz.cpp |
| haveUnistdH                        | `$<$<NOT:$<PLATFORM_ID:Windows>>:HAVE_UNISTD_H>`                     | POSIX unistd.h present, non-Windows                           |
| jamUsingProfiler                   | `$<$<BOOL:${CAST_PROFILE}>:JAM_USING_PROFILER=1>`                    | Profiler zones, profile builds only                           |
| lingUsingSchema                    | `$<$<BOOL:${CAST_SCHEMA}>:LING_USING_SCHEMA=1>`                      | Schema build runners, schema builds only                      |
+------------------------------------+----------------------------------------------------------------------+---------------------------------------------------------------+

## include

+------------+--------------+-------------------------------------------+
| name       | value        | description                               |
+============+==============+===========================================+
| userModule | @user-module | User module root, for #include resolution |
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

+----------------------+----------------------------------------------------------------------------+-----------------------------------------------------------+
| name                 | value                                                                      | description                                               |
+======================+============================================================================+===========================================================+
| tools                | Source/tools.json                                                          | MCP tool list, embedded as BinaryData                     |
| languageSpell        | language/cLang/cast/spell.md                                               | Default spell of the embedded language                    |
| languageTemplate     | language/cLang/cast/language.cast                                          | Default template of the embedded language                 |
| languageConstruction | language/cLang/cast/construction.md                                        | Default construction tables of the embedded language      |
| syntaxTree           | ../jam/cast/syntax_tree.md                                                 | Syntax tables of the embedded language                    |
| core                 | ../jam/cast/core.md                                                        | Character and token tables of the embedded language       |
| lsp                  | cast/lsp.md                                                                | LSP value tables of the embedded language                 |
| languageInterface    | ../jam/jam_syntax_tree/document/jam_LanguageInterface.h                    | Boundary header of the embedded language                  |
| languages            | `${CMAKE_CURRENT_SOURCE_DIR}/Source/languages/${CAST_PACK_platform}/*.zip` | Carried language libraries, one archive for each language |
+----------------------+----------------------------------------------------------------------------+-----------------------------------------------------------+

## library

+------+-------+-------------+
| name | value | description |
+======+=======+=============+
+------+-------+-------------+

## toolchain

+----------+---------+----------------------------------------------------------------------------+
| argument | command | flag                                                                       |
+==========+=========+============================================================================+
|          | cast    | ../jam/cast/spell.md                                                       |
+----------+---------+----------------------------------------------------------------------------+
|          | cmake   | -P languageBundle.cmake                                                    |
+----------+---------+----------------------------------------------------------------------------+
|          | cmake   | -S . -B Builds/Release -G Ninja -DCMAKE_BUILD_TYPE=Release -DCAST_SIGN=ON  |
+----------+---------+----------------------------------------------------------------------------+
|          | ninja   | -C Builds/Release                                                          |
+----------+---------+----------------------------------------------------------------------------+
|          | cmake   | -P gh.cmake                                                                |
+----------+---------+----------------------------------------------------------------------------+
| debug    | cast    | ../jam/cast/spell.md                                                       |
+----------+---------+----------------------------------------------------------------------------+
| debug    | cmake   | -DCAST_LANE=debug -P languageBundle.cmake                                  |
+----------+---------+----------------------------------------------------------------------------+
| debug    | cmake   | -S . -B Builds/Debug -G Ninja -DCMAKE_BUILD_TYPE=Debug                     |
+----------+---------+----------------------------------------------------------------------------+
| debug    | ninja   | -C Builds/Debug                                                            |
+----------+---------+----------------------------------------------------------------------------+
| no-sign  | cast    | ../jam/cast/spell.md                                                       |
+----------+---------+----------------------------------------------------------------------------+
| no-sign  | cmake   | -DCAST_LANE=no-sign -P languageBundle.cmake                                |
+----------+---------+----------------------------------------------------------------------------+
| no-sign  | cmake   | -S . -B Builds/Release -G Ninja -DCMAKE_BUILD_TYPE=Release -DCAST_SIGN=OFF |
+----------+---------+----------------------------------------------------------------------------+
| no-sign  | ninja   | -C Builds/Release                                                          |
+----------+---------+----------------------------------------------------------------------------+

## pack

+----------+------------+------------+-----------------------------------+
| name     | mac        | win        | description                       |
+==========+============+============+===================================+
| folder   | ../Release | ../Release | Archive folder                    |
| format   | pkg        | exe        | Archive format                    |
| platform | macOS      | Windows    | Platform word in the archive name |
+----------+------------+------------+-----------------------------------+

## release notes

+------+
| note |
+======+
+------+

## release

+-------------------------+--------------------------------+----------------+--------+---------------------------------------------------------------------------------------+
| name                    | mac                            | win            | stage  | description                                                                           |
+=========================+================================+================+========+=======================================================================================+
| shadow                  | -Wno-shadow                    | /wd4456        |        | Lambda captures / declarations may shadow intentionally                               |
+-------------------------+--------------------------------+----------------+--------+---------------------------------------------------------------------------------------+
| unusedParameter         | -Wno-unused-parameter          | /wd4100        |        | Debug/template code may not use all parameters                                        |
+-------------------------+--------------------------------+----------------+--------+---------------------------------------------------------------------------------------+
| floatEqual              | -Wno-float-equal               |                |        | Exact float comparisons                                                               |
+-------------------------+--------------------------------+----------------+--------+---------------------------------------------------------------------------------------+
| signConversion          | -Wno-sign-conversion           |                |        | Array indexing, safe in this context                                                  |
+-------------------------+--------------------------------+----------------+--------+---------------------------------------------------------------------------------------+
| switchEnum              | -Wno-switch-enum               |                |        | Not every enum needs every case handled                                               |
+-------------------------+--------------------------------+----------------+--------+---------------------------------------------------------------------------------------+
| floatToDoubleConversion | -Wno-implicit-float-conversion | /wd4244        |        | double/float conversions                                                              |
+-------------------------+--------------------------------+----------------+--------+---------------------------------------------------------------------------------------+
| macroRedefined          | -Wno-macro-redefined           | /wd4005        |        | Macro redefinition                                                                    |
+-------------------------+--------------------------------+----------------+--------+---------------------------------------------------------------------------------------+
| permissiveMinus         |                                | /permissive-   |        | Standards conformance matching clang — Function::Map identity-cast deduction needs it |
+-------------------------+--------------------------------+----------------+--------+---------------------------------------------------------------------------------------+
| rvalueCast              |                                | /Zc:rvalueCast |        | Off by default, not implied by /permissive- — needed for correct T deduction          |
+-------------------------+--------------------------------+----------------+--------+---------------------------------------------------------------------------------------+
| warningLevel4           |                                | /W4            |        | Warning level 4                                                                       |
+-------------------------+--------------------------------+----------------+--------+---------------------------------------------------------------------------------------+
| fullPathInPdb           |                                | /FC            |        | Full path in PDB, required for debugger source-line resolution                        |
+-------------------------+--------------------------------+----------------+--------+---------------------------------------------------------------------------------------+
| optimization            | -O3                            | /O2            |        | Full optimization                                                                     |
+-------------------------+--------------------------------+----------------+--------+---------------------------------------------------------------------------------------+
| linkTimeOptimization    | -flto=thin                     | /GL            |        | Link-time optimization codegen                                                        |
+-------------------------+--------------------------------+----------------+--------+---------------------------------------------------------------------------------------+
| linkTimeCodegen         |                                | /LTCG          | linker | MSVC whole-program link-time codegen                                                  |
+-------------------------+--------------------------------+----------------+--------+---------------------------------------------------------------------------------------+
| deadCodeStripping       | -dead_strip                    | /OPT:REF       | linker | Strip unreferenced functions and data                                                 |
+-------------------------+--------------------------------+----------------+--------+---------------------------------------------------------------------------------------+
| identicalCodeFolding    |                                | /OPT:ICF       | linker | Fold identical COMDATs                                                                |
+-------------------------+--------------------------------+----------------+--------+---------------------------------------------------------------------------------------+

## debug

+-------------------------+--------------------------------+----------------+-------+---------------------------------------------------------------------------------------+
| name                    | mac                            | win            | stage | description                                                                           |
+=========================+================================+================+=======+=======================================================================================+
| shadow                  | -Wno-shadow                    | /wd4456        |       | Lambda captures / declarations may shadow intentionally                               |
+-------------------------+--------------------------------+----------------+-------+---------------------------------------------------------------------------------------+
| unusedParameter         | -Wno-unused-parameter          | /wd4100        |       | Debug/template code may not use all parameters                                        |
+-------------------------+--------------------------------+----------------+-------+---------------------------------------------------------------------------------------+
| floatEqual              | -Wno-float-equal               |                |       | Exact float comparisons                                                               |
+-------------------------+--------------------------------+----------------+-------+---------------------------------------------------------------------------------------+
| signConversion          | -Wno-sign-conversion           |                |       | Array indexing, safe in this context                                                  |
+-------------------------+--------------------------------+----------------+-------+---------------------------------------------------------------------------------------+
| switchEnum              | -Wno-switch-enum               |                |       | Not every enum needs every case handled                                               |
+-------------------------+--------------------------------+----------------+-------+---------------------------------------------------------------------------------------+
| floatToDoubleConversion | -Wno-implicit-float-conversion | /wd4244        |       | double/float conversions                                                              |
+-------------------------+--------------------------------+----------------+-------+---------------------------------------------------------------------------------------+
| macroRedefined          | -Wno-macro-redefined           | /wd4005        |       | Macro redefinition                                                                    |
+-------------------------+--------------------------------+----------------+-------+---------------------------------------------------------------------------------------+
| permissiveMinus         |                                | /permissive-   |       | Standards conformance matching clang — Function::Map identity-cast deduction needs it |
+-------------------------+--------------------------------+----------------+-------+---------------------------------------------------------------------------------------+
| rvalueCast              |                                | /Zc:rvalueCast |       | Off by default, not implied by /permissive- — needed for correct T deduction          |
+-------------------------+--------------------------------+----------------+-------+---------------------------------------------------------------------------------------+
| warningLevel4           |                                | /W4            |       | Warning level 4                                                                       |
+-------------------------+--------------------------------+----------------+-------+---------------------------------------------------------------------------------------+
| fullPathInPdb           |                                | /FC            |       | Full path in PDB, required for debugger source-line resolution                        |
+-------------------------+--------------------------------+----------------+-------+---------------------------------------------------------------------------------------+
| optimization            | -O0                            | /Od            |       | No optimization                                                                       |
+-------------------------+--------------------------------+----------------+-------+---------------------------------------------------------------------------------------+
| debugSymbols            | -g                             |                |       | Debug symbols                                                                         |
+-------------------------+--------------------------------+----------------+-------+---------------------------------------------------------------------------------------+

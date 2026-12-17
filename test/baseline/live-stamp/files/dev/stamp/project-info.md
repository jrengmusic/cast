# Project Info

## index

+--------------------+--------------------------------------------------------------+
| alias              | symbol                                                       |
+====================+==============================================================+
| @char              | const char* const                                            |
| @juce-path         | ${CMAKE_CURRENT_SOURCE_DIR}/../../JUCE                       |
| @user-module       | ${CMAKE_CURRENT_SOURCE_DIR}/../jam                           |
| @source            | ${CMAKE_CURRENT_SOURCE_DIR}/Source                           |
| @generated         | ${CMAKE_CURRENT_SOURCE_DIR}/Source/generated                 |
| @display-book      | ${CMAKE_CURRENT_SOURCE_DIR}/Source/fonts/DisplayBook.ttf     |
| @display-bold      | ${CMAKE_CURRENT_SOURCE_DIR}/Source/fonts/DisplayBold.ttf     |
| @display-mono-book | ${CMAKE_CURRENT_SOURCE_DIR}/Source/fonts/DisplayMonoBook.ttf |
+--------------------+--------------------------------------------------------------+

## project info

```
@brief Project metadata — the ProjectInfo namespace, generated.

Every field is a complete literal; nothing downstream derives, concatenates, or restates a value.
```

+------------------+-------+--------------------------------------------------+-----------+--------------------------------------------------+
| name             | type  | value                                            | format    | description                                      |
+==================+=======+==================================================+===========+==================================================+
| projectName      | @char | stamp                                            | toLiteral | Product name.                                    |
| companyName      | @char | JRENG                                            | toLiteral | Company name.                                    |
| legalCompanyName | @char | Jubilant Research of Eclectic Novelty Generation | toLiteral | Full legal company name.                         |
| versionString    | @char | 0.1.0                                            | toLiteral | Product version string.                          |
| versionNumber    | int   | 0x100                                            |           | Product version, JUCE hex encoding.              |
| productWebsite   | @char | `https://jrengmusic.com`                         |           | Product website URL.                             |
| companyEmail     | @char | info@jrengmusic.com                              | toLiteral | Company contact email.                           |
| presetExtension  | @char | stamp                                            | toLiteral | Preset file extension, without the leading dot.  |
| presetDefault    | @char | INIT                                             | toLiteral | Default init preset name, without the extension. |
+------------------+-------+--------------------------------------------------+-----------+--------------------------------------------------+

## page

```
@brief Page sizes — the CSS size keywords a4 and letter, in points.

Each row is a CSS size keyword. The key indexes the width and height lookups.
```

+--------+-----+---------+--------+-------------+
| name   | key | width   | height | description |
+========+=====+=========+========+=============+
| a4     | 0   | 595.276 | 841.89 | ISO A4      |
| letter | 1   | 612     | 792    | US Letter   |
+--------+-----+---------+--------+-------------+

## page type

```
@brief Page types — the CSS named page types that stamp assigns.

Each row is a page type that selects a named page rule. The key is the enum value and the value is the CSS name.
```

+-----------+-----+--------------+-------------------------+
| name      | key | value        | description             |
+===========+=====+==============+=========================+
| cover     | 0   | `cover`      | Cover page              |
| toc       | 1   | `toc`        | Table-of-contents pages |
| index     | 2   | `index`      | Index pages             |
| backCover | 3   | `back-cover` | Back cover page         |
+-----------+-----+--------------+-------------------------+

## margin box

```
@brief Margin boxes — the alignment and the edge of each page-margin box.

Each row is a page-margin box keyed by its map::MarginBoxType value. The justification is the horizontal alignment of css-page-3 Table 2 with the vertical alignment in the middle. The bottom column is true for a box in the bottom margin.
```

+--------------+-----+-----------------------------------+--------+---------------------------------+
| name         | key | justification                     | bottom | description                     |
+==============+=====+===================================+========+=================================+
| topLeft      | 0   | juce::Justification::centredLeft  | false  | Top left box, left aligned      |
| topCenter    | 1   | juce::Justification::centred      | false  | Top centre box, centred         |
| topRight     | 2   | juce::Justification::centredRight | false  | Top right box, right aligned    |
| bottomLeft   | 3   | juce::Justification::centredLeft  | true   | Bottom left box, left aligned   |
| bottomCenter | 4   | juce::Justification::centred      | true   | Bottom centre box, centred      |
| bottomRight  | 5   | juce::Justification::centredRight | true   | Bottom right box, right aligned |
+--------------+-----+-----------------------------------+--------+---------------------------------+

## files

```
@brief Resource file names — the files namespace, generated.

Every field is the literal file name of an embedded resource.
```

+----------------+-------+----------+-----------+-----------------------------------------+
| name           | type  | value    | format    | description                             |
+================+=======+==========+===========+=========================================+
| help           | @char | HELP.md  | toLiteral | Help document                           |
| pageStyleSheet | @char | page.css | toLiteral | Page stylesheet, the user-agent default |
+----------------+-------+----------+-----------+-----------------------------------------+

## cmake

+-----------------------------+----------------------------------------------+-------------------------------------------+
| key                         | value                                        | description                               |
+=============================+==============================================+===========================================+
| description                 | Simply Turns Any Markdown into PDF           | Project description, single line          |
+-----------------------------+----------------------------------------------+-------------------------------------------+
| banner                      | STAMP                                        | Banner artwork, printed at configure time |
+-----------------------------+----------------------------------------------+-------------------------------------------+
| minimumVersion              | 3.25                                         | CMake minimum version                     |
+-----------------------------+----------------------------------------------+-------------------------------------------+
| juceTargetFunction          | juce_add_console_app                         | JUCE target-creation function             |
+-----------------------------+----------------------------------------------+-------------------------------------------+
| juceVersion                 | 8.0.17                                       | Required JUCE version, exact              |
+-----------------------------+----------------------------------------------+-------------------------------------------+
| cxxStandard                 | 17                                           | C++ language standard                     |
+-----------------------------+----------------------------------------------+-------------------------------------------+
| deploymentTarget            | `11.0`                                       | Minimum macOS deployment target           |
+-----------------------------+----------------------------------------------+-------------------------------------------+
| msvcRuntime                 | `MultiThreaded$<$<CONFIG:Debug>:Debug>`      | MSVC runtime library selection            |
+-----------------------------+----------------------------------------------+-------------------------------------------+
| jucePath                    | @juce-path                                   | JUCE root                                 |
+-----------------------------+----------------------------------------------+-------------------------------------------+
| userModulePath              | @user-module                                 | User module root                          |
+-----------------------------+----------------------------------------------+-------------------------------------------+
| installDirectory            | $ENV{HOME}/.local/bin                        | Installed binary directory                |
+-----------------------------+----------------------------------------------+-------------------------------------------+
| bundleIdentifier            | com.jrengmusic.stamp                         | JUCE BUNDLE_ID                            |
+-----------------------------+----------------------------------------------+-------------------------------------------+
| targetName                  | stamp                                        | CMake target name                         |
+-----------------------------+----------------------------------------------+-------------------------------------------+
| companyCopyright            | © 2026 JRENG                                 | JUCE COMPANY_COPYRIGHT                    |
+-----------------------------+----------------------------------------------+-------------------------------------------+
| productName                 | stamp                                        | JUCE PRODUCT_NAME                         |
+-----------------------------+----------------------------------------------+-------------------------------------------+
| buildVersion                | 0.1.0                                        | JUCE BUILD_VERSION                        |
+-----------------------------+----------------------------------------------+-------------------------------------------+
| documentExtensions          | stamp                                        | JUCE DOCUMENT_EXTENSIONS                  |
+-----------------------------+----------------------------------------------+-------------------------------------------+
| binaryDataNamespace         | BinaryData                                   | juce_add_binary_data NAMESPACE            |
+-----------------------------+----------------------------------------------+-------------------------------------------+
| needsCurl                   | OFF                                          | JUCE NEEDS_CURL                           |
+-----------------------------+----------------------------------------------+-------------------------------------------+
| needsWebBrowser             | OFF                                          | JUCE NEEDS_WEB_BROWSER                    |
+-----------------------------+----------------------------------------------+-------------------------------------------+
| needsWebview2               | OFF                                          | JUCE NEEDS_WEBVIEW2                       |
+-----------------------------+----------------------------------------------+-------------------------------------------+
| needsStoreKit               | OFF                                          | JUCE NEEDS_STORE_KIT                      |
+-----------------------------+----------------------------------------------+-------------------------------------------+
| interproceduralOptimization | ON                                           | CMAKE_INTERPROCEDURAL_OPTIMIZATION        |
+-----------------------------+----------------------------------------------+-------------------------------------------+
| repository                  | jrengmusic/stamp                             | GitHub repository of the release          |
+-----------------------------+----------------------------------------------+-------------------------------------------+
| installerResourceDirectory  | ${CMAKE_SOURCE_DIR}/cast/installer/resources | Installer artwork directory               |
+-----------------------------+----------------------------------------------+-------------------------------------------+
| installDirectoryWindows     | $PROFILE\\.local\\bin                        | Windows installer default directory       |
+-----------------------------+----------------------------------------------+-------------------------------------------+

## architecture

+--------+
| value  |
+========+
| x86_64 |
| arm64  |
+--------+

## juce module

+-----------+-----------------+
| name      | value           |
+===========+=================+
| core      | juce_core       |
| guiBasics | juce_gui_basics |
| guiExtra  | juce_gui_extra  |
+-----------+-----------------+

## user module

+--------------+-----------------------+--------------------------------------------------------------------------------------------------+
| root         | name                  | description                                                                                      |
+==============+=======================+==================================================================================================+
| @user-module | jam_core              | JAM Core                                                                                         |
| @user-module | jam_events            | Clean-room MessageManager, Timer, MessageUpdater, ChangeBroadcaster, and IPC                     |
| @user-module | jam_graphics          | Graphics utilities, blur, shadows, colours, fonts, mesh                                          |
| @user-module | jam_pdf               | Clean-room PDF document model, writer and graphics context                                       |
| @user-module | jam_data_structures   | ValueTree management and data model utilities — model, parameters                                |
| @user-module | jam_animation         | Foundation animation classes (AnimationBase, AnimationScrollingText)                             |
| @user-module | jam_web               | HTML authored-subset and CSS Syntax Level 3 subset tokenizers and parsers                        |
| @user-module | jam_style             | JAM Style — colour, font, icon and metric ids                                                    |
| @user-module | jam_gui               | GUI foundation — Component, Window, widgets and style                                            |
| @user-module | jam_document          | Universal line break and reflow (UAX #14)                                                        |
| @user-module | jam_markdown          | Clean-room native CommonMark + GFM markdown parsing and rendering                                |
| @user-module | jam_mermaid_diagram   | Clean-room native mermaid diagram parsing over jam::Document producing the semantic Element tree |
| @user-module | jam_markdown_graphics | Markdown and mermaid materialisation, layout and view component                                  |
| @user-module | jam_terminal          | VT read-side engine, TTY, protocol vocabulary, keyboard encoding                                 |
+--------------+-----------------------+--------------------------------------------------------------------------------------------------+

## source glob

+---------+-----------+-------------------------------------+
| path    | extension | description                         |
+=========+===========+=====================================+
| @source | cpp       | Source .cpp files                   |
| @source | h         | Source headers, including generated |
+---------+-----------+-------------------------------------+

## define

+------------------------------------+----------------------------------------------------------------------+---------------------------------------------------------------+
| name                               | value                                                                | description                                                   |
+====================================+======================================================================+===============================================================+
| useJuceNamespace                   | DONT_SET_USING_JUCE_NAMESPACE=1                                      | No using namespace juce in JuceHeader.h                       |
| declareProjectInfo                 | JUCE_DONT_DECLARE_PROJECTINFO=1                                      | No auto-generated ProjectInfo namespace                       |
| juceStrictRefCountedPointer        | JUCE_STRICT_REFCOUNTEDPOINTER=1                                      | Strict ReferenceCountedObjectPtr casting                      |
| juceWebBrowser                     | JUCE_WEB_BROWSER=0                                                   | WebBrowserComponent support                                   |
| juceUseCurl                        | JUCE_USE_CURL=0                                                      | libcurl for http on Linux                                     |
| debug                              | `$<$<CONFIG:Debug>:DEBUG=1>`                                         | Debug configuration                                           |
| ndebug                             | `$<$<CONFIG:Release>:NDEBUG=1>`                                      | Release configuration                                         |
| win32LeanAndMean                   | `$<$<PLATFORM_ID:Windows>:WIN32_LEAN_AND_MEAN=1>`                    | Exclude rarely used Windows headers                           |
| nominmax                           | `$<$<PLATFORM_ID:Windows>:NOMINMAX=1>`                               | No Windows min/max macros                                     |
| win32Ie                            | `$<$<PLATFORM_ID:Windows>:_WIN32_IE=0x0A00>`                         | Windows IE platform version                                   |
| juceCoreIncludeNativeHeaders       | `$<$<PLATFORM_ID:Windows>:JUCE_CORE_INCLUDE_NATIVE_HEADERS=1>`       | Native platform headers in juce_core                          |
| juceGraphicsIncludeDirect2dHelpers | `$<$<PLATFORM_ID:Windows>:JUCE_GRAPHICS_INCLUDE_DIRECT2D_HELPERS=1>` | Direct2D helper visibility, from the framework patch          |
| juceCoreIncludeComSmartPtr         | `$<$<PLATFORM_ID:Windows>:JUCE_CORE_INCLUDE_COM_SMART_PTR=1>`        | Windows COM smart pointer helpers                             |
| haveFreetype                       | HAVE_FREETYPE                                                        | FreeType font backend, consumed by juce_graphics_Harfbuzz.cpp |
| haveUnistdH                        | `$<$<NOT:$<PLATFORM_ID:Windows>>:HAVE_UNISTD_H>`                     | POSIX unistd.h present, non-Windows                           |
+------------------------------------+----------------------------------------------------------------------+---------------------------------------------------------------+

## include

+------------+--------------+-------------------------------------------+
| name       | value        | description                               |
+============+==============+===========================================+
| userModule | @user-module | User module root, for #include resolution |
| generated  | @generated   | Generated headers                         |
+------------+--------------+-------------------------------------------+

## binary

+-----------------+--------------------+--------------------------------------------+
| name            | value              | description                                |
+=================+====================+============================================+
| help            | Source/HELP.md     | Help document source                       |
| pageStyleSheet  | Source/page.css    | Page stylesheet, embedded as BinaryData    |
| styleSheet      | Source/style.css   | Stylesheet, embedded as BinaryData         |
| displayBook     | @display-book      | Markdown body font, embedded as BinaryData |
| displayBold     | @display-bold      | Markdown bold font, embedded as BinaryData |
| displayMonoBook | @display-mono-book | Markdown mono font, embedded as BinaryData |
+-----------------+--------------------+--------------------------------------------+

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

+----------+------------+------------+-----------------------------------+
| name     | mac        | win        | description                       |
+==========+============+============+===================================+
| folder   | ../Release | ../Release | Archive folder                    |
| format   | pkg        | exe        | Archive format                    |
| platform | macOS      | Windows    | Platform word in the archive name |
+----------+------------+------------+-----------------------------------+

## release notes

+-----------------------------------------------------------------------------------------------------------------+
| note                                                                                                            |
+=================================================================================================================+
| Release lane: a signed macOS pkg and Windows x64 and arm64 installers, uploaded to the GitHub release.          |
| stamp input.md output.pdf turns markdown into PDF with real text, fixed A4 or Letter pages, and embedded fonts. |
| Signing data lives in cast/signing.md, and entitlements.plist is generated from it.                             |
+-----------------------------------------------------------------------------------------------------------------+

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
| debugSymbols            | -g                             | /Zi            |       | Debug symbols                                                                         |
+-------------------------+--------------------------------+----------------+-------+---------------------------------------------------------------------------------------+

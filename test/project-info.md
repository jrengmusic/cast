# Project Info

## index

| alias        | symbol                                |
| ------------ | ------------------------------------- |
| @char        | const char* const                     |
| @module-path | ${CMAKE_CURRENT_SOURCE_DIR}/../../jam |
| @source      | ${CMAKE_CURRENT_SOURCE_DIR}/Source    |

## project info

```
@brief Project metadata for the zero-JUCE cast test harness.
```

| name          | type  | value     | format    | description                |
| ------------- | ----- | --------- | --------- | -------------------------- |
| projectName   | @char | cast_test | toLiteral | Test harness product name. |
| versionString | @char | 0.0.1     | toLiteral | Product version string.    |

## cmake

| key                | value                                   | description                     |
| ------------------ | --------------------------------------- | ------------------------------- |
| projectDescription | cast conformance test harness           | Project description             |
| targetName         | cast_test                               | CMake target name               |
| productName        | cast_test                               | Executable output name          |
| minimumVersion     | 3.25                                    | CMake minimum version           |
| cxxStandard        | 17                                      | C++ language standard           |
| deploymentTarget   | 11.0                                    | Minimum macOS deployment target |
| architecture       | ${CAST_HOST_PROCESSOR}                  | macOS architectures             |
| msvcRuntime        | `MultiThreaded$<$<CONFIG:Debug>:Debug>` | MSVC runtime library            |
| modulePath         | @module-path                            | User module root                |

## modules

| root         | name         | dependencies                  | description                                                               |
| ------------ | ------------ | ----------------------------- | ------------------------------------------------------------------------- |
| @module-path | jam_core     | Threads::Threads              | JAM Core                                                                  |
| @module-path | jam_document | jam_core                      | Universal line break and reflow (UAX #14)                                 |
| @module-path | jam_web      | jam_core                      | HTML authored-subset and CSS Syntax Level 3 subset tokenizers and parsers |
| @module-path | jam_markdown | jam_core jam_document jam_web | Clean-room native CommonMark + GFM markdown parsing and rendering         |

## source glob

| path    | extension |
| ------- | --------- |
| @source | cpp       |
| @source | h         |

## toolchain

| argument | command | flag                                              |
| -------- | ------- | ------------------------------------------------- |
| debug    | cast    | ../../jam/cast/spell.md                           |
| debug    | cmake   | -B Builds/Debug -G Ninja -DCMAKE_BUILD_TYPE=Debug |
| debug    | cmake   | --build Builds/Debug                              |

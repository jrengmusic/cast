# Project Info

## index

| alias             | symbol                                   |
| ----------------- | ---------------------------------------- |
| @char             | const char* const                        |
| @user-module      | ${CMAKE_CURRENT_SOURCE_DIR}/../../../jam |
| @source           | ${CMAKE_CURRENT_SOURCE_DIR}/Source       |
| @productName      | END                                      |
| @versionString    | 0.0.1                                    |
| @companyName      | JRENG                                    |
| @companyCopyright | (c) 2025 JRENG. All rights reserved.     |

## project info

```
@brief Project metadata for the cast bundle canary application.
```

| name             | type  | value             | format    | description               |
| ---------------- | ----- | ----------------- | --------- | ------------------------- |
| projectName      | @char | @productName      | toLiteral | Product name.             |
| versionString    | @char | @versionString    | toLiteral | Product version string.   |
| companyName      | @char | @companyName      | toLiteral | Company name.             |
| companyCopyright | @char | @companyCopyright | toLiteral | Company copyright notice. |

## cmake

| key                | value                                    | description                     |
| ------------------ | ---------------------------------------- | ------------------------------- |
| projectDescription | cast bundle canary application           | Project description             |
| targetName         | bundle_canary                            | CMake target name               |
| productName        | @productName                             | Executable output name          |
| minimumVersion     | 3.25                                     | CMake minimum version           |
| cxxStandard        | 17                                       | C++ language standard           |
| deploymentTarget   | 11.0                                     | Minimum macOS deployment target |
| architecture       | ${CAST_HOST_PROCESSOR}                   | macOS architectures             |
| msvcRuntime        | `MultiThreaded$<$<CONFIG:Debug>:Debug>`  | MSVC runtime library            |
| userModulePath     | @user-module                             | User module root                |
| fileVersion        | 0,0,1,0                                  | Windows resource file version   |
| winIconFile        | icon.ico                                 | Windows icon filename           |
| plistFile          | ${CMAKE_CURRENT_SOURCE_DIR}/Info.plist   | macOS Info.plist path           |
| resourceFile       | ${CMAKE_CURRENT_SOURCE_DIR}/resources.rc | Windows version resource path   |

## property list

| key                        | type   | value             | description            |
| -------------------------- | ------ | ----------------- | ---------------------- |
| CFBundleExecutable         | string | @productName      | Executable name        |
| CFBundleIconFile           | string | AppIcon.icns      | Application icon file  |
| CFBundleIdentifier         | string | com.JRENG.END     | Bundle identifier      |
| CFBundleName               | string | @productName      | Bundle name            |
| CFBundleDisplayName        | string | @productName      | Bundle display name    |
| CFBundlePackageType        | string | APPL              | Bundle package type    |
| CFBundleSignature          | string | ????              | Bundle signature       |
| CFBundleShortVersionString | string | @versionString    | Short version string   |
| CFBundleVersion            | string | @versionString    | Build version string   |
| NSHumanReadableCopyright   | string | @companyCopyright | Copyright notice       |
| NSHighResolutionCapable    | bool   | true              | Retina display support |

## document extensions

| extension |
| --------- |
| end       |

## document type

| key                      | value   |
| ------------------------ | ------- |
| CFBundleTypeName         | end     |
| CFBundleTypeRole         | Editor  |
| CFBundleTypeIconFile     | Icon    |
| NSPersistentStoreTypeKey | XML     |
| LSHandlerRank            | Default |

## version resource

| key             | value             | description      |
| --------------- | ----------------- | ---------------- |
| CompanyName     | @companyName      | Company name     |
| LegalCopyright  | @companyCopyright | Copyright notice |
| FileDescription | @productName      | File description |
| FileVersion     | @versionString    | File version     |
| ProductName     | @productName      | Product name     |
| ProductVersion  | @versionString    | Product version  |

## icons

| value                                |
| ------------------------------------ |
| ${CMAKE_CURRENT_SOURCE_DIR}/icon.png |

## modules

| root         | name       | dependencies     | description |
| ------------ | ---------- | ---------------- | ----------- |
| @user-module | jam_core   | Threads::Threads | JAM Core    |
| @user-module | jam_events | jam_core         | JAM Events  |

## source glob

| path    | extension |
| ------- | --------- |
| @source | cpp       |
| @source | h         |

## toolchain

| argument | command | flag                                              |
| -------- | ------- | ------------------------------------------------- |
| debug    | cast    | ../../../jam/cast/spell.md                        |
| debug    | cmake   | -B Builds/Debug -G Ninja -DCMAKE_BUILD_TYPE=Debug |
| debug    | cmake   | --build Builds/Debug                              |

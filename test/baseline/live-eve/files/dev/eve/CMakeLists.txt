#[[*****************************************************************************
                        Codegen Annotated Source of Truth
————————————————————————————————————————————————————————————————————————————————

            ░░████████████░░████████████░░████████████░░████████████
            ░░████  ░░████░░████  ░░████░░████  ░░████    ░░████
            ░░████        ░░████  ░░████░░████            ░░████
            ░░████        ░░████████████░░████████████    ░░████
            ░░████        ░░████  ░░████        ░░████    ░░████
            ░░████  ░░████░░████  ░░████░░████  ░░████    ░░████
            ░░████████████░░████  ░░████░░████████████    ░░████

————————————————————————————————————————————————————————————————————————————————
                         FOR YOUR EYES ONLY, DO NOT EDIT
******************************************************************************]]

# ==============================================================================
# TOOLCHAIN — language standard, platform targets, compile database
# ==============================================================================

cmake_minimum_required(VERSION 4.2.0)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON CACHE INTERNAL "")

cmake_host_system_information(RESULT CAST_TOTAL_MEMORY QUERY TOTAL_PHYSICAL_MEMORY)
cmake_host_system_information(RESULT CAST_LOGICAL_CORES QUERY NUMBER_OF_LOGICAL_CORES)
math(EXPR CAST_COMPILE_JOBS "${CAST_TOTAL_MEMORY} / 1280")

if(CAST_COMPILE_JOBS GREATER CAST_LOGICAL_CORES)
    set(CAST_COMPILE_JOBS ${CAST_LOGICAL_CORES})
endif()

set_property(GLOBAL PROPERTY JOB_POOLS compile=${CAST_COMPILE_JOBS})
set(CMAKE_JOB_POOL_COMPILE compile)
set(CMAKE_JOB_POOL_PRECOMPILE_HEADER compile)

option(CAST_SIGN "Run the codesign/wraptool POST_BUILD chain on a Release build" ON)
set(CAST_SIGNING_PROFILE jreng CACHE STRING "Signing profile")
set_property(CACHE CAST_SIGNING_PROFILE PROPERTY STRINGS jreng)
get_property(CAST_SIGNING_PROFILES CACHE CAST_SIGNING_PROFILE PROPERTY STRINGS)
if(NOT CAST_SIGNING_PROFILE IN_LIST CAST_SIGNING_PROFILES)
    message(FATAL_ERROR "CAST: signing profile ${CAST_SIGNING_PROFILE} not in ${CAST_SIGNING_PROFILES}")
endif()
set(CMAKE_OSX_DEPLOYMENT_TARGET "11.0" CACHE STRING "macOS deployment target")

if(APPLE)
    set(CMAKE_OSX_ARCHITECTURES "x86_64;arm64" CACHE STRING "macOS architectures")
elseif(WIN32)
    set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>")
    set(CMAKE_MSVC_DEBUG_INFORMATION_FORMAT "$<$<CONFIG:Debug,RelWithDebInfo>:Embedded>")
    set(CMAKE_RC_FLAGS "/C65001")
    set(CMAKE_NINJA_CMCLDEPS_RC OFF)
endif()

# ==============================================================================
# PROJECT
# ==============================================================================

project(EVE
    VERSION "0.0.1"
    LANGUAGES C CXX
    DESCRIPTION "EVE Audio Plugin"
)

find_program(CAST_CCACHE ccache NO_CACHE REQUIRED)
get_property(CAST_LANGUAGES GLOBAL PROPERTY ENABLED_LANGUAGES)

foreach(CAST_LANGUAGE ${CAST_LANGUAGES})
    set(CMAKE_${CAST_LANGUAGE}_COMPILER_LAUNCHER "${CAST_CCACHE}")
endforeach()

set(CAST_FORMATS Standalone VST VST3 AU)
set(CAST_INSTALLER_FORMATS VST VST3 AU)

set(CAST_PLUGIN_FORMAT "" CACHE STRING "Plugin format")

if(CAST_PLUGIN_FORMAT)
    if(NOT CAST_PLUGIN_FORMAT IN_LIST CAST_FORMATS)
        message(FATAL_ERROR "CAST: plugin format ${CAST_PLUGIN_FORMAT} not in ${CAST_FORMATS}")
    endif()

    set(CAST_FORMATS ${CAST_PLUGIN_FORMAT})
    list(FILTER CAST_INSTALLER_FORMATS INCLUDE REGEX "^${CAST_PLUGIN_FORMAT}$")
endif()

message(STATUS "CAST: configuring ${PROJECT_NAME} ${PROJECT_VERSION}")

# ==============================================================================
# WARNINGS AND OPTIMIZATION — per-platform, per-configuration flag sets
# ==============================================================================

set(CMAKE_C_FLAGS_RELEASE "")
set(CMAKE_CXX_FLAGS_RELEASE "")
set(CMAKE_C_FLAGS_DEBUG "")
set(CMAKE_CXX_FLAGS_DEBUG "")

if(APPLE)
    set(CAST_COMPILE_FLAGS
-Wno-shadow;-Wno-unused-parameter;-Wno-float-equal;-Wno-sign-conversion;-Wno-switch-enum;-Wno-implicit-float-conversion;-Wno-macro-redefined;-Wno-nullability-completeness;-Wno-nullability-extension;-fno-strict-aliasing
    )
    set(CAST_RELEASE_COMPILE_FLAGS
-O3
    )
    set(CAST_RELEASE_LINK_FLAGS
-dead_strip
    )
    set(CAST_DEBUG_COMPILE_FLAGS
-O0;-g
    )
elseif(WIN32)
    set(CAST_COMPILE_FLAGS
-Wno-shadow;-Wno-unused-parameter;-Wno-float-equal;-Wno-sign-conversion;-Wno-switch-enum;-Wno-implicit-float-conversion;/wd4005;/wd4804
    )
    set(CAST_RELEASE_COMPILE_FLAGS
/clang:-O3
    )
    set(CAST_RELEASE_LINK_FLAGS
/OPT:REF;/OPT:ICF
    )
    set(CAST_DEBUG_COMPILE_FLAGS
    )
endif()

# ==============================================================================
# PATHS — sibling frameworks and SDKs, resolved once
# ==============================================================================

set(CAST_JUCE_PATH "${CMAKE_CURRENT_SOURCE_DIR}/../../JUCE")
set(CAST_USER_MODULE_PATH "${CMAKE_CURRENT_SOURCE_DIR}/../jam")
set(CAST_VULKAN_PATH "${CMAKE_CURRENT_SOURCE_DIR}/../../Vulkan")

# ==============================================================================
# JUCE — patched working copy, exact version gate
# ==============================================================================

set(CAST_JUCE_VERSION 8.0.17)

include("${CAST_USER_MODULE_PATH}/generated/jam_Banner.cmake")

find_package(Git REQUIRED)

set(CAST_JUCE_PATCHES
"${CAST_USER_MODULE_PATH}/patch/juce-image-subsection-hook.patch"       # Modifies `modules/juce_graphics/images/juce_Image.h` and `modules/juce_graphics/images/juce_Image.cpp` to add virtual `getSourcePixelData()`, `getSubsection()`, `addListener()`, and `removeListener()` methods on ImagePixelData and override `getSubsection()` and `getSourcePixelData()` on the subsection pixel-data subclass.
"${CAST_USER_MODULE_PATH}/patch/juce-adhoc-sign-hook.patch"             # Modifies `extras/Build/CMake/JUCEUtils.cmake` to remove the `_juce_adhoc_sign(${target_name`}) call after setting VST3 copy properties.
"${CAST_USER_MODULE_PATH}/patch/juce-plugin-transparency-hook.patch"    # Modifies `modules/juce_audio_plugin_client/juce_audio_plugin_client_VST3.cpp`, `modules/juce_audio_plugin_client/juce_audio_plugin_client_VST2.cpp`, `modules/juce_audio_processors/format_types/juce_VSTPluginFormat.cpp`, `modules/juce_audio_processors/format_types/juce_VST3PluginFormat.cpp`, `modules/juce_audio_processors/format_types/juce_AudioUnitPluginFormat.mm`, `modules/juce_audio_processors/utilities/juce_NSViewComponentWithParent.h`, and `modules/juce_gui_basics/native/juce_Windowing_windows.cpp` to disable forced opacity and solid background fills in plugin wrappers and hosted plugin views (including conditional non-opacity when `isEND()` is true), return NO from NSViewComponentWithParent isOpaque, and restrict Windows per-pixel transparency parent-bounds adjustment to top-level windows with parentToAddTo == nullptr.
"${CAST_USER_MODULE_PATH}/patch/juce-plugin-host-type-hook.patch"       # Modifies `modules/juce_audio_processors/utilities/juce_PluginHostType.h` and `modules/juce_audio_processors/utilities/juce_PluginHostType.cpp` to add the END host enum value, `isEND()` predicate, END description string, and hostFilename.startsWith ("END") detection on macOS, Windows, Linux, and BSD.
"${CAST_USER_MODULE_PATH}/patch/juce-plugin-window-focus-hook.patch"    # Modifies `modules/juce_audio_processors/format_types/juce_VSTPluginFormat.cpp`, `modules/juce_audio_processors/format_types/juce_AudioUnitPluginFormat.mm`, `modules/juce_gui_basics/native/juce_Windowing_windows.cpp`, `modules/juce_gui_basics/windows/juce_ComponentPeer.h`, `modules/juce_gui_basics/windows/juce_ComponentPeer.cpp`, and `modules/juce_gui_basics/components/juce_Component.cpp` to enable keyboard focus and forward focusGained to hosted VST and AU native views on macOS, Windows, and Linux/BSD, treat Windows child HWNDs as focused in `HWNDComponentPeer::isFocused` and suppress `handleFocusLoss()` when focus moves to a child HWND, and add `ComponentPeer::setLastFocusedSubcomponent` called before `peer->grabFocus()`.
"${CAST_USER_MODULE_PATH}/patch/juce-plugin-editor-once-hook.patch"     # Modifies `modules/juce_audio_plugin_client/juce_audio_plugin_client_VST2.cpp` to remove the deleteEditor (true) call immediately before `createEditorComp()`.
"${CAST_USER_MODULE_PATH}/patch/juce-plugin-window-size-hook.patch"     # Modifies `modules/juce_audio_processors/format_types/juce_VSTPluginFormat.cpp` on Windows to query `Vst2::effEditGetRect` and resize the embedded plugin HWND with SetWindowPos under ScopedThreadDPIAwarenessSetter.
"${CAST_USER_MODULE_PATH}/patch/juce-value-tree-synchroniser-hook.patch"# Modifies `modules/juce_data_structures/values/juce_ValueTree.h`, `modules/juce_data_structures/values/juce_ValueTree.cpp`, `modules/juce_data_structures/values/juce_ValueTreeSynchroniser.h`, and `modules/juce_data_structures/values/juce_ValueTreeSynchroniser.cpp` to add removePropertyExcludingListener, addChildExcludingListener, removeChildExcludingListener, and moveChildExcludingListener on ValueTree, plus a member `ValueTreeSynchroniser::applyChange` overload that excludes this from listener notifications while applying encoded changes.
"${CAST_USER_MODULE_PATH}/patch/juce-posix-file-hook.patch"             # Modifies `modules/juce_core/juce_core.h`, `modules/juce_core/native/juce_Files_mac.mm`, `modules/juce_core/native/juce_Network_mac.mm`, `modules/juce_core/native/juce_SharedCode_posix.h`, `modules/juce_core/native/juce_Strings_mac.mm`, `modules/juce_core/native/juce_SystemStats_mac.mm`, and `modules/juce_core/native/juce_Threads_mac.mm` to add `JUCE_USE_FOUNDATION` (providing POSIX and BSD fallbacks using copyfile, `HOME/getpwuid_r`, lstat/readlink, opendir/readdir/fnmatch, sysctlbyname, sysconf, and no-op stubs when 0) and `JUCE_USE_RESILIENT_MAPPING` (mapping read-only MemoryMappedFile on macOS with `MAP_PRIVATE` and `MAP_RESILIENT_MEDIA`).
"${CAST_USER_MODULE_PATH}/patch/juce-sha256-hook.patch"                 # Modifies `modules/juce_cryptography/hashing/juce_SHA256.cpp` to add an ARM NEON SHA-2 hardware-accelerated processFullBlock path guarded by `__ARM_FEATURE_SHA2`, move the round constants to a static constexpr member, and process raw memory buffers directly in 64-byte blocks inside `SHA256::process` instead of using MemoryInputStream.
"${CAST_USER_MODULE_PATH}/patch/juce-posix-event-hook.patch"            # Modifies `modules/juce_core/memory/juce_Memory.h`, `modules/juce_core/native/juce_SharedCode_posix.h`, `modules/juce_events/juce_events.h`, `modules/juce_events/juce_events.cpp`, `modules/juce_events/messages/juce_ApplicationBase.cpp`, `modules/juce_events/messages/juce_MessageManager.cpp`, and `modules/juce_events/native/juce_ScopedLowPowerModeDisabler.cpp` to add the `JUCE_USE_APPKIT` config macro so macOS programs built with `JUCE_USE_FOUNDATION=0` and without `juce_gui_basics` run the Linux/POSIX event loop, use `pthread_setname_np`, disable `JUCE_AUTORELEASEPOOL` and `JUCE_HANDLE_MULTIPLE_INSTANCES`, and omit AppKit and IOKit imports.
"${CAST_USER_MODULE_PATH}/patch/juce-child-process-hook.patch"          # Modifies `modules/juce_events/interprocess/juce_ChildProcessManager.h` and `modules/juce_events/interprocess/juce_ChildProcessManager.cpp` to replace `JUCE_DECLARE_SINGLETON_SINGLETHREADED_MINIMAL_INLINE` with `JUCE_DECLARE_SINGLETON_SINGLETHREADED_MINIMAL` and add `JUCE_IMPLEMENT_SINGLETON` (ChildProcessManager) in the source file.
)

if(WIN32)
    set(CAST_JUCE_CACHE_DIR "$ENV{LOCALAPPDATA}/cast/juce")
else()
    set(CAST_JUCE_CACHE_DIR "$ENV{HOME}/.cache/cast/juce")
endif()

set(CAST_JUCE_PATCH_SET_CONCAT "${CAST_JUCE_VERSION}")
foreach(CAST_JUCE_PATCH ${CAST_JUCE_PATCHES})
    file(READ "${CAST_JUCE_PATCH}" CAST_JUCE_PATCH_CONTENT)
    string(APPEND CAST_JUCE_PATCH_SET_CONCAT "${CAST_JUCE_PATCH_CONTENT}")
endforeach()

set(CAST_JUCE_PATCH_SET_CONCAT_FILE "${CMAKE_BINARY_DIR}/cast_juce_patch_set_concat.tmp")
file(WRITE "${CAST_JUCE_PATCH_SET_CONCAT_FILE}" "${CAST_JUCE_PATCH_SET_CONCAT}")
file(SHA256 "${CAST_JUCE_PATCH_SET_CONCAT_FILE}" CAST_JUCE_PATCH_SET_HASH)
file(REMOVE "${CAST_JUCE_PATCH_SET_CONCAT_FILE}")

set(CAST_PATCHED_JUCE_PATH "${CAST_JUCE_CACHE_DIR}/${CAST_JUCE_PATCH_SET_HASH}")
set(CAST_JUCE_PATCH_STAMP_FILE "${CAST_PATCHED_JUCE_PATH}/.patch-stamp")

if(NOT EXISTS "${CAST_JUCE_PATCH_STAMP_FILE}")
    message(STATUS "CAST: patching JUCE into ${CAST_PATCHED_JUCE_PATH}")

    if(EXISTS "${CAST_PATCHED_JUCE_PATH}")
        file(REMOVE_RECURSE "${CAST_PATCHED_JUCE_PATH}")
    endif()

    file(REAL_PATH "${CAST_JUCE_PATH}" CAST_JUCE_PATH)

    file(COPY "${CAST_JUCE_PATH}/"
        DESTINATION "${CAST_PATCHED_JUCE_PATH}"
        PATTERN ".git" EXCLUDE
        PATTERN "docs" EXCLUDE
        PATTERN "DOCS.html" EXCLUDE
    )

    foreach(CAST_JUCE_PATCH ${CAST_JUCE_PATCHES})
        get_filename_component(CAST_JUCE_PATCH_NAME "${CAST_JUCE_PATCH}" NAME)

        execute_process(
            COMMAND "${GIT_EXECUTABLE}" apply --check --ignore-whitespace "${CAST_JUCE_PATCH}"
            WORKING_DIRECTORY "${CAST_PATCHED_JUCE_PATH}"
            RESULT_VARIABLE CAST_JUCE_PATCH_CHECK_RESULT
            ERROR_VARIABLE CAST_JUCE_PATCH_CHECK_ERROR
        )
        if(NOT CAST_JUCE_PATCH_CHECK_RESULT EQUAL 0)
            message(FATAL_ERROR "CAST: JUCE patch failed --check: ${CAST_JUCE_PATCH_NAME}\n${CAST_JUCE_PATCH_CHECK_ERROR}")
        endif()

        execute_process(
            COMMAND "${GIT_EXECUTABLE}" apply --ignore-whitespace "${CAST_JUCE_PATCH}"
            WORKING_DIRECTORY "${CAST_PATCHED_JUCE_PATH}"
            RESULT_VARIABLE CAST_JUCE_PATCH_RESULT
            ERROR_VARIABLE CAST_JUCE_PATCH_ERROR
        )
        if(NOT CAST_JUCE_PATCH_RESULT EQUAL 0)
            message(FATAL_ERROR "CAST: JUCE patch failed to apply: ${CAST_JUCE_PATCH_NAME}\n${CAST_JUCE_PATCH_ERROR}")
        endif()
    endforeach()

    file(WRITE "${CAST_JUCE_PATCH_STAMP_FILE}" "${CAST_JUCE_PATCH_SET_HASH}")
endif()

set(CAST_JUCE_PATH "${CAST_PATCHED_JUCE_PATH}")

set(CAST_JUCE_PATCH_SET_STAMP_FILE "${CMAKE_BINARY_DIR}/cast_juce_patch_set")

if(EXISTS "${CAST_JUCE_PATCH_SET_STAMP_FILE}")
    file(READ "${CAST_JUCE_PATCH_SET_STAMP_FILE}" CAST_BUILT_JUCE_PATCH_SET_HASH)
endif()

if(NOT "${CAST_BUILT_JUCE_PATCH_SET_HASH}" STREQUAL "${CAST_JUCE_PATCH_SET_HASH}")
    file(REMOVE_RECURSE "${CMAKE_BINARY_DIR}/JUCE" "${CMAKE_BINARY_DIR}/vst3_helpers")
    file(WRITE "${CAST_JUCE_PATCH_SET_STAMP_FILE}" "${CAST_JUCE_PATCH_SET_HASH}")
endif()

add_subdirectory("${CAST_JUCE_PATH}" "${CMAKE_BINARY_DIR}/JUCE")

get_directory_property(CAST_FOUND_JUCE_VERSION DIRECTORY "${CAST_JUCE_PATH}" DEFINITION JUCE_VERSION)

if(NOT CAST_FOUND_JUCE_VERSION VERSION_EQUAL CAST_JUCE_VERSION)
    message(FATAL_ERROR "CAST: JUCE ${CAST_FOUND_JUCE_VERSION} found, ${CAST_JUCE_VERSION} required — exact match")
endif()

message(STATUS "CAST: JUCE ${CAST_FOUND_JUCE_VERSION} patched at ${CAST_JUCE_PATH}")

if("VST" IN_LIST CAST_FORMATS)
    juce_set_vst2_sdk_path("${CAST_USER_MODULE_PATH}/sdk/VST2")
endif()

# ==============================================================================
# MODULES — JAM framework modules
# ==============================================================================

juce_add_module("${CMAKE_CURRENT_SOURCE_DIR}/../jam/jam_core")             # JAM Core
juce_add_module("${CMAKE_CURRENT_SOURCE_DIR}/../jam/jam_events")           # Clean-room MessageManager, Timer, MessageUpdater, ChangeBroadcaster, and IPC
juce_add_module("${CMAKE_CURRENT_SOURCE_DIR}/../jam/jam_audio_devices")    # JAM Audio Device Abstractions
juce_add_module("${CMAKE_CURRENT_SOURCE_DIR}/../jam/jam_debug")            # Debug instruments — console, log, model monitor
juce_add_module("${CMAKE_CURRENT_SOURCE_DIR}/../jam/jam_data_structures")  # Properties management and data model utilities — model, parameters
juce_add_module("${CMAKE_CURRENT_SOURCE_DIR}/../jam/jam_dsp")              # DSP processors — filters, waveshaping, hysteresis modelling, transient control, oversampling, FIR, noise generation, spectrum analysis
juce_add_module("${CMAKE_CURRENT_SOURCE_DIR}/../jam/jam_gui_basics")       # GUI foundation — Component, Window, widgets and style
juce_add_module("${CMAKE_CURRENT_SOURCE_DIR}/../jam/jam_graphics")         # Graphics utilities, blur, shadows, colours, fonts, mesh
juce_add_module("${CMAKE_CURRENT_SOURCE_DIR}/../jam/jam_animation")        # Foundation animation classes (AnimationBase, AnimationScrollingText)
juce_add_module("${CMAKE_CURRENT_SOURCE_DIR}/../jam/jam_vulkan")           # Vulkan rendering backend
juce_add_module("${CMAKE_CURRENT_SOURCE_DIR}/../jam/jam_style")            # JAM Style — colour, font, icon and metric ids
juce_add_module("${CMAKE_CURRENT_SOURCE_DIR}/../jam/jam_markdown")         # Clean-room native CommonMark + GFM markdown parsing and rendering
juce_add_module("${CMAKE_CURRENT_SOURCE_DIR}/../jam/jam_document")         # Universal line break and reflow over jam::Document (UAX #14)
juce_add_module("${CMAKE_CURRENT_SOURCE_DIR}/../jam/jam_web")              # HTML authored-subset and CSS Syntax Level 3 subset tokenizers and parsers
juce_add_module("${CMAKE_CURRENT_SOURCE_DIR}/../jam/jam_plugin_bootstrap") # Document-driven plugin bootstrap — view construction, style management, plugin editor base, standalone shell
juce_add_module("${CMAKE_CURRENT_SOURCE_DIR}/../jam/jam_pdf")              # Clean-room PDF document model, writer and graphics context
juce_add_module("${CMAKE_CURRENT_SOURCE_DIR}/../jam/jam_mermaid_diagram")  # Clean-room native mermaid diagram parsing over jam::Document producing the semantic Element tree
juce_add_module("${CMAKE_CURRENT_SOURCE_DIR}/../jam/jam_markdown_graphics")# Markdown and mermaid materialisation, layout and view component
juce_add_module("${CMAKE_CURRENT_SOURCE_DIR}/../jam/jam_terminal")         # VT read-side engine, TTY, protocol
juce_add_module("${CMAKE_CURRENT_SOURCE_DIR}/../jam/jam_fuzzy")            # Fuzzy search and fzf-algorithm matching engine
juce_add_module("${CMAKE_CURRENT_SOURCE_DIR}/../jam/jam_profiler")         # Profiler zones — per-thread rings drained to durations per zone
juce_add_module("${CMAKE_CURRENT_SOURCE_DIR}/../jam/jam_finder")           # JAM Finder

message(STATUS "CAST: user modules added from ${CAST_USER_MODULE_PATH}")

# ==============================================================================
# TARGET — the plugin declaration
# ==============================================================================

set(CAST_BUNDLE_ID com.jreng.EVE)

if(CAST_PROFILE)
    string(APPEND CAST_BUNDLE_ID ".scout")
endif()

juce_add_plugin(${PROJECT_NAME}
    PRODUCT_NAME "EVE"
    COMPANY_NAME "JRENG"
    COMPANY_COPYRIGHT "(c) 2025 JRENG. All rights reserved."
    COMPANY_WEBSITE "https://jrengmusic.com"
    COMPANY_EMAIL "info@jrengmusic.com"

    PLUGIN_MANUFACTURER_CODE JRNG
    PLUGIN_CODE EVE.
    BUNDLE_ID ${CAST_BUNDLE_ID}
    ICON_BIG "${CMAKE_CURRENT_SOURCE_DIR}/Source/icons/end-icon.png"

    FORMATS ${CAST_FORMATS}
    VST3_CATEGORIES Fx
    AAX_CATEGORY AAX_ePlugInCategory_Effect

    IS_SYNTH FALSE
    NEEDS_MIDI_INPUT FALSE
    NEEDS_MIDI_OUTPUT FALSE
    IS_MIDI_EFFECT FALSE
    EDITOR_WANTS_KEYBOARD_FOCUS TRUE

    COPY_PLUGIN_AFTER_BUILD FALSE
)

juce_generate_juce_header(${PROJECT_NAME})

target_sources(${PROJECT_NAME} PRIVATE
    Source/EVEProcessor.h            # juce::AudioProcessor plugin entry class declaration
    Source/EVEProcessor.cpp          # juce::AudioProcessor plugin entry, state serialization, createPluginFilter
    Source/EVETerminalProcessor.h    # Terminal processor class declaration
    Source/EVETerminalProcessor.cpp  # Terminal processor chain: clock, shell, engine ring, history and live lanes
    Source/TerminalMemoryTTY.h       # Replay TTY class declaration
    Source/TerminalMemoryTTY.cpp     # Replay TTY: records the shell output, then replays it from memory
    Source/ShellIntegration.h        # Shell integration class declaration
    Source/ShellIntegration.cpp      # Shell integration: scripts, start directory, shell arguments, environment
    Source/EVEView.h                 # Plugin editor class declaration, jam::PluginEditor
    Source/EVEView.cpp               # Plugin editor — theme, component registry and view construction
    Source/EVEStandaloneApp.h        # Standalone app class declaration, jam::AudioStandaloneApp
    Source/EVEStandaloneApp.cpp      # Standalone app: plugin state file in the user settings directory
    Source/generated/Identifiers.cpp # Product identifier vocabulary definitions
    Source/generated/Files.cpp       # Product asset file name definitions
)

target_precompile_headers(${PROJECT_NAME} PRIVATE "$<$<COMPILE_LANGUAGE:CXX>:<JuceHeader.h$<ANGLE-R>>")

if(CMAKE_CXX_COMPILER_ID MATCHES "Clang")
    target_compile_options(${PROJECT_NAME} PRIVATE "SHELL:-Xclang -fno-pch-timestamp")
endif()

file(GLOB CAST_MODULE_SOURCES
    "${CAST_JUCE_PATH}/modules/*/*.cpp"
    "${CAST_JUCE_PATH}/modules/*/*.mm"
    "${CAST_USER_MODULE_PATH}/*/*.cpp"
    "${CAST_USER_MODULE_PATH}/*/*.mm"
)

set_source_files_properties(${CAST_MODULE_SOURCES} PROPERTIES SKIP_PRECOMPILE_HEADERS ON)

# ==============================================================================
# DEFINES — one call, platform and configuration routed by generator expression
# ==============================================================================

target_compile_definitions(${PROJECT_NAME} PUBLIC
    DONT_SET_USING_JUCE_NAMESPACE=1                                      # No using namespace juce in JuceHeader.h
    JAM_USING_OVERSAMPLING=0                                             # JAM oversampling feature
    JAM_USING_MULTI_ORIENTATION=0                                        # JAM portrait/landscape orientation
    JAM_VULKAN_RUNTIME_SHADER_COMPILER=0                                 # JAM runtime SPIR-V shader compilation
    JUCE_USE_CUSTOM_PLUGIN_STANDALONE_APP=1                              # Custom standalone app entry point
    JAM_USE_CUSTOM_STANDALONE_APP=1                                      # Custom JAM standalone app entry point
    JUCE_VST3_CAN_REPLACE_VST2=0                                         # VST3 does not replace the VST2 plugin
    JucePlugin_AAXDisableDefaultSettingsChunks=1                         # AAX default settings chunks disabled
    JUCE_STRICT_REFCOUNTEDPOINTER=1                                      # Strict ReferenceCountedObjectPtr casting
    JUCE_WEB_BROWSER=0                                                   # WebBrowserComponent support
    JUCE_USE_CURL=0                                                      # libcurl for http on Linux
    JUCE_DONT_DECLARE_PROJECTINFO=1                                      # No auto-generated ProjectInfo namespace
    VMA_VULKAN_VERSION=1002000                                           # Vulkan version for Vulkan Memory Allocator
    "$<$<CONFIG:Debug>:DEBUG=1>"                                         # Debug configuration
    "$<$<CONFIG:Release>:NDEBUG=1>"                                      # Release configuration
    "CAST_CONFIG_DIRECTORY=.config/$<IF:$<CONFIG:Debug>,dev,end>"        # Config root relative to home, by build type
    "$<$<PLATFORM_ID:Windows>:WIN32_LEAN_AND_MEAN=1>"                    # Exclude rarely used Windows headers
    "$<$<PLATFORM_ID:Windows>:_CRT_SECURE_NO_WARNINGS=1>"                # C runtime deprecation warnings off
    "$<$<PLATFORM_ID:Windows>:WINVER=_WIN32_WINNT_WIN10>"                # Windows API version, same as JUCE
    "$<$<PLATFORM_ID:Windows>:_WIN32_IE=0x0A00>"                         # Windows IE platform version
    "$<$<PLATFORM_ID:Windows>:JUCE_CORE_INCLUDE_NATIVE_HEADERS=1>"       # Native platform headers in juce_core
    "$<$<PLATFORM_ID:Windows>:JUCE_GRAPHICS_INCLUDE_DIRECT2D_HELPERS=1>" # Direct2D helper visibility, from the JAM patch
    "$<$<PLATFORM_ID:Windows>:JUCE_CORE_INCLUDE_COM_SMART_PTR=1>"        # Windows COM smart pointer helpers
    "$<$<BOOL:${CAST_PROFILE}>:JAM_USING_PROFILER=1>"                    # Profiler zones, profile builds only
    "$<$<BOOL:${CAST_REPLAY}>:EVE_USING_REPLAY=1>"                       # Replay TTY, replay builds only
)

# ==============================================================================
# INCLUDES — project, generated, and vendored header roots
# ==============================================================================

target_include_directories(${PROJECT_NAME} PRIVATE
    "${CMAKE_CURRENT_SOURCE_DIR}/Source"           # Project source headers
    "${CMAKE_CURRENT_SOURCE_DIR}/Source/generated" # Generated project headers
)

if(APPLE)
    target_include_directories(${PROJECT_NAME} BEFORE PRIVATE "${CAST_VULKAN_PATH}/macOS/include")
elseif(WIN32)
    target_include_directories(${PROJECT_NAME} BEFORE PRIVATE "${CAST_VULKAN_PATH}/Include")
endif()

# ==============================================================================
# LINK — modules, then platform frameworks and loaders
# ==============================================================================

target_link_libraries(${PROJECT_NAME}
    PRIVATE
        juce_audio_utils
        juce_audio_devices
        juce_dsp
        jam_core
        jam_events
        jam_audio_devices
        jam_debug
        jam_data_structures
        jam_dsp
        jam_gui_basics
        jam_graphics
        jam_animation
        jam_vulkan
        jam_style
        jam_markdown
        jam_document
        jam_web
        jam_plugin_bootstrap
        jam_pdf
        jam_mermaid_diagram
        jam_markdown_graphics
        jam_terminal
        jam_fuzzy
        jam_profiler
        jam_finder
    PUBLIC
        juce::juce_recommended_config_flags
)

if(APPLE)
    add_library(moltenVK STATIC IMPORTED GLOBAL)
    set_target_properties(moltenVK PROPERTIES
        IMPORTED_LOCATION
            "${CAST_VULKAN_PATH}/macOS/lib/MoltenVK.xcframework/macos-arm64_x86_64/libMoltenVK.a"
        INTERFACE_INCLUDE_DIRECTORIES
            "${CAST_VULKAN_PATH}/macOS/include"
    )
    target_link_libraries(${PROJECT_NAME} PRIVATE moltenVK "-framework IOKit" "-framework IOSurface")
elseif(WIN32)
    find_library(CAST_VULKAN_LOADER_LIB vulkan-1
        PATHS "${CAST_VULKAN_PATH}/Lib"
        NO_DEFAULT_PATH
        REQUIRED)
    target_link_libraries(${PROJECT_NAME} PRIVATE "${CAST_VULKAN_LOADER_LIB}" dwmapi.lib user32.lib)

    if(CMAKE_BUILD_TYPE STREQUAL "Debug")
        find_file(CAST_VULKAN_VALIDATION_LAYER_MANIFEST VkLayer_khronos_validation.json
            PATHS "${CAST_VULKAN_PATH}/Bin"
            NO_DEFAULT_PATH
            REQUIRED)
        file(TO_NATIVE_PATH "${CAST_VULKAN_VALIDATION_LAYER_MANIFEST}" CAST_VULKAN_VALIDATION_LAYER_MANIFEST)

        execute_process(
            COMMAND reg query "HKLM\\SOFTWARE\\Khronos\\Vulkan\\ExplicitLayers" /v "${CAST_VULKAN_VALIDATION_LAYER_MANIFEST}"
            RESULT_VARIABLE CAST_VULKAN_VALIDATION_LAYER_RESULT
            OUTPUT_QUIET
            ERROR_QUIET
        )

        if(NOT CAST_VULKAN_VALIDATION_LAYER_RESULT EQUAL 0)
            execute_process(
                COMMAND sudo reg add "HKLM\\SOFTWARE\\Khronos\\Vulkan\\ExplicitLayers" /v "${CAST_VULKAN_VALIDATION_LAYER_MANIFEST}" /t REG_DWORD /d 0 /f
            )
            execute_process(
                COMMAND reg query "HKLM\\SOFTWARE\\Khronos\\Vulkan\\ExplicitLayers" /v "${CAST_VULKAN_VALIDATION_LAYER_MANIFEST}"
                RESULT_VARIABLE CAST_VULKAN_VALIDATION_LAYER_RESULT
                OUTPUT_QUIET
                ERROR_QUIET
            )

            if(NOT CAST_VULKAN_VALIDATION_LAYER_RESULT EQUAL 0)
                message(FATAL_ERROR "CAST: Vulkan validation layer not registered: ${CAST_VULKAN_VALIDATION_LAYER_MANIFEST}")
            endif()
        endif()
    endif()
endif()

target_compile_options(${PROJECT_NAME} PRIVATE
    ${CAST_COMPILE_FLAGS}
    $<$<CONFIG:Release>:${CAST_RELEASE_COMPILE_FLAGS}>
    $<$<CONFIG:Debug>:${CAST_DEBUG_COMPILE_FLAGS}>
)

target_link_options(${PROJECT_NAME} PRIVATE
    $<$<CONFIG:Release>:${CAST_RELEASE_LINK_FLAGS}>
)

# ==============================================================================
# SHADERS — glslc compiles every Vulkan shader to spv, dependency-tracked
# ==============================================================================

if(APPLE)
    set(CAST_VULKAN_GLSLC "${CAST_VULKAN_PATH}/macOS/bin/glslc")
elseif(WIN32)
    set(CAST_VULKAN_GLSLC "${CAST_VULKAN_PATH}/Bin/glslc.exe")
endif()

if(NOT EXISTS "${CAST_VULKAN_GLSLC}")
    message(FATAL_ERROR "CAST: glslc not found at ${CAST_VULKAN_GLSLC}")
endif()

set(CAST_SHADER_INCLUDE_DIR "${CAST_USER_MODULE_PATH}/resources/shaders")

file(GLOB_RECURSE CAST_SHADER_SOURCES CONFIGURE_DEPENDS
    "${CAST_USER_MODULE_PATH}/resources/shaders/*.vert"
    "${CAST_USER_MODULE_PATH}/resources/shaders/*.frag"
    "${CAST_USER_MODULE_PATH}/resources/shaders/*.comp"
)

foreach(CAST_SHADER_SOURCE ${CAST_SHADER_SOURCES})
    get_filename_component(CAST_SHADER_NAME "${CAST_SHADER_SOURCE}" NAME)
    set(CAST_SHADER_SPV "${CAST_USER_MODULE_PATH}/resources/spv/${CAST_SHADER_NAME}.spv")
    set(CAST_SHADER_DEPFILE "${CAST_SHADER_SPV}.d")
    list(APPEND CAST_SHADER_SPV_OUTPUTS "${CAST_SHADER_SPV}")
    add_custom_command(
        OUTPUT  "${CAST_SHADER_SPV}"
        COMMAND "${CAST_VULKAN_GLSLC}"
                -I "${CAST_SHADER_INCLUDE_DIR}"
                -MD -MF "${CAST_SHADER_DEPFILE}"
                "${CAST_SHADER_SOURCE}" -o "${CAST_SHADER_SPV}"
        DEPENDS "${CAST_SHADER_SOURCE}"
        DEPFILE "${CAST_SHADER_DEPFILE}"
        COMMENT "glslc: ${CAST_SHADER_NAME} -> spv"
        VERBATIM
    )
endforeach()

# ==============================================================================
# RESOURCES — embedded binary data: shaders, fonts, layout
# ==============================================================================

file(GLOB CAST_SHADER_SPV_FILES CONFIGURE_DEPENDS "${CAST_USER_MODULE_PATH}/resources/spv/*.spv")
list(APPEND CAST_SHADER_SPV_FILES ${CAST_SHADER_SPV_OUTPUTS})
list(REMOVE_DUPLICATES CAST_SHADER_SPV_FILES)

if(CAST_SHADER_SPV_FILES)
    juce_add_binary_data(jam_vulkan_ShaderData
        NAMESPACE   "jam"
        HEADER_NAME "jam_VulkanShaderData.h"
        SOURCES     ${CAST_SHADER_SPV_FILES}
    )
    target_link_libraries(${PROJECT_NAME} PRIVATE jam_vulkan_ShaderData)
endif()

file(GLOB CAST_LAYOUT_FILES CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/Source/layout/*.md"   # Component and parameter markdown tables
    "${CMAKE_CURRENT_SOURCE_DIR}/Source/layout/*.css"  # View stylesheets
    "${CMAKE_CURRENT_SOURCE_DIR}/Source/layout/*.xml"  # Default settings XML
    "${CMAKE_CURRENT_SOURCE_DIR}/Source/layout/*.html" # Settings HTML layout
    "${CMAKE_CURRENT_SOURCE_DIR}/Source/layout/*.svg"  # View layout graphics SVG
    "${CMAKE_CURRENT_SOURCE_DIR}/Source/buttons/*.svg" # Product SVG button states — normal, over, down
    "${CAST_USER_MODULE_PATH}/resources/svg/*.svg"     # Shared JAM SVG icons
    "${CMAKE_CURRENT_SOURCE_DIR}/Source/fonts/*.ttf"   # Bundled Display, DisplayMono, DisplaySerif, DisplaySerifMono, Nerd Font and Noto faces
    "${CMAKE_CURRENT_SOURCE_DIR}/Source/shell/*"       # Shell integration hook scripts
    "${CMAKE_CURRENT_SOURCE_DIR}/Source/windows/*.zip" # MSYS2 and Cygwin pty helper archive, packed by cygwinPTY/
)

if(APPLE)
    set(CAST_PACK_folder "../end/Source/plugins")
elseif(WIN32)
    set(CAST_PACK_folder "../end/Source/plugins")
endif()
if(APPLE)
    set(CAST_PACK_format "zip")
elseif(WIN32)
    set(CAST_PACK_format "zip")
endif()
if(APPLE)
    set(CAST_PACK_platform "macOS")
elseif(WIN32)
    set(CAST_PACK_platform "Windows")
endif()

set(CAST_CYGWIN_PTY_FILES ${CAST_LAYOUT_FILES})
list(FILTER CAST_CYGWIN_PTY_FILES INCLUDE REGEX "[.]zip$")
list(FILTER CAST_LAYOUT_FILES EXCLUDE REGEX "[.]zip$")
list(FILTER CAST_CYGWIN_PTY_FILES INCLUDE REGEX " ${CAST_PACK_platform}[.]zip$")
list(LENGTH CAST_CYGWIN_PTY_FILES CAST_CYGWIN_PTY_COUNT)

if(WIN32 AND NOT CAST_CYGWIN_PTY_COUNT EQUAL 1)
    message(FATAL_ERROR "CAST: one pty helper archive for ${CAST_PACK_platform} expected in Source/windows, found: ${CAST_CYGWIN_PTY_FILES}")
endif()

list(APPEND CAST_LAYOUT_FILES ${CAST_CYGWIN_PTY_FILES})
set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS ${CAST_CYGWIN_PTY_FILES})

set(CAST_CYGWIN_PTY_HASH_CONCAT "")
foreach(CAST_CYGWIN_PTY_FILE ${CAST_CYGWIN_PTY_FILES})
    file(SHA256 "${CAST_CYGWIN_PTY_FILE}" CAST_CYGWIN_PTY_FILE_HASH)
    string(APPEND CAST_CYGWIN_PTY_HASH_CONCAT "${CAST_CYGWIN_PTY_FILE_HASH}")
endforeach()
string(SHA256 CAST_CYGWIN_PTY_HASH "${CAST_CYGWIN_PTY_HASH_CONCAT}")

set_source_files_properties("${CMAKE_CURRENT_SOURCE_DIR}/Source/ShellIntegration.cpp" PROPERTIES COMPILE_DEFINITIONS "CAST_CYGWIN_PTY_HASH=\"${CAST_CYGWIN_PTY_HASH}\"" SKIP_PRECOMPILE_HEADERS ON)

juce_add_binary_data(${PROJECT_NAME}_BinaryData
    NAMESPACE "BinaryData"
    SOURCES ${CAST_LAYOUT_FILES}
            ${CAST_SHADER_SPV_FILES}
)

target_link_libraries(${PROJECT_NAME} PRIVATE ${PROJECT_NAME}_BinaryData)

include(CheckIPOSupported)

if(CMAKE_BUILD_TYPE STREQUAL "Release")
    check_ipo_supported(RESULT CAST_IPO_SUPPORTED OUTPUT CAST_IPO_ERROR)

    if(CAST_IPO_SUPPORTED)
        set_target_properties(${PROJECT_NAME} PROPERTIES INTERPROCEDURAL_OPTIMIZATION ON)

        foreach(CAST_FORMAT ${CAST_FORMATS})
            if(TARGET ${PROJECT_NAME}_${CAST_FORMAT})
                set_target_properties(${PROJECT_NAME}_${CAST_FORMAT} PROPERTIES INTERPROCEDURAL_OPTIMIZATION ON)
            endif()
        endforeach()

        message(STATUS "CAST: LTO enabled")
    else()
        message(WARNING "CAST: LTO not supported — ${CAST_IPO_ERROR}")
    endif()
endif()

# ==============================================================================
# FORMATS — per-format warning flags
# ==============================================================================

foreach(CAST_FORMAT ${CAST_FORMATS})
    if(TARGET ${PROJECT_NAME}_${CAST_FORMAT})
        target_compile_options(${PROJECT_NAME}_${CAST_FORMAT} PRIVATE
            ${CAST_COMPILE_FLAGS}
            $<$<CONFIG:Release>:${CAST_RELEASE_COMPILE_FLAGS}>
            $<$<CONFIG:Debug>:${CAST_DEBUG_COMPILE_FLAGS}>
        )

        target_link_options(${PROJECT_NAME}_${CAST_FORMAT} PRIVATE
            $<$<CONFIG:Release>:${CAST_RELEASE_LINK_FLAGS}>
        )
    endif()
endforeach()

# ==============================================================================
# POST BUILD — sign, install, pack, all data-driven
# ==============================================================================

if(APPLE)
    set(CAST_INSTALL_DIRECTORY_Standalone "/Applications")
elseif(WIN32)
    set(CAST_INSTALL_DIRECTORY_Standalone [==[$PROGRAMFILES64\JRENG]==])
endif()
if(APPLE)
    set(CAST_INSTALL_DIRECTORY_VST "/Library/Audio/Plug-Ins/VST")
elseif(WIN32)
    set(CAST_INSTALL_DIRECTORY_VST [==[$PROGRAMFILES64\Steinberg\VstPlugins]==])
endif()
if(APPLE)
    set(CAST_INSTALL_DIRECTORY_VST3 "/Library/Audio/Plug-Ins/VST3")
elseif(WIN32)
    set(CAST_INSTALL_DIRECTORY_VST3 [==[$COMMONFILES64\VST3]==])
endif()
if(APPLE)
    set(CAST_INSTALL_DIRECTORY_AU "/Library/Audio/Plug-Ins/Components")
elseif(WIN32)
    set(CAST_INSTALL_DIRECTORY_AU [==[]==])
endif()

if(WIN32)
    foreach(CAST_FORMAT ${CAST_FORMATS})
        string(REPLACE "$PROGRAMFILES64" "$ENV{ProgramW6432}" CAST_INSTALL_DIRECTORY_${CAST_FORMAT} "${CAST_INSTALL_DIRECTORY_${CAST_FORMAT}}")
        string(REPLACE "$COMMONFILES64" "$ENV{CommonProgramW6432}" CAST_INSTALL_DIRECTORY_${CAST_FORMAT} "${CAST_INSTALL_DIRECTORY_${CAST_FORMAT}}")
        file(TO_CMAKE_PATH "${CAST_INSTALL_DIRECTORY_${CAST_FORMAT}}" CAST_INSTALL_DIRECTORY_${CAST_FORMAT})
    endforeach()
endif()

if(CAST_SIGNING_PROFILE STREQUAL "jreng")
    set(CAST_SIGNING_identity "Developer ID Application: Bayu Ardianto \\(9BDSN9TDX3\\)")
endif()
if(CAST_SIGNING_PROFILE STREQUAL "jreng")
    set(CAST_SIGNING_identityWindows "8274AC1EA9DEA10AEFF7FD683D5E2BC4B5FAAAF1")
endif()
if(CAST_SIGNING_PROFILE STREQUAL "jreng")
    set(CAST_SIGNING_certificateWindows "")
endif()
if(CAST_SIGNING_PROFILE STREQUAL "jreng")
    set(CAST_SIGNING_entitlementsPath "entitlements.plist")
endif()
if(CAST_SIGNING_PROFILE STREQUAL "jreng")
    set(CAST_SIGNING_edenAccount "bayu@jrengmusic.com")
endif()
if(CAST_SIGNING_PROFILE STREQUAL "jreng")
    set(CAST_SIGNING_edenPassword "")
endif()
if(CAST_SIGNING_PROFILE STREQUAL "jreng")
    set(CAST_SIGNING_wrapConfigGuid "4B0468E0-A60A-11F1-BA61-005056928F3B")
endif()
if(CAST_SIGNING_PROFILE STREQUAL "jreng")
    set(CAST_SIGNING_signArgumentsWindows "sign /sha1 ${CAST_SIGNING_identityWindows} /fd SHA256")
endif()
if(CAST_SIGNING_PROFILE STREQUAL "jreng")
    set(CAST_SIGNING_signFormatsWindows "")
endif()
if(CAST_SIGNING_PROFILE STREQUAL "jreng")
    set(CAST_SIGNING_signFormats "Standalone;VST;VST3;AU")
endif()
if(CAST_SIGNING_PROFILE STREQUAL "jreng")
    set(CAST_SIGNING_installFormats "VST;VST3;AU")
endif()

if(NOT "${CAST_SIGNING_edenPassword}" STREQUAL "")
    set(CAST_SIGNING_WRAPTOOL_ACCOUNT --account ${CAST_SIGNING_edenAccount} --password ${CAST_SIGNING_edenPassword})
else()
    set(CAST_SIGNING_WRAPTOOL_ACCOUNT --account ${CAST_SIGNING_edenAccount})
endif()
if(WIN32 AND CAST_SIGN AND CMAKE_BUILD_TYPE STREQUAL "Release")
    cmake_host_system_information(RESULT CAST_SIGNTOOL_KITS_ROOT QUERY WINDOWS_REGISTRY "HKLM/SOFTWARE/Microsoft/Windows Kits/Installed Roots" VALUE KitsRoot10 VIEW 64_32)
    file(GLOB CAST_SIGNTOOL_KITS_VERSIONS LIST_DIRECTORIES true "${CAST_SIGNTOOL_KITS_ROOT}bin/10.*")
    list(SORT CAST_SIGNTOOL_KITS_VERSIONS COMPARE NATURAL ORDER DESCENDING)
    find_program(CAST_SIGNTOOL signtool PATHS ${CAST_SIGNTOOL_KITS_VERSIONS} PATH_SUFFIXES x64 NO_DEFAULT_PATH NO_CACHE REQUIRED)
    file(TO_NATIVE_PATH "${CAST_SIGNTOOL}" CAST_SIGNTOOL)
    if(NOT "${CAST_SIGNING_certificateWindows}" STREQUAL "")
        set(CAST_SIGNING_WRAPTOOL_OPTIONS --signtool "${CAST_SIGNTOOL}" --explicitsigningoptions "${CAST_SIGNING_signArgumentsWindows}")
    else()
        set(CAST_SIGNING_WRAPTOOL_OPTIONS --signid "${CAST_SIGNING_identityWindows}")
    endif()
    separate_arguments(CAST_SIGNING_ARGUMENTS WINDOWS_COMMAND "${CAST_SIGNING_signArgumentsWindows}")
endif()

if(APPLE)
    foreach(CAST_FORMAT ${CAST_FORMATS})
        if(TARGET ${PROJECT_NAME}_${CAST_FORMAT})
            if(CMAKE_BUILD_TYPE STREQUAL "Release" AND CAST_SIGN)
                if(CAST_FORMAT STREQUAL "AAX")
                    add_custom_command(TARGET ${PROJECT_NAME}_${CAST_FORMAT} POST_BUILD
COMMAND wraptool sign --verbose ${CAST_SIGNING_WRAPTOOL_ACCOUNT} --wcguid ${CAST_SIGNING_wrapConfigGuid} --signid "${CAST_SIGNING_identity}" --in "$<TARGET_BUNDLE_DIR:${PROJECT_NAME}_${CAST_FORMAT}>" --out "$<TARGET_BUNDLE_DIR:${PROJECT_NAME}_${CAST_FORMAT}>" --autoinstall on
                        COMMENT "CAST: sign ${CAST_FORMAT}"
                        USES_TERMINAL
                    )
                elseif(CAST_FORMAT IN_LIST CAST_SIGNING_signFormats)
                    add_custom_command(TARGET ${PROJECT_NAME}_${CAST_FORMAT} POST_BUILD
COMMAND xattr -cr "$<TARGET_BUNDLE_DIR:${PROJECT_NAME}_${CAST_FORMAT}>"
COMMAND codesign --force --options runtime --entitlements "${CMAKE_SOURCE_DIR}/${CAST_SIGNING_entitlementsPath}" --sign "${CAST_SIGNING_identity}" "$<TARGET_BUNDLE_DIR:${PROJECT_NAME}_${CAST_FORMAT}>"
COMMAND codesign --verify --verbose "$<TARGET_BUNDLE_DIR:${PROJECT_NAME}_${CAST_FORMAT}>"
                        COMMENT "CAST: sign ${CAST_FORMAT}"
                    )
                endif()
            endif()

            if(NOT CAST_PROFILE AND CMAKE_BUILD_TYPE STREQUAL "Release" AND NOT CAST_PLUGIN_FORMAT AND CAST_INSTALL_DIRECTORY_${CAST_FORMAT} AND CAST_FORMAT IN_LIST CAST_SIGNING_installFormats)
                add_custom_command(TARGET ${PROJECT_NAME}_${CAST_FORMAT} POST_BUILD
COMMAND ${CMAKE_COMMAND} -E make_directory "${CAST_INSTALL_DIRECTORY_${CAST_FORMAT}}"
COMMAND ditto "$<TARGET_BUNDLE_DIR:${PROJECT_NAME}_${CAST_FORMAT}>" "${CAST_INSTALL_DIRECTORY_${CAST_FORMAT}}/$<TARGET_BUNDLE_DIR_NAME:${PROJECT_NAME}_${CAST_FORMAT}>"
                    COMMENT "CAST: install ${CAST_FORMAT}"
                )
            endif()
        endif()
    endforeach()
elseif(WIN32)
    foreach(CAST_FORMAT ${CAST_FORMATS})
        if(TARGET ${PROJECT_NAME}_${CAST_FORMAT})
            if(CMAKE_BUILD_TYPE STREQUAL "Release" AND CAST_SIGN)
                if(CAST_FORMAT STREQUAL "AAX")
                    add_custom_command(TARGET ${PROJECT_NAME}_${CAST_FORMAT} POST_BUILD
COMMAND wraptool sign --verbose ${CAST_SIGNING_WRAPTOOL_ACCOUNT} --wcguid ${CAST_SIGNING_wrapConfigGuid} ${CAST_SIGNING_WRAPTOOL_OPTIONS} --in "$<TARGET_FILE_DIR:${PROJECT_NAME}_${CAST_FORMAT}>/../.." --out "$<TARGET_FILE_DIR:${PROJECT_NAME}_${CAST_FORMAT}>/../.." --autoinstall on
                        COMMENT "CAST: sign ${CAST_FORMAT}"
                        VERBATIM
                        USES_TERMINAL
                    )
                elseif(CAST_FORMAT IN_LIST CAST_SIGNING_signFormatsWindows)
                    add_custom_command(TARGET ${PROJECT_NAME}_${CAST_FORMAT} POST_BUILD
COMMAND "${CAST_SIGNTOOL}" ${CAST_SIGNING_ARGUMENTS} "$<TARGET_FILE:${PROJECT_NAME}_${CAST_FORMAT}>"
                        COMMENT "CAST: sign ${CAST_FORMAT}"
                        VERBATIM
                        USES_TERMINAL
                    )
                endif()
            endif()

            if(NOT CAST_PROFILE AND CMAKE_BUILD_TYPE STREQUAL "Release" AND NOT CAST_PLUGIN_FORMAT AND CAST_INSTALL_DIRECTORY_${CAST_FORMAT} AND CAST_FORMAT IN_LIST CAST_SIGNING_installFormats)
                if(CAST_FORMAT STREQUAL "VST")
                    add_custom_command(TARGET ${PROJECT_NAME}_${CAST_FORMAT} POST_BUILD
COMMAND ${CMAKE_COMMAND} -E make_directory "${CAST_INSTALL_DIRECTORY_${CAST_FORMAT}}"
COMMAND sudo "${CMAKE_COMMAND}" -E copy "$<TARGET_FILE:${PROJECT_NAME}_${CAST_FORMAT}>" "${CAST_INSTALL_DIRECTORY_${CAST_FORMAT}}"
                        COMMENT "CAST: install ${CAST_FORMAT}"
                    )
                else()
                    add_custom_command(TARGET ${PROJECT_NAME}_${CAST_FORMAT} POST_BUILD
COMMAND ${CMAKE_COMMAND} -E make_directory "${CAST_INSTALL_DIRECTORY_${CAST_FORMAT}}"
COMMAND sudo "${CMAKE_COMMAND}" -E copy_directory "$<TARGET_FILE_DIR:${PROJECT_NAME}_${CAST_FORMAT}>/../.." "${CAST_INSTALL_DIRECTORY_${CAST_FORMAT}}/$<TARGET_PROPERTY:${PROJECT_NAME},JUCE_PRODUCT_NAME>.$<TARGET_PROPERTY:${PROJECT_NAME}_${CAST_FORMAT},BUNDLE_EXTENSION>"
                        COMMENT "CAST: install ${CAST_FORMAT}"
                    )
                endif()
            endif()
        endif()
    endforeach()
endif()


add_custom_target(post-build ALL)

foreach(CAST_FORMAT ${CAST_FORMATS})
    if(TARGET ${PROJECT_NAME}_${CAST_FORMAT})
        add_dependencies(post-build ${PROJECT_NAME}_${CAST_FORMAT})
    endif()
endforeach()

set(CAST_PACK_NAME "EVE v${PROJECT_VERSION} ${CAST_PACK_platform}")

if(CAST_PROFILE)
    string(APPEND CAST_PACK_NAME " scout")
endif()

set(CAST_PACK_ARCHIVE "${CMAKE_SOURCE_DIR}/${CAST_PACK_folder}/${CAST_PACK_NAME}.${CAST_PACK_format}")

if(CAST_PACK_format STREQUAL "zip")
    foreach(CAST_FORMAT ${CAST_INSTALLER_FORMATS})
        if(TARGET ${PROJECT_NAME}_${CAST_FORMAT})
            if(APPLE)
                list(APPEND CAST_PACK_ITEMS "$<TARGET_BUNDLE_DIR:${PROJECT_NAME}_${CAST_FORMAT}>")
            elseif(WIN32)
                if(CAST_FORMAT STREQUAL "VST3" OR CAST_FORMAT STREQUAL "AAX")
                    list(APPEND CAST_PACK_ITEMS "$<TARGET_FILE_DIR:${PROJECT_NAME}_${CAST_FORMAT}>/../..")
                else()
                    list(APPEND CAST_PACK_ITEMS "$<TARGET_FILE:${PROJECT_NAME}_${CAST_FORMAT}>")
                endif()
            endif()
        endif()
    endforeach()

    add_custom_command(TARGET post-build POST_BUILD
        COMMAND cast --pack "${CAST_PACK_ARCHIVE}" "${CAST_PACK_ITEMS}"
        COMMENT "CAST: pack ${CAST_PACK_ARCHIVE}"
        VERBATIM
        COMMAND_EXPAND_LISTS
        USES_TERMINAL
    )
endif()

# ==============================================================================
# REPORT
# ==============================================================================

message(STATUS "━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━")
message(STATUS "CAST: configuration complete")
message(STATUS "CAST: generator ${CMAKE_GENERATOR}")
message(STATUS "CAST: build directory ${CMAKE_BINARY_DIR}")
message(STATUS "━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━")

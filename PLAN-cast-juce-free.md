# PLAN: cast JUCE free

**RFC:** none — objective from ARCHITECT prompt
**Date:** 2026-12-18
**BLESSED Compliance:** verified

## Overview

This plan frees `cast` from JUCE. It is Stage 3 of `jam/PLAN-jam-clean-room-juce.md` (the grand scheme), Steps 3 and 18 to 23. The installed `cast` generates the build of each project, thus each part ends with a `cast` that builds and that passes the conformance suite.

ARCHITECT's command: *"/goplan stage 3 cast juce free"*.

**State: locked by ARCHITECT (`/go`) on 2026-12-18. Part A ran in the working tree and is not logged. Reopened by ARCHITECT's `/goplan`: *"update the plan first with comprehensive understanding"*.** ARCHITECT approved the move of this plan to the project root on 2026-12-18. The first pre-plan @Auditor reviewed it: 16 findings. 14 are resolved here as reported. F4 and F7 are resolved with a different solution (corrections row 16, Layer 5 row 3).

### State of Part A (2026-12-18)

1. `cast` git status: 47 files modified, 2 deleted, 24 untracked. Each source edit is from 05:39 to 06:20. `jam` has no change of Part A that is not committed: `whatdbg` Sprint 42 committed the `jam` files of Step 10.1.
2. Steps 2, 4 to 9 and 10.1 are done. Step 1 is done except Corrections row 18. Step 3 is written; its two equal runs on the pristine binary have no record. Step 10 items 1 and 2 are open. Each step below has its **State:** line, with the reads.
3. Steps 10.2 and 10.3 of the locked text are deleted: `whatdbg` Sprint 42 did them as Stage 2 part B (Step 10.1, last paragraph).
4. `Builds/Debug/cast_artefacts/Debug/cast` is from 10:21, after the last source edit. No record shows a suite run on it.
5. The installed `cast` is the signed 06:33 build of this tree (Risks item 1).
6. The citations of Parts B to F were read again on 2026-12-18 and hold: no file of these parts changed. Grand scheme line numbers in Steps and tables are those of 2026-12-18.

All paths without a root are relative to `dev/cast/`. `jam/` is `dev/jam/`. `JUCE/` is `/Users/jreng/Documents/Poems/JUCE/`.

## Origin

| Part | Sprint objective | Grand scheme steps | Files that count | Tables |
|---|---|---|---|---|
| A | Suite gaps, module names, application and terminal view. The orders of ARCHITECT during the part (Step 10.1, `cast` files) | 3, 19.2 (help scope stays), 19.3, 19.4 | about 22 | P3, P6, P12, P13, T9, D |
| B | Byte writers and the `jam_core` gaps that they need | 18.2, 18.3, the `--pack` and `--binary` lanes of 19.2 | about 33 | P1, P3, P10, P13, T9, T12, T14, T17 |
| C | Engine, and the line-ending write of `jam_core` | 19.1, the rest of 19.2 | about 26 | P1, P6, P10, P13, T1, T2, T12, T14 |
| D | Tables, template, bootstrap helper, framework header, zero-JUCE check, self-build | 18.1, 18.4, 19.5, 20.1 to 20.3 | about 36 | Table M, ruling 18, ruling 20 |
| E | `--sync` names, release table and cutover | 20.4, 21 | about 10 | Ruling 18 |
| F | `cast --icon` and the application blocks | 22, 23 | about 18 | P10, T17 |

One part is one sprint (grand scheme line 704). A part does not start before the `/log` of the part before it (line 62). `/go` names the part. The lock of this plan starts Part A.

### Why the parts have this order

1. All sources plus the tables are more than 36 files. The grand scheme limits one part to 36 (line 66).
2. The grand scheme gives *"Cutover order: sources, then tables, then a zero-JUCE check"* (line 377). G2 gave the opposite order. Step 1 of this plan corrected G2 for a stage with more than one part (line 760).
3. The JAM types convert from and to the JUCE types while `juce_core` is linked: `File (const juce::File&)` and `operator juce::File()` (`jam/jam_core/files/jam_File.h:612,617`), `Result (const juce::Result&)` and `operator juce::Result()` (`jam/jam_core/misc/jam_Result.h:30,32`). Thus a moved file and a file that is not moved compile together.
4. When the plan was written, `cast` did not configure: `project-info.md` named `jam_json`, `jam_gui` and `jam_subprocess`, and those folders do not exist in `jam/`. Grand scheme line 909 gives this repair to the stage of each project. Step 5 made it.
5. No suite case covers the terminal view. Only ARCHITECT's runtime report covers it. Thus the application and the view move first, and their report comes before the engine changes.

## Difference

1. **Project list.** When the plan was written, `cast` named 16 JAM modules, 1 program module and 7 JUCE modules (`project-info.md:107-181`), with 855 `juce::` lines in 48 source files, `help/HelpFrames.cpp` and `main.cpp`. After the Part A work in the working tree (2026-12-18): 810 `juce::` lines in 31 files, 30 in `Source/` and 1 in `help/HelpFrames.cpp`.
2. **Complete on the tracker.** File, Result, MemoryBlock, streams, Array, HashMap, PropertyValue, ArgumentList, WaitableEvent, SystemStats, XML, CommandTarget, CommandManager, Justification, Rectangle, Image, PNG codec, Deflate, ZipFile, RunProcessor, Model, ApplicationBase (grand scheme Stages 0 to 2).
3. **The rest, against the steps.** No module is missing. Members are missing in six complete types: `String`, `ZipFile::Builder`, `Codec::Ascii`, `ArgumentList`, `OutputStream` and `File`. The Extend / Extract table names them. All of them are additive.

## Corrections of the grand scheme

Grand scheme line 92: *"When the code contradicts this file, correct this file first, with both citations."* Step 1 writes these corrections.

| # | Grand scheme | Code | Correction |
|---|---|---|---|
| 1 | Line 743, G2: *"Delete JUCE from the tables and the template first. Then move the sources."* | Line 375 gives sources first. The JAM bridges let both forms compile (`jam_File.h:612,617`) | A stage with more than one part moves the sources first under the bridges. A stage with one part keeps G2 |
| 2 | Line 49 and tracker line 88: parts A and B | Origin table above, file counts | Parts A to F with the step numbers of the Origin table |
| 3 | Line 456: no test folder for `cast` | `test/cases.md` holds 69 cases | Delete `cast` from the row |
| 4 | Step 20.1 (line 1072) strips `^JAM v0\.0\.1\r?\n` | G4 (line 745) strips from the first `Chars::sgrForeground` code to the row `v0.0.1` | Step 20.1 uses the form of G4 |
| 5 | Step 19.2 (line 1062): the program entry becomes `START_JAM_APPLICATION` | `main.cpp:1639-1664` is a plain `main` that selects a lane. `whatdbg/Source/Main.cpp` keeps a plain `main` for the same reason | `main` stays. `START_JAM_APPLICATION` is for `help/HelpFrames.cpp` |
| 6 | Step 19.2: `ScopedJuceInitialiser_GUI` becomes a JAM type | The five scopes (`main.cpp:859,1017,1150,1323,1490`) protect no user of a message manager | Delete the scopes. Nothing replaces them |
| 7 | Step 19.4 (line 1064): `CastAppProcessor.cpp:55` is an off-thread `storeValue` | `console.onOutput` runs on the message thread (`jam_RunProcessor.cpp:228-238`). The off-thread calls are in `RunProcessor::registerEvents` (`:240-250`) | Line 55 becomes `setValue`. `RunProcessor` does not change |
| 8 | Step 22 (line 1086) puts `--icon` into `Source/IconWriter.{h,cpp}` | `Source/IconWriter.h:6-17` already sets the Finder icon of a bundle | The new object is `Source/IconFileWriter.{h,cpp}` |
| 9 | Step 23.3 (line 1096): a Windows manifest | `JUCE/extras/Build/CMake/JUCEUtils.cmake` has only the VST3 manifest (`:1124-1169`). `juceaide` has no manifest command | Delete the word. The linker writes the default application manifest, as in a JUCE build |
| 10 | Step 23.4 cites `jam.cast:59-72` | `gui-app` is at `jam/cast/jam.cast:121-134` | Correct the citation |
| 11 | Step 9.4: *"Step 18 moves it onto `Builder` when the archive bytes stay correct"* | `ZipFile::Builder::addEntry` has no attributes parameter (`jam_ZipFile.h:68`) | Add the overload of Step 12 to Step 9.4 |
| 12 | Parity of `InputStream::readEntireStreamAsString` | `jam_InputStream.cpp:113-122` copies raw bytes. `juce_String.cpp:1974-2022` decodes UTF-16, a UTF-8 BOM and Windows-1252 | Add the gap to the census row of `String` |
| 13 | Tracker line 239: suite of `cast` *"none; Step 3 writes it"* | `test/` | `69 cases in cast/test` |
| 14 | JAM paths `jam_core/utils/`, `jam_core/codec/`, `jam_core/utilities/` in tables P and Inventory | `jam_core/containers/`, `jam_core/text/`, `jam_core/zip/` | Correct the rows that this stage uses |
| 15 | Step 18.2 (line 1052): *"Populate each map with `insert_or_assign` only"* | `jam::HashMap` has no such member. `set (key, mapped)` adds a key or replaces its value in place (`jam_core/containers/jam_HashMap.h:1267-1277`) | Write `set` |
| 16 | Step 3 item 5 (line 793): `--sync` of `jam` to a copy of `kuassa/user_modules` | `jam_audio_processors` is `kernel` (`jam/modules.md:88`). The KANJUT manifest has no such row. `Sync.cpp:88-111` stops at that difference before the first write. Line 1619 aligns KANJUT in Step 67 only, and line 1633 runs this sync on a copy there | Step 3 uses fixtures (`sync-synthetic`, `sync-nested`, `sync-empty-file`, `sync-unreadable-file`). The live copy run stays in Step 67 item 2 |
| 17 | Step 13.1 item 2 (line 1014): the row `instructions` goes *"beside `description` (`:174`)"* | `jam/cast/model_context_protocol.md:174` is in `## Keyword`, the JSON Schema keywords (`:122-184`). The members of an MCP message are in `## Member` (`:40-80`), with `cacheScope` at `:67` | The row goes into `## Member`, after `cacheScope`. `whatdbg` Sprint 42 wrote the row (`whatdbg/carol/SPRINT-LOG.md:153`) |
| 18 | Line 48: Stage 2 *"Part B is open: the server instructions of `jam_model_context_protocol`, then the declared MCP guidance of `whatdbg`."* | Tracker line 92: part B `[x]` (Steps 13.1 and 17.1, `whatdbg` Sprint 42); `whatdbg/carol/SPRINT-LOG.md:176-177` | Write *"Part B is done (`whatdbg` Sprint 42)."* |

The line numbers of rows 1 to 17 are those of the grand scheme when the rows were written. Row 18 uses the numbers of 2026-12-18, after the deletion of ruling 28. ARCHITECT, on ruling 28: *"delete that bullshit"*.

## Fresh reads

- Contract: `~/.carol/MANIFESTO.md`, `~/.carol/CODING.md`, `~/.carol/NAMES.md`, in full.
- Grand scheme: lines 1 to 1695 by section. Tracker: lines 1 to 417 by section.
- `cast`: `SPEC.md` §2.1, §2.2, §6.12, §6.13, §8, §10.1; each file of `Source/`, `help/`, `cast/`, `test/Source/`; `project-info.md`; `build.sh`.
- Exemplars: `caroline/project-info.md:80-188`, `caroline/help/HelpFrames.cpp:27-75`, `whatdbg/cast/{spell.md,cmake.cast,source.cast,text.md}`, `jam/cast/{jam.cast,code.cast}`.
- JUCE: the header lines in the Type table; `juce_OutputStream.cpp:291-303`, `juce_String.cpp:1963-2022`, `juce_CharacterFunctions.cpp:176`; `extras/Build/juce_build_tools/utils/{juce_Icons,juce_PlistOptions,juce_ResourceRc}.cpp`; `extras/Build/juceaide/Main.cpp:200-600`; `extras/Build/CMake/JUCEUtils.cmake:642-955`.
- CMake policy CMP0125 (`/opt/homebrew/Cellar/cmake/4.4.5/share/cmake/Help/policy/CMP0125.rst`).

## Framework Inventory

### 1. API

| Need | Module | API | Source | Step |
|---|---|---|---|---|
| Path, read, write, list | `jam_core` | `jam::File` | `jam_core/files/jam_File.h:606,696,812` | 7 to 22 |
| Result with a text | `jam_core` | `jam::Result::ok()`, `fail (string_view)` | `jam_core/misc/jam_Result.h:39,46` | 7 to 22 |
| Bytes | `jam_core` | `jam::MemoryBlock` (`getView`, `at`, `append`, `matches`) | `jam_core/memory/jam_MemoryBlock.h:24` | 12 to 18 |
| Byte output | `jam_core` | `jam::MemoryOutputStream` (`writeIntBigEndian`, `writeShortBigEndian`, `writeInt64BigEndian`, `writeDoubleBigEndian`, `writeText`, `writeSpan`, `writeRepeatedByte`, `getView`) | `jam_core/streams/jam_MemoryOutputStream.h:13` | 12 to 18 |
| Dynamic array | `jam_core` | `jam::Array` | `jam_core/containers/jam_Array.h` | 12 to 22 |
| Keyed values in author order | `jam_core` | `jam::HashMap<jam::String, jam::PropertyValue>` | `jam_core/containers/jam_HashMap.h:834`, `jam_core/containers/jam_PropertyValue.h` | 14, 15, 16 |
| Command line | `jam_core` | `jam::ArgumentList` | `jam_core/misc/jam_ArgumentList.h:14` | 17, 18, 22 |
| Zip archive | `jam_core` | `jam::ZipFile::Builder` | `jam_core/zip/jam_ZipFile.h:54-87` | 12, 16 |
| CRC and raw deflate | `jam_core` | `jam::Codec::Deflate` | `jam_core/zip/jam_CodecDeflate.h:13` | 16 |
| ASCII tests | `jam_core` | `jam::Codec::Ascii` | `jam_core/text/jam_CodecAscii.h:7-38` | 12, 13, 21 |
| UTF-16 units | `jam_core` | `jam::Codec::Utf16::setEncoded`, `setDecoded`, `getDecodedSize` | `jam_core/text/jam_CodecUtf16.h:52-72` | 11, 14 |
| Wildcard match | `jam_core` | `jam::String::matchesWildcard` | `jam_core/text/jam_String.h:328` | 20 |
| Event | `jam_core` | `jam::WaitableEvent` | `jam_core/threads/jam_WaitableEvent.h:17` | 9 |
| Environment | `jam_core` | `jam::SystemStats::getEnvironmentVariable` | `jam_core/system/jam_SystemStats.h:40` | 9 |
| XML document | `jam_core` | `jam` XML document | `jam_core/xml/jam_Xml.h` | 17 |
| Commands | `jam_gui_basics` | `jam::CommandTarget`, `jam::CommandInfo`, `jam::CommandManager` | `jam_gui_basics/commands/jam_CommandTarget.h:15`, `jam_CommandInfo.h:78,86`, `jam_CommandManager.h:15,49,193,201` | 8 |
| State write on the message thread | `jam_data_structures` | `jam::Model::setValue` | `jam_data_structures/model/jam_Model.cpp:118` | 7 |
| Type-erased callable | `jam_core` | `jam::FixedSizeFunction` | `jam_core/containers/jam_FixedSizeFunction.h:7` | 8, 19 |
| Leak macro, assert | `jam_core` | `JAM_DECLARE_NON_COPYABLE`, `EXPECT` | `jam_core/system/jam_PlatformDefs.h:218` | each |
| Help program | `jam_events` | `jam::ApplicationBase`, `START_JAM_APPLICATION` | `caroline/help/HelpFrames.cpp:27-75` | 26 |
| PNG decode, PNG encode, rescale | `jam_graphics` | `jam::ImageLoader::getFromFile`, `jam::ImageLoader::encodePng`, `jam::Image::rescaled`. The static members reach the instance through `Instance<ImageLoader>`, so the caller owns one `jam::ImageLoader` for the run (`IconFileWriter.cpp:197`) | `jam_graphics/image_formats/jam_ImageLoader.h:11,18,25`, `jam_graphics/images/jam_Image.h:85-89` | 33 |
| Decimal number test and parse | `jam_core` | `jam::String::isNumber`, `jam::String::getDoubleValue` (over `jam::Codec::Decimal`) | `jam_core/text/jam_String.h:314,328`, `jam_core/text/jam_CodecDecimal.h:32,38` | 21 |
| File content and name queries | `jam_core` | `jam::File::hasIdenticalContentTo`, `hasFileExtension`, `getSpecialLocation (windowsSystemDirectory)` | `jam_core/files/jam_File.h:656,861,895,903` | 2, 29 |
| Path argument | `jam_core` | `jam::ArgumentList::Argument::resolveAsFile`, `jam::ArgumentList::getFileForOption` | `jam_core/misc/jam_ArgumentList.h:25,165` | 2, 29 |
| Placeholder text | `jam_core` | `jam::String::replacePlaceholder` | `jam_core/text/jam_String.h:267` | 7, 14 |
| Build blocks | `jam/cast` | `module`, `module-link`, `module-libraries`, `module-library`, `source-flag`, `binary-data`, `framework-header`, `console-app`, `gui-app`, `help-frames`, `install` | `jam/cast/jam.cast` | 24, 25, 34 |

### 2. Pattern usage

| Pattern | Exemplar | Use sites | Step |
|---|---|---|---|
| Zero-JUCE project tables | `caroline/project-info.md:80-188` | `caroline`, `whatdbg` | 23 |
| Zero-JUCE manifest rows | `whatdbg/cast/spell.md:65-228` | `whatdbg` | 24 |
| Zero-JUCE CMake template | `whatdbg/cast/cmake.cast` | `whatdbg`, `caroline` | 24 |
| One framework header from `modules.md` | `#include <:::header:::>` in `whatdbg/cast/source.cast`, row `@modules:framework` at `whatdbg/cast/spell.md:73,170` | `whatdbg` | 24, 26 |
| Typed string tokens | `whatdbg/cast/text.md:84-98`, `whatdbg/cast/spell.md:31,194-201` | `whatdbg` | 4 |
| Named help program | `jam/cast/jam.cast:136-163` | Each project with a help page | 25 |
| Suite that takes the binary path | `test/Source/Main.cpp` | `cast` | 2, 3 |
| State change on the message thread | `Model::setValue`, then `propertyChanged` updates the parameter | `jam_Model.cpp:118` | 7 |
| Command target in a terminal view | `jam_gui_basics/commands/jam_CommandTarget.h:15` | JAM views | 8 |
| Byte writer for one file format | `Source/BinaryDataWriter.h`, `Source/ZipWriter.cpp:194` | `cast --binary`, `cast --pack` | 33 |
| Property list from table rows | `jam/cast/code.cast:430-444` | `entitlements.plist` of each project | 34 |
| Lookup table generated for `jam_core` | `jam/cast/spell.md:107` (`@codePoints`), `:113` (`@crc32Table`) | `jam/generated/jam_Core.h:1359` | 11 |

### 3. Names

| Family | Members | Intent | Step |
|---|---|---|---|
| JUCE member name in the `jam` namespace | `jam::String::createStringFromData` (JUCE `juce_String.h:66`, `.cpp:1974`) | NAMES.md Rule -1: JUCE is the fallback family | 11 |
| `Codec::Ascii` tests | `isValid`, `isDigit`, `isWhitespace`, `toLower` (`jam_CodecAscii.h:7-38`); new `isLetterOrDigit (char32_t)` | Question, returns `bool`. Same name as `UnicodeProperty::isLetterOrDigit` (`jam_UnicodeProperty.h:66`) and the JUCE `CharacterFunctions::isLetterOrDigit` | 12 |
| `ZipFile::Builder` | `addFile`, `addEntry`, `writeToStream`; new overload of `addEntry` | Inserts into the archive | 12 |
| `*Writer` objects of `cast` | `AliasWriter`, `BinaryDataWriter`, `BinaryWriter`, `IconWriter`, `JsonWriter`, `PropertyListWriter`, `ZipWriter`; new `IconFileWriter` | The word before `Writer` names the output (NAMES.md Rule 7). Writing is a real operation (Rule 6, agent-noun test) | 33 |
| Build tools named for their output | `help/HelpFrames.cpp`, target `${PROJECT_NAME}_HelpFrames`; new `binary/BinaryDataSource.cpp`, target `${PROJECT_NAME}_BinaryDataSource` | The program writes the source of `BinaryData` | 25 |
| `text::` structs | `text::Diagnostics` (`cast/text.md:1`); new `text::Tokens` (`whatdbg/cast/text.md:84`) | One struct for each table | 4 |
| `fail*` texts | `failBinaryArguments`, `failArchiveExtension`; new `failIconArguments`, `failIconExtension`, `failIconImage` | One text for each fatal of SPEC §10.1 | 33 |
| Command words | `--binary`, `--pack`; new `--icon` | Grand scheme line 399 | 33 |
| CMake and code blocks | nouns: `gui-app`, `binary-data`, `entitlements`, `entitlement`; new `bundle`, `property-list`, `property`, `document-types`, `version-resource` | Grand scheme line 400. The plural holds the list, the singular is one row | 34 |
| Column identifiers of the suite tables | `Id::name`, `Id::command` (`jam/cast/core.md:69,167`, `jam/generated/jam_Core.h:65,163`) | The harness reads the `name` and `command` columns through the framework identifiers, never through a literal | 2 |
| `OutputStream` insertion | `operator<<` for `char`, `int`, `int64_t`, `double`, `const char*`, `string_view`, `String`, `InputStream&` (`jam_OutputStream.h:153-160`); new `const MemoryBlock&` (the JUCE `operator<< (OutputStream&, const MemoryBlock&)`) | Writes the bytes of the operand. The byte writers insert each block once | 15 |
| Tokens of the byte writers | `text::Tokens::icon16Type` to `icon1024Type`, `propertyListMagic` (`cast/text.md:158-165`); `Id::exitCode` placeholder in `consoleFailed` (`cast/text.md:76`, `cast/identifiers.md:86`) | Strings of a file format live in the tables | 7, 15, 33 |

### 4. Synthesis

| Rule | Established form | Exemplar |
|---|---|---|
| "Consume the event payload" | The view reacts to the property that the event gives, through `Function::Map` | `Source/CastView.cpp:60-69` |
| "Uniform signature in the type" | `jam::Function::Map<Key, capacity, void ()>` | `Source/CastView.h:71` |
| "No `==` / `!=` on strings" | `jam::String::compare (…) == 0`, or a map keyed by the text | `Source/main.cpp:920`, `Source/Pack.cpp:16-30` |
| "No bail-out guards", "Result returns are correct" | The function returns when the answer is known | `Source/main.cpp:538-548` |
| "No out-parameters" | Return the value or `std::pair<Result, String>` | `Source/Processor.cpp:115-134` |
| "One object, one translation unit" | One header and one `.cpp` for each writer | `Source/ZipWriter.{h,cpp}` |
| "Structured bindings for all pair/tuple results" | `for (const auto& [isType, encode] : encodings)` | `Source/PropertyListWriter.cpp:48` |
| "String ownership boundary (JAM projects)" | `string_view` in, `jam::String` out | `Source/Toolchain.h:41` |
| "Owner first, narrowest scope" | Integer constants of a file format stay in the owner class. Strings go to the tables by the ruling *"no magic strings allowed anywhere"* | `Source/ZipWriter.h`, `whatdbg/cast/text.md:84` |
| Append to a map in author order | `set` only, zero `erase()` | `jam_core/containers/jam_HashMap.h:834-879` (dense value storage) |

### 5. Extend / Extract

Each row is additive. No JAM call is removed (grand scheme line 750).

| Need | Owner Module | Existing Abstraction | Proposed Extension / Extraction | Step |
|---|---|---|---|---|
| Text of a file with a BOM, UTF-16 or Windows-1252 bytes | `jam_core/text` | `InputStream::readEntireStreamAsString` (`jam_InputStream.cpp:113`), `Codec::Utf16` (`jam_CodecUtf16.h:58,72`), `Codec::Utf8::isValid` (`jam_CodecUtf8.h:34`) | `static String String::createStringFromData (Span<const uint8_t>)`. `readEntireStreamAsString` calls it. A generated table `windows1252` holds the code points of bytes 0x80 to 0x9f | 11 |
| Zip entry with fixed attributes from memory: folder, link, synthetic link | `jam_core/zip` | `ZipFile::Builder::addEntry` (`jam_ZipFile.h:68`), `Item::externalFileAttributes` (`:81`) | Overload `addEntry (std::unique_ptr<InputStream>, int compressionLevel, std::string_view storedPathName, Time, uint32_t externalFileAttributes)`. `Item::getContent` reads the stream first when one exists | 12 |
| ASCII letter or digit | `jam_core/text` | `Codec::Ascii::isDigit (char)` (`jam_CodecAscii.h:21`). The test is written at `jam_String.cpp:906`, `BinaryDataWriter.cpp:153-158` and `Transforms.cpp:184-188` | `static constexpr bool isLetterOrDigit (char32_t) noexcept`. The three sites call it. No new `isDigit`: the caller holds a `char` (`BinaryDataWriter.cpp:129`) | 12 |
| Property list, version resource and bundle | `jam/cast` | `entitlements`, `entitlement` (`code.cast:430-444`), `gui-app` (`jam.cast:121`) | Blocks `property-list`, `property`, `document-types`, `version-resource` in `code.cast`; `bundle` in `jam.cast` | 34 |
| Arguments that are not options, for `--pack`, `--binary`, `--icon` and the bootstrap helper | `jam_core/misc` | `jam::ArgumentList`, `Argument::isOption` (`jam_ArgumentList.h:14`). Today a file-local function of `cast` (`Source/main.cpp:1382`) | `Strings ArgumentList::getPositionalArguments() const`. The local function is deleted | 12, 13, 18, 33 |
| Text write that drops each `\r`, as the JUCE write with `"\n"` does (`juce_OutputStream.cpp:291-303`) | `jam_core/streams`, `jam_core/files` | `OutputStream::writeText (std::string_view)` writes the bytes unchanged (`jam_OutputStream.cpp:70-73`). `File::replaceWithText (std::string_view)` (`jam_File.cpp:1166`), `TemporaryFile` (`:1145`). JUCE family: `appendText` and `replaceWithText` with `lineEndings` (`juce_File.cpp:788-803`) | Overloads `bool OutputStream::writeText (std::string_view text, std::string_view lineEnding)`, `Result File::appendText (std::string_view text, std::string_view lineEnding) const`, `Result File::replaceWithText (std::string_view text, std::string_view lineEnding) const`. `writeText` writes each run between two line feeds in place, writes `lineEnding` for each `\n`, and drops each `\r`. `replaceWithText` writes a `TemporaryFile` through `appendText`, then moves it onto the target, as JUCE does. No copy of the text | 19 |
| Process-wide shared object that dies with its last holder, under `LeakDetector::Scope` | `jam_core/memory` | `jam::SharedInstance` (`jam_SharedInstance.h`), grand scheme Table P row P9 (`PLAN-jam-clean-room-juce.md:145`) | `create` constructs `std::shared_ptr<ObjectType>` with a private `Deleter` that resets the static `weak()` when the object dies; `getInstance` locks `weak()` in a scope, then asserts. The raw `new ObjectType (…)` in `create` is the named primitive exception of grand scheme line 710: the custom deleter cannot use `std::make_shared` | 10 |
| Parser lookup tables owned by the document, not by function-local statics | `jam_markdown/document` | Members `blockTag`, `headingTag`, `openBlock` (`jam_MarkdownDocument.h:656-658`) | Members `emphasisType`, `htmlType1Tag`, `htmlBlockTag` (`:659-661`). The function-local `static const SharedInstance` holders at `jam_MarkdownInlineParser.cpp:1293-1301` and `jam_MarkdownBlockParser.cpp:1029,1071` are deleted; the parsers call `getInstance()` | 10 |
| Settings document of a ConfigDocument only when `jam_data_structures` is present | `jam_markdown/document` | `SettingsDocument<XmlDocument>` (`jam_SettingsDocument.h:16-19`) | The `SettingsDocument<ConfigDocument>` specialisations stand under `#if JAM_MODULE_AVAILABLE_jam_data_structures` (`jam_SettingsDocument.h:21-26`); `setSettingsValue` writes through `MarkdownWriter::toFile` (`jam_SettingsDocument.cpp:131`) | 10 |
| Child process with an environment, standard input, and both outputs | `jam_core/threads` | `ChildProcess::start (const Strings&, const File&)` (`jam_ChildProcess.h:43`) | `start (const Strings&, const File&, const Array<std::pair<String, String>>&)` (`:45`), `readAllProcessOutputs (Span<const uint8_t>)` (`:46`), `waitForever` (`:108`). POSIX: `posix_spawnp` with the unquoted executable, `addchdir_np` only for a non-empty folder, `FD_CLOEXEC` on each pipe end (`jam_ChildProcess_posix.cpp:54-109`). Windows: input write before the wait, one blocking `ReadFile` in `read` (`jam_ChildProcess_windows.cpp:219-256`) | 9 |
| Copy of a file onto itself, and the temp folder | `jam_core/native` | `File::copyFileTo`, `File::getTempDirectory` (`jam_File_posix.cpp`) | `copyFileTo` copies only an existing file onto a different path (`:312`); `getTempDirectory` gives the canonical `std::filesystem::temp_directory_path`, or `/tmp` (`:586-591`) | 29 |
| Write of a whole block | `jam_core/files` | `File::replaceWithData (Span<const uint8_t>)` (`jam_File.h:849`) | Overload `Result replaceWithData (const MemoryBlock&) const` (`:850`) forwards to the Span overload. Users: `Sync.cpp`, `Pack.cpp`, `ZipWriter.cpp`, `IconFileWriter.cpp` | 16, 20, 33 |
| Text write through a `Document::Writer` without a document | `jam_core/document` | `Document::Writer::toFile (const Document&, const File&)` (`jam_Document.h:957`, `.cpp:225-229`) | Overload `bool toFile (std::string_view text, const File& file) const`; the Document overload forwards `getText (document)` to it. `Writer.cpp` writes its canonical text with it, with no staged document | 21 |
| Application factory that captures its instance | `jam_events/messages` | `ApplicationBase::CreateInstanceFunction`, a raw function pointer (`jam_ApplicationBase.h:31`) | `using CreateInstanceFunction = FixedSizeFunction<Function::pointerCapacity, std::unique_ptr<ApplicationBase>()>`. `CastApplication::run` builds the application, then captures `&application` | 8 |
| Write of an environment variable | `jam_core/system` | `SystemStats::getEnvironmentVariable` (`jam_SystemStats.h:40`) | `static void setEnvironmentVariable (std::string_view name, std::string_view value)`: `setenv` on POSIX, `_putenv_s` on Windows. `Toolchain.cpp` deletes its local copy | 9 |
| Sort with an order, append of an array | `jam_core/containers` | `Array::sort()` (`jam_Array.h:669`); `Strings::addArray` (`jam_Strings.h:195`); JUCE `Array::sort (comparator)`, `Array::addArray` | `template <typename LessThan> void sort (const LessThan&)`, `template <typename OtherArrayType> void addArray (const OtherArrayType&)`. `ZipWriter::getEntries` uses both | 16 |

### 6. Absence

| Need | Query | Result |
|---|---|---|
| Writer of `.icns` and `.ico` | `ling workspaceSymbol ApplicationIcon` (the JAM modules in the `whatdbg` index); read of `jam_graphics/image_formats/jam_ImageLoader.h:1-41` | Empty result. The header has PNG and native decode only |
| Binary property list (`bplist00`) writer in JAM | `ling workspaceSymbol PropertyListWriter` (same index) | Empty result. `Source/PropertyListWriter.{h,cpp}` stays the owner |
| HFS alias record and `.DS_Store` writer in JAM | Text search for `Bud1` over `jam_*` is run by Step 14 before the code moves | `Source/AliasWriter`, `Source/BinaryWriter` stay the owners. The step moves existing code and adds none |

## Type table

| JUCE type (file:line) | JAM type | JAM file | Members that `cast` uses | Contract rows | Failure result | Users |
|---|---|---|---|---|---|---|
| `Result` (`juce_core/misc/juce_Result.h:68`) | `jam::Result` | `jam_core/misc/jam_Result.h:14` | `ok`, `fail`, `wasOk`, `failed`, `getErrorMessage` | T12 | Text of SPEC §10.1 | Processor, Sync, Toolchain, Validator, Writer, Pack, main, CastAppProcessor |
| `File` (`juce_core/files/juce_File.h:58`) | `jam::File` | `jam_core/files/jam_File.h` | `getChildFile`, `getParentDirectory`, `findChildFiles`, `getRelativePathFrom`, `loadFileAsString`, `loadFileAsData`, `replaceWithText`, `replaceWithData`, `existsAsFile`, `isDirectory`, `isSymbolicLink`, `createDirectory`, `getSpecialLocation` | T12 | `replaceWithText` and `replaceWithData` return `Result` | All objects |
| `MemoryBlock` (`juce_core/memory/juce_MemoryBlock.h:44`) | `jam::MemoryBlock` | `jam_core/memory/jam_MemoryBlock.h:24` | `getData`, `getSize`, `getView`, `at`, `append`, `matches` | P10 (move only) | Empty block | Byte writers, Sync |
| `MemoryOutputStream` (`juce_core/streams/juce_MemoryOutputStream.h:47`) | `jam::MemoryOutputStream` | `jam_core/streams/jam_MemoryOutputStream.h:13` | Big-endian writers, `writeText`, `writeSpan`, `getView` | P10 | none | Byte writers |
| `Array` (`juce_core/containers/juce_Array.h:67`), `std::vector<MemoryBlock>` | `jam::Array` | `jam_core/containers/jam_Array.h` | `add`, `size`, `at`, `sort` | P1 (move only) | none | Pack, ZipWriter, Writer, Sync, BinaryDataWriter |
| `NamedValueSet` (`juce_core/containers/juce_NamedValueSet.h:57`), `var` | `jam::HashMap<jam::String, jam::PropertyValue>` (`std::shared_ptr<const jam::MemoryBlock>` for binary `PropertyValue`) | `jam_core/containers/jam_HashMap.h:834` | `set`, iteration | P3, T9 | none | BinaryWriter, PropertyListWriter |
| `StringPairArray` (`juce_core/text/juce_StringPairArray.h:46`) | `jam::HashMap<jam::String, jam::String>` | same | same | P3 | none | Pack, ZipWriter |
| `String` (`juce_core/text/juce_String.h:66`), `StringArray` (`juce_StringArray.h:46`) | `jam::String`, `jam::Strings` | `jam_core/text/jam_String.h`, `jam_Strings.h` | — | T12 | none | All objects |
| `ArgumentList` (`juce_core/misc/juce_ConsoleApplication.h:50`) | `jam::ArgumentList` | `jam_core/misc` | `containsOption`, `getValueForOption`, `operator[]`, `size` | P13 | Empty text | main, BinaryWriter, Pack |
| `WaitableEvent` (`juce_core/threads/juce_WaitableEvent.h:47`) | `jam::WaitableEvent` | `jam_core/threads/jam_WaitableEvent.h:17` | `wait`, `signal` | P12 | none | Toolchain |
| `SystemStats` (`juce_core/system/juce_SystemStats.h:44`) | `jam::SystemStats` | `jam_core/system/jam_SystemStats.h:40` | `getEnvironmentVariable` | P13 | The default text | Toolchain |
| `GZIPCompressorOutputStream` (`juce_core/zip/juce_GZIPCompressorOutputStream.h:50`) | `jam::ZipFile::Builder` (it calls `Codec::Deflate`) | `jam_core/zip/jam_ZipFile.h:54` | `addEntry`, `writeToStream` | P13 | `Result` | ZipWriter |
| `XmlElement` | `jam` XML document | `jam_core/xml/jam_Xml.h` | Read of `dict`, `key`, text | T9 | Empty text | IconWriter |
| `ApplicationCommandTarget` (`juce_gui_basics/commands/juce_ApplicationCommandTarget.h:55`) | `jam::CommandTarget` | `jam_gui_basics/commands/jam_CommandTarget.h:15` | `getNextCommandTarget`, `getAllCommands`, `getCommandInfo`, `perform` | T1, T2 | none | CastView |
| `CommandID` (`juce_ApplicationCommandID.h:46`), `ApplicationCommandInfo` (`juce_ApplicationCommandInfo.h:53`) | `jam::CommandID`, `jam::CommandInfo` | `jam_CommandInfo.h:78,86` | `setActive` | — | none | CastView, CastAppProcessor |
| `Rectangle` (`juce_graphics/geometry/juce_Rectangle.h:73`), `Justification` (`juce_graphics/placement/juce_Justification.h:49`) | `jam::Rectangle`, `jam::Justification` | `jam_graphics/placement/jam_Justification.h:7` | `centred`, `centredLeft` | — | none | CastStyle, CastView |
| `ScopedJuceInitialiser_GUI` (`juce_events/messages/juce_Initialisation.h:81`) | none | — | — | B (no owner needs it) | none | main |

## Storage table

| Container | Owner | Type after the change | Table P row | Access pattern |
|---|---|---|---|---|
| Resource blocks | `BinaryDataWriter.cpp:79,81,160,182,259` | `jam::Array<jam::MemoryBlock>` | P1 | Append one time, read in order |
| `.DS_Store` settings | `BinaryWriter.cpp:78-136` | `HashMap<String, PropertyValue>` | P3 | Insert one time, iterate in author order |
| Links of an archive | `Pack.cpp:129`, `ZipWriter.cpp:194` | `HashMap<String, String>` | P3 | Insert one time, iterate in author order |
| Archive items and entries | `ZipWriter.cpp:194-208` | `jam::Array<jam::File>` | P1 | Append, sort by entry name, read in order |
| Output files of one table | `Writer.cpp:43-60` | `jam::Array<jam::File>` | P1 | Append, read by index from worker threads |
| Archive formats | `Pack.cpp:16-30` | `jam::Function::Map` (no change of shape) | P6 | Build one time, look up by extension |
| Key types of a property list | `PropertyListWriter.cpp:35-46` | one `std::visit` over `PropertyValue` | T9 | One dispatch for each value |

## Thread table

| Member | Writer thread | Reader thread | Handoff | Table D |
|---|---|---|---|---|
| `preparedResult`, `preparedProjectName`, `pending*` (`CastAppProcessor.h:97-117`) | Worker of `pool` | Message thread | The worker writes the members completely, then stores `isPrepared` with release. The message thread loads it with acquire | State published by an atomic flag |
| `isCancelled` | Message thread | Worker of `pool` | Atomic flag | Flag row |
| Parameters of `RunProcessor` (`jam_RunProcessor.cpp:240-250`) | Process reader thread | Message thread | `storeValue`, then the timer of `Model` writes the tree. No change | Model clock row |
| `outputFiles` (`Writer.cpp:43-68`) | Message thread, before the jobs start | `Jobs` workers | Complete before `Jobs::run`, read only after | Immutable row |

## Call-site table

| File:line | Old call | New call |
|---|---|---|
| `CastAppProcessor.cpp:47-49,156-162,212,221-223,227-228,251-252,277,311-314,337,360-364,392-393` | `storeValue` group, then `model->flush()` | `model->setValue (group, id, value)` for each value (`jam_Model.cpp:118`) |
| `CastAppProcessor.cpp:50-57` | `storeValue (…progress…)` and `triggerAsyncUpdate()` | `setValue (castTag, Id::progress, …)` |
| `CastAppProcessor.cpp:409` | `flush()` in the else branch of `handleAsyncUpdate` | Deleted with its branch |
| `CastView.cpp:97-118` | `ApplicationCommandTarget*`, `getAllCommands (Array&)`, `getCommandInfo (id, info&)` | `CommandTarget* getNextCommandTarget()`, `Array<CommandID> getAllCommands() const`, `CommandInfo getCommandInfo (CommandID) const`, `bool perform (const InvocationInfo&)` |
| `CastModel.cpp:105-106` | `const std::function<String()>&`, `const std::function<Properties (…)>&` | Both become `FixedSizeFunction<Function::pointerCapacity, …>`. `ConfigDocument::getOrCreateFileDocument` takes `const jam::FixedSizeFunction<jam::Function::pointerCapacity, String()>&` (`jam_markdown/document/jam_ConfigDocument.h:82`), the in-house type-erased callable (Layer 1) |
| `Processor.cpp:30`, `Processor.h:72`, `CastAppProcessor.cpp:173,180,185` | `const std::function<juce::Result (…)>&`; the caller lambda with `const juce::File&` and `juce::Result::ok()` | `const FixedSizeFunction<Function::pointerCapacity, Result (const String&, const String&, const File&)>&`. Callers capture one pointer or one `int` (`CastAppProcessor.cpp:180`, `Processor.cpp:145`). In the same step, `CastAppProcessor.cpp:173,185` write `jam::Result::ok()` and `:180` takes `const jam::File&` (Step 7 item 3) |
| `Toolchain.cpp:81,109,115,130` | `WaitableEvent`, `SystemStats::getEnvironmentVariable (…).getIntValue()`, `JUCE_WINDOWS` | The JAM names |
| `BinaryDataWriter:43`, `CastAppProcessor:176`, `Model:5,636`, `Processor:177`, `Sync:570,585,626`, `TemplateDocument:11`, `Validator:675`, `Writer:116,161`, `ZipWriter:10,75`, `main:752,865,951,993` | `loadFileAsString()`, `loadFileAsData (block)` | `loadFileAsString()` after Step 11, `loadFileAsData()` by value |
| `BinaryDataWriter:87`, `IconWriter:53`, `Sync:532,651` | `loadFileAsData (block)`, and a failure when it returns `false` | `createInputStream()` (`jam_File.cpp:1226`). A null stream is the failure, with the same text. Then `readIntoMemoryBlock()`. `loadFileAsData()` gives an empty block for a file that does not open (`jam_File.cpp:1123-1131`), so it hides the failure |
| `Writer.cpp:119,177`, `Processor.cpp:180`, `Sync.cpp:588` | JUCE text write with `newlineText`, which drops each `\r` | `replaceWithText (text, newlineText)` of Layer 5 row 6. The write drops each `\r`, with no copy of the text. `Writer.cpp:119` reaches it through `Document::Writer::toFile (text, file)` (Layer 5), which also creates the parent folder |
| `BinaryDataWriter:46` | `replaceWithText` | `replaceWithText (…).wasOk()`. Its text has no `\r` |
| `Pack.cpp:284`, `Sync.cpp:575`, `ZipWriter.cpp:15` | `replaceWithData (data, size)` returns `bool` | `replaceWithData (block)` returns `Result` (the `const MemoryBlock&` overload of Layer 5). `Sync` writes only when the target is absent or differs. Zero bytes writes an empty file. JUCE deletes the file. The case `sync-empty-file` covers `Sync` |
| `Model:106,476,1016`, `TemplateDocument:9`, `Transforms:139`, `Validator:45,53` | `juce::File::createFileWithoutCheckingPath (text)` | `jam::File { text }` |
| `Sync.cpp:435` | `juce::String::matchesWildcard (…, false)` | `jam::String::matchesWildcard (text, pattern, false)` |
| `Sync.cpp:446,557,748` | `findChildFiles`, first match | `findChildFiles`, then a sort by full path, then the first match. The JAM walk is breadth-first (`jam_File.h:812`) |
| `Transforms.cpp:184-196` | `juce::CharacterFunctions::isLetterOrDigit` on one byte | `Codec::Ascii::isLetterOrDigit` or underscore. SPEC §2.2: neighbours outside `[A-Za-z0-9_]` |
| `Items.cpp:330-348` | `CharPointer_UTF8`, `trimBegin`, `findEndOfWhitespace` | A `string_view` walk with `Codec::Ascii::isWhitespace` |
| `BinaryWriter.cpp:84` | `juce::String::formatted ("{{%d, %d}, {%d, %d}}", …)` | Text of `jam::String` parts with the token `windowBounds` through `jam::String::replacePlaceholder` (`jam_String.h:266`) |
| `BinaryWriter.cpp:72-76`, `main.cpp:1382-1567` | `juce::ArgumentList` | `jam::ArgumentList` |
| `main.cpp:1535-1567` | `runBinary`, `runBinaryArguments` | `BinaryDataWriter::toDirectory (const jam::ArgumentList&)`, called by `main.cpp` and by the bootstrap helper |
| `main.cpp:859,1017,1150,1323,1490` | `ScopedJuceInitialiser_GUI` | Deleted (Part D, with the JUCE link) |
| 19 headers | `JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR` | `JAM_DECLARE_NON_COPYABLE` |
| `BinaryDataWriter:5`, `BinaryWriter:10,300`, `IconWriter:25,36,110`, `Pack:14`, `PropertyListWriter:7,65,91,105`, `Shapes:413`, `TemplateDocument:105`, `Transforms:179`, `ZipWriter:42,51` | `jassert` | `EXPECT` |
| `IconWriter`, `Pack`, `TemplateDocument:99`, `Toolchain:115`, `ZipWriter` | `JUCE_MAC`, `JUCE_WINDOWS` | `JAM_MAC`, `JAM_WINDOWS` |

## Tests

The suite is `test/Source/` (zero JUCE, C++). Step 3 writes the cases before the code of Part A. The reference of each case is the output of the pristine binary `jam/cli-backup/cast` (SHA-256 `7a7c6685d54578377600a9e04a2ec94c93f1860acedbb0b06bb1d4db4f09da98`), not the installed `cast` (Risks item 1). `test/cases.md` holds 82 cases: the 69 of Step 3 of the grand scheme and the 13 rows below without Part F. No Lua test exists or is written (grand scheme ruling 22).

| Case | Input | Expected result |
|---|---|---|
| `format-crlf` | `.md` file with CRLF line ends, `--format` | Bytes of the pristine binary |
| `format-lone-cr` | `.md` file with a lone `\r` in a cell, `--format -i` | Bytes of the pristine binary |
| `format-bom-utf8` | `.md` file with a UTF-8 BOM | Bytes of the pristine binary |
| `format-utf16-le`, `format-utf16-be` | `.md` file in UTF-16 with a BOM | Bytes of the pristine binary |
| `format-windows-1252` | `.md` file with bytes 0x80 to 0xff that are not UTF-8 | Bytes of the pristine binary |
| `generate-crlf-region` | Manifest with a region in a CRLF file | Bytes of the pristine binary |
| `pack-zip-nested` | Folder with subfolders, one empty folder, one executable file, one symbolic link | Entry list with attributes, and entry bytes |
| `pack-zip-link` | `--pack` with a `--link` option | Same |
| `pack-dmg-layout` (macOS) | `--pack` to `.dmg` with `--background` and each layout option | Entry list, and the bytes of `.DS_Store` |
| `sync-nested` | Fixture with nested submodule folders, a binary file, a `.md` file, a CRLF file, an ignore pattern, and a target file whose name differs only in case | Exit code, texts, each written byte |
| `sync-unreadable-file` (macOS) | Source module that declares a symbolic link to an absent file | Text of `failSyncRead`, exit 1, no written file |
| `sync-empty-file` | Source module with a file of zero bytes | Same |
| `icon-macos`, `icon-windows` (Part F) | One 1024 pixel PNG | `.icns` chunk list `icp4 icp5 icp6 ic07 ic08 ic09 ic10` and `.ico` entries 16, 32, 48, 256. Reference: `juce_Icons.cpp:286-302` |
| `icon-missing-image`, `icon-not-square`, `icon-extension` (Part F) | Absent file, PNG of 1024 x 512 pixels, `.txt` output | Fatal text, exit 1, no file |
| `live-cast-bundle` (Part F) | Manifest of `test/bundle/` | `Info.plist` with the keys of `end/Builds/Debug/END_artefacts/JuceLibraryCode/END/Info.plist`, `PkgInfo`, `resources.rc` |

**Rules of a comparison.**

1. The live cases copy 16 live trees (`TreeSnapshot.cpp:6`). Their output follows the state of those trees. Record the baseline from the pristine binary immediately before each comparison, in the same tree state.
2. `--version` prints the commit. Compare at the same HEAD.
3. Archives compare by entry list, attributes and entry bytes. A JAM deflate stream can differ from a zlib stream.
4. A Debug binary prints the framework banner. `Harness::getNormalizedText` removes it (Step 2). The comparison of G6 removes nothing.
5. The terminal view has no case. ARCHITECT's runtime report covers it (G5).

## Validation Gate

Each step is validated by CONDUCTOR before proceeding to the next — against
MANIFESTO.md (BLESSED), NAMES.md, ~/.carol/CODING.md, and the locked PLAN decisions
(no deviation, no scope drift). @Auditor runs ONCE — never per step — after ARCHITECT's
runtime report (or after the final code step and one verification build, under explicit `no gate`).

The gate counts per part. The eight points of grand scheme lines 706 to 715 also apply to each step.

**Builds of one part.** The two verification builds are `cast cast/spell.md --debug`, before and after @Auditor. The installed `cast` runs them: since 2026-12-18 06:33 it is the signed build of the Part A tree, not the pristine binary (Risks item 1). A Debug build does not install. A failed build gives its slot back (CAROL.md, Build), so the compiler errors of a part use no slot. The builds below are more than two. CAROL.md gives them only with ARCHITECT's words `build permission granted`:

1. Part A: the build of the suite program (`test/cast/spell.md`), and the rebuild of `cast` after Step 10 items 1 and 2.
2. Parts B and C: `caroline` in Debug after each `jam_core` change (grand scheme line 751).
3. Part D: the `build.sh` build without signature, the self-build, and `caroline` in Debug. Part E: the `--no-sign` build and the signed build. Part F: the test application.

## Steps

### Part A — Suite gaps, application and terminal view

### Step 1: Correct the grand scheme and the tracker
**Scope:** `jam/PLAN-jam-clean-room-juce.md`, `jam/TODO-jam-clean-room-juce.md`.
**State:** Rows 1 to 17 are written in the grand scheme (for example lines 465, 811, 957, 1014, 1104, 1114, 1124, 1138, 1148) and the part letters are in line 49 and tracker line 93. Row 18 is open.
**Action:** CONDUCTOR writes the rows of "Corrections of the grand scheme", each with both citations. Write the part letters A to F into grand scheme line 49 and tracker line 93. Write the six rows of Layer 5 into the census and the Extend table (gap rule item 3: *"Write it here first."*).
**Inventory:** Layer 5.
**Validation:** Each correction has two citations. No ruling text changes.

### Step 2: Banner and path separator in the harness
**Scope:** `test/Source/Harness.cpp`, `test/Source/Harness.h`.
**State:** Done. `Harness.cpp:86-97` strips the banners, `:113` holds `debugBannerMode`, `:210` joins `PATH` with `searchPathSeparator`; `Main.cpp:43` reads `--debug-banner`.
**Action:**
1. In `getNormalizedText` (`:228-234`), delete each banner: the text from the first `Chars::sgrForeground` (`jam/generated/jam_Core.h:630`) to the end of the row `v0.0.1`. Do this for `stdout` and `stderr`, and only when the caller gives `--debug-banner`. A nested `cast` run sends the banner of its child to the `stdout` of the parent (`test/baseline/lane-debug/stdout`), so `stdout` also carries it. `Main.cpp` reads that argument next to `--record`.
2. In `getEnvironment` (`:177`), use `;` on Windows and `:` on other hosts, as one named constant.
**Inventory:** Pattern row "Suite that takes the binary path".
**Validation:** Without the argument, the harness removes nothing (G6). With it, a pristine run stays equal.

### Step 3: Cases for the gaps
**Scope:** `test/cases.md`, `test/fixtures/`, `test/Source/TreeSnapshot.cpp`, `test/baseline/`.
**State:** Written. `test/cases.md` holds 82 cases (69 + 13); the 13 fixtures and baselines are untracked files; `TreeSnapshot.cpp:76` lists the entries with `unzip -Z -s`. No record shows the two equal runs on the pristine binary: the validation is open.
**Action:**
1. Write the fixtures and the rows of the Tests table, without the rows of Part F.
2. Extend `TreeSnapshot::getArchiveDigest` with the attributes of each zip entry (`/usr/bin/unzip -Z`).
3. Record the baseline from the pristine binary. Run the suite two times on the pristine binary.
**Inventory:** Tests table.
**Validation:** Two runs on the pristine binary are equal. The live trees have no change after a run.

### Step 4: String tokens in the tables
**Scope:** `cast/text.md`, `cast/spell.md`, `cast/files.md`.
**State:** Done. `cast/text.md:84` holds `## tokens`; `cast/spell.md:166-172` writes `text::Tokens`; `cast/files.md` holds `configDirectory`; `CastApplication.cpp` holds no `CAST_HEADLESS` literal.
**Action:**
1. Add the table `## tokens` with the columns `type`, `name`, `value`, `description`, and the alias `@view` = `std::string_view`. Add the output row that writes `text::Tokens`, in the form of `whatdbg/cast/spell.md:194-201`.
2. Add the rows that Part A uses: the home prefix (`CastAppProcessor.cpp:8`), the percent suffix (`CastStyle.cpp:8`), `CAST_DEPTH`, `CAST_COLS`, `CAST_HEADLESS` and its value (`Toolchain.cpp:3-6`), the cursor and bold sequences (`Toolchain.cpp:19,164`). `boldOff` becomes `Chars::sgrReset` (`jam_Core.h:631`).
3. Add `.config` to `cast/files.md` (`CastModel.cpp:21`).
4. Delete the second `CAST_HEADLESS` literal (`CastApplication.cpp:4`).
**Inventory:** Pattern row "Typed string tokens"; Names row "`text::` structs".
**Validation:** One declaration for each text. CONDUCTOR reads the new table against the generated form of `whatdbg`.

### Step 5: Module names
**Scope:** `project-info.md`, `cast/spell.md`, `cast/cmake.cast`.
**State:** Done. No `jam_json`, `jamJson` or `## program user module` in `project-info.md` and `cast/spell.md`; `cast/cmake.cast:105` holds one `:::[list]:::` slot.
**Action:** In `## user module`, delete the row `jam_json` and change `jam_gui` to `jam_gui_basics`. In `## program module`, delete `jamJson` and `jamSubprocess`, and change `jam_gui`. Delete the table `## program user module` and its row at `cast/spell.md:58`. Delete the second module slot of the template (`cast/cmake.cast:109`) in the same change: the authored sources fill the trailing slots (`SPEC.md:751-753`), so a slot with no source moves each earlier list by one. The exemplar with a JUCE link is `end/project-info.md:284-314`.
**Inventory:** Grand scheme line 909.
**Validation:** Each named module is a folder in `jam/`. Part D replaces these tables completely.

### Step 6: CastStyle and CastModel
**Scope:** `Source/CastStyle.{h,cpp}`, `Source/CastModel.{h,cpp}`.
**State:** Done. Zero `juce::` in `CastStyle.{h,cpp}` and `CastModel.{h,cpp}`.
**Action:** Change `Rectangle`, `Justification`, `File` and the second callback as the Call-site table gives. Use the tokens of Step 4. Change the leak macros.
**Inventory:** Type table; Call-site table rows for `CastModel`.
**Validation:** Zero `juce::` in the four files. `getConfigFile` returns `jam::File`.

### Step 7: CastAppProcessor
**Scope:** `Source/CastAppProcessor.{h,cpp}`, `Source/CastApplication.{h,cpp}`.
**State:** Done. Zero `flush()` and zero `storeValue` in `CastAppProcessor.cpp`; zero `juce::` in `CastAppProcessor.h` and `CastApplication.{h,cpp}`. The three lines of item 3 belong to Step 19.
**Action:**
1. Change each `storeValue` and `flush()` group to `Model::setValue`.
2. Change `console.onOutput` to `setValue`. Delete the else branch with `flush()` at `:409`.
3. Change `juce::CommandID`. The map is `jam::Function::Map<jam::CommandID, jam::Function::pointerCapacity, void ()>`. `juce::Result` and `juce::File` at `:173,180,185` move in Step 19, with `Processor`: `result` comes from `Validator::isFormat` (`:164`), and `Processor::format`, `generateOutputs` and `applyToolchainRows` return `juce::Result` and take a `std::function` with `const juce::File&` (`Processor.h:63,71-72`). Both bridges convert in each direction (`jam_Result.h:30,32`, `jam_File.h:612,617`), so a conditional with one JAM and one JUCE operand at `:173` is ill-formed.
**Inventory:** Pattern row "State change on the message thread"; Thread table.
**Validation:** Zero `flush()` calls. Each changed write runs on the message thread, proved by its call chain. `Properties::setValue` asserts the owner thread (`jam_Properties.cpp:1773-1780`). The tracker line of `DEBT-20261216T124200` loses `cast`.

### Step 8: CastView
**Scope:** `Source/CastView.{h,cpp}`.
**State:** Done. Zero `juce::` and zero `ApplicationCommandTarget` in `CastView.{h,cpp}`.
**Action:** Change the base to `jam::CommandTarget` and its four members, as the Call-site table gives. Register with `CommandManager::registerAllCommandsForTarget (CommandTarget*)`. `fileChanged` takes `const jam::File&`.
**Inventory:** API row "Commands".
**Validation:** The view holds no state (MANIFESTO S). The tracker line of `DEBT-20261210T105612` loses `cast`.

### Step 9: Toolchain
**Scope:** `Source/Toolchain.{h,cpp}`.
**State:** Done. Zero `juce::` in `Toolchain.{h,cpp}`; the texts are rows of `## tokens` (`cast/text.md:84`).
**Action:** Change `Result`, `File`, `WaitableEvent`, `SystemStats` and the platform macro. Use the tokens of Step 4.
**Inventory:** Type table.
**Validation:** The text of `failToolchain` and the exit code stay equal.

### Step 10: Compile corrections of Part A
**Scope:** The files that Steps 6 to 9 name, each `Source/` file that the first verification build names, `help/HelpFrames.cpp`.
**State:** The compile corrections are in the working tree. `help/HelpFrames.cpp` uses the JAM types (git diff +10 −23). The Debug binary `Builds/Debug/cast_artefacts/Debug/cast` is from 10:21, after the last source edit (06:20). No record shows a suite run on it. Items 1 and 2 are done: `help/HelpFrames.cpp` is the sibling verbatim, and Step 26 changed line 1 to `#include <jam.h>`. Steps 11 to 23, 25 items 1 and 6, 26, 27 and 29 are written in the working tree (2026-12-18); the build and suite of Step 28 are open.
**Action:** The first verification build gives the compiler errors. Correct each call against the changed JAM call. A file with an error moves to its JAM types completely, and its later step then has no work. Do not add a conversion helper.
1. `help/HelpFrames.cpp` is `whatdbg/help/HelpFrames.cpp:1-68` verbatim. ARCHITECT: *"no need to reinvent the wheel, whatdbg, caroline have the same help page why not just follow verbatim"*. The two siblings differ at one line. `whatdbg/help/HelpFrames.cpp:52` takes the extension from the erase file name (`cast/cmake.cast:253`), so the project gets no other copy of the text `.frame` (MANIFESTO S). Correction of 2026-12-18: the earlier text of this item kept `main`, `ScopedJuceInitialiser_GUI`, a local `frameExtension` and `firstDocumentIndex { 3 }`.
2. One substitution: line 1 is `#include <JuceHeader.h>`. The help target of Part A generates `JuceHeader.h` (`cast/cmake.cast:234`), not `jam.h`. `jam_events` is in the help target (`CMakeLists.txt:328`). Step 26 item 4 writes the line of the sibling.
**Inventory:** The type bridges (`jam_File.h:612,617`, `jam_Result.h:30,32`); Pattern row "Typed string tokens".
**Validation:** Steps 1 to 10 stay at 36 files or fewer. The Debug binary passes the suite with `--debug-banner`, against the baseline of `jam/cli-backup/cast`.

### Step 10.1: Orders of ARCHITECT during Part A (`cast` files)
**Scope:** `cast/cmake.cast`, `project-info.md`, `Source/CastModel.cpp:21`, `Source/CastAppProcessor.cpp:9`.
**State:** Done. The `jam` files and the other projects of the same orders are logged in `whatdbg` Sprint 42 (`whatdbg/carol/SPRINT-LOG.md:135-138,153-166`).
1. ARCHITECT: *"remove cast banner for config. cast is now part of jam. jam can only build with cast. no individual banner for each project, remove all"*. The configure banner and the `banner` row leave `cast/cmake.cast` and `project-info.md`.
2. ARCHITECT: *"fix it"*, for the build blockers of the first verification build. `Source/CastModel.cpp:21` and `Source/CastAppProcessor.cpp:9` use `jam::File::getUserHomeDirectory()`.
**Validation:** `saw find ":::banner:::"` in `cast/cmake.cast` and `saw find "| banner"` in `project-info.md` give no line.

Steps 10.2 and 10.3 of the locked text (grand scheme Steps 13.1 and 17.1) are deleted. `whatdbg` Sprint 42 did and logged them as Stage 2 part B (`whatdbg/carol/SPRINT-LOG.md:119,153-154,176-177`; tracker line 92). Grand scheme line 30: *"No stage does completed work again."*

Then stop: `Implementation complete. Waiting for ARCHITECT runtime report.` ARCHITECT runs the terminal view and `cast --format` in nvim.

### Part B — Byte writers

### Step 11: Text decode in `jam_core`
**Scope:** `jam/jam_core/text/jam_String.{h,cpp}`, `jam/jam_core/streams/jam_InputStream.cpp`, `jam/cast/core.md`, `jam/cast/spell.md`.
**Action:**
1. Read `juce_String.cpp:1963-2022` and `juce_CharacterFunctions.cpp:176` again for the contract. Write new code.
2. Add `String::createStringFromData (Span<const uint8_t>)`. A UTF-16 BOM gives the decode of `Codec::Utf16`. A UTF-8 BOM is skipped. Valid UTF-8 is copied one time. Other bytes are Windows-1252.
3. Add the table `windows1252` (bytes 0x80 to 0x9f, 32 code points) to `jam/cast/core.md`, with the alias form of `@codePoints` (`jam/cast/spell.md:107`). Bytes 0xa0 to 0xff are their own code points.
4. `readEntireStreamAsString` calls the new function.
**Inventory:** Layer 5, row 1. Users: `jam_File.cpp:1138`, `jam_JsonDocument.cpp:37`.
**Validation:** Cases `format-bom-utf8`, `format-utf16-*`, `format-windows-1252`, `format-crlf`. No bounds error for sizes 0, 1, 2 and 3 and for an odd UTF-16 size.

### Step 12: ASCII tests and zip attributes in `jam_core`
**Scope:** `jam/jam_core/text/jam_CodecAscii.h`, `jam/jam_core/text/jam_String.cpp:906`, `jam/jam_core/zip/jam_ZipFile.{h,cpp}`, `jam/jam_core/misc/jam_ArgumentList.{h,cpp}`.
**Action:** Add the members of Layer 5, rows 2, 3 and 5. The old `addEntry` calls the new overload with `zipRegularMode << zipModeShift`, so one body exists. `jam_String.cpp:906` calls `Codec::Ascii::isLetterOrDigit`.
**Inventory:** Layer 5.
**Validation:** The output of the old `addEntry` and of `addFile` does not change. No `erase` and no removed call.

### Step 13: BinaryDataWriter
**Scope:** `Source/BinaryDataWriter.{h,cpp}`, `Source/main.cpp`, `cast/text.md`.
**Action:**
1. Move the source texts of `BinaryDataWriter.h:8-43` into `## tokens`.
2. Change `std::vector<MemoryBlock>` to `jam::Array<MemoryBlock>` (move-only elements, added by move), and the file and stream calls to JAM.
3. Delete `isAsciiDigit` and `isAsciiAlphanumeric` (`.cpp:148-158`). Use `Codec::Ascii::isDigit (char)` and `Codec::Ascii::isLetterOrDigit (char32_t)`.
4. Move the argument processing of `--binary` (`main.cpp:1535-1567`) into `BinaryDataWriter::toDirectory (const jam::ArgumentList&)`. It reads the paths with `getPositionalArguments()` and returns `jam::Result`.
**Inventory:** Storage table row 1; Names row "Build tools named for their output".
**Validation:** Cases `binary-*`. Each text of the generated C++ exists one time.

### Step 14: AliasWriter and BinaryWriter
**Scope:** `Source/AliasWriter.{h,cpp}`, `Source/BinaryWriter.{h,cpp}`, `cast/text.md`.
**Action:**
1. Search `jam_*` for `Bud1` and for an alias record first. Record the result in Layer 6.
2. Move the format codes and the setting names (`AliasWriter.h:152-154`, `BinaryWriter.h:267-316`, `BinaryWriter.cpp:84-127`) into `## tokens`.
3. Change the settings to `HashMap<String, PropertyValue>` with `set` in the author order. An existing key keeps its place, as in `NamedValueSet::set`.
4. Change `getUnicodeUnits` to `Codec::Utf16::setEncoded`.
**Inventory:** Synthesis row "Append to a map in author order".
**Validation:** Cases `pack-dmg`, `pack-dmg-layout`: `.DS_Store` bytes are equal.

### Step 15: PropertyListWriter
**Scope:** `Source/PropertyListWriter.{h,cpp}`.
**Action:** `getPropertyList` takes `const HashMap<String, PropertyValue>&`. One `std::visit` selects the encoding for `bool`, `int`, `double`, `String` and `std::shared_ptr<const jam::MemoryBlock>`. Delete the table of type tests (`.cpp:35-46`). A type that the format does not hold is an `EXPECT_FALSE`.
**Inventory:** Type table row `NamedValueSet`.
**Validation:** The `bplist00` bytes are equal (`pack-dmg-layout`).

### Step 16: ZipWriter and Pack
**Scope:** `Source/ZipWriter.{h,cpp}`, `Source/Pack.{h,cpp}`, `cast/text.md`.
**Action:**
1. `ZipWriter` keeps the choice of entries, names and attributes: `getMode`, `getDosAttributes`, `getAttributes`, `getContent`, `getEntries`, `getEntryName`, `getArchive`, `toFile`. The body of `getArchive` fills one `ZipFile::Builder` and writes it one time with `writeToStream`.
2. Delete the bodies that `ZipFile::Builder` owns: `getChecksum`, `getChecksumTable`, `getEntryFields`, `getPayload`, `addEntry`, `addFileEntry`, `getEndRecord`, and their constants.
3. Pass `Time {}` so that the DOS time is 0 and the DOS date is 0x21 (`jam_ZipFile.cpp:368`).
4. Keep the limits `maxEntryCount` and `maxArchiveSize`.
5. Move the `hdiutil` words (`Pack.cpp:176-183`) into `## tokens`.
**Inventory:** API row "Zip archive"; Layer 5 row 2.
**Validation:** Cases `pack-zip*`. One zip writer exists in the two repositories.

### Step 17: IconWriter
**Scope:** `Source/IconWriter.{h,cpp}`, `cast/text.md`.
**Action:** Read `Info.plist` with the XML document of `jam_core/xml/jam_Xml.h`. Move the literals (`IconWriter.h:94-108`) into `## tokens`. Change the platform macros.
**Inventory:** Type table row `XmlElement`.
**Validation:** Case `pack-dmg` on macOS. The Windows file compiles to the same empty surface as before.

### Step 18: `--pack` and `--binary` lanes
**Scope:** `Source/main.cpp:1382-1567`.
**Action:** Use `jam::ArgumentList` and `jam::Result`. `--binary` calls the function of Step 13. Delete `getPositionalPaths` (`:1382`). `--pack` uses `getPositionalArguments()`.
**Inventory:** API row "Command line".
**Validation:** Cases `pack-*`, `binary-*`, with equal texts and exit codes. Part B passes the suite, and `caroline` builds in Debug. Then stop for the runtime report.

### Part C — Engine

### Step 19: Model, TemplateDocument, Processor
**Scope:** `Source/Model.{h,cpp}`, `Source/TemplateDocument.{h,cpp}`, `Source/Processor.{h,cpp}`, `Source/CastAppProcessor.cpp:173,180,185`, `jam/jam_core/streams/jam_OutputStream.{h,cpp}`, `jam/jam_core/files/jam_File.{h,cpp}`.
**Action:**
1. Add the members of Layer 5, row 6. The existing `writeText` and `replaceWithText` do not change.
2. Change `File`, `Result` and the callback, as the Call-site table gives. Move the date patterns (`TemplateDocument.cpp:139-142`) into a table of `cast/text.md`. The write at `Processor.cpp:180` uses the overload of row 6.
**Inventory:** Layer 5 row 6; Type table; Call-site table.
**Validation:** Cases `format-*`, `live-*`. The existing `writeText` and `replaceWithText` give the same bytes as before.

### Step 20: Sync
**Scope:** `Source/Sync.{h,cpp}`.
**Action:** Change `File`, `Result`, `MemoryBlock`, `Array` and the wildcard call. The reads at `:532` and `:651` use `createInputStream()`, so `failSyncRead` stays. Sort before each first match. The write at `:588` uses the overload of Layer 5 row 6.
**Inventory:** Call-site table rows for `Sync`.
**Validation:** Cases `sync-*`. The result does not depend on the walk order of the file system (MANIFESTO D).

### Step 21: Validator, Writer, Transforms, Items, Shapes
**Scope:** `Source/{Validator,Writer,Transforms}.{h,cpp}`, `Source/Items.cpp`, `Source/Shapes.cpp`.
**Action:** Change `Result`, `File`, `Array` and the character tests. `Writer.cpp:119,177` use the overload of Layer 5 row 6. Correct each `juce::` name in the header prose at the same line.
**Inventory:** Call-site table; Synthesis rows.
**Validation:** Cases `fatal-*`, `live-*`, `format-crlf`, `generate-crlf-region`. Each text of SPEC §10.1 is equal.

### Step 22: The rest of main.cpp
**Scope:** `Source/main.cpp`.
**Action:** Change each `juce::ArgumentList`, `File`, `Result` and `StringArray` of the lanes for format, tables, sync, help and generation. The five `ScopedJuceInitialiser_GUI` scopes stay until Part D, because JUCE is still linked.
**Inventory:** API row "Command line".
**Validation:** `saw find` gives `juce::` only in the five scopes and in `help/HelpFrames.cpp`. Part C passes the suite, and `caroline` builds in Debug. Then stop for the runtime report.

### Part D — Zero JUCE

### Step 23: Project tables
**Scope:** `project-info.md`.
**Action:**
1. Delete the tables `juce module`, `user module` and `program module`. Add `## modules` with 15 of the 16 rows of `caroline/project-info.md:85-100`. Leave out `jam_model_context_protocol`: `cast` has no MCP server.
2. Delete the alias `@juce-path`, the rows `juceTargetFunction`, `juceVersion`, `jucePath`, `documentExtensions`, `binaryDataNamespace`, `needsCurl`, `needsWebBrowser`, `needsWebview2`, `needsStoreKit`, `precompiledHeader`, `presetExtension` and `presetDefault`, and the 10 JUCE macro rows (`:196-202,206-208`).
3. Add the macros `debugConfig` and `releaseConfig` (`caroline/project-info.md:112-124`), and the tables `## help binary` and `## app binary` (`:174-188`).
4. Set `architecture` to `${CAST_HOST_PROCESSOR}` and `buildVersion` to `0.0.1`, as in `caroline` and `whatdbg`. `deploymentTarget` stays `11.0` (`project-info.md:52`), the OS floor (tracker line 9, grand scheme line 842). The two exemplars differ: `caroline/project-info.md:42` is `13.3`, `whatdbg/project-info.md:42` is `12.0`.
5. In `## pack`, set the mac platform to `macOS ${CMAKE_OSX_ARCHITECTURES}` (`whatdbg/project-info.md:228`), because each host now makes a package of its own architecture.
6. Correct the JUCE words in each description.
**Inventory:** Pattern row "Zero-JUCE project tables".
**Validation:** The module tables follow Step 4.1 of the grand scheme. `presetExtension` and `presetDefault` have no user in `Source/` outside the generated `ProjectInfo.h:41-42`.

### Step 24: Manifest and template
**Scope:** `cast/spell.md`, `cast/cmake.cast`, `cast/source.cast`.
**Action:**
1. Move the first output row to the form of `whatdbg/cast/spell.md:70-134`, without the `help modules` rows. Change `@juce` to `@jam`.
2. Delete from the template: `CAST_JUCE_PATH`, `CAST_JUCE_VERSION`, `:::patched-juce:::`, `CAST_CORE_FRAMEWORKS`, `:::juceTargetFunction:::`, `juce_generate_juce_header`, the hand-written precompiled header, `CAST_MODULE_SOURCES`, `juce::juce_recommended_config_flags`, the hand-written FreeType flags, help commands, binary commands and install block, and the fences `module`, `install-directory`, `install-copy`, `install-rename`.
3. Add the slots of `whatdbg/cast/cmake.cast`: `module-libraries`, `console-app`, `app-header`, `help-binary`, `help-frames`, `help-header`, `app-binary`, `install`, `enable_language (OBJC OBJCXX)` on Apple, and `find_package (Threads REQUIRED)`.
4. `cast/source.cast:2` becomes `#include <:::header:::>`.
**Inventory:** Pattern rows for the manifest, the template and the framework header.
**Validation:** No value of a table is in the template. The generated `CMakeLists.txt` has no `juce` word.

### Step 25: Build from nothing
**Scope:** `binary/BinaryDataSource.cpp` (new), `cast/cmake.cast`, `build.sh`.
**Action:**
1. `BinaryDataSource.cpp` holds `main`. It makes a `jam::ArgumentList` and calls `BinaryDataWriter::toDirectory`. It prints a failure to `stderr` and returns 1.
2. The target `${PROJECT_NAME}_BinaryDataSource` compiles that file, `Source/BinaryDataWriter.cpp` and `Source/generated/Generated.cpp`. It links `jam_core` only, because each target compiles its modules again (CODING.md: compile time first).
3. Its framework header is written by `file (CONFIGURE …)` with the name from `:::header:::` and one include of `jam_core`.
4. Before the two `binary-data` blocks, the template sets `CAST_EXECUTABLE` to the path of this target. `find_program` then keeps that value (CMP0125 NEW: *"If a non-cache variable of the specified name exists when the find_...() command is called, its value will be used"*). `jam.cast` does not change.
5. Add a dependency from `${PROJECT_NAME}_HelpDocuments` and `${PROJECT_NAME}_BinaryData` to the target.
6. Add `-DCAST_SIGN=OFF` to the configure line of `build.sh`. `CAST_SIGN` is `ON` by default (`cast/cmake.cast:22`), and a Release build with it signs and installs (`:321-362`, `jam/cast/jam.cast:192`). A machine with no `cast` then runs `Builds/Release/cast cast/spell.md` for the signed lane.
**Inventory:** Names row "Build tools named for their output".
**Validation:** `build.sh` on a copy of the tree, with no `cast` on `PATH`, builds `cast`. The SHA-256 of `~/.local/bin/cast` does not change. The `BinaryData` sources are equal to those of `cast --binary`.

### Step 26: Framework header in the sources
**Scope:** 24 headers of `Source/`, `Source/main.cpp`, `help/HelpFrames.cpp`.
**Action:**
1. Change `#include <JuceHeader.h>` to `#include <jam.h>`.
2. Change the last leak macros and asserts (`Items.h`, `Jobs.h`, `JsonWriter.h`, `Shapes.h`).
3. Delete the five `ScopedJuceInitialiser_GUI` scopes. Nothing replaces them.
4. `help/HelpFrames.cpp:1` becomes `#include <jam.h>`, the line of `whatdbg/help/HelpFrames.cpp:1`. Step 10 item 1 gave the rest of the form.
**Inventory:** API row "Help program".
**Validation:** Grand scheme ruling 20: each source file includes one framework header and no module header.

### Step 27: Help text
**Scope:** `Source/HELP.md`.
**Action:** Correct the JUCE words at `:283`, `:332`, `:809` and `:811`. The examples use `jam::String` and a JAM module name.
**Inventory:** none (text only).
**Validation:** Each example gives the output that the text states. The case `cli-help` is recorded again for this text only, and CONDUCTOR reads its difference.

### Step 28: G3 and G4
**Scope:** `cast`.
**Action:**
1. G3: `saw find` gives no `juce::`, `JUCE_`, `JuceHeader.h`, owning STL container, `std::string`, `std::mutex` and `std::thread` in `Source/`, `help/`, `binary/`, `cast/`, `project-info.md` and `CMakeLists.txt`.
2. G4: build Debug, record the baseline again from the pristine binary, then run the suite with `--debug-banner`.
**Inventory:** Pattern row "Suite that takes the binary path".
**Validation:** No exception: `CastModel.{h,cpp}` and `ConfigDocument::getOrCreateFileDocument` (`jam_markdown/document/jam_ConfigDocument.h:82`) take `FixedSizeFunction`, and no `std::function` is left. `LeakDetector` reports zero leaks. The differences are `cli-help` (Step 27) and the live case of `cast` itself (its tables changed), and no other.

### Step 29: Self-build
**Scope:** `test/Source/Main.cpp`, `test/Source/Harness.{h,cpp}`.
**Action:**
1. Add the argument `--self-build`. The harness copies the live trees to its session folder. It puts the candidate folder first on `PATH` with the real toolchain, and runs the candidate with `cast/spell.md --debug`.
2. Run the suite on the second binary.
3. Compare `jam/generated/` and `CMakeLists.txt` of the copy with the output of the pristine binary.
4. Build `caroline` in Debug with the candidate in the same way.
**Inventory:** Grand scheme Step 20.2 and 20.3.
**Validation:** The second binary passes the suite with one named difference: `cli-version`. The staged copy has no `.git` (`TreeSnapshot.cpp:4`), so `CAST_COMMIT` is empty. Each generated file is equal. The live trees do not change. Then stop for the runtime report.

### Part E — `--sync` names and cutover

### Step 30: Names that `--sync` reads, and the release table
**Scope:** `cast/files.md:18`, `cast/identifiers.md:71`, `cast/text.md:45`, `Source/Sync.cpp:30`, `SPEC.md:43,227-232,1407`, `Source/HELP.md:86`, `test/fixtures/sync-*`, `cast/installer.cast:154`.
**Action:**
1. Change the row `userModulesInfo` to `modulesInfo` with the value `modules.md`, and the text `failSyncInfo`.
2. Change the value of `tokenModule` to `modules`. `Sync.cpp:338,364` are its only users.
3. Rename the fixture manifests and their table. Record the `sync-*` cases again with the candidate.
4. In the release block, replace the row `macOS | universal` with the two rows `arm64` and `x86_64` of `whatdbg/cast/installer.cast:154-155`.
**Inventory:** Grand scheme ruling 18.
**Validation:** Only the `sync-*` cases and the release note of `live-cast` change. The `sync-*` cases change only by the two names. CONDUCTOR reads each difference.

### Step 31: Unsigned Release (G5 and G6)
**Scope:** `cast`.
**Action:** After the runtime report and the audit, build `cast cast/spell.md --no-sign`. Run the suite on `Builds/Release` without `--debug-banner`.
**Inventory:** Pattern row "Suite that takes the binary path".
**Validation:** `stdout`, `stderr` and each byte match, with no text removed. Only the named differences of Steps 27, 28 and 30 exist.

### Step 32: Sign, install, check (G7 and G8)
**Scope:** `cast`, the tracker.
**Action:**
1. On ARCHITECT's word only, run `cast cast/spell.md`.
2. Run the suite one time on `~/.local/bin/cast`.
3. ARCHITECT restarts each MCP client that starts `cast`.
4. Set the tracker lines of Steps 3 and 18 to 21.
**Inventory:** Canary gate G7, G8.
**Validation:** The pristine binary stays in `jam/cli-backup/` until Stage 14 ends (grand scheme line 1135).

### Part F — Icons and application blocks

### Step 33: `cast --icon`
**Scope:** `Source/IconFileWriter.{h,cpp}` (new), `Source/main.cpp`, `cast/identifiers.md`, `cast/text.md`, `SPEC.md` §2.1, new §6.14, §10.1, `Source/HELP.md`, `test/cases.md`, `test/fixtures/icon/`.
**Action:**
1. The command is `cast --icon <output> <image> […]`. It follows the argument rules of `--binary`.
2. The extension of the output selects the format through a `jam::Function::Map`, as `Pack.cpp:16-30`.
3. `.icns`: the word `icns`, the total size, then one chunk for each size: type, big-endian size, PNG bytes. `constexpr` table: 16 `icp4`, 32 `icp5`, 64 `icp6`, 128 `ic07`, 256 `ic08`, 512 `ic09`, 1024 `ic10`.
4. `.ico`: sizes 16, 32, 48, 256. The 256 entry holds PNG bytes. The smaller entries hold a 32-bit bitmap and a mask (`juce_Icons.cpp:286-302`).
5. A size larger than the largest source image is not written. Each size comes from the smallest source that is at least that size, through `Image::rescaled` with high quality.
6. All bytes go into one `MemoryBlock` through one `MemoryOutputStream`. Then one `replaceWithData`.
7. Fatals: `failIconArguments`, `failIconExtension`, `failIconImage`. An absent image, an image that does not decode, and an image that is not square give `failIconImage` before the first write. `Image::rescaled` scales to the exact width and height (`jam/jam_graphics/images/jam_Image.cpp:468`), so a source that is not square would be distorted.
**Inventory:** Pattern row "Byte writer for one file format"; Layer 6 row 1.
**Validation:** Cases `icon-*`. Two runs give the same bytes. The OS opens the two files. SPEC holds the rules before the code exists.

### Step 34: Application blocks
**Scope:** `jam/cast/code.cast`, `jam/cast/jam.cast`.
**Action:**
1. `code.cast`: `[xml]property-list` with `property` rows, and `document-types` with its row block, in the form of `entitlements` (`:430-444`). The keys are those of grand scheme line 1146.
2. `code.cast`: `version-resource` for the Windows resource file, with the fields of `juce_ResourceRc.cpp:49-104`. The version with commas is its own table value, because `cast` has no operation that splits a value (`SPEC.md:1291-1295`).
3. `jam.cast`: `bundle` runs `cast --icon`, adds the icon to the resources, sets `MACOSX_BUNDLE_INFO_PLIST` to the generated file, and adds the `.rc` file on Windows. It writes `Contents/PkgInfo` from the rows `CFBundlePackageType` and `CFBundleSignature`, as the JUCE build does (`JUCEUtils.cmake:793-805`). `gui-app` (`:121-134`) uses it.
4. A key with no row is not written. An empty value is never written.
**Inventory:** Layer 5 row 4; Names row "CMake and code blocks".
**Validation:** No value is in a block. Each `juceaide` command of grand scheme line 1145 has an owner: `property-list` (`plist`), `bundle` (`pkginfo`), `version-resource` (`rcfile`), `cast --icon` (`macicon`, `winicon`). `entitlements`, `binary-data` and `framework-header` already replace `entitlements`, `binarydata` and `header`.

### Step 35: Test application
**Scope:** `test/bundle/{project-info.md,cast/spell.md,cast/cmake.cast,Source/Main.cpp,icon.png}` (new), `test/cases.md`.
**Action:** Write one application on `jam::ApplicationBase` with the tables of `end` for the property list. Add the case `live-cast-bundle`. Build the application one time in Debug.
**Inventory:** Pattern row "Zero-JUCE project tables".
**Validation:** `Contents/Info.plist` has each key of the JUCE build of `end` (12 top-level keys from `CFBundleExecutable` to `CFBundleDocumentTypes`, and the 6 keys of its document type). `Contents/Resources` holds the `.icns` file. Grand scheme Step 23: *"No value is written in a template."* Then stop for the runtime report.

## Audit slices

Each slice has 6 files or fewer. A file that `cast` writes does not count.

| Part | Slices |
|---|---|
| A | 1: `CastAppProcessor`, `CastApplication`, `CastModel` (6). 2: `CastView`, `CastStyle`, `Toolchain` (6). 3: `test/Source/{Harness.h,Harness.cpp,TreeSnapshot.cpp,Main.cpp}`, `help/HelpFrames.cpp` (5). 4: `project-info.md`, `cast/{spell,text,files}.md`, `cast/cmake.cast`, `test/cases.md` (6). The `jam` files and the other projects of Step 10.1 were audited in `whatdbg` Sprint 42 (`whatdbg/carol/SPRINT-LOG.md:139,179`) |
| B | 1: `jam_String`, `jam_InputStream.cpp`, `jam/cast/{core,spell}.md` (5). 2: `jam_CodecAscii.h`, `jam_ZipFile`, `ZipWriter` (5). 3: `BinaryDataWriter`, `main.cpp`, `jam_ArgumentList` (5). 4: `AliasWriter`, `BinaryWriter`, `PropertyListWriter` (6). 5: `Pack`, `IconWriter`, `cast/text.md` (5) |
| C | 1: `Model`, `TemplateDocument`, `Processor` (6). 2: `Sync`, `Validator` (4). 3: `Writer`, `Transforms`, `Items.cpp`, `Shapes.cpp` (6). 4: `main.cpp`, `cast/text.md` (2). 5: `jam_OutputStream`, `jam_File` (4) |
| D | 1: `project-info.md`, `cast/spell.md`, `cast/cmake.cast`, `cast/source.cast`, `build.sh`, `binary/BinaryDataSource.cpp` (6). 2 to 5: the 24 headers, 6 in each slice. 6: `main.cpp`, `help/HelpFrames.cpp`, `HELP.md`, `test/Source/{Main,Harness}` (6) |
| E | 1: `cast/{files,identifiers,text}.md`, `cast/installer.cast`, `Sync.cpp` (5). 2: `SPEC.md`, `HELP.md`, `test/cases.md` (3) |
| F | 1: `IconFileWriter`, `main.cpp`, `SPEC.md`, `HELP.md`, `cast/text.md` (6). 2: `jam/cast/{code,jam}.cast`, `test/bundle/{project-info.md,cast/spell.md,cast/cmake.cast,Source/Main.cpp}` (6). 3: `cast/identifiers.md`, `test/cases.md` (2) |

## Rollback

1. Parts A to D and F install no binary. The installed `cast` is not the pristine binary: a signed Release build of the Part A tree replaced it on 2026-12-18 06:33 (`cast 0.0.1 (96a824c)`, Risks item 1). The pristine binary is `jam/cli-backup/cast`. A failed part changes no tool.
2. A red G8 copies `jam/cli-backup/cast` back to `~/.local/bin/cast` and opens the stage again. Check its SHA-256 first.
3. Repair damaged files from the working tree (CAROL.md, Git). No step proposes a recovery from a commit. The uncommitted changes in `cast/` (`.gitignore`, `cast/cmake.cast`, `cast/spell.md`, `project-info.md`, `test/`) stay.

## Tracker lines

| Part | Lines of `jam/TODO-jam-clean-room-juce.md` (numbers of 2026-12-18, after the deletion of tracker ruling 36) |
|---|---|
| A | 8 (last update), 19 (next), 77 (installed `cast`), 93 (Stage 3 row), 138 (Step 3: 82 cases), 252 (`juce::` count, 82 cases), 394 and 395 (`cast` already left both debt lines). Grand scheme line 48: Stage 2 part B is done (Corrections row 18) |
| B, C | 93, 139 (Step 18), 140 (Step 19), 252 (`juce::` count) |
| D | 93, 139, 140, 141 (Step 20), 252 (count 0) |
| E | 77 (installed binary), 93, 141, 142 (Step 21), 252 |
| F | 93, 143 (Step 22), 144 (Step 23) |

Windows stays open on the tracker for each part, with its exact open items, until a Windows host builds and runs the suite.

## BLESSED Alignment

- **B:** Each buffer has one owner. The five GUI scopes go because nothing needs them. The worker publishes complete members before its flag.
- **L:** `ZipFile::Builder` replaces the second zip writer. No object is split by line count. No module is added for a future need.
- **E (Explicit):** Each text is in a table. Failures return `Result` with the same text.
- **S (SSOT):** One zip writer, one ASCII test, one argument lane for `--binary`, one decode of text bytes.
- **S (Stateless):** `setValue` writes the Model. The manual `flush()` calls go.
- **E (Encapsulation):** A framework gap is corrected in JAM, never in `cast`. Data moves by view. Each writer makes one complete block.
- **D:** Each first match comes from a sorted list. Two runs of the suite give equal bytes.

## Risks / Open Questions

1. The installed `cast` is the signed 06:33 build of the Part A tree: `~/.local/bin/cast`, 14,233,152 bytes, 2026-12-18 06:33:50, `cast 0.0.1 (96a824c)`. The pristine binary is `jam/cli-backup/cast` (17,861,328 bytes, 2026-12-14). Grand scheme Tool safety rule 1 (line 749): *"Keep its installed binary untouched."* Its rollback (line 767) acts only on a red G8. Closed. ARCHITECT: *"just don't install until you run conformance test with no regression, only install afterwards"*. The installed binary stays as it is. No step installs a binary before the suite passes with no regression against the baseline of `jam/cli-backup/cast`. The builds that need the words `build permission granted` are in "Validation Gate".


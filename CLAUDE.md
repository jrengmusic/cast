# CAST — Universal Headless Codegen

**Project ID:** cast
**Repository:** /Users/jreng/Documents/Poems/dev/cast
**Version:** 0.1.0
**Stack:** C++17, JAM framework (zero JUCE)
**Type:** CLI — headless table-driven code generator

---

## Current State

**Last Sprint:** Sprint 21 — cast free from JUCE (Stage 3 parts A to E of `jam/PLAN-jam-clean-room-juce.md`): zero `juce::` / `JUCE_` / `JuceHeader`; `cast --icon`; build from nothing through `binary/BinaryDataSource.cpp`; adversary audit F1 to F91; Debug, unsigned Release and installed signed Release 88 of 88 ✅ (2026-12-19)

**Sprint before:** Sprint 20 — `cast --binary` replaces `juce_add_binary_data` ✅ (2026-12-12)

**Previous Sprint:** Sprint 19 — cast Model, Processor and views on `jam::Model` ✅

**Active Work:** Stage 3 Step 23 (application bundle blocks) and the Windows build are open (`jam/TODO-jam-clean-room-juce.md`). The `cli-version` baseline holds the commit hash `96a824c` and is recorded again with the next build. Open from the release-lane sprint (2026-10-05): the six archetype stubs (`archetype/{cli,app}/{project-info.md,cast/spell.md,cast/signing.md}`) are still to be restored after the `cast INIT.md <dir> --no-format` overwrite incident

**Active ODE:** None

**Active Debt:** One open entry in DEBT.md — DEBT-20260831T021425 (plugin_bootstrap conformance owed, JFS must build with JAM)

---

## Layer Order & Key Directories

### `Source/` — Core Engine & CLI

| File | Purpose | Key Responsibility |
|------|---------|-------------------|
| **main.cpp** | CLI entry point | Lane dispatch: generate, format, tables, `--pack`, `--binary`, `--icon`, `--version`, `--help` |
| **CastApplication.h** | Application | `jam::ApplicationBase` subclass; runs the command line, or the TUI window when input and output are terminals |
| **CastAppProcessor.h, CastModel.h, CastView.h, CastStyle.h** | TUI | Processor, model, view and style of the interactive window |
| **Processor.h** | Orchestrator | Owns Model + TemplateDocument + Writer; `generate()` (validate → write → run `## toolchain` rows), `format()` (canonicalize origin .md files, parallel via Jobs) |
| **Model.h** | Master document | Manifest parse → parallel per-file table parse → splice into ONE MarkdownDocument; value/table/alias resolution |
| **Validator.h** | Manifest + table gates | Structure, source-count (walk-based), address, format, index, hazard fatals |
| **Sync.h** | Sync gates | `isRootsDistinct`, `isInfoPresent`, `isComposedComplete`, `isKernelPresent`, `isPrefixDeclared`, `isSubmoduleListed`, `isCorresponding` — no dependency on Validator.h |
| **Writer.h** | Output rendering | One job per output-file group; write-if-different; failure collection |
| **Shapes.h** | Shape replacements | `:::[list]:::` expansion, bindings, depth indent, row merge law |
| **Items.h** | Item rendering | Source discovery (cells/@address/column/binding), padding law, column-aligned rendering |
| **TemplateDocument.h** | Template pool | One parsed document per `.cast` index row; shape lookup by `@alias:fence` address |
| **Transforms.h** | String transforms | Case/escape/comment framing per extension (`map::commentSyntax`) |
| **Toolchain.h** | Toolchain rows | Runs the `## toolchain` rows as child processes |
| **JsonWriter.h** | Tables request | Tables of one origin file as JSON text |
| **Pack.h, ZipWriter.h, BinaryWriter.h, AliasWriter.h, PropertyListWriter.h** | `--pack` | `zip` and `dmg` archives; the `.DS_Store` image, its Mac alias record and property list |
| **BinaryDataWriter.h** | `--binary` | One C++ header and one C++ source that hold the bytes of the input files |
| **IconWriter.h, IconFileWriter.h** | `--icon` | `icns` and `ico` icon files from square images |
| **Jobs.h** | Thread pool | `Jobs::run (count, perIndex)` parallel dispatch |
| **generated/** | Codegen outputs | Files.h, Generated.h, HashMaps.h, Identifiers.h, ProjectInfo.h, Text.h — cast's own fixpoint outputs |
| **resources/** | cast-output.md, scrollbar.svg | Banner artwork source (markdown fenced code); default flex scrollbar |
| **HELP.md** | Help document | Source of the `--help` frames (`project-info.md` `## help`) |
| **style.css, settings.md, theme.md, parameters.md** | Embedded documents | Stylesheet, keybindings, theme header and TUI parameter schema (`project-info.md` `## binary`) |

### `help/`, `binary/` — Build Tools

| File | Purpose |
|------|---------|
| **help/HelpFrames.cpp** | Writes the `--help` terminal frames from HELP.md at build time (`## help`, `## help binary`) |
| **binary/BinaryDataSource.cpp** | Build-time `BinaryDataWriter::toDirectory` tool that writes the BinaryData sources |

### `cast/` — Metadata, Data Tables & Templates

| File | Purpose |
|------|---------|
| **spell.md** | Generation manifest: outputs, four-column wiring rows (`list | separator | structure | file`); shapes addressed `@code:<fence>` into `../../jam/cast/code.cast`; per-output file documentation wired via `- [description]: @headers:brief` structure bindings into the `## headers` table (`file | brief | description`) |
| **identifiers.md** | Identifier table → generated/Identifiers.h |
| **text.md, comments.md, files.md, banner.md** | Data tables (one table per generated concern) |
| **cmake.cast** | Shared CMakeLists.txt template, wired by cast/spell.md and eve's manifest; also the `gh` fence that writes `gh.cmake` |
| **installer.cast** | Installer templates: `distribution` → `cast/installer/mac/distribution.xml`, `installer` → `cast/installer/win/installer.nsi`, `[no-banner]release` → `RELEASE.md` |
| **installer/resources/** | Installer artwork (placeholders): `background.png`, `background-dark.png` (1240×832 px, 144 dpi), `header.bmp` (150×57, 24-bit), `welcome.bmp` (164×314, 24-bit) |

### Doxygen

| Location | Content |
|----------|---------|
| **docs/xml/** | Generated indices — cast's own `Source/` headers only |
| **docs/tagfile.xml** | Cross-reference tag file |

---

## Key Docs

| Document | Scope | Status |
|----------|-------|--------|
| **SPEC.md** | Normative feature spec (project root) — SPEC is normative; HELP.md is derived and carries no authority | ✅ Current |
| **Source/HELP.md** | Help text rendered by --help, derived from SPEC | ✅ Current |
| **carol/SPRINT-LOG.md** | Cross-session memory: sprint history + active handoff | ✅ Current |
| **DEBT.md** | Inter-sprint ledger | One open entry — plugin_bootstrap conformance |

---

## Build & Environment

**Build System:** CMake + Ninja (via JAM's BuildSetup)

**Key Modules:**
- JAM user modules only, no JUCE module (`project-info.md` `## modules`): `jam_core`, `jam_events`,
  `jam_document`, `jam_markdown`, `jam_graphics`, `jam_data_structures`, `jam_web`, `jam_style`,
  `jam_gui_basics`, `jam_mermaid_diagram`, `jam_markdown_graphics`, `jam_syntax_tree`,
  `jam_terminal`, `jam_tui`, `jam_audio_devices`; every source includes `<jam.h>`

**Runtime:**
- `./cast <manifest>` formats then generates, re-canonicalizing all origin .md files; `cast --format -i <manifest>` formats only, in place; `cast --format <file>` prints canonical text to stdout (clang-format command line); widths live in `cast/.cast-format`
- `## help` names `Source/HELP.md` and the stylesheet that `help/HelpFrames.cpp` renders into the `--help` frames (`## help binary`); `## binary` names the application resources (`Source/resources/cast-output.md`, `style.css`, `settings.md`, `theme.md`, `parameters.md`, `scrollbar.svg`), embedded by `binary/BinaryDataSource.cpp` (`## app binary`)

**Release:**
- `cast cast/spell.md` (default flow) on each host: macOS universal, Windows x64, Windows arm64 (Windows: from the MSVC shell of the host architecture, NSIS + `gh` on PATH)
- Release build: macOS `pkgbuild` → `productbuild` → `productsign` → notarize → staple; Windows makensis signs `cast.exe`, the installer and the uninstaller with the `identityWindows` thumbprint
- Archive: `../Release/cast v<version> <platform>.<format>` (`## pack`; Windows platform word gets `x64` / `arm64` from `CMAKE_CXX_COMPILER_ARCHITECTURE_ID`)
- Last toolchain row `cmake -P gh.cmake`: creates the GitHub release `v<versionString>` of `jrengmusic/cast` with `RELEASE.md` as notes, or uploads with `--clobber` to the existing one
- `RELEASE.md` is generated; its What's New rows live in `project-info.md` `## release notes`

**Doxygen:**
- Read doxygen XML before any C++ file search (use doxygen-protocol skill)
- Zero-warning policy; docs regenerated via JAM build process

**LSP:** Ignore false positives from the JAM module system

---

## Contract & Principles

**Governing Contracts (inherited from ~/.carol/):**
- CAROL.md — Role-based orchestration, ARCHITECT supremacy, evidence-only reasoning
- MANIFESTO.md (global) — BLESSED: Bound, Lean, Explicit, SSOT, Stateless, Encapsulation, Deterministic
- CODING.md (global) — fail-fast, assert on preconditions, no manual flags, debug::Log only
- NAMES.md (global) — semantic names, verb-noun functions, no type encoding

**Project-Specific Principles:**
1. **SSOT:** tables declare each identifier once; all engine outputs reference via Id:: (no magic strings)
2. **Engine Contract:** Constraint scope = column set; one enumeration pass per gate; no duplicate application
3. **Master State:** Parse all files in parallel → splice into ONE MarkdownDocument → validate the master → write-if-different (fixpoint-safe, diff-minimal)
4. **Vocabulary:** No precomputed name-lists — manifest rows are the addresses; validation entry points are `isValid` predicates returning jam::Result; no ad-hoc string parsing outside jam::MarkdownDocument::parse(); optimistic semantics in names
5. **Fragment Naming:** Singular shape names — no "Row" suffix
6. **Engine Reading:** jam::MarkdownDocument::parse() only; no manual line parsing; documents are immutable after construction — provenance (Id::path/Id::line) is stamped at parse, never after
7. **Invariant Ownership:** Validator establishes every invariant once, before Writer runs; downstream rendering trusts unconditionally — no re-checks (MANIFESTO D)

---

## Activation Notes

- Read SPEC.md before changes (determinism contract is non-negotiable; SPEC is normative, HELP.md derived)
- Generated files in Source/generated/ are cast's own fixpoint outputs — regenerate via `./cast cast/spell.md`, never hand-edit
- Doxygen prose is written last (after implementation + audit completes; never during planning or code review)
- Use doxygen-protocol skill before any C++ file/symbol search

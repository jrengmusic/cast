# RFC — Deterministic MCP Server for CAST
Date: 2027-01-01
Status: Ready for CONDUCTOR handoff
Author: CONDUCTOR
Targets: D:/Poems/dev/cast, C:/Users/jreng/.carol/amplifier/registry.mjs, C:/Users/jreng/.carol/claude/hooks/sprint-gate.mjs, D:/Poems/dev/caroline/Source/toolchain.md

## Problem Statement

ARCHITECT asked two questions during the `PLAN-daemon-lifecycle.md` sprint:

> "Would it be much helpful for agents if we add mcp to cast? more efficient tokens usage?"

> "Write RFC in cast repo, from your experience how cast should deterministically have mcp to be used most efficient and most effective"

`cast` is the canonical table reader, formatter, code generator, and build runner across every JAM project (`C:/Users/jreng/.carol/CAST.md:9-19`).
Today `cast` exposes only a CLI and an interactive TUI (`D:/Poems/dev/cast/Source/main.cpp:688-747`).
In `caroline`, `saw`, `ling`, `whatdbg`, and `scout` all run over `stdio` MCP (`D:/Poems/dev/caroline/Source/toolchain.md:11-15`).
`cast` remains the sole in-house tool on raw `subprocess` transport (`D:/Poems/dev/caroline/Source/toolchain.md:9`).

This CLI-only surface creates four deterministic token and correctness costs for agents:

1. **Codegen and build coupling forces manual edits to generated files.**
   `cast <manifest>` always runs default `## toolchain` build rows after code generation (`D:/Poems/dev/cast/SPEC.md:62-65`).
   `CAROL.md` Build blocks `cast` builds during `/goplan` and gated `/go` implementation (`C:/Users/jreng/.carol/claude/hooks/sprint-gate.mjs:108-109`).
   Although `Processor::generateOutputs()` already exists in C++ (`D:/Poems/dev/cast/Source/Processor.cpp:9-17`), no CLI flag or MCP tool exposes it alone.
   During gated sprints, agents read and patch `FOR YOUR EYES ONLY, DO NOT EDIT` outputs by hand (`D:/Poems/dev/caroline/Source/generated/Bimaps.h:14`).
   Hand-editing generated outputs violates `SPEC.md` §2 (`D:/Poems/dev/cast/SPEC.md:45`).
2. **Reading grid tables as raw text wastes tokens and duplicates reader rules.**
   Agents inspect `project-info.md`, `cast/*.md`, and `modules.md` through `saw_read` line ranges.
   Grid borders (`+---+---+`) and cell padding consume 30% to 65% of table bytes.
   Agents must also reconstruct `.cast-format` wrapped cells and `@alias` links mentally (`D:/Poems/dev/cast/SPEC.md:191-212`).
   Read-only subagents (`@Auditor`, `@Librarian`, cloud `@Engineer`) lack `bash_run` (`C:/Users/jreng/.carol/amplifier/registry.mjs:72-88`) and cannot call `cast --tables`.
3. **Unfiltered `--tables` output cannot scale to framework manifests.**
   `cast --tables` emits every table and every row of an input file on one JSON line (`D:/Poems/dev/cast/SPEC.md:128-142`).
   On `D:/Poems/dev/jam/modules.md` (`1,598,353` bytes), a full-file dump overflows MCP frame budgets (`D:/Poems/dev/jam/jam_model_context_protocol/server/jam_ModelContextServer.h:189`).
4. **Raw build logs flood context on clean runs and truncate early errors on failures.**
   `bash_run` returns up to `16,000` trailing characters of raw Ninja and CMake output.
   A clean build (`0` errors, `0` warnings) still injects hundreds of `[n/N]` progress lines into model context.
   A noisy build with many template errors can push the first root-cause diagnostic past the `16,000`-character tail window.

## Research Summary

### 1. Observed Token and Byte Measurements

CONDUCTOR ran `saw count` in `D:/Poems/dev/caroline` across the four Step 9 data files and four generated outputs:

Command:
`saw count cast/bimaps.md cast/files.md cast/identifiers.md project-info.md CMakeLists.txt Source/generated/Bimaps.h Source/generated/Identifiers.h Source/generated/Generated.cpp`

Observed output:
- `cast/bimaps.md`: `174` lines, `4,106` bytes.
- `cast/files.md`: `26` lines, `2,018` bytes.
- `cast/identifiers.md`: `266` lines, `34,138` bytes.
- `project-info.md`: `305` lines, `33,513` bytes.
- `CMakeLists.txt`: `1,171` lines, `64,380` bytes.
- `Source/generated/Bimaps.h`: `335` lines, `11,188` bytes.
- `Source/generated/Identifiers.h`: `288` lines, `25,275` bytes.
- `Source/generated/Generated.cpp`: `1,300` lines, `60,503` bytes.

The four generated files total `3,094` lines and `161,346` bytes (`2.19x` the `73,775` bytes of all four authored files).
Exposing `Processor::generateOutputs()` over MCP eliminates reading and patching all `161,346` bytes during code implementation.

CONDUCTOR ran `saw count modules.md index.md` in `D:/Poems/dev/jam`:
- `index.md`: `181` lines, `21,859` bytes.
- `modules.md`: `11,134` lines, `1,598,353` bytes.

CONDUCTOR ran `cast --tables cast/bimaps.md cast/files.md` in `D:/Poems/dev/caroline`:
- Execution time: `235 ms`, `exitCode: 0`.
- Raw markdown input size: `6,124` bytes (`4,106 + 2,018`).
- Full JSON stdout size: `4,254` bytes (`30.5%` smaller than raw grid text, zero border tokens).
- Scoped `FileConfig` table slice inside that JSON: `206` bytes (`95.0%` smaller than reading `cast/bimaps.md`).

### 2. Existing Engine Capabilities in `cast` and `jam`

1. **Zero new module dependencies.**
   `jam_model_context_protocol` depends on `jam_core`, `jam_events`, `jam_data_structures`, and `jam_terminal` (`D:/Poems/dev/jam/jam_model_context_protocol/jam_model_context_protocol.h:9`).
   `cast/project-info.md` already links all four modules (`D:/Poems/dev/cast/project-info.md:84-97`).
2. **Codegen-without-toolchain already exists.**
   `Processor::generateOutputs (const jam::String& output)` validates the model and writes outputs without running `## toolchain` (`D:/Poems/dev/cast/Source/Processor.cpp:9-17`).
   `Processor::format (const jam::MarkdownWriter&)` canonicalizes all declared origin markdown files in parallel, write-if-different (`D:/Poems/dev/cast/Source/Processor.cpp:80-97`).
3. **AST table serialization already exists.**
   `JsonWriter::getText` walks `Model` blocks and calls `Model::getAuthoredText` (`D:/Poems/dev/cast/Source/JsonWriter.cpp:3-65`).
   It obeys `.cast-format` reflow joining and `@alias` resolution from `Model` (`D:/Poems/dev/cast/SPEC.md:124-141`).
4. **Compiler progress and diagnostic tokenizers already exist.**
   `CastAppProcessor::finishRun()` counts warnings and errors per line via `jam::ConsoleDocument::getDiagnosticCounts` (`D:/Poems/dev/cast/Source/CastAppProcessor.cpp:292-297`).
   `jam::ConsoleDocument::getProgress` extracts `[current/total]` build progress ratios (`D:/Poems/dev/jam/jam_terminal/document/jam_ConsoleDocument.cpp:468-483`).
   `jam::ModelContextServer::sendProgress` streams live progress notifications without adding bytes to the final tool response (`D:/Poems/dev/jam/jam_model_context_protocol/server/jam_ModelContextServer.h:224-227`).
5. **Sibling MCP servers prove two execution patterns.**
   `saw/Source/ToolServer.cpp` runs fast deterministic file work on a single-thread `jam::ThreadPool` (`D:/Poems/dev/saw/Source/ToolServer.cpp:94-169`).
   `scout/Source/ToolServer.cpp` runs long child builds through `jam::StdioClient` per request ID (`D:/Poems/dev/scout/Source/ToolServer.cpp:113-214`).
   Child isolation keeps `stdout` pure for JSON-RPC and kills cancelled builds immediately on `onCancelled` or EOF (`D:/Poems/dev/scout/Source/ToolServer.h:13-21`).
6. **Amplifier subagent tool filtering relies on `readOnlyHint`.**
   `ToolRegistry` assigns `READ_ONLY_ANNOTATIONS` (`readOnlyHint: true`) or `MUTATING_ANNOTATIONS` (`C:/Users/jreng/.carol/amplifier/registry.mjs:7-8, 72-88`).
   Because `saw` exposes only `run`, `registry.mjs` synthesizes `saw_read` in JavaScript (`C:/Users/jreng/.carol/amplifier/registry.mjs:79-88`).
   Declaring read-only tools directly in `cast` avoids JavaScript proxy synthesis.

## Principles and Rationale

### Mapping to BLESSED (`MANIFESTO.md`)

- **Bound (`B`):**
  In-process table reads and codegen run on one worker thread with explicit working-directory paths, never mutating process-wide `cwd`.
  Toolchain builds run in isolated `cast` child processes (`CAST_HEADLESS=1`) owned by `Run` objects (`D:/Poems/dev/scout/Source/ToolServer.h:61-125`).
  Erasing a `Run` on `notifications/cancelled` or `onInputClosed` terminates the build process tree deterministically.
- **Lean (`L`):**
  `cast --mcp` adds zero generation rules and zero duplicate parsers (`D:/Poems/dev/cast/SPEC.md:30-35`).
  It routes directly to `Processor`, `JsonWriter`, `Sync`, `Pack`, `BinaryDataWriter`, `IconFileWriter`, and child `cast` toolchain runs.
- **Explicit (`E`):**
  Every MCP call requires absolute file or directory paths (`D:/Poems/dev/scout/Source/ToolServer.cpp:113`).
  Separating read-only `tables`, deterministic `generate` (no `## toolchain`), and `build` (`## toolchain`) makes side effects explicit at the schema boundary.
- **Single Source of Truth (`S`):**
  Agents edit `cast/*.md` and `project-info.md` only, then invoke `generate` to materialize `CMakeLists.txt` and `Source/generated/*`.
  Agents never hand-edit bannered outputs (`D:/Poems/dev/cast/SPEC.md:45`).
  Agents query tables through `cast`'s own `Model` reader instead of re-parsing ASCII grid borders in prompts.
- **Stateless (`S`):**
  `ToolServer` caches zero parsed `Model` state across calls.
  Every call parses fresh disk bytes, matching CLI determinism (`D:/Poems/dev/cast/SPEC.md:567-573`).
- **Encapsulation (`E`):**
  `ModelContextServer` owns JSON-RPC framing and JSON Schema 2020-12 validation (`D:/Poems/dev/jam/jam_model_context_protocol/server/jam_ModelContextServer.h:35-48`).
  `Processor` and `Validator` own CAST semantics (`D:/Poems/dev/cast/SPEC.md:656-662`).
- **Deterministic (`D`):**
  Write-if-different semantics report the exact list of changed files; a second `generate` call produces zero writes (`D:/Poems/dev/cast/SPEC.md:571`).

### Considered and Rejected Designs

1. **Rejected — Stateful in-memory `Model` daemon for `cast` (Violates MANIFESTO `S` Stateless and `L` Lean / YAGNI).**
   `cast --tables` parses and serializes two files in `235 ms` cold.
   Caching `Model` trees with `FileWatcher` adds shadow state that can drift from `saw_run` atomic file swaps.
   `cast --mcp` stays a stateless `stdio` server like `saw --mcp` and `scout --mcp`.
2. **Rejected — Editing markdown table cells via custom MCP mutation verbs (Violates MANIFESTO `S` SSOT and `E` Encapsulation).**
   `saw_run` already owns two-gate atomic text transactions, SHA-256 verification, and `undo <tx-id>` (`D:/Poems/dev/saw/Source/tools.json:9`).
   Adding a second file-mutation stack inside `cast` duplicates `saw` without undo history.
   Agents edit markdown rows with `saw_run`, then format and generate atomically with `cast`.
3. **Rejected — Streaming full raw Ninja stdout on clean builds (Violates MANIFESTO `L` Lean).**
   Returning `16,000` characters of `[n/N]` compile lines when `exitCode == 0`, `warningCount == 0`, and `errorCount == 0` wastes ~4,000 tokens per build.
   Live progress belongs on `ModelContextServer::sendProgress`; final `structuredContent` carries counts and verbatim diagnostics only.

### Deterministic High-Efficiency Agent Workflow with `cast --mcp`

1. **Inspect schema or manifest rows (`cast_tables`, read-only):**
   Query `{ "files": ["D:/Poems/dev/caroline/cast/bimaps.md"], "table": "FileConfig" }`.
   Receive `206` bytes of resolved JSON rows instead of reading `174` lines of raw grid markdown.
   Query `{ "files": ["D:/Poems/dev/jam/modules.md"], "table": "submodule", "column": "path", "match": "jam_Daemon" }` in ~300 bytes instead of paging `1.59 MB`.
2. **Edit data rows (`saw_run`):**
   Insert unaligned row `| daemon | 3 | \`daemon\` |` via two-gate `saw_run`.
3. **Format, validate, and regenerate outputs (`cast_generate`, no build slot consumed):**
   Call `{ "manifest": "D:/Poems/dev/caroline/cast/spell.md" }`.
   `cast` validates all `SPEC.md` §10.1 rules, aligns `cast/*.md` in place, and rewrites `Source/generated/*` and `CMakeLists.txt` write-if-different.
   Reply lists `writtenFiles` in ~40 tokens (`0` lines of generated C++ or CMake ever read by the agent).
4. **Final verification build (`cast_build`, phase-gated by `sprint-gate.mjs`):**
   Call `{ "manifest": "D:/Poems/dev/caroline/cast/spell.md" }`.
   Clean build returns `{ "exitCode": 0, "warningCount": 0, "errorCount": 0 }` in ~35 tokens.
   Failing or warning build returns `{ "exitCode": 1, "warningCount": 0, "errorCount": 2, "diagnostics": "..." }` with full verbatim compiler lines.

## Scaffold

### 1. `Source/tools.json` (3-Tool Capability-Split Schema)

```json
{
  "instructions": "CAST (Codegen Annotated Source of Truth) reads markdown data tables, formats canonical grid/pipe tables, generates declared project outputs, synchronizes framework kernels, and runs project toolchains.\n\nTools:\n- tables (read-only): parse markdown tables with .cast-format column joining and @alias resolution; filter by table, column, match, columns, and limit.\n- generate (codegen/format/sync, no compiler build): format markdown in place, validate SPEC §10.1 fatals, and write declared generated outputs (or run --sync / --binary / --icon / --pack) without running ## toolchain rows.\n- build (toolchain execution): run format, codegen, and selected ## toolchain rows in a headless child cast process, streaming live progress and returning diagnostic counts plus verbatim warnings and errors.",
  "tools": [
    {
      "name": "tables",
      "title": "Read CAST markdown tables as filtered JSON",
      "description": "Parses one or more markdown files with the CAST reader (.cast-format reflow joining and file-local @alias resolution) and returns structured JSON tables. Mutates zero files and runs zero toolchain commands.",
      "inputSchema": {
        "type": "object",
        "properties": {
          "files": {
            "type": "array",
            "items": { "type": "string" },
            "minItems": 1,
            "description": "Absolute paths of markdown files to read."
          },
          "styleFile": {
            "type": "string",
            "description": "Optional absolute path of an explicit style file."
          },
          "table": {
            "type": "string",
            "description": "Optional exact ## heading name to filter tables."
          },
          "column": {
            "type": "string",
            "description": "Optional column name for row filtering."
          },
          "value": {
            "type": "string",
            "description": "Optional byte-exact cell value matched against column."
          },
          "match": {
            "type": "string",
            "description": "Optional case-insensitive substring matched against column (or any column when column is omitted)."
          },
          "columns": {
            "type": "array",
            "items": { "type": "string" },
            "description": "Optional subset of column names to project per row."
          },
          "limit": {
            "type": "integer",
            "minimum": 1,
            "description": "Optional maximum number of matching rows per table."
          }
        },
        "required": ["files"],
        "additionalProperties": false
      }
    },
    {
      "name": "generate",
      "title": "Format CAST tables and generate declared outputs without building",
      "description": "Validates CAST inputs against SPEC §10.1, formats declared markdown files in place (unless skipFormat is true), and writes declared generated files write-if-different via Processor::generateOutputs(), without running ## toolchain build rows. Also supports formatOnly on arbitrary markdown files and syncRoot -> targetRoot kernel sync.",
      "inputSchema": {
        "type": "object",
        "properties": {
          "manifest": {
            "type": "string",
            "description": "Absolute path to spell.md for manifest format + codegen."
          },
          "files": {
            "type": "array",
            "items": { "type": "string" },
            "minItems": 1,
            "description": "Absolute markdown file paths when running formatOnly without a manifest."
          },
          "formatOnly": {
            "type": "boolean",
            "description": "When true, format in place only and skip output generation."
          },
          "skipFormat": {
            "type": "boolean",
            "description": "When true, generate outputs without formatting origin markdown files."
          },
          "outputDirectory": {
            "type": "string",
            "description": "Optional output directory override relative to manifest directory."
          },
          "lineWrap": {
            "type": "integer",
            "minimum": 1,
            "description": "Optional line-wrap override."
          },
          "styleFile": {
            "type": "string",
            "description": "Optional absolute style file override."
          },
          "sourceRoot": {
            "type": "string",
            "description": "Absolute source framework root for --sync mode."
          },
          "targetRoot": {
            "type": "string",
            "description": "Absolute target framework root for --sync mode."
          }
        },
        "additionalProperties": false
      }
    },
    {
      "name": "build",
      "title": "Run CAST codegen and ## toolchain build rows",
      "description": "Runs cast <manifest> [--<toolchain>] in an isolated headless child process. Streams live [n/N] progress via notifications/progress and returns {exitCode, warningCount, errorCount, diagnostics}. On a clean build (exitCode 0, 0 warnings, 0 errors), omits raw build log chatter unless includeOutput is true.",
      "inputSchema": {
        "type": "object",
        "properties": {
          "manifest": {
            "type": "string",
            "description": "Absolute path to spell.md."
          },
          "toolchain": {
            "type": "string",
            "description": "Optional ## toolchain argument selector (for example \"debug\" or \"no-sign\"). Empty runs default rows."
          },
          "skipFormat": {
            "type": "boolean",
            "description": "When true, pass --no-format (valid only when toolchain is empty)."
          },
          "includeOutput": {
            "type": "boolean",
            "description": "When true, include bounded full stdout/stderr even when warningCount and errorCount are zero."
          }
        },
        "required": ["manifest"],
        "additionalProperties": false
      }
    }
  ]
}
```

### 2. `Source/ToolServer.h` (Real JAM C++17 Structure)

```cpp
#pragma once
#include <jam.h>
#include "generated/Generated.h"
#include "Processor.h"
#include "Sync.h"

class ToolServer : public jam::ApplicationBase,
                   private jam::Properties::Listener,
                   private jam::AsyncUpdater
{
public:
    ToolServer();
    ~ToolServer() override;

    const jam::String getApplicationName() override;
    const jam::String getApplicationVersion() override;
    bool moreThanOneInstanceAllowed() override;
    void initialise (const jam::String& commandLine) override;
    void shutdown() override;

private:
    struct BuildRun
    {
        BuildRun (jam::Model& newModel, const jam::String& newRequestId, bool shouldIncludeOutput);
        ~BuildRun();

        jam::Properties row { jam::Identifier::toType (Id::build) };
        jam::Parameters parameters;
        const int numMessagesSlot { parameters.addInt (Id::build, Id::numMessages, 0) };
        const int exitCodeSlot { parameters.addInt (Id::build, Id::exitCode, 0) };
        const int isOpenSlot { parameters.addInt (Id::build, Id::isOpen, 1) };
        const bool includeOutput { false };
        int32_t warningCount { 0 };
        int32_t errorCount { 0 };
        jam::String activeStep {};
        jam::String partialLine {};
        jam::MemoryBlock fullCapture {};
        jam::MemoryBlock diagnosticCapture {};
        jam::Parameters::Attachment numMessagesAttachment;
        jam::Parameters::Attachment isOpenAttachment;
        jam::StdioClient client;

        JAM_DECLARE_NON_COPYABLE (BuildRun)
    };

    void runTables (const jam::String& requestId,
                    const jam::JsonDocument& document,
                    const jam::Document::Element& arguments);
    void runGenerate (const jam::String& requestId,
                      const jam::JsonDocument& document,
                      const jam::Document::Element& arguments);
    void runBuild (const jam::String& requestId,
                   const jam::JsonDocument& document,
                   const jam::Document::Element& arguments);
    void appendBuildOutput (BuildRun& run);
    void consumeBuildLine (BuildRun& run, const jam::String& requestId, std::string_view line);
    void propertyChanged (jam::Properties& tree, const jam::Identifier& property) override;
    void handleAsyncUpdate() override;

    static constexpr int bufferSize { 1 << 20 };
    static constexpr double maximumPeriodMilliseconds { 0.0 };

    jam::Model model { Id::cast };
    jam::ModelContextServer server { BinaryData::getString (files::castTools),
                                     ProjectInfo::projectName,
                                     ProjectInfo::versionString };
    jam::HashMap<jam::String, std::unique_ptr<BuildRun>> builds;
    jam::Owner<BuildRun> closedBuilds;

    JAM_DECLARE_NON_COPYABLE (ToolServer)
};
```

### 3. Diagnostic Line Extraction Pattern for `ToolServer.cpp`

```cpp
void ToolServer::consumeBuildLine (BuildRun& run, const jam::String& requestId, std::string_view line)
{
    if (line.rfind (jam::ConsoleDocument::promptPrefix, 0) == 0)
        run.activeStep = jam::String { line.substr (jam::ConsoleDocument::promptPrefix.size()) };

    if (const auto ratio { jam::ConsoleDocument::getProgress (line) }; ratio.has_value())
        server.sendProgress (requestId, static_cast<double> (ratio.value()), 1.0, line);

    const auto [warnings, errors] { jam::ConsoleDocument::getDiagnosticCounts (line) };
    run.warningCount += warnings;
    run.errorCount += errors;

    if (warnings > 0 or errors > 0)
    {
        if (run.activeStep.isNotEmpty())
        {
            run.diagnosticCapture.append (run.activeStep.data(), run.activeStep.size());
            run.diagnosticCapture.append ("\n", 1);
            run.activeStep.clear();
        }

        run.diagnosticCapture.append (line.data(), line.size());
        run.diagnosticCapture.append ("\n", 1);
    }
}
```

## BLESSED Compliance Checklist

- [x] Bounds — `ToolServer` runs in `File::getTempDirectory()`, requires absolute input paths, and isolates child `build` processes inside RAII `BuildRun` owners (`D:/Poems/dev/scout/Source/ToolServer.h:61-125`).
- [x] Lean — Reuses `jam::ModelContextServer`, `Processor::generateOutputs`, `Processor::format`, `JsonWriter`, `Sync`, and `jam::ConsoleDocument` with zero new dependencies.
- [x] Explicit — Splits read-only `tables`, non-toolchain `generate`, and toolchain `build` into distinct schemas with explicit MCP annotations.
- [x] SSOT — Eliminates manual edits to bannered outputs (`CMakeLists.txt`, `Source/generated/*`) and eliminates prompt-level grid-table re-parsing.
- [x] Stateless — Holds zero cached `Model` ASTs across requests; every call reads disk truth and writes write-if-different.
- [x] Encapsulation — `ModelContextServer` owns JSON-RPC transport; `Validator` and `Processor` own `SPEC.md` §10.1 invariants.
- [x] Deterministic — Identical inputs yield identical generated bytes, identical `writtenFiles` lists, and identical diagnostic counts.

## Open Questions

1. **MCP Tool Surface Topology (ARCHITECT settles):**
   - **Option A (Recommended — MANIFESTO `E` Explicit and `B` Bound):** Expose three tools (`tables`, `generate`, `build`) directly from `cast --mcp`. `tables` carries `readOnlyHint: true` for read-only subagents (`C:/Users/jreng/.carol/amplifier/registry.mjs:72`), `generate` runs format/codegen/sync without `## toolchain`, and `build` runs `## toolchain` under `sprint-gate.mjs` build slots (`C:/Users/jreng/.carol/claude/hooks/sprint-gate.mjs:108`).
   - **Option B:** Expose one CLI-mirror `run` tool (`arguments`, `directory`) matching `saw/Source/tools.json:9`, and synthesize `cast_tables`, `cast_generate`, and `cast_build` wrappers in `amplifier/registry.mjs:79-88`.
   - **Option C:** Expose two tools: `tables` (read-only) and `run` (all mutating and build modes).
2. **CLI Parity Flag for `Processor::generateOutputs()` (ARCHITECT settles):**
   - **Option A (Recommended — MANIFESTO `S` SSOT):** Add a CLI flag in `SPEC.md` §2.1 (for example `cast <manifest> --generate` or `--no-toolchain`) that runs `format()` + `generateOutputs()` without `## toolchain`, so CLI, `CMake`, and `cast --mcp` share 1:1 behavior (`D:/Poems/dev/cast/Source/Processor.cpp:9-17`).
   - **Option B:** Keep `SPEC.md` §2.1 CLI grammar unchanged and invoke `Processor::generateOutputs()` in-process from `ToolServer::runGenerate()` only.
3. **Query Filtering Inside `tables` / `JsonWriter` (ARCHITECT settles):**
   - **Option A (Recommended — MANIFESTO `L` Lean):** Support optional `table`, `column`, `value` / `match`, `columns`, and `limit` filters directly in `cast` so querying `D:/Poems/dev/jam/modules.md` (`1.59 MB`) returns only matched rows in one IPC hop.
   - **Option B:** Filter by `table` heading name only in `cast`, and leave row/column projection to `saw json`.
4. **Clean-Build Output Policy on `build` (ARCHITECT settles):**
   - **Option A (Recommended — MANIFESTO `L` Lean):** Omit raw Ninja/CMake stdout when `exitCode == 0 and warningCount == 0 and errorCount == 0` (unless `includeOutput: true`), and return full verbatim diagnostic blocks with surrounding context lines whenever `exitCode != 0 or warningCount > 0 or errorCount > 0`.
   - **Option B:** Always return full stdout/stderr capped at `jam::Subprocess::byteCap`, matching `scout/Source/ToolServer.cpp:166`.
5. **CAROL Sprint-Gate Treatment of `cast_generate` and `caroline` `toolchain.md` Migration (ARCHITECT settles):**
   - **Option A (Recommended — `SPEC.md:45` and `CAROL.md` Build):** Permit `cast_generate` (markdown format + `Processor::generateOutputs()`, zero compiler invocations) during `/go` implementation so agents never hand-edit `FOR YOUR EYES ONLY` files, keep `cast_build` gated by the two-slot verification rule in `sprint-gate.mjs:108`, and switch `cast` from `subprocess` to `stdio` (`%%tool%% --mcp`) in `D:/Poems/dev/caroline/Source/toolchain.md:9`.
   - **Option B:** Gate both `cast_generate` and `cast_build` under `BUILD_SLOT_GATE` and allow only `cast_tables` + `formatOnly` before final verification.

## Handoff Notes

- **Dependencies:** `cast/project-info.md:84-97` already includes `jam_core`, `jam_events`, `jam_data_structures`, and `jam_terminal`. Add `jam_model_context_protocol` to `## modules` in `D:/Poems/dev/cast/project-info.md` and `Source/tools.json` to `## binary`.
- **Working Directory Discipline:** `ToolServer::initialise()` must call `jam::File::getTempDirectory().setAsCurrentWorkingDirectory()` on startup (`D:/Poems/dev/jam/PLAN-daemon-lifecycle.md` Step 1/7/9) so persistent `cast --mcp` processes spawned by Amplifier or `caroline` never hold directory locks on project folders on Windows.
- **Writer Mutation Tracking:** `Writer::toFile` and `Processor::writeOriginIfChanged` (`D:/Poems/dev/cast/Source/Processor.cpp:128-140`) already compare `canonical.compare (current) != 0` before writing; recording each written path gives `cast_generate` its exact `writtenFiles` array with zero extra disk reads.
- **Cross-Repo Consumers After `cast` Ships `--mcp`:**
  1. `MACHINIST` adds `{ name: 'cast', command: 'cast', args: ['--mcp'], required: true }` to `C:/Users/jreng/.carol/amplifier/registry.mjs:47` (marking `cast_tables` with `READ_ONLY_ANNOTATIONS`) and updates `C:/Users/jreng/.carol/claude/hooks/sprint-gate.mjs` and `saw-gate.mjs`.
  2. `CONDUCTOR` updates `D:/Poems/dev/caroline/Source/toolchain.md:9` from `subprocess` to `stdio` (`%%tool%% --mcp`, `unload = 0` for `tables`/`generate`, `unload = 1` for `build`).

# PLAN: TextEditor Event-Driven Scroll, Mode Entry, and VISUAL Drag Auto-Scroll

**RFC:** none — objective from ARCHITECT prompt
**Date:** 2026-12-06
**BLESSED Compliance:** verified
**Language Constraints:** C++17 / JUCE + JAM (`LANGUAGE.md` C++/JUCE: one object, one translation unit; 30 lines/function and 3 branches/switch apply unchanged)

## Overview
Make `TextEditor` scrolling event-driven from `state` (`Id::scrollPosition`) so user scroll always wins. Fix `setViewToBounds` fractional-row upward drift, replace manual VISUAL drag cursor-scroll jumps with JUCE `Viewport::autoScroll` + `Component::beginDragAutoRepeat` edge scrolling, prevent history/live updates from shrinking `content` before layout or clobbering scrolled-up views, and ensure `TERMINAL` -> `NORMAL` always starts at the bottom.

## Language / Framework Constraints
- **One object, one translation unit (`LANGUAGE.md`):** All `TextEditor` changes stay in `jam_TextEditor.h` and `jam_TextEditor.cpp`; identifier additions go through `jam/cast/gui.md` (`cast` codegen into `jam/generated/jam_Gui.h`).
- **Use JUCE API fully (`CODING.md`):** Use `juce::Viewport::autoScroll()` and `juce::Component::beginDragAutoRepeat()` instead of hand-rolled drag timers or manual edge-scroll math.
- **Zero manual boolean flags (`CODING.md`):** Track scroll position via `state` (`Id::scrollPosition`) and mode transitions cleanly without ad-hoc boolean guard flags.

## Framework Inventory

### 1. API
| Need | Module | API | Source | Step |
|---|---|---|---|---|
| Edge auto-scroll during drag | `juce_gui_basics` | `juce::Viewport::autoScroll (int mouseX, int mouseY, int distanceFromEdge, int maximumSpeed)` | `juce_Viewport.h:143` | Step 3 |
| Auto-repeat `mouseDrag` while held at edge | `juce_gui_basics` | `juce::Component::beginDragAutoRepeat (int millisecondsBetweenCallbacks)` | `juce_Viewport.h:132` | Step 3 |
| Eased wheel scroll state | `jam_gui` | `jam::Viewport::isScrolling()` | `jam_Viewport.h:76`, `jam_Viewport.cpp:237-240` | Step 2, Step 4 |
| ValueTree property dispatch | `jam_gui` | `TextEditor::valueTreePropertyChanged`, `jam::Function::Map` | `jam_TextEditor.cpp:1512-1593` | Step 2, Step 5 |
| Sync ValueTree without re-entry | `juce_data_structures` | `juce::ValueTree::setPropertyExcludingListener` | `jam_TextEditor.cpp:3060-3061` | Step 2, Step 3 |
| Cursor visibility clamping | `jam_gui` | `TextEditor::setViewToBounds (juce::Rectangle<float>)` | `jam_TextEditor.cpp:3030-3036` | Step 2 |
| Block swap and layout pipeline | `jam_gui` | `TextEditor::addBlocks()`, `setJobs()`, `setNextBlock()`, `removeHeadBlocks()` | `jam_TextEditor.cpp:1626-1656, 1756-1784, 1888-1944, 2074-2146` | Step 4 |
| Mode entry dispatch | `jam_gui` | `TextEditor::modeEntries`, `registerMode()`, `setCursorToTerminal()`, `setCursorToView()` | `jam_TextEditor.cpp:1168-1240, 1533-1548, 1873-1881, 2032-2037` | Step 5 |
| GUI identifier vocabulary | `jam_gui` | `jam/cast/gui.md` -> `jam/generated/jam_Gui.h` | `jam/cast/gui.md:20-97` | Step 1 |

### 2. Pattern usage
| Pattern | Exemplar | Use sites | Step |
|---|---|---|---|
| `Function::Map` ValueTree property dispatch | `jam_TextEditor.cpp:1514-1593` | `Id::mode`, `Id::cursorLine`, `Id::cursorColumn`, `Id::alternateScreen` | Step 2 |
| `setPropertyExcludingListener` to avoid feedback loops | `jam_TextEditor.cpp:3060-3062` | `setCursor()`, `removeHeadBlocks()`, `addBlock()` | Step 2, Step 3 |
| `cast` table-driven `@id` generation | `jam/cast/gui.md:87-96` | `Id::scrollStep`, `Id::scrollUp`, `Id::scrollDown`, `Id::scrollDocumentEnd` | Step 1 |
| `modeEntries` per-mode entry callback | `jam_TextEditor.cpp:1168-1240` | `normal`, `terminal`, `visual`, `reader` | Step 5 |

### 3. Names
| Family | Members | Intent | Step |
|---|---|---|---|
| `Id::scroll*` (`jam/cast/gui.md:87-96`) | `scrollDocumentEnd`, `scrollDocumentStart`, `scrollDown`, `scrollDuration`, `scrollDurationRange`, `scrollEasing`, `scrollHalfPageDown`, `scrollHalfPageUp`, `scrollStep`, `scrollUp`, **`scrollPosition`** | Vertical scroll position property in `TextEditor::state` | Step 1, Step 2 |
| `Id::cursor*` (`jam/cast/gui.md:33-35`) | `cursorColumn`, `cursorLine`, `cursorWantedColumn` | Caret coordinates in `TextEditor::state` | Step 2, Step 3 |
| `setViewTo*` (`jam_TextEditor.h`) | `setViewToEnd()`, `setViewToBounds()`, `setViewToRow()` | Programmatic viewport positioning | Step 2, Step 4, Step 5 |

### 4. Synthesis
| Rule | Established form | Exemplar |
|---|---|---|
| No `if/else` chains for property dispatch | `jam::Function::Map<juce::Identifier, ...>` | `jam_TextEditor.cpp:1517-1592` |
| Positive checks only, no bail-out guards | `if (condition) { ... }` | `jam_TextEditor.cpp:1875, 1913, 2124` |
| Constants over magic numbers | `static constexpr` in anonymous/local scope | `jam_TextEditor.cpp:5-10, 2942` |
| Use JUCE API fully | `viewport.autoScroll(...)`, `content.beginDragAutoRepeat(...)` | `juce_Viewport.h:132, 143` |
| No comments or Doxygen pre-audit | Code only until post-audit Housekeeper pass | `CAROL.md` Code Hygiene |

### 5. Absence
| Need | Query | Result |
|---|---|---|
| Existing `autoScroll` helper in `jam_gui` | `ling` `workspaceSymbol("autoScroll")` | `[]` — use `juce::Viewport::autoScroll` directly |
| Existing `scrollPosition` identifier in `jam/cast/` | `saw find --include *.md -r "(scroll\|cursor\|caret\|view)" ../jam/cast` | No `scrollPosition` row — add to `jam/cast/gui.md` in Step 1 |

## Validation Gate
Each step is validated by CONDUCTOR before proceeding to the next — against
MANIFESTO.md (BLESSED), NAMES.md, ~/.carol/CODING.md, and the locked PLAN decisions
(no deviation, no scope drift). @Auditor runs ONCE — never per step — after ARCHITECT's
runtime report (or after the final code step and one verification build, under explicit `no gate`).

## Steps

### Step 1: Add `Id::scrollPosition` identifier in `jam/cast/gui.md`
**Scope:** `../jam/cast/gui.md`, `../jam/generated/jam_Gui.h` (regenerated via `cast`)
**Action:** Add `@id | scrollPosition | \`scrollPosition\` | Vertical viewport scroll position in pixels.` in alphabetical order inside `## identifiers` in `../jam/cast/gui.md` (next to `scrollHalfPageUp`/`scrollStep`), then regenerate `../jam/generated/jam_Gui.h`.
**Inventory:** `jam/cast/gui.md:87-96` (`Id::scroll*` family), `cast` codegen pattern.
**Validation:** Confirm `Id::scrollPosition` appears in `../jam/cast/gui.md` and `../jam/generated/jam_Gui.h`, alphabetically ordered, matching the `scroll*` name family (`NAMES.md` Rule 5).

### Step 2: Drive scroll position through `state` (`Id::scrollPosition`) and fix `setViewToBounds`
**Scope:** `../jam/jam_gui/widgets/jam_TextEditor.{h,cpp}`
**Action:**
1. In `TextEditor::visibleAreaChanged` (`jam_TextEditor.cpp:2372`), write `state.setPropertyExcludingListener (this, Id::scrollPosition, newVisibleArea.getY(), nullptr)` so `state` always mirrors user scroll (wheel, scrollbar, drag auto-scroll).
2. In `TextEditor::valueTreePropertyChanged` (`jam_TextEditor.cpp:1512`), register `Id::scrollPosition` in `properties` to call `viewport.setViewPosition (viewport.getViewPositionX(), static_cast<int> (editor.state.getProperty (Id::scrollPosition)))`.
3. Update `setViewToEnd()`, `setViewToRow()`, and `setViewToBounds()` to write `state.setProperty (Id::scrollPosition, targetY, nullptr)` (instead of bypassing `state`).
4. Fix `setViewToBounds()` (`jam_TextEditor.cpp:3030-3036`): clamp `viewport.getViewPositionY()` directly to `[juce::jmin (juce::roundToInt (bounds.getBottom()) - visibleHeight, top), top]` **without** subtracting `juce::roundToInt (getRowOffset())`. This eliminates the fractional-row-top upward feedback loop to `y = 0`.
**Inventory:** `TextEditor::valueTreePropertyChanged` (`jam_TextEditor.cpp:1512-1593`), `setPropertyExcludingListener` (`jam_TextEditor.cpp:3060`), `Id::scrollPosition`, `setViewToBounds` (`jam_TextEditor.cpp:3030-3036`).
**Validation:** Confirm `visibleAreaChanged` writes `Id::scrollPosition` with `setPropertyExcludingListener`, `Id::scrollPosition` is dispatched in `properties`, `setViewToBounds` no longer subtracts `getRowOffset()`, and no bail-out guards or magic numbers exist.

### Step 3: Fix VISUAL mouse press/drag selection and add JUCE edge-only auto-scroll
**Scope:** `../jam/jam_gui/widgets/jam_TextEditor.{h,cpp}`
**Action:**
1. In `TextEditor::setCellMouse` (`jam_TextEditor.cpp:2940-2980`), introduce a clean helper or parameter so mouse-driven cursor updates write `Id::cursorLine` / `Id::cursorColumn` via `setPropertyExcludingListener` + `content.repaint()` — never firing `keepCursorVisible` (`setViewToBounds`) on mouse press or drag.
2. In `TextEditor::Content::mouseDrag` (`jam_TextEditor.cpp:3258-3262`), when the editor is in `map::EditorMode::visual` (after `owner.setMouse`), compute pointer position relative to `owner.viewport` (`event.getEventRelativeTo (&owner.viewport).getPosition()`):
   - Call `beginDragAutoRepeat (dragAutoRepeatMs)` (named `static constexpr int dragAutoRepeatMs { 30 }`) so JUCE repeats `mouseDrag` while held at an edge and stops automatically on `mouseUp`.
   - Call `owner.viewport.autoScroll (viewportPos.x, viewportPos.y, dragScrollMargin, dragScrollSpeed)` (named `static constexpr` constants, e.g. `dragScrollMargin` = 1 row height / `cellHeight`, `dragScrollSpeed` = `cellHeight`) so scrolling happens **only** when the pointer stays at the top or bottom edge, following that direction, and never scrolls when inside the viewport.
   - When `autoScroll` returns `true`, re-run `owner.setMouse (TerminalMouse::Type::drag, getButton (event), event)` with the updated view position so the selection extends smoothly with the scroll.
**Inventory:** `juce::Viewport::autoScroll` (`juce_Viewport.h:143`), `juce::Component::beginDragAutoRepeat` (`juce_Viewport.h:132`), `TextEditor::setCellMouse` (`jam_TextEditor.cpp:2940-2980`), `Content::mouseDrag` (`jam_TextEditor.cpp:3258-3262`).
**Validation:** Confirm mouse press/drag inside the viewport never changes scroll position, edge hold auto-scrolls only in the held edge direction via JUCE `autoScroll` + `beginDragAutoRepeat`, and all thresholds are named constants.

### Step 4: Prevent history/live updates from forcing scroll to bottom when scrolled up
**Scope:** `../jam/jam_gui/widgets/jam_TextEditor.{h,cpp}`
**Action:**
1. Change `removeHeadBlocks()` (`jam_TextEditor.cpp:1626-1656`) to return the removed pixel height (`float removedPixels`) instead of `bool`. In `addBlocks()` (`jam_TextEditor.cpp:1898`), when `removedPixels > 0.0f` and `not wasViewAtEnd`, subtract `juce::roundToInt (removedPixels)` from `Id::scrollPosition` (clamped to `>= 0`) after `setContentSize()` so head eviction never pushes a scrolled-up view to the bottom.
2. Prevent `content` height collapse between `setJobs()` (`jam_TextEditor.cpp:1756-1784`) and `setNextBlock()` (`jam_TextEditor.cpp:2074-2146`):
   - In `setJobs()`, lay out a newly installed `live` block (and any newly installed `history` block that replaces an existing block) at the current `viewWidth` before `addBlocks()` calls `setContentSize()`, OR pass `wasViewAtEnd` captured before `setJobs()` into `setNextBlock (bool wasViewAtEnd)` so `setNextBlock()` never re-reads a post-shrink clamped `isViewAtEnd()`.
   - Best (eliminates both visual flicker and false `isViewAtEnd`): lay out newly swapped `live` block immediately inside `setJobs()` (using `setBlock (live, isWrapped and isLiveWrapping(), liveNumber)`) AND pass `wasViewAtEnd` into `setNextBlock (std::optional<bool> pinnedToEnd)` so `setViewToEnd()` fires **only** when the user was genuinely at the bottom before the update.
**Inventory:** `TextEditor::addBlocks()` (`jam_TextEditor.cpp:1888-1944`), `setJobs()` (`jam_TextEditor.cpp:1756-1784`), `setNextBlock()` (`jam_TextEditor.cpp:2074-2146`), `removeHeadBlocks()` (`jam_TextEditor.cpp:1626-1656`), `isViewAtEnd()` (`jam_TextEditor.cpp:64-69`).
**Validation:** Confirm `content.getHeight()` never collapses to `0` for `live` during `addBlocks()`, `removeHeadBlocks()` preserves scrolled-up `scrollPosition`, and `setViewToEnd()` only runs when `wasViewAtEnd` was true before any block mutation.

### Step 5: Ensure `TERMINAL` -> `NORMAL` starts at bottom and `VISUAL` -> `NORMAL` preserves position
**Scope:** `../jam/jam_gui/widgets/jam_TextEditor.{h,cpp}`
**Action:**
1. Track `previousMode` (initialized to `map::EditorMode::normal`) updated at the end of the `Id::mode` handler in `valueTreePropertyChanged` (`jam_TextEditor.cpp:1533-1548`).
2. In `modeEntries` for `map::EditorMode::normal` (`jam_TextEditor.cpp:1168-1177`):
   - When `previousMode == map::EditorMode::terminal`: call `setCursorToTerminal()` and `setViewToEnd()` so entering `NORMAL` from `TERMINAL` always starts at the bottom.
   - When `previousMode == map::EditorMode::reader`: call `setCursorToView()` so entering `NORMAL` from `READER` starts at the current visible viewport instead of jumping to line `0`.
   - When `previousMode == map::EditorMode::visual`: leave cursor and scroll position untouched.
**Inventory:** `TextEditor::modeEntries` (`jam_TextEditor.cpp:1168-1177`), `valueTreePropertyChanged (Id::mode)` (`jam_TextEditor.cpp:1533-1548`), `setCursorToTerminal()` (`jam_TextEditor.cpp:1873-1881`), `setCursorToView()` (`jam_TextEditor.cpp:2032-2037`).
**Validation:** Confirm `TERMINAL` -> `NORMAL` always places cursor and scroll at bottom, `READER` -> `NORMAL` stays in current view, `VISUAL` -> `NORMAL` stays at selection, and no pre-audit comments exist.

## BLESSED Alignment
- **Bound:** No new raw ownership; `state` ValueTree owns `Id::scrollPosition`; JUCE `beginDragAutoRepeat` owns drag-repeat lifetime.
- **Lean:** Keeps `TextEditor` in its single TU (`LANGUAGE.md`), uses `Function::Map` dispatch, and reuses JUCE `autoScroll` instead of adding new helpers/timers.
- **Explicit:** Single `Id::scrollPosition` property drives viewport scrolling; positive checks only; no bail-out guards; no magic numbers.
- **Single Source of Truth:** `state` (`Id::scrollPosition`, `Id::cursorLine`, `Id::cursorColumn`) is the single source for scroll and caret state; `jam/cast/gui.md` is the SSOT for identifiers.
- **Encapsulation / Determinism:** `visibleAreaChanged` updates `state` via `setPropertyExcludingListener`; history/live updates never alter a scrolled-up user position.

## Risks / Open Questions
- None.

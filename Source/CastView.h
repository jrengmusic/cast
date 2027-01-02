/**
 * @file CastView.h
 * @brief Root `jam::TerminalView` composing CAST's bordered `jam::PaneComponent`, `jam::ConsoleView`, and progress bar.
 */

#pragma once
#include <jam.h>
#include "generated/Generated.h"
#include "CastAppProcessor.h"
#include "CastStyle.h"

/**
 * @class CastView
 * @brief Stateless root terminal component composing the bordered build console, edge status labels, and progress row.
 *
 * Materializes `CastModel` properties (`projectName`, `status`, `footer`, `progress`, and `console`)
 * into a full-window `jam::PaneComponent` wrapping a read-only `jam::ConsoleView`, while holding
 * zero duplicated layout or run state. Also acts as the `jam::CommandTarget` for `quit`, `cancel`,
 * and `rerun` keybindings and watches `~/.config/cast/` so edits to `settings.md` or `theme.md`
 * hot-reload immediately. When the terminal shrinks below `minColumns` by `minRows`, `CastView`
 * hides `consolePane` and paints a centered minimum-size prompt instead.
 *
 * Created exclusively by `CastAppProcessor::createView()` on the message thread for interactive
 * `CastApplication` runs.
 *
 * @code{.cpp}
 * auto view { std::make_unique<CastView> (appProcessor) };
 * view->setBounds (0, 0, 100, 30);
 * @endcode
 *
 * @see CastAppProcessor, CastModel, CastStyle
 */
class CastView
    : public jam::TerminalView
    , public jam::CommandTarget
{
public:
    /**
     * @brief Binds the view to @p processorToUse, registers model events and commands, and starts watching `~/.config/cast/`.
     *
     * @param processorToUse Owning `CastAppProcessor` that outlives this view.
     */
    explicit CastView (CastAppProcessor& processorToUse);

    /** @brief Default destructor; `jam::TerminalView` detaches file watchers and property listeners. */
    ~CastView() override = default;

    /**
     * @brief Fills the background and paints either the minimum-size notice or the active bottom-row progress bar.
     *
     * @param g Graphics context for this view's local bounds on the message thread.
     */
    void paint (jam::Graphics& g) override;

    /**
     * @brief Updates `consolePane` visibility, reserves the bottom progress row when `Id::progress >= 0`, and fits `consoleView`.
     */
    void resized() override;

    /** @brief Recomputes pane visibility and child bounds when theme metrics (`minColumns`, `minRows`) or styles reload. */
    void styleSheetChanged() override;

    /**
     * @brief Transfers keyboard focus directly to `consoleView` when visible so scroll and key commands work immediately.
     *
     * @param cause Focus change trigger supplied by `jam::Component`.
     */
    void focusGained (jam::Component::FocusChangeType cause) override;

    /**
     * @brief Triggers `CastAppProcessor::reloadConfig()` and base theme refresh whenever a `.md` file in `~/.config/cast/` changes.
     *
     * @param file  Modified path inside the watched configuration directory.
     * @param event Filesystem event reported by `jam::FileWatcher`.
     */
    void fileChanged (const jam::File& file, jam::FileWatcher::Event event) override;

    /**
     * @brief Locates the next `jam::CommandTarget` up the parent component chain when a command is unhandled here.
     *
     * @return Enclosing `jam::CommandTarget` ancestor, or `nullptr` at the root window.
     */
    jam::CommandTarget* getNextCommandTarget() override;

    /**
     * @brief Enumerates every command ordinal declared in `map::CommandId` (`quit`, `cancel`, `rerun`).
     *
     * @return Complete list of `jam::CommandID` values handled by this view.
     */
    jam::Array<jam::CommandID> getAllCommands() const override;

    /**
     * @brief Populates display metadata for @p commandID and queries `CastAppProcessor::isCommandActive()` for its enabled state.
     *
     * @param commandID Command ordinal from `map::CommandId`.
     * @return Populated `jam::CommandInfo` reflecting current active state.
     */
    jam::CommandInfo getCommandInfo (jam::CommandID commandID) const override;

    /**
     * @brief Forwards `info.commandID` execution to `CastAppProcessor::perform()` on the message thread.
     *
     * @param info Command invocation payload carrying `commandID` and trigger metadata.
     * @return Always `true` because all registered `map::CommandId` actions are handled by `CastAppProcessor`.
     */
    bool perform (const jam::CommandTarget::InvocationInfo& info) override;

private:
    /**
     * @brief Checks whether the current terminal dimensions satisfy the stylesheet's `minColumns` and `minRows` metrics.
     *
     * @return True when both width and height meet or exceed the minimum pane dimensions.
     */
    bool isSpaceAvailable() const;

    /** @brief Binds `Id::projectName`, `Id::status`, `Id::footer`, and `Id::progress` property callbacks in `events`. */
    void registerEvents();

    /**
     * @brief Dispatches the registered `events` callback when a root `CastModel` property changes on the message thread.
     *
     * @param tree     Changed `jam::Properties` node; ignored unless it matches `getProperties()`.
     * @param property Identifier of the updated property.
     */
    void propertyChanged (jam::Properties& tree, const jam::Identifier& property) override;

    /** @brief Shared `map::CommandId` bimap translating command ordinals to identifier names. */
    jam::SharedInstance<map::CommandId> commandIds { std::in_place };
    /** @brief Property-change dispatch table mapping root `Id::*` keys to label and layout updates. */
    jam::Function::Map<jam::Identifier, jam::Function::pointerCapacity, void ()> events;
    /** @brief Full-window bordered pane displaying project title, working-directory status, and keybinding footer. */
    jam::PaneComponent consolePane;
    /** @brief Read-only scrollable terminal view rendering `CastAppProcessor` PTY output inside `consolePane`. */
    jam::ConsoleView consoleView;

    JAM_DECLARE_NON_COPYABLE (CastView)
};

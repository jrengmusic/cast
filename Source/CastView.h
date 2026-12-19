/**
 * @file CastView.h
 * @brief Root `jam::TerminalView` hosting CAST's full-height `jam::PaneComponent` and `jam::ConsoleView`.
 */

#pragma once
#include <jam.h>
#include "generated/Generated.h"
#include "CastAppProcessor.h"
#include "CastStyle.h"

/**
 * @class CastView
 * @brief Stateless root terminal view composing a full-height `jam::PaneComponent` with native border edge labels
 *        and `jam::ConsoleView` with an inlined `CastStyle::drawProgressBar()` overlay.
 */
class CastView
    : public jam::TerminalView
    , public jam::CommandTarget
{
public:
    /**
     * @brief Constructs the CAST TUI root view bound to @p processorToUse.
     * @param processorToUse  Owning `CastAppProcessor`.
     */
    explicit CastView (CastAppProcessor& processorToUse);

    /** @brief Default destructor. */
    ~CastView() override = default;

    /** @brief Paints the terminal background and minimum-size fallback notice. */
    void paint (jam::Graphics& g) override;

    /** @brief Lays out `consolePane` at full bounds and `consoleView` within its content bounds. */
    void resized() override;

    /** @brief Re-runs layout when the style sheet or theme metrics change. */
    void styleSheetChanged() override;

    /**
     * @brief Forwards keyboard focus into `consoleView`.
     * @param cause  Reason for the focus change.
     */
    void focusGained (jam::Component::FocusChangeType cause) override;

    /**
     * @brief Reloads `~/.config/cast/` configuration and theme when a watched Markdown file changes.
     * @param file   Changed file path.
     * @param event  Filesystem watcher event type.
     */
    void fileChanged (const jam::File& file, jam::File::Watcher::Event event) override;

    /** @brief Returns the parent command target in the component hierarchy. */
    jam::CommandTarget* getNextCommandTarget() override;

    /** @brief Returns all registered `map::CommandId` entries. */
    jam::Array<jam::CommandID> getAllCommands() const override;

    /** @brief Returns the command metadata and the active state of @p commandID. */
    jam::CommandInfo getCommandInfo (jam::CommandID commandID) const override;

    /** @brief Forwards command invocation to `CastAppProcessor::perform()`. */
    bool perform (const jam::CommandTarget::InvocationInfo& info) override;

private:
    /** @brief Returns true when the view is at least `Id::minColumns` wide and `Id::minRows` high. */
    bool isSpaceAvailable() const;

    /** @brief Adds the label updates for `Id::projectName`, `Id::status` and `Id::footer`, and the layout update for `Id::progress`, to `events`. */
    void registerEvents();

    /**
     * @brief Calls the entry of `events` for @p property when @p tree is the view's properties.
     * @param tree      Changed properties tree.
     * @param property  Changed property.
     */
    void propertyChanged (jam::Properties& tree, const jam::Identifier& property) override;

    /** @brief Names of the `map::CommandId` entries. */
    jam::SharedInstance<map::CommandId> commandIds { std::in_place };
    /** @brief Updates keyed by the changed property. */
    jam::Function::Map<jam::Identifier, jam::Function::pointerCapacity, void ()> events;
    /** @brief Bordered pane with the project name, status and footer labels. */
    jam::PaneComponent consolePane;
    /** @brief Read-only console inside `consolePane`. */
    jam::ConsoleView consoleView;

    JAM_DECLARE_NON_COPYABLE (CastView)
};

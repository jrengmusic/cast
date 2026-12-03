/**
 * @file CastView.h
 * @brief Root `jam::TerminalView` hosting CAST's full-height `jam::PaneComponent` and `jam::ConsoleView`.
 */

#pragma once
#include <JuceHeader.h>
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
    , public juce::ApplicationCommandTarget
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
    void paint (juce::Graphics& g) override;

    /** @brief Lays out `consolePane` at full bounds and `consoleView` within its content bounds. */
    void resized() override;

    /** @brief Re-runs layout when the LookAndFeel or theme metrics change. */
    void lookAndFeelChanged() override;

    /**
     * @brief Forwards keyboard focus into `consoleView`.
     * @param cause  Reason for the focus change.
     */
    void focusGained (juce::Component::FocusChangeType cause) override;

    /**
     * @brief Reloads `~/.config/cast/` configuration and theme when a watched Markdown file changes.
     * @param file   Changed file path.
     * @param event  Filesystem watcher event kind.
     */
    void fileChanged (const juce::File& file, jam::File::Watcher::Event event) override;

    /** @brief Returns the parent command target in the component hierarchy. */
    juce::ApplicationCommandTarget* getNextCommandTarget() override;

    /** @brief Populates @p commands with all registered `map::CommandId` entries. */
    void getAllCommands (juce::Array<juce::CommandID>& commands) override;

    /** @brief Populates command metadata and active state for @p commandID. */
    void getCommandInfo (juce::CommandID commandID, juce::ApplicationCommandInfo& result) override;

    /** @brief Forwards command invocation to `CastAppProcessor::perform()`. */
    bool perform (const InvocationInfo& info) override;

private:
    bool isSpaceAvailable() const;
    void registerEvents();
    void valueTreePropertyChanged (juce::ValueTree& tree, const juce::Identifier& property) override;

    jam::SharedInstance<map::CommandId> commandIds { std::in_place };
    jam::Function::Map<juce::Identifier, jam::Function::pointerCapacity, void ()> events;
    jam::PaneComponent consolePane;
    jam::ConsoleView consoleView;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (CastView)
};

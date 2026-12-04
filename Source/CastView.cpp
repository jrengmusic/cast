#include "CastView.h"

CastView::CastView (CastAppProcessor& processorToUse)
    : jam::TerminalView (processorToUse, std::make_unique<CastStyle>())
    , consolePane (processorToUse.getModel(), state.getChildWithName (jam::Format::toType (Id::console)))
    , consoleView (state.getChildWithName (jam::Format::toType (Id::console)),
                   processorToUse.getConsoleGetters(),
                   processorToUse.getConsoleEvents())
{
    registerEvents();
    commandManager->registerAllCommandsForTarget (this);
    setKeys();
    watchDirectory (CastModel::getConfigFile ({}));

    consoleView.setMode (map::EditorMode::reader);
    consoleView.setPaintOverlay ([this] (juce::Graphics& g, const jam::TextEditor& editor)
    {
        if (const auto progress { static_cast<float> (state.getProperty (Id::progress)) }; progress >= 0.0f)
        {
            if (const auto bounds { editor.getOverlayBounds() }; not bounds.isEmpty())
                CastStyle::drawProgressBar (g, bounds, progress, editor.getLookAndFeel());
        }
    });

    consolePane.setTopLeftLabel (state.getProperty (Id::projectName).toString());
    consolePane.setTopRightLabel (state.getProperty (Id::status).toString());
    consolePane.setBottomLabel (state.getProperty (Id::footer).toString());
    consolePane.addAndMakeVisible (consoleView);
    addAndMakeVisible (consolePane);
}

void CastView::paint (juce::Graphics& g)
{
    g.fillAll (findColour (map::ColourId::headerViewBackgroundColourId));

    if (not isSpaceAvailable())
    {
        g.setColour (findColour (map::ColourId::headerViewTextColourId));
        g.drawText (juce::String::fromUTF8 (text::Diagnostics::consoleTooSmall), getLocalBounds(), juce::Justification::centred);
    }
}

void CastView::resized()
{
    const auto visible { isSpaceAvailable() };

    consolePane.setVisible (visible);
    consolePane.setBounds (getLocalBounds());
    consoleView.setBounds (consolePane.getContentBounds());

    if (visible and hasKeyboardFocus (false))
        consoleView.grabKeyboardFocus();
    repaint();
}

void CastView::registerEvents()
{
    events.add (Id::projectName, [this] (const juce::Identifier&) { consolePane.setTopLeftLabel (state.getProperty (Id::projectName).toString()); });
    events.add (Id::status, [this] (const juce::Identifier&) { consolePane.setTopRightLabel (state.getProperty (Id::status).toString()); });
    events.add (Id::footer, [this] (const juce::Identifier&) { consolePane.setBottomLabel (state.getProperty (Id::footer).toString()); });
    events.add (Id::progress, [this] (const juce::Identifier&) { consoleView.setOverlayRows (static_cast<float> (state.getProperty (Id::progress)) >= 0.0f ? 1 : 0); });
}

void CastView::valueTreePropertyChanged (juce::ValueTree& tree, const juce::Identifier& property)
{
    jam::TerminalView::valueTreePropertyChanged (tree, property);

    if (tree == state and events.contains (property))
        events.get (property);
}

void CastView::lookAndFeelChanged()
{
    resized();
}

void CastView::focusGained (juce::Component::FocusChangeType)
{
    if (consoleView.isShowing())
        consoleView.grabKeyboardFocus();
}

void CastView::fileChanged (const juce::File& file, jam::File::Watcher::Event event)
{
    if (file.hasFileExtension (Extensions::md))
    {
        static_cast<CastAppProcessor&> (processor).reloadConfig();
        jam::TerminalView::fileChanged (file, event);
    }
}

bool CastView::isSpaceAvailable() const
{
    return getWidth() >= lookAndFeel->getMetric (Id::minColumns)
           and getHeight() >= lookAndFeel->getMetric (Id::minRows);
}

juce::ApplicationCommandTarget* CastView::getNextCommandTarget()
{
    return findFirstTargetParentComponent();
}

void CastView::getAllCommands (juce::Array<juce::CommandID>& commands)
{
    jam::CommandManager::addCommands (commands, *commandIds);
}

void CastView::getCommandInfo (juce::CommandID commandID, juce::ApplicationCommandInfo& result)
{
    auto& castProcessor { static_cast<CastAppProcessor&> (processor) };
    jam::CommandManager::setInfo (result, commandIds->get (commandID).toString());
    result.setActive (castProcessor.isCommandActive (commandID));
}

bool CastView::perform (const InvocationInfo& info)
{
    static_cast<CastAppProcessor&> (processor).perform (info.commandID);
    return true;
}

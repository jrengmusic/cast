#include "CastView.h"

static constexpr int progressBarRows { 1 };

CastView::CastView (CastAppProcessor& processorToUse)
    : jam::TerminalView (processorToUse, std::make_unique<CastStyle>())
    , consolePane (processorToUse.getModel(), state.getChildWithName (jam::Identifier::toType (Id::console).toJuceIdentifier()))
    , consoleView (state.getChildWithName (jam::Identifier::toType (Id::console).toJuceIdentifier()),
                   processorToUse.getConsoleGetters(),
                   processorToUse.getConsoleEvents())
{
    registerEvents();
    commandManager->registerAllCommandsForTarget (this);
    setKeys();
    watchDirectory (CastModel::getConfigFile ({}));

    consoleView.setMode (map::EditorMode::reader);
    consolePane.setTopLeftLabel (jam::Strings::getView (state.getProperty (Id::projectName.toJuceIdentifier()).toString()));
    consolePane.setTopRightLabel (jam::Strings::getView (state.getProperty (Id::status.toJuceIdentifier()).toString()));
    consolePane.setBottomLabel (jam::Strings::getView (state.getProperty (Id::footer.toJuceIdentifier()).toString()));
    consolePane.addAndMakeVisible (consoleView);
    addAndMakeVisible (consolePane);
}

void CastView::paint (juce::Graphics& g)
{
    g.fillAll (findColour (map::ColourId::headerViewBackgroundColourId));

    if (not isSpaceAvailable())
    {
        g.setColour (findColour (map::ColourId::headerViewTextColourId));
        g.drawText (jam::String { text::Diagnostics::consoleTooSmall }.toJuceString(), getLocalBounds(), juce::Justification::centred);
    }
    else if (const auto progress { static_cast<float> (state.getProperty (Id::progress.toJuceIdentifier())) }; progress >= 0.0f)
    {
        CastStyle::drawProgressBar (g, getLocalBounds().removeFromBottom (progressBarRows), progress, *lookAndFeel);
    }
}

void CastView::resized()
{
    const auto visible { isSpaceAvailable() };
    auto bounds { getLocalBounds() };

    if (static_cast<float> (state.getProperty (Id::progress.toJuceIdentifier())) >= 0.0f)
        bounds.removeFromBottom (progressBarRows);

    consolePane.setVisible (visible);
    consolePane.setBounds (bounds);
    consoleView.setBounds (consolePane.getContentBounds());

    if (visible and hasKeyboardFocus (false))
        consoleView.grabKeyboardFocus();
    repaint();
}

void CastView::registerEvents()
{
    events.add (Id::projectName, [this] (const jam::Identifier&) { consolePane.setTopLeftLabel (jam::Strings::getView (state.getProperty (Id::projectName.toJuceIdentifier()).toString())); });
    events.add (Id::status, [this] (const jam::Identifier&) { consolePane.setTopRightLabel (jam::Strings::getView (state.getProperty (Id::status.toJuceIdentifier()).toString())); });
    events.add (Id::footer, [this] (const jam::Identifier&) { consolePane.setBottomLabel (jam::Strings::getView (state.getProperty (Id::footer.toJuceIdentifier()).toString())); });
    events.add (Id::progress, [this] (const jam::Identifier&) { resized(); });
}

void CastView::valueTreePropertyChanged (juce::ValueTree& tree, const juce::Identifier& property)
{
    jam::TerminalView::valueTreePropertyChanged (tree, property);
    const jam::Identifier changedProperty { property };

    if (tree == state and events.contains (changedProperty))
        events.get (changedProperty);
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
    return getWidth() >= lookAndFeel->getMetric<int> (Id::minColumns)
           and getHeight() >= lookAndFeel->getMetric<int> (Id::minRows);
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
    jam::CommandManager::setInfo (result, jam::Strings::getView (commandIds->get (commandID)));
    result.setActive (castProcessor.isCommandActive (commandID));
}

bool CastView::perform (const InvocationInfo& info)
{
    static_cast<CastAppProcessor&> (processor).perform (info.commandID);
    return true;
}

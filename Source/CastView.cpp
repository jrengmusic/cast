#include "CastView.h"

static constexpr int progressBarRows { 1 };

CastView::CastView (CastAppProcessor& processorToUse)
    : jam::TerminalView (processorToUse)
    , consolePane (processorToUse.getModel(), state.getChildWithName (jam::Identifier::toType (Id::console)))
    , consoleView (state.getChildWithName (jam::Identifier::toType (Id::console)),
                   processorToUse.getConsoleGetters(),
                   processorToUse.getConsoleEvents())
{
    registerEvents();
    commandManager->registerAllCommandsForTarget (this);
    setKeys();
    watchDirectory (CastModel::getConfigFile ({}));

    consoleView.setMode (map::EditorMode::reader);
    consolePane.setTopLeftLabel (jam::Strings::getView (jam::PropertyConvert::toString (state.getProperty (Id::projectName))));
    consolePane.setTopRightLabel (jam::Strings::getView (jam::PropertyConvert::toString (state.getProperty (Id::status))));
    consolePane.setBottomLabel (jam::Strings::getView (jam::PropertyConvert::toString (state.getProperty (Id::footer))));
    consolePane.addAndMakeVisible (consoleView);
    addAndMakeVisible (consolePane);
}

void CastView::paint (jam::Graphics& g)
{
    g.fillAll (findColour (map::ColourId::headerViewBackgroundColourId));

    if (not isSpaceAvailable())
    {
        g.setColour (findColour (map::ColourId::headerViewTextColourId));
        g.drawText (jam::String { text::Diagnostics::consoleTooSmall }, getLocalBounds(), juce::Justification::centred);
    }
    else if (const auto progress { static_cast<float> (jam::PropertyConvert::toDouble (state.getProperty (Id::progress))) }; progress >= 0.0f)
    {
        CastStyle::drawProgressBar (getStyle(), g, getLocalBounds().removeFromBottom (progressBarRows), progress);
    }
}

void CastView::resized()
{
    const auto visible { isSpaceAvailable() };
    auto bounds { getLocalBounds() };

    if (static_cast<float> (jam::PropertyConvert::toDouble (state.getProperty (Id::progress))) >= 0.0f)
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
    events.add (Id::projectName, [this] (const jam::Identifier&) { consolePane.setTopLeftLabel (jam::Strings::getView (jam::PropertyConvert::toString (state.getProperty (Id::projectName)))); });
    events.add (Id::status, [this] (const jam::Identifier&) { consolePane.setTopRightLabel (jam::Strings::getView (jam::PropertyConvert::toString (state.getProperty (Id::status)))); });
    events.add (Id::footer, [this] (const jam::Identifier&) { consolePane.setBottomLabel (jam::Strings::getView (jam::PropertyConvert::toString (state.getProperty (Id::footer)))); });
    events.add (Id::progress, [this] (const jam::Identifier&) { resized(); });
}

void CastView::valueTreePropertyChanged (jam::Model& tree, const jam::Identifier& property)
{
    jam::TerminalView::valueTreePropertyChanged (tree, property);
    const jam::Identifier changedProperty { property };

    if (tree == state and events.contains (changedProperty))
        events.get (changedProperty);
}

void CastView::styleSheetChanged()
{
    resized();
}

void CastView::focusGained (jam::Component::FocusChangeType)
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
    return getWidth() >= getStyle().getMetric<int> (Id::minColumns)
           and getHeight() >= getStyle().getMetric<int> (Id::minRows);
}

juce::ApplicationCommandTarget* CastView::getNextCommandTarget()
{
    return findParentComponentOfClass<juce::ApplicationCommandTarget>();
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

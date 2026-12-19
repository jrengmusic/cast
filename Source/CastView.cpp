#include "CastView.h"

static constexpr int progressBarRows { 1 };

CastView::CastView (CastAppProcessor& processorToUse)
    : jam::TerminalView { processorToUse }
    , consolePane { getProperties().getChildWithName (jam::Identifier::toType (Id::console)) }
    , consoleView { getProperties().getChildWithName (jam::Identifier::toType (Id::console)),
                    processorToUse.getConsoleGetters(),
                    processorToUse.getConsoleEvents() }
{
    registerEvents();
    commandManager->registerAllCommandsForTarget (this);
    setKeys();
    watchDirectory (CastModel::getConfigFile ({}));

    consoleView.setMode (map::EditorMode::reader);
    consolePane.setTopLeftLabel (jam::Strings::getView (jam::PropertyConvert::toString (getProperties().getProperty (Id::projectName))));
    consolePane.setTopRightLabel (jam::Strings::getView (jam::PropertyConvert::toString (getProperties().getProperty (Id::status))));
    consolePane.setBottomLabel (jam::Strings::getView (jam::PropertyConvert::toString (getProperties().getProperty (Id::footer))));
    consolePane.addAndMakeVisible (consoleView);
    addAndMakeVisible (consolePane);
}

void CastView::paint (jam::Graphics& g)
{
    g.fillAll (findColour (map::ColourId::headerViewBackgroundColourId));

    if (not isSpaceAvailable())
    {
        g.setColour (findColour (map::ColourId::headerViewTextColourId));
        g.drawText (jam::String { text::Diagnostics::consoleTooSmall }, getLocalBounds(), jam::Justification::centred);
    }
    else if (const auto progress { static_cast<float> (jam::PropertyConvert::toDouble (getProperties().getProperty (Id::progress))) }; progress >= 0.0f)
    {
        CastStyle::drawProgressBar (getStyle(), g, getLocalBounds().removeFromBottom (progressBarRows), progress);
    }
}

void CastView::resized()
{
    const auto visible { isSpaceAvailable() };
    auto bounds { getLocalBounds() };

    if (static_cast<float> (jam::PropertyConvert::toDouble (getProperties().getProperty (Id::progress))) >= 0.0f)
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
    events.add (Id::projectName, [this] (const jam::Identifier&) { consolePane.setTopLeftLabel (jam::Strings::getView (jam::PropertyConvert::toString (getProperties().getProperty (Id::projectName)))); });
    events.add (Id::status, [this] (const jam::Identifier&) { consolePane.setTopRightLabel (jam::Strings::getView (jam::PropertyConvert::toString (getProperties().getProperty (Id::status)))); });
    events.add (Id::footer, [this] (const jam::Identifier&) { consolePane.setBottomLabel (jam::Strings::getView (jam::PropertyConvert::toString (getProperties().getProperty (Id::footer)))); });
    events.add (Id::progress, [this] (const jam::Identifier&) { resized(); });
}

void CastView::propertyChanged (jam::Properties& tree, const jam::Identifier& property)
{
    if (tree == getProperties() and events.contains (property))
        events.get (property);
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

void CastView::fileChanged (const jam::File& file, jam::File::Watcher::Event event)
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

jam::CommandTarget* CastView::getNextCommandTarget()
{
    return findParentComponentOfClass<jam::CommandTarget>();
}

jam::Array<jam::CommandID> CastView::getAllCommands() const
{
    jam::Array<jam::CommandID> commands {};
    jam::CommandManager::addCommands (commands, *commandIds);
    return commands;
}

jam::CommandInfo CastView::getCommandInfo (jam::CommandID commandID) const
{
    jam::CommandInfo result { commandID };
    jam::CommandManager::setInfo (result, jam::Strings::getView (commandIds->get (commandID)));
    result.setActive (static_cast<CastAppProcessor&> (processor).isCommandActive (commandID));
    return result;
}

bool CastView::perform (const jam::CommandTarget::InvocationInfo& info)
{
    static_cast<CastAppProcessor&> (processor).perform (info.commandID);
    return true;
}

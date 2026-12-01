#include "CastView.h"

CastView::CastView (CastAppProcessor& processorToUse)
    : jam::TerminalView (processorToUse, std::make_unique<CastStyle> (processorToUse.getModel().state))
    , consolePane (processorToUse.getModel(), state.getChildWithName (jam::Format::toType (Id::console)))
    , consoleView (state.getChildWithName (jam::Format::toType (Id::console)),
                   processorToUse.getConsoleGetters(),
                   processorToUse.getConsoleEvents())
{
    jam::Registry::Registration registration;
    registration.components = [] (jam::Registry& registryToUse)
    {
        registryToUse.registerComponent<juce::Label> (Id::label);
    };

    initialiseRegistry (registration);
    commandManager->registerAllCommandsForTarget (this);
    setKeys();
    watchDirectory (CastModel::getConfigFile ({}));

    if (const auto layout { jam::HtmlDocument::getOrCreate (juce::Identifier { files::panelLayout }) }; layout != nullptr)
    {
        panel = jam::ViewPanel::create (state, *layout);
        addAndMakeVisible (*panel);
    }

    consoleView.setMode (map::EditorMode::reader);
    consoleView.setPaintOverlay ([this] (juce::Graphics& g, const jam::TextEditor& editor)
    {
        if (const auto progress { static_cast<float> (state.getProperty (Id::progress)) }; progress >= 0.0f)
        {
            if (const auto bounds { editor.getOverlayBounds() }; not bounds.isEmpty())
                CastStyle::drawProgressBar (g, bounds, progress, editor.getLookAndFeel());
        }
    });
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
    auto area { getLocalBounds() };
    const auto visible { isSpaceAvailable() };

    if (panel != nullptr)
    {
        panel->setVisible (visible);
        panel->setBounds (area);

        if (visible)
        {
            if (auto* header { panel->findChildWithID (jam::Format::toType (Id::header).toString()) }; header != nullptr)
                area.removeFromTop (header->getHeight());

            if (auto* footer { panel->findChildWithID (jam::Format::toType (Id::footer).toString()) }; footer != nullptr)
                area.removeFromBottom (footer->getHeight());
        }
    }

    consolePane.setVisible (visible);
    consolePane.setBounds (area);
    consoleView.setBounds (consolePane.getContentBounds());
    repaint();
}

void CastView::valueTreePropertyChanged (juce::ValueTree& tree, const juce::Identifier& property)
{
    jam::TerminalView::valueTreePropertyChanged (tree, property);

    if (tree == state and property == Id::progress)
        consoleView.setOverlayRows (static_cast<float> (state.getProperty (Id::progress)) >= 0.0f ? 1 : 0);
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

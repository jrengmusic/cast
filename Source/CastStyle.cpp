#include "CastStyle.h"

int CastStyle::getKeywordColourId (int key)
{
    static const jam::HashMap<int, int> keywordColours {
        { map::ConsoleKeyword::tokenError,       map::ColourId::consoleErrorColourId   },
        { map::ConsoleKeyword::tokenFatal,       map::ColourId::consoleErrorColourId   },
        { map::ConsoleKeyword::tokenFailed,      map::ColourId::consoleErrorColourId   },
        { map::ConsoleKeyword::tokenWarning,     map::ColourId::consoleWarningColourId },
        { map::ConsoleKeyword::tokenWarn,        map::ColourId::consoleWarningColourId },
        { map::ConsoleKeyword::tokenNote,        map::ColourId::consoleHintColourId    },
        { map::ConsoleKeyword::tokenBuilding,    map::ColourId::consoleRemoteColourId  },
        { map::ConsoleKeyword::tokenLinking,     map::ColourId::consoleSuccessColourId },
        { map::ConsoleKeyword::tokenGenerating,  map::ColourId::consoleRemoteColourId  },
        { map::ConsoleKeyword::tokenConfiguring, map::ColourId::consoleRemoteColourId  },
    };

    return keywordColours.contains (key) ? keywordColours.at (key) : jam::AttributedChar::colourIdNone;
}

int CastStyle::getTokenColourId (const jam::Document::Token& token)
{
    static const jam::HashMap<int, int> tokenColours {
        { CastConsoleDocument::finishSuccess, map::ColourId::consoleSuccessColourId },
        { CastConsoleDocument::finishFailure, map::ColourId::consoleErrorColourId   },
        { CastConsoleDocument::progress,      map::ColourId::consoleHashColourId    },
        { map::SyntaxTokenType::number,       map::ColourId::consoleNumberColourId  },
        { map::SyntaxTokenType::string,       map::ColourId::consoleStringColourId  },
    };

    if (token.type == map::SyntaxTokenType::keyword and token.contains (Id::key))
        return getKeywordColourId (*token.get<int> (Id::key));

    return tokenColours.contains (token.type) ? tokenColours.at (token.type) : jam::AttributedChar::colourIdNone;
}

std::optional<jam::AttributedGraphics> CastStyle::getLineGraphics (const jam::Document::Element& line, float, float width, float) const
{
    return getConsoleLineGraphics (line, width, &CastConsoleDocument::parse, &CastStyle::getTokenColourId);
}

void CastStyle::drawProgressBar (juce::Graphics& g, juce::Rectangle<int> area, float progress, const juce::LookAndFeel& laf)
{
    static constexpr int percentScale { 100 };
    static constexpr int minLabelWidth { 4 };
    static constexpr int labelWidthMultiplier { 4 };
    static constexpr const char* percentSuffix { "%" };

    const auto clamped { juce::jlimit (0.0f, 1.0f, progress) };
    const auto percentText { juce::String { juce::roundToInt (clamped * static_cast<float> (percentScale)) } + percentSuffix };
    const auto gapWidth { juce::jmin (area.getWidth(), juce::jmax (1, area.getHeight())) };
    const auto labelWidth { juce::jmin (area.getWidth(), juce::jmax (minLabelWidth, area.getHeight() * labelWidthMultiplier)) };
    auto barArea { area };
    const auto labelArea { barArea.removeFromRight (labelWidth) };

    barArea.removeFromRight (juce::jmin (barArea.getWidth(), gapWidth));

    if (not barArea.isEmpty())
    {
        g.setColour (laf.findColour (map::ColourId::progressBarBackgroundColourId));
        g.fillRect (barArea);

        if (const auto fillWidth { juce::roundToInt (static_cast<float> (barArea.getWidth()) * clamped) }; fillWidth > 0)
        {
            g.setColour (laf.findColour (map::ColourId::progressBarForegroundColourId));
            g.fillRect (barArea.withWidth (fillWidth));
        }
    }

    if (not labelArea.isEmpty())
    {
        g.setColour (laf.findColour (map::ColourId::headerViewLabelColourId));
        g.drawText (percentText, labelArea, juce::Justification::centredLeft, false);
    }
}

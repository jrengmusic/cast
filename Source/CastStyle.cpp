#include "CastStyle.h"

void CastStyle::drawProgressBar (juce::Graphics& g, juce::Rectangle<int> area, float progress, const juce::LookAndFeel& laf)
{
    static constexpr int percentScale { 100 };
    static constexpr int minLabelWidth { 4 };
    static constexpr int labelWidthMultiplier { 4 };
    static constexpr const char* percentSuffix { "%" };

    const auto clamped { juce::jlimit (0.0f, 1.0f, progress) };
    const auto percentText { (jam::String { juce::roundToInt (clamped * static_cast<float> (percentScale)) } + percentSuffix).toJuceString() };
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

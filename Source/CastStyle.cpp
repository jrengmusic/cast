#include "CastStyle.h"

void CastStyle::drawProgressBar (const jam::StyleSheet& style, jam::Graphics& g, juce::Rectangle<int> area, float progress)
{
    static constexpr int percentScale { 100 };
    static constexpr int minLabelWidth { 4 };
    static constexpr int labelWidthMultiplier { 4 };
    static constexpr const char* percentSuffix { "%" };

    const auto clamped { jam::clip (progress, 0.0f, 1.0f) };
    const auto percentText { jam::String { jam::toInt (clamped * static_cast<float> (percentScale)) } + percentSuffix };
    const auto gapWidth { jam::findMinimum (area.getWidth(), jam::findMaximum (1, area.getHeight())) };
    const auto labelWidth { jam::findMinimum (area.getWidth(), jam::findMaximum (minLabelWidth, area.getHeight() * labelWidthMultiplier)) };
    auto barArea { area };
    const auto labelArea { barArea.removeFromRight (labelWidth) };

    barArea.removeFromRight (jam::findMinimum (barArea.getWidth(), gapWidth));

    if (not barArea.isEmpty())
    {
        g.setColour (style.findColour (map::ColourId::progressBarBackgroundColourId));
        g.fillRect (barArea);

        if (const auto fillWidth { jam::toInt (static_cast<float> (barArea.getWidth()) * clamped) }; fillWidth > 0)
        {
            g.setColour (style.findColour (map::ColourId::progressBarForegroundColourId));
            g.fillRect (barArea.withWidth (fillWidth));
        }
    }

    if (not labelArea.isEmpty())
    {
        g.setColour (style.findColour (map::ColourId::headerViewLabelColourId));
        g.drawText (percentText, labelArea, juce::Justification::centredLeft, false);
    }
}

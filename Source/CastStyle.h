/**
 * @file CastStyle.h
 * @brief Stateless static painter for the CAST build progress bar.
 */

#pragma once
#include <JuceHeader.h>
#include "generated/Generated.h"

/**
 * @class CastStyle
 * @brief Stateless static painter for the renderer-agnostic build progress bar.
 */
class CastStyle
{
public:
    /**
     * @brief Renderer-agnostic static painter for a 0–100% build progress bar with right-side percentage text.
     * @param style     Style sheet supplying `progressBarBackgroundColourId`,
     *                  `progressBarForegroundColourId`, and `headerViewLabelColourId`.
     * @param g         Target graphics context.
     * @param area      Target row bounds in local or content space.
     * @param progress  Completion fraction clamped to `[0.0f, 1.0f]`.
     */
    static void drawProgressBar (const jam::StyleSheet& style, jam::Graphics& g, juce::Rectangle<int> area, float progress);

private:
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (CastStyle)
};

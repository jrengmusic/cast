/**
 * @file CastStyle.h
 * @brief Terminal LookAndFeel for CAST TUI console token runs and build progress bar.
 */

#pragma once
#include <JuceHeader.h>
#include "generated/Generated.h"

/**
 * @class CastStyle
 * @brief Stateless `jam::StyleTerminal` subclass styling CAST toolchain output tokens (`CastConsoleDocument`)
 *        and the renderer-agnostic build progress bar.
 */
class CastStyle : public jam::StyleTerminal
{
public:
    /** @brief Default constructor. */
    CastStyle() = default;

    /** @brief Default destructor. */
    ~CastStyle() override = default;

    /**
     * @brief Renderer-agnostic static painter for a 0–100% build progress bar with right-side percentage text.
     * @param g         Target JUCE graphics context.
     * @param area      Target row bounds in local or content space.
     * @param progress  Completion fraction clamped to `[0.0f, 1.0f]`.
     * @param laf       Parent `juce::LookAndFeel` supplying `progressBarBackgroundColourId`,
     *                  `progressBarForegroundColourId`, and `headerViewLabelColourId`.
     */
    static void drawProgressBar (juce::Graphics& g, juce::Rectangle<int> area, float progress, const juce::LookAndFeel& laf);

private:
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (CastStyle)
};

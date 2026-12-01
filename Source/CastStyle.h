/**
 * @file CastStyle.h
 * @brief Terminal LookAndFeel for CAST TUI labels, scrollbars, console token runs, and build progress bar.
 */

#pragma once
#include <JuceHeader.h>
#include "generated/Generated.h"
#include "CastConsoleDocument.h"

/**
 * @class CastStyle
 * @brief Stateless `jam::StyleTerminal` subclass styling CAST's header, `│`-separated shortcut footer,
 *        toolchain output tokens (`CastConsoleDocument`), and renderer-agnostic progress bar.
 */
class CastStyle : public jam::StyleTerminal
{
public:
    /**
     * @brief Constructs the LookAndFeel bound to read semantic status properties from @p stateToUse.
     * @param stateToUse  Root `CastModel` state `ValueTree`.
     */
    explicit CastStyle (juce::ValueTree stateToUse);

    /** @brief Default destructor. */
    ~CastStyle() override = default;

    /** @brief Paints header labels with semantic colours and delegates shortcut footers to `drawShortcutFooter()`. */
    void drawLabel (juce::Graphics& g, juce::Label& label) override;

    /** @brief Returns the minimum 1-cell scrollbar thumb size. */
    int getMinimumScrollbarThumbSize (juce::ScrollBar& scrollbar) override;

    /** @brief Paints the vertical or horizontal console scrollbar track and thumb. */
    void drawScrollbar (juce::Graphics& g, juce::ScrollBar& scrollbar, int x, int y, int width, int height,
                        bool isScrollbarVertical, int thumbStartPosition, int thumbSize,
                        bool isMouseOver, bool isMouseDown) override;

    /** @brief Materialises token-tinted glyph runs for one console output line via `CastConsoleDocument`. */
    std::optional<jam::AttributedGraphics> getLineGraphics (const jam::Document::Element& line, float left, float width, float scale) const override;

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
    int getStatusColourId() const;
    static int getKeywordColourId (int key);
    static int getTokenColourId (const jam::Document::Token& token);
    void addTokenRuns (jam::AttributedGraphics& graphics, const jam::AttributedString& cells, const jam::Document::Numbers& advances,
                       juce::Range<int> rowSpan, float indent, float rowTop, float right, bool isFilled) const;

    juce::ValueTree state;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (CastStyle)
};

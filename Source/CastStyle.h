/**
 * @file CastStyle.h
 * @brief Stateless renderer-agnostic painter for the CAST TUI build progress bar.
 */

#pragma once
#include <jam.h>
#include "generated/Generated.h"

/**
 * @class CastStyle
 * @brief Pure static painter rendering the bottom-row build progress bar and percentage label in `CastView`.
 *
 * Keeps progress-bar geometry and colour lookups out of `CastView` without introducing stateful
 * widget fields. Reads `progressBarBackgroundColourId`, `progressBarForegroundColourId`, and
 * `headerViewLabelColourId` directly from the active `jam::StyleSheet` on each paint pass so live
 * `~/.config/cast/theme.md` edits take effect immediately.
 *
 * Call `drawProgressBar()` from `CastView::paint()` on the message thread whenever `Id::progress`
 * is non-negative (`0.0f` to `1.0f`).
 *
 * @code{.cpp}
 * if (progress >= 0.0f)
 *     CastStyle::drawProgressBar (getStyle(), g, getLocalBounds().removeFromBottom (1), progress);
 * @endcode
 *
 * @see CastView
 */
class CastStyle
{
public:
    /**
     * @brief Paints a clamped `0%`–`100%` horizontal fill bar and right-aligned percentage label inside @p area.
     *
     * Reserves a proportional label column and gap on the right edge of @p area, fills the track
     * background and proportional foreground bar in the remaining width, and draws the integer
     * percentage text. Safe when @p area is empty or narrower than the label column.
     *
     * @param style    Active style sheet supplying progress track, fill, and label colours.
     * @param g        Target terminal or GUI graphics context.
     * @param area     Single-row bounds in `CastView` local coordinates.
     * @param progress Normalized build completion fraction; values outside `[0.0f, 1.0f]` are clamped.
     */
    static void drawProgressBar (const jam::StyleSheet& style, jam::Graphics& g, jam::Rectangle<int> area, float progress);

private:
    JAM_DECLARE_NON_COPYABLE (CastStyle)
};

#include "CastStyle.h"

static bool hasExplicitColour (const jam::AttributedString& cells, juce::Range<int> span)
{
    for (int index { span.getStart() }; index < span.getEnd(); ++index)
        if (cells.at (index).colourId != jam::AttributedChar::colourIdNone)
            return true;

    return false;
}

static int getCellLengthBytes (const jam::AttributedString& cells, int index)
{
    if (cells.at (index).widthClass == jam::AttributedChar::spacerTail)
        return 0;

    int bytes { 0 };
    cells.applyToCodepoints (index, [&bytes] (char32_t cp)
    {
        bytes += static_cast<int> (juce::CharPointer_UTF8::getBytesRequiredFor (static_cast<juce::juce_wchar> (cp)));
    });
    return bytes;
}

static jam::Union<int32_t, uint32_t> getCellForByte (const jam::AttributedString& cells, int32_t cellCursor, uint32_t byteCursor, int32_t rowEnd, size_t targetByte)
{
    while (cellCursor < rowEnd and static_cast<size_t> (byteCursor) < targetByte)
    {
        byteCursor += static_cast<uint32_t> (getCellLengthBytes (cells, cellCursor));
        ++cellCursor;
    }

    return jam::Union<int32_t, uint32_t>::pack (cellCursor, byteCursor);
}
static void addSpanRuns (jam::AttributedGraphics& graphics, const jam::AttributedString& cells,
                         const jam::Document::Numbers& advances, const jam::GlyphArrangement::Fonts& fonts,
                         const jam::GlyphAtlas::Metrics& metrics, const juce::LookAndFeel& laf,
                         int rowStart, juce::Range<int> span, float indent, float rowTop, float right, int colourId)
{
    if (not span.isEmpty())
    {
        const auto offsetX { static_cast<float> (jam::GlyphArrangement::getAdvance (advances, { rowStart, span.getStart() })) };
        const bool shouldTint { colourId != jam::AttributedChar::colourIdNone and not hasExplicitColour (cells, span) };
        const auto tintColour { shouldTint ? laf.findColour (colourId) : juce::Colour {} };

        for (auto& run : jam::GlyphArrangement::getInstance()->getDrawRuns (cells, span.getStart(), span.getEnd(),
                                                                            { indent + offsetX, rowTop },
                                                                            fonts, metrics, advances, right, laf, {}))
        {
            if (shouldTint)
                run.colour = tintColour;

            graphics.runs.add (std::move (run));
        }
    }
}

CastStyle::CastStyle (juce::ValueTree stateToUse)
    : state (stateToUse)
{
}

int CastStyle::getStatusColourId() const
{
    if (static_cast<int> (state.getProperty (Id::errorCount)) > 0 or static_cast<int> (state.getProperty (Id::exitCode)) != 0)
        return map::ColourId::headerViewDirtyColourId;

    if (static_cast<int> (state.getProperty (Id::warningCount)) > 0)
        return map::ColourId::headerViewWarningColourId;

    return map::ColourId::headerViewTextColourId;
}

void CastStyle::drawLabel (juce::Graphics& g, juce::Label& label)
{
    static const jam::HashMap<juce::Identifier, int> labelColours {
        { Id::projectName, map::ColourId::headerViewAccentColourId },
        { Id::footer,      map::ColourId::footerViewTextColourId   },
    };

    const auto id { juce::Identifier { label.getComponentID() } };
    const auto isFooter { id == Id::footer };
    const auto backgroundId { isFooter ? static_cast<int> (map::ColourId::footerViewBackgroundColourId)
                                       : static_cast<int> (juce::Label::backgroundColourId) };

    g.fillAll (label.findColour (backgroundId));

    if (isFooter and label.getText().contains (juce::String::fromUTF8 (Chars::boxVertical)))
    {
        drawShortcutFooter (g, label);
    }
    else
    {
        const auto colourId { id == Id::status ? getStatusColourId()
                              : (labelColours.contains (id) ? labelColours.at (id) : static_cast<int> (map::ColourId::headerViewLabelColourId)) };

        g.setColour (findColour (colourId));
        g.setFont (label.getFont());
        g.drawText (label.getText(), label.getLocalBounds(), label.getJustificationType(), false);
    }
}

int CastStyle::getMinimumScrollbarThumbSize (juce::ScrollBar&)
{
    static constexpr int minScrollbarThumbSize { 1 };
    return minScrollbarThumbSize;
}

void CastStyle::drawScrollbar (juce::Graphics& g, juce::ScrollBar&, int x, int y, int width, int height,
                               bool isScrollbarVertical, int thumbStartPosition, int thumbSize,
                               bool, bool)
{
    g.setColour (findColour (map::ColourId::paneComponentOutlineColourId));
    g.fillRect (x, y, width, height);

    if (thumbSize > 0)
    {
        g.setColour (findColour (map::ColourId::paneComponentFocusedOutlineColourId));

        if (isScrollbarVertical)
            g.fillRect (x, thumbStartPosition, width, thumbSize);
        else
            g.fillRect (thumbStartPosition, y, thumbSize, height);
    }
}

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
        { CastConsoleDocument::command,       map::ColourId::consoleCommandColourId },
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

void CastStyle::addTokenRuns (jam::AttributedGraphics& graphics, const jam::AttributedString& cells, const jam::Document::Numbers& advances,
                              juce::Range<int> rowSpan, float indent, float rowTop, float right, bool isFilled) const
{
    const auto rowText { jam::AnsiDocument::getText (cells, rowSpan) };
    const auto document { CastConsoleDocument::parse (rowText) };
    const auto& tokens { *document->getRoot()->get<jam::Array<jam::Document::Token>> (Id::tokens) };
    const auto fonts { getMonoFonts() };
    const auto metrics { getMonoMetrics() };
    int cellCursor { rowSpan.getStart() };
    uint32_t byteCursor { 0 };
    int emittedCell { rowSpan.getStart() };

    for (const auto& token : tokens)
    {
        if (const auto colourId { getTokenColourId (token) }; colourId != jam::AttributedChar::colourIdNone)
        {
            const auto [tokenStart, startBytes] { getCellForByte (cells, cellCursor, byteCursor, rowSpan.getEnd(), token.offset()) };
            const auto [tokenEnd, endBytes] { getCellForByte (cells, tokenStart, startBytes, rowSpan.getEnd(), token.span.getEnd()) };

            cellCursor = tokenEnd;
            byteCursor = endBytes;
            addSpanRuns (graphics, cells, advances, fonts, metrics, *this, rowSpan.getStart(), { emittedCell, tokenStart }, indent, rowTop, 0.0f, jam::AttributedChar::colourIdNone);
            addSpanRuns (graphics, cells, advances, fonts, metrics, *this, rowSpan.getStart(), { tokenStart, tokenEnd }, indent, rowTop,
                         tokenEnd == rowSpan.getEnd() and isFilled ? right : 0.0f, colourId);
            emittedCell = tokenEnd;
        }
    }

    addSpanRuns (graphics, cells, advances, fonts, metrics, *this, rowSpan.getStart(), { emittedCell, rowSpan.getEnd() },
                 indent, rowTop, isFilled ? right : 0.0f, jam::AttributedChar::colourIdNone);
}

std::optional<jam::AttributedGraphics> CastStyle::getLineGraphics (const jam::Document::Element& line, float, float width, float) const
{
    if (line.isType<jam::AttributedString> (Id::cells)
        and line.isType<jam::Document::Numbers> (Id::advances)
        and line.isType<jam::Document::Tokens> (Id::row)
        and not jam::AnsiDocument::isGridLine (line))
    {
        jam::AttributedGraphics graphics;
        const auto& cells { *line.get<jam::AttributedString> (Id::cells) };
        const auto& advances { *line.get<jam::Document::Numbers> (Id::advances) };
        const auto indent { getLineIndent (line) };
        const auto isFilled { line.get<bool> (Id::isFilled, false) };
        float rowTop { 0.0f };

        for (const auto& row : *line.get<jam::Document::Tokens> (Id::row))
        {
            const auto rowSpan { juce::Range<int> { static_cast<int> (row.offset()), static_cast<int> (row.span.getEnd()) } };
            const auto rowHeight { static_cast<float> (*row.get<double> (Id::height)) };

            addTokenRuns (graphics, cells, advances, rowSpan, indent, rowTop, width, isFilled);
            rowTop += rowHeight;
        }

        return graphics;
    }

    return {};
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

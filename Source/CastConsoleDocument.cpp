#include "CastConsoleDocument.h"

std::unique_ptr<CastConsoleDocument> CastConsoleDocument::parse (std::string_view lineText)
{
    auto document { std::make_unique<CastConsoleDocument>() };
    document->Document::parse (lineText.data(), static_cast<int> (lineText.size()));
    return document;
}

const jam::Document::Vocabulary& CastConsoleDocument::getVocabulary() const
{
    static const Vocabulary vocabulary { map::code, {}, {}, {}, Chars::backslash };
    return vocabulary;
}

const jam::Bimap<int>& CastConsoleDocument::getKeywords() const
{
    static const jam::SharedInstance<map::ConsoleKeyword> consoleKeywords { std::in_place };
    return *map::ConsoleKeyword::getInstance();
}

std::optional<int> CastConsoleDocument::getLineTokenType (std::string_view source)
{
    static constexpr std::array<std::pair<std::string_view, int>, 3> linePrefixes { {
        { text::Diagnostics::consolePromptPrefix, command },
        { text::Diagnostics::consoleSuccessPrefix, finishSuccess },
        { text::Diagnostics::consoleFailurePrefix, finishFailure },
    } };

    for (const auto& [prefix, tokenType] : linePrefixes)
        if (source.size() >= prefix.size() and source.substr (0, prefix.size()).compare (prefix) == 0)
            return tokenType;

    return {};
}

size_t CastConsoleDocument::getProgressLength (std::string_view source)
{
    if (not source.empty() and source.at (0) == Chars::openBracket)
    {
        size_t index { 1 };

        while (index < source.size() and Document::isDigit (source.at (index)))
            ++index;

        if (index > 1 and index < source.size() and source.at (index) == Chars::slash)
        {
            const auto slashIndex { index };
            ++index;

            while (index < source.size() and Document::isDigit (source.at (index)))
                ++index;

            if (index > slashIndex + 1 and index < source.size() and source.at (index) == Chars::closeBracket)
                return index + 1;
        }
    }

    return 0;
}

bool CastConsoleDocument::isFollowedByColon (std::string_view source, size_t offset) noexcept
{
    return offset < source.size() and source.at (offset) == Chars::colon;
}

size_t CastConsoleDocument::getToken (Cursor& cursor, int segmentType)
{
    if (cursor.getOffset() == 0)
    {
        if (const auto lineType { getLineTokenType (cursor.source) }; lineType.has_value())
        {
            tokens.add ({ 0, cursor.source.size(), *lineType });
            return cursor.source.size();
        }

        if (const auto progressLength { getProgressLength (cursor.source) }; progressLength > 0)
        {
            tokens.add ({ 0, progressLength, progress });
            return progressLength;
        }
    }

    return CodeDocument::getToken (cursor, segmentType);
}

jam::Union<int32_t, int32_t> CastConsoleDocument::getDiagnosticCounts (std::string_view lineText)
{
    const auto document { parse (lineText) };
    const auto& parsedTokens { *document->getRoot()->get<jam::Array<jam::Document::Token>> (Id::tokens) };
    int32_t warnings { 0 };
    int32_t errors { 0 };

    for (const auto& token : parsedTokens)
    {
        if (token.type == command)
            return jam::Union<int32_t, int32_t>::pack (0, 0);

        if (token.type == finishFailure)
        {
            ++errors;
        }
        else if (token.type == map::SyntaxTokenType::keyword and token.contains (Id::key)
                 and isFollowedByColon (lineText, token.span.getEnd()))
        {
            const auto key { *token.get<int> (Id::key) };

            if (key == map::ConsoleKeyword::tokenWarning or key == map::ConsoleKeyword::tokenWarn)
                ++warnings;
            else if (key == map::ConsoleKeyword::tokenError or key == map::ConsoleKeyword::tokenFatal or key == map::ConsoleKeyword::tokenFailed)
                ++errors;
        }
    }

    return jam::Union<int32_t, int32_t>::pack (warnings, errors);
}

std::optional<float> CastConsoleDocument::getProgress (std::string_view source)
{
    if (const auto progressLength { getProgressLength (source) }; progressLength > 0)
    {
        const auto slash { source.find (Chars::slash) };
        const auto current { juce::String::fromUTF8 (source.data() + 1, static_cast<int> (slash - 1)).getIntValue() };
        const auto total { juce::String::fromUTF8 (source.data() + slash + 1, static_cast<int> (progressLength - slash - 2)).getIntValue() };

        if (total > 0)
            return juce::jlimit (0.0f, 1.0f, static_cast<float> (current) / static_cast<float> (total));
    }

    return {};
}

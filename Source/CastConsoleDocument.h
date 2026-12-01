/**
 * @file CastConsoleDocument.h
 * @brief Lightweight `jam::CodeDocument` tokeniser for CAST toolchain console lines.
 */

#pragma once
#include <JuceHeader.h>
#include "generated/Generated.h"

/**
 * @struct CastConsoleDocument
 * @brief Tokenises one toolchain output line into command, status, `[n/N]` progress,
 *        keyword, number, and string spans, and extracts diagnostic counts and build progress.
 */
struct CastConsoleDocument : jam::CodeDocument
{
    /** @brief Custom token types extending `map::SyntaxTokenType::base`. */
    enum TokenType
    {
        command = map::SyntaxTokenType::base + 1,
        finishSuccess,
        finishFailure,
        progress
    };

    /**
     * @brief Parses one plain UTF-8 console line into a tokenised `CastConsoleDocument`.
     * @param lineText  Line text without trailing newline.
     * @return Parsed document owning the root token array.
     */
    static std::unique_ptr<CastConsoleDocument> parse (std::string_view lineText);

    /**
     * @brief Counts warning and error diagnostics in @p lineText (requiring a trailing colon on diagnostic keywords).
     * @param lineText  Plain UTF-8 console line.
     * @return Packed `(warnings, errors)` counts as `jam::Union<int32_t, int32_t>`.
     */
    static jam::Union<int32_t, int32_t> getDiagnosticCounts (std::string_view lineText);

    /**
     * @brief Extracts a `[current/total]` build progress fraction from the start of @p source.
     * @param source  Plain UTF-8 console line.
     * @return Clamped fraction in `[0.0f, 1.0f]` when @p source starts with `[n/N]` (`N > 0`), otherwise `std::nullopt`.
     */
    static std::optional<float> getProgress (std::string_view source);

    /** @brief Returns the code vocabulary used for console tokenisation. */
    const Vocabulary& getVocabulary() const override;

    /** @brief Returns the generated `map::ConsoleKeyword` bimap. */
    const jam::Bimap<int>& getKeywords() const override;

    /** @brief Matches line-prefix and `[n/N]` progress tokens before delegating to `CodeDocument::getToken()`. */
    size_t getToken (Cursor& cursor, int segmentType) override;

private:
    static std::optional<int> getLineTokenType (std::string_view source);
    static size_t getProgressLength (std::string_view source);
    static bool isFollowedByColon (std::string_view source, size_t offset) noexcept;
};

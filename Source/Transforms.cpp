#include "Transforms.h"

jam::String Transforms::toComment (const jam::String& input, const jam::String& extension)
{
    static const jam::SharedInstance<map::CommentSyntax> commentSyntax { std::in_place };

    const auto& syntax { *commentSyntax->at (extension) };
    const auto comment { syntax.get (Id::comment) };
    const auto joined { input.replace (static_cast<char> (Chars::newline), static_cast<char> (Chars::space)) };

    if (comment.isEmpty())
        return toCommentBlock (joined, extension);

    return (comment + static_cast<char> (Chars::space) + joined).trim();
}

std::pair<int, int> Transforms::getDelimiterLines (
    const jam::Strings& lines, const jam::String& beginValue, const jam::String& endValue)
{
    static constexpr int noLine { -1 };

    auto beginLine { noLine };

    for (int lineIndex { 0 }; lineIndex < lines.size() and beginLine < 0; ++lineIndex)
        if (lines.at (lineIndex).contains (beginValue))
            beginLine = lineIndex;

    auto endLine { noLine };

    for (int lineIndex { beginLine + 1 }; beginLine >= 0 and lineIndex < lines.size() and endLine < 0;
         ++lineIndex)
        if (lines.at (lineIndex).contains (endValue))
            endLine = lineIndex;

    return { beginLine, endLine };
}

jam::Strings Transforms::getSplicedLines (const jam::Strings& lines, int beginLine, int endLine,
    const jam::Strings& regionLines, int regionStart, int regionEnd)
{
    jam::Strings spliced;

    for (int lineIndex { 0 }; lineIndex <= beginLine; ++lineIndex)
        spliced.add (lines.at (lineIndex));

    for (int lineIndex { regionStart }; lineIndex < regionEnd; ++lineIndex)
        spliced.add (regionLines.at (lineIndex));

    for (int lineIndex { endLine }; lineIndex < lines.size(); ++lineIndex)
        spliced.add (lines.at (lineIndex));

    return spliced;
}

jam::String Transforms::getJoinedText (const jam::Strings& lines, const jam::String& original)
{
    static const auto newlineText { jam::String::charToString (Chars::newline) };

    auto joined { lines.joinIntoString (newlineText, 0, -1) };

    if (original.endsWith (newlineText) and not joined.endsWith (newlineText))
        joined += newlineText;

    return joined;
}

jam::String Transforms::getTransformedPath (
    const jam::String& relativePath, const jam::String& sourceFilePrefix, const jam::String& targetFilePrefix)
{
    return relativePath.replace (sourceFilePrefix, targetFilePrefix);
}

jam::String
Transforms::toCommentBlock (const jam::String& input, const jam::String& extension)
{
    static const auto spaceText { jam::String::charToString (Chars::space) };
    static const auto newlineText { jam::String::charToString (Chars::newline) };

    static const jam::SharedInstance<map::CommentSyntax> commentSyntax { std::in_place };

    const auto& syntax { *commentSyntax->at (extension) };
    const auto blockOpen { syntax.get (Id::blockOpen) };
    jam::Strings blockLines;

    if (blockOpen.isNotEmpty())
    {
        if (input.indexOf (static_cast<char> (Chars::newline)) < 0)
            return (blockOpen + static_cast<char> (Chars::space) + input
                   + static_cast<char> (Chars::space) + syntax.get (Id::blockClose))
                .trim();

        const auto blockLine { syntax.get (Id::blockLine) };
        const auto prefix { blockLine.isNotEmpty()
                                ? blockLine + static_cast<char> (Chars::space)
                                : jam::String {} };

        blockLines.add (blockOpen);

        for (const auto& proseLine : jam::Strings::fromLines (input))
            blockLines.add (proseLine.isNotEmpty() ? prefix + proseLine : blockLine);

        blockLines.add (blockLine.isNotEmpty()
                             ? spaceText + syntax.get (Id::blockClose)
                             : syntax.get (Id::blockClose));
    }
    else
    {
        const auto prefix { syntax.get (Id::comment) + static_cast<char> (Chars::space) };

        for (const auto& proseLine : jam::Strings::fromLines (input))
            blockLines.add (prefix + proseLine);
    }

    return blockLines.joinIntoString (newlineText, 0, -1);
}

jam::String Transforms::toBrief (const jam::String& input, const jam::String& extension)
{
    static const jam::SharedInstance<map::CommentSyntax> commentSyntax { std::in_place };

    const auto& syntax { *commentSyntax->at (extension) };
    const auto blockOpen { syntax.get (Id::blockOpen) };

    if (blockOpen.isEmpty())
        return toComment (input, extension);

    return (blockOpen + static_cast<char> (Chars::space)
           + syntax.get (Id::brief) + static_cast<char> (Chars::space)
           + input.replace (static_cast<char> (Chars::newline), static_cast<char> (Chars::space))
           + static_cast<char> (Chars::space) + syntax.get (Id::blockClose))
        .trim();
}

jam::String Transforms::getCommentSyntaxKey (const jam::String& file)
{
    static const auto dotText { jam::String::charToString (Chars::dot) };
    static const jam::SharedInstance<map::CommentSyntax> commentSyntax { std::in_place };

    const auto outputFile { juce::File::createFileWithoutCheckingPath (file.toJuceString()) };

    if (auto syntaxEntry { map::manifestSyntax.find (jam::String { outputFile.getFileName() }) };
        syntaxEntry != map::manifestSyntax.end())
    {
        const auto& [syntaxKey, extension] { *syntaxEntry };

        return extension;
    }

    const jam::String extension { outputFile.getFileExtension() };

    if (commentSyntax->contains (extension))
        return extension;

    return dotText + Extensions::h;
}

jam::String Transforms::getFencePrefix (const jam::String& fenceName)
{
    static const auto closeBracket { Chars::enclosure.get (Chars::openBracket) };
    static const auto closeBracketText { jam::String::charToString (closeBracket) };

    if (fenceName.startsWith (static_cast<char> (Chars::openBracket))
        and fenceName.indexOf (static_cast<char> (closeBracket)) >= 0)
        return jam::String::withoutEnclosure (
            jam::String::upTo (fenceName, closeBracketText, true), Chars::openBracket);

    return {};
}

bool Transforms::contains (const jam::String& name) noexcept
{
    return getTransforms().contains (name);
}

jam::String Transforms::getTransformed (const jam::String& name,
                                    const jam::String& input,
                                    const jam::String& extension)
{
    jassert (contains (name));

    return getTransforms().get (name, input, extension);
}

bool Transforms::isWordBoundaryChar (juce::juce_wchar character) noexcept
{
    return character == Chars::nullCharacter
           or not (juce::CharacterFunctions::isLetterOrDigit (character) or character == Chars::underscore);
}

int Transforms::getNextWholeWordMatch (const jam::String& text, const jam::String& word, int cursor)
{
    for (auto position { text.indexOf (word, cursor) }; position >= 0; position = text.indexOf (word, cursor))
    {
        const auto beforeChar { position > 0 ? static_cast<juce::juce_wchar> (static_cast<unsigned char> (text.at (static_cast<size_t> (position - 1)))) : Chars::nullCharacter };
        const auto matchEnd { position + static_cast<int> (word.size()) };
        const auto afterChar { matchEnd < static_cast<int> (text.size()) ? static_cast<juce::juce_wchar> (static_cast<unsigned char> (text.at (static_cast<size_t> (matchEnd)))) : Chars::nullCharacter };

        if (isWordBoundaryChar (beforeChar) and isWordBoundaryChar (afterChar))
            return position;

        cursor = position + 1;
    }

    return -1;
}

jam::String
Transforms::getWordBoundaryReplaced (const jam::String& text, const jam::String& source, const jam::String& target)
{
    jam::String result;
    int cursor { 0 };

    for (auto position { getNextWholeWordMatch (text, source, cursor) }; position >= 0;
         position = getNextWholeWordMatch (text, source, cursor))
    {
        result += text.substring (static_cast<size_t> (cursor), static_cast<size_t> (position)) + target;
        cursor = position + static_cast<int> (source.size());
    }

    result += text.substring (static_cast<size_t> (cursor));
    return result;
}

bool Transforms::containsWholeWord (const jam::String& text, const jam::String& word)
{
    return getNextWholeWordMatch (text, word, 0) >= 0;
}

void Transforms::addCaseTransforms (jam::Function::Map<jam::String, jam::Function::pointerCapacity, jam::String (const jam::String&, const jam::String&)>& map)
{
    map.add (
        jam::String::toCamelCase (jam::Strings::getView (Id::toUpper)),
        [] (const jam::String&, const jam::String& input, const jam::String&)
        {
            return input.toUpperCase();
        });
    map.add (
        jam::String::toCamelCase (jam::Strings::getView (Id::toTitle)),
        [] (const jam::String&, const jam::String& input, const jam::String&)
        {
            return jam::String::toTitleCase (input);
        });
    map.add (
        jam::String::toCamelCase (jam::Strings::getView (Id::toKebab)),
        [] (const jam::String&, const jam::String& input, const jam::String&)
        {
            return jam::String::toKebabCase (input);
        });
    map.add (
        jam::String::toCamelCase (jam::Strings::getView (Id::toPascal)),
        [] (const jam::String&, const jam::String& input, const jam::String&)
        {
            return jam::String::toPascalCase (input);
        });
    map.add (
        jam::String::toCamelCase (jam::Strings::getView (Id::toCamel)),
        [] (const jam::String&, const jam::String& input, const jam::String&)
        {
            return jam::String::toCamelCase (input);
        });
    map.add (
        jam::String::toCamelCase (jam::Strings::getView (Id::toSnake)),
        [] (const jam::String&, const jam::String& input, const jam::String&)
        {
            return jam::String::toSnakeCase (input);
        });
    map.add (
        jam::String::toCamelCase (jam::Strings::getView (Id::toScreamingSnake)),
        [] (const jam::String&, const jam::String& input, const jam::String&)
        {
            return jam::String::toScreamingSnakeCase (input);
        });
}

void Transforms::addEncodingTransforms (jam::Function::Map<jam::String, jam::Function::pointerCapacity, jam::String (const jam::String&, const jam::String&)>& map)
{
    map.add (
        jam::String::toCamelCase (jam::Strings::getView (Id::toUTF8)),
        [] (const jam::String&, const jam::String& input, const jam::String&)
        {
            return jam::Codec::Unicode::getEscapedUtf8 (input);
        });
    map.add (
        jam::String::toCamelCase (jam::Strings::getView (Id::fromUTF8)),
        [] (const jam::String&, const jam::String& input, const jam::String&)
        {
            return jam::Codec::Unicode::getDecoded (input);
        });
    map.add (
        jam::String::toCamelCase (jam::Strings::getView (Id::toLiteral)),
        [] (const jam::String&, const jam::String& input, const jam::String&)
        {
            return jam::String::toLiteral (input);
        });
    map.add (
        jam::String::toCamelCase (jam::Strings::getView (Id::toHex)),
        [] (const jam::String&, const jam::String& input, const jam::String&)
        {
            return jam::Codec::Hex::getPrefixed (input);
        });
    map.add (
        jam::String::toCamelCase (jam::Strings::getView (Id::toCodepoint)),
        [] (const jam::String&, const jam::String& input, const jam::String&)
        {
            return jam::Codec::Unicode::getEncoded (input);
        });
    map.add (
        jam::String::toCamelCase (jam::Strings::getView (Id::fromCodepoint)),
        [] (const jam::String&, const jam::String& input, const jam::String&)
        {
            return jam::Codec::Unicode::getStringLiteral (input);
        });
}

void Transforms::addTextTransforms (jam::Function::Map<jam::String, jam::Function::pointerCapacity, jam::String (const jam::String&, const jam::String&)>& map)
{
    map.add (
        jam::String::toCamelCase (jam::Strings::getView (Id::join)),
        [] (const jam::String&, const jam::String& input, const jam::String&)
        {
            return jam::String::join (input);
        });
    map.add (
        jam::String::toCamelCase (jam::Strings::getView (Id::toFileName)),
        [] (const jam::String&, const jam::String& input, const jam::String&)
        {
            return jam::String::toFileName (input);
        });
}

void Transforms::addCommentTransforms (jam::Function::Map<jam::String, jam::Function::pointerCapacity, jam::String (const jam::String&, const jam::String&)>& map)
{
    map.add (
        jam::String::toCamelCase (jam::Strings::getView (Id::toComment)),
        [] (const jam::String&, const jam::String& input, const jam::String& extension)
        {
            return toComment (input, extension);
        });
    map.add (
        jam::String::toCamelCase (jam::Strings::getView (Id::toCommentBlock)),
        [] (const jam::String&, const jam::String& input, const jam::String& extension)
        {
            return toCommentBlock (input, extension);
        });
    map.add (
        jam::String::toCamelCase (jam::Strings::getView (Id::brief)),
        [] (const jam::String&, const jam::String& input, const jam::String& extension)
        {
            return toBrief (input, extension);
        });
}

const jam::Function::Map<jam::String, jam::Function::pointerCapacity, jam::String (const jam::String&, const jam::String&)>& Transforms::getTransforms() noexcept
{
    static const jam::Function::Map<jam::String, jam::Function::pointerCapacity, jam::String (const jam::String&, const jam::String&)> transforms {
        []()
        {
            jam::Function::Map<jam::String, jam::Function::pointerCapacity, jam::String (const jam::String&, const jam::String&)> map;

            addCaseTransforms (map);
            addEncodingTransforms (map);
            addTextTransforms (map);
            addCommentTransforms (map);

            return map;
        }()
    };

    return transforms;
}

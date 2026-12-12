#include "BinaryDataWriter.h"

juce::Result BinaryDataWriter::toDirectory (const juce::File& outputDirectory, const jam::String& namespaceName, const jam::String& headerName, const juce::Array<juce::File>& inputFiles)
{
    jassert (not inputFiles.isEmpty());

    const auto existence (isInputsExisting (inputFiles));

    if (existence.wasOk())
    {
        const auto originalNames (getOriginalNames (inputFiles));
        const auto uniqueness (isOriginalNamesUnique (originalNames));

        if (uniqueness.wasOk())
            return writeDirectory (outputDirectory, namespaceName, headerName, inputFiles, originalNames);

        return uniqueness;
    }

    return existence;
}

juce::Result BinaryDataWriter::writeDirectory (const juce::File& outputDirectory, const jam::String& namespaceName, const jam::String& headerName, const juce::Array<juce::File>& inputFiles, const jam::Strings& originalNames)
{
    const auto [payloadResult, payloads] (getPayloads (inputFiles));

    if (payloadResult.wasOk())
    {
        const auto symbolNames (getMangledNames (originalNames));
        const auto headerResult { writeTextIfChanged (outputDirectory.getChildFile (headerName.toJuceString()), getHeaderText (namespaceName, symbolNames, payloads)) };

        if (headerResult.wasOk())
            return writeTextIfChanged (outputDirectory.getChildFile (sourceFileName), getSourceText (headerName, namespaceName, symbolNames, originalNames, payloads));

        return headerResult;
    }

    return payloadResult;
}

juce::Result BinaryDataWriter::writeTextIfChanged (const juce::File& file, const jam::String& contents)
{
    const jam::String current { file.loadFileAsString() };
    const auto isWritten { current.compare (contents) == 0
                           or (file.getParentDirectory().createDirectory().wasOk()
                               and file.replaceWithText (contents.toJuceString(), false, false, jam::String::charToString (Chars::newline).c_str())) };

    return isWritten
               ? juce::Result::ok()
               : juce::Result::fail (file.getFullPathName() + Id::diagnosticSeparator.toString().toJuceString() + text::Diagnostics::failOutputWrite);
}

juce::Result BinaryDataWriter::isInputsExisting (const juce::Array<juce::File>& inputFiles)
{
    for (const auto& file : inputFiles)
        if (not file.existsAsFile())
            return juce::Result::fail (file.getFullPathName() + Id::diagnosticSeparator.toString().toJuceString() + text::Diagnostics::failNotFound);

    return juce::Result::ok();
}

juce::Result BinaryDataWriter::isOriginalNamesUnique (const jam::Strings& originalNames)
{
    jam::Strings seenNames;

    for (int index { 0 }; index < originalNames.size(); ++index)
    {
        const jam::String originalName { originalNames.getView (index) };

        if (seenNames.contains (originalName))
            return juce::Result::fail ((jam::String { text::Diagnostics::failDuplicate } + originalName + static_cast<char> (Chars::doubleQuote)).toJuceString());

        seenNames.add (originalName);
    }

    return juce::Result::ok();
}

std::pair<juce::Result, std::vector<juce::MemoryBlock>> BinaryDataWriter::getPayloads (const juce::Array<juce::File>& inputFiles)
{
    std::vector<juce::MemoryBlock> payloads;

    for (const auto& file : inputFiles)
    {
        juce::MemoryBlock payload;

        if (not file.loadFileAsData (payload))
            return { juce::Result::fail (file.getFullPathName() + Id::diagnosticSeparator.toString().toJuceString() + text::Diagnostics::failNotFound), {} };

        payloads.push_back (std::move (payload));
    }

    return { juce::Result::ok(), std::move (payloads) };
}

jam::Strings BinaryDataWriter::getOriginalNames (const juce::Array<juce::File>& inputFiles)
{
    jam::Strings originalNames;

    for (const auto& file : inputFiles)
        originalNames.add (jam::String { file.getFileName() });

    return originalNames;
}

jam::Strings BinaryDataWriter::getMangledNames (const jam::Strings& originalNames)
{
    jam::Strings symbolNames;

    for (int index { 0 }; index < originalNames.size(); ++index)
        symbolNames.add (getUniqueName (symbolNames, getMangledName (originalNames.getView (index))));

    return symbolNames;
}

jam::String BinaryDataWriter::getMangledName (std::string_view originalFilename)
{
    jam::String mangledName;
    size_t offset { 0 };

    while (offset < originalFilename.size())
    {
        const auto [codepoint, byteCount] (jam::Codec::Utf8::getDecoded (originalFilename.substr (offset)));
        mangledName.pushBack (isAsciiAlphanumeric (codepoint) ? static_cast<char> (codepoint) : static_cast<char> (Chars::underscore));
        offset += byteCount;
    }

    const std::string_view mangledView { mangledName };
    const auto needsLeadingUnderscore { isAsciiDigit (static_cast<char32_t> (mangledView.at (0))) };

    return needsLeadingUnderscore ? jam::String::prependWithUnderscore (mangledName, {}) : mangledName;
}

jam::String BinaryDataWriter::getUniqueName (const jam::Strings& names, const jam::String& mangledName)
{
    jam::String uniqueName { mangledName };
    int suffix { firstSuffix };

    while (names.contains (uniqueName))
    {
        uniqueName = jam::String::appendWithUnderscore (mangledName, jam::String { suffix });
        ++suffix;
    }

    return uniqueName;
}

bool BinaryDataWriter::isAsciiDigit (char32_t character)
{
    return character >= U'0' and character <= U'9';
}

bool BinaryDataWriter::isAsciiAlphanumeric (char32_t character)
{
    return isAsciiDigit (character)
           or (character >= U'A' and character <= U'Z')
           or (character >= U'a' and character <= U'z');
}

jam::String BinaryDataWriter::getHeaderText (const jam::String& namespaceName, const jam::Strings& symbolNames, const std::vector<juce::MemoryBlock>& payloads)
{
    jam::String contents { headerOpening };
    contents += namespaceName;
    contents += namespaceOpening;

    for (int index { 0 }; index < symbolNames.size(); ++index)
        contents += getHeaderResource (jam::String { symbolNames.getView (index) }, payloads.at (static_cast<size_t> (index)));

    contents += headerCountOpening;
    contents += jam::String { static_cast<int> (payloads.size()) };
    contents += headerCountClosing;
    contents += headerFooter;

    return contents;
}

jam::String BinaryDataWriter::getHeaderResource (const jam::String& symbolName, const juce::MemoryBlock& payload)
{
    return jam::String { headerResourceOpening } + symbolName + headerResourceSizeOpening + symbolName + headerResourceSizeSuffix + jam::String { static_cast<int64_t> (payload.getSize()) } + headerResourceClosing;
}

jam::String BinaryDataWriter::getSourceText (const jam::String& headerName, const jam::String& namespaceName, const jam::Strings& symbolNames, const jam::Strings& originalNames, const std::vector<juce::MemoryBlock>& payloads)
{
    jam::String contents { sourceOpening };
    contents += headerName;
    contents += sourceIncludes;
    contents += namespaceName;
    contents += namespaceOpening;

    for (int index { 0 }; index < symbolNames.size(); ++index)
        contents += getResourceDefinition (index, jam::String { symbolNames.getView (index) }, payloads.at (static_cast<size_t> (index)));

    contents += sourceNamedResourceListOpening;
    contents += getLiteralList (symbolNames);
    contents += listClosing;
    contents += sourceOriginalFilenamesOpening;
    contents += getLiteralList (originalNames);
    contents += listClosing;
    contents += sourcePointersOpening;
    contents += symbolNames.joinIntoString (listSeparator);
    contents += listClosing;
    contents += sourceSizesOpening;
    contents += getSizeList (payloads);
    contents += listClosing;
    contents += lookupSourceText;
    contents += sourceFooter;

    return contents;
}

jam::String BinaryDataWriter::getResourceDefinition (int index, const jam::String& symbolName, const juce::MemoryBlock& payload)
{
    const jam::String arrayName { jam::String { resourceArrayPrefix } + jam::String { index } };

    jam::String contents { dataArrayOpening };
    contents += arrayName;
    contents += dataArrayBodyOpening;
    contents += getHexText (payload);
    contents += dataArrayClosing;
    contents += symbolName;
    contents += resourcePointerCast;
    contents += arrayName;
    contents += resourcePointerClosing;

    return contents;
}

jam::String BinaryDataWriter::getHexText (const juce::MemoryBlock& data)
{
    static constexpr size_t hexEntryBytes { 10 };
    static constexpr size_t hexTokenBytes { 5 };
    jam::MemoryOutputStream stream { (data.getSize() + 1) * hexEntryBytes };

    for (size_t byteIndex { 0 }; byteIndex <= data.getSize(); ++byteIndex)
    {
        const auto byte { byteIndex < data.getSize() ? static_cast<std::uint8_t> (data[byteIndex]) : nulByte };
        const auto highDigit { jam::Codec::Hex::lowerDigits.at (static_cast<size_t> ((byte >> jam::Codec::Hex::nibbleShift) & jam::Codec::Hex::nibbleMask)) };
        const auto lowDigit { jam::Codec::Hex::lowerDigits.at (static_cast<size_t> (byte & jam::Codec::Hex::nibbleMask)) };
        const std::string_view prefixView { byteIndex % bytesPerLine == 0 ? linePrefix : spacePrefix };
        const std::array<char, hexTokenBytes> hexToken { hexPrefix[0], hexPrefix[1], highDigit, lowDigit, commaText[0] };

        stream.write (prefixView.data(), prefixView.size());
        stream.write (hexToken.data(), hexToken.size());
    }

    return jam::String { static_cast<const char*> (stream.getData()), stream.getDataSize() };
}

jam::String BinaryDataWriter::getLiteralList (const jam::Strings& values)
{
    jam::Strings literals;

    for (int index { 0 }; index < values.size(); ++index)
        literals.add (jam::String::toLiteral (values.getView (index)));

    return literals.joinIntoString (listSeparator);
}

jam::String BinaryDataWriter::getSizeList (const std::vector<juce::MemoryBlock>& payloads)
{
    jam::Strings sizes;

    for (const auto& payload : payloads)
        sizes.add (jam::String { static_cast<int64_t> (payload.getSize()) });

    return sizes.joinIntoString (listSeparator);
}

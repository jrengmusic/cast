#include "BinaryDataWriter.h"

jam::Result BinaryDataWriter::toDirectory (const jam::ArgumentList& arguments)
{
    static constexpr int binaryOutputDirectoryCount { 1 };
    const auto paths (arguments.getPositionalArguments());

    if (paths.size() > binaryOutputDirectoryCount)
    {
        const auto cwd { jam::File::getCurrentWorkingDirectory() };
        const auto outputDirectory { cwd.getChildFile (paths.at (0)) };
        jam::Array<jam::File> inputFiles;

        for (int index { binaryOutputDirectoryCount }; index < paths.size(); ++index)
            inputFiles.add (cwd.getChildFile (paths.at (index)));

        const jam::String namespaceOption { arguments.getValueForOption (getNamespaceFlag()) };
        const jam::String headerOption { arguments.getValueForOption (getHeaderFlag()) };
        const jam::String namespaceName { namespaceOption.isEmpty() ? jam::String { text::Tokens::defaultNamespace } : namespaceOption };
        const jam::String headerName { headerOption.isEmpty() ? jam::String { text::Tokens::defaultHeader } : headerOption };

        return toDirectory (outputDirectory, namespaceName, headerName, inputFiles);
    }

    return jam::Result::fail (jam::String { Id::doubleDash.toStringView() } + Id::binary.toStringView() + Id::diagnosticSeparator + text::Diagnostics::failBinaryArguments);
}

jam::Result BinaryDataWriter::toDirectory (const jam::File& outputDirectory, const jam::String& namespaceName, const jam::String& headerName, const jam::Array<jam::File>& inputFiles)
{
    EXPECT (not inputFiles.isEmpty());

    const auto existence { isInputsExisting (inputFiles) };

    if (existence.wasOk())
    {
        const auto originalNames (getOriginalNames (inputFiles));
        const auto uniqueness { isOriginalNamesUnique (originalNames) };

        if (uniqueness.wasOk())
            return writeDirectory (outputDirectory, namespaceName, headerName, inputFiles, originalNames);

        return uniqueness;
    }

    return existence;
}

const jam::String& BinaryDataWriter::getNamespaceFlag()
{
    static const jam::String namespaceFlag { jam::String { Id::doubleDash.toStringView() } + Id::namespaceName.toStringView() };
    return namespaceFlag;
}

const jam::String& BinaryDataWriter::getHeaderFlag()
{
    static const jam::String headerFlag { jam::String { Id::doubleDash.toStringView() } + Id::header.toStringView() };
    return headerFlag;
}

jam::Result BinaryDataWriter::writeDirectory (const jam::File& outputDirectory, const jam::String& namespaceName, const jam::String& headerName, const jam::Array<jam::File>& inputFiles, const jam::Strings& originalNames)
{
    const auto [payloadResult, payloads] { getPayloads (inputFiles) };

    if (payloadResult.wasOk())
    {
        const auto symbolNames (getMangledNames (originalNames));
        const auto headerResult { writeTextIfChanged (outputDirectory.getChildFile (headerName), getHeaderText (namespaceName, symbolNames, payloads)) };

        if (headerResult.wasOk())
            return writeTextIfChanged (outputDirectory.getChildFile (text::Tokens::sourceFileName), getSourceText (headerName, namespaceName, symbolNames, originalNames, payloads));

        return headerResult;
    }

    return payloadResult;
}

jam::Result BinaryDataWriter::writeTextIfChanged (const jam::File& file, const jam::String& contents)
{
    const jam::String current { file.loadFileAsString() };
    const auto isWritten { current.compare (contents) == 0
                           or (file.getParentDirectory().createDirectory().wasOk()
                               and file.replaceWithText (contents).wasOk()) };

    return isWritten
               ? jam::Result::ok()
               : jam::Result::fail (file.getFullPathName() + Id::diagnosticSeparator + text::Diagnostics::failOutputWrite);
}

jam::Result BinaryDataWriter::isInputsExisting (const jam::Array<jam::File>& inputFiles)
{
    for (const auto& file : inputFiles)
        if (not file.existsAsFile())
            return jam::Result::fail (file.getFullPathName() + Id::diagnosticSeparator + text::Diagnostics::failNotFound);

    return jam::Result::ok();
}

jam::Result BinaryDataWriter::isOriginalNamesUnique (const jam::Strings& originalNames)
{
    for (int index { 0 }; index < originalNames.size(); ++index)
    {
        const auto originalName { originalNames.getView (index) };

        if (originalNames.indexOf (originalName) < index)
            return jam::Result::fail (jam::String { text::Diagnostics::failDuplicate } + originalName + static_cast<char> (Chars::doubleQuote));
    }

    return jam::Result::ok();
}

std::pair<jam::Result, jam::Array<jam::MemoryBlock>> BinaryDataWriter::getPayloads (const jam::Array<jam::File>& inputFiles)
{
    jam::Array<jam::MemoryBlock> payloads;

    for (const auto& file : inputFiles)
    {
        const auto stream { file.createInputStream() };

        if (stream == nullptr)
            return { jam::Result::fail (file.getFullPathName() + Id::diagnosticSeparator + text::Diagnostics::failNotFound), jam::Array<jam::MemoryBlock> {} };

        payloads.add (stream->readIntoMemoryBlock());
    }

    return { jam::Result::ok(), std::move (payloads) };
}

jam::Strings BinaryDataWriter::getOriginalNames (const jam::Array<jam::File>& inputFiles)
{
    jam::Strings originalNames;

    for (const auto& file : inputFiles)
        originalNames.add (file.getFileName());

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
        mangledName.pushBack (jam::Codec::Ascii::isLetterOrDigit (codepoint) ? static_cast<char> (codepoint) : static_cast<char> (Chars::underscore));
        offset += byteCount;
    }

    const auto needsLeadingUnderscore { jam::Codec::Ascii::isDigit (mangledName.at (0)) };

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

jam::String BinaryDataWriter::getHeaderText (const jam::String& namespaceName, const jam::Strings& symbolNames, const jam::Array<jam::MemoryBlock>& payloads)
{
    jam::String contents { text::Tokens::headerOpening };
    contents += namespaceName;
    contents += text::Tokens::namespaceOpening;

    for (int index { 0 }; index < symbolNames.size(); ++index)
        contents += getHeaderResource (symbolNames.getView (index), payloads.at (index));

    contents += text::Tokens::headerCountOpening;
    contents += jam::String { static_cast<int> (payloads.size()) };
    contents += text::Tokens::headerCountClosing;
    contents += text::Tokens::headerFooter;

    return contents;
}

jam::String BinaryDataWriter::getHeaderResource (std::string_view symbolName, const jam::MemoryBlock& payload)
{
    return jam::String { text::Tokens::headerResourceOpening } + symbolName + text::Tokens::headerResourceSizeOpening + symbolName + text::Tokens::headerResourceSizeSuffix + jam::String { static_cast<int64_t> (payload.getSize()) } + text::Tokens::headerResourceClosing;
}

jam::String BinaryDataWriter::getSourceText (const jam::String& headerName, const jam::String& namespaceName, const jam::Strings& symbolNames, const jam::Strings& originalNames, const jam::Array<jam::MemoryBlock>& payloads)
{
    jam::String contents { text::Tokens::sourceOpening };
    contents += headerName;
    contents += text::Tokens::sourceIncludes;
    contents += namespaceName;
    contents += text::Tokens::namespaceOpening;

    for (int index { 0 }; index < symbolNames.size(); ++index)
        contents += getResourceDefinition (index, symbolNames.getView (index), payloads.at (index));

    contents += text::Tokens::sourceNamedResourceListOpening;
    contents += getLiteralList (symbolNames);
    contents += text::Tokens::listClosing;
    contents += text::Tokens::sourceOriginalFilenamesOpening;
    contents += getLiteralList (originalNames);
    contents += text::Tokens::listClosing;
    contents += text::Tokens::sourcePointersOpening;
    contents += symbolNames.joinIntoString (text::Tokens::listSeparator);
    contents += text::Tokens::listClosing;
    contents += text::Tokens::sourceSizesOpening;
    contents += getSizeList (payloads);
    contents += text::Tokens::listClosing;
    contents += text::Tokens::lookupSourceText;
    contents += text::Tokens::sourceFooter;

    return contents;
}

jam::String BinaryDataWriter::getResourceDefinition (int index, std::string_view symbolName, const jam::MemoryBlock& payload)
{
    const jam::String arrayName { jam::String { text::Tokens::resourceArrayPrefix } + jam::String { index } };

    jam::String contents { text::Tokens::dataArrayOpening };
    contents += arrayName;
    contents += text::Tokens::dataArrayBodyOpening;
    contents += getHexText (payload);
    contents += text::Tokens::dataArrayClosing;
    contents += symbolName;
    contents += text::Tokens::resourcePointerCast;
    contents += arrayName;
    contents += text::Tokens::resourcePointerClosing;

    return contents;
}

jam::String BinaryDataWriter::getHexText (const jam::MemoryBlock& data)
{
    static constexpr size_t hexEntryBytes { 10 };
    static constexpr size_t hexTokenBytes { 5 };
    jam::MemoryOutputStream stream { (data.getSize() + 1) * hexEntryBytes };

    for (size_t byteIndex { 0 }; byteIndex <= data.getSize(); ++byteIndex)
    {
        const auto byte { byteIndex < data.getSize() ? static_cast<std::uint8_t> (data.at (byteIndex)) : nulByte };
        const auto highDigit { jam::Codec::Hex::lowerDigits.at (static_cast<size_t> ((byte >> jam::Codec::Hex::nibbleShift) & jam::Codec::Hex::nibbleMask)) };
        const auto lowDigit { jam::Codec::Hex::lowerDigits.at (static_cast<size_t> (byte & jam::Codec::Hex::nibbleMask)) };
        const std::string_view prefixView { byteIndex % bytesPerLine == 0 ? text::Tokens::linePrefix : text::Tokens::spacePrefix };
        const std::array<char, hexTokenBytes> hexToken { text::Tokens::hexPrefix.at (0), text::Tokens::hexPrefix.at (1), highDigit, lowDigit, text::Tokens::commaText.at (0) };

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

    return literals.joinIntoString (text::Tokens::listSeparator);
}

jam::String BinaryDataWriter::getSizeList (const jam::Array<jam::MemoryBlock>& payloads)
{
    jam::Strings sizes;

    for (const auto& payload : payloads)
        sizes.add (jam::String { static_cast<int64_t> (payload.getSize()) });

    return sizes.joinIntoString (text::Tokens::listSeparator);
}

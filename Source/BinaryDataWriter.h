#pragma once
#include <JuceHeader.h>
#include "generated/Generated.h"

/** @brief Writes C++17 binary resource headers and sources compatible with BinaryData ABI. */
struct BinaryDataWriter
{
    static constexpr const char* defaultNamespace { "BinaryData" };
    static constexpr const char* defaultHeader { "BinaryData.h" };

    static juce::Result toDirectory (const juce::File& outputDirectory, const jam::String& namespaceName, const jam::String& headerName, const juce::Array<juce::File>& inputFiles);

private:
    static constexpr const char* sourceFileName { "BinaryData.cpp" };
    static constexpr const char* hexPrefix { "0x" };
    static constexpr const char* commaText { "," };
    static constexpr const char* listSeparator { ", " };
    static constexpr const char* linePrefix { "\n    " };
    static constexpr const char* spacePrefix { " " };
    static constexpr const char* resourceArrayPrefix { "resourceData" };
    static constexpr const char* headerOpening { "#pragma once\n\nnamespace " };
    static constexpr const char* namespaceOpening { "\n{\n" };
    static constexpr const char* headerResourceOpening { "    extern const char* " };
    static constexpr const char* headerResourceSizeOpening { ";\n    const int " };
    static constexpr const char* headerResourceSizeSuffix { "Size = " };
    static constexpr const char* headerResourceClosing { ";\n\n" };
    static constexpr const char* headerCountOpening { "    const int namedResourceListSize = " };
    static constexpr const char* headerCountClosing { ";\n" };
    static constexpr const char* headerFooter { "    extern const char* namedResourceList[];\n    extern const char* originalFilenames[];\n    const char* getNamedResource (const char* resourceNameUTF8, int& dataSizeInBytes);\n    const char* getNamedResourceOriginalFilename (const char* resourceNameUTF8);\n}\n" };
    static constexpr const char* sourceOpening { "#include \"" };
    static constexpr const char* sourceIncludes { "\"\n#include <cstring>\n\nnamespace " };
    static constexpr const char* dataArrayOpening { "static const unsigned char " };
    static constexpr const char* dataArrayBodyOpening { "[] = {" };
    static constexpr const char* dataArrayClosing { "\n};\nconst char* " };
    static constexpr const char* resourcePointerCast { " = reinterpret_cast<const char*> (" };
    static constexpr const char* resourcePointerClosing { ");\n\n" };
    static constexpr const char* sourceNamedResourceListOpening { "const char* namedResourceList[] = { " };
    static constexpr const char* sourceOriginalFilenamesOpening { "const char* originalFilenames[] = { " };
    static constexpr const char* sourcePointersOpening { "static const char* const resourcePointers[] = { " };
    static constexpr const char* sourceSizesOpening { "static const int resourceSizes[] = { " };
    static constexpr const char* listClosing { " };\n" };
    static constexpr const char* lookupSourceText { "const char* getNamedResource (const char* resourceNameUTF8, int& dataSizeInBytes)\n{\n    for (int index { 0 }; index < namedResourceListSize; ++index)\n        if (std::strcmp (namedResourceList[index], resourceNameUTF8) == 0)\n        {\n            dataSizeInBytes = resourceSizes[index];\n            return resourcePointers[index];\n        }\n\n    dataSizeInBytes = 0;\n    return nullptr;\n}\n\nconst char* getNamedResourceOriginalFilename (const char* resourceNameUTF8)\n{\n    for (int index { 0 }; index < namedResourceListSize; ++index)\n        if (std::strcmp (namedResourceList[index], resourceNameUTF8) == 0)\n            return originalFilenames[index];\n\n    return nullptr;\n}\n" };
    static constexpr const char* sourceFooter { "}\n" };
    static constexpr std::uint8_t nulByte { 0 };
    static constexpr size_t bytesPerLine { 16 };
    static constexpr int firstSuffix { 2 };

    static juce::Result writeDirectory (const juce::File& outputDirectory, const jam::String& namespaceName, const jam::String& headerName, const juce::Array<juce::File>& inputFiles, const jam::Strings& originalNames);
    static juce::Result writeTextIfChanged (const juce::File& file, const jam::String& contents);
    static juce::Result isInputsExisting (const juce::Array<juce::File>& inputFiles);
    static juce::Result isOriginalNamesUnique (const jam::Strings& originalNames);
    static std::pair<juce::Result, std::vector<juce::MemoryBlock>> getPayloads (const juce::Array<juce::File>& inputFiles);
    static jam::Strings getOriginalNames (const juce::Array<juce::File>& inputFiles);
    static jam::Strings getMangledNames (const jam::Strings& originalNames);
    static jam::String getMangledName (std::string_view originalFilename);
    static jam::String getUniqueName (const jam::Strings& names, const jam::String& mangledName);
    static bool isAsciiDigit (char32_t character);
    static bool isAsciiAlphanumeric (char32_t character);
    static jam::String getHeaderText (const jam::String& namespaceName, const jam::Strings& symbolNames, const std::vector<juce::MemoryBlock>& payloads);
    static jam::String getHeaderResource (const jam::String& symbolName, const juce::MemoryBlock& payload);
    static jam::String getSourceText (const jam::String& headerName, const jam::String& namespaceName, const jam::Strings& symbolNames, const jam::Strings& originalNames, const std::vector<juce::MemoryBlock>& payloads);
    static jam::String getResourceDefinition (int index, const jam::String& symbolName, const juce::MemoryBlock& payload);
    static jam::String getHexText (const juce::MemoryBlock& data);
    static jam::String getLiteralList (const jam::Strings& values);
    static jam::String getSizeList (const std::vector<juce::MemoryBlock>& payloads);

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (BinaryDataWriter)
};

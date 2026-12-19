#pragma once
#include <jam.h>
#include "generated/Generated.h"

/**
 * @struct BinaryDataWriter
 * @brief Writes one C++ header and one C++ source that hold the bytes of the input files, with
 *        the BinaryData interface: the @c --binary lane. BinaryDataWriter keeps no state.
 */
struct BinaryDataWriter
{
    /**
     * @brief Runs the @c --binary lane.
     *
     * @param arguments The command line. The first positional argument is the output folder;
     *                  each next one is an input file. Each path resolves against the working
     *                  directory. @c --namespace and @c --header replace the default namespace
     *                  and header names.
     * @returns jam::Result::ok() when both files hold the resources, or the failure of the
     *          arguments, an input, a duplicate file name or a write.
     */
    static jam::Result toDirectory (const jam::ArgumentList& arguments);

private:
    /** @brief The byte that ends each resource array. */
    static constexpr std::uint8_t nulByte { 0 };
    /** @brief The bytes written on each line of a resource array. */
    static constexpr size_t bytesPerLine { 16 };
    /** @brief The first number appended to a symbol name that is already taken. */
    static constexpr int firstSuffix { 2 };

    /**
     * @brief Writes the header and the source when each input exists and each file name is unique.
     *
     * @param outputDirectory The folder of the two files.
     * @param namespaceName   The namespace of the resources.
     * @param headerName      The file name of the header.
     * @param inputFiles      The input files. Must not be empty.
     * @returns jam::Result::ok(), or the failure of the first absent input, the first duplicate
     *          file name, or the write.
     */
    static jam::Result toDirectory (const jam::File& outputDirectory, const jam::String& namespaceName, const jam::String& headerName, const jam::Array<jam::File>& inputFiles);

    /** @brief Returns the @c --namespace flag text. */
    static const jam::String& getNamespaceFlag();

    /** @brief Returns the @c --header flag text. */
    static const jam::String& getHeaderFlag();

    /**
     * @brief Reads the inputs, then writes the header and the source into @p outputDirectory.
     *
     * @param outputDirectory The folder of the two files.
     * @param namespaceName   The namespace of the resources.
     * @param headerName      The file name of the header.
     * @param inputFiles      The input files.
     * @param originalNames   The file name of each input, in input order.
     * @returns jam::Result::ok(), or the failure of the read or of the first write.
     */
    static jam::Result writeDirectory (const jam::File& outputDirectory, const jam::String& namespaceName, const jam::String& headerName, const jam::Array<jam::File>& inputFiles, const jam::Strings& originalNames);

    /**
     * @brief Writes @p contents to @p file only when the file holds other text, creating the
     *        parent folder.
     *
     * @param file     The output file.
     * @param contents The text of the file.
     * @returns jam::Result::ok() when the file holds @p contents, or the write failure.
     */
    static jam::Result writeTextIfChanged (const jam::File& file, const jam::String& contents);

    /**
     * @brief Answers whether each input exists as a file.
     *
     * @param inputFiles The input files.
     * @returns jam::Result::ok(), or a failure that names the first absent input.
     */
    static jam::Result isInputsExisting (const jam::Array<jam::File>& inputFiles);

    /**
     * @brief Answers whether each file name occurs once.
     *
     * @param originalNames The file name of each input.
     * @returns jam::Result::ok(), or a failure that names the first duplicate.
     */
    static jam::Result isOriginalNamesUnique (const jam::Strings& originalNames);

    /**
     * @brief Reads the bytes of each input.
     *
     * @param inputFiles The input files.
     * @returns jam::Result::ok() and the bytes in input order, or the failure of the first input
     *          that does not open, with no bytes.
     */
    static std::pair<jam::Result, jam::Array<jam::MemoryBlock>> getPayloads (const jam::Array<jam::File>& inputFiles);

    /** @brief Returns the file name of each input, in input order. */
    static jam::Strings getOriginalNames (const jam::Array<jam::File>& inputFiles);

    /**
     * @brief Returns the symbol name of each file name, in order. A symbol name that is already
     *        taken gets a number suffix.
     */
    static jam::Strings getMangledNames (const jam::Strings& originalNames);

    /**
     * @brief Returns @p originalFilename as a C++ identifier: each character that is not an ASCII
     *        letter or digit becomes an underscore, and a leading digit gets an underscore before it.
     */
    static jam::String getMangledName (std::string_view originalFilename);

    /**
     * @brief Returns @p mangledName, or @p mangledName with the first free number suffix from
     *        firstSuffix when @p names already holds it.
     */
    static jam::String getUniqueName (const jam::Strings& names, const jam::String& mangledName);

    /**
     * @brief Returns the header text: one declaration and one size for each resource, and the
     *        resource count.
     */
    static jam::String getHeaderText (const jam::String& namespaceName, const jam::Strings& symbolNames, const jam::Array<jam::MemoryBlock>& payloads);

    /** @brief Returns the header declaration and the size constant of one resource. */
    static jam::String getHeaderResource (std::string_view symbolName, const jam::MemoryBlock& payload);

    /**
     * @brief Returns the source text: each resource array, the lists of symbol names, file names,
     *        pointers and sizes, and the lookup functions.
     */
    static jam::String getSourceText (const jam::String& headerName, const jam::String& namespaceName, const jam::Strings& symbolNames, const jam::Strings& originalNames, const jam::Array<jam::MemoryBlock>& payloads);

    /** @brief Returns the byte array of resource @p index and the pointer named @p symbolName. */
    static jam::String getResourceDefinition (int index, std::string_view symbolName, const jam::MemoryBlock& payload);

    /**
     * @brief Returns the bytes of @p data and one terminating zero byte as hexadecimal literals,
     *        bytesPerLine on each line.
     */
    static jam::String getHexText (const jam::MemoryBlock& data);

    /** @brief Returns each of @p values as a C++ string literal, separated by the list separator. */
    static jam::String getLiteralList (const jam::Strings& values);

    /** @brief Returns the size of each payload, separated by the list separator. */
    static jam::String getSizeList (const jam::Array<jam::MemoryBlock>& payloads);

    JAM_DECLARE_NON_COPYABLE (BinaryDataWriter)
};

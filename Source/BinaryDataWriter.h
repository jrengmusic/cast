/**
 * @file BinaryDataWriter.h
 * @brief Stateless C++ resource generator for the `cast --binary` lane.
 */

#pragma once
#include <jam.h>
#include "generated/Generated.h"

/**
 * @struct BinaryDataWriter
 * @brief Generates a `BinaryData` C++ header and source pair from input files for `cast --binary`.
 *
 * Exists so build graphs embed static assets into C++ targets without external Python or shell
 * scripts. Validates that every input file exists and every basename is unique before reading
 * bytes, mangles filenames into collision-free C++ identifiers, appends a trailing NUL byte to
 * every payload array for string-safe access, and writes outputs only when content changes so
 * Ninja skips downstream recompilation at fixpoint.
 *
 * Call `toDirectory()` on any thread during CLI dispatch or build-time asset generation. Use
 * `BinaryDataWriter` for C++ byte embedding; use `Pack` for `.zip` and `.dmg` archives, and use
 * `IconWriter` for `.icns` and `.ico` icon bundles.
 *
 * @code{.cpp}
 * const char* argv[] { "cast", "--binary", "Builds/BinaryData", "Source/tools.json" };
 * const jam::ArgumentList arguments { 4, argv };
 * const jam::Result status { BinaryDataWriter::toDirectory (arguments) };
 * @endcode
 *
 * @see Pack, IconWriter
 */
struct BinaryDataWriter
{
    /**
     * @brief Parses `--binary` command-line arguments and writes the generated C++ header and source.
     *
     * Expects the output directory as the first positional argument and one or more input file
     * paths after it, resolved against the current working directory. Optional `--namespace` and
     * `--header` flags override `BinaryData` and `BinaryData.h`.
     *
     * @param arguments Parsed CLI argument list starting after `--binary`.
     * @return `jam::Result::ok()` when both output files match the input resources, or a failure
     *         diagnostic for missing arguments, a missing input file, a duplicate basename, or an
     *         I/O write error.
     */
    static jam::Result toDirectory (const jam::ArgumentList& arguments);

private:
    /** @brief Trailing zero byte appended after every payload array so text assets remain NUL-terminated. */
    static constexpr std::uint8_t nulByte { 0 };
    /** @brief Number of hexadecimal byte literals formatted onto each source line. */
    static constexpr size_t bytesPerLine { 16 };
    /** @brief Starting integer suffix appended when two distinct filenames mangle to the same C++ symbol. */
    static constexpr int firstSuffix { 2 };

    /**
     * @brief Validates input existence and basename uniqueness, then writes the C++ resource pair.
     *
     * @param outputDirectory Destination directory receiving the generated header and `.cpp` file.
     * @param namespaceName   C++ namespace enclosing all generated symbols and lookup functions.
     * @param headerName      Basename of the generated header file included by the generated source.
     * @param inputFiles      Non-empty list of input files to embed, in declaration order.
     * @pre `not inputFiles.isEmpty()`.
     * @return `jam::Result::ok()` on success, or the first existence, uniqueness, read, or write failure.
     */
    static jam::Result toDirectory (const jam::File& outputDirectory, const jam::String& namespaceName, const jam::String& headerName, const jam::Array<jam::File>& inputFiles);

    /**
     * @brief Builds and caches the `--namespace` CLI option token from `Id::namespaceName`.
     *
     * @return Reference to the static `--namespace` option string.
     */
    static const jam::String& getNamespaceFlag();

    /**
     * @brief Builds and caches the `--header` CLI option token from `Id::header`.
     *
     * @return Reference to the static `--header` option string.
     */
    static const jam::String& getHeaderFlag();

    /**
     * @brief Loads all input payloads and writes the generated header and source into @p outputDirectory.
     *
     * @param outputDirectory Destination directory for @p headerName and `BinaryData.cpp`.
     * @param namespaceName   C++ namespace enclosing all resource declarations and definitions.
     * @param headerName      Filename of the generated header inside @p outputDirectory.
     * @param inputFiles      Validated input files to read in order.
     * @param originalNames   Basename of each file in @p inputFiles, in matching index order.
     * @return `jam::Result::ok()` when both files hold the rendered text, or the first read or write failure.
     */
    static jam::Result writeDirectory (const jam::File& outputDirectory, const jam::String& namespaceName, const jam::String& headerName, const jam::Array<jam::File>& inputFiles, const jam::Strings& originalNames);

    /**
     * @brief Writes @p contents to @p file only when existing disk bytes differ, creating parent directories first.
     *
     * Preserves filesystem timestamps at fixpoint so Ninja does not rebuild targets that link the
     * generated `BinaryData` translation unit.
     *
     * @param file     Destination file to compare and update.
     * @param contents Complete UTF-8 C++ source or header text.
     * @return `jam::Result::ok()` when @p file already matches or writes cleanly, or an output write failure.
     */
    static jam::Result writeTextIfChanged (const jam::File& file, const jam::String& contents);

    /**
     * @brief Verifies that every entry in @p inputFiles exists on disk as a regular file.
     *
     * @param inputFiles Candidate input files resolved from CLI positional arguments.
     * @return `jam::Result::ok()` when every file exists, or a not-found failure naming the first missing path.
     */
    static jam::Result isInputsExisting (const jam::Array<jam::File>& inputFiles);

    /**
     * @brief Verifies that no two input files share the same basename before runtime lookup table generation.
     *
     * `BinaryData::getNamedResourceOriginalFilename` indexes resources by basename, so duplicate
     * basenames from different directories would shadow earlier entries.
     *
     * @param originalNames Basenames extracted from the input file list.
     * @return `jam::Result::ok()` when every basename is unique, or a duplicate failure naming the collision.
     */
    static jam::Result isOriginalNamesUnique (const jam::Strings& originalNames);

    /**
     * @brief Reads the raw bytes of every file in @p inputFiles into memory blocks.
     *
     * @param inputFiles Validated input files to read sequentially.
     * @return Pair of `jam::Result::ok()` and payload blocks in input order, or the first open failure and an empty array.
     */
    static std::pair<jam::Result, jam::Array<jam::MemoryBlock>> getPayloads (const jam::Array<jam::File>& inputFiles);

    /**
     * @brief Extracts the filename component (with extension, without directory) of each file in @p inputFiles.
     *
     * @param inputFiles Input file list in CLI order.
     * @return Ordered list of basenames matching @p inputFiles.
     */
    static jam::Strings getOriginalNames (const jam::Array<jam::File>& inputFiles);

    /**
     * @brief Converts @p originalNames into unique C++ identifier names in matching index order.
     *
     * Disambiguates collisions where distinct filenames (for example `a-b.txt` and `a_b.txt`) map
     * to the same mangled identifier by appending an incrementing numeric suffix starting at `firstSuffix`.
     *
     * @param originalNames Unique input basenames in declaration order.
     * @return Unique C++ symbol names corresponding one-to-one with @p originalNames.
     */
    static jam::Strings getMangledNames (const jam::Strings& originalNames);

    /**
     * @brief Sanitizes one filename into a valid C++ identifier token.
     *
     * Replaces any UTF-8 codepoint outside ASCII `[A-Za-z0-9]` with `_`, and prefixes `_` when the
     * first character is an ASCII digit so the symbol cannot start with a number.
     *
     * @param originalFilename Borrowed UTF-8 basename to sanitize.
     * @return Valid C++ identifier string prior to collision disambiguation.
     */
    static jam::String getMangledName (std::string_view originalFilename);

    /**
     * @brief Disambiguates @p mangledName against identifiers already assigned in @p names.
     *
     * @param names       Symbol names already claimed by earlier inputs.
     * @param mangledName Candidate C++ identifier for the current input.
     * @return @p mangledName if unused, otherwise `<mangledName>_<N>` for the lowest unused `N >= firstSuffix`.
     */
    static jam::String getUniqueName (const jam::Strings& names, const jam::String& mangledName);

    /**
     * @brief Renders the complete C++ header text declaring all embedded resource pointers, byte sizes, and lookup helpers.
     *
     * @param namespaceName Target C++ namespace enclosing the declarations.
     * @param symbolNames   Unique mangled C++ symbol names in resource order.
     * @param payloads      Raw file byte blocks matching @p symbolNames one-to-one.
     * @return Complete UTF-8 text of the generated `.h` file.
     */
    static jam::String getHeaderText (const jam::String& namespaceName, const jam::Strings& symbolNames, const jam::Array<jam::MemoryBlock>& payloads);

    /**
     * @brief Renders the `extern const char*` pointer and `const int` byte-size declaration for one resource.
     *
     * @param symbolName Unique C++ symbol name of the resource.
     * @param payload    Raw bytes of the resource; its byte count sets `<symbolName>Size`.
     * @return Header declaration fragment for @p symbolName.
     */
    static jam::String getHeaderResource (std::string_view symbolName, const jam::MemoryBlock& payload);

    /**
     * @brief Renders the complete C++ translation unit defining all byte arrays, metadata tables, and lookup functions.
     *
     * @param headerName    Header filename emitted in the `#include` directive at the top of the source file.
     * @param namespaceName Target C++ namespace enclosing the definitions.
     * @param symbolNames   Unique C++ symbol names in resource order.
     * @param originalNames Original input basenames in resource order.
     * @param payloads      Raw file byte blocks in resource order.
     * @return Complete UTF-8 text of `BinaryData.cpp`.
     */
    static jam::String getSourceText (const jam::String& headerName, const jam::String& namespaceName, const jam::Strings& symbolNames, const jam::Strings& originalNames, const jam::Array<jam::MemoryBlock>& payloads);

    /**
     * @brief Renders one `static const unsigned char` byte array and its public `const char*` alias in the source file.
     *
     * @param index      Zero-based resource ordinal naming the internal `temp_binary_data_<index>` array.
     * @param symbolName Public C++ symbol bound to the byte array.
     * @param payload    Raw bytes formatted as hexadecimal literals plus one trailing `nulByte`.
     * @return C++ definition block for resource @p index.
     */
    static jam::String getResourceDefinition (int index, std::string_view symbolName, const jam::MemoryBlock& payload);

    /**
     * @brief Formats @p data plus one trailing `nulByte` as comma-separated lowercase hex literals wrapped at `bytesPerLine`.
     *
     * @param data Raw resource bytes to encode.
     * @return Multi-line hexadecimal initializer body without outer braces.
     */
    static jam::String getHexText (const jam::MemoryBlock& data);

    /**
     * @brief Formats @p values as a comma-separated list of escaped C++ string literals.
     *
     * @param values Strings to quote and join for array initialization.
     * @return Joined C++ string-literal initializer text.
     */
    static jam::String getLiteralList (const jam::Strings& values);

    /**
     * @brief Formats the byte lengths of @p payloads as a comma-separated integer list excluding the trailing `nulByte`.
     *
     * @param payloads Resource byte blocks in declaration order.
     * @return Joined decimal byte-size initializer text.
     */
    static jam::String getSizeList (const jam::Array<jam::MemoryBlock>& payloads);

    JAM_DECLARE_NON_COPYABLE (BinaryDataWriter)
};

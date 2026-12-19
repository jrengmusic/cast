#pragma once
#include <jam.h>
#if JAM_WINDOWS
#include <windows.h>
#endif
#include "generated/Generated.h"

/**
 * @struct ZipWriter
 * @brief Encodes files, folders, and symbolic links into one ZIP archive
 *        and writes it to disk, write-if-different.
 *
 * ZipWriter keeps no state. It stores symbolic links and folders without
 * compression and deflates regular files. On Windows, each entry records its
 * DOS attribute bits. Entry timestamps are fixed, so the same inputs always
 * give the same archive bytes.
 */
struct ZipWriter
{
    /**
     * @brief Builds the archive of @p items and @p links and writes it to
     *        @p archive when its bytes differ from the file on disk.
     *
     * @param archive The archive file to write. Its parent directory is
     *                created when absent.
     * @param items   The files, folders, and symbolic links to store. A
     *                folder is stored with all its descendants, and each
     *                entry name starts with the item's own file name.
     * @param links   The extra symbolic-link entries, each key the entry
     *                name and each value the link target.
     * @returns jam::Result::ok() when the archive is written or already
     *          identical, or a failure naming @p archive when the archive
     *          exceeds the entry-count or size limit or the write fails.
     */
    static jam::Result toFile (const jam::File& archive, const jam::Array<jam::File>& items, const jam::HashMap<jam::String, jam::String>& links);

private:
    /** Compression level used for regular files. */
    static constexpr int compressionLevel { 9 };
    /** Unix mode of a symbolic-link entry. */
    static constexpr uint32_t linkMode { 0120755 };
    /** Bit position of the Unix mode in the external attributes. */
    static constexpr int modeShift { 16 };
   #if JAM_WINDOWS
    /** Unix mode of a regular file on Windows hosts. */
    static constexpr uint32_t fileMode { 0100644 };
    /** Unix mode of a folder on Windows hosts. */
    static constexpr uint32_t folderMode { 0040755 };
    /** Windows file attribute bits that the low byte of the external attributes records. */
    static constexpr uint32_t dosAttributeMask { FILE_ATTRIBUTE_READONLY | FILE_ATTRIBUTE_HIDDEN | FILE_ATTRIBUTE_SYSTEM | FILE_ATTRIBUTE_DIRECTORY };
   #endif
    /** Largest entry count the end record can hold. */
    static constexpr int maxEntryCount { (std::numeric_limits<uint16_t>::max)() };
    /** Largest archive size the 32-bit offsets can address. */
    static constexpr uint64_t maxArchiveSize { (std::numeric_limits<uint32_t>::max)() };

    /**
     * @brief Returns the Unix mode of @p entry.
     *
     * On Windows the mode comes from the entry type. On other hosts it is
     * the @c st_mode that @c lstat reports.
     *
     * @param entry The file, folder, or symbolic link to read.
     * @returns The Unix mode of @p entry.
     */
    static uint32_t getMode (const jam::File& entry);

    /**
     * @brief Returns the DOS attribute bits of @p entry.
     *
     * On Windows the bits are the ReadOnly, Hidden, System, and Directory
     * attributes. On other hosts the result is zero.
     *
     * @param entry The file, folder, or symbolic link to read.
     * @returns The bits for the low byte of the external attributes.
     */
    static uint32_t getDosAttributes (const jam::File& entry);

    /**
     * @brief Returns the external attributes of @p entry.
     *
     * @param entry The file, folder, or symbolic link to read.
     * @returns The Unix mode in the high 16 bits and the DOS attribute bits
     *          in the low byte.
     */
    static uint32_t getAttributes (const jam::File& entry);

    /**
     * @brief Returns the bytes stored for @p entry.
     *
     * @param entry The entry to read.
     * @returns The link target text of a symbolic link, the file bytes of
     *          a regular file, or an empty block for a folder.
     */
    static jam::MemoryBlock getContent (const jam::File& entry);

    /**
     * @brief Lists @p item and, when it is a real folder, all its
     *        descendants.
     *
     * @param item The root of the walk.
     * @returns @p item first, then its descendants sorted by entry name.
     *          Symbolic links are not followed.
     */
    static jam::Array<jam::File> getEntries (const jam::File& item);

    /**
     * @brief Returns the archive name of @p entry.
     *
     * @param entry The entry to name.
     * @param item  The item @p entry belongs to. Its file name is the
     *              first path segment.
     * @returns The name with forward slashes, with a trailing slash when
     *          @p entry is a real folder.
     */
    static jam::String getEntryName (const jam::File& entry, const jam::File& item);

    /**
     * @brief Encodes the whole archive.
     *
     * @param items The files, folders, and symbolic links to store.
     * @param links The extra symbolic-link entries.
     * @returns The archive bytes, or @c std::nullopt when the entry count
     *          or the size exceeds the format limit.
     */
    static std::optional<jam::MemoryBlock> getArchive (const jam::Array<jam::File>& items, const jam::HashMap<jam::String, jam::String>& links);

    JAM_DECLARE_NON_COPYABLE (ZipWriter)
};

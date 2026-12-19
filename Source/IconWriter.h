#pragma once
#include <jam.h>
#include "generated/Generated.h"

#if JAM_MAC
/**
 * @struct IconWriter
 * @brief Writes a custom Finder icon onto a bundle folder with extended
 *        attributes.
 *
 * The icon is the file that the @c CFBundleIconFile key of the bundle
 * @c Info.plist names. The writer puts the icon bytes into the resource fork
 * of the file @c Icon\\r in the bundle root. It sets the custom-icon flag on
 * the bundle folder. IconWriter keeps no state.
 */
struct IconWriter
{
    /**
     * @brief Writes the custom icon of a bundle.
     *
     * The function does nothing when the @c Info.plist of the bundle has no
     * @c CFBundleIconFile key.
     *
     * @param bundle The bundle folder.
     * @returns Ok, or the failure that names the path of the icon, the icon
     *          file, or the bundle that did not read or write.
     */
    static jam::Result toBundle (const jam::File& bundle);

private:
    /**
     * @brief Reads the icon file name from an @c Info.plist.
     *
     * @param propertyList The @c Info.plist file.
     * @returns The value of the @c CFBundleIconFile key. It is empty when the
     *          file does not exist or the key is absent.
     */
    static jam::String getIconName (const jam::File& propertyList);

    /**
     * @brief Writes the @c Icon\\r file and sets the Finder information of
     *        the bundle.
     *
     * The @c Icon\\r file gets the resource fork of @p icon and the invisible
     * flag. The bundle gets the custom-icon flag. An existing @c Icon\\r file
     * is replaced.
     *
     * @param bundle The bundle folder.
     * @param icon   The icon file, in the format of the icon resource.
     * @returns Ok, or the failure that names the path that did not read or
     *          write.
     */
    static jam::Result toIconFile (const jam::File& bundle, const jam::File& icon);

    /**
     * @brief Encodes a resource fork with one icon resource.
     *
     * @param icon The icon bytes.
     * @returns The fork header, the padding to the data offset, the resource
     *          length, @p icon, and the resource map.
     */
    static jam::MemoryBlock getResourceFork (const jam::MemoryBlock& icon);

    /**
     * @brief Encodes the resource map of the fork.
     *
     * @param header The fork header. The map starts with a copy of it.
     * @returns The map with one type and one reference, and no name list.
     */
    static jam::MemoryBlock getResourceMap (const jam::MemoryBlock& header);

    /**
     * @brief Encodes the Finder information attribute.
     *
     * @param finderFlags The Finder flags.
     * @returns The block of finderInfoSize bytes. It holds @p finderFlags
     *          at its flags offset and zero in each other byte.
     */
    static jam::MemoryBlock getFinderInfo (uint16_t finderFlags);

    /**
     * @brief Sets one extended attribute on a file.
     *
     * The function does not follow a symbolic link.
     *
     * @param file          The file or folder.
     * @param attributeName The name of the attribute.
     * @param value         The attribute bytes.
     * @returns True when the attribute is set.
     */
    static bool setAttribute (const jam::File& file, const char* attributeName, const jam::MemoryBlock& value);

    /** Offset of the resource data in the fork, in bytes. */
    static constexpr int dataOffset { 256 };
    /** Length of the resource map, in bytes. */
    static constexpr int mapLength { 50 };
    /** Size of the length field that precedes the resource data, in bytes. */
    static constexpr size_t resourceLengthSize { 4 };
    /** Offset of the type list from the start of the map, in bytes. */
    static constexpr short typeListOffset { 28 };
    /** Offset of the name list from the start of the map, in bytes. It equals the map length, so the list is empty. */
    static constexpr short nameListOffset { static_cast<short> (mapLength) };
    /** Offset of the reference list from the start of the type list, in bytes. */
    static constexpr short referenceListOffset { 10 };
    /** Resource identifier of the custom icon. */
    static constexpr short customIconId { -16455 };
    /** Name offset value of a resource with no name. */
    static constexpr short noName { -1 };
    /** Count minus one of the types and of the references. Each count is one. */
    static constexpr short lastEntryIndex { 0 };
    /** Offset of the Finder flags in the Finder information, in bytes. */
    static constexpr size_t finderFlagsOffset { 8 };
    /** Size of the Finder information attribute, in bytes. */
    static constexpr size_t finderInfoSize { 32 };
    /** Finder flag that marks a folder with a custom icon. */
    static constexpr uint16_t customIconFlag { 0x0400 };
    /** Finder flag that hides a file. */
    static constexpr uint16_t invisibleFlag { 0x4000 };
    /** Size of the map fields that the fork does not use, in bytes. */
    static constexpr size_t mapReservedSize { 8 };
    /** Size of the reference fields after the name offset, in bytes. */
    static constexpr size_t referenceTailSize { 8 };

    JAM_DECLARE_NON_COPYABLE (IconWriter)
};
#endif

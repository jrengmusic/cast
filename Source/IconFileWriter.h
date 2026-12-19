#pragma once
#include <jam.h>
#include "generated/Generated.h"

/**
 * @struct IconFileWriter
 * @brief Writes one icon file, @c icns or @c ico, from square images: the
 *        @c --icon lane.
 *
 * An @c icns file holds one PNG chunk for each size from 16 to 1024 that the
 * largest input covers. An @c ico file holds the sizes 16, 32, 48 and 256:
 * the 256 entry holds PNG bytes, and each smaller entry holds a 32-bit bitmap
 * and a 1-bit mask. Each size comes from the smallest input that is at least
 * that size. IconFileWriter keeps no state.
 */
struct IconFileWriter
{
    /**
     * @brief Runs the @c --icon lane.
     *
     * @param arguments The command line. The first positional argument is
     *                  the output file; each next one is an input image. Each
     *                  path resolves against the working directory.
     * @returns jam::Result::ok() when the icon file holds the icon, or the
     *          failure of the arguments, the extension, an image or the
     *          write.
     */
    static jam::Result toFile (const jam::ArgumentList& arguments);

private:
    /** @brief Width of the @c ico entry that holds PNG bytes in place of a bitmap. */
    static constexpr int icoPngWidth { 256 };
    /** @brief Colour planes of each @c ico entry and bitmap. */
    static constexpr int16_t icoPlaneCount { 1 };
    /** @brief Size of the @c BITMAPINFOHEADER that opens each @c ico bitmap. */
    static constexpr int bmpInfoHeaderBytes { 40 };
    /** @brief Bits per pixel of each @c ico entry and bitmap. */
    static constexpr int16_t bitsPerPixel { 32 };
    /** @brief Pixels that one byte of the 1-bit mask covers. */
    static constexpr int bitsPerMaskByte { 8 };
    /** @brief Highest alpha that the bitmap and the mask write as transparent. */
    static constexpr int transparencyThreshold { 5 };
    /** @brief Value of each reserved byte of an @c ico entry and of each mask padding byte. */
    static constexpr uint8_t icoUnusedByte { 0 };

    /**
     * @brief Writes the icon file in the format that the extension of
     *        @p outputFile selects. The file is written only when its bytes
     *        differ.
     *
     * @param outputFile The icon file; its extension is @c icns or @c ico.
     * @param imageFiles The input images.
     * @returns jam::Result::ok() when the file holds the icon, or the failure
     *          of the extension, an image or the write.
     */
    static jam::Result toFile (const jam::File& outputFile, const jam::Array<jam::File>& imageFiles);

    /**
     * @brief Decodes each input image. The check runs before the first write.
     *
     * @param imageFiles The input images.
     * @returns jam::Result::ok() and the images in input order, or the failure
     *          of the first image that is absent, does not decode, or is not
     *          square.
     */
    static std::pair<jam::Result, jam::Array<jam::Image>> getImages (const jam::Array<jam::File>& imageFiles);

    /**
     * @brief Returns the smallest image that is at least @p size wide,
     *        rescaled to @p size with high-quality resampling.
     *
     * @param images The decoded square images.
     * @param size   The width and height of the result.
     * @returns The rescaled image, or an invalid image when every input is
     *          smaller than @p size.
     */
    static jam::Image getScaledImage (const jam::Array<jam::Image>& images, int size);

    /**
     * @brief Encodes the @c icns file.
     *
     * @param images The decoded square images.
     * @returns The @c icns magic, the total size, then one PNG chunk for each
     *          size that the largest input covers.
     */
    static jam::MemoryBlock getIcns (const jam::Array<jam::Image>& images);

    /**
     * @brief Encodes the @c ico file.
     *
     * @param images The decoded square images.
     * @returns The header, the directory, then the payload of each size that
     *          the largest input covers.
     */
    static jam::MemoryBlock getIco (const jam::Array<jam::Image>& images);

    /**
     * @brief Returns the bytes of one mask row, padded to 4 bytes.
     *
     * @param width The width of the image in pixels.
     * @returns The row size of the 1-bit mask.
     */
    static int getMaskStride (int width);

    /**
     * @brief Returns the size of the pixels and the mask of one bitmap.
     *
     * @param width  The width of the image in pixels.
     * @param height The height of the image in pixels.
     * @returns The bytes after the @c BITMAPINFOHEADER.
     */
    static size_t getIcoImageSize (int width, int height);

    /**
     * @brief Returns the size of one bitmap with its @c BITMAPINFOHEADER.
     *
     * @param width  The width of the image in pixels.
     * @param height The height of the image in pixels.
     * @returns The bytes of the bitmap entry.
     */
    static size_t getIcoBitmapSize (int width, int height);

    /**
     * @brief Writes the 32-bit BGRA pixels of @p image, bottom row first. A
     *        pixel at or below the transparency threshold is written as zero.
     *
     * @param stream The stream of the @c ico file.
     * @param image  The image of the entry.
     */
    static void writeIcoPixels (jam::MemoryOutputStream& stream, const jam::Image& image);

    /**
     * @brief Writes the 1-bit mask of @p image, bottom row first. A bit is set
     *        for each pixel at or below the transparency threshold.
     *
     * @param stream The stream of the @c ico file.
     * @param image  The image of the entry.
     */
    static void writeIcoMask (jam::MemoryOutputStream& stream, const jam::Image& image);

    /**
     * @brief Writes one bitmap entry: the @c BITMAPINFOHEADER, the pixels and
     *        the mask.
     *
     * @param stream The stream of the @c ico file.
     * @param image  The image of the entry.
     */
    static void writeIcoBitmap (jam::MemoryOutputStream& stream, const jam::Image& image);

    /**
     * @brief Returns the payload size of one @c ico entry.
     *
     * @param image    The image of the entry.
     * @param largePng The PNG bytes of the 256 entry.
     * @returns The bitmap size for an image below 256 pixels, or the size of
     *          @p largePng.
     */
    static size_t getIcoPayloadSize (const jam::Image& image, const jam::MemoryBlock& largePng);

    /**
     * @brief Writes one directory entry for each image: dimensions, planes,
     *        bits per pixel, payload size and payload offset.
     *
     * @param stream   The stream of the @c ico file, after the header.
     * @param images   The scaled images, in entry order.
     * @param largePng The PNG bytes of the 256 entry.
     */
    static void writeIcoDirectory (jam::MemoryOutputStream& stream, const jam::Array<jam::Image>& images, const jam::MemoryBlock& largePng);

    JAM_DECLARE_NON_COPYABLE (IconFileWriter)
};

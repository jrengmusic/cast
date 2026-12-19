#include "IconFileWriter.h"

int IconFileWriter::getMaskStride (int width)
{
    static constexpr int maskAlignment { 4 };

    return (width / bitsPerMaskByte + maskAlignment - 1) & ~ (maskAlignment - 1);
}

size_t IconFileWriter::getIcoImageSize (int width, int height)
{
    static constexpr int bytesPerPixel { 4 };

    return static_cast<size_t> (height * width * bytesPerPixel + height * getMaskStride (width));
}

size_t IconFileWriter::getIcoBitmapSize (int width, int height)
{
    return static_cast<size_t> (bmpInfoHeaderBytes) + getIcoImageSize (width, height);
}

void IconFileWriter::writeIcoPixels (jam::MemoryOutputStream& stream, const jam::Image& image)
{
    static constexpr int32_t transparentPixel { 0 };

    for (int row { image.getHeight() - 1 }; row >= 0; --row)
        for (int column { 0 }; column < image.getWidth(); ++column)
        {
            const auto pixel { image.getPixelAt (column, row) };

            if (pixel.getAlpha() <= transparencyThreshold)
                stream.writeInt (transparentPixel);
            else
            {
                stream.writeByte (pixel.getBlue());
                stream.writeByte (pixel.getGreen());
                stream.writeByte (pixel.getRed());
                stream.writeByte (pixel.getAlpha());
            }
        }
}

void IconFileWriter::writeIcoMask (jam::MemoryOutputStream& stream, const jam::Image& image)
{
    const int width { image.getWidth() };
    const int paddingBytes { getMaskStride (width) - width / bitsPerMaskByte };

    for (int row { image.getHeight() - 1 }; row >= 0; --row)
    {
        for (int column { 0 }; column < width; column += bitsPerMaskByte)
        {
            int mask { 0 };

            for (int bit { 0 }; bit < bitsPerMaskByte; ++bit)
            {
                mask <<= 1;

                if (image.getPixelAt (column + bit, row).getAlpha() <= transparencyThreshold)
                    mask |= 1;
            }

            stream.writeByte (static_cast<uint8_t> (mask));
        }

        stream.writeRepeatedByte (icoUnusedByte, static_cast<size_t> (paddingBytes));
    }
}

void IconFileWriter::writeIcoBitmap (jam::MemoryOutputStream& stream, const jam::Image& image)
{
    static constexpr int bitmapMaskCount { 2 };
    static constexpr int32_t bmpUnusedField { 0 };
    const int width { image.getWidth() };
    const int height { image.getHeight() };

    stream.writeInt (bmpInfoHeaderBytes);
    stream.writeInt (width);
    stream.writeInt (height * bitmapMaskCount);
    stream.writeShort (icoPlaneCount);
    stream.writeShort (bitsPerPixel);
    stream.writeInt (bmpUnusedField);
    stream.writeInt (static_cast<int32_t> (getIcoImageSize (width, height)));
    stream.writeInt (bmpUnusedField);
    stream.writeInt (bmpUnusedField);
    stream.writeInt (bmpUnusedField);
    stream.writeInt (bmpUnusedField);
    writeIcoPixels (stream, image);
    writeIcoMask (stream, image);
}

size_t IconFileWriter::getIcoPayloadSize (const jam::Image& image, const jam::MemoryBlock& largePng)
{
    return image.getWidth() < icoPngWidth ? getIcoBitmapSize (image.getWidth(), image.getHeight()) : largePng.getSize();
}

void IconFileWriter::writeIcoDirectory (jam::MemoryOutputStream& stream, const jam::Array<jam::Image>& images, const jam::MemoryBlock& largePng)
{
    static constexpr int icoHeaderBytes { 6 };
    static constexpr int icoEntryBytes { 16 };
    static constexpr uint8_t icoMaxDimensionByte { 0 };
    size_t offset { static_cast<size_t> (icoHeaderBytes + icoEntryBytes * images.size()) };

    for (const auto& image : images)
    {
        const auto dimensionByte { static_cast<uint8_t> (image.getWidth() == icoPngWidth ? icoMaxDimensionByte : image.getWidth()) };
        const auto payloadSize { getIcoPayloadSize (image, largePng) };

        stream.writeByte (dimensionByte);
        stream.writeByte (dimensionByte);
        stream.writeByte (icoUnusedByte);
        stream.writeByte (icoUnusedByte);
        stream.writeShort (icoPlaneCount);
        stream.writeShort (bitsPerPixel);
        stream.writeInt (static_cast<int32_t> (payloadSize));
        stream.writeInt (static_cast<int32_t> (offset));
        offset += payloadSize;
    }
}

jam::Result IconFileWriter::toFile (const jam::ArgumentList& arguments)
{
    static constexpr int iconOutputCount { 1 };
    const auto paths (arguments.getPositionalArguments());

    if (paths.size() > iconOutputCount)
    {
        const auto workingDirectory { jam::File::getCurrentWorkingDirectory() };
        const auto outputFile { workingDirectory.getChildFile (paths.at (0)) };
        jam::Array<jam::File> imageFiles;

        for (int index { iconOutputCount }; index < paths.size(); ++index)
            imageFiles.add (workingDirectory.getChildFile (paths.at (index)));

        return toFile (outputFile, imageFiles);
    }

    return jam::Result::fail (jam::String { Id::doubleDash.toStringView() } + Id::icon.toStringView() + Id::diagnosticSeparator + text::Diagnostics::failIconArguments);
}

jam::Result IconFileWriter::toFile (const jam::File& outputFile, const jam::Array<jam::File>& imageFiles)
{
    static const jam::Function::Map<jam::String, jam::Function::pointerCapacity, jam::MemoryBlock (const jam::Array<jam::Image>&)> iconFormats {
        []()
        {
            jam::Function::Map<jam::String, jam::Function::pointerCapacity, jam::MemoryBlock (const jam::Array<jam::Image>&)> formats;

            formats.add (Id::icns, [] (const jam::String&, const jam::Array<jam::Image>& images) { return getIcns (images); });
            formats.add (Id::ico, [] (const jam::String&, const jam::Array<jam::Image>& images) { return getIco (images); });

            return formats;
        }()
    };

    const jam::String extension { outputFile.getFileExtension().substring (1) };

    if (not iconFormats.contains (extension))
        return jam::Result::fail (outputFile.getFullPathName() + Id::diagnosticSeparator + text::Diagnostics::failIconExtension);

    const auto [imageResult, images] { getImages (imageFiles) };

    if (imageResult.wasOk())
    {
        const auto bytes { iconFormats.get (extension, images) };
        const auto isWritten { outputFile.loadFileAsData() == bytes
                               or (outputFile.getParentDirectory().createDirectory().wasOk()
                                   and outputFile.replaceWithData (bytes).wasOk()) };

        return isWritten
                   ? jam::Result::ok()
                   : jam::Result::fail (outputFile.getFullPathName() + Id::diagnosticSeparator + text::Diagnostics::failOutputWrite);
    }

    return imageResult;
}

std::pair<jam::Result, jam::Array<jam::Image>> IconFileWriter::getImages (const jam::Array<jam::File>& imageFiles)
{
    jam::ImageLoader imageLoader {};

    jam::Array<jam::Image> images;

    for (const auto& imageFile : imageFiles)
    {
        const jam::Image image { jam::ImageLoader::getFromFile (imageFile) };

        if (not image.isValid() or image.getWidth() != image.getHeight())
            return { jam::Result::fail (imageFile.getFullPathName() + Id::diagnosticSeparator + text::Diagnostics::failIconImage), std::move (images) };

        images.add (image);
    }

    return { jam::Result::ok(), std::move (images) };
}

jam::Image IconFileWriter::getScaledImage (const jam::Array<jam::Image>& images, int size)
{
    jam::Image smallest;

    for (const auto& image : images)
        if (image.getWidth() >= size and (not smallest.isValid() or image.getWidth() < smallest.getWidth()))
            smallest = image;

    return smallest.isValid() ? smallest.rescaled (size, size, jam::Image::highResamplingQuality) : smallest;
}

jam::MemoryBlock IconFileWriter::getIcns (const jam::Array<jam::Image>& images)
{
    static constexpr std::array<std::pair<int, std::string_view>, 7> icnsChunks { { { 16, text::Tokens::icon16Type }, { 32, text::Tokens::icon32Type }, { 64, text::Tokens::icon64Type }, { 128, text::Tokens::icon128Type }, { 256, text::Tokens::icon256Type }, { 512, text::Tokens::icon512Type }, { 1024, text::Tokens::icon1024Type } } };
    static constexpr size_t chunkHeaderBytes { 8 };
    jam::Array<jam::MemoryBlock> pngs;

    for (const auto& [chunkSize, chunkType] : icnsChunks)
    {
        const auto scaled { getScaledImage (images, chunkSize) };

        if (scaled.isValid())
            pngs.add (jam::ImageLoader::encodePng (scaled));
    }

    size_t totalSize { chunkHeaderBytes };

    for (const auto& png : pngs)
        totalSize += chunkHeaderBytes + png.getSize();

    jam::MemoryBlock icns;
    jam::MemoryOutputStream stream { icns, false };
    stream.writeText (Id::icns.toStringView());
    stream.writeIntBigEndian (static_cast<int32_t> (totalSize));

    for (int index { 0 }; index < pngs.size(); ++index)
    {
        const auto& [chunkSize, chunkType] { icnsChunks.at (static_cast<size_t> (index)) };
        const auto& png { pngs.at (index) };
        stream.writeText (chunkType);
        stream.writeIntBigEndian (static_cast<int32_t> (chunkHeaderBytes + png.getSize()));
        stream.write (png.getData(), png.getSize());
    }

    return icns;
}

jam::MemoryBlock IconFileWriter::getIco (const jam::Array<jam::Image>& images)
{
    static constexpr std::array<int, 4> icoSizes { 16, 32, 48, 256 };
    static constexpr int16_t icoReserved { 0 };
    static constexpr int16_t icoImageType { 1 };
    jam::Array<jam::Image> scaledImages;
    jam::MemoryBlock largePng;

    for (const auto size : icoSizes)
    {
        const auto scaled { getScaledImage (images, size) };

        if (scaled.isValid())
        {
            scaledImages.add (scaled);

            if (scaled.getWidth() == icoPngWidth)
                largePng = jam::ImageLoader::encodePng (scaled);
        }
    }

    jam::MemoryBlock ico;
    jam::MemoryOutputStream stream { ico, false };
    stream.writeShort (icoReserved);
    stream.writeShort (icoImageType);
    stream.writeShort (static_cast<int16_t> (scaledImages.size()));
    writeIcoDirectory (stream, scaledImages, largePng);

    for (const auto& image : scaledImages)
    {
        if (image.getWidth() == icoPngWidth)
            stream.write (largePng.getData(), largePng.getSize());
        else
            writeIcoBitmap (stream, image);
    }

    return ico;
}

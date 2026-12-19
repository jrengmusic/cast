#include "AliasWriter.h"

jam::MemoryBlock AliasWriter::getAlias (const jam::String& volumeName, const jam::String& fileName)
{
    jam::MemoryBlock encoded;
    jam::MemoryOutputStream alias (encoded, false);
    alias << getFixedRecord (volumeName, fileName);
    alias << getTags (volumeName, fileName);

    const auto recordLength { static_cast<short> (alias.getDataSize()) };
    alias.setPosition (recordLengthOffset);
    alias.writeShortBigEndian (recordLength);
    return encoded;
}

jam::MemoryBlock AliasWriter::getUnicodeUnits (const jam::String& text)
{
    jam::Array<char16_t> units;
    units.resize (static_cast<int> (jam::Codec::Utf16::getEncodedSize (text)));
    jam::Codec::Utf16::setEncoded (text, units);

    jam::MemoryBlock encoded;
    jam::MemoryOutputStream unicode (encoded, false);

    for (const auto unit : units)
        unicode.writeShortBigEndian (static_cast<short> (unit));

    return encoded;
}

jam::MemoryBlock AliasWriter::getFixedRecord (const jam::String& volumeName, const jam::String& fileName)
{
    jam::MemoryBlock encoded;
    jam::MemoryOutputStream record (encoded, false);
    record.writeRepeatedByte (0, appInfoSize);
    record.writeShortBigEndian (recordLengthPlaceholder);
    record.writeShortBigEndian (aliasVersion);
    record.writeShortBigEndian (fileType);
    record << getPascalString (volumeName, volumeNameSize);
    record.writeIntBigEndian (noDate);
    record << text::Tokens::fileSystemType;
    record.writeShortBigEndian (fixedDiskType);
    record.writeIntBigEndian (static_cast<int> (rootFolderId));
    record << getPascalString (fileName, fileNameSize);
    record.writeIntBigEndian (static_cast<int> (noNodeId));
    record.writeIntBigEndian (noDate);
    record.writeRepeatedByte (0, creatorCodeSize);
    record.writeRepeatedByte (0, typeCodeSize);
    record.writeShortBigEndian (noLevel);
    record.writeShortBigEndian (noLevel);
    record.writeIntBigEndian (noVolumeFlags);
    record.writeRepeatedByte (0, fileSystemIdSize);
    record.writeRepeatedByte (0, reservedSize);
    return encoded;
}

jam::MemoryBlock AliasWriter::getTags (const jam::String& volumeName, const jam::String& fileName)
{
    const auto getBytes { [] (std::string_view text)
    {
        return jam::MemoryBlock { text.data(), text.size() };
    } };
    const jam::MemoryBlock zeroDate { dateSize, true };

    jam::MemoryBlock encoded;
    jam::MemoryOutputStream tags (encoded, false);
    tags << getTag (tagFolderName, getBytes (getCarbonName (volumeName)));
    tags << getTag (tagVolumeDate, zeroDate);
    tags << getTag (tagCreationDate, zeroDate);
    tags << getTag (tagCarbonPath, getBytes (getCarbonName (volumeName) + static_cast<char> (Chars::colon) + getCarbonName (fileName)));
    tags << getTag (tagUnicodeFileName, getUnicodeName (fileName));
    tags << getTag (tagUnicodeVolumeName, getUnicodeName (volumeName));
    tags << getTag (tagPosixPath, getBytes (jam::String::charToString (Chars::slash) + fileName));
    tags << getTag (tagMountPoint, getBytes (jam::String { text::Tokens::mountPointPrefix } + volumeName));
    tags.writeShortBigEndian (tagEnd);
    tags.writeShortBigEndian (tagEndLength);
    return encoded;
}

jam::MemoryBlock AliasWriter::getPascalString (const jam::String& text, int size)
{
    const auto carbonName { getCarbonName (text) };
    const auto length { jam::findMinimum (carbonName.size(), static_cast<size_t> (size - lengthByteSize)) };
    const auto lengthByte { static_cast<char> (length) };

    jam::MemoryBlock pascalString { static_cast<size_t> (size), true };
    pascalString.copyFrom (&lengthByte, 0, sizeof (lengthByte));
    pascalString.copyFrom (carbonName.c_str(), lengthByteSize, length);
    return pascalString;
}

jam::MemoryBlock AliasWriter::getTag (int tag, const jam::MemoryBlock& bytes)
{
    jam::MemoryBlock encoded;
    jam::MemoryOutputStream record (encoded, false);
    record.writeShortBigEndian (static_cast<short> (tag));
    record.writeShortBigEndian (static_cast<short> (bytes.getSize()));
    record << bytes;
    record.writeRepeatedByte (0, bytes.getSize() % 2);
    return encoded;
}

jam::MemoryBlock AliasWriter::getUnicodeName (const jam::String& text)
{
    const auto units { getUnicodeUnits (getCarbonName (text)) };

    jam::MemoryBlock encoded;
    jam::MemoryOutputStream unicode (encoded, false);
    unicode.writeShortBigEndian (static_cast<short> (units.getSize() / sizeof (char16_t)));
    unicode << units;
    return encoded;
}

jam::String AliasWriter::getCarbonName (const jam::String& text)
{
    return text.replace (static_cast<char> (Chars::colon), static_cast<char> (Chars::slash));
}

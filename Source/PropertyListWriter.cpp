#include "PropertyListWriter.h"

jam::MemoryBlock PropertyListWriter::getPropertyList (const jam::HashMap<jam::String, jam::PropertyValue>& properties)
{
    constexpr int dictMarker { 0xd0 };
    const auto count { static_cast<int> (properties.size()) };
    EXPECT (2 * count + 1 < oneByteLimit);

    jam::MemoryBlock encodedList;
    jam::MemoryOutputStream list (encodedList, false);
    jam::MemoryBlock encodedTable;
    jam::MemoryOutputStream table (encodedTable, false);
    const auto addObject { [&list, &table] (const jam::PropertyValue& object)
    {
        table.writeShortBigEndian (static_cast<short> (list.getDataSize()));
        list << getObject (object);
    } };

    list.writeText (text::Tokens::propertyListMagic);
    table.writeShortBigEndian (static_cast<short> (list.getDataSize()));
    list << getMarker (dictMarker, count);

    for (int ref { 1 }; ref <= 2 * count; ++ref) list.writeByte (static_cast<char> (ref));
    for (const auto& [propertyName, propertyValue] : properties) addObject (propertyName);
    for (const auto& [propertyName, propertyValue] : properties) addObject (propertyValue);

    const auto tableOffset { static_cast<int64_t> (list.getDataSize()) };
    list << encodedTable;
    list << getTrailer (2 * count + 1, tableOffset);
    return encodedList;
}

jam::MemoryBlock PropertyListWriter::getObject (const jam::PropertyValue& value)
{
    static constexpr int falseMarker { 0x08 };
    static constexpr int trueMarker { 0x09 };

    return std::visit ([] (const auto& alternative) -> jam::MemoryBlock
    {
        using Alternative = std::decay_t<decltype (alternative)>;

        if constexpr (std::is_same_v<Alternative, bool>)
        {
            const auto marker { static_cast<char> (alternative ? trueMarker : falseMarker) };
            return jam::MemoryBlock (&marker, 1);
        }

        if constexpr (std::is_same_v<Alternative, int> or std::is_same_v<Alternative, double>)
            return getNumber (alternative);

        if constexpr (std::is_same_v<Alternative, jam::String>)
            return getString (alternative);

        if constexpr (std::is_same_v<Alternative, std::shared_ptr<const jam::MemoryBlock>>)
        {
            EXPECT (alternative != nullptr);
            return getData (*alternative);
        }

        EXPECT_FALSE;
        return jam::MemoryBlock {};
    }, value);
}

jam::MemoryBlock PropertyListWriter::getNumber (int value)
{
    constexpr int intMarker { 0x10 };
    constexpr int shortIntMarker { 0x11 };

    EXPECT (value >= 0 and value < twoByteLimit);

    jam::MemoryBlock encoded;
    jam::MemoryOutputStream number (encoded, false);

    if (value < oneByteLimit)
    {
        number.writeByte (static_cast<char> (intMarker));
        number.writeByte (static_cast<char> (value));
    }
    else
    {
        number.writeByte (static_cast<char> (shortIntMarker));
        number.writeShortBigEndian (static_cast<short> (value));
    }

    return encoded;
}

jam::MemoryBlock PropertyListWriter::getNumber (double value)
{
    constexpr int realMarker { 0x23 };

    jam::MemoryBlock encoded;
    jam::MemoryOutputStream number (encoded, false);
    number.writeByte (static_cast<char> (realMarker));
    number.writeDoubleBigEndian (value);
    return encoded;
}

jam::MemoryBlock PropertyListWriter::getString (const jam::String& text)
{
    constexpr int stringMarker { 0x50 };

    EXPECT (jam::Codec::Ascii::isValid (text) and text.length() < twoByteLimit);

    jam::MemoryBlock encoded;
    jam::MemoryOutputStream string (encoded, false);
    string << getMarker (stringMarker, text.length());
    string << text;
    return encoded;
}

jam::MemoryBlock PropertyListWriter::getData (const jam::MemoryBlock& bytes)
{
    constexpr int dataMarker { 0x40 };

    const auto length { static_cast<int> (bytes.getSize()) };
    EXPECT (length < twoByteLimit);

    jam::MemoryBlock encoded;
    jam::MemoryOutputStream data (encoded, false);
    data << getMarker (dataMarker, length);
    data << bytes;
    return encoded;
}

jam::MemoryBlock PropertyListWriter::getMarker (int typeMarker, int length)
{
    jam::MemoryBlock encoded;
    jam::MemoryOutputStream marker (encoded, false);

    if (length < maxShortLength)
    {
        marker.writeByte (static_cast<char> (typeMarker | length));
    }
    else
    {
        marker.writeByte (static_cast<char> (typeMarker | maxShortLength));
        marker << getNumber (length);
    }

    return encoded;
}

jam::MemoryBlock PropertyListWriter::getTrailer (int objectCount, int64_t tableOffset)
{
    constexpr size_t trailerPadding { 6 };
    constexpr int offsetIntSize { 2 };
    constexpr int objectRefSize { 1 };

    jam::MemoryBlock encoded;
    jam::MemoryOutputStream trailer (encoded, false);
    trailer.writeRepeatedByte (0, trailerPadding);
    trailer.writeByte (static_cast<char> (offsetIntSize));
    trailer.writeByte (static_cast<char> (objectRefSize));
    trailer.writeInt64BigEndian (objectCount);
    trailer.writeInt64BigEndian (0);
    trailer.writeInt64BigEndian (tableOffset);
    return encoded;
}

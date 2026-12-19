#include "IconWriter.h"
#if JAM_MAC
#include <sys/xattr.h>

jam::Result IconWriter::toBundle (const jam::File& bundle)
{
    const auto propertyList { bundle.getChildFile (text::Tokens::contentsFolder).getChildFile (text::Tokens::propertyListName) };
    const auto iconName { getIconName (propertyList) };

    if (iconName.isNotEmpty())
    {
        const auto icon { bundle.getChildFile (text::Tokens::contentsFolder).getChildFile (text::Tokens::resourcesFolder).getChildFile (iconName) };

        return toIconFile (bundle, icon);
    }

    return jam::Result::ok();
}

jam::String IconWriter::getIconName (const jam::File& propertyList)
{
    if (propertyList.existsAsFile())
    {
        const auto propertyListText { propertyList.loadFileAsString() };
        const auto document { jam::XmlDocument::parse (propertyListText) };
        EXPECT (document != nullptr);

        if (document != nullptr)
        {
            if (const auto* dictionary { document->getRoot()->getChildByID (jam::Identifier { text::Tokens::dictionaryTag }) })
            {
                for (const auto* element : *dictionary)
                {
                    if (element->id == text::Tokens::keyTag and element->getAllSubText().compare (text::Tokens::iconKey) == 0)
                    {
                        EXPECT (element->nextSibling != nullptr);

                        if (const auto* value { element->nextSibling })
                            return value->getAllSubText();
                    }
                }
            }
        }
    }

    return jam::String {};
}

jam::Result IconWriter::toIconFile (const jam::File& bundle, const jam::File& icon)
{
    if (const auto source { icon.createInputStream() })
    {
        const auto iconData { source->readIntoMemoryBlock() };
        const auto iconFile { bundle.getChildFile (text::Tokens::iconFileName) };

        if ((not iconFile.exists() or iconFile.deleteFile())
            and iconFile.create().wasOk()
            and setAttribute (iconFile, XATTR_RESOURCEFORK_NAME, getResourceFork (iconData))
            and setAttribute (iconFile, XATTR_FINDERINFO_NAME, getFinderInfo (invisibleFlag)))
        {
            if (setAttribute (bundle, XATTR_FINDERINFO_NAME, getFinderInfo (customIconFlag)))
                return jam::Result::ok();

            return jam::Result::fail (bundle.getFullPathName() + Id::diagnosticSeparator + text::Diagnostics::failOutputWrite);
        }

        return jam::Result::fail (iconFile.getFullPathName() + Id::diagnosticSeparator + text::Diagnostics::failOutputWrite);
    }

    return jam::Result::fail (icon.getFullPathName() + Id::diagnosticSeparator + text::Diagnostics::failNotFound);
}

jam::MemoryBlock IconWriter::getResourceFork (const jam::MemoryBlock& icon)
{
    const auto dataLength { static_cast<int> (resourceLengthSize + icon.getSize()) };

    jam::MemoryBlock encodedHeader;
    jam::MemoryOutputStream header (encodedHeader, false);
    header.writeIntBigEndian (dataOffset);
    header.writeIntBigEndian (dataOffset + dataLength);
    header.writeIntBigEndian (dataLength);
    header.writeIntBigEndian (mapLength);

    jam::MemoryBlock encoded;
    jam::MemoryOutputStream fork (encoded, false);
    fork.write (encodedHeader.getData(), encodedHeader.getSize());
    fork.writeRepeatedByte (0, static_cast<size_t> (dataOffset) - fork.getDataSize());
    fork.writeIntBigEndian (static_cast<int> (icon.getSize()));
    fork.write (icon.getData(), icon.getSize());
    const auto resourceMap { getResourceMap (encodedHeader) };
    fork.write (resourceMap.getData(), resourceMap.getSize());
    return encoded;
}

jam::MemoryBlock IconWriter::getResourceMap (const jam::MemoryBlock& header)
{
    jam::MemoryBlock encoded;
    jam::MemoryOutputStream map (encoded, false);
    map.write (header.getData(), header.getSize());
    map.writeRepeatedByte (0, mapReservedSize);
    map.writeShortBigEndian (typeListOffset);
    map.writeShortBigEndian (nameListOffset);
    map.writeShortBigEndian (lastEntryIndex);
    map << text::Tokens::iconType;
    map.writeShortBigEndian (lastEntryIndex);
    map.writeShortBigEndian (referenceListOffset);
    map.writeShortBigEndian (customIconId);
    map.writeShortBigEndian (noName);
    map.writeRepeatedByte (0, referenceTailSize);
    EXPECT (map.getDataSize() == static_cast<size_t> (mapLength));
    return encoded;
}

jam::MemoryBlock IconWriter::getFinderInfo (uint16_t finderFlags)
{
    jam::MemoryBlock encoded;
    jam::MemoryOutputStream finderInfo (encoded, false);
    finderInfo.writeRepeatedByte (0, finderFlagsOffset);
    finderInfo.writeShortBigEndian (static_cast<short> (finderFlags));
    finderInfo.writeRepeatedByte (0, finderInfoSize - finderInfo.getDataSize());
    return encoded;
}

bool IconWriter::setAttribute (const jam::File& file, const char* attributeName, const jam::MemoryBlock& value)
{
    return setxattr (file.getFullPathName().c_str(), attributeName, value.getData(), value.getSize(), 0,
                     XATTR_NOFOLLOW) == 0;
}
#endif

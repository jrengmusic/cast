#include "BinaryWriter.h"

std::optional<jam::MemoryBlock> BinaryWriter::getStore (const jam::ArgumentList& arguments,
                                                        const jam::Strings& itemNames,
                                                        const jam::Strings& linkNames,
                                                        const jam::String& volumeName,
                                                        const jam::String& backgroundName)
{
    constexpr int folderRecordCount { 3 };
    EXPECT (itemNames.size() == linkNames.size());

    const auto names (getNames (itemNames, linkNames));
    const auto recordCount { names.size() - 1 + folderRecordCount };
    const auto node { getNode (arguments, itemNames, linkNames, volumeName, backgroundName, names, recordCount) };

    if (node.getSize() <= static_cast<size_t> (blockSize))
    {
        jam::MemoryBlock store (storeSize, true);
        const auto place { [&store] (const jam::MemoryBlock& block, int offset)
        {
            store.copyFrom (block.getData(), offset, block.getSize());
        } };

        place (getHeader(), 0);
        place (getBookkeeping(), blockPrefix + bookkeepingOffset);
        place (getMaster (recordCount), blockPrefix + masterOffset);
        place (node, blockPrefix + nodeOffset);
        return store;
    }

    return std::nullopt;
}

bool BinaryWriter::isLayoutValid (const jam::ArgumentList& arguments)
{
    for (const auto& key : getLayoutKeys())
    {
        const auto flag { Id::doubleDash + key.toString() };

        if (arguments.containsOption (flag))
        {
            const auto value { arguments.getValueForOption (flag) };

            if (jam::String (value.getIntValue()).compare (value) != 0)
                return false;
        }
    }

    return true;
}

bool BinaryWriter::hasLayout (const jam::ArgumentList& arguments)
{
    for (const auto& key : getLayoutKeys())
        if (arguments.containsOption (Id::doubleDash + key.toString())) return true;

    return false;
}

const jam::Array<jam::Identifier>& BinaryWriter::getLayoutKeys()
{
    static const jam::Array<jam::Identifier> layoutKeys { Id::iconSize,
                                                          Id::bundleColumn,
                                                          Id::linkColumn,
                                                          Id::firstRow,
                                                          Id::rowSpacing,
                                                          Id::windowLeft,
                                                          Id::windowTop };
    return layoutKeys;
}

int BinaryWriter::getLayoutValue (const jam::ArgumentList& arguments, const jam::Identifier& key, int defaultValue)
{
    const auto flag { Id::doubleDash + key.toString() };
    return arguments.containsOption (flag) ? arguments.getValueForOption (flag).getIntValue() : defaultValue;
}

jam::HashMap<jam::String, jam::PropertyValue> BinaryWriter::getWindowSettings (const jam::ArgumentList& arguments, int rowCount)
{
    const auto width { getLayoutValue (arguments, Id::bundleColumn, defaultBundleColumn)
                       + getLayoutValue (arguments, Id::linkColumn, defaultLinkColumn) };
    const auto height { getLayoutValue (arguments, Id::firstRow, defaultFirstRow)
                        + rowCount * getLayoutValue (arguments, Id::rowSpacing, defaultRowSpacing) };
    const auto bounds { jam::String::replacePlaceholder (
        jam::String::replacePlaceholder (
            jam::String::replacePlaceholder (
                jam::String::replacePlaceholder (text::Tokens::windowBounds,
                                                 text::Tokens::leftPlaceholder,
                                                 jam::String (getLayoutValue (arguments, Id::windowLeft, defaultWindowLeft))),
                text::Tokens::topPlaceholder,
                jam::String (getLayoutValue (arguments, Id::windowTop, defaultWindowTop))),
            text::Tokens::widthPlaceholder,
            jam::String (width)),
        text::Tokens::heightPlaceholder,
        jam::String (height)) };

    jam::HashMap<jam::String, jam::PropertyValue> settings;
    settings.set (jam::String (text::Tokens::containerShowSidebarKey), false);
    settings.set (jam::String (text::Tokens::showSidebarKey), false);
    settings.set (jam::String (text::Tokens::showStatusBarKey), false);
    settings.set (jam::String (text::Tokens::showTabViewKey), false);
    settings.set (jam::String (text::Tokens::showToolbarKey), false);
    settings.set (jam::String (text::Tokens::windowBoundsKey), bounds);
    return settings;
}

jam::HashMap<jam::String, jam::PropertyValue> BinaryWriter::getBackgroundSettings (const jam::String& volumeName, const jam::String& backgroundName)
{
    jam::HashMap<jam::String, jam::PropertyValue> settings;
    settings.set (jam::String (text::Tokens::backgroundColorBlueKey), whiteColorComponent);
    settings.set (jam::String (text::Tokens::backgroundColorGreenKey), whiteColorComponent);
    settings.set (jam::String (text::Tokens::backgroundColorRedKey), whiteColorComponent);
    settings.set (jam::String (text::Tokens::backgroundTypeKey), colorBackgroundType);

    if (backgroundName.isNotEmpty())
    {
        settings.set (jam::String (text::Tokens::backgroundImageAliasKey), std::make_shared<const jam::MemoryBlock> (AliasWriter::getAlias (volumeName, backgroundName)));
        settings.set (jam::String (text::Tokens::backgroundTypeKey), backgroundImageType);
    }

    return settings;
}

jam::HashMap<jam::String, jam::PropertyValue> BinaryWriter::getIconSettings (const jam::ArgumentList& arguments,
                                                                             const jam::String& volumeName,
                                                                             const jam::String& backgroundName)
{
    jam::HashMap<jam::String, jam::PropertyValue> settings;
    settings.set (jam::String (text::Tokens::arrangeByKey), jam::String (text::Tokens::arrangeByValue));

    for (const auto& [settingName, settingValue] : getBackgroundSettings (volumeName, backgroundName))
        settings.set (settingName, settingValue);

    settings.set (jam::String (text::Tokens::gridOffsetXKey), 0.0);
    settings.set (jam::String (text::Tokens::gridOffsetYKey), 0.0);
    settings.set (jam::String (text::Tokens::gridSpacingKey), gridSpacing);
    settings.set (jam::String (text::Tokens::iconSizeKey), static_cast<double> (getLayoutValue (arguments, Id::iconSize, defaultIconSize)));
    settings.set (jam::String (text::Tokens::labelOnBottomKey), true);
    settings.set (jam::String (text::Tokens::showIconPreviewKey), true);
    settings.set (jam::String (text::Tokens::showItemInfoKey), false);
    settings.set (jam::String (text::Tokens::textSizeKey), textSize);
    settings.set (jam::String (text::Tokens::viewOptionsVersionKey), 1);
    return settings;
}

jam::MemoryBlock BinaryWriter::getLocation (int x, int y)
{
    jam::MemoryBlock encoded;
    jam::MemoryOutputStream location (encoded, false);
    location.writeIntBigEndian (x);
    location.writeIntBigEndian (y);
    location.writeIntBigEndian (static_cast<int> (locationFlags));
    location.writeIntBigEndian (static_cast<int> (locationMask));
    return encoded;
}

jam::MemoryBlock BinaryWriter::getRecord (const jam::String& name,
                                          std::string_view code,
                                          std::string_view type,
                                          const jam::MemoryBlock& value)
{
    const auto units { AliasWriter::getUnicodeUnits (name) };

    jam::MemoryBlock encoded;
    jam::MemoryOutputStream record (encoded, false);
    record.writeIntBigEndian (static_cast<int> (units.getSize() / sizeof (char16_t)));
    record << units << code << type << value;
    return encoded;
}

jam::MemoryBlock BinaryWriter::getBlob (const jam::MemoryBlock& bytes)
{
    jam::MemoryBlock encoded;
    jam::MemoryOutputStream blob (encoded, false);
    blob.writeIntBigEndian (static_cast<int> (bytes.getSize()));
    blob << bytes;
    return encoded;
}

jam::Strings BinaryWriter::getNames (const jam::Strings& itemNames, const jam::Strings& linkNames)
{
    jam::Strings names { text::Tokens::folderName };
    names.addArray (itemNames);

    for (const auto& link : linkNames)
        if (link.isNotEmpty()) names.add (link);

    names.sort (true);
    return names;
}

jam::MemoryBlock BinaryWriter::getFolderRecords (const jam::ArgumentList& arguments,
                                                 int rowCount,
                                                 const jam::String& volumeName,
                                                 const jam::String& backgroundName)
{
    jam::MemoryBlock encodedRevision;
    jam::MemoryOutputStream revision (encodedRevision, false);
    revision.writeIntBigEndian (storeVersion);

    const auto windowList { PropertyListWriter::getPropertyList (getWindowSettings (arguments, rowCount)) };
    const auto iconList { PropertyListWriter::getPropertyList (getIconSettings (arguments, volumeName, backgroundName)) };

    jam::MemoryBlock encodedRecords;
    jam::MemoryOutputStream records (encodedRecords, false);
    records << getRecord (jam::String (text::Tokens::folderName), text::Tokens::windowCode, text::Tokens::blobType, getBlob (windowList));
    records << getRecord (jam::String (text::Tokens::folderName), text::Tokens::iconViewCode, text::Tokens::blobType, getBlob (iconList));
    records << getRecord (jam::String (text::Tokens::folderName), text::Tokens::revisionCode, text::Tokens::longType, encodedRevision);
    return encodedRecords;
}

jam::MemoryBlock BinaryWriter::getLocationRecord (const jam::ArgumentList& arguments,
                                                  const jam::String& name,
                                                  const jam::Strings& itemNames,
                                                  const jam::Strings& linkNames)
{
    const auto itemRow { itemNames.indexOf (name) };
    const auto isItem { itemRow >= 0 };
    const auto row { isItem ? itemRow : linkNames.indexOf (name) };
    const auto x { isItem ? getLayoutValue (arguments, Id::bundleColumn, defaultBundleColumn)
                          : getLayoutValue (arguments, Id::linkColumn, defaultLinkColumn) };
    const auto y { getLayoutValue (arguments, Id::firstRow, defaultFirstRow)
                   + row * getLayoutValue (arguments, Id::rowSpacing, defaultRowSpacing) };

    return getRecord (name, text::Tokens::locationCode, text::Tokens::blobType, getBlob (getLocation (x, y)));
}

jam::MemoryBlock BinaryWriter::getNode (const jam::ArgumentList& arguments,
                                        const jam::Strings& itemNames,
                                        const jam::Strings& linkNames,
                                        const jam::String& volumeName,
                                        const jam::String& backgroundName,
                                        const jam::Strings& names,
                                        int recordCount)
{
    jam::MemoryBlock encodedRecords;
    jam::MemoryOutputStream records (encodedRecords, false);

    for (const auto& name : names)
    {
        if (name.compare (text::Tokens::folderName) == 0)
            records << getFolderRecords (arguments, itemNames.size(), volumeName, backgroundName);
        else
            records << getLocationRecord (arguments, name, itemNames, linkNames);
    }

    jam::MemoryBlock encoded;
    jam::MemoryOutputStream node (encoded, false);
    node.writeIntBigEndian (0);
    node.writeIntBigEndian (recordCount);
    node << encodedRecords;
    return encoded;
}

jam::MemoryBlock BinaryWriter::getHeader()
{
    constexpr size_t reservedBytes { 12 };

    jam::MemoryBlock encoded;
    jam::MemoryOutputStream header (encoded, false);
    header.writeIntBigEndian (storeVersion);
    header << text::Tokens::allocatorMagic;
    header.writeIntBigEndian (bookkeepingOffset);
    header.writeIntBigEndian (blockSize);
    header.writeIntBigEndian (bookkeepingOffset);
    header.writeIntBigEndian (nodeAddress);
    header.writeRepeatedByte (0, reservedBytes);
    return encoded;
}

jam::MemoryBlock BinaryWriter::getFreeLists()
{
    constexpr int fragmentWidth { 5 };
    constexpr int firstWholeWidth { 7 };
    constexpr int nodeWidth { 12 };
    constexpr int lastWholeWidth { 30 };
    constexpr int singleOffsetScale { 1 };
    constexpr int secondFragmentScale { 3 };

    jam::MemoryBlock encoded;
    jam::MemoryOutputStream freeLists (encoded, false);

    for (int width { 0 }; width < freeListCount; ++width)
    {
        jam::Array<int> offsets;

        if (width == fragmentWidth)
        {
            offsets.add (singleOffsetScale << width);
            offsets.add (secondFragmentScale << width);
        }

        if (width >= firstWholeWidth and width <= lastWholeWidth and width != nodeWidth)
            offsets.add (singleOffsetScale << width);

        freeLists.writeIntBigEndian (offsets.size());

        for (const auto offset : offsets)
            freeLists.writeIntBigEndian (offset);
    }

    return encoded;
}

jam::MemoryBlock BinaryWriter::getBookkeeping()
{
    constexpr int blockCount { 3 };
    constexpr int directoryCount { 1 };
    constexpr int directoryBlock { 1 };

    jam::MemoryBlock encoded;
    jam::MemoryOutputStream bookkeeping (encoded, false);
    bookkeeping.writeIntBigEndian (blockCount);
    bookkeeping.writeIntBigEndian (0);
    bookkeeping.writeIntBigEndian (bookkeepingAddress);
    bookkeeping.writeIntBigEndian (masterAddress);
    bookkeeping.writeIntBigEndian (nodeAddress);
    bookkeeping.writeRepeatedByte (0, sizeof (int) * static_cast<size_t> (addressTableSize - blockCount));
    bookkeeping.writeIntBigEndian (directoryCount);
    bookkeeping.writeByte (static_cast<char> (text::Tokens::directoryName.size()));
    bookkeeping << text::Tokens::directoryName;
    bookkeeping.writeIntBigEndian (directoryBlock);
    bookkeeping << getFreeLists();
    EXPECT (bookkeeping.getDataSize() <= static_cast<size_t> (blockSize));
    return encoded;
}

jam::MemoryBlock BinaryWriter::getMaster (int recordCount)
{
    constexpr int rootBlock { 2 };
    constexpr int levels { 0 };
    constexpr int nodeCount { 1 };

    jam::MemoryBlock encoded;
    jam::MemoryOutputStream master (encoded, false);
    master.writeIntBigEndian (rootBlock);
    master.writeIntBigEndian (levels);
    master.writeIntBigEndian (recordCount);
    master.writeIntBigEndian (nodeCount);
    master.writeIntBigEndian (pageSize);
    return encoded;
}

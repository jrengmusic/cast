#include "ZipWriter.h"
#if ! JAM_WINDOWS
#include <sys/stat.h>
#endif

jam::Result ZipWriter::toFile (const jam::File& archive, const jam::Array<jam::File>& items, const jam::HashMap<jam::String, jam::String>& links)
{
    const auto content { getArchive (items, links) };
    const auto currentData { archive.loadFileAsData() };

    const auto isWritten { content.has_value()
                           and (currentData == *content
                                or (archive.getParentDirectory().createDirectory().wasOk()
                                    and archive.replaceWithData (*content).wasOk())) };

    return isWritten
               ? jam::Result::ok()
               : jam::Result::fail (archive.getFullPathName() + Id::diagnosticSeparator + text::Diagnostics::failOutputWrite);
}

uint32_t ZipWriter::getMode (const jam::File& entry)
{
   #if JAM_WINDOWS
    if (entry.isSymbolicLink()) return linkMode;
    if (entry.isDirectory()) return folderMode;
    return fileMode;
   #else
    struct stat status {};
    [[maybe_unused]] const auto result { lstat (entry.getFullPathName().c_str(), &status) };
    EXPECT (result == 0);
    return static_cast<uint32_t> (status.st_mode);
   #endif
}

uint32_t ZipWriter::getDosAttributes (const jam::File& entry)
{
   #if JAM_WINDOWS
    const auto fileAttributes { GetFileAttributesW (jam::Codec::Utf16::toWideString (entry.getFullPathName()).c_str()) };
    EXPECT (fileAttributes != INVALID_FILE_ATTRIBUTES);
    return fileAttributes & dosAttributeMask;
   #else
    jam::ignoreUnused (entry);
    return 0;
   #endif
}

uint32_t ZipWriter::getAttributes (const jam::File& entry)
{
    return getMode (entry) << modeShift | getDosAttributes (entry);
}

jam::MemoryBlock ZipWriter::getContent (const jam::File& entry)
{
    if (entry.isSymbolicLink())
    {
        const auto target { entry.getNativeLinkedTarget().replace (static_cast<char> (Chars::backslash), static_cast<char> (Chars::slash)) };
        return jam::MemoryBlock { target.data(), target.size() };
    }

    return jam::MemoryBlock {};
}

jam::Array<jam::File> ZipWriter::getEntries (const jam::File& item)
{
    jam::Array<jam::File> entries;
    entries.add (item);

    if (item.isDirectory() and not item.isSymbolicLink())
    {
        auto descendants (item.findChildFiles (jam::File::TypesOfFileToFind::findFilesAndDirectories, true, jam::String::charToString (Chars::asterisk),
                                               jam::File::FollowSymlinks::no));
        descendants.sort ([&item] (const jam::File& first, const jam::File& second)
        {
            return getEntryName (first, item).compare (getEntryName (second, item)) < 0;
        });

        entries.addArray (descendants);
    }

    return entries;
}

jam::String ZipWriter::getEntryName (const jam::File& entry, const jam::File& item)
{
    static const auto slashText { jam::String::charToString (Chars::slash) };
    jam::String entryName { item.getFileName() };

    if (entry != item)
        entryName = entryName + slashText + entry.getRelativePathFrom (item).replace (static_cast<char> (Chars::backslash), static_cast<char> (Chars::slash));

    if (entry.isDirectory() and not entry.isSymbolicLink())
        entryName = entryName + slashText;

    return entryName;
}

std::optional<jam::MemoryBlock> ZipWriter::getArchive (const jam::Array<jam::File>& items, const jam::HashMap<jam::String, jam::String>& links)
{
    jam::ZipFile::Builder builder;
    int count { static_cast<int> (links.size()) };

    for (const auto& item : items)
    {
        const auto entries (getEntries (item));

        for (const auto& entry : entries)
        {
            const auto isDeflated { entry.existsAsFile() and not entry.isSymbolicLink() };
            std::unique_ptr<jam::InputStream> stream { isDeflated
                                                           ? entry.createInputStream()
                                                           : std::unique_ptr<jam::InputStream> { std::make_unique<jam::MemoryInputStream> (getContent (entry)) } };
            if (stream == nullptr) return std::nullopt;
            builder.addEntry (std::move (stream), isDeflated ? compressionLevel : 0, getEntryName (entry, item), jam::Time {}, getAttributes (entry));
        }

        count += entries.size();
    }

    for (const auto& [linkName, linkTarget] : links)
    {
        const auto target { linkTarget.replace (static_cast<char> (Chars::backslash), static_cast<char> (Chars::slash)) };
        builder.addEntry (std::make_unique<jam::MemoryInputStream> (jam::MemoryBlock { target.data(), target.size() }), 0, linkName, jam::Time {}, linkMode << modeShift);
    }

    jam::MemoryBlock encoded;
    jam::MemoryOutputStream archive (encoded, false);

    if (builder.writeToStream (archive).wasOk() and count <= maxEntryCount and encoded.getSize() <= maxArchiveSize)
        return encoded;

    return std::nullopt;
}

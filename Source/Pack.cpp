#include "Pack.h"
#if JAM_MAC
#include <copyfile.h>
#endif

const jam::String& Pack::getBackgroundFlag()
{
    static const jam::String backgroundFlag { jam::String { Id::doubleDash.toStringView() } + Id::background.toStringView() };
    return backgroundFlag;
}

const jam::String& Pack::getLinkFlag()
{
    static const jam::String linkFlag { jam::String { Id::doubleDash.toStringView() } + Id::link.toStringView() };
    return linkFlag;
}

jam::Result Pack::toArchive (const jam::ArgumentList& arguments, const jam::File& archive, const jam::Strings& triples)
{
    EXPECT (triples.size() > 0 and triples.size() % tripleSize == 0);

    static const jam::Function::Map<jam::String, jam::Function::pointerCapacity, jam::Result (const jam::ArgumentList&, const jam::File&, const jam::Array<jam::File>&, const jam::Strings&)> archiveFormats {
        []()
        {
            jam::Function::Map<jam::String, jam::Function::pointerCapacity, jam::Result (const jam::ArgumentList&, const jam::File&, const jam::Array<jam::File>&, const jam::Strings&)> formats;

            formats.add (Id::zip,
                [] (const jam::String&, const jam::ArgumentList& arguments, const jam::File& archive, const jam::Array<jam::File>& items, const jam::Strings& triples)
                {
                    return toZip (arguments, archive, items, triples);
                });
            formats.add (Id::dmg,
                [] (const jam::String&, const jam::ArgumentList& arguments, const jam::File& archive, const jam::Array<jam::File>& items, const jam::Strings& triples)
                {
                    return toDmg (arguments, archive, items, triples);
                });

            return formats;
        }()
    };

    const jam::String extension { archive.getFileExtension().substring (1) };

    if (not archiveFormats.contains (extension))
        return jam::Result::fail (archive.getFullPathName() + Id::diagnosticSeparator + text::Diagnostics::failArchiveExtension);

    const auto items (getItems (triples));
    const auto found { isFound (arguments, items) };
    const auto unique { found.wasOk() ? isUnique (archive, items, triples) : found };

    return unique.wasOk()
               ? archiveFormats.get (extension, arguments, archive, items, triples)
               : unique;
}

jam::Result Pack::toArchive (const jam::ArgumentList& arguments)
{
    const auto paths (arguments.getPositionalArguments());

    if (paths.size() > packArchiveCount and isLinkValid (arguments))
    {
        if (BinaryWriter::isLayoutValid (arguments))
        {
            const auto archive { jam::File::getCurrentWorkingDirectory().getChildFile (paths.at (0)) };

            return toArchive (arguments, archive, getPackRows (arguments));
        }

        return jam::Result::fail (jam::String { Id::doubleDash.toStringView() } + Id::pack.toStringView() + Id::diagnosticSeparator + text::Diagnostics::failFlagValue);
    }

    return jam::Result::fail (jam::String { Id::doubleDash.toStringView() } + Id::pack.toStringView() + Id::diagnosticSeparator + text::Diagnostics::failPackArguments);
}

bool Pack::isLinkValid (const jam::ArgumentList& arguments)
{
    const auto linkSeparator { jam::String::charToString (Chars::equals) };
    int pathCount { 0 };
    bool isRowLinked { false };

    for (const auto& argument : arguments.arguments)
    {
        if (not argument.isOption())
        {
            ++pathCount;
            isRowLinked = false;
        }
        else if (argument.isLongOption (getLinkFlag()))
        {
            const jam::String value { argument.getLongOptionValue() };

            if (pathCount <= packArchiveCount or isRowLinked
                or value.upTo (linkSeparator, false).isEmpty()
                or value.from (linkSeparator, false).isEmpty()) return false;

            isRowLinked = true;
        }
    }

    return true;
}

jam::Strings Pack::getPackRows (const jam::ArgumentList& arguments)
{
    EXPECT (isLinkValid (arguments));

    const auto linkSeparator { jam::String::charToString (Chars::equals) };
    jam::Strings rows;
    int pathCount { 0 };

    for (const auto& argument : arguments.arguments)
    {
        if (not argument.isOption())
        {
            ++pathCount;

            if (pathCount > packArchiveCount)
            {
                rows.add (argument.text);
                rows.add ({});
                rows.add ({});
            }
        }
        else if (argument.isLongOption (getLinkFlag()))
        {
            const jam::String value { argument.getLongOptionValue() };
            const auto rowStart { (rows.size() / Pack::tripleSize - 1) * Pack::tripleSize };

            rows.set (rowStart + Pack::linkNameOffset, value.upTo (linkSeparator, false));
            rows.set (rowStart + Pack::linkTargetOffset, value.from (linkSeparator, false));
        }
    }

    return rows;
}

jam::Array<jam::File> Pack::getItems (const jam::Strings& triples)
{
    jam::Array<jam::File> items;

    for (int row { 0 }; row < triples.size() / tripleSize; ++row)
        items.add (jam::File::getCurrentWorkingDirectory().getChildFile (triples.at (row * tripleSize)));

    return items;
}

jam::File Pack::getBackground (const jam::ArgumentList& arguments)
{
    return jam::File::getCurrentWorkingDirectory().getChildFile (arguments.getValueForOption (getBackgroundFlag()));
}

jam::String Pack::getLinkName (const jam::Strings& triples, int row)
{
    return triples.at (row * tripleSize + linkNameOffset);
}

jam::String Pack::getLinkTarget (const jam::Strings& triples, int row)
{
    return triples.at (row * tripleSize + linkTargetOffset);
}

bool Pack::hasLink (const jam::Strings& triples, int row)
{
    return getLinkName (triples, row).isNotEmpty() and getLinkTarget (triples, row).isNotEmpty();
}

jam::Result Pack::isFound (const jam::ArgumentList& arguments, const jam::Array<jam::File>& items)
{
    for (const auto& item : items)
        if (not item.exists())
            return jam::Result::fail (item.getFullPathName() + Id::diagnosticSeparator + text::Diagnostics::failNotFound);

    if (arguments.containsOption (getBackgroundFlag()))
    {
        const auto background { getBackground (arguments) };

        return background.existsAsFile()
                   ? jam::Result::ok()
                   : jam::Result::fail (background.getFullPathName() + Id::diagnosticSeparator + text::Diagnostics::failNotFound);
    }

    return jam::Result::ok();
}

jam::Result Pack::isUnique (const jam::File& archive, const jam::Array<jam::File>& items, const jam::Strings& triples)
{
    jam::Strings rootNames;

    for (int row { 0 }; row < items.size(); ++row)
    {
        rootNames.add (jam::String { items.at (row).getFileName() });

        if (hasLink (triples, row))
            rootNames.add (getLinkName (triples, row));
    }

    for (int index { 0 }; index < rootNames.size(); ++index)
        if (rootNames.indexOf (rootNames.at (index)) != index)
            return jam::Result::fail (archive.getFullPathName()
                                      + Id::diagnosticSeparator
                                      + text::Diagnostics::failDuplicate + rootNames.at (index)
                                      + static_cast<char> (Chars::doubleQuote));

    return jam::Result::ok();
}

jam::Result Pack::toZip (const jam::ArgumentList& arguments, const jam::File& archive, const jam::Array<jam::File>& items, const jam::Strings& triples)
{
    if (BinaryWriter::hasLayout (arguments) or arguments.containsOption (getBackgroundFlag()))
        return jam::Result::fail (archive.getFullPathName() + Id::diagnosticSeparator + text::Diagnostics::failPackOption);

    jam::HashMap<jam::String, jam::String> links;

    for (int row { 0 }; row < items.size(); ++row)
        if (hasLink (triples, row))
            links.set (getLinkName (triples, row), getLinkTarget (triples, row));

    return ZipWriter::toFile (archive, items, links);
}

jam::Result Pack::toDmg (const jam::ArgumentList& arguments, const jam::File& archive, const jam::Array<jam::File>& items, const jam::Strings& triples)
{
   #if JAM_MAC
    const auto stage { archive.getSiblingFile (archive.getFileNameWithoutExtension()).getNonexistentSibling (false) };
    const auto stageFailure { jam::Result::fail (stage.getFullPathName() + Id::diagnosticSeparator + text::Diagnostics::failOutputWrite) };

    if (stage.createDirectory().wasOk())
    {
        const auto stagedItems (getStagedItems (stage, items));
        jam::Result created { addStageItems (items, stagedItems) };

        if (created.wasOk())
            created = addStage (arguments, stage, archive, items, triples);

        if (created.wasOk())
        {
            const auto imageArguments { getImageArguments (stage, archive) };

            created = Toolchain::runProcess (imageArguments, jam::File::getCurrentWorkingDirectory(), imageArguments.joinIntoString (jam::String::charToString (Chars::space)));
        }

        const auto removed { stage.deleteRecursively() };

        return created.wasOk() ? (removed ? jam::Result::ok() : stageFailure) : created;
    }

    return stageFailure;
   #else
    jam::ignoreUnused (arguments, items, triples);

    return jam::Result::fail (archive.getFullPathName() + Id::diagnosticSeparator + text::Diagnostics::failArchiveHost);
   #endif
}

#if JAM_MAC
jam::Strings Pack::getImageArguments (const jam::File& stage, const jam::File& archiveFile)
{
    return jam::Strings { Id::hdiutil, text::Tokens::createVerb, text::Tokens::overwriteFlag, text::Tokens::sourceFolderFlag, stage.getFullPathName().c_str(),
                          text::Tokens::volumeNameFlag, archiveFile.getFileNameWithoutExtension().c_str(),
                          text::Tokens::fileSystemFlag, text::Tokens::fileSystem,
                          text::Tokens::formatFlag, text::Tokens::compressedFormat, archiveFile.getFullPathName().c_str() };
}

jam::Result Pack::addStage (const jam::ArgumentList& arguments, const jam::File& stage, const jam::File& archive, const jam::Array<jam::File>& items, const jam::Strings& triples)
{
    if (const auto result { addStageLinks (stage, triples, items.size()) }; not result.wasOk())
        return result;

    if (const auto result { addStageBackground (arguments, stage) }; not result.wasOk())
        return result;

    return addStageLayout (arguments, stage, archive, items, triples);
}

jam::Result Pack::addStageItems (const jam::Array<jam::File>& items, const jam::Array<jam::File>& stagedItems)
{
    for (int index { 0 }; index < items.size(); ++index)
    {
        const auto& item { items.at (index) };
        const auto& copy { stagedItems.at (index) };

        if (copyfile (item.getFullPathName().c_str(), copy.getFullPathName().c_str(), nullptr,
                      COPYFILE_CLONE | COPYFILE_RECURSIVE) != 0)
            return jam::Result::fail (copy.getFullPathName() + Id::diagnosticSeparator + text::Diagnostics::failOutputWrite);

        if (const auto result { IconWriter::toBundle (copy) }; not result.wasOk())
            return result;
    }

    return jam::Result::ok();
}

jam::Result Pack::addStageLinks (const jam::File& stage, const jam::Strings& triples, int rowCount)
{
    for (int row { 0 }; row < rowCount; ++row)
    {
        if (hasLink (triples, row))
        {
            const auto linkFile { stage.getChildFile (getLinkName (triples, row)) };

            if (not jam::File::createSymbolicLink (linkFile, getLinkTarget (triples, row), true))
                return jam::Result::fail (linkFile.getFullPathName() + Id::diagnosticSeparator + text::Diagnostics::failOutputWrite);
        }
    }

    return jam::Result::ok();
}

jam::Array<jam::File> Pack::getStagedItems (const jam::File& stage, const jam::Array<jam::File>& items)
{
    jam::Array<jam::File> stagedItems;

    for (const auto& item : items)
        stagedItems.add (stage.getChildFile (item.getFileName()));

    return stagedItems;
}

jam::String Pack::getBackgroundName (const jam::ArgumentList& arguments)
{
    return arguments.containsOption (getBackgroundFlag())
               ? Id::backgroundPrefix + jam::String { getBackground (arguments).getFileExtension() }
               : jam::String {};
}

jam::Result Pack::addStageBackground (const jam::ArgumentList& arguments, const jam::File& stage)
{
    if (arguments.containsOption (getBackgroundFlag()))
    {
        const auto background { getBackground (arguments) };
        const auto backgroundCopy { stage.getChildFile (getBackgroundName (arguments)) };

        if (copyfile (background.getFullPathName().c_str(), backgroundCopy.getFullPathName().c_str(), nullptr, COPYFILE_CLONE) != 0)
            return jam::Result::fail (backgroundCopy.getFullPathName() + Id::diagnosticSeparator + text::Diagnostics::failOutputWrite);
    }

    return jam::Result::ok();
}

jam::Result Pack::addStageLayout (const jam::ArgumentList& arguments, const jam::File& stage, const jam::File& archive, const jam::Array<jam::File>& items, const jam::Strings& triples)
{
    const auto dsStore { stage.getChildFile (Id::dsStore.toString()) };
    jam::Strings itemNames;
    jam::Strings linkNames;

    for (int row { 0 }; row < items.size(); ++row)
    {
        itemNames.add (jam::String { items.at (row).getFileName() });
        linkNames.add (hasLink (triples, row) ? getLinkName (triples, row) : jam::String {});
    }

    const auto store { BinaryWriter::getStore (arguments, itemNames, linkNames, jam::String { archive.getFileNameWithoutExtension() }, getBackgroundName (arguments)) };

    return store.has_value() and dsStore.replaceWithData (*store).wasOk()
               ? jam::Result::ok()
               : jam::Result::fail (dsStore.getFullPathName() + Id::diagnosticSeparator + text::Diagnostics::failOutputWrite);
}
#endif

#include "Pack.h"
#if JUCE_MAC
#include <copyfile.h>
#endif

const jam::String& Pack::getBackgroundFlag()
{
    static const jam::String backgroundFlag { jam::String { Id::doubleDash.toStringView() } + Id::background.toStringView() };
    return backgroundFlag;
}

juce::Result Pack::toArchive (const juce::ArgumentList& arguments, const juce::File& archive, const jam::Strings& triples)
{
    jassert (triples.size() > 0 and triples.size() % tripleSize == 0);

    static const jam::Function::Map<jam::String, jam::Function::pointerCapacity, juce::Result (const juce::ArgumentList&, const juce::File&, const juce::Array<juce::File>&, const jam::Strings&)> archiveFormats {
        []()
        {
            jam::Function::Map<jam::String, jam::Function::pointerCapacity, juce::Result (const juce::ArgumentList&, const juce::File&, const juce::Array<juce::File>&, const jam::Strings&)> formats;

            formats.add (Id::zip,
                [] (const jam::String&, const juce::ArgumentList& arguments, const juce::File& archive, const juce::Array<juce::File>& items, const jam::Strings& triples)
                {
                    return toZip (arguments, archive, items, triples);
                });
            formats.add (Id::dmg,
                [] (const jam::String&, const juce::ArgumentList& arguments, const juce::File& archive, const juce::Array<juce::File>& items, const jam::Strings& triples)
                {
                    return toDmg (arguments, archive, items, triples);
                });

            return formats;
        }()
    };

    const jam::String extension { archive.getFileExtension().substring (1) };

    if (not archiveFormats.contains (extension))
        return juce::Result::fail ((jam::String { archive.getFullPathName() } + Id::diagnosticSeparator
                                    + text::Diagnostics::failArchiveExtension).toJuceString());

    const auto items (getItems (triples));
    const auto found { isFound (arguments, items) };
    const auto unique { found.wasOk() ? isUnique (archive, items, triples) : found };

    return unique.wasOk()
               ? archiveFormats.get (extension, arguments, archive, items, triples)
               : unique;
}

juce::Array<juce::File> Pack::getItems (const jam::Strings& triples)
{
    juce::Array<juce::File> items;

    for (int row { 0 }; row < triples.size() / tripleSize; ++row)
        items.add (juce::File::getCurrentWorkingDirectory().getChildFile (triples.at (row * tripleSize).toJuceString()));

    return items;
}

juce::File Pack::getBackground (const juce::ArgumentList& arguments)
{
    return juce::File::getCurrentWorkingDirectory().getChildFile (arguments.getValueForOption (getBackgroundFlag().toJuceString()));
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

juce::Result Pack::isFound (const juce::ArgumentList& arguments, const juce::Array<juce::File>& items)
{
    for (const auto& item : items)
        if (not item.exists())
            return juce::Result::fail ((jam::String { item.getFullPathName() } + Id::diagnosticSeparator
                                        + text::Diagnostics::failNotFound).toJuceString());

    if (arguments.containsOption (getBackgroundFlag().toJuceString()))
    {
        const auto background { getBackground (arguments) };

        return background.existsAsFile()
                   ? juce::Result::ok()
                   : juce::Result::fail ((jam::String { background.getFullPathName() } + Id::diagnosticSeparator
                                          + text::Diagnostics::failNotFound).toJuceString());
    }

    return juce::Result::ok();
}

juce::Result Pack::isUnique (const juce::File& archive, const juce::Array<juce::File>& items, const jam::Strings& triples)
{
    jam::Strings rootNames;

    for (int row { 0 }; row < items.size(); ++row)
    {
        rootNames.add (jam::String { items.getReference (row).getFileName() });

        if (hasLink (triples, row))
            rootNames.add (getLinkName (triples, row));
    }

    for (int index { 0 }; index < rootNames.size(); ++index)
        if (rootNames.indexOf (rootNames.at (index)) != index)
            return juce::Result::fail ((jam::String { archive.getFullPathName() }
                                        + Id::diagnosticSeparator
                                        + text::Diagnostics::failDuplicate + rootNames.at (index)
                                        + static_cast<char> (Chars::doubleQuote)).toJuceString());

    return juce::Result::ok();
}

juce::Result Pack::toZip (const juce::ArgumentList& arguments, const juce::File& archive, const juce::Array<juce::File>& items, const jam::Strings& triples)
{
    if (BinaryWriter::hasLayout (arguments) or arguments.containsOption (getBackgroundFlag().toJuceString()))
        return juce::Result::fail ((jam::String { archive.getFullPathName() } + Id::diagnosticSeparator
                                    + text::Diagnostics::failPackOption).toJuceString());

    juce::StringPairArray links { false };

    for (int row { 0 }; row < items.size(); ++row)
        if (hasLink (triples, row))
            links.set (getLinkName (triples, row).toJuceString(), getLinkTarget (triples, row).toJuceString());

    return ZipWriter::toFile (archive, items, links);
}

juce::Result Pack::toDmg (const juce::ArgumentList& arguments, const juce::File& archive, const juce::Array<juce::File>& items, const jam::Strings& triples)
{
   #if JUCE_MAC
    const auto stage { archive.getSiblingFile (archive.getFileNameWithoutExtension()).getNonexistentSibling (false) };
    const auto stageFailure { juce::Result::fail ((jam::String { stage.getFullPathName() } + Id::diagnosticSeparator
                                                   + text::Diagnostics::failOutputWrite).toJuceString()) };

    if (stage.createDirectory().wasOk())
    {
        const auto stagedItems (getStagedItems (stage, items));
        juce::Result created { addStageItems (items, stagedItems) };

        if (created.wasOk())
            created = addStage (arguments, stage, archive, items, triples);

        if (created.wasOk())
        {
            const auto imageArguments { getImageArguments (stage, archive) };

            created = Toolchain::runProcess (imageArguments, juce::File::getCurrentWorkingDirectory(), imageArguments.joinIntoString (jam::String::charToString (Chars::space)));
        }

        const auto removed { stage.deleteRecursively() };

        return created.wasOk() ? (removed ? juce::Result::ok() : stageFailure) : created;
    }

    return stageFailure;
   #else
    juce::ignoreUnused (arguments, items, triples);

    return juce::Result::fail ((jam::String { archive.getFullPathName() } + Id::diagnosticSeparator
                                + text::Diagnostics::failArchiveHost).toJuceString());
   #endif
}
#if JUCE_MAC
jam::Strings Pack::getImageArguments (const juce::File& stage, const juce::File& archiveFile)
{
    static constexpr const char* createVerb { "create" };
    static constexpr const char* overwriteFlag { "-ov" };
    static constexpr const char* sourceFolderFlag { "-srcfolder" };
    static constexpr const char* volumeNameFlag { "-volname" };
    static constexpr const char* fileSystemFlag { "-fs" };
    static constexpr const char* fileSystem { "HFS+" };
    static constexpr const char* formatFlag { "-format" };
    static constexpr const char* compressedFormat { "UDZO" };

    return jam::Strings { Id::hdiutil, createVerb, overwriteFlag, sourceFolderFlag, stage.getFullPathName().toRawUTF8(),
                          volumeNameFlag, archiveFile.getFileNameWithoutExtension().toRawUTF8(),
                          fileSystemFlag, fileSystem,
                          formatFlag, compressedFormat, archiveFile.getFullPathName().toRawUTF8() };
}

juce::Result Pack::addStage (const juce::ArgumentList& arguments, const juce::File& stage, const juce::File& archive, const juce::Array<juce::File>& items, const jam::Strings& triples)
{
    if (const auto result { addStageLinks (stage, triples, items.size()) }; not result.wasOk())
        return result;

    if (const auto result { addStageBackground (arguments, stage) }; not result.wasOk())
        return result;

    return addStageLayout (arguments, stage, archive, items, triples);
}

juce::Result Pack::addStageItems (const juce::Array<juce::File>& items, const juce::Array<juce::File>& stagedItems)
{
    for (int index { 0 }; index < items.size(); ++index)
    {
        const auto& item { items.getReference (index) };
        const auto& copy { stagedItems.getReference (index) };

        if (copyfile (item.getFullPathName().toRawUTF8(), copy.getFullPathName().toRawUTF8(), nullptr,
                      COPYFILE_CLONE | COPYFILE_RECURSIVE) != 0)
            return juce::Result::fail ((jam::String { copy.getFullPathName() } + Id::diagnosticSeparator
                                        + text::Diagnostics::failOutputWrite).toJuceString());

        if (const auto result { IconWriter::toBundle (copy) }; not result.wasOk())
            return result;
    }

    return juce::Result::ok();
}

juce::Result Pack::addStageLinks (const juce::File& stage, const jam::Strings& triples, int rowCount)
{
    for (int row { 0 }; row < rowCount; ++row)
    {
        if (hasLink (triples, row))
        {
            const auto linkFile { stage.getChildFile (getLinkName (triples, row).toJuceString()) };

            if (not juce::File::createSymbolicLink (linkFile, getLinkTarget (triples, row).toJuceString(), true))
                return juce::Result::fail ((jam::String { linkFile.getFullPathName() } + Id::diagnosticSeparator
                                            + text::Diagnostics::failOutputWrite).toJuceString());
        }
    }

    return juce::Result::ok();
}

juce::Array<juce::File> Pack::getStagedItems (const juce::File& stage, const juce::Array<juce::File>& items)
{
    juce::Array<juce::File> stagedItems;

    for (const auto& item : items)
        stagedItems.add (stage.getChildFile (item.getFileName()));

    return stagedItems;
}

jam::String Pack::getBackgroundName (const juce::ArgumentList& arguments)
{
    return arguments.containsOption (getBackgroundFlag().toJuceString())
               ? Id::backgroundPrefix + jam::String { getBackground (arguments).getFileExtension() }
               : jam::String {};
}

juce::Result Pack::addStageBackground (const juce::ArgumentList& arguments, const juce::File& stage)
{
    if (arguments.containsOption (getBackgroundFlag().toJuceString()))
    {
        const auto background { getBackground (arguments) };
        const auto backgroundCopy { stage.getChildFile (getBackgroundName (arguments).toJuceString()) };

        if (copyfile (background.getFullPathName().toRawUTF8(), backgroundCopy.getFullPathName().toRawUTF8(), nullptr, COPYFILE_CLONE) != 0)
            return juce::Result::fail ((jam::String { backgroundCopy.getFullPathName() } + Id::diagnosticSeparator
                                        + text::Diagnostics::failOutputWrite).toJuceString());
    }

    return juce::Result::ok();
}

juce::Result Pack::addStageLayout (const juce::ArgumentList& arguments, const juce::File& stage, const juce::File& archive, const juce::Array<juce::File>& items, const jam::Strings& triples)
{
    const auto dsStore { stage.getChildFile (Id::dsStore.toString().toJuceString()) };
    jam::Strings itemNames;
    jam::Strings linkNames;

    for (int row { 0 }; row < items.size(); ++row)
    {
        itemNames.add (jam::String { items.getReference (row).getFileName() });
        linkNames.add (hasLink (triples, row) ? getLinkName (triples, row) : jam::String {});
    }

    const auto store { BinaryWriter::getStore (arguments, itemNames, linkNames, jam::String { archive.getFileNameWithoutExtension() }, getBackgroundName (arguments)) };

    return store.has_value() and dsStore.replaceWithData (store->getData(), store->getSize())
               ? juce::Result::ok()
               : juce::Result::fail ((jam::String { dsStore.getFullPathName() } + Id::diagnosticSeparator
                                      + text::Diagnostics::failOutputWrite).toJuceString());
}
#endif

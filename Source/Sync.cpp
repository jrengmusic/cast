#include "Sync.h"

juce::Result Sync::run (const juce::File& sourceRoot, const juce::File& targetRoot, const jam::MarkdownWriter& formatter)
{
    const auto sourceInfoFile { getInfoFile (sourceRoot) };
    const auto targetInfoFile { getInfoFile (targetRoot) };

    if (const auto result { isRootsDistinct (sourceRoot, targetRoot) }; not result.wasOk())
        return result;

    if (const auto result { isInfoPresent (sourceInfoFile) }; not result.wasOk())
        return result;

    if (const auto result { isInfoPresent (targetInfoFile) }; not result.wasOk())
        return result;

    const auto sourceInfo { Model::load (sourceInfoFile) };
    const auto targetInfo { Model::load (targetInfoFile) };

    if (const auto result {
            isComposedComplete (sourceInfoFile, targetInfoFile, *sourceInfo, *targetInfo) };
        not result.wasOk())
        return result;

    return runGates (sourceRoot, targetRoot, *sourceInfo, *targetInfo, formatter);
}

juce::File Sync::getInfoFile (const juce::File& root)
{
    return root.getChildFile (files::userModulesInfo.toString().toJuceString());
}

jam::String Sync::getNormalizedPath (const jam::String& relativePath)
{
    return relativePath.replace (Chars::backslash, Chars::slash);
}

juce::Result Sync::runGates (const juce::File& sourceRoot, const juce::File& targetRoot,
    const Model& sourceInfo, const Model& targetInfo, const jam::MarkdownWriter& formatter)
{
    static const jam::String filePrefixKeyText { Id::filePrefix.toStringView() };
    const auto sourceFilePrefix { getIdentityValue (sourceInfo, filePrefixKeyText) };
    const auto targetFilePrefix { getIdentityValue (targetInfo, filePrefixKeyText) };
    const auto sourceDeclaredNames (getDeclaredModuleNames (sourceInfo));
    const auto targetDeclaredNames (getDeclaredModuleNames (targetInfo));
    const auto sourceKernelNames (getKernelModuleNames (sourceInfo));
    const auto targetKernelNames (getKernelModuleNames (targetInfo));
    const auto sourceKernelSubmodulePaths (getKernelSubmodulePaths (sourceInfo));
    const auto targetKernelSubmodulePaths (getKernelSubmodulePaths (targetInfo));

    if (const auto result { isKernelDeclared (sourceRoot, targetRoot, sourceFilePrefix, targetFilePrefix,
            sourceDeclaredNames, targetDeclaredNames, sourceKernelNames, targetKernelNames) };
        not result.wasOk())
        return result;

    if (const auto result { isSubmoduleDeclared (sourceRoot, targetRoot, sourceInfo, targetInfo,
            sourceKernelNames, targetKernelNames, sourceKernelSubmodulePaths, targetKernelSubmodulePaths,
            sourceFilePrefix, targetFilePrefix) };
        not result.wasOk())
        return result;

    return runWalk (sourceRoot, targetRoot, sourceInfo, targetInfo, sourceFilePrefix, targetFilePrefix, formatter);
}

juce::Result Sync::isSubmoduleDeclared (const juce::File& sourceRoot, const juce::File& targetRoot,
    const Model& sourceInfo, const Model& targetInfo, const jam::HashSet<jam::String>& sourceKernelNames,
    const jam::HashSet<jam::String>& targetKernelNames,
    const jam::HashSet<jam::String>& sourceKernelSubmodulePaths,
    const jam::HashSet<jam::String>& targetKernelSubmodulePaths, const jam::String& sourceFilePrefix,
    const jam::String& targetFilePrefix)
{
    if (const auto result { isSubmoduleListed (sourceRoot,
            getDiskPaths (sourceRoot, sourceKernelNames, getIgnorePatterns (sourceInfo)),
            getDeclaredSubmodulePaths (sourceInfo, sourceKernelNames), jam::HashSet<jam::String> {}) };
        not result.wasOk())
        return result;

    if (const auto result { isSubmoduleListed (targetRoot,
            getDiskPaths (targetRoot, targetKernelNames, getIgnorePatterns (targetInfo)),
            getDeclaredSubmodulePaths (targetInfo, targetKernelNames), targetKernelSubmodulePaths) };
        not result.wasOk())
        return result;

    return isCorresponding (sourceRoot, targetRoot, sourceKernelSubmodulePaths,
        targetKernelSubmodulePaths, sourceFilePrefix, targetFilePrefix);
}

juce::Result Sync::isKernelDeclared (const juce::File& sourceRoot, const juce::File& targetRoot,
    const jam::String& sourceFilePrefix, const jam::String& targetFilePrefix,
    const jam::HashSet<jam::String>& sourceDeclaredNames, const jam::HashSet<jam::String>& targetDeclaredNames,
    const jam::HashSet<jam::String>& sourceKernelNames, const jam::HashSet<jam::String>& targetKernelNames)
{
    if (const auto result { isKernelPresent (sourceRoot, sourceKernelNames) }; not result.wasOk())
        return result;

    if (const auto result { isKernelPresent (targetRoot, targetKernelNames) }; not result.wasOk())
        return result;

    if (const auto result {
            isPrefixDeclared (sourceRoot, sourceFilePrefix, sourceDeclaredNames) };
        not result.wasOk())
        return result;

    if (const auto result {
            isPrefixDeclared (targetRoot, targetFilePrefix, targetDeclaredNames) };
        not result.wasOk())
        return result;

    return isCorresponding (
        sourceRoot, targetRoot, sourceKernelNames, targetKernelNames, sourceFilePrefix, targetFilePrefix);
}

juce::Result Sync::runWalk (const juce::File& sourceRoot, const juce::File& targetRoot,
    const Model& sourceInfo, const Model& targetInfo, const jam::String& sourceFilePrefix,
    const jam::String& targetFilePrefix, const jam::MarkdownWriter& formatter)
{
    const auto identityRows (getIdentityRows (sourceInfo, targetInfo));
    const auto [sourceNamespace, targetNamespace] {
        getIdentityValues (sourceInfo, targetInfo, Id::tokenNamespace.toString()) };
    const auto namespaceSpacePair { getNamespaceSpacePair (sourceNamespace, targetNamespace) };
    const auto namespaceColonPair { getNamespaceColonPair (sourceNamespace, targetNamespace) };

    const auto sourceFiles (getSyncFiles (sourceRoot, sourceInfo));

    if (const auto result { runContamination (sourceFiles, sourceRoot, sourceInfo, targetInfo, identityRows,
            namespaceSpacePair, namespaceColonPair) };
        not result.wasOk())
        return result;

    return runTransform (sourceFiles, sourceRoot, targetRoot, sourceFilePrefix, targetFilePrefix, sourceInfo,
        targetInfo, identityRows, namespaceSpacePair, namespaceColonPair, formatter);
}

juce::Result Sync::runContamination (const jam::Array<juce::File>& sourceFiles, const juce::File& sourceRoot,
    const Model& sourceInfo, const Model& targetInfo, const jam::Array<const Model::Element*>& identityRows,
    const std::pair<jam::String, jam::String>& namespaceSpacePair,
    const std::pair<jam::String, jam::String>& namespaceColonPair)
{
    jam::Array<jam::String> checkResults;
    checkResults.resize (sourceFiles.size());

    Jobs::run (sourceFiles.size(),
        [&sourceFiles, &sourceRoot, &sourceInfo, &targetInfo, &identityRows, &namespaceSpacePair,
            &namespaceColonPair, &checkResults] (int index)
        {
            checkResults.at (index) = getContaminationCheck (sourceFiles.at (index), sourceRoot, sourceInfo,
                targetInfo, identityRows, namespaceSpacePair, namespaceColonPair);
        });

    for (const auto& error : checkResults)
        if (error.isNotEmpty())
            return juce::Result::fail (error.toJuceString());

    return juce::Result::ok();
}

jam::Array<std::pair<jam::String, jam::String>> Sync::getSyncResults (const jam::Array<juce::File>& sourceFiles,
    const juce::File& sourceRoot, const juce::File& targetRoot, const jam::String& sourceFilePrefix,
    const jam::String& targetFilePrefix, const Model& sourceInfo, const Model& targetInfo,
    const jam::Array<const Model::Element*>& identityRows, const std::pair<jam::String, jam::String>& namespaceSpacePair,
    const std::pair<jam::String, jam::String>& namespaceColonPair, const jam::MarkdownWriter& formatter)
{
    jam::Array<std::pair<jam::String, jam::String>> syncResults;
    syncResults.resize (sourceFiles.size());

    Jobs::run (sourceFiles.size(),
        [&sourceFiles, &sourceRoot, &targetRoot, &sourceFilePrefix, &targetFilePrefix, &sourceInfo, &targetInfo,
            &identityRows, &namespaceSpacePair, &namespaceColonPair, &formatter,
            &syncResults] (int index)
        {
            syncResults.at (index) = getSyncOutcome (sourceFiles.at (index), sourceRoot, targetRoot,
                sourceFilePrefix, targetFilePrefix, sourceInfo, targetInfo, identityRows, namespaceSpacePair,
                namespaceColonPair, formatter);
        });

    return syncResults;
}

juce::Result Sync::runTransform (const jam::Array<juce::File>& sourceFiles, const juce::File& sourceRoot,
    const juce::File& targetRoot, const jam::String& sourceFilePrefix, const jam::String& targetFilePrefix,
    const Model& sourceInfo, const Model& targetInfo, const jam::Array<const Model::Element*>& identityRows,
    const std::pair<jam::String, jam::String>& namespaceSpacePair,
    const std::pair<jam::String, jam::String>& namespaceColonPair, const jam::MarkdownWriter& formatter)
{
    const auto syncResults (getSyncResults (sourceFiles, sourceRoot, targetRoot, sourceFilePrefix,
        targetFilePrefix, sourceInfo, targetInfo, identityRows, namespaceSpacePair, namespaceColonPair,
        formatter));

    jam::Array<jam::String> writtenPaths;

    for (const auto& [writtenPath, error] : syncResults)
    {
        if (error.isNotEmpty())
            return juce::Result::fail (error.toJuceString());

        if (writtenPath.isNotEmpty())
            writtenPaths.add (writtenPath);
    }

    printReport (writtenPaths);

    return juce::Result::ok();
}

jam::String Sync::getIdentityValue (const Model& info, const jam::String& key)
{
    return info.getValue (*info.getTableRow (Id::identity, jam::Identifier (key.c_str())), Id::value);
}

std::pair<jam::String, jam::String>
Sync::getIdentityValues (const Model& sourceInfo, const Model& targetInfo, const jam::String& key)
{
    return { getIdentityValue (sourceInfo, key), getIdentityValue (targetInfo, key) };
}

std::pair<jam::String, jam::String>
Sync::getNamespaceSpacePair (const jam::String& sourceValue, const jam::String& targetValue)
{
    static const auto namespaceSpaceText {
        jam::String { Id::tokenNamespace.toStringView() } + jam::String::charToString (Chars::space) };

    return { namespaceSpaceText + sourceValue, namespaceSpaceText + targetValue };
}

std::pair<jam::String, jam::String>
Sync::getNamespaceColonPair (const jam::String& sourceValue, const jam::String& targetValue)
{
    return { sourceValue + Id::doubleColon.toStringView(), targetValue + Id::doubleColon.toStringView() };
}

jam::Array<const Model::Element*> Sync::getIdentityRows (const Model& sourceInfo, const Model& targetInfo)
{
    static const jam::String namespaceKeyText { Id::tokenNamespace.toStringView() };

    jam::Array<const Model::Element*> rows;

    for (auto* sourceRow : sourceInfo.getTableRows (Id::identity))
    {
        const auto key { sourceInfo.getValue (*sourceRow, Id::key) };

        if (key.compare (namespaceKeyText) != 0
            and targetInfo.getTableRow (Id::identity, jam::Identifier (key.c_str())) != nullptr)
            rows.add (sourceRow);
    }

    std::stable_sort (rows.begin(), rows.end(),
        [&sourceInfo] (const Model::Element* first, const Model::Element* second)
        {
            const auto firstValue { sourceInfo.getValue (*first, Id::value) };
            const auto secondValue { sourceInfo.getValue (*second, Id::value) };

            return firstValue.length() != secondValue.length()
                       ? firstValue.length() > secondValue.length()
                       : firstValue.compare (secondValue) > 0;
        });

    jam::Array<const Model::Element*> sortedRows;

    for (auto* row : rows)
        if (sortedRows.isEmpty()
            or sourceInfo.getValue (*sortedRows.last(), Id::value).compare (sourceInfo.getValue (*row, Id::value))
                   != 0)
            sortedRows.add (row);

    return sortedRows;
}

std::pair<jam::String, jam::String>
Sync::getRowPair (const Model& sourceInfo, const Model& targetInfo, const Model::Element* row)
{
    const auto key { sourceInfo.getValue (*row, Id::key) };
    const auto sourceValue { sourceInfo.getValue (*row, Id::value) };
    const auto targetValue {
        targetInfo.getValue (*targetInfo.getTableRow (Id::identity, jam::Identifier (key.c_str())), Id::value) };

    return { sourceValue, targetValue };
}

bool Sync::isRowWordBoundary (const Model& sourceInfo, const Model::Element* row)
{
    static const jam::String wordBoundaryText { Id::word.toStringView() };

    return sourceInfo.getValue (*row, Id::syncBoundary).compare (wordBoundaryText) == 0;
}

int Sync::getPendingLength (bool pending, const jam::String& source) noexcept
{
    return pending ? source.length() : -1;
}

int Sync::getRowLength (const Model& sourceInfo, const jam::Array<const Model::Element*>& identityRows, int rowIndex)
{
    return rowIndex < identityRows.size() ? sourceInfo.getValue (*identityRows.at (rowIndex), Id::value).length()
                                           : -1;
}

jam::String Sync::getTransformedText (const jam::String& text, const Model& sourceInfo,
    const Model& targetInfo, const jam::Array<const Model::Element*>& identityRows,
    const std::pair<jam::String, jam::String>& namespaceSpacePair,
    const std::pair<jam::String, jam::String>& namespaceColonPair)
{
    auto transformed { text };

    forEachIdentityPair (sourceInfo, targetInfo, identityRows, namespaceSpacePair, namespaceColonPair,
        [&transformed] (const jam::String& sourceValue, const jam::String& targetValue, bool isWordBoundary)
        {
            transformed = isWordBoundary
                              ? Transforms::getWordBoundaryReplaced (transformed, sourceValue, targetValue)
                              : transformed.replace (sourceValue, targetValue);
        });

    return transformed;
}

jam::String Sync::getContaminationToken (const jam::String& text, const Model& sourceInfo,
    const Model& targetInfo, const jam::Array<const Model::Element*>& identityRows,
    const std::pair<jam::String, jam::String>& namespaceSpacePair,
    const std::pair<jam::String, jam::String>& namespaceColonPair)
{
    jam::String token;

    forEachIdentityPair (sourceInfo, targetInfo, identityRows, namespaceSpacePair, namespaceColonPair,
        [&text, &token] (const jam::String&, const jam::String& targetValue, bool isWordBoundary)
        {
            if (token.isEmpty() and targetValue.isNotEmpty()
                and (isWordBoundary ? Transforms::containsWholeWord (text, targetValue)
                                    : text.contains (targetValue)))
                token = targetValue;
        });

    return token;
}

jam::HashSet<jam::String> Sync::getDeclaredModuleNames (const Model& info)
{
    jam::HashSet<jam::String> names;

    for (auto* row : info.getTableRows (Id::tokenModule))
        names.insert (info.getValue (*row, Id::name));

    return names;
}

const jam::Array<jam::Identifier>& Sync::getDirectoryTables()
{
    static const jam::Array<jam::Identifier> directoryTables { Id::cast, Id::resources, Id::patch };

    return directoryTables;
}

jam::String Sync::getDirectoryPath (const Model& info, const jam::Identifier& tableId, const Model::Element& row)
{
    static const auto slashText { jam::String::charToString (Chars::slash) };

    return jam::String { tableId.toStringView() } + slashText + info.getValue (row, Id::path);
}

jam::HashSet<jam::String> Sync::getKernelModuleNames (const Model& info)
{
    static const jam::String kernelClassText { Id::kernel.toStringView() };

    jam::HashSet<jam::String> names;

    for (auto* row : info.getTableRows (Id::tokenModule))
        if (info.getValue (*row, Id::codeClass).compare (kernelClassText) == 0)
            names.insert (info.getValue (*row, Id::name));

    for (const auto& tableId : getDirectoryTables())
        for (auto* row : info.getTableRows (tableId))
            if (info.getValue (*row, Id::codeClass).compare (kernelClassText) == 0)
                names.insert (jam::String { tableId.toStringView() });

    return names;
}

jam::Array<jam::String> Sync::getIgnorePatterns (const Model& info)
{
    jam::Array<jam::String> patterns;

    for (auto* row : info.getTableRows (Id::ignore))
        patterns.add (info.getValue (*row, Id::value));

    return patterns;
}

jam::String Sync::getSubmodulePath (const Model& info, const Model::Element& row)
{
    return info.getValue (row, Id::path);
}

jam::HashSet<jam::String> Sync::getDeclaredSubmodulePaths (const Model& info,
    const jam::HashSet<jam::String>& kernelNames)
{
    jam::HashSet<jam::String> paths;

    for (auto* row : info.getTableRows (Id::submodule))
    {
        const auto path { getSubmodulePath (info, *row) };

        if (kernelNames.contains (getKernelScopeName (path)))
            paths.insert (path);
    }

    for (const auto& tableId : getDirectoryTables())
        if (kernelNames.contains (tableId.toStringView()))
            for (auto* row : info.getTableRows (tableId))
                paths.insert (getDirectoryPath (info, tableId, *row));

    return paths;
}

jam::HashSet<jam::String> Sync::getKernelSubmodulePaths (const Model& info)
{
    static const jam::String kernelClassText { Id::kernel.toStringView() };

    jam::HashSet<jam::String> paths;

    for (auto* row : info.getTableRows (Id::submodule))
        if (info.getValue (*row, Id::codeClass).compare (kernelClassText) == 0)
            paths.insert (getSubmodulePath (info, *row));

    for (const auto& tableId : getDirectoryTables())
        for (auto* row : info.getTableRows (tableId))
            if (info.getValue (*row, Id::codeClass).compare (kernelClassText) == 0)
                paths.insert (getDirectoryPath (info, tableId, *row));

    return paths;
}

bool Sync::isIgnored (const jam::String& relativePath, const jam::Array<jam::String>& patterns)
{
    static constexpr bool ignoreCaseInMatch { false };

    for (const auto& pattern : patterns)
        if (relativePath.toJuceString().matchesWildcard (pattern.toJuceString(), ignoreCaseInMatch))
            return true;

    return false;
}

jam::Array<juce::File> Sync::getKernelFiles (const juce::File& root, const jam::HashSet<jam::String>& kernelNames)
{
    jam::Array<juce::File> files;

    for (const auto& name : kernelNames)
        for (const auto& file : root.getChildFile (name.toJuceString()).findChildFiles (juce::File::findFiles, true))
            files.add (file);

    return files;
}

jam::HashSet<jam::String> Sync::getDiskPaths (const juce::File& root,
    const jam::HashSet<jam::String>& kernelNames, const jam::Array<jam::String>& ignorePatterns)
{
    jam::HashSet<jam::String> paths;

    for (const auto& file : getKernelFiles (root, kernelNames))
    {
        const auto rootRelativePath { getNormalizedPath (jam::String { file.getRelativePathFrom (root) }) };

        if (not isIgnored (rootRelativePath, ignorePatterns))
            paths.insert (rootRelativePath);
    }

    return paths;
}

jam::Array<juce::File> Sync::getSyncFiles (const juce::File& root, const Model& info)
{
    static const jam::String kernelClassText { Id::kernel.toStringView() };

    jam::Array<juce::File> files;

    for (auto* row : info.getTableRows (Id::submodule))
        if (info.getValue (*row, Id::codeClass).compare (kernelClassText) == 0)
            files.add (root.getChildFile (getSubmodulePath (info, *row).toJuceString()));

    for (const auto& tableId : getDirectoryTables())
        for (auto* row : info.getTableRows (tableId))
            if (info.getValue (*row, Id::codeClass).compare (kernelClassText) == 0)
                files.add (root.getChildFile (getDirectoryPath (info, tableId, *row).toJuceString()));

    return files;
}

jam::String Sync::getNewlineNormalized (const jam::String& text)
{
    static const auto crlfText {
        jam::String::charToString (Chars::carriageReturn) + jam::String::charToString (Chars::newline) };
    static const auto newlineText { jam::String::charToString (Chars::newline) };

    return text.replace (crlfText, newlineText);
}

jam::String Sync::getCanonicalMarkdown (const jam::String& text, const jam::MarkdownWriter& formatter)
{
    if (const auto document { jam::MarkdownDocument::parse (text) }; document != nullptr)
        return formatter.getText (*document);

    return text;
}

jam::String Sync::getKernelScopeName (const jam::String& relativePath)
{
    static const auto slashText { jam::String::charToString (Chars::slash) };

    return relativePath.upTo (slashText, false);
}

bool Sync::hasBinaryMarker (const juce::MemoryBlock& data) noexcept
{
    static constexpr size_t binaryScanLimit { 8000 };

    const auto* bytes { static_cast<const char*> (data.getData()) };
    const auto scanLength { std::min (data.getSize(), binaryScanLimit) };

    for (size_t index { 0 }; index < scanLength; ++index)
        if (bytes[index] == static_cast<char> (Chars::nullCharacter))
            return true;

    return false;
}

jam::String Sync::getContaminationCheck (const juce::File& sourceFile, const juce::File& sourceRoot,
    const Model& sourceInfo, const Model& targetInfo, const jam::Array<const Model::Element*>& identityRows,
    const std::pair<jam::String, jam::String>& namespaceSpacePair,
    const std::pair<jam::String, jam::String>& namespaceColonPair)
{
    const auto rootRelativePath { getNormalizedPath (jam::String { sourceFile.getRelativePathFrom (sourceRoot) }) };
    juce::MemoryBlock rawData;

    if (not sourceFile.loadFileAsData (rawData))
        return rootRelativePath + Id::diagnosticSeparator + text::Diagnostics::failSyncRead;

    if (hasBinaryMarker (rawData))
        return {};

    const jam::String text {
        static_cast<const char*> (rawData.getData()), rawData.getSize() };
    const auto token { getContaminationToken (
        text, sourceInfo, targetInfo, identityRows, namespaceSpacePair, namespaceColonPair) };

    if (token.isEmpty())
        return {};

    return rootRelativePath + Id::diagnosticSeparator + text::Diagnostics::failSyncContamination
         + Id::diagnosticSeparator + token;
}

jam::String Sync::getWriteFailure (const juce::File& targetFile)
{
    return jam::String { targetFile.getFullPathName() } + Id::diagnosticSeparator + text::Diagnostics::failOutputWrite;
}

jam::String Sync::getCaseReconciliationFailure (const juce::File& targetFile)
{
    for (const auto& sibling : targetFile.getParentDirectory().findChildFiles (juce::File::findFiles, false))
        if (sibling.getFileName().compareIgnoreCase (targetFile.getFileName()) == 0
            and sibling.getFileName().compare (targetFile.getFileName()) != 0)
            if (not sibling.moveFileTo (targetFile))
                return getWriteFailure (targetFile);

    return {};
}

std::pair<jam::String, jam::String> Sync::getBinaryWriteOutcome (const juce::File& targetFile,
    const jam::String& targetRelativePath, const juce::MemoryBlock& binaryContent)
{
    juce::MemoryBlock currentData;
    targetFile.loadFileAsData (currentData);

    if (currentData == binaryContent)
        return { {}, {} };

    return targetFile.replaceWithData (binaryContent.getData(), binaryContent.getSize())
               ? std::make_pair (targetRelativePath, jam::String {})
               : std::make_pair (jam::String {}, getWriteFailure (targetFile));
}

std::pair<jam::String, jam::String> Sync::getTextWriteOutcome (const juce::File& targetFile,
    const jam::String& targetRelativePath, const jam::String& textContent)
{
    static const auto newlineText { jam::String::charToString (Chars::newline) };

    if (jam::String { targetFile.loadFileAsString() }.compare (textContent) == 0)
        return { {}, {} };

    return targetFile.replaceWithText (textContent.toJuceString(), false, false, newlineText.c_str())
               ? std::make_pair (targetRelativePath, jam::String {})
               : std::make_pair (jam::String {}, getWriteFailure (targetFile));
}

std::pair<jam::String, jam::String> Sync::getWriteOutcome (const juce::File& targetFile,
    const jam::String& targetRelativePath, bool isBinary, const jam::String& textContent,
    const juce::MemoryBlock& binaryContent)
{
    targetFile.getParentDirectory().createDirectory();

    if (const auto reconciliationFailure { getCaseReconciliationFailure (targetFile) };
        reconciliationFailure.isNotEmpty())
        return { {}, reconciliationFailure };

    if (isBinary)
        return getBinaryWriteOutcome (targetFile, targetRelativePath, binaryContent);

    return getTextWriteOutcome (targetFile, targetRelativePath, textContent);
}

jam::Strings Sync::getRegionKeptLines (const jam::Strings& lines, const jam::Strings& targetLines,
    const jam::String& beginValue, const jam::String& endValue)
{
    const auto [sourceBegin, sourceEnd] { Transforms::getDelimiterLines (lines, beginValue, endValue) };
    const auto [targetBegin, targetEnd] { Transforms::getDelimiterLines (targetLines, beginValue, endValue) };

    if (sourceEnd >= 0 and targetEnd >= 0)
        return Transforms::getSplicedLines (lines, sourceBegin, sourceEnd, targetLines, targetBegin + 1, targetEnd);

    return lines;
}

jam::String Sync::getRegionKeptText (
    const jam::String& text, const juce::File& targetFile, const Model& targetInfo)
{
    if (targetFile.existsAsFile())
    {
        const auto targetLines (jam::Strings::fromLines (jam::String { targetFile.loadFileAsString() }));
        auto lines (jam::Strings::fromLines (text));

        for (auto* row : targetInfo.getTableRows (Id::region))
            lines = getRegionKeptLines (
                lines, targetLines, targetInfo.getValue (*row, Id::begin), targetInfo.getValue (*row, Id::end));

        return Transforms::getJoinedText (lines, text);
    }

    return text;
}

std::pair<jam::String, jam::String> Sync::getSyncOutcome (const juce::File& sourceFile,
    const juce::File& sourceRoot, const juce::File& targetRoot, const jam::String& sourceFilePrefix,
    const jam::String& targetFilePrefix, const Model& sourceInfo, const Model& targetInfo,
    const jam::Array<const Model::Element*>& identityRows, const std::pair<jam::String, jam::String>& namespaceSpacePair,
    const std::pair<jam::String, jam::String>& namespaceColonPair, const jam::MarkdownWriter& formatter)
{
    const auto rootRelativePath { getNormalizedPath (jam::String { sourceFile.getRelativePathFrom (sourceRoot) }) };
    const auto targetRelativePath { Transforms::getTransformedPath (rootRelativePath, sourceFilePrefix, targetFilePrefix) };
    const auto targetFile { targetRoot.getChildFile (targetRelativePath.toJuceString()) };

    juce::MemoryBlock rawData;

    if (not sourceFile.loadFileAsData (rawData))
        return { {}, rootRelativePath + Id::diagnosticSeparator + text::Diagnostics::failSyncRead };

    if (hasBinaryMarker (rawData))
        return getWriteOutcome (targetFile, targetRelativePath, true, {}, rawData);

    const jam::String text {
        static_cast<const char*> (rawData.getData()), rawData.getSize() };
    auto transformed { getNewlineNormalized (getTransformedText (
        text, sourceInfo, targetInfo, identityRows, namespaceSpacePair, namespaceColonPair)) };
    const auto kernelScopeName { getKernelScopeName (rootRelativePath) };

    if (sourceFile.hasFileExtension (Extensions::md) and not kernelScopeName.startsWith (sourceFilePrefix))
        transformed = getCanonicalMarkdown (transformed, formatter);

    transformed = getRegionKeptText (transformed, targetFile, targetInfo);

    return getWriteOutcome (targetFile, targetRelativePath, false, transformed, juce::MemoryBlock {});
}

jam::Array<jam::String> Sync::getReportLines (const jam::Array<jam::String>& paths)
{
    jam::Array<jam::String> filtered;

    for (const auto& path : paths)
        if (path.isNotEmpty())
            filtered.add (path);

    filtered.sort();
    return filtered;
}

void Sync::printReport (const jam::Array<jam::String>& writtenPaths)
{
    for (const auto& path : getReportLines (writtenPaths))
        printf ("%s\n", path.c_str());
}

juce::Result Sync::isRootsDistinct (const juce::File& sourceRoot, const juce::File& targetRoot)
{
    if (sourceRoot == targetRoot)
        return juce::Result::fail ((jam::String { sourceRoot.getFullPathName() }
                                    + Id::diagnosticSeparator + text::Diagnostics::failSyncRoot).toJuceString());

    return juce::Result::ok();
}
juce::Result Sync::isInfoPresent (const juce::File& infoFile)
{
    if (not infoFile.existsAsFile())
        return juce::Result::fail ((jam::String { infoFile.getFullPathName() }
                                    + Id::diagnosticSeparator + text::Diagnostics::failSyncInfo).toJuceString());

    return juce::Result::ok();
}

juce::Result Sync::isComposedComplete (const juce::File& sourceInfoFile, const juce::File& targetInfoFile,
    const Model& sourceInfo, const Model& targetInfo)
{
    static const jam::Strings composedKeys { Id::tokenNamespace.toStringView(),
        Id::filePrefix.toStringView(), Id::macroPrefix.toStringView() };

    for (const auto& key : composedKeys)
    {
        const jam::Identifier keyId { key.c_str() };

        if (sourceInfo.getTableRow (Id::identity, keyId) == nullptr)
            return juce::Result::fail ((jam::String { sourceInfoFile.getFullPathName() } + Id::diagnosticSeparator
                                        + key + Id::diagnosticSeparator + text::Diagnostics::failSyncIdentity).toJuceString());

        if (targetInfo.getTableRow (Id::identity, keyId) == nullptr)
            return juce::Result::fail ((jam::String { targetInfoFile.getFullPathName() } + Id::diagnosticSeparator
                                        + key + Id::diagnosticSeparator + text::Diagnostics::failSyncIdentity).toJuceString());
    }

    return juce::Result::ok();
}

juce::Result Sync::isKernelPresent (const juce::File& root, const jam::HashSet<jam::String>& kernelNames)
{
    jam::Array<jam::String> missingNames;

    for (const auto& name : kernelNames)
        if (not root.getChildFile (name.toJuceString()).isDirectory())
            missingNames.add (name);

    missingNames.sort();

    if (missingNames.isEmpty())
        return juce::Result::ok();

    return juce::Result::fail ((jam::String { root.getFullPathName() } + Id::diagnosticSeparator + missingNames.at (0)
                                + Id::diagnosticSeparator + text::Diagnostics::failSyncModule).toJuceString());
}

juce::Result Sync::isPrefixDeclared (const juce::File& root, const jam::String& filePrefix,
    const jam::HashSet<jam::String>& declaredNames)
{
    for (const auto& directory : root.findChildFiles (juce::File::findDirectories, false))
    {
        const jam::String directoryName { directory.getFileName() };

        if (directoryName.startsWith (filePrefix) and not declaredNames.contains (directoryName))
            return juce::Result::fail ((jam::String { root.getFullPathName() } + Id::diagnosticSeparator + directoryName
                                        + Id::diagnosticSeparator + text::Diagnostics::failSyncModule).toJuceString());
    }

    return juce::Result::ok();
}

juce::Result Sync::isSubmoduleListed (const juce::File& root, const jam::HashSet<jam::String>& diskPaths,
    const jam::HashSet<jam::String>& declaredPaths, const jam::HashSet<jam::String>& writablePaths)
{
    jam::Array<jam::String> differences;

    for (const auto& path : diskPaths)
        if (not declaredPaths.contains (path))
            differences.add (path);

    for (const auto& path : declaredPaths)
        if (not diskPaths.contains (path) and not writablePaths.contains (path))
            differences.add (path);

    differences.sort();

    if (differences.isEmpty())
        return juce::Result::ok();

    return juce::Result::fail ((jam::String { root.getFullPathName() } + Id::diagnosticSeparator + differences.at (0)
                                + Id::diagnosticSeparator + text::Diagnostics::failSyncSubmodule).toJuceString());
}
juce::Result Sync::isCorresponding (const juce::File& sourceRoot, const juce::File& targetRoot,
    const jam::HashSet<jam::String>& sourceKernelNames, const jam::HashSet<jam::String>& targetKernelNames,
    const jam::String& sourceFilePrefix, const jam::String& targetFilePrefix)
{
    jam::HashSet<jam::String> transformedSourceNames;

    for (const auto& name : sourceKernelNames)
        transformedSourceNames.insert (Transforms::getTransformedPath (name, sourceFilePrefix, targetFilePrefix));

    jam::Array<jam::String> differences;

    for (const auto& name : transformedSourceNames)
        if (not targetKernelNames.contains (name))
            differences.add (name);

    for (const auto& name : targetKernelNames)
        if (not transformedSourceNames.contains (name))
            differences.add (name);

    differences.sort();

    if (differences.isEmpty())
        return juce::Result::ok();

    return juce::Result::fail ((jam::String { sourceRoot.getFullPathName() } + static_cast<char> (Chars::space)
                                + jam::String { targetRoot.getFullPathName() }
                                + Id::diagnosticSeparator + text::Diagnostics::failSyncCorrespondence
                                + Id::diagnosticSeparator + differences.at (0)).toJuceString());
}

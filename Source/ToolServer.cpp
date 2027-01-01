#include "ToolServer.h"

ToolServer::BuildRun::BuildRun (jam::Model& newModel, const jam::String& newRequestId)
{
    row.setProperty (Id::id, jam::PropertyValue { newRequestId });
    row.setProperty (Id::numMessages, jam::PropertyValue { 0 });
    row.setProperty (Id::exitCode, jam::PropertyValue { 0 });
    row.setProperty (Id::isOpen, jam::PropertyValue { 1 });
    newModel.getProperties().appendChild (row);

    client.onBytesReady = [this] (int numBytes)
    {
        if (numBytes > 0)
            parameters.store (numMessagesSlot, parameters.load<int> (numMessagesSlot) + 1);
    };

    client.onExit = [this] (int code)
    {
        parameters.store (exitCodeSlot, code);
        parameters.store (isOpenSlot, 0);
    };
}

ToolServer::BuildRun::~BuildRun()
{
    auto parent { row.getParent() };

    if (parent.isValid())
        parent.removeChild (row);
}

ToolServer::TableJob::TableJob (const jam::String& newRequestId, const jam::JsonDocument& document,
                                const jam::Document::Element& arguments, jam::AsyncUpdater& newOwner)
    : jam::ThreadPoolJob (newRequestId)
    , files (getStringsArgument (document, arguments, Id::files))
    , styleFile (getStringArgument (document, arguments, Id::styleFile))
    , owner (newOwner)
{
    filter.table = getStringArgument (document, arguments, Id::table);
    filter.column = getStringArgument (document, arguments, Id::column);
    filter.value = getStringArgument (document, arguments, Id::value);
    filter.match = getStringArgument (document, arguments, Id::match);
    filter.columns = getStringsArgument (document, arguments, Id::columns);
    filter.limit = getIntArgument (document, arguments, Id::limit);
}

jam::ThreadPoolJob::JobStatus ToolServer::TableJob::runJob()
{
    if (styleFile.isNotEmpty())
    {
        status = validateAbsolutePath (styleFile);

        if (status.wasOk() and not jam::File { styleFile }.existsAsFile())
            status = jam::Result::fail (jam::String { text::Diagnostics::failNotFound } + Id::diagnosticSeparator + styleFile);
    }

    jam::Strings fileOutputs;

    for (const auto& filePath : files)
    {
        if (shouldExit() or not status.wasOk())
            break;

        status = validateAbsolutePath (filePath);

        if (status.wasOk())
        {
            const jam::File targetFile { jam::File { filePath }.getLinkedTarget() };

            if (targetFile.existsAsFile())
            {
                const auto resolvedStyle { getStyleFile (styleFile, targetFile.getParentDirectory()) };
                const auto style { Model::load (resolvedStyle) };
                status = Validator::isFormat (*style);

                if (status.wasOk())
                {
                    Processor processor { targetFile.loadFileAsString(), targetFile, style->getReflowWidths() };
                    const auto [tablesResult, jsonText] { processor.getText (JsonWriter {}, filePath, filter) };
                    status = tablesResult;

                    if (status.wasOk())
                        fileOutputs.add (jsonText);
                }
            }
            else
            {
                status = jam::Result::fail (jam::String { text::Diagnostics::failNotFound } + Id::diagnosticSeparator + filePath);
            }
        }
    }

    if (status.wasOk())
    {
        jam::JsonWriter::appendObject (jsonResult, [&fileOutputs] (jam::String& object)
        {
            jam::JsonWriter::appendKey (object, Id::files);
            jam::JsonWriter::appendArray (object, [&fileOutputs] (jam::String& array)
            {
                for (const auto& entry : fileOutputs)
                {
                    jam::JsonWriter::appendSeparator (array);
                    array += entry;
                }
            });
        });
    }

    return jam::ThreadPoolJobs<TableJob>::setFinished (*this, owner);
}

ToolServer::GenerateJob::GenerateJob (const jam::String& newRequestId, const jam::JsonDocument& document,
                                      const jam::Document::Element& arguments, jam::AsyncUpdater& newOwner)
    : jam::ThreadPoolJob (newRequestId)
    , manifest (getStringArgument (document, arguments, Id::manifest))
    , files (getStringsArgument (document, arguments, Id::files))
    , formatOnly (getBoolArgument (document, arguments, Id::formatOnly))
    , skipFormat (getBoolArgument (document, arguments, Id::skipFormat))
    , outputDirectory (getStringArgument (document, arguments, Id::outputDirectory))
    , lineWrap (getIntArgument (document, arguments, Id::lineWrap))
    , styleFile (getStringArgument (document, arguments, Id::styleFile))
    , sourceRoot (getStringArgument (document, arguments, Id::sourceRoot))
    , targetRoot (getStringArgument (document, arguments, Id::targetRoot))
    , owner (newOwner)
{
}

jam::ThreadPoolJob::JobStatus ToolServer::GenerateJob::runJob()
{
    jam::Strings writtenFiles;

    if (manifest.isNotEmpty())
        status = validateAbsolutePath (manifest);

    if (status.wasOk() and outputDirectory.isNotEmpty())
        status = validateAbsolutePath (outputDirectory);

    if (status.wasOk() and styleFile.isNotEmpty())
    {
        status = validateAbsolutePath (styleFile);

        if (status.wasOk() and not jam::File { styleFile }.existsAsFile())
            status = jam::Result::fail (jam::String { text::Diagnostics::failNotFound } + Id::diagnosticSeparator + styleFile);
    }

    if (status.wasOk() and sourceRoot.isNotEmpty())
        status = validateAbsolutePath (sourceRoot);

    if (status.wasOk() and targetRoot.isNotEmpty())
        status = validateAbsolutePath (targetRoot);

    for (const auto& filePath : files)
        if (status.wasOk())
            status = validateAbsolutePath (filePath);

    if (status.wasOk())
    {
        if (manifest.isNotEmpty() and not formatOnly)
        {
            const jam::File manifestFile { jam::File { manifest }.getLinkedTarget() };

            if (manifestFile.existsAsFile())
            {
                const auto resolvedStyle { getStyleFile (styleFile, manifestFile.getParentDirectory()) };
                const auto style { Model::load (resolvedStyle) };
                status = Validator::isFormat (*style);

                if (status.wasOk())
                {
                    const jam::MarkdownWriter formatter { style->getLineWrap(), style->getReflowWidths(), {},
                                                          lineWrap > 0 ? std::optional<int> { lineWrap } : std::nullopt };
                    Processor processor { manifestFile.loadFileAsString(), manifestFile, style->getReflowWidths() };

                    if (not skipFormat)
                    {
                        const auto [formatResult, formattedFiles] { processor.format (formatter) };
                        status = formatResult;
                        writtenFiles.addArray (formattedFiles, 0, -1);
                    }

                    if (status.wasOk())
                    {
                        const auto [outputResult, generatedFiles] { processor.generateOutputs (outputDirectory) };
                        status = outputResult;
                        writtenFiles.addArray (generatedFiles, 0, -1);
                    }
                }
            }
            else
            {
                status = jam::Result::fail (jam::String { text::Diagnostics::failNotFound } + Id::diagnosticSeparator + manifest);
            }
        }
        else if (formatOnly and not files.isEmpty())
        {
            for (const auto& filePath : files)
            {
                if (shouldExit() or not status.wasOk())
                    break;

                const jam::File targetFile { jam::File { filePath }.getLinkedTarget() };

                if (targetFile.existsAsFile())
                {
                    const auto resolvedStyle { getStyleFile (styleFile, targetFile.getParentDirectory()) };
                    const auto style { Model::load (resolvedStyle) };
                    status = Validator::isFormat (*style);

                    if (status.wasOk())
                    {
                        const jam::MarkdownWriter formatter { style->getLineWrap(), style->getReflowWidths(), {},
                                                              lineWrap > 0 ? std::optional<int> { lineWrap } : std::nullopt };
                        Processor processor { targetFile.loadFileAsString(), targetFile, style->getReflowWidths() };
                        const auto [textResult, canonicalText] { processor.getText (formatter) };
                        status = textResult;
                    }
                }
                else
                {
                    status = jam::Result::fail (jam::String { text::Diagnostics::failNotFound } + Id::diagnosticSeparator + filePath);
                }
            }

            for (const auto& filePath : files)
            {
                if (shouldExit() or not status.wasOk())
                    break;

                const jam::File targetFile { jam::File { filePath }.getLinkedTarget() };
                const auto resolvedStyle { getStyleFile (styleFile, targetFile.getParentDirectory()) };
                const auto style { Model::load (resolvedStyle) };
                const jam::MarkdownWriter formatter { style->getLineWrap(), style->getReflowWidths(), {},
                                                      lineWrap > 0 ? std::optional<int> { lineWrap } : std::nullopt };
                Processor processor { targetFile.loadFileAsString(), targetFile, style->getReflowWidths() };
                const auto [formatResult, formattedFiles] { processor.format (formatter) };
                status = formatResult;
                writtenFiles.addArray (formattedFiles, 0, -1);
            }
        }
        else if (sourceRoot.isNotEmpty() and targetRoot.isNotEmpty())
        {
            const jam::File sourceDirectory { sourceRoot };
            const jam::File targetDirectory { targetRoot };
            const auto resolvedStyle { getStyleFile (styleFile, targetDirectory.getChildFile (files::castDirectory.toString())) };
            const auto style { Model::load (resolvedStyle) };
            status = Validator::isFormat (*style);

            if (status.wasOk() and not shouldExit())
            {
                const jam::MarkdownWriter formatter { style->getLineWrap(), style->getReflowWidths(), {},
                                                      lineWrap > 0 ? std::optional<int> { lineWrap } : std::nullopt };
                status = Sync::run (sourceDirectory, targetDirectory, formatter);
            }
        }
        else
        {
            status = jam::Result::fail (text::Diagnostics::failGenerateArguments);
        }
    }

    if (status.wasOk())
    {
        jam::JsonWriter::appendObject (jsonResult, [&writtenFiles] (jam::String& object)
        {
            jam::JsonWriter::appendKey (object, Id::writtenFiles);
            jam::JsonWriter::appendArray (object, [&writtenFiles] (jam::String& array)
            {
                for (const auto& path : writtenFiles)
                {
                    jam::JsonWriter::appendSeparator (array);
                    jam::JsonWriter::appendString (array, path);
                }
            });
        });
    }

    return jam::ThreadPoolJobs<GenerateJob>::setFinished (*this, owner);
}

ToolServer::ToolServer()
{
    server.addTool (Id::tables,
                    [this] (const jam::Identifier&, const jam::String& requestId, const jam::JsonDocument& document, const jam::Document::Element& arguments)
                    {
                        runTablesTool (requestId, document, arguments);
                    });

    server.addTool (Id::generate,
                    [this] (const jam::Identifier&, const jam::String& requestId, const jam::JsonDocument& document, const jam::Document::Element& arguments)
                    {
                        runGenerateTool (requestId, document, arguments);
                    });

    server.addTool (Id::build,
                    [this] (const jam::Identifier&, const jam::String& requestId, const jam::JsonDocument& document, const jam::Document::Element& arguments)
                    {
                        runBuildTool (requestId, document, arguments);
                    });

    server.onCancelled = [this] (const jam::String& requestId)
    {
        if (buildRuns.contains (requestId))
            buildRuns.erase (requestId);

        for (int index { tableJobs.size() - 1 }; index >= 0; --index)
        {
            auto& job { tableJobs.at (static_cast<size_t> (index)) };

            if (job->getJobName().compare (requestId) == 0 and pool.removeJob (job.get(), true, jam::ThreadPoolJobs<TableJob>::noWait))
                tableJobs.remove (index);
        }

        for (int index { generateJobs.size() - 1 }; index >= 0; --index)
        {
            auto& job { generateJobs.at (static_cast<size_t> (index)) };

            if (job->getJobName().compare (requestId) == 0 and pool.removeJob (job.get(), true, jam::ThreadPoolJobs<GenerateJob>::noWait))
                generateJobs.remove (index);
        }

        triggerAsyncUpdate();
    };

    server.onInputClosed = [this]
    {
        buildRuns.clear();
        quit();
    };

    model.getProperties().addListener (this);
}

ToolServer::~ToolServer()
{
    pool.removeAllJobs (true, jobStopTimeoutMs);
    cancelPendingUpdate();
    model.getProperties().removeListener (this);
}

const jam::String ToolServer::getApplicationName()
{
    return jam::String { ProjectInfo::projectName };
}

const jam::String ToolServer::getApplicationVersion()
{
    return jam::String { ProjectInfo::versionString };
}

void ToolServer::initialise (const jam::String&)
{
    jam::File::getTempDirectory().setAsCurrentWorkingDirectory();
    Toolchain::setHeadless();
    server.start();
}

void ToolServer::shutdown()
{
    buildRuns.clear();
    closedBuildRuns.clear();
    pool.removeAllJobs (true, jobStopTimeoutMs);
    cancelPendingUpdate();
}

jam::ThreadPool::Options ToolServer::getPoolOptions()
{
    static constexpr int threadCount { 1 };
    return jam::ThreadPool::Options {}.withNumberOfThreads (threadCount);
}

jam::String ToolServer::getStringArgument (const jam::JsonDocument& document, const jam::Document::Element& arguments, const jam::Identifier& key)
{
    const auto keyView { key.toStringView() };

    if (document.contains (arguments, keyView))
        return jam::String { document.getString (arguments, document.get (arguments, keyView)) };

    return {};
}

jam::Strings ToolServer::getStringsArgument (const jam::JsonDocument& document, const jam::Document::Element& arguments, const jam::Identifier& key)
{
    jam::Strings values;
    const auto keyView { key.toStringView() };

    if (const auto* array { document.getChildByToken (arguments, keyView) }; array != nullptr and jam::JsonDocument::isArray (*array))
    {
        for (int index { 0 }; index < document.getNumItems (*array); ++index)
        {
            const auto [itemOwner, itemToken] { document.getItem (*array, index) };
            values.add (jam::String { document.getString (*itemOwner, *itemToken) });
        }
    }

    return values;
}

int ToolServer::getIntArgument (const jam::JsonDocument& document, const jam::Document::Element& arguments, const jam::Identifier& key)
{
    const auto keyView { key.toStringView() };

    if (document.contains (arguments, keyView))
        return static_cast<int> (document.getNumber (arguments, document.get (arguments, keyView)));

    return 0;
}

bool ToolServer::getBoolArgument (const jam::JsonDocument& document, const jam::Document::Element& arguments, const jam::Identifier& key)
{
    const auto keyView { key.toStringView() };

    if (document.contains (arguments, keyView))
        return document.getBoolean (arguments, document.get (arguments, keyView));

    return false;
}

jam::File ToolServer::getStyleFile (const jam::String& stylePath, const jam::File& directory)
{
    return stylePath.isNotEmpty() ? jam::File { stylePath } : Processor::getNearestStyleFile (directory);
}

jam::Result ToolServer::validateAbsolutePath (const jam::String& path)
{
    return jam::File::isAbsolutePath (path) ? jam::Result::ok()
                                            : jam::Result::fail (jam::String { text::Diagnostics::failAbsolutePath } + Id::diagnosticSeparator + path);
}

bool ToolServer::isValidToolchainArgument (const jam::String& toolchainArgument)
{
    if (toolchainArgument.isEmpty())
        return true;

    if (toolchainArgument.startsWith (jam::String::charToString (Chars::dash)))
        return false;

    static const jam::Strings reservedFlags {
        jam::String { Id::format.toStringView() },
        jam::String { Id::noFormat.toStringView() },
        jam::String { Id::generate.toStringView() },
        jam::String { Id::mcp.toStringView() },
        jam::String { Id::tables.toStringView() },
        jam::String { Id::lineWrap.toStringView() },
        jam::String { Id::version.toStringView() },
        jam::String { Id::help.toStringView() },
        jam::String { Id::sync.toStringView() },
        jam::String { Id::pack.toStringView() },
        jam::String { Id::binary.toStringView() },
        jam::String { Id::icon.toStringView() }
    };

    return not reservedFlags.contains (toolchainArgument, false);
}

void ToolServer::appendCapped (jam::MemoryBlock& target, std::string_view text)
{
    const auto cap { static_cast<size_t> (jam::Subprocess::byteCap) };

    if (target.getSize() <= cap)
    {
        const auto remaining { cap - target.getSize() };

        if (text.size() <= remaining)
        {
            target.append (text.data(), text.size());
        }
        else
        {
            const std::string_view notice { jam::Subprocess::truncationNotice };
            target.append (text.data(), remaining);
            target.append (notice.data(), notice.size());
        }
    }
}

void ToolServer::runTablesTool (const jam::String& requestId, const jam::JsonDocument& document, const jam::Document::Element& arguments)
{
    tableJobs.add (std::make_unique<TableJob> (requestId, document, arguments, static_cast<jam::AsyncUpdater&> (*this)));
    triggerAsyncUpdate();
}

void ToolServer::runGenerateTool (const jam::String& requestId, const jam::JsonDocument& document, const jam::Document::Element& arguments)
{
    generateJobs.add (std::make_unique<GenerateJob> (requestId, document, arguments, static_cast<jam::AsyncUpdater&> (*this)));
    triggerAsyncUpdate();
}

void ToolServer::runBuildTool (const jam::String& requestId, const jam::JsonDocument& document, const jam::Document::Element& arguments)
{
    const auto manifestPath { getStringArgument (document, arguments, Id::manifest) };
    const auto toolchainArgument { getStringArgument (document, arguments, Id::toolchain) };
    const auto skipFormat { getBoolArgument (document, arguments, Id::skipFormat) };

    if (const auto pathResult { validateAbsolutePath (manifestPath) }; pathResult.wasOk())
    {
        if (not isValidToolchainArgument (toolchainArgument))
        {
            server.sendToolError (requestId, toolchainArgument + Id::diagnosticSeparator + text::Diagnostics::failToolchainArgument);
        }
        else if (not (skipFormat and toolchainArgument.isNotEmpty()))
        {
            const jam::File manifestFile { jam::File { manifestPath }.getLinkedTarget() };

            if (manifestFile.existsAsFile())
            {
                jam::Strings childArguments { jam::File::getCurrentExecutableFile().getFullPathName(),
                                              manifestFile.getFullPathName() };

                if (skipFormat)
                    childArguments.add (jam::String { Id::doubleDash.toStringView() } + Id::noFormat.toStringView());

                if (toolchainArgument.isNotEmpty())
                    childArguments.add (jam::String { Id::doubleDash.toStringView() } + toolchainArgument);

                auto run { std::make_unique<BuildRun> (model, requestId) };

                if (run->client.open (childArguments, manifestFile.getParentDirectory(), jam::StdioClient::wantStdOut | jam::StdioClient::wantStdErr, nullptr, bufferSize, maximumPeriodMilliseconds))
                    buildRuns.emplace (requestId, std::move (run));
                else
                    server.sendToolError (requestId, text::Diagnostics::failLaunch);
            }
            else
            {
                server.sendToolError (requestId, jam::String { text::Diagnostics::failNotFound } + Id::diagnosticSeparator + manifestFile.getFileName());
            }
        }
        else
        {
            server.sendToolError (requestId, text::Diagnostics::failSkipFormatToolchain);
        }
    }
    else
    {
        server.sendToolError (requestId, pathResult.getErrorMessage());
    }
}

void ToolServer::consumeBuildLine (BuildRun& run, std::string_view lineText)
{
    static const auto newlineText { jam::String::charToString (Chars::newline) };

    if (not lineText.empty())
    {
        appendCapped (run.tailCapture, lineText);
        appendCapped (run.tailCapture, newlineText);
    }

    if (lineText.size() >= jam::ConsoleDocument::promptPrefix.size()
        and lineText.compare (0, jam::ConsoleDocument::promptPrefix.size(), jam::ConsoleDocument::promptPrefix) == 0)
    {
        run.activeStep = jam::String { lineText };
        run.hasEmittedStep = false;
    }

    if (const auto progress { jam::ConsoleDocument::getProgress (lineText) }; progress.has_value())
        server.sendProgress (jam::PropertyConvert::toString (run.row.getProperty (Id::id)),
                             static_cast<double> (*progress),
                             1.0,
                             lineText);

    const auto [warnings, errors] { jam::ConsoleDocument::getDiagnosticCounts (lineText) };

    if (warnings > 0 or errors > 0)
    {
        run.numWarnings += warnings;
        run.numErrors += errors;

        if (run.activeStep.isNotEmpty() and not run.hasEmittedStep)
        {
            appendCapped (run.diagnosticCapture, run.activeStep);
            appendCapped (run.diagnosticCapture, newlineText);
            run.hasEmittedStep = true;
        }

        appendCapped (run.diagnosticCapture, lineText);
        appendCapped (run.diagnosticCapture, newlineText);
    }
}

void ToolServer::appendBuildOutput (BuildRun& run)
{
    run.client.applyPendingData ([this, &run] (const char* data, int size)
    {
        if (size > 0)
        {
            std::string_view remaining { data, static_cast<size_t> (size) };

            while (not remaining.empty())
            {
                const auto newlinePosition { remaining.find (Chars::newline) };

                if (newlinePosition == std::string_view::npos)
                {
                    run.pendingLine += remaining;
                    remaining = {};
                }
                else
                {
                    auto segment { remaining.substr (0, newlinePosition) };

                    if (not segment.empty() and segment.back() == Chars::carriageReturn)
                        segment.remove_suffix (1);

                    if (run.pendingLine.isNotEmpty())
                    {
                        run.pendingLine += segment;
                        consumeBuildLine (run, run.pendingLine);
                        run.pendingLine.clear();
                    }
                    else
                    {
                        consumeBuildLine (run, segment);
                    }

                    remaining.remove_prefix (newlinePosition + 1);
                }
            }
        }

        return size;
    });
}

void ToolServer::sendBuildReply (const jam::String& requestId, const BuildRun& run, int code)
{
    const auto numWarnings { run.numWarnings };
    const auto numErrors { run.numErrors };

    if (code == 0 and numWarnings == 0 and numErrors == 0)
    {
        server.sendResponse (requestId, [code, numWarnings, numErrors] (jam::ModelContextServer::Content& content)
        {
            content.setMember (Id::exitCode, code);
            content.setMember (Id::warningCount, static_cast<int> (numWarnings));
            content.setMember (Id::errorCount, static_cast<int> (numErrors));
        });
    }
    else
    {
        const std::string_view diagnosticView { run.diagnosticCapture.getSize() > 0
                                                    ? run.diagnosticCapture.getView()
                                                    : run.tailCapture.getView() };

        server.sendResponse (requestId, [code, numWarnings, numErrors, diagnosticView] (jam::ModelContextServer::Content& content)
        {
            content.setMember (Id::exitCode, code);
            content.setMember (Id::warningCount, static_cast<int> (numWarnings));
            content.setMember (Id::errorCount, static_cast<int> (numErrors));
            content.setText (Id::diagnostics, [diagnosticView] (const auto& appendText) { appendText (diagnosticView); });
        });
    }
}

void ToolServer::propertyChanged (jam::Properties& tree, const jam::Identifier& property)
{
    if (tree.hasType (jam::Identifier::toType (Id::build)))
    {
        const jam::String requestId { jam::PropertyConvert::toString (tree.getProperty (Id::id)) };

        if (buildRuns.contains (requestId))
        {
            auto& run { *buildRuns.at (requestId) };

            if (property == Id::numMessages)
            {
                appendBuildOutput (run);
            }
            else if (property == Id::isOpen and jam::PropertyConvert::toInt (tree.getProperty (property)) == 0)
            {
                appendBuildOutput (run);

                if (run.pendingLine.isNotEmpty())
                {
                    consumeBuildLine (run, run.pendingLine);
                    run.pendingLine.clear();
                }

                sendBuildReply (requestId, run, jam::PropertyConvert::toInt (tree.getProperty (Id::exitCode)));
                closedBuildRuns.add (std::move (buildRuns.at (requestId)));
                buildRuns.erase (requestId);
                triggerAsyncUpdate();
            }
        }
    }
}

void ToolServer::handleAsyncUpdate()
{
    closedBuildRuns.clear();

    while (not tableJobs.isEmpty() and tableJobs.at (0)->isFinished.load (std::memory_order_acquire))
    {
        auto& job { *tableJobs.at (0) };

        if (not job.shouldExit())
        {
            if (job.status.wasOk())
                server.sendResponse (job.getJobName(), job.jsonResult);
            else
                server.sendToolError (job.getJobName(), job.status.getErrorMessage());
        }

        pool.removeJob (&job, false, jam::ThreadPoolJobs<TableJob>::waitForJob);
        tableJobs.remove (0);
    }

    while (not generateJobs.isEmpty() and generateJobs.at (0)->isFinished.load (std::memory_order_acquire))
    {
        auto& job { *generateJobs.at (0) };

        if (not job.shouldExit())
        {
            if (job.status.wasOk())
                server.sendResponse (job.getJobName(), job.jsonResult);
            else
                server.sendToolError (job.getJobName(), job.status.getErrorMessage());
        }

        pool.removeJob (&job, false, jam::ThreadPoolJobs<GenerateJob>::waitForJob);
        generateJobs.remove (0);
    }

    if (not tableJobs.isEmpty() and not pool.contains (tableJobs.at (0).get()) and not tableJobs.at (0)->isFinished.load (std::memory_order_acquire))
        pool.addJob (tableJobs.at (0).get(), false);
    else if (tableJobs.isEmpty() and not generateJobs.isEmpty() and not pool.contains (generateJobs.at (0).get()) and not generateJobs.at (0)->isFinished.load (std::memory_order_acquire))
        pool.addJob (generateJobs.at (0).get(), false);
}

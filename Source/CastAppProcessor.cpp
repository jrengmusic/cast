#include "CastAppProcessor.h"
#include "CastView.h"

static constexpr std::string_view consoleLineBreak { Chars::carriageReturnNewline };

jam::String CastAppProcessor::getDisplayPath (const jam::File& directory)
{
    const jam::String fullPath { directory.getFullPathName() };
    const jam::String homePath { jam::File::getUserHomeDirectory().getFullPathName() };

    if (fullPath.startsWith (homePath))
        return jam::String { text::Tokens::homePrefix } + std::string_view { fullPath }.substr (homePath.size());

    return fullPath;
}

CastAppProcessor::CastAppProcessor (const jam::File& documentFileToUse,
                                    bool shouldSkipFormatToUse,
                                    const jam::String& outputDirectoryToUse,
                                    const jam::String& toolchainArgumentToUse,
                                    int lineWrapToUse)
    : documentFile (documentFileToUse)
    , shouldSkipFormat (shouldSkipFormatToUse)
    , outputDirectory (outputDirectoryToUse)
    , toolchainArgument (toolchainArgumentToUse)
    , lineWrap (lineWrapToUse)
{
    registerCommands();
}

CastAppProcessor::~CastAppProcessor()
{
    releaseResources();
}

void CastAppProcessor::prepare()
{
    jam::TerminalAppProcessor::prepare();
    model->loadFromPath();
    model->getProperties().addListener (this);

    const jam::String initialName { jam::String { text::Diagnostics::directoryMark }
                                    + static_cast<char> (Chars::space)
                                    + jam::File::getCurrentWorkingDirectory().getFileName() };

    model->setValue (castTag, Id::projectName, initialName);
    setHeaderAndFooter();
    console.onOutput = [this] (std::string_view lineText)
    {
        if (const auto progress { jam::ConsoleDocument::getProgress (lineText) }; progress.has_value())
            model->setValue (castTag, Id::progress, *progress);
    };
    console.prepare();
}

void CastAppProcessor::releaseResources()
{
    isCancelled.store (true, std::memory_order_release);
    pool.removeAllJobs (true, jobStopTimeoutMs);
    cancelPendingUpdate();
    model->getProperties().removeListener (this);
    console.releaseResources();
    jam::TerminalAppProcessor::releaseResources();
}

jam::Model& CastAppProcessor::getModel() noexcept
{
    return *model;
}

std::unique_ptr<jam::Component> CastAppProcessor::createView()
{
    return std::make_unique<CastView> (*this);
}

jam::TerminalProcessor::Getters& CastAppProcessor::getConsoleGetters() noexcept
{
    return console.userInterfaceGetters;
}

jam::Registry::Events& CastAppProcessor::getConsoleEvents() noexcept
{
    return console.chainEvents;
}

void CastAppProcessor::reloadConfig()
{
    model->loadFromPath();
}

bool CastAppProcessor::isCommandActive (jam::CommandID commandId) const
{
    const auto isRunning { model->getParameters().load<int> (castTag, Id::isRunning) != 0 };

    if (commandId == map::CommandId::rerun)
        return not isRunning;

    return commands.contains (commandId);
}

void CastAppProcessor::perform (jam::CommandID commandId)
{
    if (commands.contains (commandId))
        commands.get (commandId);
}

void CastAppProcessor::systemRequestedQuit()
{
    if (model->getParameters().load<int> (castTag, Id::isRunning) != 0)
        console.close();

    const auto exitCode { model->getParameters().load<int> (castTag, Id::exitCode) };

    if (auto* app { jam::ApplicationBase::getInstance() }; app != nullptr)
        app->setApplicationReturnValue (exitCode);

    jam::TerminalAppProcessor::systemRequestedQuit();
}

void CastAppProcessor::registerCommands()
{
    commands.add (map::CommandId::quit, [this] (const jam::CommandID&) { systemRequestedQuit(); });
    commands.add (map::CommandId::cancel, [this] (const jam::CommandID&)
    {
        if (model->getParameters().load<int> (castTag, Id::isRunning) != 0)
            cancelRun();
        else
            systemRequestedQuit();
    });
    commands.add (map::CommandId::rerun, [this] (const jam::CommandID&)
    {
        if (model->getParameters().load<int> (castTag, Id::isRunning) == 0)
            startRun();
    });
}

void CastAppProcessor::startRun()
{
    isCancelled.store (true, std::memory_order_release);
    pool.removeAllJobs (true, jobStopTimeoutMs);
    isCancelled.store (false, std::memory_order_release);
    isPrepared.store (false, std::memory_order_release);

    console.clearHistory();
    activeCommandLine = jam::ConsoleView::noCommandLine;
    pendingPrograms.clear();
    pendingFlags.clear();
    pendingDirectories.clear();
    runStartLine = console.getEndLine();

    model->setValue (castTag, Id::exitCode, 0);
    model->setValue (castTag, Id::warningCount, 0);
    model->setValue (castTag, Id::errorCount, 0);
    model->setValue (castTag, Id::progress, noProgress);
    model->setValue (castTag, Id::isRunning, 1);
    setHeaderAndFooter();

    pool.addJob ([this] { prepareManifest(); });
}

void CastAppProcessor::prepareManifest()
{
    const auto style { Model::load (Processor::getNearestStyleFile (documentFile.getParentDirectory())) };
    auto result { Validator::isFormat (*style) };
    jam::String projectName;

    if (result.wasOk())
    {
        const jam::MarkdownWriter formatter { style->getLineWrap(), style->getReflowWidths(), {},
                                              lineWrap > 0 ? std::optional<int> { lineWrap } : std::nullopt };
        Processor processor { documentFile.loadFileAsString(), documentFile, style->getReflowWidths() };

        projectName = processor.getProjectName();
        if (not shouldSkipFormat)
        {
            const auto [formatResult, formattedFiles] { processor.format (formatter) };
            result = formatResult;
        }

        if (result.wasOk())
        {
            const auto [outputResult, generatedFiles] { processor.generateOutputs (outputDirectory) };
            result = outputResult;
        }

        if (result.wasOk())
        {
            result = processor.applyToolchainRows (toolchainArgument, [this] (const jam::String& command, const jam::String& flag, const jam::File& workingDirectory)
            {
                pendingPrograms.add (command);
                pendingFlags.add (flag);
                pendingDirectories.add (workingDirectory.getFullPathName());
                return jam::Result::ok();
            });
        }
    }

    if (not isCancelled.load (std::memory_order_acquire))
    {
        preparedProjectName = projectName;
        preparedResult = result;
        isPrepared.store (true, std::memory_order_release);
        triggerAsyncUpdate();
    }
}

void CastAppProcessor::startToolchain()
{
    const jam::String headerTitle { jam::String { text::Diagnostics::directoryMark }
                                    + static_cast<char> (Chars::space)
                                    + preparedProjectName };

    model->setValue (castTag, Id::projectName, headerTitle);

    if (not preparedResult.wasOk())
    {
        const jam::String failLine { jam::String { text::Diagnostics::consoleFailurePrefix }
                                     + static_cast<char> (Chars::space)
                                     + preparedResult.getErrorMessage()
                                     + consoleLineBreak };
        console.addOutput (failLine);
        model->setValue (castTag, Id::exitCode, 1);
        model->setValue (castTag, Id::errorCount, 1);
        model->setValue (castTag, Id::isRunning, 0);
        setHeaderAndFooter();
    }
    else
    {
        setHeaderAndFooter();
        Toolchain::setDepth (1);
        runNextRow();
    }
}

void CastAppProcessor::runNextRow()
{
    if (pendingPrograms.isEmpty())
    {
        finishRun();
    }
    else
    {
        const auto program { pendingPrograms.at (0) };
        const auto flag { pendingFlags.at (0) };
        const auto workingDirectory { pendingDirectories.at (0) };
        const auto displayLine { flag.isNotEmpty() ? program + static_cast<char> (Chars::space) + flag : program };
        const auto echoLine { Toolchain::getEchoLine (0, displayLine) + consoleLineBreak };

        pendingPrograms.remove (0);
        pendingFlags.remove (0);
        pendingDirectories.remove (0);
        model->setValue (castTag, Id::progress, noProgress);
        activeCommandLine = console.addOutput (echoLine);
        console.setCommandStatus (activeCommandLine, static_cast<int> (jam::ConsoleView::CommandStatus::running));
        auto winsize { jam::TerminalWinsize::unpack (model->getParameters().load<int64_t> (consoleTag, Id::winsize)) };

        if (not winsize.isValid())
        {
            if (const int slotIndex { model->getParameters().findSlot (jam::Identifier::toType (Id::terminal), Id::winsize) }; slotIndex >= 0)
                winsize = jam::TerminalWinsize::unpack (model->getParameters().load<int64_t> (slotIndex));
        }

        if (winsize.isValid())
            Toolchain::setCols (winsize.cols);

        const auto flagText { Toolchain::getFlagText (Toolchain::getToolchainArguments (program, flag)) };
        console.run (program, flagText, workingDirectory);
    }
}

void CastAppProcessor::advanceToolchain()
{
    if (model->getParameters().load<int> (castTag, Id::isRunning) != 0)
    {
        const auto exitCode { console.close() };
        model->setValue (castTag, Id::exitCode, exitCode);

        if (activeCommandLine >= 0)
        {
            console.setCommandStatus (activeCommandLine, static_cast<int> (exitCode == 0 ? jam::ConsoleView::CommandStatus::succeeded
                                                                                         : jam::ConsoleView::CommandStatus::failed));
            activeCommandLine = jam::ConsoleView::noCommandLine;
        }

        if (exitCode != 0)
        {
            pendingPrograms.clear();
            pendingFlags.clear();
            pendingDirectories.clear();
        }

        runNextRow();
    }
}

void CastAppProcessor::finishRun()
{
    int32_t totalWarnings { 0 };
    int32_t totalErrors { 0 };

    console.applyLines (runStartLine, [&totalWarnings, &totalErrors] (std::string_view lineText)
    {
        const auto [warnings, errors] { jam::ConsoleDocument::getDiagnosticCounts (lineText) };
        totalWarnings += warnings;
        totalErrors += errors;
    });

    const auto exitCode { model->getParameters().load<int> (castTag, Id::exitCode) };

    model->setValue (castTag, Id::warningCount, totalWarnings);
    model->setValue (castTag, Id::errorCount, totalErrors);
    model->setValue (castTag, Id::progress, noProgress);
    model->setValue (castTag, Id::isRunning, 0);
    presentFinishResult (exitCode, totalWarnings, totalErrors);
}

void CastAppProcessor::presentFinishResult (int exitCode, int32_t totalWarnings, int32_t totalErrors)
{
    const auto shouldClose { model->getParameters().load<int> (castTag, Id::closeWhenFinished) != 0 };

    if (shouldClose and exitCode == 0 and totalWarnings == 0 and totalErrors == 0)
    {
        if (auto* app { jam::ApplicationBase::getInstance() }; app != nullptr)
            app->setApplicationReturnValue (0);

        jam::TerminalAppProcessor::systemRequestedQuit();
    }
    else
    {
        const jam::String finishText { exitCode == 0
                                           ? jam::String { text::Diagnostics::consoleDone }
                                           : jam::String::replacePlaceholder (text::Diagnostics::consoleFailed, Id::exitCode.toStringView(), jam::String { exitCode }) };
        const jam::String finishLine { jam::String { consoleLineBreak } + finishText };

        console.addOutput (finishLine);
        setHeaderAndFooter();
    }
}

void CastAppProcessor::cancelRun()
{
    isCancelled.store (true, std::memory_order_release);
    pool.removeAllJobs (true, jobStopTimeoutMs);
    isPrepared.store (false, std::memory_order_release);
    pendingPrograms.clear();
    pendingFlags.clear();
    pendingDirectories.clear();
    console.close();

    if (activeCommandLine >= 0)
    {
        console.setCommandStatus (activeCommandLine, static_cast<int> (jam::ConsoleView::CommandStatus::failed));
        activeCommandLine = jam::ConsoleView::noCommandLine;
    }

    const jam::String abortLine { jam::String { consoleLineBreak } + text::Diagnostics::consoleAborted };
    console.addOutput (abortLine);
    model->setValue (castTag, Id::exitCode, 1);
    model->setValue (castTag, Id::errorCount, 1);
    model->setValue (castTag, Id::progress, noProgress);
    model->setValue (castTag, Id::isRunning, 0);
    setHeaderAndFooter();
}

void CastAppProcessor::setHeaderAndFooter()
{
    const auto isRunning { model->getParameters().load<int> (castTag, Id::isRunning) != 0 };
    const auto exitCode { model->getParameters().load<int> (castTag, Id::exitCode) };
    const auto warnings { model->getParameters().load<int> (castTag, Id::warningCount) };
    const auto errors { model->getParameters().load<int> (castTag, Id::errorCount) };
    auto statusText { getDisplayPath (jam::File::getCurrentWorkingDirectory()) };

    if (not isRunning)
    {
        const auto space { jam::String::charToString (Chars::space) };
        const auto separator { space + text::Diagnostics::consoleStatusSeparator + space };

        if (exitCode != 0 or errors > 0)
            statusText += separator
                          + jam::String { errors } + space + text::Diagnostics::consoleErrorsSuffix + space
                          + jam::String { warnings } + space + text::Diagnostics::consoleWarningsSuffix;
        else if (warnings > 0)
            statusText += separator
                          + jam::String { warnings } + space + text::Diagnostics::consoleWarningsSuffix;
    }

    const jam::String footerText { isRunning ? text::Diagnostics::consoleFooterRunning
                                             : text::Diagnostics::consoleFooterIdle };

    model->setValue (castTag, Id::status, statusText);
    model->setValue (castTag, Id::footer, footerText);
}

void CastAppProcessor::handleAsyncUpdate()
{
    if (not hasStarted)
    {
        hasStarted = true;
        startRun();
    }
    else if (isPrepared.exchange (false, std::memory_order_acq_rel))
    {
        startToolchain();
    }
}

void CastAppProcessor::propertyChanged (jam::Properties& tree, const jam::Identifier& property)
{
    if (tree.hasType (consoleTag))
    {
        const jam::Identifier changedProperty { property };

        if (changedProperty == Id::numShellExits)
            advanceToolchain();
        else if (changedProperty == Id::winsize and not hasStarted)
        {
            if (jam::TerminalWinsize::unpack (jam::PropertyConvert::toInt64 (tree.getProperty (Id::winsize))).isValid())
                triggerAsyncUpdate();
        }
    }
}

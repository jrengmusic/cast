#include "CastAppProcessor.h"
#include "CastView.h"

static constexpr std::string_view consoleLineBreak { Chars::carriageReturnNewline };

juce::String CastAppProcessor::getDisplayPath (const juce::File& directory)
{
    static constexpr const char* homePrefix { "~" };
    const auto fullPath { directory.getFullPathName() };
    const auto homePath { juce::File::getSpecialLocation (juce::File::userHomeDirectory).getFullPathName() };

    if (fullPath.startsWith (homePath))
        return homePrefix + fullPath.substring (homePath.length());

    return fullPath;
}

CastAppProcessor::CastAppProcessor (const juce::File& documentFileToUse,
                                    bool shouldSkipFormatToUse,
                                    const juce::String& outputDirectoryToUse,
                                    const juce::String& toolchainArgumentToUse,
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
    model->state.addListener (this);

    const auto initialName { juce::String::fromUTF8 (text::Diagnostics::directoryMark)
                             + juce::String::charToString (Chars::space)
                             + juce::File::getCurrentWorkingDirectory().getFileName() };

    model->storeValue (castTag, Id::projectName, initialName.toRawUTF8(), static_cast<int> (initialName.getNumBytesAsUTF8()));
    setHeaderAndFooter();
    model->flush();
    console.onOutput = [this] (std::string_view lineText)
    {
        if (const auto progress { jam::ConsoleDocument::getProgress (lineText) }; progress.has_value())
        {
            model->storeValue (castTag, Id::progress, *progress);
            triggerAsyncUpdate();
        }
    };
    console.prepare();
}

void CastAppProcessor::releaseResources()
{
    isCancelled.store (true, std::memory_order_release);
    pool.removeAllJobs (true, jobStopTimeoutMs);
    cancelPendingUpdate();
    model->state.removeListener (this);
    console.releaseResources();
    jam::TerminalAppProcessor::releaseResources();
}

jam::Model& CastAppProcessor::getModel() noexcept
{
    return *model;
}

std::unique_ptr<juce::Component> CastAppProcessor::createView()
{
    return std::make_unique<CastView> (*this);
}

jam::Registry::Getters& CastAppProcessor::getConsoleGetters() noexcept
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

bool CastAppProcessor::isCommandActive (juce::CommandID commandId) const
{
    const auto isRunning { model->getParameter<jam::Parameter<int>> (castTag, Id::isRunning)->getValue() != 0 };

    if (commandId == map::CommandId::rerun)
        return not isRunning;

    return commands.contains (commandId);
}

void CastAppProcessor::perform (juce::CommandID commandId)
{
    if (commands.contains (commandId))
        commands.get (commandId);
}

void CastAppProcessor::systemRequestedQuit()
{
    if (model->getParameter<jam::Parameter<int>> (castTag, Id::isRunning)->getValue() != 0)
        console.close();

    const auto exitCode { model->getParameter<jam::Parameter<int>> (castTag, Id::exitCode)->getValue() };

    if (auto* app { juce::JUCEApplicationBase::getInstance() }; app != nullptr)
        app->setApplicationReturnValue (exitCode);

    jam::TerminalAppProcessor::systemRequestedQuit();
}

void CastAppProcessor::registerCommands()
{
    commands.add (map::CommandId::quit, [this] (const juce::CommandID&) { systemRequestedQuit(); });
    commands.add (map::CommandId::cancel, [this] (const juce::CommandID&)
    {
        if (model->getParameter<jam::Parameter<int>> (castTag, Id::isRunning)->getValue() != 0)
            cancelRun();
        else
            systemRequestedQuit();
    });
    commands.add (map::CommandId::rerun, [this] (const juce::CommandID&)
    {
        if (model->getParameter<jam::Parameter<int>> (castTag, Id::isRunning)->getValue() == 0)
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

    model->storeValue (castTag, Id::exitCode, 0);
    model->storeValue (castTag, Id::warningCount, 0);
    model->storeValue (castTag, Id::errorCount, 0);
    model->storeValue (castTag, Id::progress, noProgress);
    model->storeValue (castTag, Id::isRunning, 1);
    setHeaderAndFooter();
    model->flush();

    pool.addJob ([this] { prepareManifest(); });
}

void CastAppProcessor::prepareManifest()
{
    const auto style { Model::load (Processor::getNearestStyleFile (documentFile.getParentDirectory())) };
    auto result { Validator::isFormat (*style) };

    if (result.wasOk())
    {
        const auto reflowWidths { style->getReflowWidths() };
        const jam::MarkdownWriter formatter { lineWrap > 0 ? lineWrap : style->getLineWrap(), reflowWidths };
        Processor processor { documentFile.loadFileAsString(), documentFile, reflowWidths };

        preparedProjectName = processor.getProjectName();
        result = shouldSkipFormat ? juce::Result::ok() : processor.format (formatter);

        if (result.wasOk())
            result = processor.generateOutputs (outputDirectory);

        if (result.wasOk())
        {
            result = processor.applyToolchainRows (toolchainArgument, [this] (const juce::String& command, const juce::String& flag, const juce::File& workingDirectory)
            {
                pendingPrograms.add (command);
                pendingFlags.add (flag);
                pendingDirectories.add (workingDirectory.getFullPathName());
                return juce::Result::ok();
            });
        }
    }

    if (not isCancelled.load (std::memory_order_acquire))
    {
        preparedResult = result;
        isPrepared.store (true, std::memory_order_release);
        triggerAsyncUpdate();
    }
}

void CastAppProcessor::startToolchain()
{
    const auto headerTitle { juce::String::fromUTF8 (text::Diagnostics::directoryMark)
                             + juce::String::charToString (Chars::space)
                             + preparedProjectName };

    model->storeValue (castTag, Id::projectName, headerTitle.toRawUTF8(), static_cast<int> (headerTitle.getNumBytesAsUTF8()));

    if (not preparedResult.wasOk())
    {
        const std::string failLine { std::string { text::Diagnostics::consoleFailurePrefix }
                                     + static_cast<char> (Chars::space)
                                     + preparedResult.getErrorMessage().toStdString()
                                     + std::string { consoleLineBreak } };
        console.addOutput (failLine);
        model->storeValue (castTag, Id::exitCode, 1);
        model->storeValue (castTag, Id::errorCount, 1);
        model->storeValue (castTag, Id::isRunning, 0);
        setHeaderAndFooter();
        model->flush();
    }
    else
    {
        setHeaderAndFooter();
        model->flush();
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
        const auto program { pendingPrograms[0] };
        const auto flag { pendingFlags[0] };
        const auto workingDirectory { pendingDirectories[0] };
        const auto displayLine { flag.isNotEmpty() ? program + Chars::space + flag : program };
        const auto echoLine { Toolchain::getEchoLine (0, displayLine) + std::string { consoleLineBreak } };

        pendingPrograms.remove (0);
        pendingFlags.remove (0);
        pendingDirectories.remove (0);
        model->storeValue (castTag, Id::progress, noProgress);
        model->flush();
        activeCommandLine = console.addOutput (echoLine);
        console.setCommandStatus (activeCommandLine, static_cast<int> (jam::ConsoleView::CommandStatus::running));
        console.run (program, flag, workingDirectory);
    }
}

void CastAppProcessor::advanceToolchain()
{
    if (model->getParameter<jam::Parameter<int>> (castTag, Id::isRunning)->getValue() != 0)
    {
        const auto exitCode { console.close() };
        model->storeValue (castTag, Id::exitCode, exitCode);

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

    const auto exitCode { model->getParameter<jam::Parameter<int>> (castTag, Id::exitCode)->getValue() };

    model->storeValue (castTag, Id::warningCount, totalWarnings);
    model->storeValue (castTag, Id::errorCount, totalErrors);
    model->storeValue (castTag, Id::progress, noProgress);
    model->storeValue (castTag, Id::isRunning, 0);
    presentFinishResult (exitCode, totalWarnings, totalErrors);
}

void CastAppProcessor::presentFinishResult (int exitCode, int32_t totalWarnings, int32_t totalErrors)
{
    static constexpr const char* formatPlaceholder { "%s" };
    const auto shouldClose { model->getParameter<jam::Parameter<int>> (castTag, Id::closeWhenFinished)->getValue() != 0 };

    if (shouldClose and exitCode == 0 and totalWarnings == 0 and totalErrors == 0)
    {
        if (auto* app { juce::JUCEApplicationBase::getInstance() }; app != nullptr)
            app->setApplicationReturnValue (0);

        jam::TerminalAppProcessor::systemRequestedQuit();
    }
    else
    {
        const auto finishText { exitCode == 0
                                    ? juce::String::fromUTF8 (text::Diagnostics::consoleDone)
                                    : juce::String::fromUTF8 (text::Diagnostics::consoleFailed).replace (formatPlaceholder, juce::String { exitCode }) };
        const std::string finishLine { std::string { consoleLineBreak } + finishText.toStdString() + std::string { consoleLineBreak } };

        console.addOutput (finishLine);
        setHeaderAndFooter();
        model->flush();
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

    const std::string abortLine { std::string { consoleLineBreak } + std::string { text::Diagnostics::consoleAborted } + std::string { consoleLineBreak } };
    console.addOutput (abortLine);
    model->storeValue (castTag, Id::exitCode, 1);
    model->storeValue (castTag, Id::errorCount, 1);
    model->storeValue (castTag, Id::progress, noProgress);
    model->storeValue (castTag, Id::isRunning, 0);
    setHeaderAndFooter();
    model->flush();
}

void CastAppProcessor::setHeaderAndFooter()
{
    const auto isRunning { model->getParameter<jam::Parameter<int>> (castTag, Id::isRunning)->getValue() != 0 };
    const auto exitCode { model->getParameter<jam::Parameter<int>> (castTag, Id::exitCode)->getValue() };
    const auto warnings { model->getParameter<jam::Parameter<int>> (castTag, Id::warningCount)->getValue() };
    const auto errors { model->getParameter<jam::Parameter<int>> (castTag, Id::errorCount)->getValue() };
    auto statusText { getDisplayPath (juce::File::getCurrentWorkingDirectory()) };

    if (not isRunning)
    {
        const auto space { juce::String::charToString (Chars::space) };
        const auto separator { space + juce::String::fromUTF8 (text::Diagnostics::consoleStatusSeparator) + space };

        if (exitCode != 0 or errors > 0)
            statusText += separator
                          + juce::String { errors } + space + juce::String::fromUTF8 (text::Diagnostics::consoleErrorsSuffix) + space
                          + juce::String { warnings } + space + juce::String::fromUTF8 (text::Diagnostics::consoleWarningsSuffix);
        else if (warnings > 0)
            statusText += separator
                          + juce::String { warnings } + space + juce::String::fromUTF8 (text::Diagnostics::consoleWarningsSuffix);
    }

    const auto footerText { isRunning ? juce::String::fromUTF8 (text::Diagnostics::consoleFooterRunning)
                                      : juce::String::fromUTF8 (text::Diagnostics::consoleFooterIdle) };

    model->storeValue (castTag, Id::status, statusText.toRawUTF8(), static_cast<int> (statusText.getNumBytesAsUTF8()));
    model->storeValue (castTag, Id::footer, footerText.toRawUTF8(), static_cast<int> (footerText.getNumBytesAsUTF8()));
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
    else
    {
        model->flush();
    }
}

void CastAppProcessor::valueTreePropertyChanged (juce::ValueTree& tree, const juce::Identifier& property)
{
    if (tree.hasType (consoleTag))
    {
        if (property == Id::numShellExits)
            advanceToolchain();
        else if (property == Id::winsize and not hasStarted)
        {
            if (jam::TerminalWinsize::unpack (static_cast<juce::int64> (tree.getProperty (Id::winsize))).isValid())
                triggerAsyncUpdate();
        }
    }
}

#include "CastApplication.h"

static constexpr const char* castHeadlessVariable { "CAST_HEADLESS" };
static constexpr const char* castHeadlessValue { "1" };

static CastApplication::LaunchOptions& getPendingLaunchOptions() noexcept
{
    static CastApplication::LaunchOptions pendingOptions;
    return pendingOptions;
}

static juce::JUCEApplicationBase* createCastApplicationInstance()
{
    return new CastApplication (getPendingLaunchOptions());
}

CastApplication::CastApplication (LaunchOptions optionsToUse)
    : jam::TerminalApp (BinaryData::fetcher)
    , options (std::move (optionsToUse))
{
}

bool CastApplication::isHeadlessEnvironment() noexcept
{
    return std::getenv (castHeadlessVariable) != nullptr;
}

bool CastApplication::isInteractiveInput() noexcept
{
    return isTerminalInput() and not isHeadlessEnvironment();
}

int CastApplication::run (int argc, char* argv[], LaunchOptions launchOptions)
{
    getPendingLaunchOptions() = std::move (launchOptions);
    juce::JUCEApplicationBase::createInstance = &createCastApplicationInstance;
    return juce::JUCEApplicationBase::main (argc, const_cast<const char**> (argv));
}

const juce::String CastApplication::getApplicationName()
{
    return ProjectInfo::projectName;
}

const juce::String CastApplication::getApplicationVersion()
{
    return ProjectInfo::versionString;
}

bool CastApplication::shouldRunWindow (const juce::StringArray&) const
{
    return isTerminalInput() and isTerminalOutput();
}

void CastApplication::prepareEnvironment()
{
    static constexpr int shouldOverwrite { 1 };
#if JUCE_WINDOWS
    _putenv_s (castHeadlessVariable, castHeadlessValue);
#else
    setenv (castHeadlessVariable, castHeadlessValue, shouldOverwrite);
#endif
}

std::unique_ptr<jam::TerminalAppProcessor> CastApplication::createProcessor()
{
    return std::make_unique<CastAppProcessor> (options.documentFile,
                                               options.shouldSkipFormat,
                                               options.outputDirectory,
                                               options.toolchainArgument,
                                               options.lineWrap);
}

int CastApplication::runCommandLine (const juce::StringArray&)
{
    return 0;
}

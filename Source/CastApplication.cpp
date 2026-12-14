#include "CastApplication.h"
#include "Toolchain.h"

static constexpr const char* castHeadlessVariable { "CAST_HEADLESS" };

static CastApplication::LaunchOptions& getPendingLaunchOptions() noexcept
{
    static CastApplication::LaunchOptions pendingOptions;
    return pendingOptions;
}

static std::unique_ptr<jam::ApplicationBase> createCastApplicationInstance()
{
    return std::make_unique<CastApplication> (getPendingLaunchOptions());
}

CastApplication::CastApplication (LaunchOptions optionsToUse)
    : jam::TerminalApp { BinaryData::fetcher }
    , options { std::move (optionsToUse) }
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
    jam::ApplicationBase::createInstance = &createCastApplicationInstance;
    return jam::ApplicationBase::main (argc, const_cast<const char**> (argv));
}

const jam::String CastApplication::getApplicationName()
{
    return jam::String { ProjectInfo::projectName };
}

const jam::String CastApplication::getApplicationVersion()
{
    return jam::String { ProjectInfo::versionString };
}

bool CastApplication::shouldRunWindow (const jam::Strings&) const
{
    return isTerminalInput() and isTerminalOutput();
}

void CastApplication::prepareEnvironment()
{
    Toolchain::setHeadless();
}
std::unique_ptr<jam::TerminalAppProcessor> CastApplication::createProcessor()
{
    return std::make_unique<CastAppProcessor> (options.documentFile,
                                               options.shouldSkipFormat,
                                               options.outputDirectory,
                                               options.toolchainArgument,
                                               options.lineWrap);
}

int CastApplication::runCommandLine (const jam::Strings&)
{
    return 0;
}

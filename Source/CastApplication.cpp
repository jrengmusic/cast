#include "CastApplication.h"
#include "Toolchain.h"

CastApplication::CastApplication (const jam::File& documentFileToUse, bool shouldSkipFormatToUse, const jam::String& outputDirectoryToUse, const jam::String& toolchainArgumentToUse, int lineWrapToUse)
    : jam::TerminalApp { BinaryData::fetcher }
    , documentFile (documentFileToUse)
    , shouldSkipFormat (shouldSkipFormatToUse)
    , outputDirectory (outputDirectoryToUse)
    , toolchainArgument (toolchainArgumentToUse)
    , lineWrap (lineWrapToUse)
{
}

bool CastApplication::isHeadlessEnvironment() noexcept
{
    return jam::SystemStats::getEnvironmentVariable (text::Tokens::castHeadlessVariable, {}).isNotEmpty();
}

bool CastApplication::isInteractiveInput() noexcept
{
    return isTerminalInput() and not isHeadlessEnvironment();
}

int CastApplication::run (int argc, char* argv[], const jam::File& documentFile, bool shouldSkipFormat, const jam::String& outputDirectory, const jam::String& toolchainArgument, int lineWrap)
{
    auto application { std::make_unique<CastApplication> (documentFile, shouldSkipFormat, outputDirectory, toolchainArgument, lineWrap) };
    jam::ApplicationBase::createInstance = [&application]() -> std::unique_ptr<jam::ApplicationBase> { return std::move (application); };
    return jam::ApplicationBase::main (argc, argv);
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
    return isInteractiveInput() and isTerminalOutput();
}

void CastApplication::prepareEnvironment()
{
    Toolchain::setHeadless();
}

std::unique_ptr<jam::TerminalAppProcessor> CastApplication::createProcessor()
{
    return std::make_unique<CastAppProcessor> (documentFile,
                                               shouldSkipFormat,
                                               outputDirectory,
                                               toolchainArgument,
                                               lineWrap);
}

int CastApplication::runCommandLine (const jam::Strings&)
{
    EXPECT_FALSE;
    return EXIT_FAILURE;
}

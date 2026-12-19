#include "Harness.h"

static jam::File getTestDirectory (const jam::ArgumentList& arguments)
{
    static constexpr std::string_view testDirectoryFlag { "--test-dir" };

    if (arguments.containsOption (testDirectoryFlag))
        return arguments.getFileForOption (testDirectoryFlag);

    const auto executableTests { jam::File::getCurrentExecutableFile().getParentDirectory().getParentDirectory().getParentDirectory() };

    if (executableTests.getChildFile (Harness::caseFileName).existsAsFile())
        return executableTests;

    return jam::File::getCurrentWorkingDirectory();
}

int main (int argc, char* argv[])
{
#if JAM_DEBUG
    static constexpr std::string_view leakScopeName { "cast_test" };
    jam::debug::LeakDetector::Scope leakScope { leakScopeName };
#endif

    static constexpr std::string_view selfBuildFlag { "--self-build" };
    static constexpr std::string_view recordFlag { "--record" };
    static constexpr std::string_view debugBannerFlag { "--debug-banner" };
    const jam::ArgumentList arguments { argc, argv };
    const auto positionalArguments (arguments.getPositionalArguments());
    EXPECT (not positionalArguments.isEmpty());

    Harness harness { jam::ArgumentList::Argument { positionalArguments.at (0) }.resolveAsFile(), getTestDirectory (arguments), arguments.containsOption (recordFlag), arguments.containsOption (debugBannerFlag) };

    if (arguments.containsOption (selfBuildFlag))
        return harness.runSelfBuild (arguments.getFileForOption (selfBuildFlag));

    return harness.run();
}

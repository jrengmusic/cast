#include "Harness.h"

static jam::Strings getArguments (int argc, char* argv[])
{
    jam::Strings arguments;

    for (int index { 1 }; index < argc; ++index)
        arguments.add (argv[index]);

    return arguments;
}

static jam::File getTestDirectory (const jam::Strings& arguments)
{
    static constexpr std::string_view testDirectoryFlag { "--test-dir=" };

    for (int index { 0 }; index < arguments.size(); ++index)
    {
        const auto argument { arguments.at (index) };

        if (argument.startsWith (testDirectoryFlag))
            return jam::File { argument.substring (testDirectoryFlag.size()) };
    }

    const auto executableTests { jam::File::getCurrentExecutableFile().getParentDirectory().getParentDirectory().getParentDirectory() };

    if (executableTests.getChildFile ("cases.md").existsAsFile())
        return executableTests;

    return jam::File::getCurrentWorkingDirectory();
}

int main (int argc, char* argv[])
{
#if JAM_DEBUG
    static constexpr std::string_view leakScopeName { "cast_test" };
    jam::debug::LeakDetector::Scope leakScope { leakScopeName };
#endif

    const jam::Strings arguments (getArguments (argc, argv));
    EXPECT (not arguments.isEmpty());

    Harness harness { jam::File { arguments.at (0) }, getTestDirectory (arguments), arguments.contains ("--record") };
    return harness.run();
}

#include "Toolchain.h"

static constexpr const char* castDepthVariable { "CAST_DEPTH" };

juce::StringArray Toolchain::getToolchainArguments (const juce::String& command, const juce::String& flag)
{
    juce::StringArray arguments { command };
    arguments.addTokens (flag, true);
    arguments.removeEmptyStrings();

    for (auto& argument : arguments)
        argument = argument.removeCharacters (juce::String::charToString (Chars::doubleQuote));

    return arguments;
}

juce::Result Toolchain::runProcess (const juce::StringArray& arguments, const juce::File& workingDirectory, const juce::String& diagnosticLine, int depth)
{
    juce::WaitableEvent finished;
    int exitCode { -1 };
    const auto guide { getTreeGuide (depth) };
    bool atLineStart { true };

    jam::Subprocess subprocess;
    subprocess.launch (jam::Strings { arguments },
                       workingDirectory,
                       [&finished, &exitCode] (int processExitCode, const std::string&)
                       {
                           exitCode = processExitCode;
                           finished.signal();
                       },
                       [depth, &guide, &atLineStart] (std::string_view chunk, bool)
                       {
                           if (depth == 0)
                           {
                               fwrite (chunk.data(), sizeof (char), chunk.size(), stdout);
                           }
                           else
                           {
                               size_t cursor { 0 };

                               while (cursor < chunk.size())
                               {
                                   if (atLineStart)
                                   {
                                       fwrite (guide.data(), sizeof (char), guide.size(), stdout);
                                       atLineStart = false;
                                   }

                                   const auto newlinePos { chunk.find (static_cast<char> (Chars::newline), cursor) };
                                   const auto segmentEnd { newlinePos == std::string_view::npos ? chunk.size() : newlinePos + 1 };

                                   fwrite (chunk.data() + cursor, sizeof (char), segmentEnd - cursor, stdout);
                                   atLineStart = newlinePos != std::string_view::npos;
                                   cursor = segmentEnd;
                               }
                           }

                           fflush (stdout);
                       });

    finished.wait();

    if (exitCode != 0)
        return juce::Result::fail (
            diagnosticLine + Id::diagnosticSeparator + text::Diagnostics::failToolchain);

    return juce::Result::ok();
}

int Toolchain::getDepth() noexcept
{
    return juce::jmax (0, juce::SystemStats::getEnvironmentVariable (castDepthVariable, {}).getIntValue());
}

void Toolchain::setDepth (int depth)
{
    static constexpr int shouldOverwrite { 1 };
    const auto value { juce::String { juce::jmax (0, depth) } };
#if JUCE_WINDOWS
    _putenv_s (castDepthVariable, value.toRawUTF8());
#else
    setenv (castDepthVariable, value.toRawUTF8(), shouldOverwrite);
#endif
}

std::string Toolchain::getTreeGuide (int depth)
{
    const std::string unit { std::string { Chars::boxVertical } + static_cast<char> (Chars::space) };
    std::string result;

    for (int index { 0 }; index < depth; ++index)
        result += unit;

    return result;
}

std::string Toolchain::getEchoLine (int depth, const juce::String& commandLine)
{
    return getTreeGuide (depth)
           + std::string { text::Diagnostics::consolePromptPrefix }
           + commandLine.toStdString();
}

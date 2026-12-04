#include "Toolchain.h"

static constexpr const char* castDepthVariable { "CAST_DEPTH" };
static constexpr const char* castHeadlessVariable { "CAST_HEADLESS" };
static constexpr const char* castHeadlessValue { "1" };

static bool writeChunk (std::string_view chunk, int depth, const std::string& guide, bool atLineStart)
{
    if (depth == 0)
    {
        fwrite (chunk.data(), sizeof (char), chunk.size(), stdout);
    }
    else
    {
        static constexpr char delimiters[] { static_cast<char> (Chars::newline), static_cast<char> (Chars::carriageReturn), '\0' };
        size_t cursor { 0 };

        while (cursor < chunk.size())
        {
            const auto current { chunk.at (cursor) };

            if (atLineStart and current != static_cast<char> (Chars::newline) and current != static_cast<char> (Chars::carriageReturn))
            {
                fwrite (guide.data(), sizeof (char), guide.size(), stdout);
                atLineStart = false;
            }

            const auto delimiterPos { chunk.find_first_of (delimiters, cursor) };
            const auto segmentEnd { delimiterPos == std::string_view::npos ? chunk.size() : delimiterPos + 1 };

            fwrite (chunk.data() + cursor, sizeof (char), segmentEnd - cursor, stdout);
            atLineStart = delimiterPos != std::string_view::npos;
            cursor = segmentEnd;
        }
    }

    fflush (stdout);
    return atLineStart;
}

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
    static constexpr double ttyPollIntervalMs { 16.0 };
    static constexpr size_t ttyReadBufferBytes { 4096 };
    static constexpr int ttyWaitTimeoutMs { 16 };
    static constexpr int defaultCols { 120 };
    static constexpr int defaultRows { 40 };

    const auto program { arguments[0] };
    const auto flagString { arguments.joinIntoString (juce::String::charToString (Chars::space), 1) };
    const auto guide { getTreeGuide (depth) };
    bool atLineStart { true };
    int exitCode { -1 };
    juce::WaitableEvent ready;
    auto tty { jam::RunProcessor::createTTY() };

    tty->onBytesReady = [&ready] (int) { ready.signal(); };

    if (tty->open (nullptr, ttyPollIntervalMs, jam::Cell::Rectangle { jam::Cell { 0 }, jam::Cell { 0 }, jam::Cell { defaultCols }, jam::Cell { defaultRows } }, program, flagString, workingDirectory.getFullPathName()))
    {
        std::array<char, ttyReadBufferBytes> buffer {};

        for (auto numRead { tty->read (buffer.data(), static_cast<int> (buffer.size())) }; numRead >= 0; numRead = tty->read (buffer.data(), static_cast<int> (buffer.size())))
        {
            if (numRead > 0)
                atLineStart = writeChunk ({ buffer.data(), static_cast<size_t> (numRead) }, depth, guide, atLineStart);
            else
                ready.wait (ttyWaitTimeoutMs);
        }

        exitCode = tty->close();
    }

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

void Toolchain::setHeadless()
{
    static constexpr int shouldOverwrite { 1 };
#if JUCE_WINDOWS
    _putenv_s (castHeadlessVariable, castHeadlessValue);
#else
    setenv (castHeadlessVariable, castHeadlessValue, shouldOverwrite);
#endif
}

std::string Toolchain::getTreeGuide (int depth)
{
    const auto prefixWidth { std::string_view { jam::ConsoleDocument::promptPrefix }.size() };
    const auto spaceCount { prefixWidth > 1 ? prefixWidth - 1 : size_t { 0 } };
    const auto unit { std::string { Chars::boxVertical } + std::string (spaceCount, static_cast<char> (Chars::space)) };
    std::string result;

    for (int index { 0 }; index < depth; ++index)
        result += unit;

    return result;
}

std::string Toolchain::getEchoLine (int depth, const juce::String& commandLine)
{
    static constexpr std::string_view boldOn { "\x1b[1m" };
    static constexpr std::string_view boldOff { "\x1b[0m" };

    if (depth == 0)
        return std::string { jam::ConsoleDocument::promptPrefix } + commandLine.toStdString();

    return getTreeGuide (depth) + std::string { boldOn } + commandLine.toStdString() + std::string { boldOff };
}

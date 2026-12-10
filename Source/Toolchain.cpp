#include "Toolchain.h"

static constexpr const char* castDepthVariable { "CAST_DEPTH" };
static constexpr const char* castHeadlessVariable { "CAST_HEADLESS" };
static constexpr const char* castHeadlessValue { "1" };

static bool writeChunk (std::string_view chunk, int depth, std::string_view guide, bool atLineStart)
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

jam::Strings Toolchain::getToolchainArguments (std::string_view command, std::string_view flag)
{
    static constexpr char doubleQuoteChar { static_cast<char> (Chars::doubleQuote) };
    jam::Strings arguments;
    arguments.add (command);

    for (const auto& token : jam::Strings::fromTokens (flag, true))
        if (token.isNotEmpty())
            arguments.add (token.replace (std::string_view { std::addressof (doubleQuoteChar), 1 }, {}));

    return arguments;
}

juce::Result Toolchain::runProcess (const jam::Strings& arguments, const juce::File& workingDirectory, std::string_view diagnosticLine, int depth)
{
    static constexpr double ttyPollIntervalMs { 16.0 };
    static constexpr size_t ttyReadBufferBytes { 4096 };
    static constexpr int ttyWaitTimeoutMs { 16 };
    static constexpr int defaultCols { 120 };
    static constexpr int defaultRows { 40 };
    static constexpr char spaceChar { static_cast<char> (Chars::space) };

    const auto program { arguments.at (0) };
    const auto flagString { arguments.joinIntoString (std::string_view { std::addressof (spaceChar), 1 }, 1) };
    const auto guide { getTreeGuide (depth) };
    bool atLineStart { true };
    int exitCode { -1 };
    juce::WaitableEvent ready;
    auto tty { jam::RunProcessor::createTTY() };

    tty->onBytesReady = [&ready] (int) { ready.signal(); };

    if (tty->open (nullptr, ttyPollIntervalMs, jam::Cell::Rectangle { jam::Cell { 0 }, jam::Cell { 0 }, jam::Cell { defaultCols }, jam::Cell { defaultRows } }, program, flagString, jam::String { workingDirectory.getFullPathName() }))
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
        return juce::Result::fail ((jam::String { diagnosticLine } + Id::diagnosticSeparator + text::Diagnostics::failToolchain).toJuceString());

    return juce::Result::ok();
}

int Toolchain::getDepth() noexcept
{
    return jam::Math::max (0, juce::SystemStats::getEnvironmentVariable (castDepthVariable, {}).getIntValue());
}

void Toolchain::setDepth (int depth)
{
    static constexpr int shouldOverwrite { 1 };
    const jam::String value { jam::Math::max (0, depth) };
#if JUCE_WINDOWS
    _putenv_s (castDepthVariable, value.c_str());
#else
    setenv (castDepthVariable, value.c_str(), shouldOverwrite);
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

jam::String Toolchain::getTreeGuide (int depth)
{
    const auto prefixWidth { jam::ConsoleDocument::promptPrefix.size() };
    const auto spaceCount { prefixWidth > 1 ? prefixWidth - 1 : size_t { 0 } };
    jam::String unit { Chars::boxVertical };

    for (size_t index { 0 }; index < spaceCount; ++index)
        unit += static_cast<char> (Chars::space);

    jam::String result;

    for (int index { 0 }; index < depth; ++index)
        result += unit;

    return result;
}

jam::String Toolchain::getEchoLine (int depth, std::string_view commandLine)
{
    static constexpr std::string_view boldOn { "\x1b[1m" };
    static constexpr std::string_view boldOff { "\x1b[0m" };

    if (depth == 0)
        return jam::String { jam::ConsoleDocument::promptPrefix } + commandLine;

    return getTreeGuide (depth) + boldOn + commandLine + boldOff;
}

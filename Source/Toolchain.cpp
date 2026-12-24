#include "Toolchain.h"

static bool writeChunk (std::string_view chunk, std::string_view guide, bool isAtLineStart)
{
    static constexpr std::array<char, 2> delimiters { static_cast<char> (Chars::newline), static_cast<char> (Chars::carriageReturn) };
    size_t cursor { 0 };

    while (cursor < chunk.size())
    {
        const auto current { chunk.at (cursor) };

        if (isAtLineStart and current != static_cast<char> (Chars::newline) and current != static_cast<char> (Chars::carriageReturn))
            fwrite (guide.data(), sizeof (char), guide.size(), stdout);

        const auto delimiterPos { chunk.find_first_of (std::string_view { delimiters.data(), delimiters.size() }, cursor) };
        const auto segmentEnd { delimiterPos == std::string_view::npos ? chunk.size() : delimiterPos + 1 };
        const auto isCarriageReturn { delimiterPos != std::string_view::npos and chunk.at (delimiterPos) == static_cast<char> (Chars::carriageReturn) };
        const auto isLineEnd { isCarriageReturn and segmentEnd < chunk.size() and chunk.at (segmentEnd) == static_cast<char> (Chars::newline) };
        const auto writeEnd { isLineEnd ? delimiterPos : segmentEnd };

        fwrite (chunk.data() + cursor, sizeof (char), writeEnd - cursor, stdout);

        isAtLineStart = delimiterPos != std::string_view::npos;
        cursor = segmentEnd;
    }

    fflush (stdout);
    return isAtLineStart;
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

jam::String Toolchain::getFlagText (const jam::Strings& arguments)
{
    static constexpr char spaceChar { static_cast<char> (Chars::space) };
    jam::Strings flagArguments;

    for (int index { 1 }; index < arguments.size(); ++index)
    {
        const auto argument { arguments.at (index) };
        flagArguments.add (argument.isEmpty() or argument.containsChar (spaceChar) ? argument.quoted() : argument);
    }

    return flagArguments.joinIntoString (std::string_view { std::addressof (spaceChar), 1 });
}

jam::Result Toolchain::runProcess (const jam::Strings& arguments, const jam::File& workingDirectory, std::string_view diagnosticLine, int depth)
{
    static constexpr double ttyPollIntervalMs { 16.0 };
    static constexpr size_t ttyReadBufferBytes { 4096 };
    static constexpr int ttyWaitTimeoutMs { 16 };
    static constexpr int defaultRows { 40 };
    static constexpr int minChildCols { 20 };

    const auto program { arguments.at (0) };
    const auto flagString { getFlagText (arguments) };
    const auto guide { getTreeGuide (depth) };
    const auto guideCells { guide.isEmpty() ? 0 : static_cast<int> (jam::ConsoleDocument::promptPrefix.size()) };
    const auto childCols { jam::findMaximum (minChildCols, getCols() - guideCells) };

    jam::HashMap<jam::String, jam::String> environment;
    environment.set (jam::String { text::Tokens::castDepthVariable }, jam::String { depth + 1 });
    environment.set (jam::String { text::Tokens::castColsVariable }, jam::String { childCols });
    environment.set (jam::String { text::Tokens::castHeadlessVariable }, jam::String { text::Tokens::castHeadlessValue });

    bool isAtLineStart { true };
    int exitCode { -1 };
    jam::WaitableEvent ready;
    auto tty { jam::TerminalTTY::create (false) };

    tty->onBytesReady = [&ready] (int) { ready.signal(); };

    if (tty->open (nullptr, ttyPollIntervalMs, jam::Cell::Rectangle { jam::Cell { 0 }, jam::Cell { 0 }, jam::Cell { childCols }, jam::Cell { defaultRows } }, program, flagString, workingDirectory.getFullPathName(), environment))
    {
        std::array<char, ttyReadBufferBytes> buffer {};
        size_t numHeld { 0 };

        for (auto numRead { tty->read (buffer.data(), static_cast<int> (buffer.size())) }; numRead >= 0; numRead = tty->read (buffer.data() + numHeld, static_cast<int> (buffer.size() - numHeld)))
        {
            if (numRead > 0)
            {
                const std::string_view bytes { buffer.data(), numHeld + static_cast<size_t> (numRead) };
                numHeld = bytes.back() == static_cast<char> (Chars::carriageReturn) ? 1 : 0;
                isAtLineStart = writeChunk (bytes.substr (0, bytes.size() - numHeld), guide, isAtLineStart);

                if (numHeld > 0)
                    buffer.at (0) = static_cast<char> (Chars::carriageReturn);
            }
            else
            {
                ready.wait (ttyWaitTimeoutMs);
            }
        }

        if (numHeld > 0)
            writeChunk ({ buffer.data(), numHeld }, guide, isAtLineStart);

        exitCode = tty->close();
    }

    if (exitCode != 0)
        return jam::Result::fail (jam::String { diagnosticLine } + Id::diagnosticSeparator + text::Diagnostics::failToolchain);

    return jam::Result::ok();
}

int Toolchain::getDepth() noexcept
{
    return jam::findMaximum (0, jam::SystemStats::getEnvironmentVariable (text::Tokens::castDepthVariable).getIntValue());
}

void Toolchain::setDepth (int depth)
{
    const jam::String value { depth };
    jam::SystemStats::setEnvironmentVariable (text::Tokens::castDepthVariable, value);
}

int Toolchain::getCols() noexcept
{
    static constexpr int defaultCols { 120 };
    const auto value { jam::SystemStats::getEnvironmentVariable (text::Tokens::castColsVariable).getIntValue() };
    return value > 0 ? value : defaultCols;
}

void Toolchain::setCols (int cols)
{
    const jam::String value { cols };
    jam::SystemStats::setEnvironmentVariable (text::Tokens::castColsVariable, value);
}

void Toolchain::setHeadless()
{
    jam::SystemStats::setEnvironmentVariable (text::Tokens::castHeadlessVariable, text::Tokens::castHeadlessValue);
}

jam::String Toolchain::getTreeGuide (int depth)
{
    if (depth > 0)
        return jam::String { Chars::boxVertical } + jam::ConsoleDocument::promptPrefix.substr (1);

    return {};
}

jam::String Toolchain::getEchoLine (int depth, std::string_view commandLine)
{
    if (depth == 0)
        return jam::String { jam::ConsoleDocument::promptPrefix } + commandLine;

    return getTreeGuide (depth) + text::Tokens::boldOn + commandLine + Chars::sgrReset;
}

#include "ProcessRunner.h"

static jam::Array<jam::String> makeOwnedArguments (const jam::Strings& arguments)
{
    jam::Array<jam::String> owned;

    for (int index = 0; index < arguments.size (); ++index)
        owned.add (arguments.at (index));

    return owned;
}

static jam::Array<jam::String> makeOwnedEnvironment (const jam::Array<std::pair<jam::String, jam::String>>& environment)
{
    jam::Array<jam::String> owned;

    for (const auto& [name, value] : environment)
        owned.add (name + jam::String ("=") + value);

    return owned;
}

#if JAM_WINDOWS
#include <windows.h>

static constexpr size_t readChunkSize { 4096 };
static constexpr DWORD pollIntervalMilliseconds { 10 };

using HandlePair = std::array<HANDLE, 2>;
using ChildHandles = std::array<HandlePair, 3>;

static std::wstring makeWideCommandLine (const jam::Array<jam::String>& arguments)
{
    std::wstring commandLine;

    for (int index = 0; index < arguments.size (); ++index)
    {
        if (index > 0)
            commandLine += L' ';

        commandLine += jam::Codec::Utf16::toWideString (arguments.at (index));
    }

    return commandLine;
}

static std::wstring makeWideEnvironmentBlock (const jam::Array<jam::String>& entries)
{
    std::wstring block;

    for (int index = 0; index < entries.size (); ++index)
    {
        block += jam::Codec::Utf16::toWideString (entries.at (index));
        block += L'\0';
    }

    block += L'\0';
    return block;
}

static bool openPipes (ChildHandles& pipes, SECURITY_ATTRIBUTES& security)
{
    bool isOpened { true };

    for (auto& pipeHandles : pipes)
        isOpened = isOpened and CreatePipe (&pipeHandles[0], &pipeHandles[1], &security, 0) == TRUE;

    return isOpened;
}

static void readHandleChunk (HANDLE handle, jam::MemoryBlock& sink)
{
    jam::MemoryBlock chunk { readChunkSize };
    DWORD count { 0 };

    if (ReadFile (handle, chunk.getData (), static_cast<DWORD> (readChunkSize), &count, nullptr) == TRUE)
        sink.append (chunk.getData (), static_cast<size_t> (count));
}

static void drainAvailable (HANDLE handle, jam::MemoryBlock& sink)
{
    DWORD available { 0 };

    while (PeekNamedPipe (handle, nullptr, 0, nullptr, &available, nullptr) == TRUE and available > 0)
        readHandleChunk (handle, sink);
}

static void writeHandleAll (HANDLE handle, jam::Span<const uint8_t> bytes)
{
    size_t offset { 0 };
    DWORD written { 0 };

    while (offset < bytes.size () and WriteFile (handle, bytes.data () + offset, static_cast<DWORD> (bytes.size () - offset), &written, nullptr) == TRUE and written > 0)
        offset += written;

    CloseHandle (handle);
}

static int waitForExitCode (PROCESS_INFORMATION& processInfo)
{
    DWORD exitCode { 0 };
    GetExitCodeProcess (processInfo.hProcess, &exitCode);
    CloseHandle (processInfo.hThread);
    CloseHandle (processInfo.hProcess);
    return static_cast<int> (exitCode);
}

bool ProcessRunner::run (const jam::Strings& arguments,
                         const jam::File& workingDirectory,
                         jam::Span<const uint8_t> stdinBytes,
                         const jam::Array<std::pair<jam::String, jam::String>>& environment)
{
    SECURITY_ATTRIBUTES security { sizeof (SECURITY_ATTRIBUTES), nullptr, TRUE };
    ChildHandles pipes {};
    auto commandLine = makeWideCommandLine (makeOwnedArguments (arguments));
    const auto environmentBlock = makeWideEnvironmentBlock (makeOwnedEnvironment (environment));
    const auto workingPath = jam::Codec::Utf16::toWideString (workingDirectory.getFullPathName ());
    STARTUPINFOW startup {};
    PROCESS_INFORMATION processInfo {};
    launched = openPipes (pipes, security);

    if (launched)
    {
        SetHandleInformation (pipes[0][1], HANDLE_FLAG_INHERIT, 0);
        SetHandleInformation (pipes[1][0], HANDLE_FLAG_INHERIT, 0);
        SetHandleInformation (pipes[2][0], HANDLE_FLAG_INHERIT, 0);
        startup.cb = sizeof (STARTUPINFOW);
        startup.dwFlags = STARTF_USESTDHANDLES;
        startup.hStdInput = pipes[0][0];
        startup.hStdOutput = pipes[1][1];
        startup.hStdError = pipes[2][1];
        launched = CreateProcessW (nullptr, commandLine.data (), nullptr, nullptr, TRUE,
                                   CREATE_UNICODE_ENVIRONMENT | CREATE_NO_WINDOW,
                                   const_cast<wchar_t*> (environmentBlock.data ()), workingPath.c_str (),
                                   &startup, &processInfo) == TRUE;
    }

    if (launched)
    {
        CloseHandle (pipes[0][0]);
        CloseHandle (pipes[1][1]);
        CloseHandle (pipes[2][1]);
        writeHandleAll (pipes[0][1], stdinBytes);

        while (WaitForSingleObject (processInfo.hProcess, pollIntervalMilliseconds) == WAIT_TIMEOUT)
        {
            drainAvailable (pipes[1][0], stdoutBytes);
            drainAvailable (pipes[2][0], stderrBytes);
        }

        drainAvailable (pipes[1][0], stdoutBytes);
        drainAvailable (pipes[2][0], stderrBytes);
        CloseHandle (pipes[1][0]);
        CloseHandle (pipes[2][0]);
        exitCode = waitForExitCode (processInfo);
    }

    return launched;
}

#else
#include <fcntl.h>
#include <poll.h>
#include <signal.h>
#include <spawn.h>
#include <sys/wait.h>
#include <unistd.h>

static constexpr size_t readChunkSize { 4096 };
static constexpr int readEnd { 0 };
static constexpr int writeEnd { 1 };
static constexpr int noFileDescriptor { -1 };
static constexpr int signalExitCodeBase { 128 };

using PipeFds = std::array<int, 2>;
using ChildPipes = std::array<PipeFds, 3>;

static jam::Array<char*> getCStringPointers (const jam::Array<jam::String>& owned)
{
    jam::Array<char*> pointers;

    for (int index = 0; index < owned.size (); ++index)
        pointers.add (const_cast<char*> (owned.at (index).c_str ()));

    pointers.add (nullptr);
    return pointers;
}

static bool openPipes (ChildPipes& pipes)
{
    bool isOpened { true };

    for (auto& pipeFds : pipes)
        isOpened = isOpened and pipe (pipeFds.data ()) == 0;

    return isOpened;
}

static int closeFileDescriptor (int fileDescriptor)
{
    close (fileDescriptor);
    return noFileDescriptor;
}

static void closeChildEnds (ChildPipes& pipes)
{
    closeFileDescriptor (pipes[0][readEnd]);
    closeFileDescriptor (pipes[1][writeEnd]);
    closeFileDescriptor (pipes[2][writeEnd]);
}

static void addChildFileActions (posix_spawn_file_actions_t& actions, const ChildPipes& pipes, const jam::File& workingDirectory)
{
    posix_spawn_file_actions_adddup2 (&actions, pipes[0][readEnd], STDIN_FILENO);
    posix_spawn_file_actions_adddup2 (&actions, pipes[1][writeEnd], STDOUT_FILENO);
    posix_spawn_file_actions_adddup2 (&actions, pipes[2][writeEnd], STDERR_FILENO);
    posix_spawn_file_actions_addclose (&actions, pipes[0][writeEnd]);
    posix_spawn_file_actions_addclose (&actions, pipes[1][readEnd]);
    posix_spawn_file_actions_addclose (&actions, pipes[2][readEnd]);
    posix_spawn_file_actions_addchdir_np (&actions, workingDirectory.getFullPathName ().c_str ());
}

static bool spawnChild (pid_t& processId, const jam::Array<char*>& argv, const jam::Array<char*>& envp,
                        const ChildPipes& pipes, const jam::File& workingDirectory)
{
    posix_spawn_file_actions_t actions {};
    posix_spawn_file_actions_init (&actions);
    addChildFileActions (actions, pipes, workingDirectory);
    const auto spawnResult = posix_spawn (&processId, argv.at (0), &actions, nullptr, argv.data (), envp.data ());
    posix_spawn_file_actions_destroy (&actions);
    return spawnResult == 0;
}

static void writeAllStdin (int stdinFd, jam::Span<const uint8_t> stdinBytes)
{
    size_t offset { 0 };

    while (offset < stdinBytes.size ())
    {
        const auto written = write (stdinFd, stdinBytes.data () + offset, stdinBytes.size () - offset);

        if (written <= 0)
            break;

        offset += static_cast<size_t> (written);
    }

    closeFileDescriptor (stdinFd);
}

static int drainReadable (int fileDescriptor, short readyEvents, jam::MemoryBlock& sink)
{
    if (fileDescriptor != noFileDescriptor and readyEvents != 0)
    {
        jam::MemoryBlock chunk { readChunkSize };
        const auto count = read (fileDescriptor, chunk.getData (), readChunkSize);

        if (count > 0)
            sink.append (chunk.getData (), static_cast<size_t> (count));

        if (count == 0)
            return closeFileDescriptor (fileDescriptor);
    }

    return fileDescriptor;
}

static void pumpUntilClosed (int stdoutFd, int stderrFd, jam::MemoryBlock& stdoutBytes, jam::MemoryBlock& stderrBytes)
{
    while (stdoutFd != noFileDescriptor or stderrFd != noFileDescriptor)
    {
        std::array<pollfd, 2> watched { { { stdoutFd, POLLIN, 0 }, { stderrFd, POLLIN, 0 } } };
        poll (watched.data (), watched.size (), -1);
        stdoutFd = drainReadable (stdoutFd, watched.at (0).revents, stdoutBytes);
        stderrFd = drainReadable (stderrFd, watched.at (1).revents, stderrBytes);
    }
}

static int waitForExitCode (pid_t processId)
{
    int status { 0 };
    waitpid (processId, &status, 0);
    return WIFEXITED (status) ? WEXITSTATUS (status) : signalExitCodeBase + WTERMSIG (status);
}

bool ProcessRunner::run (const jam::Strings& arguments,
                         const jam::File& workingDirectory,
                         jam::Span<const uint8_t> stdinBytes,
                         const jam::Array<std::pair<jam::String, jam::String>>& environment)
{
    ChildPipes pipes {};
    const auto ownedArguments = makeOwnedArguments (arguments);
    const auto ownedEnvironment = makeOwnedEnvironment (environment);
    const auto argv = getCStringPointers (ownedArguments);
    const auto envp = getCStringPointers (ownedEnvironment);
    pid_t processId { 0 };
    launched = openPipes (pipes) and spawnChild (processId, argv, envp, pipes, workingDirectory);

    if (launched)
    {
        signal (SIGPIPE, SIG_IGN);
        closeChildEnds (pipes);
        writeAllStdin (pipes[0][writeEnd], stdinBytes);
        pumpUntilClosed (pipes[1][readEnd], pipes[2][readEnd], stdoutBytes, stderrBytes);
        exitCode = waitForExitCode (processId);
    }

    return launched;
}

#endif

int ProcessRunner::getExitCode () const noexcept
{
    return exitCode;
}

const jam::MemoryBlock& ProcessRunner::getStdout () const noexcept
{
    return stdoutBytes;
}

const jam::MemoryBlock& ProcessRunner::getStderr () const noexcept
{
    return stderrBytes;
}

bool ProcessRunner::didLaunch () const noexcept
{
    return launched;
}

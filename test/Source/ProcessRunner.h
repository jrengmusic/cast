#pragma once

#include <jam.h>

class ProcessRunner
{
public:
    ProcessRunner () = default;
    ~ProcessRunner () = default;

    bool run (const jam::Strings& arguments,
              const jam::File& workingDirectory,
              jam::Span<const uint8_t> stdinBytes,
              const jam::Array<std::pair<jam::String, jam::String>>& environment);

    int getExitCode () const noexcept;
    const jam::MemoryBlock& getStdout () const noexcept;
    const jam::MemoryBlock& getStderr () const noexcept;
    bool didLaunch () const noexcept;

private:
    int exitCode { -1 };
    jam::MemoryBlock stdoutBytes;
    jam::MemoryBlock stderrBytes;
    bool launched { false };

    ProcessRunner (const ProcessRunner&) = delete;
    ProcessRunner& operator= (const ProcessRunner&) = delete;
};

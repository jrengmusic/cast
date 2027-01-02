/**
 * @file ToolServer.h
 * @brief Headless `jam::ApplicationBase` hosting the `cast --mcp` stdio JSON-RPC 2.0 server.
 */
#pragma once
#include <jam.h>
#include "generated/Generated.h"
#include "JsonWriter.h"
#include "Processor.h"
#include "Sync.h"
#include "Toolchain.h"

/**
 * @class ToolServer
 * @brief Stdio Model Context Protocol (MCP) server exposing `cast` as
 *        structured tools (`tables`, `generate`, `build`) via `cast --mcp`.
 *
 * ToolServer runs as a headless `jam::ApplicationBase` event loop over
 * `jam::ModelContextServer`. Read and generation requests (`tables`,
 * `generate`) execute on an owned `jam::ThreadPool` and marshal replies back
 * onto the message thread via `jam::AsyncUpdater`. Build requests (`build`)
 * spawn a child `cast` subprocess through `jam::StdioClient`, stream live
 * progress notifications via `jam::Parameters` and `jam::Properties::Listener`,
 * and emit a structured summary on exit.
 *
 * @code{.cpp}
 * // Launched by main() when invoked with --mcp:
 * jam::ApplicationBase::createInstance = [] { return new ToolServer(); };
 * @endcode
 *
 * @see Processor, JsonWriter, Sync
 */
class ToolServer : public jam::ApplicationBase,
                   private jam::Properties::Listener,
                   private jam::AsyncUpdater
{
public:
    /** @brief Constructs an idle ToolServer with its worker pool and MCP manifest. */
    ToolServer();

    /** @brief Stops pending worker jobs, cancels async callbacks, and detaches listeners. */
    ~ToolServer() override;

    /** @brief Returns the application name reported to `jam::ApplicationBase`. @returns Project name string. */
    const jam::String getApplicationName() override;

    /** @brief Returns the application version reported to `jam::ApplicationBase`. @returns Version string. */
    const jam::String getApplicationVersion() override;

    /**
     * @brief Registers the `tables`, `generate`, and `build` MCP tool handlers
     *        and starts serving JSON-RPC requests on stdio.
     *
     * Command-line arguments passed by `jam::ApplicationBase` are unused.
     */
    void initialise (const jam::String&) override;

    /** @brief Stops active builds, drains worker jobs, and closes the MCP server. */
    void shutdown() override;

private:
    /**
     * @struct BuildRun
     * @brief Tracks one in-flight `build` MCP request and its child `cast` subprocess.
     *
     * Bridges the child process's background reader thread to the message thread
     * using lock-free `jam::Parameters` slots attached to a `jam::Properties` row
     * in @ref ToolServer::model.
     */
    struct BuildRun
    {
        /**
         * @brief Registers a new build row in @p newModel keyed by @p newRequestId.
         *
         * @param newModel     Parent model notified when output or exit state changes.
         * @param newRequestId JSON-RPC request identifier for this build call.
         */
        BuildRun (jam::Model& newModel, const jam::String& newRequestId);

        /** @brief Closes the child subprocess and removes the build row from its model. */
        ~BuildRun();

        /** Model row holding `requestId`, `numMessages`, `exitCode`, and `isOpen`. */
        jam::Properties row { jam::Identifier::toType (Id::build) };
        /** Cross-thread atomic parameter store bridging child I/O to the message thread. */
        jam::Parameters parameters;
        /** Parameter slot counting drained child output chunks. */
        const int numMessagesSlot { parameters.addInt (Id::build, Id::numMessages, 0) };
        /** Parameter slot recording the child process exit code. */
        const int exitCodeSlot { parameters.addInt (Id::build, Id::exitCode, 0) };
        /** Parameter slot indicating whether the child process is still running (`1` open, `0` closed). */
        const int isOpenSlot { parameters.addInt (Id::build, Id::isOpen, 1) };
        /** Incomplete trailing line buffered across `jam::StdioClient` reads. */
        jam::String pendingLine;
        /** Most recent build step header observed in child output. */
        jam::String activeStep;
        /** Bounded capture of compiler/linker warning and error lines. */
        jam::MemoryBlock diagnosticCapture;
        /** Bounded capture of the final output lines for failure reporting. */
        jam::MemoryBlock tailCapture;
        /** Running count of warning lines detected in child output. */
        int32_t numWarnings { 0 };
        /** Running count of error lines detected in child output. */
        int32_t numErrors { 0 };
        /** Whether at least one step progress notification has been emitted. */
        bool hasEmittedStep { false };
        /** Forwards @ref numMessagesSlot updates onto @ref row on the message thread. */
        jam::Parameters::Attachment numMessagesAttachment { parameters,
                                                            Id::build,
                                                            Id::numMessages,
                                                            [this] (const jam::PropertyValue& value)
                                                            {
                                                                row.setProperty (Id::numMessages, value);
                                                            } };
        /** Forwards @ref exitCodeSlot and @ref isOpenSlot updates onto @ref row when the child exits. */
        jam::Parameters::Attachment isOpenAttachment { parameters,
                                                       Id::build,
                                                       Id::isOpen,
                                                       [this] (const jam::PropertyValue& value)
                                                       {
                                                           row.setProperty (Id::exitCode, jam::PropertyValue { parameters.load<int> (exitCodeSlot) });
                                                           row.setProperty (Id::isOpen, value);
                                                       } };
        /** Subprocess handle streaming stdout/stderr from the child `cast` invocation. */
        jam::StdioClient client;

        JAM_DECLARE_NON_COPYABLE (BuildRun)
    };

    /**
     * @struct TableJob
     * @brief Worker-pool job executing one `tables` MCP tool request.
     */
    struct TableJob : jam::ThreadPoolJob
    {
        /**
         * @brief Captures parsed `tables` arguments for asynchronous execution.
         *
         * @param newRequestId JSON-RPC request identifier stored as the job name.
         * @param document     Parsed JSON-RPC request document.
         * @param arguments    Tool `arguments` object element.
         * @param newOwner     AsyncUpdater notified on the message thread upon completion.
         */
        TableJob (const jam::String& newRequestId, const jam::JsonDocument& document,
                  const jam::Document::Element& arguments, jam::AsyncUpdater& newOwner);

        /**
         * @brief Parses the requested markdown files, applies @ref filter, and
         *        serializes the JSON result before notifying @ref owner.
         *
         * @returns `jobHasFinished`.
         */
        JobStatus runJob() override;

        /** Absolute markdown file paths to inspect. */
        jam::Strings files;
        /** Optional explicit `.cast-format` style file path. */
        jam::String styleFile;
        /** Table, row, column, and limit filter parsed from arguments. */
        JsonWriter::Filter filter;
        /** Message-thread updater triggered when runJob() finishes. */
        jam::AsyncUpdater& owner;
        /** Release/acquire completion flag polled in handleAsyncUpdate(). */
        std::atomic<bool> isFinished { false };
        /** Execution status reported back to the MCP client. */
        jam::Result status { jam::Result::ok() };
        /** Encoded JSON response body populated on success. */
        jam::String jsonResult;

        JAM_DECLARE_NON_COPYABLE (TableJob)
    };

    /**
     * @struct GenerateJob
     * @brief Worker-pool job executing one `generate` MCP tool request.
     */
    struct GenerateJob : jam::ThreadPoolJob
    {
        /**
         * @brief Captures parsed `generate` arguments for asynchronous execution.
         *
         * @param newRequestId JSON-RPC request identifier stored as the job name.
         * @param document     Parsed JSON-RPC request document.
         * @param arguments    Tool `arguments` object element.
         * @param newOwner     AsyncUpdater notified on the message thread upon completion.
         */
        GenerateJob (const jam::String& newRequestId, const jam::JsonDocument& document,
                     const jam::Document::Element& arguments, jam::AsyncUpdater& newOwner);

        /**
         * @brief Executes manifest generation, standalone formatting, or sync
         *        according to the captured arguments and notifies @ref owner.
         *
         * @returns `jobHasFinished`.
         */
        JobStatus runJob() override;

        /** Absolute path to the manifest file (`spell.md`), when generating. */
        jam::String manifest;
        /** Absolute markdown file paths, when formatting standalone files. */
        jam::Strings files;
        /** When `true`, only canonicalizes markdown without writing code outputs. */
        bool formatOnly { false };
        /** When `true`, skips origin canonicalization before code generation. */
        bool skipFormat { false };
        /** Optional output root directory override for generated files. */
        jam::String outputDirectory;
        /** Optional line-wrap column override (`0` uses style default). */
        int lineWrap { 0 };
        /** Optional explicit `.cast-format` style file path. */
        jam::String styleFile;
        /** Source root directory for `sync` mode. */
        jam::String sourceRoot;
        /** Target root directory for `sync` mode. */
        jam::String targetRoot;
        /** Message-thread updater triggered when runJob() finishes. */
        jam::AsyncUpdater& owner;
        /** Release/acquire completion flag polled in handleAsyncUpdate(). */
        std::atomic<bool> isFinished { false };
        /** Execution status reported back to the MCP client. */
        jam::Result status { jam::Result::ok() };
        /** Encoded JSON response body populated on success. */
        jam::String jsonResult;

        JAM_DECLARE_NON_COPYABLE (GenerateJob)
    };

    /** @brief Returns worker-pool configuration sized for concurrent tool jobs. @returns Configured `jam::ThreadPool::Options`. */
    static jam::ThreadPool::Options getPoolOptions();

    /**
     * @brief Reads an optional string argument named @p key from @p arguments.
     *
     * @param document  JSON document owning @p arguments.
     * @param arguments Tool arguments object element.
     * @param key       Property identifier to look up.
     * @returns Unescaped string value, or empty if absent or non-string.
     */
    static jam::String getStringArgument (const jam::JsonDocument& document, const jam::Document::Element& arguments, const jam::Identifier& key);

    /**
     * @brief Reads an optional string-array argument named @p key from @p arguments.
     *
     * @param document  JSON document owning @p arguments.
     * @param arguments Tool arguments object element.
     * @param key       Property identifier to look up.
     * @returns Array of unescaped strings, or empty if absent.
     */
    static jam::Strings getStringsArgument (const jam::JsonDocument& document, const jam::Document::Element& arguments, const jam::Identifier& key);

    /**
     * @brief Reads an optional integer argument named @p key from @p arguments.
     *
     * @param document  JSON document owning @p arguments.
     * @param arguments Tool arguments object element.
     * @param key       Property identifier to look up.
     * @returns Parsed integer value, or `0` if absent or non-numeric.
     */
    static int getIntArgument (const jam::JsonDocument& document, const jam::Document::Element& arguments, const jam::Identifier& key);

    /**
     * @brief Reads an optional boolean argument named @p key from @p arguments.
     *
     * @param document  JSON document owning @p arguments.
     * @param arguments Tool arguments object element.
     * @param key       Property identifier to look up.
     * @returns Parsed boolean value, or `false` if absent or non-boolean.
     */
    static bool getBoolArgument (const jam::JsonDocument& document, const jam::Document::Element& arguments, const jam::Identifier& key);

    /**
     * @brief Resolves @p stylePath when non-empty, or discovers the nearest
     *        `.cast-format` walking upward from @p directory.
     *
     * @param stylePath Explicit absolute style file path, or empty for discovery.
     * @param directory Starting directory for upward `.cast-format` search.
     * @returns Resolved style file, or an empty `jam::File` when none exists.
     */
    static jam::File getStyleFile (const jam::String& stylePath, const jam::File& directory);

    /**
     * @brief Validates that @p path is non-empty and an absolute filesystem path.
     *
     * @param path Candidate path supplied by an MCP client.
     * @returns `jam::Result::ok()` if absolute, otherwise a descriptive failure.
     */
    static jam::Result validateAbsolutePath (const jam::String& path);

    /**
     * @brief Validates that @p toolchainArgument is safe to pass as a child
     *        `cast` toolchain lane rather than a reserved CLI flag.
     *
     * Rejects values beginning with `-` and reserved CLI option names.
     *
     * @param toolchainArgument Candidate lane name from the MCP `build` tool.
     * @returns `true` if @p toolchainArgument is empty or a valid lane token.
     */
    static bool isValidToolchainArgument (const jam::String& toolchainArgument);

    /**
     * @brief Appends @p text to @p target without exceeding @ref bufferSize.
     *
     * @param target Destination byte buffer.
     * @param text   UTF-8 text slice to append.
     */
    static void appendCapped (jam::MemoryBlock& target, std::string_view text);

    /**
     * @brief Validates and dispatches an incoming MCP `tables` tool call to @ref pool.
     *
     * @param requestId JSON-RPC request identifier.
     * @param document  Parsed JSON-RPC request document.
     * @param arguments Tool `arguments` object element.
     */
    void runTablesTool (const jam::String& requestId, const jam::JsonDocument& document, const jam::Document::Element& arguments);

    /**
     * @brief Validates and dispatches an incoming MCP `generate` tool call to @ref pool.
     *
     * @param requestId JSON-RPC request identifier.
     * @param document  Parsed JSON-RPC request document.
     * @param arguments Tool `arguments` object element.
     */
    void runGenerateTool (const jam::String& requestId, const jam::JsonDocument& document, const jam::Document::Element& arguments);

    /**
     * @brief Validates and launches a child `cast` build subprocess for an MCP `build` call.
     *
     * @param requestId JSON-RPC request identifier.
     * @param document  Parsed JSON-RPC request document.
     * @param arguments Tool `arguments` object element.
     */
    void runBuildTool (const jam::String& requestId, const jam::JsonDocument& document, const jam::Document::Element& arguments);

    /**
     * @brief Drains available bytes from @p run's child process and dispatches
     *        complete lines to consumeBuildLine().
     *
     * @param run Active build run whose stdout/stderr queue is drained.
     */
    void appendBuildOutput (BuildRun& run);

    /**
     * @brief Classifies one output line from @p run as a step header, warning,
     *        error, or tail line and updates counters and captures.
     *
     * @param run      Active build run to update.
     * @param lineText Single line of child output without trailing newline.
     */
    void consumeBuildLine (BuildRun& run, std::string_view lineText);

    /**
     * @brief Sends the final JSON-RPC tool response for a completed @p run.
     *
     * @param requestId JSON-RPC request identifier.
     * @param run       Completed build run holding counts and captured diagnostics.
     * @param code      Child process exit code (`0` for success).
     */
    void sendBuildReply (const jam::String& requestId, const BuildRun& run, int code);

    /**
     * @brief Handles `jam::Properties` notifications for active BuildRun rows
     *        on the message thread, draining output or finalizing completed builds.
     *
     * @param tree     The build row that changed.
     * @param property The property identifier that changed (`numMessages` or `isOpen`).
     */
    void propertyChanged (jam::Properties& tree, const jam::Identifier& property) override;

    /**
     * @brief Collects finished TableJob and GenerateJob instances on the message
     *        thread, sends their MCP replies, and deletes completed jobs.
     */
    void handleAsyncUpdate() override;

    /** Maximum byte capacity (1 MiB) for diagnostic and tail captures per build. */
    static constexpr int bufferSize { 1 << 20 };
    /** Minimum notification interval (`0.0` ms, unthrottled) for `jam::Parameters`. */
    static constexpr double maximumPeriodMilliseconds { 0.0 };
    /** Timeout in milliseconds when stopping worker jobs during teardown. */
    static constexpr int jobStopTimeoutMs { 5000 };

    /** Model holding one `Id::build` child row per active BuildRun. */
    jam::Model model { Id::build };
    /** JSON-RPC stdio MCP server initialized with the embedded `tools.json` schema. */
    jam::ModelContextServer server { BinaryData::getString (files::castTools), ProjectInfo::projectName, ProjectInfo::versionString };
    /** Active build runs indexed by JSON-RPC request ID. */
    jam::HashMap<jam::String, std::unique_ptr<BuildRun>> buildRuns;
    /** Completed build runs retained until message-thread cleanup drains safely. */
    jam::Owner<BuildRun> closedBuildRuns;
    /** Owned in-flight `tables` worker jobs. */
    jam::Owner<TableJob> tableJobs;
    /** Owned in-flight `generate` worker jobs. */
    jam::Owner<GenerateJob> generateJobs;
    /** Worker pool executing `tables` and `generate` jobs off the message thread. */
    jam::ThreadPool pool { getPoolOptions() };

    JAM_DECLARE_NON_COPYABLE (ToolServer)
};

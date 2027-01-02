import { afterAll, beforeAll, describe, expect, test } from "bun:test";
import { copyFileSync, existsSync, mkdirSync, mkdtempSync, readdirSync, readFileSync, rmSync, writeFileSync } from "node:fs";
import { tmpdir } from "node:os";
import { join } from "node:path";
import { fixturesDirectory, projectDirectory } from "./cases";
import { closeSession, getCaseEnvironment, getOrCreateSession, McpSession, testTimeoutMs, type SuiteSession } from "./lanes";

interface ToolResult
{
    isError?: boolean;
    structuredContent?: Record<string, unknown>;
    content?: Array<{ type: string; text?: string }>;
}

interface ToolEntry
{
    name: string;
    inputSchema?: Record<string, unknown>;
}

let suiteSession: SuiteSession;
let scratchDirectory = "";

function getResult(response: Record<string, unknown>): ToolResult
{
    return (response.result ?? {}) as ToolResult;
}

function getPayload(response: Record<string, unknown>): Record<string, unknown>
{
    const result = getResult(response);
    if (result.structuredContent !== undefined)
    {
        return result.structuredContent;
    }
    const text = result.content?.[0]?.text ?? "{}";
    return JSON.parse(text) as Record<string, unknown>;
}

function getToolNames(response: Record<string, unknown>): string[]
{
    const tools = (getResult(response) as unknown as { tools?: ToolEntry[] }).tools ?? [];
    return tools.map((tool) => tool.name).sort();
}

beforeAll(() =>
{
    suiteSession = getOrCreateSession();
    scratchDirectory = mkdtempSync(join(tmpdir(), "cast-mcp-"));
}, testTimeoutMs);

afterAll(() =>
{
    if (scratchDirectory !== "")
    {
        rmSync(scratchDirectory, { recursive: true, force: true, maxRetries: 10, retryDelay: 100 });
    }
    closeSession();
}, testTimeoutMs);

describe("cast --mcp", () =>
{
    test("server/discover and tools/list expose tables, generate, and build", async () =>
    {
        const client = new McpSession();
        try
        {
            const discover = await client.sendRequest("server/discover");
            const discoverResult = getResult(discover) as unknown as { supportedVersions?: string[]; capabilities?: Record<string, unknown>; cacheScope?: string };
            expect(discoverResult.supportedVersions).toEqual(["2026-07-28"]);
            expect(discoverResult.capabilities).toEqual({ tools: {} });
            expect(discoverResult.cacheScope).toBe("public");
            const listed = await client.sendRequest("tools/list");
            const tools = (getResult(listed) as unknown as { tools?: ToolEntry[] }).tools ?? [];
            expect(getToolNames(listed)).toEqual(["build", "generate", "tables"]);
            for (const tool of tools)
            {
                expect(tool.inputSchema?.type).toBe("object");
            }
        }
        finally
        {
            await client.close();
        }
    });

    test("tables parses fixtures/format-basic/t.md with filtering and rejects relative paths", async () =>
    {
        const client = new McpSession();
        try
        {
            const filePath = join(fixturesDirectory, "format-basic", "t.md");
            const full = getPayload(await client.callTool("tables", { files: [filePath] }));
            const files = (full.files as Array<{ file: string; tables: Array<{ name: string; columns: string[]; rows: unknown[] }> }>) ?? [];
            expect(files.length).toBe(1);
            expect(files[0].tables.length).toBeGreaterThan(0);
            const firstTable = files[0].tables[0];
            const filtered = getPayload(await client.callTool("tables", { files: [filePath], table: firstTable.name, columns: firstTable.columns.slice(0, 1), limit: 1 }));
            const filteredFiles = (filtered.files as Array<{ tables: Array<{ columns: string[]; rows: unknown[] }> }>) ?? [];
            expect(filteredFiles[0].tables[0].columns.length).toBe(1);
            expect(filteredFiles[0].tables[0].rows.length).toBeLessThanOrEqual(1);
            const relativeError = getResult(await client.callTool("tables", { files: ["fixtures/format-basic/t.md"] }));
            expect(relativeError.isError).toBe(true);
        }
        finally
        {
            await client.close();
        }
    });

    test("generate formats markdown and patches region outputs to fixpoint", async () =>
    {
        const client = new McpSession();
        try
        {
            const formatTarget = join(scratchDirectory, "para.md");
            copyFileSync(join(fixturesDirectory, "format-paragraph", "para.md"), formatTarget);
            const firstFormat = getPayload(await client.callTool("generate", { files: [formatTarget], formatOnly: true }));
            expect((firstFormat.writtenFiles as string[]).length).toBe(1);
            const secondFormat = getPayload(await client.callTool("generate", { files: [formatTarget], formatOnly: true }));
            expect(secondFormat.writtenFiles).toEqual([]);
            const crlfSourceDir = join(fixturesDirectory, "generate-crlf-region");
            const crlfCopyDir = join(scratchDirectory, "crlf-region");
            mkdirSync(crlfCopyDir, { recursive: true });
            for (const entry of readdirSync(crlfSourceDir, { withFileTypes: true }))
            {
                if (entry.isFile()) copyFileSync(join(crlfSourceDir, entry.name), join(crlfCopyDir, entry.name));
            }
            const firstRegion = getPayload(await client.callTool("generate", { manifest: join(crlfCopyDir, "spell.md") }));
            expect((firstRegion.writtenFiles as string[]).length).toBeGreaterThan(0);
            const secondRegion = getPayload(await client.callTool("generate", { manifest: join(crlfCopyDir, "spell.md"), skipFormat: true }));
            expect(secondRegion.writtenFiles).toEqual([]);
        }
        finally
        {
            await client.close();
        }
    });

    test("generate writes whole-file outputDirectory and rejects relative manifest", async () =>
    {
        const client = new McpSession();
        try
        {
            const wholeDir = join(scratchDirectory, "whole");
            const outputDirectory = join(scratchDirectory, "generated");
            mkdirSync(wholeDir, { recursive: true });
            mkdirSync(outputDirectory, { recursive: true });
            copyFileSync(join(projectDirectory, "cast", ".cast-format"), join(wholeDir, ".cast-format"));
            writeFileSync(join(wholeDir, "tpl.cast"), "```box\nint ok = 1;\n```\n");
            writeFileSync(join(wholeDir, "spell.md"), "## index\n\n| alias | symbol |\n| ----- | ------ |\n| @tpl | tpl.cast |\n\n## output\n\n| list | separator | structure | file |\n| ---- | --------- | --------- | ---- |\n| | | @tpl:box | out.h |\n");
            const generated = getPayload(await client.callTool("generate", { manifest: join(wholeDir, "spell.md"), outputDirectory, skipFormat: true }));
            expect((generated.writtenFiles as string[]).length).toBe(1);
            expect(existsSync(join(outputDirectory, "out.h"))).toBe(true);
            const relativeError = getResult(await client.callTool("generate", { manifest: "cast.md" }));
            expect(relativeError.isError).toBe(true);
        }
        finally
        {
            await client.close();
        }
    });

    test("build invokes stubbed cmake, reports zero diagnostics, and rejects skipFormat with toolchain", async () =>
    {
        const buildDir = join(scratchDirectory, "build-case");
        const homeDirectory = join(scratchDirectory, "build-home");
        const logFile = join(scratchDirectory, "build-toolchain.log");
        const manifestPath = join(buildDir, "manifest.md");
        mkdirSync(buildDir, { recursive: true });
        mkdirSync(homeDirectory, { recursive: true });
        copyFileSync(join(projectDirectory, "cast", ".cast-format"), join(buildDir, ".cast-format"));
        writeFileSync(manifestPath, "## toolchain\n\n| argument | command | flag |\n| -------- | ------- | ---- |\n| | cmake | -S . -B Builds/Debug |\n");
        const client = new McpSession(getCaseEnvironment(suiteSession, homeDirectory, logFile));
        try
        {
            const response = await client.callTool("build", { manifest: manifestPath });
            const result = getPayload(response);
            expect(result.exitCode).toBe(0);
            expect(result.warningCount).toBe(0);
            expect(result.errorCount).toBe(0);
            expect(existsSync(logFile)).toBe(true);
            expect(readFileSync(logFile, "utf8")).toContain("cmake -S . -B Builds/Debug");
            const skipFormatError = getResult(await client.callTool("build", { manifest: manifestPath, toolchain: "debug", skipFormat: true }));
            expect(skipFormatError.isError).toBe(true);
        }
        finally
        {
            await client.close();
        }
    });
});

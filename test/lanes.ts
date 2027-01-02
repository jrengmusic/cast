import { chmodSync, copyFileSync, existsSync, lstatSync, mkdirSync, mkdtempSync, readFileSync, readdirSync, readlinkSync, realpathSync, rmSync, writeFileSync } from "node:fs";
import { chmod, mkdir, readdir, readFile, rm, symlink, writeFile } from "node:fs/promises";
import { tmpdir } from "node:os";
import { basename, dirname, join, relative, resolve } from "node:path";
import { baselineDirectory, fixturesDirectory, getArchiveDigest, getArguments, getBaselineEntries, getEntryMismatches, getNonMacDmgArchive, getNonMacDmgBaseline, getNormalizedText, getStdinBytes, getStrippedBanners, isArchivePath, poemsDirectory, projectDirectory, setBaselineEntries, type CaseRow, type Entries } from "./cases";

const binaryExtension = process.platform === "win32" ? ".exe" : "";
export const castBinary = resolve(process.env.CAST_BINARY ?? join(projectDirectory, "Builds", "Release", `cast${binaryExtension}`));
export const recordBaseline = process.env.CAST_RECORD_BASELINE === "1";
export const shouldStripBanners = process.env.CAST_STRIP_DEBUG_BANNER === "1";
export const testTimeoutMs = 120000;
const rmOptions = { recursive: true, force: true, maxRetries: 10, retryDelay: 100 };

const mcpProtocolVersion = "2026-07-28";
const mcpProtocolVersionMember = "io.modelcontextprotocol/protocolVersion";
const mcpClientCapabilitiesMember = "io.modelcontextprotocol/clientCapabilities";
const stubNames = ["cmake", "ninja", "doxygen", "gh", "sh", "bash", "python3", "cast"];
const preferredPaths = new Map<string, string>([["dev/eve", "dev/empty"], ["kuassa/user_modules", "kuassa/kanjut"], ["kuassa/jreng-filter-strip", "kuassa/filter-strip"]]);
const excludedDirs = new Set(["Builds", "docs", ".git", ".cache", ".claude", "cli-backup", "baseline", "test262", "Resources", "msys64", "sdk", "node_modules", "benchmark", "design", "Design", "Media", "references", "html", "latex", "___legacy___", "Assets", "carol", "tests", "fixtures", "fixture", "stdin", "expected"]);

const stubCppSource = [
    "#include <windows.h>\n#include <shellapi.h>\n#include <cstdio>\n#include <cwchar>\n#include <string>",
    "static std::string getUtf8(const wchar_t* text)\n{\n    int size = WideCharToMultiByte(CP_UTF8, 0, text, -1, nullptr, 0, nullptr, nullptr);\n    if (size <= 1) return std::string();\n    std::string out(static_cast<size_t>(size - 1), '\\0');\n    WideCharToMultiByte(CP_UTF8, 0, text, -1, out.data(), size - 1, nullptr, nullptr);\n    return out;\n}",
    "static std::wstring getStem()\n{\n    wchar_t path[MAX_PATH] = {};\n    GetModuleFileNameW(nullptr, path, MAX_PATH);\n    std::wstring name(path);\n    size_t slash = name.find_last_of(L\"\\\\/\");\n    if (slash != std::wstring::npos) name = name.substr(slash + 1);\n    size_t dot = name.rfind(L'.');\n    return dot != std::wstring::npos ? name.substr(0, dot) : name;\n}",
    "static void addLogLine(const std::wstring& stem, int numArgs, LPWSTR* argv)\n{\n    const wchar_t* logPath = _wgetenv(L\"CAST_TEST_LOG\");\n    if (logPath == nullptr or logPath[0] == L'\\0') return;\n    std::string line = getUtf8(stem.c_str());\n    for (int i = 1; i < numArgs; ++i) { line += ' '; line += getUtf8(argv[i]); }\n    line += '\\n';\n    FILE* file = _wfopen(logPath, L\"ab\");\n    if (file != nullptr) { fwrite(line.data(), 1, line.size(), file); fclose(file); }\n}",
    "static const wchar_t* getCommandTail(const wchar_t* raw)\n{\n    bool quoted = (*raw == L'\"');\n    const wchar_t* cursor = quoted ? raw + 1 : raw;\n    while (*cursor != L'\\0' and (quoted ? *cursor != L'\"' : (*cursor != L' ' and *cursor != L'\\t'))) ++cursor;\n    return (quoted and *cursor == L'\"') ? cursor + 1 : cursor;\n}",
    "int main()\n{\n    std::wstring stem = getStem();\n    int numArgs = 0;\n    LPWSTR* argv = CommandLineToArgvW(GetCommandLineW(), &numArgs);\n    if (argv != nullptr) { addLogLine(stem, numArgs, argv); LocalFree(argv); }\n    if (stem != L\"cast\") return 0;\n    const wchar_t* target = _wgetenv(L\"CAST_TEST_BINARY\");\n    if (target == nullptr or target[0] == L'\\0') return 1;\n    std::wstring cmd = std::wstring(L\"\\\"\") + target + L\"\\\"\" + getCommandTail(GetCommandLineW());\n    STARTUPINFOW info = { sizeof(info) }; PROCESS_INFORMATION proc = {};\n    if (not CreateProcessW(nullptr, cmd.data(), nullptr, nullptr, TRUE, 0, nullptr, nullptr, &info, &proc)) return 1;\n    WaitForSingleObject(proc.hProcess, INFINITE);\n    DWORD code = 1; GetExitCodeProcess(proc.hProcess, &code);\n    CloseHandle(proc.hProcess); CloseHandle(proc.hThread);\n    return static_cast<int>(code);\n}"
].join("\n");

export interface TreeCache { directories: string[]; files: Entries; modes: Map<string, number>; links: Array<{ path: string; target: string; isDirectory: boolean }>; }
export interface SuiteSession
{
    sessionDirectory: string; binDirectory: string; homeDirectory: string; logDirectory: string;
    sutBinary: string; versionLine: string; commitVersionLine: string;
    liveCaches: Map<string, TreeCache>; fixtureCaches: Map<string, TreeCache>;
}

let activeSession: SuiteSession | undefined;
let numSessionUsers = 0; let caseCounter = 0;

function getMcpMeta(): Record<string, unknown> { return { [mcpProtocolVersionMember]: mcpProtocolVersion, [mcpClientCapabilitiesMember]: {} }; }

function getSourceSubtreePath(logicalTree: string): string
{
    const preferred = preferredPaths.get(logicalTree);
    const preferredPath = preferred === undefined ? "" : join(poemsDirectory, preferred);
    return preferredPath !== "" && existsSync(preferredPath) ? preferredPath : join(poemsDirectory, logicalTree);
}

function getRequiredSubtrees(command: string): string[]
{
    const parts = (getArguments(command)[0] ?? "").split("/").filter((part) => part !== "");
    if (parts.length < 2) return [];
    const required = [`${parts[0]}/${parts[1]}`];
    if (parts[0] === "dev" && !required.includes("dev/jam")) required.push("dev/jam");
    if (parts[0] === "kuassa" && !required.includes("kuassa/user_modules")) required.push("kuassa/user_modules");
    return required;
}

export function isLiveCaseAvailable(row: CaseRow): boolean { return row.fixture !== "live" || getRequiredSubtrees(row.command).every((tree) => existsSync(getSourceSubtreePath(tree))); }
export function isCaseAvailable(_session: SuiteSession, row: CaseRow): boolean { return isLiveCaseAvailable(row); }
function isExcludedDirectory(parentName: string, entryName: string): boolean { return excludedDirs.has(entryName) || (entryName === "test" && parentName !== "cast") || (parentName === "liblldb" && (entryName === "src" || entryName === "build")); }

function addCacheEntry(root: string, source: string, cache: TreeCache, filterExcluded: boolean): void
{
    const stat = lstatSync(source);
    const rel = relative(root, source).replaceAll("\\", "/");
    if (stat.isSymbolicLink())
    {
        const target = readlinkSync(source);
        const resolved = resolve(dirname(source), target);
        cache.links.push({ path: rel, target, isDirectory: existsSync(resolved) && lstatSync(resolved).isDirectory() });
        return;
    }
    if (stat.isFile()) { cache.files.set(rel, readFileSync(source)); cache.modes.set(rel, stat.mode & 0o777); return; }
    if (!stat.isDirectory()) return;
    if (rel !== "") cache.directories.push(rel);
    const parentName = basename(source);
    for (const item of readdirSync(source, { withFileTypes: true }))
    {
        if (filterExcluded && item.isDirectory() && isExcludedDirectory(parentName, item.name)) continue;
        addCacheEntry(root, join(source, item.name), cache, filterExcluded);
    }
}

function addPrunedModuleCache(source: string, cache: TreeCache): void
{
    for (const item of readdirSync(source, { withFileTypes: true }))
    {
        const child = join(source, item.name);
        if (item.isFile() || item.isSymbolicLink() || item.name === "cast" || item.name === "generated") addCacheEntry(source, child, cache, true);
        else if (item.isDirectory() && (item.name.startsWith("jam_") || item.name.startsWith("kuassa_")))
        {
            cache.directories.push(item.name);
            for (const inner of readdirSync(child, { withFileTypes: true })) { if (inner.isFile() || inner.isSymbolicLink()) addCacheEntry(source, join(child, inner.name), cache, true); }
        }
    }
}

function getOrCreateLiveCache(session: SuiteSession, tree: string): TreeCache
{
    const existing = session.liveCaches.get(tree);
    if (existing !== undefined) return existing;
    const cache: TreeCache = { directories: [], files: new Map(), modes: new Map(), links: [] };
    const source = getSourceSubtreePath(tree);
    if (tree === "dev/jam" || tree === "kuassa/user_modules") addPrunedModuleCache(source, cache);
    else addCacheEntry(source, source, cache, true);
    session.liveCaches.set(tree, cache);
    return cache;
}

function getOrCreateFixtureCache(session: SuiteSession, fixtureName: string): TreeCache
{
    const existing = session.fixtureCaches.get(fixtureName);
    if (existing !== undefined) return existing;
    const cache: TreeCache = { directories: [], files: new Map(), modes: new Map(), links: [] };
    addCacheEntry(join(fixturesDirectory, fixtureName), join(fixturesDirectory, fixtureName), cache, false);
    session.fixtureCaches.set(fixtureName, cache);
    return cache;
}

async function setTreeMaterialized(cache: TreeCache, targetRoot: string): Promise<void>
{
    await mkdir(targetRoot, { recursive: true });
    await Promise.all(cache.directories.map((dir) => mkdir(join(targetRoot, dir), { recursive: true })));
    await Promise.all([...cache.files].map(async ([rel, content]) =>
    {
        const dest = join(targetRoot, rel);
        await writeFile(dest, content);
        if (process.platform !== "win32") await chmod(dest, cache.modes.get(rel) ?? 0o644);
    }));
    await Promise.all(cache.links.map((link) => symlink(link.target, join(targetRoot, link.path), link.isDirectory ? "dir" : "file")));
}

function addToolStubs(binDirectory: string, tempDirectory: string): void
{
    if (process.platform !== "win32")
    {
        for (const name of stubNames)
        {
            const stubPath = join(binDirectory, name);
            const execLine = name === "cast" ? 'exec "$CAST_TEST_BINARY" "$@"\n' : "";
            writeFileSync(stubPath, `#!/bin/sh\nif [ $# -eq 0 ]; then printf '%s\\n' "${name}" >> "$CAST_TEST_LOG"; else printf '%s %s\\n' "${name}" "$*" >> "$CAST_TEST_LOG"; fi\n${execLine}`);
            chmodSync(stubPath, 0o755);
        }
        return;
    }
    const sourcePath = join(tempDirectory, "stub.cpp"); const stubExePath = join(tempDirectory, "stub.exe");
    writeFileSync(sourcePath, stubCppSource);
    const compile = Bun.spawnSync(["clang++", "-std=c++17", "-O2", "-foperator-names", sourcePath, "-o", stubExePath, "-lshell32"]);
    if (compile.exitCode !== 0) throw new Error(`clang++ failed compiling stub.exe: ${compile.stderr.toString()}`);
    for (const name of stubNames) copyFileSync(stubExePath, join(binDirectory, `${name}.exe`));
}

function forceCloseSession(): void
{
    if (activeSession === undefined) return;
    rmSync(activeSession.sessionDirectory, rmOptions);
    activeSession = undefined;
    numSessionUsers = 0;
}

export function getOrCreateSession(): SuiteSession
{
    numSessionUsers += 1;
    if (activeSession !== undefined) return activeSession;
    const sessionDirectory = realpathSync(mkdtempSync(join(tmpdir(), "cast-suite-")));
    process.once("exit", forceCloseSession);
    const [binDirectory, homeDirectory, logDirectory, sutDirectory] = ["bin", "home", "log", "sut"].map((name) => join(sessionDirectory, name));
    for (const dir of [binDirectory, homeDirectory, logDirectory, sutDirectory]) mkdirSync(dir, { recursive: true });
    const sutBinary = join(sutDirectory, `cast_sut${binaryExtension}`);
    copyFileSync(castBinary, sutBinary);
    if (process.platform !== "win32") chmodSync(sutBinary, 0o755);
    addToolStubs(binDirectory, sessionDirectory);
    const rawVersion = Bun.spawnSync([sutBinary, "--version"]).stdout.toString("utf8");
    const versionLine = (shouldStripBanners ? getStrippedBanners(rawVersion) : rawVersion).trim().split(/\r?\n/)[0] ?? "";
    activeSession = { sessionDirectory, binDirectory, homeDirectory, logDirectory, sutBinary, versionLine, commitVersionLine: versionLine.replace(/\([^)]*\)/, "(<commit>)"), liveCaches: new Map(), fixtureCaches: new Map() };
    return activeSession;
}

export function closeSession(): void
{
    if (numSessionUsers > 0) numSessionUsers -= 1;
    if (numSessionUsers === 0) forceCloseSession();
}

export function getCaseEnvironment(session: SuiteSession, homeDirectory: string, logFile: string): Record<string, string>
{
    const pathSeparator = process.platform === "win32" ? ";" : ":";
    const systemSearchPath = process.platform === "win32" ? join(process.env.SystemRoot ?? "C:\\Windows", "System32") : "/usr/bin:/bin";
    const env: Record<string, string> = { PATH: `${session.binDirectory}${pathSeparator}${systemSearchPath}`, CAST_TEST_LOG: logFile, CAST_TEST_BINARY: session.sutBinary, HOME: homeDirectory, LC_ALL: "C" };
    for (const key of ["SystemRoot", "SYSTEMROOT", "TEMP", "TMP", "PATHEXT"]) { if (process.env[key] !== undefined) env[key] = process.env[key] as string; }
    return env;
}

async function addRegularFiles(root: string, current: string, entries: Entries): Promise<void>
{
    const items = await readdir(current, { withFileTypes: true });
    await Promise.all(items.map(async (item) =>
    {
        const child = join(current, item.name);
        if (item.isDirectory()) await addRegularFiles(root, child, entries);
        else if (item.isFile()) entries.set(relative(root, child).replaceAll("\\", "/"), await readFile(child));
    }));
}

function getFileChanges(before: Entries, after: Entries): Buffer
{
    const lines: string[] = [];
    for (const key of [...new Set<string>([...before.keys(), ...after.keys()])].sort((left, right) => Buffer.compare(Buffer.from(left), Buffer.from(right))))
    {
        const prev = before.get(key); const next = after.get(key);
        if (prev === undefined) lines.push(`A ${key}\n`);
        else if (next === undefined) lines.push(`D ${key}\n`);
        else if (!prev.equals(next)) lines.push(`M ${key}\n`);
    }
    return Buffer.from(lines.join(""));
}

async function getFixtureBeforeFiles(session: SuiteSession, row: CaseRow, workRoot: string): Promise<Entries>
{
    const before: Entries = new Map();
    if (row.fixture === "") { await mkdir(workRoot, { recursive: true }); return before; }
    if (row.fixture === "live")
    {
        await Promise.all(getRequiredSubtrees(row.command).map(async (tree) =>
        {
            const cache = getOrCreateLiveCache(session, tree);
            await setTreeMaterialized(cache, join(workRoot, tree));
            for (const [rel, data] of cache.files) before.set(`${tree}/${rel}`, data);
        }));
        return before;
    }
    const cache = getOrCreateFixtureCache(session, row.fixture);
    await setTreeMaterialized(cache, workRoot);
    if (row.fixture === "pack-nested") await mkdir(join(workRoot, "tree", "empty"), { recursive: true });
    return cache.files;
}

export async function runCase(session: SuiteSession, row: CaseRow): Promise<string[]>
{
    const nonMacArchive = getNonMacDmgArchive(row.command);
    const caseBaselineDir = join(baselineDirectory, row.name);
    caseCounter += 1;
    const workRoot = join(session.sessionDirectory, `work-${caseCounter}`);
    const caseHomeDir = join(session.homeDirectory, `home-${caseCounter}`);
    const logFile = join(session.logDirectory, `log-${caseCounter}.txt`);
    await Promise.all([mkdir(workRoot, { recursive: true }), mkdir(caseHomeDir, { recursive: true })]);
    const before = await getFixtureBeforeFiles(session, row, workRoot);
    const proc = Bun.spawn([session.sutBinary, ...getArguments(row.command)], { cwd: workRoot, stdin: getStdinBytes(row.stdin), stdout: "pipe", stderr: "pipe", env: getCaseEnvironment(session, caseHomeDir, logFile) });
    const [stdoutText, stderrText, exitCode] = await Promise.all([new Response(proc.stdout).text(), new Response(proc.stderr).text(), proc.exited]);
    const context = { workRoot, binDirectory: session.binDirectory, logDirectory: session.logDirectory, homeDirectory: caseHomeDir, versionLine: session.versionLine, commitVersionLine: session.commitVersionLine, shouldStripBanners };
    const after: Entries = new Map(); await addRegularFiles(workRoot, workRoot, after);
    const logText = existsSync(logFile) ? await readFile(logFile, "utf8") : "";
    const observed: Entries = new Map<string, Buffer>([["exit", Buffer.from(`${exitCode}\n`)], ["stdout", Buffer.from(getNormalizedText(stdoutText, context))], ["stderr", Buffer.from(getNormalizedText(stderrText, context))], ["toolchain", Buffer.from(getNormalizedText(logText, context))], ["changes", getFileChanges(before, after)]]);
    for (const [key, data] of after) { const prev = before.get(key); if (prev === undefined || !prev.equals(data)) observed.set(`files/${key}`, isArchivePath(key) ? getArchiveDigest(join(workRoot, key)) : data); }
    await rm(workRoot, rmOptions);
    if (nonMacArchive !== "" && row.exit === 0) return [...(exitCode === 1 ? [] : [`${row.name}: exit ${exitCode} != 1`]), ...getEntryMismatches(row.name, observed, getNonMacDmgBaseline(nonMacArchive))];
    if (recordBaseline) { setBaselineEntries(caseBaselineDir, observed); return []; }
    return [...(exitCode === row.exit ? [] : [`${row.name}: exit ${exitCode} !== ${row.exit}`]), ...getEntryMismatches(row.name, observed, getBaselineEntries(caseBaselineDir))];
}

export class McpSession
{
    private readonly proc: ReturnType<typeof Bun.spawn>;
    private readonly reader: ReadableStreamDefaultReader<Uint8Array>;
    private readonly decoder = new TextDecoder();
    private buffer = ""; private nextId = 1;

    constructor(env?: Record<string, string>)
    {
        this.proc = Bun.spawn([castBinary, "--mcp"], { stdin: "pipe", stdout: "pipe", stderr: "pipe", env });
        this.reader = (this.proc.stdout as ReadableStream<Uint8Array>).getReader();
    }

    async sendRequest(method: string, params: Record<string, unknown> = {}): Promise<Record<string, unknown>>
    {
        const id = this.nextId++;
        this.proc.stdin.write(`${JSON.stringify({ jsonrpc: "2.0", id, method, params: { _meta: getMcpMeta(), ...params } })}\n`);
        this.proc.stdin.flush();
        while (true)
        {
            const newline = this.buffer.indexOf("\n");
            if (newline !== -1)
            {
                const line = this.buffer.slice(0, newline).trim();
                this.buffer = this.buffer.slice(newline + 1);
                const parsed = line === "" ? undefined : (JSON.parse(line) as Record<string, unknown>);
                if (parsed !== undefined && parsed.id === id) return parsed;
                continue;
            }
            const chunk = await this.reader.read();
            if (chunk.done) throw new Error("mcp server closed stdout unexpectedly");
            this.buffer += this.decoder.decode(chunk.value, { stream: true });
        }
    }

    async callTool(name: string, toolArguments: Record<string, unknown>): Promise<Record<string, unknown>> { return this.sendRequest("tools/call", { name, arguments: toolArguments }); }
    async close(): Promise<void> { this.proc.stdin.end(); this.proc.kill(); await this.proc.exited; }
}

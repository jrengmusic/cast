import { existsSync, mkdirSync, mkdtempSync, readFileSync, readdirSync, readlinkSync, rmSync, writeFileSync } from "node:fs";
import { tmpdir } from "node:os";
import { dirname, join, relative, resolve } from "node:path";
import { inflateRawSync } from "node:zlib";

export interface CaseRow { name: string; fixture: string; command: string; stdin: string; exit: number; }
export type Entries = Map<string, Buffer>;
export interface NormalizationContext { workRoot: string; binDirectory: string; logDirectory: string; homeDirectory: string; versionLine: string; commitVersionLine: string; shouldStripBanners: boolean; }

export const testDirectory = import.meta.dir;
export const projectDirectory = resolve(testDirectory, "..");
export const poemsDirectory = resolve(projectDirectory, "..", "..");
export const casesFile = join(testDirectory, "cases.md");
export const fixturesDirectory = join(testDirectory, "fixtures");
export const stdinDirectory = join(testDirectory, "stdin");
export const baselineDirectory = join(testDirectory, "baseline");
export const zipExtension = ".zip";
export const dmgExtension = ".dmg";

const bannerPrefix = "\x1b[38;";
const bannerSuffix = "\x1b[0m";
const headerMarker = Buffer.from("== ");
const modeExecutable = Buffer.from("mode -rwxr-xr-x\n");
const modeRegular = Buffer.from("mode -rw-r--r--\n");
const modePrefix = Buffer.from("mode ");
const eocdSignature = 0x06054b50;
const centralHeaderSignature = 0x02014b50;
const localHeaderSignature = 0x04034b50;
const maxEocdSearchBytes = 65557;
const modeBits = [0o400, 0o200, 0o100, 0o040, 0o020, 0o010, 0o004, 0o002, 0o001];
const modeChars = ["r", "w", "x", "r", "w", "x", "r", "w", "x"];
const loggerLinePattern = /^\d+\.\d{3} [0-9a-f]+ (?!JAM Assertion failure|.*leaked).*\r?\n/gm;

function getParsedRow(line: string): CaseRow | undefined
{
    const trimmed = line.trim();
    const cells = trimmed.startsWith("|") ? trimmed.slice(1, -1).split("|").map((cell) => cell.trim()) : [];
    return cells.length >= 5 ? { name: cells[0], fixture: cells[1], command: cells[2], stdin: cells[3], exit: Number.parseInt(cells[4], 10) } : undefined;
}

export function getCases(): CaseRow[]
{
    const rows: CaseRow[] = [];
    let numTableRows = 0;
    for (const line of readFileSync(casesFile, "utf8").split(/\r?\n/))
    {
        const row = getParsedRow(line);
        if (row !== undefined)
        {
            numTableRows += 1;
            if (numTableRows > 2) rows.push(row);
        }
    }
    return rows;
}

export function getArguments(command: string): string[]
{
    const args: string[] = [];
    let index = 0;
    while (index < command.length)
    {
        while (index < command.length && /\s/.test(command[index])) index += 1;
        if (index >= command.length) break;
        const quote = command[index] === '"';
        const start = quote ? index + 1 : index;
        index = start;
        while (index < command.length && (quote ? command[index] !== '"' : !/\s/.test(command[index]))) index += 1;
        args.push(command.slice(start, index));
        if (quote && index < command.length) index += 1;
    }
    return args;
}

export function getStdinBytes(stdinName: string): Uint8Array
{
    return stdinName === "" ? new Uint8Array(0) : new Uint8Array(readFileSync(join(stdinDirectory, stdinName)));
}

export function getStrippedBanners(text: string): string
{
    let result = "";
    let cursor = 0;
    while (cursor < text.length)
    {
        const start = text.indexOf(bannerPrefix, cursor);
        if (start === -1)
        {
            result += text.slice(cursor);
            break;
        }
        result += text.slice(cursor, start);
        const reset = text.indexOf(bannerSuffix, start);
        const lineEnd = reset === -1 ? -1 : text.indexOf("\n", reset + bannerSuffix.length);
        cursor = lineEnd === -1 ? text.length : lineEnd + 1;
    }
    return result.replace(loggerLinePattern, "");
}

function getReplacedDirectory(text: string, directory: string, token: string): string
{
    return text.replaceAll(directory.replaceAll("\\", "/"), token).replaceAll(directory, token);
}

export function getNormalizedText(text: string, context: NormalizationContext): string
{
    let normalized = context.shouldStripBanners ? getStrippedBanners(text) : text;
    normalized = getReplacedDirectory(normalized, context.workRoot, "<root>");
    normalized = getReplacedDirectory(normalized, context.binDirectory, "<bin>");
    normalized = getReplacedDirectory(normalized, context.logDirectory, "<log>");
    normalized = getReplacedDirectory(normalized, context.homeDirectory, "<home>");
    return context.versionLine !== "" ? normalized.replaceAll(context.versionLine, context.commitVersionLine) : normalized;
}

export function getNonMacDmgArchive(command: string): string
{
    const args = process.platform === "darwin" ? [] : getArguments(command);
    if (args[0] !== "--pack") return "";
    const positional = args.slice(1).find((arg) => !arg.startsWith("--")) ?? "";
    return positional.endsWith(dmgExtension) ? positional : "";
}

export function getNonMacDmgBaseline(archiveName: string): Entries
{
    return new Map<string, Buffer>([
        ["exit", Buffer.from("1\n")],
        ["stdout", Buffer.alloc(0)],
        ["stderr", Buffer.from(`cast: <root>/${archiveName}: dmg archive needs the mac host\n`)],
        ["toolchain", Buffer.alloc(0)],
        ["changes", Buffer.alloc(0)]
    ]);
}

export function isArchivePath(filePath: string): boolean
{
    return filePath.endsWith(zipExtension) || filePath.endsWith(dmgExtension);
}

function getUnixModeText(externalAttributes: number): string
{
    const unixMode = (externalAttributes >>> 16) & 0xffff;
    const fileType = unixMode & 0o170000;
    let text = fileType === 0o120000 ? "l" : fileType === 0o040000 ? "d" : "-";
    for (let index = 0; index < modeBits.length; index += 1)
    {
        text += (unixMode & modeBits[index]) !== 0 ? modeChars[index] : "-";
    }
    return text;
}

function getEocdOffset(archive: Buffer): number
{
    const minOffset = Math.max(0, archive.length - maxEocdSearchBytes);
    for (let offset = archive.length - 22; offset >= minOffset; offset -= 1)
    {
        if (archive.readUInt32LE(offset) === eocdSignature) return offset;
    }
    throw new Error("zip end of central directory not found");
}

function getZipEntryContent(archive: Buffer, localOffset: number, compressedSize: number, method: number): Buffer
{
    if (archive.readUInt32LE(localOffset) !== localHeaderSignature) throw new Error("zip local file header signature mismatch");
    const dataStart = localOffset + 30 + archive.readUInt16LE(localOffset + 26) + archive.readUInt16LE(localOffset + 28);
    const slice = archive.subarray(dataStart, dataStart + compressedSize);
    return method === 0 ? Buffer.from(slice) : inflateRawSync(slice);
}

function getZipDigest(filePath: string): Buffer
{
    const archive = readFileSync(filePath);
    const eocdOffset = getEocdOffset(archive);
    const numEntries = archive.readUInt16LE(eocdOffset + 10);
    let offset = archive.readUInt32LE(eocdOffset + 16);
    const items: Array<{ name: string; mode: string; content: Buffer }> = [];
    for (let index = 0; index < numEntries; index += 1)
    {
        if (archive.readUInt32LE(offset) !== centralHeaderSignature) throw new Error("zip central directory signature mismatch");
        const nameLength = archive.readUInt16LE(offset + 28);
        const name = archive.subarray(offset + 46, offset + 46 + nameLength).toString("utf8");
        const content = getZipEntryContent(archive, archive.readUInt32LE(offset + 42), archive.readUInt32LE(offset + 20), archive.readUInt16LE(offset + 10));
        items.push({ name, mode: getUnixModeText(archive.readUInt32LE(offset + 38)), content });
        offset += 46 + nameLength + archive.readUInt16LE(offset + 30) + archive.readUInt16LE(offset + 32);
    }
    items.sort((left, right) => Buffer.compare(Buffer.from(left.name), Buffer.from(right.name)));
    return Buffer.concat(items.map((item) => Buffer.concat([Buffer.from(`== ${item.name}\nmode ${item.mode}\n`), item.content])));
}

function getDmgDirectoryChunks(root: string, current: string, chunks: Buffer[]): void
{
    const entries = readdirSync(current, { withFileTypes: true }).sort((left, right) => Buffer.compare(Buffer.from(left.name), Buffer.from(right.name)));
    for (const entry of entries)
    {
        const childPath = join(current, entry.name);
        chunks.push(Buffer.from(`== ${relative(root, childPath).replaceAll("\\", "/")}\n`));
        if (entry.isSymbolicLink()) chunks.push(Buffer.from(`-> ${readlinkSync(childPath)}\n`));
        else if (entry.isFile()) chunks.push(readFileSync(childPath));
        else if (entry.isDirectory()) getDmgDirectoryChunks(root, childPath, chunks);
    }
}

function getDmgDigest(filePath: string): Buffer
{
    const mountPoint = mkdtempSync(join(tmpdir(), "cast-dmg-"));
    const attach = Bun.spawnSync(["/usr/bin/hdiutil", "attach", "-nobrowse", "-readonly", "-mountpoint", mountPoint, filePath]);
    if (attach.exitCode !== 0)
    {
        rmSync(mountPoint, { recursive: true, force: true });
        throw new Error(`hdiutil attach failed for ${filePath}`);
    }
    try
    {
        const chunks: Buffer[] = [];
        getDmgDirectoryChunks(mountPoint, mountPoint, chunks);
        return Buffer.concat(chunks);
    }
    finally
    {
        Bun.spawnSync(["/usr/bin/hdiutil", "detach", "-force", mountPoint]);
        rmSync(mountPoint, { recursive: true, force: true });
    }
}

export function getArchiveDigest(filePath: string): Buffer
{
    return filePath.endsWith(zipExtension) ? getZipDigest(filePath) : getDmgDigest(filePath);
}

export function getNormalizedZipDigest(digest: Buffer): Buffer
{
    const chunks: Buffer[] = [];
    let cursor = 0;
    while (cursor < digest.length)
    {
        const headerStart = digest.indexOf(headerMarker, cursor);
        if (headerStart === -1)
        {
            chunks.push(digest.subarray(cursor));
            break;
        }
        const newline = digest.indexOf(0x0a, headerStart + headerMarker.length);
        if (newline === -1 || !digest.subarray(newline + 1, newline + 1 + modePrefix.length).equals(modePrefix))
        {
            chunks.push(digest.subarray(cursor, headerStart + headerMarker.length));
            cursor = headerStart + headerMarker.length;
            continue;
        }
        chunks.push(digest.subarray(cursor, newline + 1));
        const modeEnd = newline + 1 + modeExecutable.length;
        const isExecutable = digest.subarray(newline + 1, modeEnd).equals(modeExecutable);
        chunks.push(isExecutable ? modeRegular : digest.subarray(newline + 1, newline + 1 + modePrefix.length));
        cursor = isExecutable ? modeEnd : newline + 1 + modePrefix.length;
    }
    return Buffer.concat(chunks);
}

function addBaselineDirectory(root: string, current: string, entries: Entries): void
{
    for (const item of readdirSync(current, { withFileTypes: true }))
    {
        const childPath = join(current, item.name);
        if (item.isDirectory()) addBaselineDirectory(root, childPath, entries);
        else if (item.isFile()) entries.set(relative(root, childPath).replaceAll("\\", "/"), readFileSync(childPath));
    }
}

export function getBaselineEntries(caseBaselineDir: string): Entries
{
    const entries: Entries = new Map();
    if (existsSync(caseBaselineDir)) addBaselineDirectory(caseBaselineDir, caseBaselineDir, entries);
    return entries;
}

export function setBaselineEntries(caseBaselineDir: string, observed: Entries): void
{
    rmSync(caseBaselineDir, { recursive: true, force: true });
    mkdirSync(caseBaselineDir, { recursive: true });
    for (const [key, block] of observed)
    {
        const target = join(caseBaselineDir, key);
        mkdirSync(dirname(target), { recursive: true });
        writeFileSync(target, block);
    }
}

export function getEntryMismatches(caseName: string, observed: Entries, baseline: Entries): string[]
{
    const mismatches: string[] = [];
    if (observed.size !== baseline.size) mismatches.push(`${caseName}: entry count mismatch`);
    for (const [key, block] of observed)
    {
        const expected = baseline.get(key);
        const comparable = process.platform === "win32" && key.startsWith("files/") && key.endsWith(zipExtension) && expected !== undefined
            ? getNormalizedZipDigest(expected)
            : expected;
        if (comparable === undefined || !comparable.equals(block)) mismatches.push(`${caseName}: mismatch ${key}`);
    }
    return mismatches;
}

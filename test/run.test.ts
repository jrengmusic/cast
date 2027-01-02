import { afterAll, beforeAll, expect, test } from "bun:test";
import { getCases, type CaseRow } from "./cases";
import { closeSession, getOrCreateSession, isCaseAvailable, isLiveCaseAvailable, runCase, testTimeoutMs, type SuiteSession } from "./lanes";

const maxParallelCases = 16;
let session: SuiteSession;
let numActiveCases = 0;
const waiters: Array<() => void> = [];

function getSlot(): Promise<void>
{
    if (numActiveCases < maxParallelCases)
    {
        numActiveCases += 1;
        return Promise.resolve();
    }
    return new Promise((resolve) =>
    {
        waiters.push(() =>
        {
            numActiveCases += 1;
            resolve();
        });
    });
}

function setSlotReleased(): void
{
    numActiveCases -= 1;
    const next = waiters.shift();
    if (next !== undefined)
    {
        next();
    }
}

async function runCaseWithLimit(row: CaseRow): Promise<string[]>
{
    await getSlot();
    try
    {
        return isCaseAvailable(session, row) ? await runCase(session, row) : [];
    }
    finally
    {
        setSlotReleased();
    }
}

beforeAll(() =>
{
    session = getOrCreateSession();
}, testTimeoutMs);

afterAll(() =>
{
    closeSession();
}, testTimeoutMs);

for (const row of getCases())
{
    if (!isLiveCaseAvailable(row))
    {
        test.skip(row.name, () =>
        {
        });
    }
    else
    {
        test.concurrent(row.name, async () =>
        {
            const mismatches = await runCaseWithLimit(row);
            expect(mismatches).toEqual([]);
        }, testTimeoutMs);
    }
}

import test from 'node:test';
import assert from 'node:assert/strict';
import { mkdtempSync, rmSync } from 'node:fs';
import os from 'node:os';
import path from 'node:path';
import { loadCatalog, sanitizeProblemForView } from '../src/core/catalog.js';
import { SummitStorage } from '../src/core/storage.js';
import { SummitEngine } from '../src/core/engine.js';
import { createSummitApp } from '../src/server.js';

function makeTempDir() {
  return mkdtempSync(path.join(os.tmpdir(), 'summit-64k-'));
}
function safeCleanup(dir) {
  try { rmSync(dir, { recursive: true, force: true, maxRetries: 10, retryDelay: 50 }); } catch {}
}

test('64k Library: Loads all 64,317+ problems across 13+ collections, 9,339+ archived contests, and 79+ CF aliases fast', () => {
  const t0 = performance.now();
  const catalog = loadCatalog();
  const coldMs = performance.now() - t0;

  assert.equal(catalog.hasFullLibrary, true);
  assert.ok(catalog.inventory.fullLibraryProblems >= 64317);
  assert.equal(catalog.inventory.baselineProblems, 604);
  assert.ok(catalog.inventory.collectionCount >= 13);
  assert.ok(catalog.inventory.offlineReadingsCount >= 16000);
  assert.ok(catalog.inventory.editorialRefsCount >= 6000);
  assert.ok(catalog.inventory.blindPoolCount >= 7966);
  assert.ok(catalog.inventory.archivedContestsCount >= 9000);
  assert.ok(catalog.inventory.aliasCount >= 79);
  assert.ok(coldMs < 3000, `Cold 64k catalog load took ${coldMs.toFixed(1)}ms (>3000ms budget)`);

  // Verify lookup across non-baseline collections (LeetCode, CodeChef, USACO, Library Checker, IOI, Project Euler)
  assert.equal(catalog.getProblem('LeetCode:1').title, 'Two Sum');
  assert.equal(catalog.getProblem('Codeforces:2067/C').rating, 1500);
  assert.equal(catalog.getProblem('USACO:100').platform, 'USACO');
  assert.equal(catalog.getProblem('Library Checker:addition_of_big_integers').platform, 'Library Checker');
  assert.equal(catalog.getProblem('Project Euler:1').platform, 'Project Euler');
  assert.equal(catalog.queryProblems({ platform: 'Project Euler', hasOffline: true }).total, 1026);

  // Benchmark 20 repeated FTS5 & indexed queries across all 64,317 problems
  const queries = [
    { q: 'Two Sum', platform: 'LeetCode' },
    { platform: 'Codeforces', minRating: 1400, maxRating: 1600, blindOnly: true },
    { platform: 'AtCoder', hasOffline: true },
    { platform: 'CodeChef', minRating: 1200, maxRating: 1800 },
    { q: 'Factory', scope: 'all' }
  ];
  const timings = [];
  for (let i = 0; i < 20; i++) {
    const q = queries[i % queries.length];
    const s = performance.now();
    const res = catalog.queryProblems({ ...q, page: 1, pageSize: 50 });
    timings.push(performance.now() - s);
    assert.ok(res.total > 0);
  }
  timings.sort((a, b) => a - b);
  const p95 = timings[Math.floor(timings.length * 0.95)];
  const p95BudgetMs = process.env.CI ? 500 : 200;
  assert.ok(p95 < p95BudgetMs, `p95 64k query took ${p95.toFixed(2)}ms (>${p95BudgetMs}ms budget)`);
  console.log(`[64,317 Library Benchmark] cold load: ${coldMs.toFixed(1)} ms | p95 search/filter: ${p95.toFixed(2)} ms`);

  catalog.close();
});

test('64k Library: Spoiler-free FTS5 never matches hidden tags or leaks editorials; Codeforces aliases prevent double-counting', () => {
  const catalog = loadCatalog();
  const dir = makeTempDir();
  try {
    const storage = new SummitStorage(dir);
    const engine = new SummitEngine(storage, catalog);

    // 1. Spoiler-free search MUST NOT match hidden tag "chinese remainder theorem" on Codeforces:2297/D2!
    const blindTagSearch = catalog.queryProblems({ q: 'chinese remainder theorem', spoilerFree: true });
    assert.ok(!blindTagSearch.items.some((p) => p.id === 'Codeforces:2297/D2'));

    // Sanitized view hides tags and reviewPath!
    const prob2067 = catalog.getProblem('Codeforces:2067/C');
    assert.ok(prob2067.reviewPath.includes('Solutions/'));
    const safeView = sanitizeProblemForView(prob2067, { spoilerFree: true });
    assert.deepEqual(safeView.tags, []);
    assert.equal(safeView.reviewPath, null);
    assert.equal(safeView.hasEditorial, true);

    // 2. Codeforces alias mirror protection: Codeforces:1351/A <-> Codeforces:1532/A share group_key!
    assert.equal(catalog.resolveGroupKey('Codeforces:1351/A'), catalog.resolveGroupKey('Codeforces:1532/A'));
    const first = engine.recordAttempt({ problemId: 'Codeforces:1351/A', verdict: 'AC', assistanceLevel: 'none', durationSec: 300 });
    assert.equal(first.attempt.is_fresh, 1);
    assert.equal(first.attempt.is_independent, 1);

    const mirror = engine.recordAttempt({ problemId: 'Codeforces:1532/A', verdict: 'AC', assistanceLevel: 'none', durationSec: 300 });
    assert.equal(mirror.attempt.is_fresh, 0);
    assert.equal(mirror.attempt.is_independent, 0);

    storage.close();
  } finally {
    catalog.close();
    safeCleanup(dir);
  }
});

test('64k Library: Real Archived Official Contests (CF, AtCoder ABC, LeetCode Weekly) + Editorial Disclosure & Fair Mode Lock', async () => {
  const dir = makeTempDir();
  const { server, storage, catalog } = createSummitApp({ dataDir: dir });
  await new Promise((r) => server.listen(0, '127.0.0.1', r));
  const base = `http://127.0.0.1:${server.address().port}`;

  try {
    // 1. Search real archived contests across Codeforces, AtCoder ABC, and LeetCode Weekly
    const abcSearch = await (await fetch(`${base}/api/contests/archives?platform=AtCoder&q=abc350`)).json();
    assert.ok(abcSearch.contests.some((c) => c.key === 'atcoder:abc350'));

    const lcSearch = await (await fetch(`${base}/api/contests/archives?platform=LeetCode&q=532`)).json();
    assert.ok(lcSearch.contests.some((c) => c.key === 'lc:weekly-contest-532'));

    // 2. Create real AtCoder ABC350 replay -> concealed before start, exact slot order after start!
    const created = await (await fetch(`${base}/api/contests`, {
      method: 'POST', headers: { 'Content-Type': 'application/json' },
      body: JSON.stringify({ kind: 'archived_replay', archiveKey: 'atcoder:abc350' })
    })).json();
    assert.ok(created.tasks.length >= 6);
    assert.equal(created.tasks[0].concealed, true);
    assert.equal(created.scoringRule, 'atcoder_5m_penalty');

    // Start Fair Mode -> editorial unlock AND local offline library files MUST return HTTP 403!
    const started = await (await fetch(`${base}/api/contests/${created.id}/start`, { method: 'POST', body: '{}' })).json();
    assert.equal(started.status, 'running');
    assert.equal(started.tasks[0].problem.id, 'AtCoder:abc350_a');

    const edBlocked = await fetch(`${base}/api/problems/editorial`, {
      method: 'POST', headers: { 'Content-Type': 'application/json' },
      body: JSON.stringify({ problemId: 'Codeforces:2067/C' })
    });
    assert.equal(edBlocked.status, 403);

    const fileBlocked = await fetch(`${base}/library-file/Papers/Codeforces-001.html`);
    assert.equal(fileBlocked.status, 403);

    // Freeze contest -> editorial unlock now succeeds AND marks assistance = 'editorial'!
    await fetch(`${base}/api/contests/${created.id}/freeze`, { method: 'POST', body: '{}' });
    const edOk = await (await fetch(`${base}/api/problems/editorial`, {
      method: 'POST', headers: { 'Content-Type': 'application/json' },
      body: JSON.stringify({ problemId: 'Codeforces:2067/C' })
    })).json();
    assert.equal(edOk.assistanceRecorded, 'editorial');
    assert.ok(edOk.reviewPath.includes('Solutions/Codeforces-001.html'));

    const detailAfter = await (await fetch(`${base}/api/problems/detail?id=Codeforces:2067/C`)).json();
    assert.equal(detailAfter.knownAssistance, 'editorial');

    // 3. In-app offline statement extractor: works for CSES & LeetCode and STRIPS LeetCode embedded <details> hints/tags!
    const csesStmt = await (await fetch(`${base}/api/problems/statement?id=CSES:1068&spoilerFree=1`)).json();
    assert.equal(csesStmt.available, true);
    assert.equal(csesStmt.kind, 'html');
    assert.ok(csesStmt.html.includes('Weird Algorithm'));

    const lcStmt = await (await fetch(`${base}/api/problems/statement?id=LeetCode:1&spoilerFree=1`)).json();
    assert.equal(lcStmt.available, true);
    assert.ok(lcStmt.html.includes('Two Sum'));
    assert.ok(!lcStmt.html.includes('Topic tags'));
    assert.ok(!lcStmt.html.includes('Hints · open after attempting'));

    // Link-only problem reports available: false cleanly
    const ccStmt = await (await fetch(`${base}/api/problems/statement?id=CodeChef:EMPTYINT`)).json();
    assert.equal(ccStmt.available, false);
  } finally {
    await new Promise((r) => server.close(r));
    storage.close();
    catalog.close();
    safeCleanup(dir);
  }
});

test('64k Library Offline Expansion: 26,593 offline statements, separate external section, in-app editorials & Fair Mode statement isolation', async () => {
  const dir = makeTempDir();
  const { server, storage, catalog } = createSummitApp({ dataDir: dir });
  await new Promise((r) => server.listen(0, '127.0.0.1', r));
  const base = `http://127.0.0.1:${server.address().port}`;

  try {
    // 1. Inventory reflects both Summit Library (16,256) + extra public statements (10,337) = 26,593 offline + 6,555 complete offline contests
    assert.ok(catalog.inventory.offlineReadingsCount >= 26000);
    assert.ok(catalog.inventory.extraPublicStatementsCount >= 10000);
    assert.ok(catalog.inventory.offlineCompleteContestsCount >= 6500);
    assert.equal(
      catalog.inventory.offlineReadingsCount + catalog.inventory.externalOnlyCount,
      catalog.inventory.fullLibraryProblems
    );

    // 2. Scope separation: offline (default) vs external (separate section) + 100% difficulty coverage across ALL 64,317 problems!
    const missingDiff = catalog.catalogDb.prepare(
      "SELECT COUNT(*) AS c FROM problems WHERE difficulty_label = '' OR difficulty_tier = '' OR difficulty_score IS NULL"
    ).get().c;
    assert.equal(missingDiff, 0, 'Every single one of the 64,317 problems must have a difficulty tier and label');

    const offRes = await (await fetch(`${base}/api/problems?scope=offline&pageSize=20`)).json();
    assert.equal(offRes.total, catalog.inventory.offlineReadingsCount);
    assert.ok(offRes.problems.every((p) => p.hasOfflineReading === true && Boolean(p.difficultyLabel) && Boolean(p.difficultyTier)));

    // Real problem names must always appear in Problem Library (never masked as "LeetCode 1" or "Codeforces 231/A"!)
    const twoSumRes = await (await fetch(`${base}/api/problems?scope=offline&q=Two+Sum&spoilerFree=1`)).json();
    const twoSum = twoSumRes.problems.find((p) => p.id === 'LeetCode:1');
    assert.ok(twoSum, 'Expected LeetCode:1 in Two Sum search');
    assert.equal(twoSum.title, 'Two Sum');

    const cfRes = await (await fetch(`${base}/api/problems?scope=offline&platform=Codeforces&q=Team&spoilerFree=1`)).json();
    const cfTeam = cfRes.problems.find((p) => p.id === 'Codeforces:231/A');
    assert.ok(cfTeam, 'Expected Codeforces:231/A in Team search');
    assert.equal(cfTeam.title, 'Team');

    const hardRes = await (await fetch(`${base}/api/problems?scope=offline&difficulty=Hard&pageSize=20`)).json();
    assert.ok(hardRes.total > 1000);
    assert.ok(hardRes.problems.every((p) => p.difficultyTier === 'Hard'));

    const extRes = await (await fetch(`${base}/api/problems?scope=external&pageSize=20`)).json();
    assert.equal(extRes.total, catalog.inventory.externalOnlyCount);
    assert.ok(extRes.problems.every((p) => p.hasOfflineReading === false && Boolean(p.difficultyLabel)));

    // 3. Newly downloaded extra_statements serve cleanly across USACO, CodeChef, Kattis, SPOJ, and AtCoder!
    for (const pid of ['USACO:100', 'CodeChef:ARMY1N', 'Kattis:excludescoring', 'SPOJ:ABA12C', 'AtCoder:dp_a']) {
      const stmt = await (await fetch(`${base}/api/problems/statement?id=${encodeURIComponent(pid)}`)).json();
      assert.equal(stmt.available, true, `Expected offline statement for ${pid}`);
      assert.equal(stmt.kind, 'html');
      assert.ok(stmt.html.length > 60, `Expected non-trivial HTML for ${pid}`);
    }

    // 4. In-app editorial extraction returns sanitized HTML (zero external tab required)
    const edRes = await (await fetch(`${base}/api/problems/editorial`, {
      method: 'POST', headers: { 'Content-Type': 'application/json' },
      body: JSON.stringify({ problemId: 'Codeforces:2067/C' })
    })).json();
    assert.equal(edRes.assistanceRecorded, 'editorial');
    assert.ok(typeof edRes.editorialHtml === 'string' && edRes.editorialHtml.length > 50);

    // 5. Fair Mode statement isolation: active contest task allowed, unrelated problem blocked with HTTP 403!
    const created = await (await fetch(`${base}/api/contests`, {
      method: 'POST', headers: { 'Content-Type': 'application/json' },
      body: JSON.stringify({ kind: 'archived_replay', archiveKey: 'atcoder:abc350' })
    })).json();
    await fetch(`${base}/api/contests/${created.id}/start`, { method: 'POST', body: '{}' });

    const allowedStmt = await fetch(`${base}/api/problems/statement?id=AtCoder:abc350_a`);
    assert.equal(allowedStmt.status, 200);
    const allowedJson = await allowedStmt.json();
    assert.equal(allowedJson.available, true);

    const blockedStmt = await fetch(`${base}/api/problems/statement?id=CSES:1068`);
    assert.equal(blockedStmt.status, 403);
  } finally {
    await new Promise((r) => server.close(r));
    storage.close();
    catalog.close();
    safeCleanup(dir);
  }
});

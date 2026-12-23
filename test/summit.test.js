import test from 'node:test';
import assert from 'node:assert/strict';
import { mkdtempSync, rmSync, readFileSync, existsSync } from 'node:fs';
import os from 'node:os';
import path from 'node:path';
import {
  loadCatalog,
  validateAndIndexCatalog,
  CatalogValidationError,
  DEFAULT_CATALOG_PATH
} from '../src/core/catalog.js';
import { SummitStorage } from '../src/core/storage.js';
import { SummitEngine } from '../src/core/engine.js';
import {
  computeB08Trace,
  computeDelayedB08Trace,
  verifyB08TraceSubmission
} from '../src/core/b08-trace.js';
import {
  getLessonBundle,
  gradeReadinessCheck,
  unlockLessonHint,
  verifyLessonTrace,
  gradeMasteryExam
} from '../src/core/lessons.js';
import { createSummitApp } from '../src/server.js';

function makeTempDir() {
  return mkdtempSync(path.join(os.tmpdir(), 'summit2-test-'));
}

function safeCleanup(dir) {
  try {
    rmSync(dir, { recursive: true, force: true, maxRetries: 10, retryDelay: 50 });
  } catch { /* Windows WAL handle release */ }
}

const VALID_B08_EVIDENCE = {
  proofText: 'Each floor(t/p_i) is nondecreasing, lo=0 is infeasible, hi=min(p)*target is feasible, invariant (lo,hi] terminates at hi-lo=1.',
  complexityText: 'O(n log(U+1)) time and O(1) auxiliary space.',
  counterexampleText: 'periods=[2,2], target=3 jumps from 2 to 4 so exact equality fails; also narrow 32-bit min(p)*target overflows.',
  delayedStartText: 'Contribution is floor(max(0, t-d_i)/p_i), monotone in t, upper bound min(d_i + p_i*target).',
  codeEvidence: 'Compiled Factory.cpp with g++ -std=c++20 -O2; passed CheckFactory.cpp (5 boundary + 10000 differential tests).'
};

// ==================== BATCH N1: MODEL & CATALOG VALIDATION ====================
test('N1: Catalog imports all 96 modules, 1152 fields, 195 resources, 604 problems with zero solves on fresh profile', () => {
  const catalog = loadCatalog();
  assert.equal(catalog.inventory.moduleCount, 96);
  assert.equal(catalog.inventory.lessonFieldCount, 1152);
  assert.equal(catalog.inventory.resourceCount, 195);
  assert.equal(catalog.inventory.totalProblems, 604);
  assert.equal(catalog.inventory.csesCount, 400);
  assert.equal(catalog.inventory.csesSectionCount, 18);
  assert.equal(catalog.inventory.atcoderCounts['Educational DP'], 26);
  assert.equal(catalog.inventory.atcoderCounts['Library Practice'], 12);
  assert.equal(catalog.inventory.atcoderCounts['Typical 90'], 90);
  assert.equal(catalog.inventory.codeforcesCount, 76);

  const dir = makeTempDir();
  try {
    const storage = new SummitStorage(dir);
    const engine = new SummitEngine(storage, catalog);
    const report = engine.getProgressReport();
    assert.equal(report.cses.independent, 0);
    assert.equal(report.cses.unknown, 400);
    assert.equal(report.codeforces.currentOfficial, null);
    assert.equal(report.atcoder.currentOfficial, null);
    storage.close();
  } finally {
    safeCleanup(dir);
  }
});

test('N1: Importer rejects unsupported schema, duplicate IDs, cycles, absent prereqs, and stale resources', () => {
  const baseRaw = JSON.parse(readFileSync(DEFAULT_CATALOG_PATH, 'utf8'));

  assert.throws(
    () => validateAndIndexCatalog({ ...baseRaw, schema: 'summit.curriculum.99' }),
    (err) => err instanceof CatalogValidationError && err.errors.some((e) => e.includes('Unsupported curriculum schema'))
  );

  const dupMod = structuredClone(baseRaw);
  dupMod.modules.push(structuredClone(dupMod.modules[0]));
  assert.throws(() => validateAndIndexCatalog(dupMod), CatalogValidationError);

  const cyclic = structuredClone(baseRaw);
  cyclic.modules.find((m) => m.id === 'A01').prerequisites = ['A02'];
  assert.throws(
    () => validateAndIndexCatalog(cyclic),
    (err) => err instanceof CatalogValidationError && err.errors.some((e) => e.includes('Circular prerequisite'))
  );

  const missingPre = structuredClone(baseRaw);
  missingPre.modules.find((m) => m.id === 'A02').prerequisites = ['Z99'];
  assert.throws(() => validateAndIndexCatalog(missingPre), CatalogValidationError);

  const staleRes = structuredClone(baseRaw);
  staleRes.modules.find((m) => m.id === 'A01').resourceKeys.push('nonexistent_ref');
  assert.throws(() => validateAndIndexCatalog(staleRes), CatalogValidationError);

  const dupProb = structuredClone(baseRaw);
  dupProb.practice.push(structuredClone(dupProb.practice[0]));
  assert.throws(() => validateAndIndexCatalog(dupProb), CatalogValidationError);
});

// ==================== BATCH N2: B08 FOUR-ROW FIXTURE & SPOILER GUARD ====================
test('N2: Exact B08 four-row regression fixture from §16 and corrupted-result rejection', () => {
  const trace = computeB08Trace([3, 5], 4);
  assert.equal(trace.answer, '9');
  assert.equal(trace.rows.length, 4);

  const expectedFixture = [
    { step: 1, boundsBefore: '(0,12]', probe: '6', countsText: '2 + 1', decision: 'Below 4', boundsAfter: '(6,12]' },
    { step: 2, boundsBefore: '(6,12]', probe: '9', countsText: '3 + 1', decision: 'Feasible', boundsAfter: '(6,9]' },
    { step: 3, boundsBefore: '(6,9]', probe: '7', countsText: '2 + 1', decision: 'Below 4', boundsAfter: '(7,9]' },
    { step: 4, boundsBefore: '(7,9]', probe: '8', countsText: '2 + 1', decision: 'Below 4', boundsAfter: '(8,9]' }
  ];
  for (let i = 0; i < 4; i++) {
    for (const k of Object.keys(expectedFixture[i])) {
      assert.equal(trace.rows[i][k], expectedFixture[i][k]);
    }
  }

  assert.equal(computeB08Trace([7], 0).answer, '0');
  assert.equal(computeB08Trace([1000000000], 1000000000).answer, '1000000000000000000');
  assert.equal(computeB08Trace([2, 7, 11], 8).answer, '12');
  assert.equal(computeDelayedB08Trace([{ delay: 2, period: 3 }, { delay: 0, period: 5 }], 4).answer, '10');

  const corrupted = structuredClone(trace.rows);
  corrupted[1].boundsAfter = '(0,9]';
  assert.equal(verifyB08TraceSubmission(corrupted, [3, 5], 4).valid, false);

  const dir = makeTempDir();
  try {
    const catalog = loadCatalog();
    const storage = new SummitStorage(dir);
    const engine = new SummitEngine(storage, catalog);

    assert.equal(verifyLessonTrace('B08', { inputs: { periods: [3, 5], target: 4 }, rows: corrupted }, storage).verified, false);
    assert.equal(verifyLessonTrace('B08', { inputs: { periods: [3, 5], target: 4 }, rows: trace.rows }, storage).verified, true);

    const learnerView = getLessonBundle('B08', catalog, storage, engine, { authorMode: false });
    assert.equal(learnerView.authored.exam.expectedAnswer, undefined);
    assert.equal(learnerView.authored.implementation.referenceCode, null);

    const failReady = gradeReadinessCheck('B08', { b08_q1: '4', b08_q2: '2', b08_q3: 'Yes' }, storage);
    assert.equal(failReady.passed, false);
    assert.equal(failReady.results[0].repairModule, 'A04');
    assert.equal(failReady.results[1].repairModule, 'B01');
    assert.equal(gradeReadinessCheck('B08', { b08_q1: '3', b08_q2: '3', b08_q3: 'No' }, storage).passed, true);

    const badExam = gradeMasteryExam('B08', {
      answer: '11',
      ...VALID_B08_EVIDENCE,
      rubric: { model: 2, proof: 2, complexity: 2, implementation: 2, debugging: 2 }
    }, storage, engine);
    assert.equal(badExam.passed, false);

    const goodExam = gradeMasteryExam('B08', {
      answer: '12',
      ...VALID_B08_EVIDENCE,
      rubric: { model: 2, proof: 2, complexity: 2, implementation: 2, debugging: 1 }
    }, storage, engine);
    assert.equal(goodExam.passed, true);
    assert.equal(goodExam.totalScore, 9);

    const h4 = unlockLessonHint('B08', 4, catalog, storage);
    assert.equal(h4.highestHintLevel, 4);
    assert.ok(h4.referenceCode.includes('i64 earliest'));

    storage.close();
  } finally {
    safeCleanup(dir);
  }
});

// ==================== BATCH N3: HONESTY, IMPORTS, TIMER SURVIVAL & BACKUP ====================
test('N3: Assisted AC, duplicate imports, timer survival across restart, and crash-safe backup/restore', () => {
  const catalog = loadCatalog();
  const dir1 = makeTempDir();
  const dir2 = makeTempDir();
  try {
    let storage = new SummitStorage(dir1);
    let engine = new SummitEngine(storage, catalog);

    const assisted = engine.recordAttempt({
      problemId: 'CSES:1068',
      verdict: 'AC',
      assistanceLevel: 'hint_2',
      durationSec: 300,
      failedHypothesis: 'Forgot 64-bit integer for 3n+1',
      notes: '<script>alert(1)</script> safe plain text note'
    });
    assert.equal(assisted.attempt.is_independent, 0);
    assert.equal(assisted.scheduledReview.scheduleType, 'assisted');
    assert.equal(assisted.scheduledReview.intervalDays, 1);

    const imp1 = engine.importJudgeSubmissions([
      { problemId: 'CSES:1083', externalSubmissionId: 'ext-1', verdict: 'AC' },
      { problemId: 'CSES:1083', externalSubmissionId: 'ext-1', verdict: 'AC' }
    ]);
    assert.equal(imp1.inserted, 1);
    assert.equal(imp1.duplicatesSkipped, 1);

    engine.startTimer('problem', 'CSES:1094', 1800);
    storage.close();

    storage = new SummitStorage(dir1);
    engine = new SummitEngine(storage, catalog);
    assert.equal(engine.getTimer('problem', 'CSES:1094').status, 'running');

    const backup = storage.exportBackup();
    const storage2 = new SummitStorage(dir2);
    storage2.updateProfile({ display_name: 'CleanProfile' });
    assert.equal(storage2.previewRestore('{bad json').valid, false);
    assert.throws(() => storage2.restoreBackup('{bad json'));
    assert.equal(storage2.getProfile().display_name, 'CleanProfile');

    const restored = storage2.restoreBackup(backup);
    assert.equal(restored.restored, true);
    assert.equal(existsSync(restored.recoveryFile), true);
    const engine2 = new SummitEngine(storage2, catalog);
    assert.equal(engine2.getProgressReport().cses.assisted, 1);
    assert.equal(engine2.getProgressReport().cses.imported, 1);

    storage.close();
    storage2.close();
  } finally {
    safeCleanup(dir1);
    safeCleanup(dir2);
  }
});

// ==================== BATCH N4: §18 SCORING EXAMPLES (TIMED & IN-BAND) ====================
test('N4: Exact §18 scoring examples (7/10 hold, 8/10 raise, 10 reused = 0 fresh) with anchored calendar', () => {
  const catalog = loadCatalog();
  const dir = makeTempDir();
  let currentTime = new Date('2026-12-17T09:00:00.000Z');
  const advanceDays = (d) => { currentTime = new Date(currentTime.getTime() + d * 86400 * 1000); };

  try {
    const storage = new SummitStorage(dir);
    storage.updateProfile({ timezone: 'UTC' });
    const engine = new SummitEngine(storage, catalog, { nowFn: () => currentTime });
    engine.applyManualPlacement({ startingStage: 'B', practiceBand: 900 });

    // Grab 10 CF problems within [800..1000] (in-band for 900!)
    const inBand10 = catalog.problems.filter((p) => p.platform === 'Codeforces' && p.rating >= 800 && p.rating <= 1000).slice(0, 10);
    assert.equal(inBand10.length, 10);

    // 7 timely solo + 1 assisted AC + 1 Timeout + 1 WA -> 7/10 independent, 8 unique AC, HOLD!
    for (let i = 0; i < 7; i++) {
      const r = engine.recordAttempt({ problemId: inBand10[i].id, verdict: 'AC', assistanceLevel: 'none', durationSec: 600 });
      assert.equal(r.attempt.is_independent, 1);
      assert.equal(r.attempt.band_eligible, 1);
    }
    const assistedRes = engine.recordAttempt({ problemId: inBand10[7].id, verdict: 'AC', assistanceLevel: 'hint_1', durationSec: 900 });
    assert.equal(assistedRes.attempt.is_independent, 0);
    assert.equal(assistedRes.scheduledReview.dueDate, '2026-12-18');

    engine.recordAttempt({ problemId: inBand10[8].id, verdict: 'Timeout', assistanceLevel: 'none', durationSec: 1800 });
    const tenthRes = engine.recordAttempt({ problemId: inBand10[9].id, verdict: 'WA', assistanceLevel: 'none', durationSec: 1200 });
    assert.equal(tenthRes.bandEvaluation.decision, 'hold');
    assert.equal(tenthRes.bandEvaluation.independentCount, 7);
    assert.equal(tenthRes.bandEvaluation.uniqueAccepted, 8);
    assert.equal(storage.getProfile().practice_band, 900);

    // 10 reused tasks -> ZERO fresh observations!
    for (let i = 0; i < 10; i++) {
      const reuse = engine.recordAttempt({ problemId: inBand10[i].id, verdict: 'AC', assistanceLevel: 'none', durationSec: 300 });
      assert.equal(reuse.attempt.is_fresh, 0);
      assert.equal(reuse.attempt.band_eligible, 0);
    }
    assert.equal(engine.evaluateRollingCfBand().sampleSize, 0);

    // Second block at band 1100: 8/10 fresh timed in-band -> RAISE to 1200!
    engine.applyManualPlacement({ startingStage: 'B', practiceBand: 1100 });
    const inBandNext = catalog.problems.filter((p) => p.platform === 'Codeforces' && p.rating >= 1000 && p.rating <= 1200 && !inBand10.some((x) => x.id === p.id)).slice(0, 10);
    assert.equal(inBandNext.length, 10);
    let lastEval;
    advanceDays(1);
    for (let i = 0; i < 10; i++) {
      currentTime = new Date(currentTime.getTime() + 1000);
      lastEval = engine.recordAttempt({
        problemId: inBandNext[i].id,
        verdict: i < 8 ? 'AC' : 'WA',
        assistanceLevel: 'none',
        durationSec: 600
      }).bandEvaluation;
    }
    assert.equal(lastEval.decision, 'raise');
    assert.equal(storage.getProfile().practice_band, 1200);
    assert.equal(engine.getProgressReport().codeforces.currentOfficial, null);

    storage.close();
  } finally {
    safeCleanup(dir);
  }
});

// ==================== BATCH N5: CONTEST ROOM & FAIR MODE ====================
test('N5: Contest Fair Mode hides spoilers everywhere, preserves clock, flags anomaly, freezes score against late solves', async () => {
  const dir = makeTempDir();
  let currentTime = new Date('2026-12-17T10:00:00.000Z');
  const { server, storage, engine } = createSummitApp({ dataDir: dir, nowFn: () => currentTime });

  await new Promise((resolve) => server.listen(0, '127.0.0.1', resolve));
  const base = `http://127.0.0.1:${server.address().port}`;

  try {
    engine.recordAttempt({ problemId: 'CSES:1620', verdict: 'WA', durationSec: 120, notes: 'SECRET_PRIOR_NOTE' });

    const created = await (await fetch(`${base}/api/contests`, {
      method: 'POST',
      headers: { 'Content-Type': 'application/json' },
      body: JSON.stringify({ kind: 'archived_replay', archiveKey: 'cf_round_4_mini' })
    })).json();
    assert.equal(created.tasks.length, 2);
    assert.equal(created.tasks[0].concealed, true); // Concealed before start!

    const started = await (await fetch(`${base}/api/contests/${created.id}/start`, { method: 'POST', body: '{}' })).json();
    assert.equal(started.status, 'running');
    assert.equal(started.tasks[0].problem.id, 'Codeforces:4/A');
    assert.equal(started.tasks[1].problem.id, 'Codeforces:4/C');

    // Backward clock jump flags anomaly
    currentTime = new Date('2026-12-17T10:20:00.000Z');
    await fetch(`${base}/api/attempts`, {
      method: 'POST',
      headers: { 'Content-Type': 'application/json' },
      body: JSON.stringify({ problemId: 'Codeforces:4/A', verdict: 'AC', contestId: created.id, durationSec: 600 })
    });
    currentTime = new Date('2026-12-17T10:15:00.000Z');
    const anomaly = await (await fetch(`${base}/api/contests/${created.id}`)).json();
    assert.equal(anomaly.clockAnomaly, true);

    // Expire -> auto-freezes with 1 solved; late solve enters upsolving only!
    currentTime = new Date('2026-12-17T11:05:00.000Z');
    const expired = await (await fetch(`${base}/api/contests/${created.id}`)).json();
    assert.equal(expired.status, 'frozen');
    assert.equal(expired.frozenScoreboard.solvedCount, 1);

    const late = await (await fetch(`${base}/api/attempts`, {
      method: 'POST',
      headers: { 'Content-Type': 'application/json' },
      body: JSON.stringify({ problemId: 'Codeforces:4/C', verdict: 'AC', contestId: created.id, durationSec: 300 })
    })).json();
    assert.equal(late.attempt.is_upsolve, 1);
    const afterLate = await (await fetch(`${base}/api/contests/${created.id}`)).json();
    assert.equal(afterLate.frozenScoreboard.solvedCount, 1);
  } finally {
    await new Promise((resolve) => server.close(resolve));
    storage.close();
    safeCleanup(dir);
  }
});

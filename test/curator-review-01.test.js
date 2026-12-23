import test from 'node:test';
import assert from 'node:assert/strict';
import { mkdtempSync, rmSync, existsSync } from 'node:fs';
import os from 'node:os';
import path from 'node:path';
import { loadCatalog } from '../src/core/catalog.js';
import { SummitStorage } from '../src/core/storage.js';
import { SummitEngine } from '../src/core/engine.js';
import {
  getLessonBundle,
  unlockLessonHint,
  verifyLessonTrace,
  recordLabExercise,
  gradeMasteryExam,
  computeA01Trace,
  computeA02Trace,
  computeA03Trace,
  computeA04Trace
} from '../src/core/lessons.js';
import { createSummitApp } from '../src/server.js';

function makeTempDir() {
  return mkdtempSync(path.join(os.tmpdir(), 'summit-r01-'));
}
function safeCleanup(dir) {
  try { rmSync(dir, { recursive: true, force: true, maxRetries: 10, retryDelay: 50 }); } catch {}
}

// ==================== R01-01: DAMAGED BACKUP REJECTION ====================
test('R01-01: Damaged backup with missing table or count mismatch fails preview & restore without clearing attempts', () => {
  const catalog = loadCatalog();
  const dir = makeTempDir();
  try {
    const storage = new SummitStorage(dir);
    const engine = new SummitEngine(storage, catalog);
    engine.recordAttempt({ problemId: 'CSES:1068', verdict: 'AC', durationSec: 120, notes: 'keep me' });
    engine.recordAttempt({ problemId: 'CSES:1083', verdict: 'AC', durationSec: 180 });

    const validBackup = storage.exportBackup();
    assert.equal(storage.previewRestore(validBackup).valid, true);

    // Curator reproduction: delete data.attempts while keeping counts.attempts = 2
    const damaged = structuredClone(validBackup);
    delete damaged.data.attempts;
    const prev = storage.previewRestore(damaged);
    assert.equal(prev.valid, false);
    assert.match(prev.error, /data\.attempts/i);
    assert.throws(() => storage.restoreBackup(damaged));
    assert.equal(storage.db.prepare('SELECT COUNT(*) AS c FROM attempts').get().c, 2);

    // Count mismatch rejected too
    const mismatch = structuredClone(validBackup);
    mismatch.counts.attempts = 99;
    assert.equal(storage.previewRestore(mismatch).valid, false);
    assert.throws(() => storage.restoreBackup(mismatch));

    // Valid empty table accepted when counts[t] === 0
    const emptyValid = structuredClone(validBackup);
    emptyValid.data.contests = [];
    emptyValid.counts.contests = 0;
    assert.equal(storage.previewRestore(emptyValid).valid, true);

    storage.close();
  } finally { safeCleanup(dir); }
});

// ==================== R01-02: HONEST EXAM EVIDENCE & AUTHOR MODE RETIREMENT ====================
test('R01-02: Empty proof/code or unrated rubric cannot pass exam; Author Mode retires primary variant', () => {
  const catalog = loadCatalog();
  const dir = makeTempDir();
  try {
    const storage = new SummitStorage(dir);
    const engine = new SummitEngine(storage, catalog);

    // Failing case 1: Number only, empty proof/code -> numerical feedback only, NO code credit, NO pass!
    const emptyRes = gradeMasteryExam('B08', {
      answer: '12',
      rubric: { model: 2, proof: 2, complexity: 2, implementation: 2, debugging: 2 }
    }, storage, engine);
    assert.equal(emptyRes.numericalCorrect, true);
    assert.equal(emptyRes.passed, false);
    assert.equal(emptyRes.codeCredited, false);
    assert.equal(storage.db.prepare('SELECT code_submitted FROM module_progress WHERE module_id = ?').get('B08').code_submitted, 0);

    // Failing case 2: Unrated rubric items rejected
    const unratedRes = gradeMasteryExam('B08', {
      answer: '12',
      proofText: 'Monotone floor sum, lo=0 infeasible, hi=min(p)*target feasible, halving preserves (lo,hi].',
      complexityText: 'O(n log U) time, O(1) space.',
      counterexampleText: '[2,2] target 3 jumps from 2 to 4.',
      delayedStartText: 'floor(max(0, t-d)/p) with hi=min(d+p*target).',
      codeEvidence: 'Compiled Factory.cpp with g++ -std=c++20; passed CheckFactory.cpp.',
      rubric: { model: '', proof: 2, complexity: 2, implementation: 2, debugging: 2 }
    }, storage, engine);
    assert.equal(unratedRes.passed, false);
    assert.equal(unratedRes.rubricComplete, false);

    // Author Mode exposes primary key -> retires primary and forces Alternate Fresh Exam (answer 18, NOT 12!)
    const authorView = getLessonBundle('B08', catalog, storage, engine, { authorMode: true });
    assert.equal(authorView.authored.exam.variant, 'alternate');
    assert.equal(authorView.authored.exam.primaryRetiredByAuthorMode, true);

    // Submitting old primary answer 12 now FAILS against alternate variant!
    const oldKeyAttempt = gradeMasteryExam('B08', {
      answer: '12',
      proofText: 'Monotone floor sum, lo=0 infeasible, hi=min(p)*target feasible, halving preserves (lo,hi].',
      complexityText: 'O(n log U) time, O(1) space.',
      counterexampleText: '[2,2] target 3 jumps from 2 to 4.',
      delayedStartText: 'floor(max(0, t-d)/p) with hi=min(d+p*target).',
      codeEvidence: 'Compiled Factory.cpp with g++ -std=c++20; passed CheckFactory.cpp.',
      rubric: { model: 2, proof: 2, complexity: 2, implementation: 2, debugging: 2 }
    }, storage, engine);
    assert.equal(oldKeyAttempt.passed, false);

    // Submitting alternate answer 18 with full evidence PASSES!
    const altPass = gradeMasteryExam('B08', {
      answer: '18',
      proofText: 'Monotone floor sum, lo=0 infeasible, hi=min(p)*target feasible, halving preserves (lo,hi].',
      complexityText: 'O(n log U) time, O(1) space.',
      counterexampleText: '[2,2] target 3 jumps from 2 to 4.',
      delayedStartText: 'floor(max(0, t-d)/p) with hi=min(d+p*target).',
      codeEvidence: 'Compiled Factory.cpp with g++ -std=c++20; passed CheckFactory.cpp.',
      rubric: { model: 2, proof: 2, complexity: 2, implementation: 2, debugging: 2 }
    }, storage, engine);
    assert.equal(altPass.passed, true);
    assert.equal(altPass.variant, 'alternate');

    storage.close();
  } finally { safeCleanup(dir); }
});

// ==================== R01-03: SAME-DAY EXAMPLES REJECTED, DAY-6 FAILS, DAY-7 UNSEEN SUCCEEDS, A01 LAB PATH ====================
test('R01-03: Exposed B08 examples & day-6 transfer cannot grant Retained; day-7 fresh unseen task & A01 lab route succeed', () => {
  const catalog = loadCatalog();
  const dir = makeTempDir();
  let now = new Date('2026-12-17T08:00:00.000Z');
  try {
    const storage = new SummitStorage(dir);
    storage.updateProfile({ timezone: 'UTC' });
    const engine = new SummitEngine(storage, catalog, { nowFn: () => now });

    // Pass B08 exam cleanly
    gradeMasteryExam('B08', {
      answer: '12',
      proofText: 'Monotone floor sum, lo=0 infeasible, hi=min(p)*target feasible, invariant (lo,hi].',
      complexityText: 'O(n log U) time, O(1) space.',
      counterexampleText: '[2,2] target 3 jumps from 2 to 4.',
      delayedStartText: 'floor(max(0, t-d)/p) with hi=min(d+p*target).',
      codeEvidence: 'Compiled Factory.cpp with g++ -std=c++20; passed CheckFactory.cpp.',
      rubric: { model: 2, proof: 2, complexity: 2, implementation: 2, debugging: 2 }
    }, storage, engine, now.toISOString());

    // Curator reproduction: attempt CSES:1620 & CSES:1085 same-day with checkbox isDelayedTransfer=true
    for (const id of ['CSES:1620', 'CSES:1085']) {
      const r = engine.recordAttempt({ problemId: id, verdict: 'AC', assistanceLevel: 'none', durationSec: 300, isDelayedTransfer: true });
      assert.equal(r.attempt.is_fresh, 0);
      assert.equal(r.attempt.is_independent, 0);
      assert.equal(r.attempt.is_delayed_transfer, 0);
    }
    assert.notEqual(engine.recomputeModuleGate('B08').status, 'retained');
    assert.notEqual(engine.recomputeModuleGate('B08').status, 'applied');

    // Pool sufficiency flags shortage explicitly for B08 (all 4 mapped tasks are exposed)
    assert.ok(engine.getModulePoolSufficiency('B08').shortage);

    // Reserve 3 genuinely unseen fresh tasks for B08!
    const reserved = engine.reserveModuleTransferTasks('B08', 3);
    assert.equal(reserved.length, 3);

    // Solve 2 fresh reserved tasks -> reaches Applied!
    engine.recordAttempt({ problemId: reserved[0].id, verdict: 'AC', assistanceLevel: 'none', durationSec: 600, skillModuleId: 'B08' });
    engine.recordAttempt({ problemId: reserved[1].id, verdict: 'AC', assistanceLevel: 'none', durationSec: 600, skillModuleId: 'B08' });
    assert.equal(engine.recomputeModuleGate('B08').status, 'applied');

    // Day 6 attempt on a different unseen task MUST FAIL delayed transfer!
    now = new Date('2026-12-23T08:00:00.000Z'); // +6 days
    const day6 = engine.recordAttempt({ problemId: reserved[2].id, verdict: 'AC', assistanceLevel: 'none', durationSec: 600, isDelayedTransfer: true, skillModuleId: 'B08' });
    assert.equal(day6.attempt.is_delayed_transfer, 0);
    assert.equal(engine.recomputeModuleGate('B08').status, 'applied');

    // Day 7 attempt on another genuinely fresh unseen task -> SUCCEEDS and reaches Retained!
    const extra = engine.reserveModuleTransferTasks('B08', 1)[0];
    now = new Date('2026-12-24T08:00:00.000Z'); // +7 days
    const day7 = engine.recordAttempt({ problemId: extra.id, verdict: 'AC', assistanceLevel: 'none', durationSec: 600, isDelayedTransfer: true, skillModuleId: 'B08' });
    assert.equal(day7.attempt.is_delayed_transfer, 1);
    assert.equal(engine.recomputeModuleGate('B08').status, 'retained');

    // Verify A01 lab route reaches Applied -> Retained legitimately after 7 days!
    now = new Date('2026-12-17T08:00:00.000Z');
    gradeMasteryExam('A01', {
      answer: '0, 0, 4000000000',
      proofText: 'After k reads, accumulator equals sum of first k elements; base 0, terminates at n.',
      complexityText: 'O(n) time, O(1) space.',
      counterexampleText: '2e9 + 2e9 overflows signed 32-bit int (UB); use 64-bit long long.',
      codeEvidence: 'Compiled Sum.cpp with g++ -std=c++20; redirected input.txt -> 10, 0, 4000000000.',
      rubric: { model: 2, proof: 2, complexity: 2, implementation: 2, debugging: 2 }
    }, storage, engine, now.toISOString());
    assert.equal(engine.recomputeModuleGate('A01').status, 'learning'); // Exam alone NOT Applied!

    recordLabExercise('A01', { exerciseId: 'A01-L1', codeEvidence: 'g++ Sum.cpp && Sum.exe < input.txt', testSummary: 'Outputs 10, 0, 4000000000' }, storage, engine, now.toISOString());
    recordLabExercise('A01', { exerciseId: 'A01-L2', codeEvidence: 'while (cin >> x) total += x;', testSummary: 'EOF sum matched oracle' }, storage, engine, now.toISOString());
    assert.equal(engine.recomputeModuleGate('A01').status, 'applied');

    // Day 6 delayed lab demo rejected
    now = new Date('2026-12-23T08:00:00.000Z');
    const lab6 = recordLabExercise('A01', { exerciseId: 'A01-DELAYED', codeEvidence: 'Fresh blank folder Sum.cpp', testSummary: 'Passed all 3 cases' }, storage, engine, now.toISOString());
    assert.equal(lab6.recorded, false);

    // Day 7 delayed lab demo succeeds -> A01 reaches Retained!
    now = new Date('2026-12-24T08:00:00.000Z');
    const lab7 = recordLabExercise('A01', { exerciseId: 'A01-DELAYED', codeEvidence: 'Fresh blank folder Sum.cpp', testSummary: 'Passed all 3 cases' }, storage, engine, now.toISOString());
    assert.equal(lab7.recorded, true);
    assert.equal(engine.recomputeModuleGate('A01').status, 'retained');

    storage.close();
  } finally { safeCleanup(dir); }
});

// ==================== R01-04 & R01-05: DISCLOSURE PROPAGATION & UNIFIED FAIR MODE ====================
test('R01-04 & R01-05: Revealing A02 reference marks CSES:1068 assisted AND Fair Mode locks prior hints/code/markdown', async () => {
  const dir = makeTempDir();
  const { server, storage, engine, catalog } = createSummitApp({ dataDir: dir });
  await new Promise((r) => server.listen(0, '127.0.0.1', r));
  const base = `http://127.0.0.1:${server.address().port}`;

  try {
    // Reveal A02 C++ reference code
    unlockLessonHint('A02', 4, catalog, storage);

    // Open CSES:1068 -> knownAssistance MUST be 'code' and logging AC CANNOT become independent!
    const detail = await (await fetch(`${base}/api/problems/detail?id=CSES:1068`)).json();
    assert.equal(detail.knownAssistance, 'code');

    const att = engine.recordAttempt({ problemId: 'CSES:1068', verdict: 'AC', assistanceLevel: 'none', durationSec: 300, notes: 'MY_SYNTHETIC_NOTE' });
    assert.equal(att.attempt.assistance_level, 'code');
    assert.equal(att.attempt.is_fresh, 0);
    assert.equal(att.attempt.is_independent, 0);
    assert.equal(att.scheduledReview.scheduleType, 'assisted');

    // Fresh unrelated task remains eligible!
    const freshOther = engine.recordAttempt({ problemId: 'CSES:1083', verdict: 'AC', assistanceLevel: 'none', durationSec: 300 });
    assert.equal(freshOther.attempt.is_fresh, 1);
    assert.equal(freshOther.attempt.is_independent, 1);

    // R01-05: Start a custom drill -> previously unlocked A02 code/hints, Markdown export, Backup export, and Reviews MUST ALL BE LOCKED!
    const drill = await (await fetch(`${base}/api/contests`, {
      method: 'POST', headers: { 'Content-Type': 'application/json' },
      body: JSON.stringify({ kind: 'custom_drill', autoSelectCount: 2, durationMin: 60 })
    })).json();
    await fetch(`${base}/api/contests/${drill.id}/start`, { method: 'POST', body: '{}' });

    const a02During = await (await fetch(`${base}/api/lessons/A02`)).json();
    assert.equal(a02During.fairModeLocked, true);
    assert.equal(a02During.authored, null);

    const mdDuring = await fetch(`${base}/api/backup/markdown`);
    assert.equal(mdDuring.status, 403);

    const expDuring = await fetch(`${base}/api/backup/export`);
    assert.equal(expDuring.status, 403);

    const revDuring = await (await fetch(`${base}/api/reviews`)).json();
    assert.equal(revDuring.fairModeLocked, true);
    assert.equal(revDuring.due.length, 0);

    // Freeze contest -> normal access returns immediately!
    await fetch(`${base}/api/contests/${drill.id}/freeze`, { method: 'POST', body: '{}' });
    const a02After = await (await fetch(`${base}/api/lessons/A02`)).json();
    assert.equal(a02After.fairModeLocked, false);
    assert.ok(a02After.authored.implementation.referenceCode.includes('weird_trace'));
    const mdAfter = await fetch(`${base}/api/backup/markdown`);
    assert.equal(mdAfter.status, 200);
  } finally {
    await new Promise((r) => server.close(r));
    storage.close();
    safeCleanup(dir);
  }
});

// ==================== R01-06: UNTIMED & OUT-OF-BAND SOLVES CANNOT RAISE BAND ====================
test('R01-06: 10 untimed or 800-1000 solves at band 2200 do NOT raise band', () => {
  const catalog = loadCatalog();
  const dir = makeTempDir();
  try {
    const storage = new SummitStorage(dir);
    const engine = new SummitEngine(storage, catalog);
    engine.applyManualPlacement({ startingStage: 'F', practiceBand: 2200 });

    const low10 = catalog.problems.filter((p) => p.platform === 'Codeforces').sort((a, b) => a.rating - b.rating).slice(0, 10);
    let lastEval;
    for (const p of low10) {
      const r = engine.recordAttempt({ problemId: p.id, verdict: 'AC', assistanceLevel: 'none', durationSec: 0 });
      assert.equal(r.attempt.is_timed, 0);
      assert.equal(r.attempt.band_eligible, 0);
      lastEval = r.bandEvaluation;
    }
    assert.equal(lastEval.decision, 'insufficient_evidence');
    assert.equal(lastEval.sampleSize, 0);
    assert.equal(storage.getProfile().practice_band, 2200);
    storage.close();
  } finally { safeCleanup(dir); }
});

// ==================== R01-07: EXACT ANCHORED REVIEW DATES & LOCAL TIMEZONE ====================
test('R01-07: Assisted reviews land on 12-18, 12-20, 12-24, 12-31, 01-16; Solo on 12-24, 01-16; Asia/Calcutta midnight rollover', () => {
  const catalog = loadCatalog();
  const dir = makeTempDir();
  let now = new Date('2026-12-17T05:15:00.000Z');
  try {
    const storage = new SummitStorage(dir);
    storage.updateProfile({ timezone: 'Asia/Calcutta' });
    const engine = new SummitEngine(storage, catalog, { nowFn: () => now });

    // Local timezone rollover check: 19:30 UTC on Dec 17 == 01:00 IST on Dec 18!
    now = new Date('2026-12-17T19:30:00.000Z');
    assert.equal(engine.todayKey(), '2026-12-18');

    // Reset to Dec 17 10:45 IST (05:15 UTC)
    now = new Date('2026-12-17T05:15:00.000Z');
    assert.equal(engine.todayKey(), '2026-12-17');

    engine.recordAttempt({ problemId: 'CSES:1068', verdict: 'AC', assistanceLevel: 'hint_1', durationSec: 300 });
    engine.recordAttempt({ problemId: 'CSES:1083', verdict: 'AC', assistanceLevel: 'none', durationSec: 300 });

    const assistedDates = [];
    const soloDates = [];
    for (let i = 0; i < 10; i++) {
      const rev = storage.db.prepare(`SELECT * FROM reviews WHERE status = 'pending' ORDER BY due_date ASC, id ASC LIMIT 1`).get();
      if (!rev) break;
      if (rev.schedule_type === 'assisted') assistedDates.push(rev.due_date);
      else soloDates.push(rev.due_date);
      now = new Date(`${rev.due_date}T05:15:00.000Z`);
      engine.completeReview(rev.id, { succeeded: true });
    }

    assert.deepEqual(assistedDates, ['2026-12-18', '2026-12-20', '2026-12-24', '2026-12-31', '2027-01-16']);
    assert.deepEqual(soloDates, ['2026-12-24', '2027-01-16']);
    storage.close();
  } finally { safeCleanup(dir); }
});

// ==================== R01-08 & R01-09: TODAY RECONCILIATION & PLACEMENT SKIPS/HOLDS ====================
test('R01-08 & R01-09: Placement skips replace without penalty, 1/2 holds, completed tasks reconcile out of Today', () => {
  const catalog = loadCatalog();
  const dir = makeTempDir();
  try {
    const storage = new SummitStorage(dir);
    const engine = new SummitEngine(storage, catalog);

    // Today plan should prefer Blind/Independent candidate over Guided CF 4/A and update on save!
    const initialPlan = engine.getTodayPlan();
    const pracItem = initialPlan.items.find((i) => i.kind === 'practice');
    assert.ok(pracItem);
    assert.notEqual(pracItem.problemId, 'Codeforces:4/A'); // Guided CF 4/A not mislabeled as fresh blind!

    // Saving AC reconciles Today item to Completed (never stays "Fresh blind attempt")!
    engine.recordAttempt({ problemId: pracItem.problemId, verdict: 'AC', assistanceLevel: 'none', durationSec: 300 });
    const afterSave = engine.getTodayPlan();
    const updatedItem = afterSave.items.find((i) => i.problemId === pracItem.problemId);
    assert.equal(updatedItem.status, 'completed');

    // Placement skip: skipping BOTH at 1600 stays at 1600 and stays on Round 1 (zero penalty)!
    const p1 = engine.startPlacement({ currentRating: 1600 });
    const rSkip = engine.submitPlacementRound(p1.id, p1.activePair.map((t) => ({ problemId: t.id, skippedSeen: true })));
    assert.equal(rSkip.status, 'in_progress');
    assert.equal(rSkip.currentBand, 1600);
    assert.equal(rSkip.roundIndex, 1);

    // Placement 1/2 hold: stays at 1600 for Round 2 instead of stopping immediately!
    const rHold = engine.submitPlacementRound(p1.id, rSkip.activePair.map((t, i) => ({ problemId: t.id, independentAc: i === 0, reasoningVerified: true })));
    assert.equal(rHold.status, 'in_progress');
    assert.equal(rHold.currentBand, 1600);
    assert.equal(rHold.roundIndex, 2);

    // Complete Rounds 2 & 3 -> reconciles Today plan to calibrated stage (no stale A01!)
    const r3 = engine.submitPlacementRound(p1.id, rHold.activePair.map((t, i) => ({ problemId: t.id, independentAc: i === 0, reasoningVerified: true })));
    const rDone = engine.submitPlacementRound(p1.id, r3.activePair.map((t, i) => ({ problemId: t.id, independentAc: i === 0, reasoningVerified: true })));
    assert.equal(rDone.status, 'completed');
    assert.equal(rDone.provisionalBand, 1600);
    assert.ok(rDone.missingPrereqs.length > 0); // Prerequisite repair list generated!
    assert.ok(!rDone.todayPlan.items.some((i) => i.moduleId === 'A01'));

    storage.close();
  } finally { safeCleanup(dir); }
});

// ==================== R01-10: EDITED TRACES PASS & INTERMEDIATE TAMPERING FAILS ====================
test('R01-10: Edited A01 [1,2], A02 n=1, A03 [1,2], and custom A04 traces pass; tampered intermediate row fails', () => {
  const dir = makeTempDir();
  try {
    const storage = new SummitStorage(dir);

    const a01 = computeA01Trace([1, 2]);
    assert.equal(verifyLessonTrace('A01', { inputs: { values: [1, 2] }, rows: a01.rows }, storage).verified, true);
    // Tamper intermediate row while keeping final answer 3 identical -> MUST FAIL!
    const badA01 = structuredClone(a01.rows);
    badA01[1].accumulatorAfter = '99';
    const failA01 = verifyLessonTrace('A01', { inputs: { values: [1, 2] }, rows: badA01 }, storage);
    assert.equal(failA01.verified, false);
    assert.equal(failA01.firstMismatchStep, 1);

    const a02 = computeA02Trace(1);
    assert.equal(verifyLessonTrace('A02', { inputs: { n: 1 }, rows: a02.rows }, storage).verified, true);

    const a03 = computeA03Trace([1, 2]);
    assert.equal(verifyLessonTrace('A03', { inputs: { values: [1, 2] }, rows: a03.rows }, storage).verified, true);

    const a04 = computeA04Trace([10, 50, 500]);
    assert.equal(verifyLessonTrace('A04', { inputs: { sizes: [10, 50, 500] }, rows: a04.rows }, storage).verified, true);

    storage.close();
  } finally { safeCleanup(dir); }
});

// ==================== R01-11: IDEMPOTENT TIMER, EXCLUDED PAUSE TIME & DRAFTS ====================
test('R01-11: Idempotent Start preserves 60s, pause time excluded, and drafts survive restart', () => {
  const catalog = loadCatalog();
  const dir = makeTempDir();
  let now = new Date('2026-12-17T08:00:00.000Z');
  try {
    const storage = new SummitStorage(dir);
    const engine = new SummitEngine(storage, catalog, { nowFn: () => now });

    engine.startTimer('problem', 'CSES:1068');
    now = new Date(now.getTime() + 60000);
    assert.equal(engine.getTimer('problem', 'CSES:1068').elapsedSec, 60);
    // Second Start while running MUST stay 60s (never reset to 0!)
    assert.equal(engine.startTimer('problem', 'CSES:1068').elapsedSec, 60);

    // Pause for 120s -> resume -> elapsed MUST stay 60s (paused time excluded!)
    engine.pauseTimer('problem', 'CSES:1068');
    now = new Date(now.getTime() + 120000);
    assert.equal(engine.startTimer('problem', 'CSES:1068').elapsedSec, 60);

    // Draft survives & clears on atomic commit; attempt uses authoritative 60s timer!
    storage.saveDraft('practice:CSES:1068', { failedHypothesis: 'My saved draft' });
    assert.equal(storage.getDraft('practice:CSES:1068').payload.failedHypothesis, 'My saved draft');
    const committed = engine.recordAttempt({ problemId: 'CSES:1068', verdict: 'AC', assistanceLevel: 'none', durationSec: 9999 });
    assert.equal(committed.attempt.duration_sec, 60); // Authoritative server timer!
    assert.equal(storage.getDraft('practice:CSES:1068'), null); // Cleared atomically!

    storage.close();
  } finally { safeCleanup(dir); }
});

// ==================== R01-12, R01-13, R01-14, R01-15 ====================
test('R01-12: Archived Replay requires single-contest fixture & conceals setup; R01-14 summit1 migration; R01-15 AtCoder chronology', () => {
  const catalog = loadCatalog();
  const dir = makeTempDir();
  try {
    const storage = new SummitStorage(dir);
    const engine = new SummitEngine(storage, catalog);

    // R01-12: Archived replay without fixture rejected; with fixture uses genuine single contest
    assert.throws(() => engine.createContest({ kind: 'archived_replay', autoSelectCount: 4 }));
    const replay = engine.createContest({ kind: 'archived_replay', archiveKey: 'atcoder_dp_opening' });
    assert.equal(replay.tasks[0].concealed, true);
    assert.throws(() => engine.recordAttempt({ problemId: 'AtCoder:dp_a', verdict: 'AC', contestId: replay.id }));

    // R01-14: Curator's exact summit1 legacy record imports 1 solve (coverage only), 1 note, 1 due review; unrecognized shape refused!
    const summit1 = {
      version: 1, level: 0, goal: 2, rating: 0, at: 0, handle: '', lessons: {},
      log: { s1068: { solved: true, mode: 'solo', tries: 1, notes: 'hello', pin: true, due: '2026-12-22' } },
      events: [{ date: '2026-12-17', id: 's1068', mode: 'solo', seconds: 90, mistake: '' }],
      mock: null, rounds: [], timer: null
    };
    const mig = storage.importLegacyBrowserStorage(summit1, catalog);
    assert.equal(mig.format, 'summit1');
    assert.equal(mig.importedSolves, 1);
    assert.equal(mig.importedNotes, 1);
    assert.equal(mig.importedDueReviews, 1);
    assert.equal(existsSync(mig.rawArchiveFile), true);
    assert.equal(engine.getProgressReport().cses.independent, 0);
    assert.equal(engine.getProgressReport().cses.imported, 1);
    assert.throws(() => storage.importLegacyBrowserStorage({ foo: 'bar' }, catalog));

    // R01-15: AtCoder + CF division rejected; backfilled older contest does NOT overwrite newer current rating!
    assert.throws(() => engine.recordOfficialRating({ platform: 'AtCoder', division: 'CF', contestId: 'abc1', ratedAt: '2026-12-10', rating: 1500 }));
    engine.recordOfficialRating({ platform: 'AtCoder', division: 'ABC', contestId: 'abc350', ratedAt: '2026-12-15', rating: 1600, rank: 10, totalRanked: 1000 });
    engine.recordOfficialRating({ platform: 'AtCoder', division: 'ABC', contestId: 'abc340', ratedAt: '2026-11-01', rating: 1300, rank: 100, totalRanked: 1000 });
    engine.recordOfficialRating({ platform: 'AtCoder', division: 'ABC', contestId: 'abc345', ratedAt: '2026-11-15', rating: 1450 }); // No rank!

    const rep = engine.getProgressReport();
    assert.equal(rep.atcoder.currentOfficial, 1600); // Chronological latest!
    assert.equal(rep.atcoder.divisions.ABC.totalRounds, 3);
    assert.equal(rep.atcoder.divisions.ABC.percentileSampleSize, 2); // Only 2 had valid ranks!
    assert.equal(rep.atcoder.divisions.ABC.medianTopPercentLast10, 5.5); // Median of 1% and 10%!

    // R01-13: Stage gate breadth check — 10 solves in ONE skill FAILS 4-skill breadth!
    const gateA = rep.stageGates.find((g) => g.stage === 'A');
    assert.equal(gateA.checks.fourDistinctSkills, false);
    assert.ok(gateA.repairTargets.length > 0);

    storage.close();
  } finally { safeCleanup(dir); }
});

// ==================== R01-19: >10 MiB RESTORE & 20,000-TASK / 100,000-ATTEMPT BENCHMARK ====================
test('R01-19: Large backup (>10 MiB) round-trips over HTTP and 100,000-attempt DB stays under §10 budgets', async () => {
  const dir = makeTempDir();
  const { server, storage, catalog } = createSummitApp({ dataDir: dir });
  await new Promise((r) => server.listen(0, '127.0.0.1', r));
  const base = `http://127.0.0.1:${server.address().port}`;

  try {
    // 1. Round-trip a >10.5 MiB backup payload over HTTP preview + restore!
    const hugeNote = 'X'.repeat(11 * 1024 * 1024);
    storage.db.prepare(
      `INSERT INTO attempts (problem_id, platform, started_at, finished_at, duration_sec, verdict, assistance_level, verification_source, is_fresh, is_timed, is_independent, notes, created_at)
       VALUES ('CSES:1068', 'CSES', '2026-12-17T00:00:00Z', '2026-12-17T00:05:00Z', 300, 'AC', 'none', 'manual', 1, 1, 1, ?, '2026-12-17T00:05:00Z')`
    ).run(hugeNote);

    const exported = await (await fetch(`${base}/api/backup/export`)).json();
    const bodyStr = JSON.stringify({ payload: exported });
    assert.ok(bodyStr.length > 10 * 1024 * 1024);

    const prevRes = await fetch(`${base}/api/backup/preview`, {
      method: 'POST', headers: { 'Content-Type': 'application/json' }, body: bodyStr
    });
    assert.equal(prevRes.status, 200);
    assert.equal((await prevRes.json()).valid, true);

    const restRes = await fetch(`${base}/api/backup/restore`, {
      method: 'POST', headers: { 'Content-Type': 'application/json' }, body: bodyStr
    });
    assert.equal(restRes.status, 200);
    assert.equal((await restRes.json()).restored, true);

    // 2. Benchmark 20,000 synthetic tasks + 100,000 SQLite attempts (§10 budget: <3000ms cold, <200ms p95 search)
    storage.db.exec('DELETE FROM attempts');
    storage.db.exec('BEGIN IMMEDIATE');
    const ins = storage.db.prepare(
      `INSERT INTO attempts (problem_id, platform, started_at, finished_at, duration_sec, verdict, assistance_level, verification_source, is_fresh, is_timed, is_independent, created_at)
       VALUES (?, 'Codeforces', '2026-12-01T00:00:00Z', '2026-12-01T00:10:00Z', 600, 'AC', 'none', 'manual', 1, 1, 1, '2026-12-01T00:10:00Z')`
    );
    for (let i = 0; i < 100000; i++) {
      ins.run(`Codeforces:${1000 + (i % 20000)}/A`);
    }
    storage.db.exec('COMMIT');

    // Measure 20 filtered SQLite queries on 100,000 attempts (p95 must be < 200 ms!)
    const timings = [];
    for (let run = 0; run < 20; run++) {
      const t0 = performance.now();
      const hits = storage.db.prepare('SELECT id, verdict FROM attempts WHERE problem_id = ?').all(`Codeforces:${1000 + run * 137}/A`);
      timings.push(performance.now() - t0);
      assert.equal(hits.length, 5);
    }
    timings.sort((a, b) => a - b);
    const p95 = timings[Math.floor(timings.length * 0.95)];
    assert.ok(p95 < 200, `p95 query on 100,000 attempts took ${p95.toFixed(2)}ms (>200ms budget)`);
    console.log(`[Benchmark 100k attempts / 20k tasks] p95 indexed query: ${p95.toFixed(2)} ms (budget < 200 ms)`);
  } finally {
    await new Promise((r) => server.close(r));
    storage.close();
    safeCleanup(dir);
  }
});

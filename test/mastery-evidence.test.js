import test from 'node:test';
import assert from 'node:assert/strict';
import { mkdtempSync, rmSync } from 'node:fs';
import os from 'node:os';
import path from 'node:path';
import { loadCatalog } from '../src/core/catalog.js';
import { loadLearn } from '../src/core/learn.js';
import { SummitStorage } from '../src/core/storage.js';
import { SummitEngine } from '../src/core/engine.js';
import { gradeMasteryExam, getLessonBundle } from '../src/core/lessons.js';
import { getMasteryExam, nextExamVariant } from '../src/core/mastery-exams.js';
import { validEvidence } from './mastery-helpers.js';

const catalog = loadCatalog();
const FULL = { model: 2, proof: 2, complexity: 2, implementation: 2, debugging: 2 };

async function withEngine(run, options = {}) {
  const dir = mkdtempSync(path.join(os.tmpdir(), 'summit2-mastery-'));
  const clock = { now: new Date('2026-12-17T08:00:00.000Z') };
  let storage = new SummitStorage(dir);
  storage.updateProfile({ timezone: 'UTC' });
  const make = () => new SummitEngine(storage, catalog, { nowFn: () => clock.now, ...options });
  const reopen = () => { storage.close(); storage = new SummitStorage(dir); return { storage, engine: make() }; };
  try {
    await run({ storage, engine: make(), clock, reopen });
  } finally {
    storage.close();
    rmSync(dir, { recursive: true, force: true, maxRetries: 10, retryDelay: 50 });
  }
}
const solve = (engine, problemId, extra = {}) =>
  engine.recordAttempt({ problemId, verdict: 'AC', assistanceLevel: 'none', durationSec: 600, skillModuleId: 'B08', ...extra });

test('R02-03: filler text and forged marks cannot pass; the failed exam is replaced', () => withEngine(async ({ storage, engine }) => {
  const filler = 'Evidence was not provided.';
  const res = await gradeMasteryExam('B08', {
    variant: 'primary', answer: '12', proof: filler, delayed: filler, debugging: filler, time: filler, space: filler, code: filler,
    rubric: FULL, totalScore: 10, passed: true
  }, storage, engine);
  assert.equal(res.passed, false);
  assert.equal(res.totalScore, 0);
  assert.equal(res.gate.examPassed, false);
  assert.equal(getLessonBundle('B08', catalog, storage, engine).authored.exam.variant, 'alternate');
}));

test('R02-03: a right number with an invalid certificate, witness or program does not pass', () => withEngine(async ({ storage, engine }) => {
  const passTests = (code, tests) => ({ compileOk: true, status: 'AC', passed: tests.length, total: tests.length, results: [] });
  let variant = 'primary';
  const attempt = async (change, runTests = passTests) => {
    const base = getMasteryExam('B08', variant);
    assert.ok(base);
    const good = variant === 'primary' || variant === 'alternate' ? validEvidence('B08', variant) : { ...validEvidence('B08'), variant, answer: base.expectedAnswer };
    const res = await gradeMasteryExam('B08', { ...good, ...change }, storage, engine, undefined, runTests);
    assert.equal(res.passed, false);
    variant = nextExamVariant(variant);
    return Object.fromEntries(res.checks.map((c) => [c.dim, c.marks]));
  };
  assert.equal((await attempt({ proof: '8 8 16' })).proof, 0);
  const wrongProgram = (await attempt({}, (code, tests) => ({ compileOk: true, status: 'PARTIAL', passed: 1, total: tests.length, results: [{ status: 'AC' }, { status: 'WA' }] })));
  assert.equal(wrongProgram.implementation, 1);
  assert.equal((await attempt({ debugging: '2 3' })).debugging, 0);
}));

test('R02-03: a valid exam passes once, survives a restart and a failed retake', () => withEngine(async ({ storage, engine, clock, reopen }) => {
  const first = await gradeMasteryExam('B08', validEvidence('B08'), storage, engine, clock.now.toISOString());
  assert.equal(first.passed, true, JSON.stringify(first.checks));
  assert.equal(first.totalScore, 10);
  const next = reopen();
  clock.now = new Date('2026-12-18T08:00:00.000Z');
  const retake = await gradeMasteryExam('B08', { ...validEvidence('B08'), answer: '11' }, next.storage, next.engine, clock.now.toISOString());
  assert.equal(retake.passed, false);
  assert.equal(retake.gate.examPassed, true);
  const row = next.storage.db.prepare('SELECT exam_score, exam_rubric_json FROM module_progress WHERE module_id = ?').get('B08');
  assert.equal(row.exam_score, 10);
  assert.equal(JSON.parse(row.exam_rubric_json).passedAt, '2026-12-17T08:00:00.000Z');
}));

test('R02-03: every exam accepts its own correct evidence with the real compiler', () => withEngine(async ({ storage, engine }) => {
  for (const id of ['A01', 'A02', 'A03', 'A04']) {
    for (const variant of ['primary', 'alternate']) {
      storage.db.prepare('UPDATE module_progress SET exam_variant = ? WHERE module_id = ?').run(variant, id);
      if (variant === 'alternate') storage.db.prepare('UPDATE module_progress SET exam_passed = 0 WHERE module_id = ?').run(id);
      const res = await gradeMasteryExam(id, validEvidence(id, variant), storage, engine);
      assert.equal(res.totalScore, 10, `${id} ${variant} ${JSON.stringify(res.checks)}`);
    }
  }
}));

test('R02-04: unrelated tasks and a zero delay cannot certify retention', () => withEngine(async ({ storage, engine, clock }) => {
  await gradeMasteryExam('B08', validEvidence('B08'), storage, engine, clock.now.toISOString());
  for (const id of ['Codeforces:118/A', 'Codeforces:58/A']) solve(engine, id);
  assert.equal(engine.recomputeModuleGate('B08').freshIndepCount, 0);
  clock.now = new Date('2026-12-24T08:00:00.000Z');
  assert.equal(solve(engine, 'Codeforces:122/A', { isDelayedTransfer: true }).attempt.is_delayed_transfer, 0);
  assert.equal(engine.recomputeModuleGate('B08').status, 'learning');

  // Relevant tasks: the module becomes Applied now, so a third solve at the same moment is too early
  const [a, b, c, d] = engine.reserveModuleTransferTasks('B08', 4).map((p) => p.id);
  assert.ok(d);
  solve(engine, a);
  solve(engine, b);
  assert.equal(engine.recomputeModuleGate('B08').status, 'applied');
  assert.equal(solve(engine, c, { isDelayedTransfer: true }).attempt.is_delayed_transfer, 0);
  assert.equal(engine.recomputeModuleGate('B08').status, 'applied');

  clock.now = new Date('2026-12-31T07:59:59.000Z');
  assert.match(engine.checkRetentionDelay('B08', clock.now.toISOString()).reason, /less than 7 full days/);
  clock.now = new Date('2026-12-31T08:00:00.000Z');
  assert.equal(solve(engine, d, { isDelayedTransfer: true }).attempt.is_delayed_transfer, 1);
  assert.equal(engine.recomputeModuleGate('B08').status, 'retained');
}));

test('R02-04: reserved tasks come from the Learn topics that teach the module', () => {
  const learn = loadLearn();
  if (!learn.available) return;
  return withEngine(async ({ engine }) => {
    const taught = new Set(learn.moduleProblemIds('B08'));
    assert.ok(taught.size >= 10);
    const reserved = engine.reserveModuleTransferTasks('B08', 3);
    assert.equal(reserved.length, 3);
    for (const p of reserved) assert.ok(taught.has(p.id), p.id);
    // An exhausted pool returns fewer tasks instead of unrelated ones
    const rest = engine.reserveModuleTransferTasks('B08', 500);
    assert.ok(rest.length < taught.size);
    assert.equal(engine.reserveModuleTransferTasks('B08', 3).length, 0);
  }, { learnTasks: (id) => learn.moduleProblemIds(id) });
});

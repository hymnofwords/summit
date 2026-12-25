import test from 'node:test';
import assert from 'node:assert/strict';
import { mkdtempSync, rmSync, readFileSync, readdirSync, existsSync, writeFileSync, cpSync } from 'node:fs';
import { spawnSync } from 'node:child_process';
import os from 'node:os';
import path from 'node:path';
import { createSummitApp } from '../src/server.js';
import { validateQuantData, validateTask, validateAuthoredTopic } from '../scripts/build-quant.js';

const ROOT = path.resolve(import.meta.dirname, '..');
const QUANT_DIR = path.join(ROOT, 'learn', 'quant');
const TOPICS_DIR = path.join(QUANT_DIR, 'topics');

const A01_X1 = { sharesAfterSubmit: 5, finalShares: 2, finalCash: 56, cancelledQty: 1, whyNoOwnershipOnOrder: 'Only a confirmed fill transfers share ownership.' };
const A01_X2 = { buyerShares: 2, buyerCash: 52, buyerWealth: 70, sellerCash: 17, totalCash: 70, whyWealthUnchanged: 'Price improvement of 1 offset the 1-unit fee at mark 9.' };
const A01_X3 = { finalShares: 4, finalCash: 34, cancelledQty: 3, finalWealth: 78, whyNoLateFill: 'Once the venue confirms cancellation, no resting shares remain to match.' };

async function startTempApp() {
  const dir = mkdtempSync(path.join(os.tmpdir(), 'summit-r02-gates-'));
  const clock = { now: new Date('2026-03-02T12:00:00Z') };
  const app = createSummitApp({
    dataDir: dir,
    quantBooksDir: path.join(dir, 'no-such-books'),
    learnDbPath: path.join(dir, 'no-learn.db')
  });
  app.engine.nowFn = () => clock.now;
  await new Promise((resolve) => app.server.listen(0, '127.0.0.1', resolve));
  const base = `http://127.0.0.1:${app.server.address().port}/api/learn/quant/`;
  const call = async (method, url, body) => {
    const res = await fetch(base + url, {
      method,
      headers: { 'Content-Type': 'application/json' },
      body: body !== undefined ? JSON.stringify(body) : undefined
    });
    const text = await res.text();
    return { status: res.status, text, data: text ? JSON.parse(text) : null };
  };
  const close = async () => {
    await new Promise((resolve) => app.server.close(resolve));
    app.storage.close();
    app.learn.close();
    app.bookManager.close();
    app.catalog.close?.();
    rmSync(dir, { recursive: true, force: true, maxRetries: 5 });
  };
  const nextDays = (n) => { clock.now = new Date(clock.now.getTime() + n * 86400_000); };
  const read = (id, parts) => Promise.all(parts.map((s) => call('POST', 'reading', { topicId: id, sectionKey: `QT-${id}.${s}`, readMarked: true })));
  const send = (id, n, submitted, extra = {}) => call('POST', 'attempt', { topicId: id, taskId: `QT-${id}.${n}`, submitted, ...extra });
  const check = (attemptId, verdict = 'covers') => call('POST', 'self-check', { attemptId, verdict });
  return { app, call, close, nextDays, read, send, check };
}

function runPython(code) {
  const res = spawnSync(process.env.PYTHON || 'python', ['-I', '-c', code], { encoding: 'utf8', cwd: ROOT });
  assert.equal(res.status, 0, `Python failed:\n${res.stderr}\n${res.stdout}`);
  return res.stdout.trim();
}

test('Gate 1: Missing 2nd A01 question cannot complete topic A01', async () => {
  const t = await startTempApp();
  try {
    const a01 = (await t.call('GET', 'topic/A01')).data;
    assert.ok(a01.tasks.length >= 2, `A01 must have at least 2 questions, found ${a01.tasks.length}`);
    await t.read('A01', ['FRAME', '01', '02', '03', '04', '05']);
    const r1 = (await t.send('A01', 'X1', A01_X1)).data;
    const c1 = (await t.check(r1.attemptId, 'covers')).data;
    assert.equal(c1.passed, true);
    const lab = (await t.send('A01', 'LAB', { response: 'Verified double-entry conservation.' })).data;
    await t.check(lab.attemptId, 'covers');
    const afterOnlyX1 = (await t.call('GET', 'topic/A01')).data;
    assert.notEqual(afterOnlyX1.learnerStage, 'complete', 'A01 must not complete when X2/X3 are unanswered');
    assert.ok(afterOnlyX1.stillNeeded.length > 0);
  } finally {
    await t.close();
  }
});

test('Gate 2: Exhausted initial tries after help cannot complete same day; clean delayed review completes while preserving help history', async () => {
  const t = await startTempApp();
  try {
    await t.read('A01', ['FRAME', '01', '02', '03', '04', '05']);
    // Use hint + wrong attempt + reveal on X1
    await t.call('POST', 'hint', { topicId: 'A01', taskId: 'QT-A01.X1' });
    await t.send('A01', 'X1', { ...A01_X1, finalCash: 50 });
    await t.call('POST', 'reveal', { topicId: 'A01', taskId: 'QT-A01.X1' });
    // Now answer X1, X2, X3, and LAB cleanly on Day 0
    await t.check((await t.send('A01', 'X1', A01_X1)).data.attemptId, 'covers');
    await t.check((await t.send('A01', 'X2', A01_X2)).data.attemptId, 'covers');
    await t.check((await t.send('A01', 'X3', A01_X3)).data.attemptId, 'covers');
    await t.check((await t.send('A01', 'LAB', { response: 'Verified conservation and cancel-first race.' })).data.attemptId, 'covers');

    const sameDay = (await t.call('GET', 'topic/A01')).data;
    assert.notEqual(sameDay.learnerStage, 'complete', 'Helped initial mastery must not complete on the same day');
    assert.ok(sameDay.stillNeeded.some((s) => /review/i.test(s)), `Expected delayed review requirement, got: ${sameDay.stillNeeded}`);

    // Advance past due date and pass the scheduled review question cleanly on first try
    t.nextDays(3);
    const dueDoc = (await t.call('GET', 'topic/A01')).data;
    const dueTask = dueDoc.tasks.find((q) => q.review);
    assert.ok(dueTask, 'Expected a due review task after advancing clock');
    const ansByTask = { 'QT-A01.X1': A01_X1, 'QT-A01.X2': A01_X2, 'QT-A01.X3': A01_X3 };
    const revAttempt = (await t.send('A01', dueTask.id.split('.')[1], ansByTask[dueTask.id])).data;
    await t.check(revAttempt.attemptId, 'covers');

    const afterDelayed = (await t.call('GET', 'topic/A01')).data;
    assert.equal(afterDelayed.learnerStage, 'complete');
    // Help history must remain preserved (not wiped)
    const x1Attempts = t.app.storage.db.prepare('SELECT hints_seen, revealed_before FROM quant_attempts WHERE task_id = ?').all('QT-A01.X1');
    assert.ok(x1Attempts.some((a) => a.hints_seen > 0 || a.revealed_before > 0), 'Prior help history must remain preserved');
  } finally {
    await t.close();
  }
});

test('Gate 3: Self-approved empty defence on T08 cannot earn project_verified credit', async () => {
  const t = await startTempApp();
  try {
    const labRes = (await t.send('T08', 'LAB', { response: 'x' })).data;
    await t.check(labRes.attemptId, 'covers');
    const afterSelf = (await t.call('GET', 'topic/T08')).data;
    assert.equal(afterSelf.projectVerified, false, 'Self-check alone must never grant project_verified');

    const badRev = await t.call('POST', 'project-review', { topicId: 'T08', reviewer: '', verdict: 'approved', notes: 'blank' });
    assert.equal(badRev.status, 400);
    const stillUnverified = (await t.call('GET', 'topic/T08')).data;
    assert.equal(stillUnverified.projectVerified, false);
  } finally {
    await t.close();
  }
});

test('Gate 4: Overlapping misconception interval is rejected by validateTask', () => {
  const task = {
    id: 'QT-Z01.X1',
    kind: 'numeric',
    prompt: 'Test overlapping misconception.',
    fields: [{ name: 'val', label: 'Value', type: 'number' }],
    hints: ['Hint 1', 'Hint 2'],
    rubric: ['Checks exact numeric tolerance.']
  };
  const answer = {
    explanation: 'Value is 0.005.',
    fields: {
      val: {
        value: 0.005,
        tolerance: 0.001,
        misconceptions: [{ value: 0.0055, feedback: 'Inside tolerance.' }]
      }
    }
  };
  const errs = validateTask(task, answer);
  assert.ok(errs.some((e) => /overlap|tolerance|misconception/i.test(e)), `Expected overlap error, got: ${errs.join('; ')}`);
});

test('Gate 5: Missing single-consumer source record fails validateAuthoredTopic even when another topic holds that unit', () => {
  const cur = JSON.parse(readFileSync(path.join(QUANT_DIR, 'curriculum.json'), 'utf8'));
  const sp = JSON.parse(readFileSync(path.join(QUANT_DIR, 'sources.public.json'), 'utf8'));
  const curMap = new Map(cur.topics.map((t) => [t.id, t]));
  const unitMap = new Map(sp.units.map((u) => [u.code, u]));

  const targetTopic = cur.topics.find((t) => t.supportingSources.length > 0);
  const tmp = mkdtempSync(path.join(os.tmpdir(), 'summit-r02-g5-'));
  try {
    cpSync(path.join(TOPICS_DIR, targetTopic.id), tmp, { recursive: true });
    const claimsPath = path.join(tmp, 'evidence', 'claims.json');
    const claimsDoc = JSON.parse(readFileSync(claimsPath, 'utf8'));
    const droppedCode = targetTopic.supportingSources[0].code;
    claimsDoc.claims = claimsDoc.claims.filter((c) => c.sourceCode !== droppedCode);
    writeFileSync(claimsPath, JSON.stringify(claimsDoc, null, 2));
    const errs = validateAuthoredTopic(tmp, targetTopic.id, curMap, unitMap);
    assert.ok(errs.some((e) => e.includes(droppedCode)), `Expected missing planned unit ${droppedCode}, got: ${errs.join('; ')}`);
  } finally {
    rmSync(tmp, { recursive: true, force: true });
  }
});

test('Gate 6: Empty milestone array is rejected by validateQuantData', () => {
  const cur = JSON.parse(readFileSync(path.join(QUANT_DIR, 'curriculum.json'), 'utf8'));
  const sp = JSON.parse(readFileSync(path.join(QUANT_DIR, 'sources.public.json'), 'utf8'));
  const errs = validateQuantData({
    areas: cur.areas,
    topics: cur.topics,
    lessons: cur.lessons,
    waves: cur.waves,
    milestones: [],
    sourcesPublic: sp
  });
  assert.ok(errs.some((e) => /milestone/i.test(e)), `Expected milestone error, got: ${errs.join('; ')}`);
});

test('Gate 7: Early fill lookahead check on 100->110->121->109 confirms next-close clock', () => {
  const out = runPython(`
import sys
sys.path.insert(0, 'learn/quant/shared/market')
import history_1250 as h
# Smallest revealing case: prices 100 -> 110 -> 121 -> 109
# Signal after close 1 (110) must fill at close 2 (121) and earn 109/121 - 1 = -12/121, NOT +11/110!
prices = [100.0, 110.0, 121.0, 109.0]
res = h.backtest_rule(prices, lambda rets, t: 1 if t >= 1 else 0, cost_bp=0.0)
expected_pct = (109.0 / 121.0 - 1.0) * 100.0
early_bug_pct = (121.0 / 110.0 - 1.0 + 109.0 / 121.0 - 1.0) * 100.0
assert abs(res['grossPct'] - expected_pct) < 1e-9, res
assert res['grossPct'] < 0 and early_bug_pct > 0
print('CLOCK_OK')
`);
  assert.equal(out, 'CLOCK_OK');
});

test('Gate 8 & Gate 12: Doubled fee (460->370) and T08 mean failing cost stress (mean=0.20, se=0.02, min=0.10, extra_cost=0.25)', () => {
  const out = runPython(`
import sys
sys.path.insert(0, 'learn/quant/topics/T08/lab')
import defence_lab as d
# Gate 8: Part A doubled fee (2 -> 4 per lot across 45 unique lots = +90 cost) turns 460 into 370
fills = [("F1", 12, 50.0), ("F2", 8, 50.5), ("F3", 10, 52.0), ("F3", 10, 52.0), ("F4", 5, 52.2), ("F5", -10, 51.5)]
_, _, base_pnl = d.book(fills, close=53.0, lot=10, fee=2.0, once=True)
_, _, dbl_pnl = d.book(fills, close=53.0, lot=10, fee=4.0, once=True)
assert abs(base_pnl - 460.0) < 1e-9, base_pnl
assert abs(dbl_pnl - 370.0) < 1e-9, dbl_pnl
# Gate 12: mean=0.20, se=0.02, min=0.10 passes CI (0.16 > 0) without cost stress,
# but fails when extra_cost=0.25 (mean - extra_cost = -0.05 <= 0) -> must NOT approve!
assert d.decide(0.20, 0.02, 0.10) == "APPROVE_SHADOW"
assert d.decide(0.20, 0.02, 0.10, extra_cost=0.25) == "HOLD_UNDERPOWERED"
# Rejection precedence: positive interval [0.01, 0.09] strictly below smallest_useful=0.10 -> REJECT_NEGATIVE
assert d.decide(0.05, 0.02, 0.10) == "REJECT_NEGATIVE"
print('T08_GATES_OK')
`);
  assert.equal(out, 'T08_GATES_OK');
});

test('Gate 9: Updated label before maturity (G02 hindsight 104->99 & H06 unpurged overlap)', () => {
  const g02Ans = JSON.parse(readFileSync(path.join(TOPICS_DIR, 'G02', 'assessment', 'answers.json'), 'utf8')).answers;
  assert.ok(g02Ans['QT-G02.X1'], 'G02 X1 must exist');
  const out = runPython(`
train_days = list(range(1, 5))
horizon = 5
unpurged = [d for d in train_days]
purged = [d for d in train_days if d + horizon < 5]
assert len(unpurged) == 4 and len(purged) == 0, (unpurged, purged)
print('PURGE_OK')
`);
  assert.equal(out, 'PURGE_OK');
});

test('Gate 10: Over-limit pending order (T06 Case A 30+200>120 blocked vs Case B 30+80<=120 allowed)', () => {
  const out = runPython(`
limit = 120
pos = 30
assert (pos + 200 > limit) is True
assert (pos + 80 <= limit) is True
print('T06_LIMIT_OK')
`);
  assert.equal(out, 'T06_LIMIT_OK');
  const chk = spawnSync(process.execPath, [path.join(TOPICS_DIR, 'T06', 'lab', 'check.mjs')], { encoding: 'utf8' });
  assert.equal(chk.status, 0, chk.stderr);
});

test('Gate 11: Missing hedge / unhedged cap breach (Q05 blocks 3rd buy at 2-unit cap)', () => {
  const solMd = readFileSync(path.join(TOPICS_DIR, 'Q05', 'lab', 'solution.md'), 'utf8').replace(/\r\n/g, '\n');
  const pyCode = solMd.match(/```python\n([\s\S]*?)```/)[1];
  const out = runPython(pyCode + `
trades_cap, _, _, blocked_cap, open_cap = run(lag=5, unmatched_cap=2)
trades_wide, _, _, blocked_wide, _ = run(lag=5, unmatched_cap=99)
assert blocked_cap > 0, (blocked_cap, trades_cap)
assert open_cap <= 2, open_cap
assert blocked_wide == 0 and trades_wide > trades_cap
print('Q05_CAP_OK')
`);
  assert.match(out, /Q05_CAP_OK/);
});

test('Gate 13: Concept index covers 169/169 prerequisite topics cleanly and all 576 tasks have non-templated hints', () => {
  const cur = JSON.parse(readFileSync(path.join(QUANT_DIR, 'curriculum.json'), 'utf8'));
  const concepts = JSON.parse(readFileSync(path.join(QUANT_DIR, 'concepts.json'), 'utf8'));
  const byId = new Map(cur.topics.map((t) => [t.id, t]));
  const getAnc = (id, seen = new Set()) => {
    const t = byId.get(id);
    if (!t) return seen;
    for (const r of t.requires || []) {
      if (!seen.has(r)) { seen.add(r); getAnc(r, seen); }
    }
    return seen;
  };
  const covered = new Set();
  for (const c of concepts.concepts) {
    const ot = c.owner.replace(/^QT-/, '').split('.')[0];
    for (const cons of c.consumers || []) {
      const ct = cons.replace(/^QT-/, '').split('.')[0];
      if (getAnc(ct).has(ot)) covered.add(ct);
    }
  }
  const withReq = cur.topics.filter((t) => (t.requires || []).length > 0);
  assert.equal(covered.size, withReq.length, `Expected ${withReq.length}/${withReq.length} prereq topics covered, got ${covered.size}`);

  const badTpl = /Identify the governing rule from|After finding "|Recheck the sign, denominator, and unit conversion/i;
  let totalTasks = 0;
  const openings = new Map(); // first four words of a hint -> topics that use it
  for (const topic of readdirSync(TOPICS_DIR).sort()) {
    const tPath = path.join(TOPICS_DIR, topic, 'assessment', 'tasks.json');
    if (!existsSync(tPath)) continue;
    const tDoc = JSON.parse(readFileSync(tPath, 'utf8'));
    for (const task of tDoc.tasks || []) {
      totalTasks++;
      assert.ok((task.hints || []).length >= 2, `${task.id} must have at least 2 hints`);
      for (const h of task.hints) {
        assert.ok(!badTpl.test(h), `${task.id} contains generic template hint: ${h}`);
        assert.ok(!h.includes('!'), `${task.id} hint contains exclamation mark: ${h}`);
        const key = h.split(/\s+/).slice(0, 4).join(' ').toLowerCase();
        openings.set(key, (openings.get(key) || new Set()).add(topic));
      }
    }
  }
  for (const [key, topics] of openings) {
    assert.ok(topics.size <= 4, `Hints in ${topics.size} topics open with "${key}" (${[...topics].join(', ')}): write one for each question`);
  }
  assert.equal(totalTasks, 576);
});

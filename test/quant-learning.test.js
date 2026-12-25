import test from 'node:test';
import assert from 'node:assert/strict';
import { mkdtempSync, rmSync, readFileSync, readdirSync, existsSync, cpSync, writeFileSync } from 'node:fs';
import os from 'node:os';
import path from 'node:path';
import { createSummitApp } from '../src/server.js';
import { parseNumericAnswer } from '../src/core/quant.js';
import { validateTask } from '../scripts/build-quant.js';

const TOPICS = path.resolve(import.meta.dirname, '..', 'learn', 'quant', 'topics');
const readJson = (...p) => JSON.parse(readFileSync(path.join(TOPICS, ...p), 'utf8'));

async function startTempApp(opts = {}) {
  const dir = mkdtempSync(path.join(os.tmpdir(), 'summit-quant-learn-'));
  const clock = { now: new Date('2026-03-02T12:00:00Z') };
  const app = createSummitApp({
    dataDir: dir,
    quantBooksDir: path.join(dir, 'no-such-books'),
    learnDbPath: path.join(dir, 'no-learn.db'),
    ...opts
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
  const topic = async (id) => (await call('GET', `topic/${id}`)).data;
  const read = (id, parts) => Promise.all(parts.map((s) => call('POST', 'reading', { topicId: id, sectionKey: `QT-${id}.${s}`, readMarked: true })));
  const send = (id, n, submitted, extra = {}) => call('POST', 'attempt', { topicId: id, taskId: `QT-${id}.${n}`, submitted, ...extra });
  const check = (attemptId, verdict = 'covers') => call('POST', 'self-check', { attemptId, verdict });
  return { app, call, close, nextDays, topic, read, send, check };
}

const A01_RIGHT = { sharesAfterSubmit: 5, finalShares: 2, finalCash: 56, cancelledQty: 1 };

test('Numbers: blanks are not zero, and real typed forms are understood', () => {
  assert.equal(parseNumericAnswer(''), null);
  assert.equal(parseNumericAnswer('   '), null);
  assert.equal(parseNumericAnswer('0'), 0);
  assert.equal(parseNumericAnswer('\u2212276.50'), -276.5);
  assert.equal(parseNumericAnswer('1,204.5'), 1204.5);
  assert.equal(parseNumericAnswer('.25'), 0.25);
  assert.equal(parseNumericAnswer('-$1,007.50', 'cash'), -1007.5);
  assert.equal(parseNumericAnswer('12.5%', '%'), 12.5);
  assert.ok(Number.isNaN(parseNumericAnswer('12.5%', 'fraction')), '12.5% is not 12.5 when the answer is a fraction');
  assert.ok(Number.isNaN(parseNumericAnswer('1,2')));
  assert.ok(Number.isNaN(parseNumericAnswer('about 5')));
});

test('A02: sign, fees and direction get different feedback, and the worked answer waits for an attempt', async () => {
  const t = await startTempApp();
  try {
    const before = await t.call('GET', 'topic/A02');
    assert.equal(before.data.tasks.length, 4);
    assert.ok(before.data.tasks.every((q) => q.solution === null && q.latest === null));
    assert.doesNotMatch(before.text, /276\.5|262\.5|17\.14/);

    // An empty form saves nothing and opens nothing.
    const blank = await t.send('A02', 'X1', {});
    assert.equal(blank.status, 400);
    assert.equal(blank.data.code, 'INCOMPLETE');
    assert.ok(blank.data.problems.cash && blank.data.problems.why);
    assert.equal((await t.call('POST', 'reveal', { topicId: 'A02', taskId: 'QT-A02.X1' })).status, 409);

    const wrongSign = (await t.send('A02', 'X1', { cash: '276.50', why: 'Long loses when price falls.' })).data;
    assert.equal(wrongSign.state, 'needs_correction');
    assert.match(wrongSign.details[0].hint, /direction is wrong/);
    assert.equal(wrongSign.solution, null);
    const noFees = (await t.send('A02', 'X1', { cash: '-262.50', why: 'Long loses when price falls.' })).data;
    assert.match(noFees.details[0].hint, /before fees/);

    const right = (await t.send('A02', 'X1', { cash: '-276.50', why: 'Long loses when price falls.' })).data;
    assert.equal(right.state, 'awaiting_check');
    assert.equal(right.passed, false);
    assert.match(right.solution.working, /-262\.50/);
    const done = (await t.check(right.attemptId)).data;
    assert.equal(done.passed, true);
    assert.equal(done.unaided, false, 'a corrected answer is not a first-try answer');

    // Saved and reopened
    const again = (await t.topic('A02')).tasks[0];
    assert.equal(again.state, 'correct');
    assert.equal(again.latest.submitted.cash, '-276.50');
    assert.ok(again.solution);
  } finally { await t.close(); }
});

test('Choice questions: a wrong choice gets its own feedback and the worked answer shows words, not codes', async () => {
  const t = await startTempApp();
  try {
    const answers = { net: '3', larger: '6', streak: '2', runBar: 'streak', bars: '2', left: '50', bounce: 'Trades jump between two prices.' };
    const wrong = (await t.send('G04', 'X2', answers)).data;
    const hint = wrong.details.find((d) => d.field === 'runBar').hint;
    assert.match(hint, /does not reset/);
    const right = (await t.send('G04', 'X2', { ...answers, runBar: 'larger' })).data;
    assert.equal(right.state, 'awaiting_check');
    assert.ok(right.solution.values.some((v) => v.value === 'The larger side'));
  } finally { await t.close(); }
});

test('Review regression: overview, four lessons, one hint and a false explanation earn nothing', async () => {
  const t = await startTempApp();
  try {
    await t.read('A01', ['FRAME', '01', '02', '03', '04']);
    await t.call('POST', 'hint', { topicId: 'A01', taskId: 'QT-A01.X1' });
    const res = (await t.send('A01', 'X1', { ...A01_RIGHT, whyNoOwnershipOnOrder: 'Ownership changes before the fill.' })).data;
    assert.equal(res.state, 'awaiting_check');
    assert.equal(res.hintsSeen, 1);
    let a01 = (await t.call('GET', 'overview')).data.authoredTopics.find((x) => x.id === 'A01');
    assert.equal(a01.lessonsRead, 4);
    assert.equal(a01.independentPass, false);
    assert.equal(a01.learnerStage, 'in_progress');
    await t.check(res.attemptId, 'missed');
    a01 = (await t.call('GET', 'overview')).data.authoredTopics.find((x) => x.id === 'A01');
    assert.equal(a01.questionsCorrect, 0);
  } finally { await t.close(); }
});

test('Reviews: tomorrow is not due today, the question changes, misses return, and passes space out', async () => {
  const t = await startTempApp();
  const due = async () => (await t.call('GET', 'overview')).data.dueReviews;
  const pending = () => t.app.storage.db.prepare("SELECT * FROM quant_reviews WHERE status = 'pending'").all();
  try {
    const x1 = (await t.send('A02', 'X1', { cash: '-276.5', why: 'Long and the price fell.' })).data;
    assert.equal(x1.unaided, true);
    await t.check(x1.attemptId);
    assert.deepEqual(await due(), []);
    assert.equal(pending()[0].due_date, '2026-03-03');
    assert.notEqual(pending()[0].task_id, 'QT-A02.X1');

    t.nextDays(1);
    const [first] = await due();
    assert.equal(first.taskId, 'QT-A02.X2');
    // While it is due the question is shown fresh.
    const q = (await t.topic('A02')).tasks.find((x) => x.id === first.taskId);
    assert.ok(q.review && q.solution === null);

    const miss = (await t.send('A02', 'X2', { buyLimit: '45.7', sellLimit: '45.6', why: 'Rounded.' })).data;
    assert.equal(miss.state, 'needs_correction');
    assert.equal(pending()[0].due_date, '2026-03-04');
    assert.notEqual(pending()[0].task_id, 'QT-A02.X2');

    t.nextDays(1);
    assert.equal((await due())[0].taskId, 'QT-A02.X3');
    const moved = await t.call('POST', 'review/postpone', { reviewId: pending()[0].id, days: 1 });
    assert.equal(moved.data.dueDate, '2026-03-05');
    assert.deepEqual(await due(), []);

    t.nextDays(3); // late is still due
    assert.equal((await due()).length, 1);
    const hit = (await t.send('A02', 'X3', { average: '17.14', why: 'More units at the lower price.' })).data;
    await t.check(hit.attemptId);
    assert.equal(pending()[0].interval_days, 7);
    assert.equal(pending()[0].due_date, '2026-03-14');
  } finally { await t.close(); }
});

test('A topic completes only with lessons, lab, every question, a first-try answer and a later review', async () => {
  const t = await startTempApp();
  const stage = async () => (await t.topic('A02'));
  try {
    await t.read('A02', ['01', '02', '03', '04', '05']);
    const answers = {
      X1: { cash: '-276.5', why: 'Long, price fell.' },
      X2: { buyLimit: '45.6', sellLimit: '45.7', why: 'Round away from breaking the limit.' },
      X3: { average: '17.14', why: 'More units when cheap.' },
      X4: { correct: '-600', why: 'Sign, position and multiplier.' }
    };
    for (const [n, a] of Object.entries(answers)) await t.check((await t.send('A02', n, a)).data.attemptId);
    let topic = await stage();
    assert.equal(topic.learnerStage, 'unaided_pass');
    assert.deepEqual(topic.stillNeeded, ['Finish the lab and compare your result', 'Pass a review on a later day']);

    // Lab: instructions first, solution only after saving a result.
    assert.match(topic.lab.html, /short 3 contracts/);
    assert.equal(topic.lab.solution, null);
    const lab = (await t.send('A02', 'LAB', { response: 'Short 3, up 0.25, 50 per point: -37.50' })).data;
    assert.ok(lab.solution.html.length > 50);
    await t.check(lab.attemptId);
    assert.equal((await stage()).learnerStage, 'unaided_pass');

    t.nextDays(1);
    const rv = (await stage()).tasks.find((q) => q.review);
    await t.check((await t.send('A02', rv.id.split('.')[1], answers[rv.id.split('.')[1]])).data.attemptId);
    topic = await stage();
    assert.deepEqual(topic.stillNeeded, []);
    assert.equal(topic.learnerStage, 'complete');
  } finally { await t.close(); }
});

test('Retries: one saved attempt per send, and an attempt ID cannot cross questions', async () => {
  const t = await startTempApp();
  try {
    const body = { cash: '-276.5', why: 'Long, price fell.' };
    const [a, b] = await Promise.all([1, 2].map(() => t.send('A02', 'X1', body, { idempotencyKey: 'k1' })));
    assert.equal(a.data.attemptId, b.data.attemptId);
    assert.ok(b.data.solution || a.data.solution);
    assert.equal((await t.send('A02', 'X3', { average: '17.14', why: 'x' }, { idempotencyKey: 'k1' })).status, 409);
    assert.equal((await t.check(a.data.attemptId)).data.passed, true);
    assert.equal((await t.check(a.data.attemptId)).data.passed, true);
    assert.equal((await t.check(a.data.attemptId, 'missed')).status, 409);
    assert.equal((await t.call('GET', 'progress')).data.counts.attempts, 1);
    assert.equal((await t.call('POST', 'constructor', {})).status, 404);
  } finally { await t.close(); }
});

test('Old passes and old read marks stay in history but are not current', async () => {
  const dir = mkdtempSync(path.join(os.tmpdir(), 'summit-quant-content-'));
  const quantDir = path.join(dir, 'quant');
  for (const f of ['curriculum.json', 'sources.public.json', 'concepts.json']) {
    if (existsSync(path.join(TOPICS, '..', f))) cpSync(path.join(TOPICS, '..', f), path.join(quantDir, f));
  }
  cpSync(path.join(TOPICS, 'A02'), path.join(quantDir, 'topics', 'A02'), { recursive: true });
  const t = await startTempApp({ quantDir });
  try {
    t.app.storage.db.prepare(`INSERT INTO quant_attempts (topic_id, task_id, content_version, task_version, passed, score, evaluator, attempt_at)
      VALUES ('A02', 'QT-A02.X1', 1, 2, 1, 100, 'summit-quant-deterministic-v1', '2026-01-01T00:00:00Z')`).run();
    let topic = await t.topic('A02');
    assert.equal(topic.tasks[0].state, 'new');
    assert.equal(topic.tasks[0].earlierAttempts, 1);

    await t.read('A02', ['01']);
    assert.equal((await t.topic('A02')).lessons[0].readMarked, true);
    const metaPath = path.join(quantDir, 'topics', 'A02', 'topic.json');
    const meta = JSON.parse(readFileSync(metaPath, 'utf8'));
    writeFileSync(metaPath, JSON.stringify({ ...meta, version: 2 }));
    await t.call('POST', 'reading', { topicId: 'A02', sectionKey: 'QT-A02.01', readMarked: false }); // reopening
    topic = await t.topic('A02');
    assert.equal(topic.lessons[0].readMarked, false);
    assert.equal((await t.call('POST', 'reading', { topicId: 'A02', sectionKey: 'QT-A01.01', readMarked: true })).status, 400);
  } finally {
    await t.close();
    rmSync(dir, { recursive: true, force: true, maxRetries: 5 });
  }
});

test('Every topic: all questions and the lab can be answered, saved and explained', async () => {
  const t = await startTempApp();
  try {
    let questions = 0;
    for (const id of readdirSync(TOPICS).sort()) {
      const keys = readJson(id, 'assessment', 'answers.json').answers;
      const topic = await t.topic(id);
      assert.ok(topic.lab.title && topic.lab.html.length > 40, `${id} lab has no instructions`);
      assert.equal(topic.lab.solution, null);
      assert.equal(topic.lab.source, undefined);
      const lab = await t.send(id, 'LAB', { response: 'my result' });
      assert.equal(lab.status, 200, `${id} lab: ${lab.text.slice(0, 200)}`);
      assert.ok(lab.data.solution.html || lab.data.solution.source || topic.lab.kind === 'simulator', `${id} lab has nothing to compare with`);

      for (const q of topic.tasks) {
        questions++;
        assert.equal(q.solution, null);
        const submitted = Object.fromEntries(q.fields.map((f) => [f.name, f.type === 'text' ? 'my reasoning' : String(keys[q.id].fields[f.name].value)]));
        for (const f of q.fields) {
          const missing = await t.send(id, q.id.split('.')[1], { ...submitted, [f.name]: '' });
          assert.equal(missing.status, 400, `${q.id} accepted an empty ${f.name}`);
        }
        const res = await t.send(id, q.id.split('.')[1], submitted, { taskVersion: q.version });
        assert.equal(res.data.state, 'awaiting_check', `${q.id}: ${res.text.slice(0, 300)}`);
        assert.ok(res.data.solution.working && res.data.solution.rubric.length, `${q.id} has no worked answer`);
      }
    }
    assert.ok(questions >= 535);
  } finally { await t.close(); }
});

test('Validator refuses questions the app cannot show or mark', () => {
  const key = { answer: '1', working: 'w', needs: 'n', fields: { x: { value: 1 } } };
  const task = (f) => ({ id: 'T', prompt: 'p', fields: [{ name: 'x', label: 'X', type: 'number', ...f }] });
  assert.deepEqual(validateTask(task({}), key), []);
  assert.match(validateTask(task({ type: 'slider' }), key)[0], /unsupported type/);
  assert.match(validateTask(task({ placeholder: 'e.g. 1' }), key)[0], /placeholder/);
  assert.match(validateTask(task({}), { ...key, fields: {} })[0], /no usable value/);
  assert.match(validateTask({ id: 'T', prompt: 'p' }, { answer: '1' })[0], /explanation/);
  assert.match(validateTask(task({}), { ...key, fields: { x: { value: 0.005, tolerance: 0.0005, misconceptions: [{ value: 0.00503, feedback: 'wrong' }] } } })[0], /overlaps accepted interval/);
});

test('A01: all four learner journeys reach honest completion (empty, all-hinted, all-wrong, restore)', async () => {
  const A01_ANS = {
    X1: { sharesAfterSubmit: 5, finalShares: 2, finalCash: 56, cancelledQty: 1, whyNoOwnershipOnOrder: 'Only a confirmed fill changes ownership.' },
    X2: { buyerShares: 2, buyerCash: 52, buyerWealth: 70, sellerCash: 17, totalCash: 70, whyWealthUnchanged: 'Buying below 9 offsets the 1-unit fee.' },
    X3: { finalShares: 4, finalCash: 34, cancelledQty: 3, finalWealth: 78, whyNoLateFill: 'Confirmed cancel removes working shares.' }
  };

  // Journey 1: empty account -> normal completion
  const j1 = await startTempApp();
  try {
    await j1.read('A01', ['01', '02', '03', '04', '05']);
    assert.ok((await j1.topic('A01')).tasks.length >= 3);
    for (const [n, a] of Object.entries(A01_ANS)) await j1.check((await j1.send('A01', n, a)).data.attemptId);
    await j1.check((await j1.send('A01', 'LAB', { response: 'Verified double-entry conservation.' })).data.attemptId);
    assert.equal((await j1.topic('A01')).learnerStage, 'unaided_pass');
    j1.nextDays(1);
    const rv = (await j1.topic('A01')).tasks.find((q) => q.review);
    assert.ok(rv, 'A01 must schedule a different delayed review question');
    await j1.check((await j1.send('A01', rv.id.split('.')[1], A01_ANS[rv.id.split('.')[1]])).data.attemptId);
    assert.equal((await j1.topic('A01')).learnerStage, 'complete');
  } finally { await j1.close(); }

  // Journey 2: hints used on EVERY initial question -> help history kept, clean delayed review completes
  const j2 = await startTempApp();
  try {
    await j2.read('A01', ['01', '02', '03', '04', '05']);
    for (const [n, a] of Object.entries(A01_ANS)) {
      await j2.call('POST', 'hint', { topicId: 'A01', taskId: `QT-A01.${n}` });
      await j2.check((await j2.send('A01', n, a)).data.attemptId);
    }
    await j2.check((await j2.send('A01', 'LAB', { response: 'Verified double-entry conservation.' })).data.attemptId);
    assert.equal((await j2.topic('A01')).learnerStage, 'in_progress');
    j2.nextDays(1);
    const rv = (await j2.topic('A01')).tasks.find((q) => q.review);
    assert.ok(rv, 'helped learner must still receive a fresh delayed review');
    await j2.check((await j2.send('A01', rv.id.split('.')[1], A01_ANS[rv.id.split('.')[1]])).data.attemptId);
    const done = await j2.topic('A01');
    assert.equal(done.learnerStage, 'complete');
    assert.ok(done.progress.attempts.every((a) => a.task_id.endsWith('.LAB') || a.reviewId || a.hints_seen > 0), 'original help history must remain intact');
  } finally { await j2.close(); }

  // Journey 3: wrong first try on every initial question -> clean delayed review completes
  const j3 = await startTempApp();
  try {
    await j3.read('A01', ['01', '02', '03', '04', '05']);
    await j3.send('A01', 'X1', { ...A01_ANS.X1, finalCash: 57 });
    await j3.send('A01', 'X2', { ...A01_ANS.X2, buyerCash: 53 });
    await j3.send('A01', 'X3', { ...A01_ANS.X3, finalCash: 35 });
    for (const [n, a] of Object.entries(A01_ANS)) await j3.check((await j3.send('A01', n, a)).data.attemptId);
    await j3.check((await j3.send('A01', 'LAB', { response: 'Verified double-entry conservation.' })).data.attemptId);
    assert.equal((await j3.topic('A01')).learnerStage, 'in_progress');
    j3.nextDays(1);
    const rv = (await j3.topic('A01')).tasks.find((q) => q.review);
    await j3.check((await j3.send('A01', rv.id.split('.')[1], A01_ANS[rv.id.split('.')[1]])).data.attemptId);
    assert.equal((await j3.topic('A01')).learnerStage, 'complete');
  } finally { await j3.close(); }

  // Journey 4: export/restore preserves completion and help history
  const j4 = await startTempApp();
  try {
    await j4.read('A01', ['01', '02', '03', '04', '05']);
    for (const [n, a] of Object.entries(A01_ANS)) await j4.check((await j4.send('A01', n, a)).data.attemptId);
    await j4.check((await j4.send('A01', 'LAB', { response: 'Verified.' })).data.attemptId);
    j4.nextDays(1);
    const rv = (await j4.topic('A01')).tasks.find((q) => q.review);
    await j4.check((await j4.send('A01', rv.id.split('.')[1], A01_ANS[rv.id.split('.')[1]])).data.attemptId);
    const snap = j4.app.storage.exportBackup();
    j4.app.storage.db.exec('DELETE FROM quant_reading; DELETE FROM quant_attempts; DELETE FROM quant_reveals; DELETE FROM quant_reviews; DELETE FROM quant_project_reviews;');
    assert.equal((await j4.topic('A01')).learnerStage, 'not_started');
    j4.app.storage.restoreBackup(snap);
    assert.equal((await j4.topic('A01')).learnerStage, 'complete');
  } finally { await j4.close(); }
});

test('T03 and T08: entering x and covers finishes self-study only, never project credit', async () => {
  const t = await startTempApp();
  try {
    for (const id of ['T03', 'T08']) {
      await t.read(id, ['01', '02', '03', '04', '05']);
      const keys = readJson(id, 'assessment', 'answers.json').answers;
      const meta = await t.topic(id);
      for (const q of meta.tasks) {
        const sub = Object.fromEntries(q.fields.map((f) => [f.name, f.type === 'text' ? 'x' : String(keys[q.id].fields[f.name].value)]));
        await t.check((await t.send(id, q.id.split('.')[1], sub)).data.attemptId, 'covers');
      }
      await t.check((await t.send(id, 'LAB', { response: 'x' })).data.attemptId, 'covers');
      t.nextDays(2);
      const rv = (await t.topic(id)).tasks.find((q) => q.review);
      const rvSub = Object.fromEntries(rv.fields.map((f) => [f.name, f.type === 'text' ? 'x' : String(keys[rv.id].fields[f.name].value)]));
      await t.check((await t.send(id, rv.id.split('.')[1], rvSub)).data.attemptId, 'covers');
      const done = await t.topic(id);
      assert.equal(done.selfStudyComplete, true);
      assert.equal(done.projectVerified, false);
      assert.equal(done.learnerStage, 'self_study_complete');
      assert.ok(done.stillNeeded.some((s) => /project review/i.test(s)));
    }

    // Invalid packets must fail
    const basePacket = {
      topicId: 'T08', runReference: 'run-41', inputsHash: 'sha256-fixed',
      evidenceSummary: 'Reproduced negative result in empty folder.', author: 'Desk A', reviewer: 'Desk B',
      reconciliationMatched: true, emptyFolderRerun: true, incidentLogPresent: true, dissentRecorded: true,
      verdict: 'reject_negative', criticalErrors: 0
    };
    assert.equal((await t.call('POST', 'project-review', { topicId: 'T08' })).status, 400);
    assert.equal((await t.call('POST', 'project-review', { ...basePacket, reviewer: 'Desk A' })).status, 400);
    assert.equal((await t.call('POST', 'project-review', { ...basePacket, reconciliationMatched: false })).status, 400);
    assert.equal((await t.call('POST', 'project-review', { ...basePacket, incidentLogPresent: false })).status, 400);
    assert.equal((await t.call('POST', 'project-review', { ...basePacket, unseenTasksClean: false })).status, 400);

    // Critical error keeps project open
    const crit = await t.call('POST', 'project-review', { ...basePacket, criticalErrors: 1 });
    assert.equal(crit.data.status, 'open_critical');
    assert.equal(crit.data.projectVerified, false);
    assert.equal((await t.topic('T08')).learnerStage, 'self_study_complete');

    // Reproduced negative result verifies cleanly and survives backup/restore
    const ok = await t.call('POST', 'project-review', basePacket);
    assert.equal(ok.data.status, 'verified');
    assert.equal(ok.data.projectVerified, true);
    assert.equal((await t.topic('T08')).learnerStage, 'project_verified');
    const snap = t.app.storage.exportBackup();
    t.app.storage.db.exec('DELETE FROM quant_project_reviews;');
    assert.equal((await t.topic('T08')).projectVerified, false);
    t.app.storage.restoreBackup(snap);
    assert.equal((await t.topic('T08')).projectVerified, true);
  } finally { await t.close(); }
});

test('All recorded misconceptions across all 170 topics are rejected and return their feedback (incl. H05.X1 and S01.X1)', async () => {
  const t = await startTempApp();
  try {
    let checked = 0;
    for (const id of readdirSync(TOPICS).sort()) {
      const keys = readJson(id, 'assessment', 'answers.json').answers;
      const tasks = readJson(id, 'assessment', 'tasks.json').tasks;
      for (const task of tasks) {
        const key = keys[task.id];
        const fields = task.fields || [];
        const base = { response: 'reasoning text', ...Object.fromEntries(fields.map((f) => [f.name, f.type === 'text' ? 'reasoning text' : String(key.fields[f.name].value)])) };
        for (const f of fields) {
          if (f.type === 'text') continue;
          const mis = key.fields?.[f.name]?.misconceptions || [];
          for (const m of mis) {
            checked++;
            const sub = { ...base, [f.name]: String(m.value) };
            const res = await t.send(id, task.id.split('.')[1], sub, { taskVersion: readJson(id, 'assessment', 'tasks.json').version });
            if (res.status === 400) {
              // Integer validation surfacing targeted misconception without saving attempt
              const msg = res.data?.problems?.[f.name] || '';
              assert.ok(msg.includes(m.feedback), `${task.id}.${f.name}=${m.value} validation missed feedback "${m.feedback}", got "${msg}"`);
            } else {
              assert.equal(res.data.state, 'needs_correction', `${task.id}.${f.name}=${m.value} was accepted instead of rejected`);
              const detail = res.data.details.find((d) => d.field === f.name);
              assert.ok(detail && !detail.correct, `${task.id}.${f.name}=${m.value} marked correct`);
              assert.ok((detail.hint || '').includes(m.feedback), `${task.id}.${f.name}=${m.value} missed feedback "${m.feedback}", got "${detail.hint}"`);
            }
          }
        }
      }
    }
    assert.ok(checked >= 860, `expected >= 860 misconceptions tested, got ${checked}`);

    // Verify S01.X1=182.4 does NOT consume the first independent try
    const s = await startTempApp();
    try {
      const sKey = readJson('S01', 'assessment', 'answers.json').answers['QT-S01.X1'].fields;
      const bad = await s.send('S01', 'X1', { newTicks: '182.4', money: '45600', twice: '4560000', action: 'aside', why: 'tax changes cash' });
      assert.equal(bad.status, 400);
      assert.match(bad.data.problems.newTicks, /price in money/);
      const good = await s.send('S01', 'X1', { newTicks: String(sKey.newTicks.value), money: '45600', twice: '4560000', action: 'aside', why: 'tax changes cash' });
      assert.equal(good.data.unaided, true, 'invalid integer input must not consume first independent try');
    } finally { await s.close(); }
  } finally { await t.close(); }
});

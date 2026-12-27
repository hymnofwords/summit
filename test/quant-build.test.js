import test from 'node:test';
import assert from 'node:assert/strict';
import { mkdtempSync, readFileSync, readdirSync, rmSync, mkdirSync, writeFileSync, existsSync } from 'node:fs';
import os from 'node:os';
import path from 'node:path';
import { parseQuantPlan, validateQuantData, validateAuthoredTopic } from '../scripts/build-quant.js';
import { replayEvents } from '../learn/quant/shared/ledger.mjs';

const ROOT = path.resolve(import.meta.dirname, '..');
const QUANT_DIR = path.join(ROOT, 'learn', 'quant');

test('Quant manifest: 20 areas, 174 topics, 870 lessons, 32 books, 546 source units, acyclic DAG', () => {
  const cur = JSON.parse(readFileSync(path.join(QUANT_DIR, 'curriculum.json'), 'utf8'));
  const sp = JSON.parse(readFileSync(path.join(QUANT_DIR, 'sources.public.json'), 'utf8'));
  const errors = validateQuantData({
    areas: cur.areas,
    topics: cur.topics,
    lessons: cur.lessons,
    waves: cur.waves,
    milestones: cur.milestones,
    sourcesPublic: sp
  });
  assert.deepEqual(errors, []);
  // Ensure public source registry contains zero local Windows paths or SHA-256 fingerprints
  const spRaw = JSON.stringify(sp);
  assert.doesNotMatch(spRaw, /C:\\\\Users|z-library|sha256/i);
});

test('Quant validator catches cycles, unknown prerequisites, and stale answer versions', () => {
  const cur = JSON.parse(readFileSync(path.join(QUANT_DIR, 'curriculum.json'), 'utf8'));
  const sp = JSON.parse(readFileSync(path.join(QUANT_DIR, 'sources.public.json'), 'utf8'));
  const broken = structuredClone({
    areas: cur.areas,
    topics: cur.topics,
    lessons: cur.lessons,
    waves: cur.waves,
    milestones: cur.milestones,
    sourcesPublic: sp
  });
  // Inject a cycle A01 <-> A02
  broken.topics.find((t) => t.id === 'A01').requires = ['A02'];
  const cycleErrors = validateQuantData(broken);
  assert.ok(cycleErrors.some((e) => /cycle/i.test(e)), `Expected cycle error, got: ${cycleErrors.join('; ')}`);

  // Inject an unknown prereq
  const broken2 = structuredClone({
    areas: cur.areas,
    topics: cur.topics,
    lessons: cur.lessons,
    waves: cur.waves,
    milestones: cur.milestones,
    sourcesPublic: sp
  });
  broken2.topics.find((t) => t.id === 'A01').requires = ['Z99'];
  const unkErrors = validateQuantData(broken2);
  assert.ok(unkErrors.some((e) => /Z99/.test(e)));

  // Fixture with stale answer version and unsafe image path must fail
  const tmp = mkdtempSync(path.join(os.tmpdir(), 'summit-qt-bad-'));
  try {
    mkdirSync(path.join(tmp, 'assessment'), { recursive: true });
    mkdirSync(path.join(tmp, 'lab'), { recursive: true });
    mkdirSync(path.join(tmp, 'evidence'), { recursive: true });
    writeFileSync(path.join(tmp, 'topic.json'), JSON.stringify({ id: 'A01', appId: 'QT-A01', version: 2 }));
    writeFileSync(path.join(tmp, 'assessment', 'tasks.json'), JSON.stringify({ contentVersion: 2, version: 2, tasks: [{ id: 'QT-A01.X1' }] }));
    writeFileSync(path.join(tmp, 'assessment', 'answers.json'), JSON.stringify({ contentVersion: 1, version: 1, answers: {} }));
    writeFileSync(path.join(tmp, 'evidence', 'claims.json'), JSON.stringify({ claims: [] }));
    writeFileSync(path.join(tmp, 'frame.md'), '---\nid: QT-A01.FRAME\ntitle: Frame\n---\n\n![bad](../../secret.svg)\n');
    for (const n of ['01', '02', '03', '04', '05']) {
      writeFileSync(path.join(tmp, `${n}.md`), `---\nid: QT-A01.${n}\ntitle: Lesson ${n}\n---\n\nText.\n`);
    }
    const curMap = new Map(cur.topics.map((t) => [t.id, t]));
    const unitMap = new Map(sp.units.map((u) => [u.code, u]));
    const errs = validateAuthoredTopic(tmp, 'A01', curMap, unitMap);
    assert.ok(errs.some((e) => /stale answer version/i.test(e)), errs.join('; '));
    assert.ok(errs.some((e) => /Unsafe image path/i.test(e)), errs.join('; '));
  } finally {
    rmSync(tmp, { recursive: true, force: true });
  }
});

test('Quant shared ledger conserves cash/units and rejects duplicate fills, overfills, and limit breaches', () => {
  const { state, steps } = replayEvents(
    { buyerCash: 10000, sellerUnits: 2, markTicks: 700, feeMinor: 0 },
    [
      { type: 'submit_order', orderId: 'O1', side: 'buy', qty: 2, limitTicks: 700 },
      { type: 'fill', fillId: 'F1', orderId: 'O1', qty: 1, priceTicks: 700 },
      { type: 'fill', fillId: 'F1', orderId: 'O1', qty: 1, priceTicks: 700 }, // dup
      { type: 'fill', fillId: 'F2', orderId: 'O1', qty: 2, priceTicks: 700 }, // overfill
      { type: 'fill', fillId: 'F3', orderId: 'O1', qty: 1, priceTicks: 701 }, // limit breach
      { type: 'cancel_request', orderId: 'O1' },
      { type: 'cancel_confirm', orderId: 'O1' }
    ]
  );
  assert.equal(steps[1].snapshot.buyer.units, 0);
  assert.equal(steps[1].snapshot.buyer.reservedCash, 1400);
  assert.equal(steps[3].code, 'DUP_FILL');
  assert.equal(steps[4].code, 'OVERFILL');
  assert.equal(steps[5].code, 'LIMIT_BREACH');
  assert.equal(steps[6].snapshot.buyer.reservedCash, 700);
  assert.equal(steps[7].snapshot.buyer.reservedCash, 0);
  assert.equal(steps[7].snapshot.buyer.cash, 9300);
  assert.equal(steps[7].snapshot.buyer.units, 1);
  assert.equal(steps[7].snapshot.conservation.totalCash, 10000);
  assert.equal(steps[7].snapshot.conservation.totalUnits, 2);
  assert.equal(state.orders.O1.filled + state.orders.O1.cancelled + state.orders.O1.remaining, 2);
});

test('Quant source coverage: all 932 planned consumer-level topic-unit pairs are reconciled in claims.json', () => {
  const cur = JSON.parse(readFileSync(path.join(QUANT_DIR, 'curriculum.json'), 'utf8'));
  const sp = JSON.parse(readFileSync(path.join(QUANT_DIR, 'sources.public.json'), 'utf8'));
  const topicsDir = path.join(QUANT_DIR, 'topics');
  const allowedDisp = new Set(['teach', 'apply', 'link', 'reference', 'historical', 'exclude', 'blocked', 'original']);
  const linked = new Set();
  const unitSet = new Set(sp.units.map((u) => u.code));
  const lessonMap = new Map(cur.lessons.map((l) => [l.id, l]));
  const ids = readdirSync(topicsDir).filter((d) => existsSync(path.join(topicsDir, d, 'evidence', 'claims.json')));
  assert.equal(ids.length, 174);

  const checkConsumerCoverage = (claimsByTopic) => {
    const missingPairs = [];
    for (const t of cur.topics) {
      const doc = claimsByTopic.get(t.id);
      const have = new Set((doc?.claims || []).map((c) => c.sourceCode).filter(Boolean));
      const planned = new Set();
      for (const lid of t.lessonIds) {
        const fsUnit = lessonMap.get(lid)?.firstSource;
        if (fsUnit) planned.add(fsUnit);
      }
      for (const s of t.supportingSources || []) planned.add(s.code);
      for (const u of planned) {
        if (!have.has(u)) missingPairs.push(`${t.id}:${u}`);
      }
    }
    return missingPairs;
  };

  const claimsByTopic = new Map();
  for (const id of ids) {
    const raw = readFileSync(path.join(topicsDir, id, 'evidence', 'claims.json'), 'utf8');
    assert.doesNotMatch(raw, /C:\\\\Users|OneDrive|Quant Trading[\\/]+Books/i, `${id} claims.json leaks private path`);
    const doc = JSON.parse(raw);
    claimsByTopic.set(id, doc);
    const seenIds = new Set();
    for (const c of doc.claims || []) {
      assert.ok(!seenIds.has(c.id), `${id}: duplicate claim id ${c.id}`);
      seenIds.add(c.id);
      assert.ok(allowedDisp.has(c.disposition), `${id}: invalid disposition ${c.disposition}`);
      if (c.disposition === 'link') {
        assert.match(c.destination || '', /^QT-[A-T]\d{2}/, `${id}/${c.id}: link claim missing destination`);
        assert.ok((c.claim || '').trim().length > 10, `${id}/${c.id}: link claim missing rationale`);
      }
      if (c.sourceCode) {
        if (c.sourceType === 'book') assert.ok(unitSet.has(c.sourceCode), `${id}: unknown book unit ${c.sourceCode}`);
        linked.add(c.sourceCode);
      }
    }
  }
  const missing = sp.units.map((u) => u.code).filter((code) => !linked.has(code));
  assert.deepEqual(missing, [], `Unlinked planned units: ${missing.join(', ')}`);

  const missingPairs = checkConsumerCoverage(claimsByTopic);
  assert.deepEqual(missingPairs, [], `Missing consumer-level topic-unit pairs: ${missingPairs.slice(0, 20).join(', ')}`);

  // Negative check: removing a shared unit from one consumer must fail even if another topic still holds it
  const clone = structuredClone(claimsByTopic.get('A01'));
  const sampleUnit = cur.topics.find((t) => t.id === 'A01').supportingSources?.[0]?.code
    || lessonMap.get(cur.topics.find((t) => t.id === 'A01').lessonIds[0]).firstSource;
  clone.claims = clone.claims.filter((c) => c.sourceCode !== sampleUnit);
  const mutated = new Map(claimsByTopic);
  mutated.set('A01', clone);
  assert.ok(checkConsumerCoverage(mutated).includes(`A01:${sampleUnit}`), 'consumer coverage check must catch single-consumer loss');
});

test('Quant milestones: all 13 routes present with exact counts across LF and CRLF', () => {
  const cur = JSON.parse(readFileSync(path.join(QUANT_DIR, 'curriculum.json'), 'utf8'));
  const expected = { A04: 4, B09: 13, G08: 29, T01: 24, K01: 58, T02: 43, T03: 70, T04: 102, T05: 106, T06: 107, T07: 95, T08: 170, S10: 41 };
  assert.equal(cur.counts.authoredTopics, 174);
  assert.equal(cur.milestones.length, 13);
  for (const [id, count] of Object.entries(expected)) {
    const ms = cur.milestones.find((m) => m.targetId === id);
    assert.ok(ms, `Missing milestone ${id}`);
    assert.equal(ms.expectedCount, count);
    assert.equal(ms.topicIds.length, count);
  }

  const planPath = path.join(ROOT, 'QUANT-PLAN.md');
  if (existsSync(planPath)) {
    const lf = readFileSync(planPath, 'utf8').replace(/\r\n/g, '\n');
    const crlf = lf.replace(/\n/g, '\r\n');
    assert.equal(parseQuantPlan(lf).milestones.length, 13);
    assert.equal(parseQuantPlan(crlf).milestones.length, 13);
  }
});

test('Quant concept links: every prereqLessons target sits strictly inside prerequisite ancestry', async () => {
  const { loadQuant } = await import('../src/core/quant.js');
  const { DatabaseSync } = await import('node:sqlite');
  const cur = JSON.parse(readFileSync(path.join(QUANT_DIR, 'curriculum.json'), 'utf8'));
  const topicMap = new Map(cur.topics.map((t) => [t.id, t]));
  const ancestorsOf = (id) => {
    const anc = new Set();
    const stack = [...(topicMap.get(id)?.requires || [])];
    while (stack.length) {
      const c = stack.pop();
      if (anc.has(c)) continue;
      anc.add(c);
      for (const r of (topicMap.get(c)?.requires || [])) stack.push(r);
    }
    return anc;
  };
  const db = new DatabaseSync(':memory:');
  db.exec(`
    CREATE TABLE quant_reading (topic_id TEXT, section_key TEXT, first_opened_at TEXT, last_opened_at TEXT, read_marked INTEGER, content_version INTEGER);
    CREATE TABLE quant_attempts (id INTEGER PRIMARY KEY, topic_id TEXT, task_id TEXT, content_version INTEGER, task_version INTEGER, passed INTEGER, score INTEGER, attempt_at TEXT, hints_seen INTEGER, revealed_before INTEGER, submitted_json TEXT, details_json TEXT, evaluator TEXT);
    CREATE TABLE quant_reveals (topic_id TEXT, task_id TEXT, revealed_at TEXT, reason TEXT);
    CREATE TABLE quant_reviews (id INTEGER PRIMARY KEY, topic_id TEXT, task_id TEXT, due_date TEXT, interval_days INTEGER, status TEXT, completed_at TEXT, created_at TEXT);
    CREATE TABLE quant_project_reviews (id INTEGER PRIMARY KEY, topic_id TEXT, project_code TEXT, content_version INTEGER, run_reference TEXT, inputs_hash TEXT, author_name TEXT, reviewer_name TEXT, verdict TEXT, status TEXT, critical_errors INTEGER, packet_json TEXT, reviewed_at TEXT);
  `);
  const quant = loadQuant({ quantDir: QUANT_DIR, quantBooksDir: path.join(ROOT, 'no-books') });
  let optCount = 0;
  for (const t of cur.topics) {
    const doc = quant.getTopic({ db }, t.id);
    const anc = ancestorsOf(t.id);
    for (const p of doc.prereqLessons) {
      assert.ok(anc.has(p.topicId), `${t.id}: prereqLesson ${p.targetId} is outside prerequisite ancestry`);
    }
    optCount += doc.optionalExtensions.length;
  }
  assert.ok(optCount > 0, 'expected out-of-ancestry links to appear under optionalExtensions');
  db.close();
});

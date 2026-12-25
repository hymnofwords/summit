import test from 'node:test';
import assert from 'node:assert/strict';
import { mkdtempSync, readFileSync, rmSync } from 'node:fs';
import os from 'node:os';
import path from 'node:path';
import { PACK_CHECKERS } from '../src/core/pack-checkers.js';
import { getLearnPracticeTests } from '../src/core/runner.js';
import { createSummitApp } from '../src/server.js';

const root = path.resolve(import.meta.dirname, '..');

async function withApp(run) {
  const dir = mkdtempSync(path.join(os.tmpdir(), 'summit-progress-'));
  const app = createSummitApp({ dataDir: dir });
  await new Promise((resolve) => app.server.listen(0, '127.0.0.1', resolve));
  const base = `http://127.0.0.1:${app.server.address().port}`;
  const call = async (method, url, body, headers = {}) => {
    const res = await fetch(base + url, {
      method, headers: { 'Content-Type': 'application/json', ...headers }, body: body ? JSON.stringify(body) : undefined
    });
    return { status: res.status, data: await res.json() };
  };
  try {
    await run({ app, call });
  } finally {
    await new Promise((resolve) => app.server.close(resolve));
    app.storage.close();
    app.learn.close();
    app.bookManager.close();
    app.catalog.close?.();
    rmSync(dir, { recursive: true, force: true, maxRetries: 5 });
  }
}

const ladderRows = (app) => ['ladder_day_progress', 'ladder_snippets', 'ladder_gates']
  .map((t) => app.storage.db.prepare(`SELECT * FROM ${t}`).all().map((r) => ({ ...r })));

test('Backup, reset recovery file and restore keep Ladder days, notes, snippets and gates', () => withApp(async ({ app, call }) => {
  await call('POST', '/api/ladder/days/1', { completed: true, note: 'my note' });
  const { snippets } = (await call('GET', '/api/ladder/overview')).data;
  await call('POST', '/api/ladder/snippets', { snippetKey: snippets[0].key, completed: true });
  await call('POST', '/api/ladder/gates', { phase: 1, passed: true, ratingAtGate: 900, note: 'gate' });
  const before = ladderRows(app);
  assert.deepEqual(before.map((r) => r.length), [1, 1, 1]);

  const backup = (await call('GET', '/api/backup/export')).data;
  const reset = (await call('POST', '/api/account/reset', { confirmation: 'RESET' })).data;
  assert.deepEqual(ladderRows(app), [[], [], []]);
  assert.equal((await call('POST', '/api/backup/restore', { payload: backup })).status, 200);
  assert.deepEqual(ladderRows(app), before);

  // The automatic copy made before a reset must work as well.
  await call('POST', '/api/account/reset', { confirmation: 'RESET' });
  const recovery = JSON.parse(readFileSync(reset.recoveryFile, 'utf8'));
  await call('POST', '/api/backup/restore', { payload: recovery });
  assert.deepEqual(ladderRows(app), before);

  // Older backups have no Ladder tables: restore works and leaves the Ladder alone.
  for (const t of ['ladder_day_progress', 'ladder_snippets', 'ladder_gates']) {
    delete backup.data[t];
    delete backup.counts[t];
  }
  assert.equal((await call('POST', '/api/backup/restore', { payload: backup })).status, 200);
  assert.deepEqual(ladderRows(app), before);

  // A Ladder table that lost rows is a damaged backup.
  recovery.data.ladder_day_progress = [];
  assert.equal((await call('POST', '/api/backup/preview', { payload: recovery })).data.valid, false);
}));

test('A window opened under one account cannot save into another', () => withApp(async ({ app, call }) => {
  const alpha = (await call('GET', '/api/bootstrap')).data.account.activeAccountId;
  const created = await call('POST', '/api/accounts', { username: 'Bravo' }, { 'X-Summit-Account': alpha });
  assert.equal(created.status, 201);
  const late = await call('POST', '/api/ladder/days/1', { completed: true, note: 'alpha note' }, { 'X-Summit-Account': alpha });
  assert.equal(late.status, 409);
  assert.deepEqual(ladderRows(app)[0], []);
  const own = { 'X-Summit-Account': created.data.account.activeAccountId };
  assert.equal((await call('POST', '/api/ladder/days/1', { completed: true }, own)).status, 200);
  assert.equal(ladderRows(app)[0].length, 1);
}));

test('Tasks with several valid answers accept each of them and still reject wrong ones', () => withApp(async ({ call }) => {
  for (const [key, accepts] of Object.entries(PACK_CHECKERS)) {
    const [articleId, taskId] = key.split('/');
    for (const t of getLearnPracticeTests(root, articleId, taskId).tests) {
      assert.equal(accepts(t.input, t.expected, t.expected), true, `${key} ${t.name}`);
      assert.equal(accepts(t.input, `${t.expected} 1`, t.expected), false, `${key} ${t.name}`);
      assert.equal(accepts(t.input, '', t.expected), false, `${key} ${t.name}`);
    }
  }
  const check = (key, ...args) => PACK_CHECKERS[key](...args);
  assert.equal(check('GR-09/02', '3 2 0\n0 1\n1 2', 'YES\n2 1 0\n1 0', 'YES\n0 1 2\n0 1'), true);
  assert.equal(check('GR-09/02', '3 2 1\n0 1\n1 2', 'YES\n2 1 0\n1 0', 'YES\n0 1 2\n0 1'), false);
  assert.equal(check('RARE-09/03', '2 2\n1 1\n1 1', '2 1 0', '2 0 1'), true);
  assert.equal(check('RARE-09/03', '2 2\n1 1\n1 1', '2 1 1', '2 0 1'), false);
  assert.equal(check('RARE-21/02', '3 2 3\n0 0\n1 0\n2 1', 'NO\n3 0 1 2', 'NO\n2 0 1'), true);
  assert.equal(check('RARE-21/02', '3 2 3\n0 0\n1 0\n2 1', 'NO\n1 2', 'NO\n2 0 1'), false);
  assert.equal(check('RARE-23/02', '2\n1 2', '2 2 2', '0'), true);
  assert.equal(check('RARE-23/02', '2\n1 2', '1 2', '0'), false);

  // Through the judge: this program always tries the largest digit first, unlike the printed answers.
  const code = `const [k, n] = require('fs').readFileSync(0, 'utf8').trim().split(/\\s+/).map(Number);
let last = '0'.repeat(n); const out = [last], seen = new Set(out);
for (let go = true; go;) { go = false; for (let c = k - 1; c >= 0; c--) { const w = last.slice(1) + c; if (!seen.has(w)) { seen.add(w); out.push(c); last = w; go = true; break; } } }
console.log(out.join(''));`;
  const graded = (await call('POST', '/api/ide/run-learn-pack', { articleId: 'GR-09', taskId: '03', lang: 'javascript', code })).data;
  assert.equal(graded.status, 'AC');
  assert.ok(graded.results.some((r) => r.got.trim() !== r.expected.trim()));
}));

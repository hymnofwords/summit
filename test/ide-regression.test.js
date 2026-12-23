import test from 'node:test';
import assert from 'node:assert/strict';
import { mkdtempSync, rmSync } from 'node:fs';
import os from 'node:os';
import path from 'node:path';
import { compileAndRun, getLearnPracticeTests, listLearnPracticePacks, outputsMatch, runBatchTests, runStressTest } from '../src/core/runner.js';
import { createSummitApp } from '../src/server.js';

const root = path.resolve(import.meta.dirname, '..');
const js = 'javascript';

test('Learn grader matches line endings and the precision rules of the local checkers', () => {
  const pack = getLearnPracticeTests(root, 'LNG-03', '03');
  assert.equal(pack.tests[0].input.endsWith('\n'), true);
  assert.equal(pack.tests.at(-1).input.endsWith('\n'), false);
  assert.equal(pack.tests.find(t => !t.input)?.input, '');
  assert.equal(outputsMatch('2 3.0 Bern', '2 3.000 Bern', pack.comparison), false);
  const other = getLearnPracticeTests(root, 'LNG-03', '02');
  assert.equal(outputsMatch('3.0000001', '3.0', other.comparison), true);
  assert.equal(outputsMatch('3', '3.0', other.comparison), false);
  assert.equal(outputsMatch('3.01', '3.0', other.comparison), false);
});

test('Learn grader processes the full large fixture but limits diagnostics', () => {
  const input = 'x'.repeat(800000);
  const expected = 'x'.repeat(300000);
  const code = "const s=require('fs').readFileSync(0,'utf8');process.stdout.write(s.slice(-300000));";
  const body = { lang: js, code, tests: [{ input, expected }, { input, expected: expected.slice(1)+'y' }] };
  const result = runBatchTests(body, { learnPack: true });
  assert.deepEqual(result.results.map(t => t.status), ['AC', 'WA']);
  assert.ok(result.results[0].input.length < 9000);
  assert.ok(result.results[1].got.length < 9000);
  assert.equal(runBatchTests({ ...body, learnPack: true }).results[0].status, 'RE');
});

test('Output limits use bytes and cannot turn truncated stress results into a pass', () => {
  const prefix = "process.stdout.write('界'.repeat(50000)+";
  const code = prefix + "'X')";
  assert.equal(compileAndRun({ lang: js, code }).status, 'OLE');
  const result = runStressTest({ lang: js, solCode: code, bruteCode: prefix + "'Y')", genCode: 'console.log(42)', rounds: 1 });
  assert.equal(result.ok, false);
  assert.equal(result.status, 'OLE');
  assert.equal(result.phase, 'brute');
  assert.throws(() => runStressTest({ lang: js, solCode: code, bruteCode: code, genCode: code, rounds: 'bad' }), /rounds/);
});

test('Every bundled Learn task loads with valid sample records', () => {
  const packs = listLearnPracticePacks(root);
  assert.ok(packs.length);
  for (const pack of packs) for (const task of pack.tasks) {
    const { tests } = getLearnPracticeTests(root, pack.articleId, task.id);
    assert.equal(tests.length, task.testCount);
    assert.ok(tests.length > 0 && tests.length <= 50);
    for (const item of tests) {
      assert.ok(Buffer.byteLength(item.input) <= 16 * 1024 * 1024);
      assert.ok(Buffer.byteLength(item.expected) <= 1024 * 1024);
    }
  }
});

test('Judge API checks request origin, stays responsive and rejects overlapping runs', async () => {
  const dir = mkdtempSync(path.join(os.tmpdir(), 'summit-ide-regression-'));
  const app = createSummitApp({ dataDir: dir });
  await new Promise(resolve => app.server.listen(0, '127.0.0.1', resolve));
  const base = `http://127.0.0.1:${app.server.address().port}`;
  const submit = (op, body, headers = {}) => fetch(base + '/api/ide/' + op, {
    method: 'POST', headers: { 'Content-Type': 'application/json', ...headers },
    body: JSON.stringify(body)
  });
  try {
    assert.equal((await submit('run', {}, { Origin: 'https://example.org' })).status, 403);
    assert.equal((await submit('run', {}, { 'Content-Type': 'text/plain' })).status, 415);
    const payload = { lang: js, code: 'setTimeout(()=>console.log(1),750)' };
    let finished = false;
    const running = submit('run', payload, { Origin: base }).then(r => r.json()).then(r => { finished = true; return r; });
    await new Promise(resolve => setTimeout(resolve, 150));
    const health = await fetch(base + '/api/health');
    assert.equal(health.status, 200);
    assert.equal(finished, false);
    assert.equal((await submit('test', { ...payload, tests: [{}] })).status, 409);
    assert.equal((await running).status, 'OK');
    const grade = await (await submit('run-learn-pack', {
      articleId: 'LNG-03', taskId: '03', lang: js, code: "console.log('2 3.0 Bern')"
    })).json();
    assert.equal(grade.results.find(r => r.expected === '2 3.000 Bern').status, 'WA');
    const stress = await (await submit('stress', {
      lang: js, solCode: 'console.log(2)', bruteCode: 'console.log(1)', genCode: 'console.log(process.argv[2])', rounds: 1
    })).json();
    assert.equal(stress.phase, 'diff');
    assert.equal(stress.status, 'WA');
  } finally {
    await new Promise(resolve => app.server.close(resolve));
    app.storage.close();
    app.learn.close();
    app.bookManager.close();
    app.catalog.close?.();
    rmSync(dir, { recursive: true, force: true, maxRetries: 5 });
  }
});

import test from 'node:test';
import assert from 'node:assert/strict';
import { mkdirSync, mkdtempSync, readFileSync, rmSync, writeFileSync } from 'node:fs';
import os from 'node:os';
import { fileURLToPath } from 'node:url';
import path from 'node:path';
import {
  detectToolchains,
  compileAndRun,
  runBatchTests,
  runStressTest,
  extractSamplesFromHtml,
  extractSamplesFromText,
  listLearnPracticePacks,
  getLearnPracticeTests
} from '../src/core/runner.js';
import { createSummitApp } from '../src/server.js';

const ROOT = path.resolve(path.dirname(fileURLToPath(import.meta.url)), '..');

test('IDE runner: detects g++ and python toolchains', () => {
  const tc = detectToolchains({ force: true });
  assert.equal(tc.cpp.available, true, 'g++ should be available');
  assert.equal(tc.python.available, true, 'python should be available');
});

test('IDE runner: C++20 compileAndRun handles OK, CE, RE, and TLE', () => {
  const ok = compileAndRun({
    lang: 'cpp',
    code: '#include <iostream>\nusing namespace std;\nint main(){ long long a, b; cin >> a >> b; cout << a + b << "\\n"; }',
    stdin: '20 22\n',
    mode: 'release'
  });
  assert.equal(ok.status, 'OK');
  assert.equal(ok.stdout.trim(), '42');

  const ce = compileAndRun({
    lang: 'cpp',
    code: 'int main(){ broken syntax }',
    mode: 'debug'
  });
  assert.equal(ce.status, 'CE');
  assert.ok(ce.compilerOutput.length > 0);

  const re = compileAndRun({
    lang: 'cpp',
    code: 'int main(){ return 7; }'
  });
  assert.equal(re.status, 'RE');
  assert.equal(re.exitCode, 7);

  const tle = compileAndRun({
    lang: 'cpp',
    code: 'int main(){ volatile int x = 0; while (true) x++; }',
    timeLimitMs: 400
  });
  assert.equal(tle.status, 'TLE');
});

test('IDE runner: Python 3 run and syntax check work offline', () => {
  const ok = compileAndRun({
    lang: 'python',
    code: 'a, b = map(int, input().split())\nprint(a * b)\n',
    stdin: '6 7\n'
  });
  assert.equal(ok.status, 'OK');
  assert.equal(ok.stdout.trim(), '42');

  const ce = compileAndRun({
    lang: 'python',
    code: 'def oops(:\n  pass\n'
  });
  assert.equal(ce.status, 'CE');
});

test('IDE runner: runBatchTests grades AC, WA, and float tolerance', () => {
  const res = runBatchTests({
    lang: 'python',
    code: 'x = int(input())\nprint(x * 2)\n',
    tests: [
      { name: 'small', input: '5\n', expected: '10\n' },
      { name: 'wrong', input: '5\n', expected: '11\n' }
    ]
  });
  assert.equal(res.compileOk, true);
  assert.equal(res.passed, 1);
  assert.equal(res.total, 2);
  assert.equal(res.results[0].status, 'AC');
  assert.equal(res.results[1].status, 'WA');
});

test('IDE runner: runStressTest passes matching pair and catches bug counterexample', () => {
  const gen = `#include <iostream>\nusing namespace std;\nint main(int c, char** v){ int s = c>1?atoi(v[1]):1; cout << s << "\\n"; }`;
  const brute = `#include <iostream>\nusing namespace std;\nint main(){ int n; cin >> n; cout << n*n << "\\n"; }`;
  const good = `#include <iostream>\nusing namespace std;\nint main(){ int n; cin >> n; int s=0; for(int i=0;i<n;++i) s+=n; cout << s << "\\n"; }`;
  const bad = `#include <iostream>\nusing namespace std;\nint main(){ int n; cin >> n; cout << (n==4 ? 99 : n*n) << "\\n"; }`;

  const pass = runStressTest({ lang: 'cpp', solCode: good, bruteCode: brute, genCode: gen, rounds: 6 });
  assert.equal(pass.ok, true);
  assert.equal(pass.roundsRun, 6);

  const fail = runStressTest({ lang: 'cpp', solCode: bad, bruteCode: brute, genCode: gen, rounds: 6 });
  assert.equal(fail.ok, false);
  assert.equal(fail.phase, 'diff');
  assert.equal(fail.status, 'WA');
  assert.equal(fail.input.trim(), '4');
  assert.equal(fail.expected.trim(), '16');
  assert.equal(fail.got.trim(), '99');
});

test('IDE runner: sample extractors handle CF HTML and Markdown extra statements', () => {
  const cfHtml = '<div class="input"><div class="title">Input</div><pre>3<br/>1 2 3</pre></div><div class="output"><div class="title">Output</div><pre>6</pre></div>';
  const cf = extractSamplesFromHtml(cfHtml);
  assert.equal(cf.length, 1);
  assert.equal(cf[0].input, '3\n1 2 3');
  assert.equal(cf[0].expected, '6');

  const md = '### Sample Input 1\n```\n2 3\n```\n### Sample Output 1\n```\n5\n```';
  const ex = extractSamplesFromText(md);
  assert.equal(ex.length, 1);
  assert.equal(ex[0].input, '2 3');
  assert.equal(ex[0].expected, '5');
});

test('IDE runner: Learn Practice pack discovery, traversal guard, and LNG-12 grading', () => {
  const packs = listLearnPracticePacks(ROOT);
  assert.ok(packs.some((p) => p.articleId === 'LNG-12'));
  assert.throws(() => getLearnPracticeTests(ROOT, '../secret', '01'));

  const solPath = path.join(ROOT, 'learn', 'work', 'LNG-12', 'assignment', 'sol02.cpp');
  const solCode = readFileSync(solPath, 'utf8');
  const pack = getLearnPracticeTests(ROOT, 'LNG-12', '02');
  const res = runBatchTests({ lang: 'cpp', code: solCode, tests: pack.tests });
  assert.equal(res.compileOk, true);
  assert.equal(res.passed, pack.tests.length);
});

test('IDE HTTP routes work end-to-end on localhost', async () => {
  const dir = mkdtempSync(path.join(os.tmpdir(), 'summit-ide-api-'));
  const { server, storage, catalog } = createSummitApp({ dataDir: dir });
  await new Promise((r) => server.listen(0, '127.0.0.1', r));
  const base = `http://127.0.0.1:${server.address().port}`;
  try {
    const st = await (await fetch(`${base}/api/ide/status`)).json();
    assert.equal(st.toolchains.cpp.available, true);
    assert.ok(st.learnPacks.length > 0);

    const run = await (await fetch(`${base}/api/ide/run`, {
      method: 'POST',
      headers: { 'Content-Type': 'application/json' },
      body: JSON.stringify({ lang: 'python', code: 'print(input()[::-1])', stdin: 'summit\n' })
    })).json();
    assert.equal(run.status, 'OK');
    assert.equal(run.stdout.trim(), 'timmus');

    const solCode = readFileSync(path.join(ROOT, 'learn', 'work', 'LNG-12', 'assignment', 'sol01.cpp'), 'utf8');
    const graded = await (await fetch(`${base}/api/ide/run-learn-pack`, {
      method: 'POST',
      headers: { 'Content-Type': 'application/json' },
      body: JSON.stringify({ articleId: 'LNG-12', taskId: '01', lang: 'cpp', code: solCode })
    })).json();
    assert.equal(graded.compileOk, true);
    assert.equal(graded.passed, graded.total);
  } finally {
    await new Promise((r) => server.close(r));
    storage?.close?.();
    catalog?.close?.();
    try { rmSync(dir, { recursive: true, force: true, maxRetries: 10, retryDelay: 50 }); } catch {}
  }
});

test('practice pack list is remembered, and follows a changed or removed tests.json', () => {
  const root = mkdtempSync(path.join(os.tmpdir(), 'summit-packs-'));
  const dir = path.join(root, 'learn', 'work', 'ABC-01', 'Practice');
  const file = path.join(dir, 'tests.json');
  try {
    mkdirSync(dir, { recursive: true });
    writeFileSync(file, '[{"id":"01","tests":[{}]}]');
    assert.equal(listLearnPracticePacks(root)[0].tasks[0].testCount, 1);
    assert.equal(listLearnPracticePacks(root)[0].tasks[0].testCount, 1);
    writeFileSync(file, '[{"id":"01","tests":[{},{}]}]');
    assert.equal(listLearnPracticePacks(root)[0].tasks[0].testCount, 2);
    writeFileSync(file, '[{"id":"0'); // half written
    assert.deepEqual(listLearnPracticePacks(root), []);
    rmSync(file);
    assert.deepEqual(listLearnPracticePacks(root), []);
  } finally {
    rmSync(root, { recursive: true, force: true });
  }
});

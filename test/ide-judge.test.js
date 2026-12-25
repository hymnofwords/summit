import test from 'node:test';
import assert from 'node:assert/strict';
import { mkdtempSync, rmSync } from 'node:fs';
import os from 'node:os';
import path from 'node:path';
import { initialCases } from '../public/ide-judge.js';
import { compileAndRun, extractSamplesFromHtml, extractSamplesFromText, firstDifference, judgeNote, runBatchTests } from '../src/core/runner.js';
import { createSummitApp } from '../src/server.js';

test('Offline archive labels, CF rows, entities, CSES examples and hidden details', () => {
  const html = '<h3>Input</h3><pre>n</pre><h3>Output</h3><pre>answer</pre>' +
    '<h4>Sample 1 · input</h4><pre>&#x27;&amp;</pre><h4>Output</h4><pre>  3\n</pre>' +
    '<details><h4>Sample 2 · input</h4><pre>secret</pre><h4>Output</h4><pre>secret</pre></details>';
  assert.deepEqual(extractSamplesFromHtml(html), [{ name: 'Sample 1', input: "'&", expected: '  3' }]);
  const cf = '<div class="input"><pre><div>3</div><div>1 2 3</div></pre></div><div class="output"><pre>6</pre></div>';
  assert.equal(extractSamplesFromHtml(cf)[0].input, '3\n1 2 3');
  assert.equal(extractSamplesFromHtml('<p>Input:</p><pre>3</pre><p>Output:</p><pre>3 10</pre>')[0].expected, '3 10');
});

test('Text importer pairs numbered cases, ignores format prose and preserves spaces', () => {
  const input = '-----Sample Input 1:-----\n  42\n-----Sample Input 2:-----\n9\n' +
    '-----Sample Output 2:-----\n3\n-----Sample Output 1:-----\n6\n-----Explanation-----\nProse';
  assert.deepEqual(extractSamplesFromText(input).map(t => [t.input, t.expected]), [['9','3'],['  42','6']]);
  assert.deepEqual(extractSamplesFromText('Input\nRead an integer.\nOutput\nPrint the result.'), []);
  assert.deepEqual(extractSamplesFromText('Sample Input 1\n99\nSample Output 2\n0'), []);
  assert.equal(extractSamplesFromText('-----Examples-----\nInput\n5\nOutput\n6\n\nProse')[0].expected, '6');
  assert.equal(extractSamplesFromText('SAMPLE INPUT:\n\n5\n10\n\nINPUT DETAILS:\nMore\nSAMPLE OUTPUT:\n\n15\n\nDetails')[0].input, '5\n10');
  assert.equal(extractSamplesFromText('**Input 1**\n\n```\nfoo\n\nbar\n```\n**Output 1**\n```\n5\n```')[0].input, 'foo\n\nbar');
});

test('Saved cases survive newly available samples and removed samples stay removed', () => {
  const samples = [{ name: 'Sample 1', input: '8', expected: 'YES' }];
  const custom = { name: 'Custom 1', input: '3', expected: 'NO' };
  const imported = initialCases(samples, { tests: [custom] });
  assert.equal(imported.tests.length, 2);
  imported.tests[1].expected = 'edited';
  assert.deepEqual(initialCases(samples, imported), imported);
  imported.tests.pop();
  assert.deepEqual(initialCases(samples, imported).tests, [custom]);
});

test('Mismatch location respects line boundaries, exact integers and floating point tolerance', () => {
  assert.equal(firstDifference(' 42   1.0000001\r\n','42 1'), null);
  assert.equal(firstDifference('1e-6','0.000001'), null);
  assert.ok(firstDifference('9007199254740992','9007199254740993'));
  assert.deepEqual(firstDifference('1\n2 3','1\n2 4'), { line: 2, token: 2, got: '3', expected: '4' });
  assert.deepEqual(firstDifference('1','1\n2'), { line: 2, token: 1, got: null, expected: '2' });
});

test('Stopping a batch skips queued cases and unchecked output never counts as accepted', () => {
  const log = [];
  const result = runBatchTests({ lang: 'python', code: "print('x')", tests: [{ check: false }, {}] },
    { onResult: item => log.push(item), cancelled: () => log.length > 0 });
  assert.equal(log[0].status, 'OK');
  assert.equal(result.passed, 0);
  assert.equal(result.results.length, 1);
  assert.equal(result.status, 'STOPPED');
  assert.throws(() => runBatchTests({ code: 'x', tests: Array(51).fill({}) }), /50/);
});

test('Judge HTTP streams results, preserves normal JSON and grades real offline examples', async () => {
  const dir = mkdtempSync(path.join(os.tmpdir(), 'summit-judge-test-'));
  const app = createSummitApp({ dataDir: dir });
  const { server } = app;
  await new Promise(resolve => server.listen(0, '127.0.0.1', resolve));
  const base = `http://127.0.0.1:${server.address().port}`;
  const submit = (payload, stream = false) => fetch(base + '/api/ide/test', {
    method: 'POST', headers: { 'Content-Type': 'application/json', Accept: stream ? 'application/x-ndjson' : 'application/json' },
    body: JSON.stringify(payload)
  });
  try {
    const { samples } = await (await fetch(base + '/api/ide/samples?id=Codeforces%3A126%2FB')).json();
    assert.deepEqual(samples.map(t => [t.input, t.expected]), [['fixprefixsuffix','fix'],['abcdabc','Just a legend']]);
    const code = '#include <iostream>\nint main(){std::cout<<"fix";}';
    const batch = await submit({ code, tests: samples }, true);
    const events = (await batch.text()).trim().split('\n').map(line => JSON.parse(line));
    assert.deepEqual(events.slice(0,2).map(e => e.item.status), ['AC','WA']);
    assert.equal(events[2].result.passed, 1);
    assert.equal(events[1].item.diff.expected, 'Just');
    const regular = await submit({ lang: 'python', code: 'print(input())', tests: [{ input:'42', expected:'42' }] });
    assert.equal((await regular.json()).results[0].status, 'AC');
    const invalid = await submit({ lang: 'python', code: 'pass', tests: [] });
    assert.equal(invalid.status, 400);
    const ce = await submit({ lang: 'python', code: 'print(', tests: samples }, true);
    assert.equal((await ce.json()).result.status, 'CE');
  } finally {
    await new Promise(resolve => server.close(resolve));
    app.learn.close();
    app.bookManager.close();
    app.storage.close();
    app.catalog.close?.();
    rmSync(dir, { recursive: true, force: true, maxRetries: 5 });
  }
});

test('Archive quirks: no-input tasks, lost inputs, labels on one line, prose after outputs', () => {
  const text = (body) => extractSamplesFromText(body).map(t => [t.input, t.expected]);
  assert.deepEqual(text('## Sample Input 1\n```\nNone\n```\n## Sample Output 1\n```\n51\n```'), [['', '51']]);
  assert.deepEqual(text('## Sample Input 1\n```\n4 2\n```\n## Sample Output 1\n```\n1\n```\n## Sample Input 2\n```\nNone\n```\n## Sample Output 2\n```\n2\n```'), [['4 2', '1']]);
  assert.deepEqual(text('## Sample Input 1\n```\nNone\n```\n## Sample Output 1\n```\n1 1\n:\n```'), []);
  assert.deepEqual(text('-----Example:-----Input:\n2 3Output:\n5'), [['2 3', '5']]);
  // A SPOJ record without its output is missing data, not a test for empty output
  assert.deepEqual(extractSamplesFromText('Example\nInput:\n5\n\nOutput:\n\n', { emptyOutput: false }), []);
});

test('Judge notes: interactive tasks and tasks with several correct answers', () => {
  assert.equal(judgeNote('<p>This is an <b>interactive</b> problem.</p>'), 'interactive');
  assert.equal(judgeNote('If there are multiple answers, you may print any of them.'), 'several');
  assert.equal(judgeNote('Any valid Euler tour will be accepted.'), 'several');
  assert.equal(judgeNote('How many different values can f(a) have, where a is an arbitrary array?'), null);
  assert.equal(judgeNote('You can print each letter in any case.'), null);
  assert.equal(judgeNote('There are multiple test cases. For any pair of numbers print the sum.'), null);
});

test('Runner: unread input, deep recursion, crash text, and cin mixed with scanf', () => {
  const run = (code, stdin = '') => compileAndRun({ lang: 'cpp', code: '#include <bits/stdc++.h>\nusing namespace std;\n' + code, stdin });
  // A foreign libstdc++ first on PATH must not reach compiled programs
  const mixed = run('int main(){string w;cin>>w;long long a=-1,b=-1;scanf("%lld",&a);cin>>b;printf("%s %lld %lld",w.c_str(),a,b);}', 'word\n5 2\n');
  assert.equal(mixed.stdout, 'word 5 2');
  assert.equal(run('int main(){puts("early");}', '1 '.repeat(250000)).status, 'OK');
  const deep = run('int f(int n){volatile int x=n;return n?f(n-1)+1:x;}int main(){cout<<f(1000000);}');
  assert.equal(deep.stdout, '1000000', deep.stderr);
  const crash = run('int main(){volatile int*p=nullptr;*p=1;}');
  assert.equal(crash.status, 'RE');
  if (process.platform === 'win32') assert.match(crash.stderr, /Segmentation fault/);
});

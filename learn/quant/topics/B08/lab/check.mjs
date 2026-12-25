/**
 * Runs the lab script, the code printed in lesson 05, and independently recounts
 * assessment/answers.json.
 * Run: node learn/quant/topics/B08/lab/check.mjs
 */

import assert from 'node:assert/strict';
import { execFileSync } from 'node:child_process';
import { readFileSync } from 'node:fs';
import path from 'node:path';
import { fileURLToPath } from 'node:url';

const __dirname = path.dirname(fileURLToPath(import.meta.url));
const pyScript = path.join(__dirname, 'clocks_lab.py');

const out = execFileSync('python', [pyScript], { encoding: 'utf8' });
assert.match(out, /B08 clocks_lab\.py PASS/);

assert.match(out, /A at 10:05 without matching names gets B 8/);
assert.match(out, /B 10:24: nothing/);

// The code printed in lesson 05 must run and give what the lesson says.
const lesson = readFileSync(path.join(__dirname, '../05.md'), 'utf8');
const code = /```python\n([\s\S]*?)```/.exec(lesson)[1];
assert.match(execFileSync('python', ['-c', code], { encoding: 'utf8' }), /\[1\.2, nan\]/);

// Independent recount of assessment/answers.json
const key = JSON.parse(readFileSync(path.join(__dirname, '../assessment/answers.json'), 'utf8')).answers;
const near = (a, b, tol = 1e-6) => assert.ok(Math.abs(a - b) <= tol, `${a} is not within ${tol} of ${b}`);

// QT-B08.X1: K=40 at 14:00, K=42 at 14:20, max age 12 min; 5-min bar [14:40, 14:45)
const x1 = key['QT-B08.X1'].fields;
assert.equal(40, x1.at1408.value);
assert.equal(14 * 60 + 8 - (14 * 60 + 0), x1.age1408.value);
assert.equal(42, x1.at1422.value);
assert.equal('nothing', x1.at1415.value); // 15 min old > 12 min stale limit
assert.equal(45, x1.barMinute.value);

// QT-B08.X2: NY DST fall-back: 01:50 EDT (05:50 UTC) to 01:20 EST (06:20 UTC); 3-day avg before day 5
const x2 = key['QT-B08.X2'].fields;
const t1UtcMin = (1 + 4) * 60 + 50;
const t2UtcMin = (1 + 5) * 60 + 20;
assert.equal(t2UtcMin - t1UtcMin, x2.gap.value);
assert.equal(Math.floor(t2UtcMin / 60), x2.utcHour.value);
near((22 + 27 + 23) / 3, x2.average.value, x2.average.tolerance);

console.log('B08 lab check PASS · clocks, DST, lesson-05 snippet & answer recounts verified');

/**
 * Runs the lab script and recounts the lab, the lessons and the questions separately.
 * Run: node learn/quant/topics/S06/lab/check.mjs
 */

import assert from 'node:assert/strict';
import { execFileSync } from 'node:child_process';
import { readFileSync } from 'node:fs';
import path from 'node:path';
import { fileURLToPath } from 'node:url';

const __dirname = path.dirname(fileURLToPath(import.meta.url));
const out = execFileSync('python', [path.join(__dirname, 'governance_lab.py')], { encoding: 'utf8' });
assert.match(out, /S06 governance_lab\.py PASS/);
assert.match(out, /release 4: order refused, day -980/);
const near = (a, b, tol) => assert.ok(Math.abs(a - b) <= tol, `${a} is not near ${b}`);

// The table a student sees must be the table the script uses.
const rows = readFileSync(path.join(__dirname, 'prompt.md'), 'utf8').split(/\r?\n/)
  .filter((l) => /^\| \d+ \|/.test(l)).map((l) => l.replace(/−/g, '-').split('|').slice(1, -1).map(parseFloat));
assert.equal(rows.length, 20);
const days = (test) => rows.filter(test).map(([d]) => d);
assert.deepEqual(days((r) => r[1] < 475), [6]);
assert.deepEqual(days((r) => Math.abs(r[2] - 4) > 0.3), [11, 12, 13, 14, 15, 16, 17, 18, 19, 20]);
assert.deepEqual(days((r) => r[3] > 10), [16, 17, 18, 19, 20]);
assert.deepEqual(days((r) => r[4] > 1), [17]);
const paper = rows.reduce((a, r) => a + r[5], 0) / 20;
near(10 - paper - 2 - 1.5 - 3, 1.3, 1e-9);

// Lesson 2: steps of luck.
near((0.47 - 0.54) / Math.sqrt((0.54 * 0.46) / 100), -1.4, 0.01);
near((0.47 - 0.54) / Math.sqrt((0.54 * 0.46) / 400), -2.8, 0.01);
near(1 - 0.99 ** 50, 0.395, 0.001);

const key = JSON.parse(readFileSync(path.join(__dirname, '../assessment/answers.json'), 'utf8')).answers;
const x1 = key['QT-S06.X1'].fields;
near(15 - 6 - (2.5 + (7 - 5) + 3), x1.rest.value, 1e-9);
near((20.6 - 20) / (5 / Math.sqrt(400)), x1.steps.value, 1e-9);
const x2 = key['QT-S06.X2'].fields;
near(-1250 - (400 * (23.5 - 25) + 150 * (23.5 - 26) - 15), x2.rest.value, 1e-9);
assert.equal(3 + 12 - 8, x2.age.value);

console.log('S06 lab check PASS');

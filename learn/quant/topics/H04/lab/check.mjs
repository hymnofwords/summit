/**
 * Runs the lab script and recounts the questions separately.
 * Run: node learn/quant/topics/H04/lab/check.mjs
 */

import assert from 'node:assert/strict';
import { execFileSync } from 'node:child_process';
import { readFileSync } from 'node:fs';
import path from 'node:path';
import { fileURLToPath } from 'node:url';

const __dirname = path.dirname(fileURLToPath(import.meta.url));
const pyScript = path.join(__dirname, 'overfit_lab.py');

const out = execFileSync('python', [pyScript], { encoding: 'utf8' });
assert.match(out, /H04 overfit_lab\.py PASS/);

const key = JSON.parse(readFileSync(path.join(__dirname, '../assessment/answers.json'), 'utf8')).answers;
const x1 = key['QT-H04.X1'].fields;
const x2 = key['QT-H04.X2'].fields;
const near = (a, b) => assert.ok(Math.abs(a - b) < 0.006, `${a} is not ${b}`);
near(120 * 0.05, x1.luck.value);
near((180 / 200) * 100, x1.share.value);
const [A, B, C, D] = [[2, 6], [4, 1], [7, 3], [3, 5]];
const mixed = [0, 1].map((k) => B[k] + (C[k] - D[k]) / 2);
near(mixed[0], x2.mixX.value);
near(mixed[1], x2.mixY.value);
const error = ([x, y]) => (x - 5) ** 2 + y ** 2;
near(error([A[0], mixed[1]]), x2.error.value);
assert.ok(error([A[0], mixed[1]]) < error(A));
near(196 * 0.05, x2.total.value);
assert.match(out, /best in year 1: rule 9, 3\.00, then -0\.30/);

console.log('H04 lab check PASS');

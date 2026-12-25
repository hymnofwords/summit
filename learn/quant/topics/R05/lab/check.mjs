/**
 * Independent verification check for R05 lab: executes lab/explain_lab.py
 * and independently recounts assessment/answers.json.
 * Run: node learn/quant/topics/R05/lab/check.mjs
 */

import assert from 'node:assert/strict';
import { execFileSync } from 'node:child_process';
import { readFileSync } from 'node:fs';
import path from 'node:path';
import { fileURLToPath } from 'node:url';

const __dirname = path.dirname(fileURLToPath(import.meta.url));
const pyScript = path.join(__dirname, 'explain_lab.py');

const out = execFileSync('python', [pyScript], { encoding: 'utf8' });
assert.match(out, /R05 explain_lab\.py PASS/);
assert.match(out, /cluster_align: \[0, 0, 1, 1\] -> \[1, 1, 0, 0\]/);

const key = JSON.parse(readFileSync(path.join(__dirname, '../assessment/answers.json'), 'utf8')).answers;
const near = (a, b, tol = 1e-6) => assert.ok(Math.abs(a - b) <= tol, `${a} is not within ${tol} of ${b}`);

// QT-R05.X1: A=B=[1,2,3], y=[3,6,9], f=1.5A+1.5B, shuf=[3,1,2]; ref=(0.6,0.8), cur=(-0.8,-0.6)
const x1 = key['QT-R05.X1'].fields;
const A = [1, 2, 3], B = [1, 2, 3], y = [3, 6, 9], sh = [3, 1, 2];
const mse = (pred) => pred.reduce((s, p, i) => s + (p - y[i]) ** 2, 0) / y.length;
near(mse(sh.map((a, i) => 1.5 * a + 1.5 * B[i])), x1.single.value, x1.single.tolerance);
near(mse(sh.map((a, i) => 1.5 * a + 1.5 * sh[i])), x1.group.value, x1.group.tolerance);
const dot = 0.6 * -0.8 + 0.8 * -0.6;
near(dot, x1.dot.value, x1.dot.tolerance);
near(dot < 0 ? 0.8 : -0.8, x1.first.value, x1.first.tolerance);

// QT-R05.X2: Jan=(0.6,0.8), Feb=(-0.6,-0.8), Mar=(0.8,-0.6); Feb returns (1%, 2%)
const x2 = key['QT-R05.X2'].fields;
const rawFeb = -0.6 * 1 + -0.8 * 2;
const alignedFeb = 0.6 * 1 + 0.8 * 2;
const dotMar = 0.6 * 0.8 + 0.8 * -0.6;
near(rawFeb, x2.raw.value, x2.raw.tolerance);
near(alignedFeb, x2.aligned.value, x2.aligned.tolerance);
near(dotMar, x2.march.value, x2.march.tolerance);
assert.equal('A different direction', x2.verdict.value);

console.log('R05 lab check PASS · grouped permutation, PCA sign alignment, cluster matching & answer recounts verified');

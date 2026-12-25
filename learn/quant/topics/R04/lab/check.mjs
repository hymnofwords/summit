/**
 * Independent verification check for R04 lab: executes lab/ensembles_lab.py
 * and independently recounts assessment/answers.json.
 * Run: node learn/quant/topics/R04/lab/check.mjs
 */

import assert from 'node:assert/strict';
import { execFileSync } from 'node:child_process';
import { readFileSync } from 'node:fs';
import path from 'node:path';
import { fileURLToPath } from 'node:url';

const __dirname = path.dirname(fileURLToPath(import.meta.url));
const pyScript = path.join(__dirname, 'ensembles_lab.py');

const out = execFileSync('python', [pyScript], { encoding: 'utf8' });
assert.match(out, /R04 ensembles_lab\.py PASS/);
assert.match(out, /random_oob_acc=/);
assert.match(out, /brier=0\.250/);

const key = JSON.parse(readFileSync(path.join(__dirname, '../assessment/answers.json'), 'utf8')).answers;
const near = (a, b, tol = 1e-6) => assert.ok(Math.abs(a - b) <= tol, `${a} is not within ${tol} of ${b}`);

// QT-R04.X1: 10-day overlapping labels, test starts row 300; forecast 0.9 vs base 0.7
const x1 = key['QT-R04.X1'].fields;
assert.equal('51% on later rows', x1.evidence.value);
assert.equal(300 - 10, x1.lastRow.value);
near(0.7 * (0.9 - 1) ** 2 + 0.3 * 0.9 ** 2, x1.brier.value, x1.brier.tolerance);
near(0.7 * (0.7 - 1) ** 2 + 0.3 * 0.7 ** 2, x1.base.value, x1.base.tolerance);

// QT-R04.X2: y=[10,6,-2,-6], split between x=2 and x=3, lr=0.25
const x2 = key['QT-R04.X2'].fields;
const y = [10, 6, -2, -6];
const f0 = y.reduce((a, b) => a + b, 0) / y.length;
const res0 = y.map((v) => v - f0);
const leftMean = (res0[0] + res0[1]) / 2;
const rightMean = (res0[2] + res0[3]) / 2;
const f1 = [f0 + 0.25 * leftMean, f0 + 0.25 * leftMean, f0 + 0.25 * rightMean, f0 + 0.25 * rightMean];
const sse1 = y.reduce((acc, v, i) => acc + (v - f1[i]) ** 2, 0);
near(f0, x2.start.value, x2.start.tolerance);
near(f1[0], x2.left.value, x2.left.tolerance);
near(sse1, x2.sse.value, x2.sse.tolerance);
assert.equal('60', x2.rounds.value);

console.log('R04 lab check PASS · bagging variance cut, OOB overlap leak, calibration & answer recounts verified');

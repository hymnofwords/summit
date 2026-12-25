/**
 * Independent verification check for R09 lab: executes lab/compute_lab.py
 * and independently recounts assessment/answers.json.
 * Run: node learn/quant/topics/R09/lab/check.mjs
 */

import assert from 'node:assert/strict';
import { execFileSync } from 'node:child_process';
import { readFileSync } from 'node:fs';
import path from 'node:path';
import { fileURLToPath } from 'node:url';

const __dirname = path.dirname(fileURLToPath(import.meta.url));
const pyScript = path.join(__dirname, 'compute_lab.py');

const out = execFileSync('python', [pyScript], { encoding: 'utf8' });
assert.match(out, /R09 compute_lab\.py PASS/);
assert.match(out, /parity_ok=True/);
assert.match(out, /worker_benchmark: parity_ok=True w1_val=16\.00 w4_val=16\.00/);
assert.match(out, /discrete_gap:/);

const key = JSON.parse(readFileSync(path.join(__dirname, '../assessment/answers.json'), 'utf8')).answers;
const near = (a, b, tol = 1e-6) => assert.ok(Math.abs(a - b) <= tol, `${a} is not within ${tol} of ${b}`);

// QT-R09.X1: exact 18.5 vs greedy 17.2; 240 tasks * 0.25ms, 3ms overhead, 6 workers
const x1 = key['QT-R09.X1'].fields;
near(18.5 - 17.2, x1.gap.value, x1.gap.tolerance);
near(240 * 0.25, x1.serial.value, x1.serial.tolerance);
near((240 * (0.25 + 3)) / 6, x1.fine.value, x1.fine.tolerance);
near((240 * 0.25 + 6 * 3) / 6, x1.coarse.value, x1.coarse.tolerance);

// QT-R09.X2: 30 load + 60/50 calc + 9 transfer; 90 / total; (60-57)/60 * 100
const x2 = key['QT-R09.X2'].fields;
const total = 30 + 60 / 50 + 9;
near(total, x2.total.value, x2.total.tolerance);
near(90 / total, x2.speed.value, x2.speed.tolerance);
near(((60 - 57) / 60) * 100, x2.gap.value, x2.gap.tolerance);
assert.equal('About twice as fast, with a worse result on the small case', x2.claim.value);

console.log('R09 lab check PASS · vectorised parity, exact optimality gap, overhead scaling & answer recounts verified');

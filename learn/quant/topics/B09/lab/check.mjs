/**
 * Independent verification check for B09 lab: executes lab/repro_report.py and
 * independently recounts assessment/answers.json.
 * Run: node learn/quant/topics/B09/lab/check.mjs
 */

import assert from 'node:assert/strict';
import { execFileSync } from 'node:child_process';
import { readFileSync } from 'node:fs';
import path from 'node:path';
import { fileURLToPath } from 'node:url';

const __dirname = path.dirname(fileURLToPath(import.meta.url));
const pyScript = path.join(__dirname, 'repro_report.py');

const out = execFileSync('python', [pyScript], { encoding: 'utf8' });
assert.match(out, /B09 repro_report\.py PASS/);

const key = JSON.parse(readFileSync(path.join(__dirname, '../assessment/answers.json'), 'utf8')).answers;
const near = (a, b, tol = 1e-6) => assert.ok(Math.abs(a - b) <= tol, `${a} is not within ${tol} of ${b}`);

// QT-B09.X1: [48, 50, null, 49, null, 53, 55, 54]
const x1 = key['QT-B09.X1'].fields;
const series = [48, 50, null, 49, null, 53, 55, 54];
const obs = series.filter((v) => v !== null);
assert.equal(obs.length, x1.nObs.value);
assert.equal(series.length - obs.length, x1.nMissing.value);
near(obs.reduce((a, b) => a + b, 0) / obs.length, x1.meanObs.value, x1.meanObs.tolerance);
assert.equal(2, x1.lineSegments.value); // [48,50] and [53,55,54]
assert.equal(1, x1.isolatedDots.value); // [49]

// QT-B09.X2: morning (50,52,54) vs evening (50,58,54)
const x2 = key['QT-B09.X2'].fields;
near((50 + 52 + 54) / 3, x2.meanMorning.value, x2.meanMorning.tolerance);
near((50 + 58 + 54) / 3, x2.meanEvening.value, x2.meanEvening.tolerance);

console.log('B09 lab check PASS · order-invariant reproducible report, gapped chart & answer recounts verified');

/**
 * Independent verification check for B06 lab: executes lab/arrays_lab.py and
 * independently recounts assessment/answers.json.
 * Run: node learn/quant/topics/B06/lab/check.mjs
 */

import assert from 'node:assert/strict';
import { execFileSync } from 'node:child_process';
import { readFileSync } from 'node:fs';
import path from 'node:path';
import { fileURLToPath } from 'node:url';

const __dirname = path.dirname(fileURLToPath(import.meta.url));
const pyScript = path.join(__dirname, 'arrays_lab.py');

const out = execFileSync('python', [pyScript], { encoding: 'utf8' });
assert.match(out, /B06 arrays_lab\.py PASS/);

const key = JSON.parse(readFileSync(path.join(__dirname, '../assessment/answers.json'), 'utf8')).answers;
const near = (a, b, tol = 1e-6) => assert.ok(Math.abs(a - b) <= tol, `${a} is not within ${tol} of ${b}`);

// QT-B06.X1: 6 prices -> 5 returns; (4,1)*(4,) -> 16; 10 float64 -> 80 bytes; MATLAB p(3:6) -> Python start 2
const x1 = key['QT-B06.X1'].fields;
assert.equal(6 - 1, x1.returnCount.value);
assert.equal(4 * 4, x1.broadcastElements.value);
assert.equal(10 * 8, x1.copyBytes.value);
assert.equal(3 - 1, x1.pythonStartIdx.value);

// QT-B06.X2: 600000 * 4200 in int32; 30000^2 * 8 bytes in GB (1e9)
const x2 = key['QT-B06.X2'].fields;
const trueVal = 600000 * 4200;
const wrapped = Int32Array.of(Math.imul(600000, 4200))[0];
near(trueVal, x2.trueValue.value, x2.trueValue.tolerance);
near(wrapped, x2.wrappedValue.value, x2.wrappedValue.tolerance);
near((30000 * 30000 * 8) / 1e9, x2.gigabytes.value, x2.gigabytes.tolerance);

console.log('B06 lab check PASS · NumPy parity, shape guards, copy isolation, stability & answer recounts verified');

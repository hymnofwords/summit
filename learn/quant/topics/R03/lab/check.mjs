/**
 * Independent verification check for R03 lab: executes lab/reg_lab.py
 * and independently recounts assessment/answers.json.
 * Run: node learn/quant/topics/R03/lab/check.mjs
 */

import assert from 'node:assert/strict';
import { execFileSync } from 'node:child_process';
import { readFileSync } from 'node:fs';
import path from 'node:path';
import { fileURLToPath } from 'node:url';

const __dirname = path.dirname(fileURLToPath(import.meta.url));
const pyScript = path.join(__dirname, 'reg_lab.py');

const out = execFileSync('python', [pyScript], { encoding: 'utf8' });
assert.match(out, /R03 reg_lab\.py PASS/);
assert.match(out, /zeros: Ridge=0\/20 Lasso=/);

const key = JSON.parse(readFileSync(path.join(__dirname, '../assessment/answers.json'), 'utf8')).answers;
const near = (a, b, tol = 1e-6) => assert.ok(Math.abs(a - b) <= tol, `${a} is not within ${tol} of ${b}`);

// QT-R03.X1: orthogonal inputs with sum(x^2)=10, x1.y=30, x2.y=4; ridge lambda=10, lasso lambda=12; 3 outer x 4 inner
const x1 = key['QT-R03.X1'].fields;
near(4 / (10 + 10), x1.ridge2.value, x1.ridge2.tolerance);
near(Math.max(0, 30 - 12 / 2) / 10, x1.lasso1.value, x1.lasso1.tolerance);
near(Math.max(0, 4 - 12 / 2) / 10, x1.lasso2.value, x1.lasso2.tolerance);
assert.equal(3 * (4 + 1), x1.fits.value);

// QT-R03.X2: step 3 leaks; noise=4 (80 inputs, 10 picked on full data); netA=9-0.8*12, netB=4-0.1*12
const x2 = key['QT-R03.X2'].fields;
assert.equal('3', x2.leak.value);
near(9 - 0.8 * 12, x2.netA.value, x2.netA.tolerance);
near(4 - 0.1 * 12, x2.netB.value, x2.netB.tolerance);
near(80 * 0.05, x2.noise.value, x2.noise.tolerance);

console.log('R03 lab check PASS · Ridge vs Lasso, fold-local knots & answer recounts verified');

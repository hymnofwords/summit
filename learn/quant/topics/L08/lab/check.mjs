/**
 * Independent verification check for L08 lab: executes lab/rv_spread_lab.py
 * and independently recounts assessment/answers.json.
 * Run: node learn/quant/topics/L08/lab/check.mjs
 */

import assert from 'node:assert/strict';
import { execFileSync } from 'node:child_process';
import { readFileSync } from 'node:fs';
import path from 'node:path';
import { fileURLToPath } from 'node:url';

const __dirname = path.dirname(fileURLToPath(import.meta.url));
const pyScript = path.join(__dirname, 'rv_spread_lab.py');

const out = execFileSync('python', [pyScript], { encoding: 'utf8' });
assert.match(out, /L08 rv_spread_lab\.py PASS/);
assert.match(out, /standalone_margin=\$12000/);

const key = JSON.parse(readFileSync(path.join(__dirname, '../assessment/answers.json'), 'utf8')).answers;
const near = (a, b, tol = 1e-6) => assert.ok(Math.abs(a - b) <= tol, `${a} is not within ${tol} of ${b}`);

// QT-L08.X1: 1 A (dvol 2400, margin 7500) vs n B (dvol 700, margin 1900)
const x1 = key['QT-L08.X1'].fields;
const nB = Math.round(2400 / 700);
assert.equal(nB, x1.contractsB.value);
near(2400 - nB * 700, x1.residual.value, x1.residual.tolerance);
near(2400, x1.missingB.value, x1.missingB.tolerance);
near(7500 + nB * 1900, x1.margin.value, x1.margin.tolerance);

// QT-L08.X2: 3m/6m/12m fly (+1, -2, +1), fee 2.00/side
const x2 = key['QT-L08.X2'].fields;
near(1 * 1.5 - 2 * 1.5 + 1 * 1.5, x2.level.value, x2.level.tolerance);
near(1 * 0.3 - 2 * 0.6 + 1 * 1.2, x2.slope.value, x2.slope.tolerance);
near((1 + 2 + 1) * 2 * 2.0, x2.fees.value, x2.fees.tolerance);
assert.equal(2, x2.near.value);

console.log('L08 lab check PASS · multi-leg RV spreads, storage carry, leg risk & answer recounts verified');

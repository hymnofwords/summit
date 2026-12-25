/**
 * Independent verification check for B07 lab: executes lab/tables_lab.py and
 * independently recounts assessment/answers.json.
 * Run: node learn/quant/topics/B07/lab/check.mjs
 */

import assert from 'node:assert/strict';
import { execFileSync } from 'node:child_process';
import { readFileSync } from 'node:fs';
import path from 'node:path';
import { fileURLToPath } from 'node:url';

const __dirname = path.dirname(fileURLToPath(import.meta.url));
const pyScript = path.join(__dirname, 'tables_lab.py');

const out = execFileSync('python', [pyScript], { encoding: 'utf8' });
assert.match(out, /B07 tables_lab\.py PASS/);

const key = JSON.parse(readFileSync(path.join(__dirname, '../assessment/answers.json'), 'utf8')).answers;
const near = (a, b, tol = 1e-6) => assert.ok(Math.abs(a - b) <= tol, `${a} is not within ${tol} of ${b}`);

// QT-B07.X1: 3 AAPL * 2 ref + 2 MSFT * 1 ref = 8; extra 3; valid 5; 2 symbols -> 2 NaN returns
const x1 = key['QT-B07.X1'].fields;
assert.equal(3 * 2 + 2 * 1, x1.unguardedRows.value);
assert.equal(8 - 5, x1.extraRows.value);
assert.equal(5, x1.validRows.value);
assert.equal(2, x1.nanReturnCount.value);

// QT-B07.X2: A=[120,-40,30] (x2 in ref), B=[60,10], C=[-25]
const x2 = key['QT-B07.X2'].fields;
const sumA = 120 - 40 + 30, sumB = 60 + 10, sumC = -25;
near(sumA + sumB + sumC, x2.trueTotal.value, x2.trueTotal.tolerance);
assert.equal(3 * 2 + 2 + 1, x2.joinedRows.value);
near(2 * sumA + sumB + sumC, x2.joinedTotal.value, x2.joinedTotal.tolerance);

console.log('B07 lab check PASS · merge cardinality, pivot uniqueness, NaN safety & answer recounts verified');

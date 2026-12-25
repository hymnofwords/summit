/**
 * Independent verification check for R01 lab: executes lab/labels_lab.py
 * and independently recounts assessment/answers.json.
 * Run: node learn/quant/topics/R01/lab/check.mjs
 */

import assert from 'node:assert/strict';
import { execFileSync } from 'node:child_process';
import { readFileSync } from 'node:fs';
import path from 'node:path';
import { fileURLToPath } from 'node:url';

const __dirname = path.dirname(fileURLToPath(import.meta.url));
const pyScript = path.join(__dirname, 'labels_lab.py');

const out = execFileSync('python', [pyScript], { encoding: 'utf8' });
assert.match(out, /R01 labels_lab\.py PASS/);
assert.match(out, /ambig_unk=UNKNOWN ambig_con=-1/);
assert.match(out, /guard_blocked_before_label_end=True/);

const key = JSON.parse(readFileSync(path.join(__dirname, '../assessment/answers.json'), 'utf8')).answers;
const near = (a, b, tol = 1e-6) => assert.ok(Math.abs(a - b) <= tol, `${a} is not within ${tol} of ${b}`);

// QT-R01.X1: SHORT at bar 14, price 80, vol 2.5%, profit mult 2, stop mult 1, limit 6 bars, hit at bar 17
const x1 = key['QT-R01.X1'].fields;
near(80 * (1 - 2 * 0.025), x1.profit.value, x1.profit.tolerance);
near(80 * (1 + 1 * 0.025), x1.stop.value, x1.stop.tolerance);
assert.equal(14 + 6, x1.limit.value);
assert.equal(17, x1.labelEnd.value);
assert.equal(1, x1.meta.value);

// QT-R01.X2: P/Q/R/S trades at 50, barriers 52/48, limit 3
const x2 = key['QT-R01.X2'].fields;
assert.equal('Q', x2.wrong.value); // bar 2 high 52.4 >= 52 AND low 47.6 <= 48
assert.equal(2, x2.usable.value);  // at bar 2, P and R are resolved cleanly (Q is unknown, S ends at bar 3)
assert.equal(0, x2.metaS.value);   // S timed out without profit -> meta-label 0

console.log('R01 lab check PASS · dollar bars, CUSUM, triple-barrier ambiguity & answer recounts verified');

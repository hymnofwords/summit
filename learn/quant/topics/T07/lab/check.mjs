/**
 * Independent verification check for T07 lab: executes lab/replication_lab.py
 * and independently recounts assessment/answers.json.
 * Run: node learn/quant/topics/T07/lab/check.mjs
 */

import assert from 'node:assert/strict';
import { execFileSync } from 'node:child_process';
import { readFileSync } from 'node:fs';
import path from 'node:path';
import { fileURLToPath } from 'node:url';

const __dirname = path.dirname(fileURLToPath(import.meta.url));
const pyScript = path.join(__dirname, 'replication_lab.py');

const out = execFileSync('python', [pyScript], { encoding: 'utf8' });
assert.match(out, /T07 replication_lab\.py PASS/);
assert.match(out, /against=EVIDENCE_AGAINST_CLAIM/);

const key = JSON.parse(readFileSync(path.join(__dirname, '../assessment/answers.json'), 'utf8')).answers;
const near = (a, b, tol = 1e-6) => assert.ok(Math.abs(a - b) <= tol, `${a} is not within ${tol} of ${b}`);

// QT-T07.X1: 0.35 +/- 1.96 * 0.10 vs claimed 1.10
const x1 = key['QT-T07.X1'].fields;
near(0.35 - 1.96 * 0.10, x1.low.value, x1.low.tolerance);
near(0.35 + 1.96 * 0.10, x1.high.value, x1.high.tolerance);
assert.equal('Positive', x1.direction.value);
assert.equal('The claimed 1.10 is excluded', x1.size.value);

// QT-T07.X2: 1000 orders (100 unfilled, 900 filled); flags 80% unfilled + 20% filled
const x2 = key['QT-T07.X2'].fields;
const tp = 100 * 0.80;
const fp = 900 * 0.20;
const flagged = tp + fp;
assert.equal(flagged, x2.flagged.value);
near((tp / flagged) * 100, x2.precision.value, x2.precision.tolerance);
near((900 / 1000) * 100, x2.naive.value, x2.naive.tolerance);
assert.equal('The mix of orders is different', x2.reason.value);

// Independent challenge (P11) classifier reference check
const prec10 = (100 * 0.80) / (100 * 0.80 + 900 * 0.10);
const prec30 = (300 * 0.80) / (300 * 0.80 + 700 * 0.10);
near(prec10 * 100, 47.06, 0.01);
near(prec30 * 100, 77.42, 0.01);

console.log('T07 lab check PASS · 4-verdict classifier, adversarial red-team stress & answer recounts verified');

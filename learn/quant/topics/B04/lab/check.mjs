/**
 * Independent verification check for B04 lab: executes lab/parse_vendor.py and
 * independently recounts assessment/answers.json.
 * Run: node learn/quant/topics/B04/lab/check.mjs
 */

import assert from 'node:assert/strict';
import { execFileSync } from 'node:child_process';
import { readFileSync } from 'node:fs';
import path from 'node:path';
import { fileURLToPath } from 'node:url';

const __dirname = path.dirname(fileURLToPath(import.meta.url));
const pyScript = path.join(__dirname, 'parse_vendor.py');

const out = execFileSync('python', [pyScript], { encoding: 'utf8' });
assert.match(out, /B04 parse_vendor\.py PASS/);
assert.match(out, /3 valid \+ 2 explained rejects = 5 rows/);

const key = JSON.parse(readFileSync(path.join(__dirname, '../assessment/answers.json'), 'utf8')).answers;
const near = (a, b, tol = 1e-6) => assert.ok(Math.abs(a - b) <= tol, `${a} is not within ${tol} of ${b}`);

// QT-B04.X1: 8 CSV rows (5 valid, 3 rejects); 3-page fetch with Page 2 HTTP 500 -> publish 0
const x1 = key['QT-B04.X1'].fields;
assert.equal(5, x1.validCount.value);
assert.equal(3, x1.rejectCount.value);
assert.equal(5 + 3, x1.accountedTotal.value);
assert.equal(0, x1.publishedFromFailedFetch.value);

// QT-B04.X2: Tue 398 != 391+5 (2 unexplained); Thu 37/417
const x2 = key['QT-B04.X2'].fields;
assert.equal('Tuesday', x2.badDay.value);
assert.equal(398 - (391 + 5), x2.unexplained.value);
near((37 / 417) * 100, x2.thursdayRate.value, x2.thursdayRate.tolerance);

console.log('B04 lab check PASS · CSV reject accounting, pagination guards & answer recounts verified');

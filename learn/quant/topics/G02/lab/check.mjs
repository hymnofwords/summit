/**
 * Independent verification check for G02 lab: executes lab/pit_panel.py and
 * independently recounts assessment/answers.json.
 * Run: node learn/quant/topics/G02/lab/check.mjs
 */

import assert from 'node:assert/strict';
import { execFileSync } from 'node:child_process';
import { readFileSync } from 'node:fs';
import path from 'node:path';
import { fileURLToPath } from 'node:url';

const __dirname = path.dirname(fileURLToPath(import.meta.url));
const pyScript = path.join(__dirname, 'pit_panel.py');

const out = execFileSync('python', [pyScript], { encoding: 'utf8' });
assert.match(out, /G02 pit_panel\.py PASS/);

const key = JSON.parse(readFileSync(path.join(__dirname, '../assessment/answers.json'), 'utf8')).answers;
const near = (a, b, tol = 1e-6) => assert.ok(Math.abs(a - b) <= tol, `${a} is not within ${tol} of ${b}`);

// QT-G02.X1: eligible A(+14%), B(+4%), C(-54%); excluded D, E
const x1 = key['QT-G02.X1'].fields;
const honest = (14 + 4 - 54) / 3;
const fake = (14 + 4) / 2;
near(honest, x1.honestMeanPct.value, x1.honestMeanPct.tolerance);
near(fake, x1.fakeMeanPct.value, x1.fakeMeanPct.tolerance);
assert.equal(2, x1.excludedCount.value);
near(fake - honest, x1.biasGapPctPts.value, x1.biasGapPctPts.tolerance);

// QT-G02.X2: 31 March + 45 days = 15 May; R filed 29 May (14 days too early); P & Q public on 20 May
const x2 = key['QT-G02.X2'].fields;
const ruleDay = 45 - 30; // April has 30 days
assert.equal(ruleDay, x2.ruleDay.value);
assert.equal('R', x2.leakFirm.value);
assert.equal(29 - ruleDay, x2.leakDays.value);
assert.equal(2, x2.publicOn20May.value);

console.log('G02 lab check PASS · PIT vintages, exclusion counts, survivorship check & answer recounts verified');

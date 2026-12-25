/**
 * Independent verification check for R06 lab: executes lab/survival_lab.py
 * and independently recounts assessment/answers.json.
 * Run: node learn/quant/topics/R06/lab/check.mjs
 */

import assert from 'node:assert/strict';
import { execFileSync } from 'node:child_process';
import { readFileSync } from 'node:fs';
import path from 'node:path';
import { fileURLToPath } from 'node:url';

const __dirname = path.dirname(fileURLToPath(import.meta.url));
const pyScript = path.join(__dirname, 'survival_lab.py');

const out = execFileSync('python', [pyScript], { encoding: 'utf8' });
assert.match(out, /R06 survival_lab\.py PASS/);
assert.match(out, /cif_fill=/);
assert.match(out, /\(>1\.0\)/);

const key = JSON.parse(readFileSync(path.join(__dirname, '../assessment/answers.json'), 'utf8')).answers;
const near = (a, b, tol = 1e-6) => assert.ok(Math.abs(a - b) <= tol, `${a} is not within ${tol} of ${b}`);

// QT-R06.X1: S=0.90, 12 at risk, 3 fill at t=4; censor at t=6; log-rank 5 A & 15 B, 4 fills; CIF 0.35 & 0.45
const x1 = key['QT-R06.X1'].fields;
const s4 = 0.90 * (1 - 3 / 12);
near(s4, x1.s4.value, x1.s4.tolerance);
near(s4, x1.s6.value, x1.s6.tolerance);
near(4 * (5 / (5 + 15)), x1.expA.value, x1.expA.tolerance);
near(1 - 0.35 - 0.45, x1.open.value, x1.open.tolerance);

// QT-R06.X2: short fill=0.12, long fill=0.25*0.12=0.03, cancel=0.03
const x2 = key['QT-R06.X2'].fields;
const lamS = 0.12, lamL = 0.25 * 0.12, lamC = 0.03;
near(lamS / (lamS + lamC), x2.shortFill.value, x2.shortFill.tolerance);
near(lamL / (lamL + lamC), x2.longFill.value, x2.longFill.tolerance);
near(1 / (lamL + lamC), x2.wait.value, x2.wait.tolerance);
assert.equal('With constant fill rates and no cancellations', x2.four.value);

console.log('R06 lab check PASS · Kaplan-Meier, log-rank, competing-risks CIF & answer recounts verified');

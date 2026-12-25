/**
 * Independent verification check for B03 lab: executes lab/collections_lab.py and
 * independently recounts assessment/answers.json.
 * Run: node learn/quant/topics/B03/lab/check.mjs
 */

import assert from 'node:assert/strict';
import { execFileSync } from 'node:child_process';
import { readFileSync } from 'node:fs';
import path from 'node:path';
import { fileURLToPath } from 'node:url';

const __dirname = path.dirname(fileURLToPath(import.meta.url));
const pyScript = path.join(__dirname, 'collections_lab.py');

const out = execFileSync('python', [pyScript], { encoding: 'utf8' });
assert.match(out, /B03 collections_lab\.py PASS/);
assert.match(out, /\['F1', 'F2', 'F3'\]/);

const key = JSON.parse(readFileSync(path.join(__dirname, '../assessment/answers.json'), 'utf8')).answers;
const near = (a, b, tol = 1e-6) => assert.ok(Math.abs(a - b) <= tol, `${a} is not within ${tol} of ${b}`);

// QT-B03.X1: F10@500, F11@500, F10 dup, F12@560, F13@590
const x1 = key['QT-B03.X1'].fields;
const surv = [500, 500, 560, 590];
assert.equal(surv.length, x1.survivingCount.value);
near(surv[0] + surv[1] + surv[2], x1.firstWindowSum.value, x1.firstWindowSum.tolerance);
near((surv[0] + surv[1] + surv[2]) / 3, x1.firstWindowMean.value, x1.firstWindowMean.tolerance);
near(surv[1] + surv[2] + surv[3], x1.secondWindowSum.value, x1.secondWindowSum.tolerance);

// QT-B03.X2: [40, 42, 47, 45, 44, 50], reported sums [129, 134, 138, 141]; 20000 prices, window 250
const x2 = key['QT-B03.X2'].fields;
const px = [40, 42, 47, 45, 44, 50];
const rep = [129, 134, 138, 141];
const tru = [px[0] + px[1] + px[2], px[1] + px[2] + px[3], px[2] + px[3] + px[4], px[3] + px[4] + px[5]];
const firstBad = tru.findIndex((v, i) => v !== rep[i]) + 1;
assert.equal(firstBad, x2.firstWrong.value);
near(rep[1] + px[4] - rep[2], x2.wronglyRemoved.value, x2.wronglyRemoved.tolerance);
near(tru[3], x2.lastSum.value, x2.lastSum.tolerance);
assert.equal((20000 - 250 + 1) * 250, x2.slowReads.value);

console.log('B03 lab check PASS · dedup, tie-break sorting, deque rolling mean & answer recounts verified');

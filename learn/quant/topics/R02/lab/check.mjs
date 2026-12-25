/**
 * Independent verification check for R02 lab: executes lab/weights_lab.py
 * and independently recounts assessment/answers.json.
 * Run: node learn/quant/topics/R02/lab/check.mjs
 */

import assert from 'node:assert/strict';
import { execFileSync } from 'node:child_process';
import { readFileSync } from 'node:fs';
import path from 'node:path';
import { fileURLToPath } from 'node:url';

const __dirname = path.dirname(fileURLToPath(import.meta.url));
const pyScript = path.join(__dirname, 'weights_lab.py');

const out = execFileSync('python', [pyScript], { encoding: 'utf8' });
assert.match(out, /R02 weights_lab\.py PASS/);
assert.match(out, /conc=\[1, 2, 2, 3, 2, 1, 1, 1, 0, 1, 1\]/);
assert.match(out, /append_future_invariant=True/);

const key = JSON.parse(readFileSync(path.join(__dirname, '../assessment/answers.json'), 'utf8')).answers;
const near = (a, b, tol = 1e-6) => assert.ok(Math.abs(a - b) <= tol, `${a} is not within ${tol} of ${b}`);

// QT-R02.X1: U=[10..13], V=[12..15], W=[13..14], d=0.5, p=0.8
const x1 = key['QT-R02.X1'].fields;
const spans = { U: [10, 11, 12, 13], V: [12, 13, 14, 15], W: [13, 14] };
const concAt = (t) => Object.values(spans).filter((s) => s.includes(t)).length;
assert.equal(concAt(13), x1.conc.value);
const uniqV = spans.V.reduce((acc, t) => acc + 1 / concAt(t), 0) / spans.V.length;
near(uniqV, x1.uniq.value, x1.uniq.tolerance);
const w1 = -1 * (0.5 - 1 + 1) / 1;
const w2 = -w1 * (0.5 - 2 + 1) / 2;
near(w2, x1.w2.value, x1.w2.tolerance);
const p = 0.8;
const entropy = -(p * Math.log2(p) + (1 - p) * Math.log2(1 - p));
near(entropy, x1.entropy.value, x1.entropy.tolerance);

// QT-R02.X2: J=[0,1], K=[1,2], L=[5,6], J drawn first
const x2 = key['QT-R02.X2'].fields;
const cAfterJ = (t) => ([0, 1].includes(t) ? 1 : 0);
const avgU = (bars) => bars.reduce((a, t) => a + 1 / (cAfterJ(t) + 1), 0) / bars.length;
const uJ = avgU([0, 1]);
const uK = avgU([1, 2]);
const uL = avgU([5, 6]);
const sumU = uJ + uK + uL;
near(uL / sumU, x2.pL.value, x2.pL.tolerance);
near(uJ / sumU, x2.pJ.value, x2.pJ.tolerance);
assert.equal('It is possible but not shown', x2.claim.value);

console.log('R02 lab check PASS · concurrency, uniqueness, FFD vs d=1 & answer recounts verified');

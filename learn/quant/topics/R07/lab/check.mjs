/**
 * Independent verification check for R07 lab: executes lab/sequence_lab.py
 * and independently recounts assessment/answers.json.
 * Run: node learn/quant/topics/R07/lab/check.mjs
 */

import assert from 'node:assert/strict';
import { execFileSync } from 'node:child_process';
import { readFileSync } from 'node:fs';
import path from 'node:path';
import { fileURLToPath } from 'node:url';

const __dirname = path.dirname(fileURLToPath(import.meta.url));
const pyScript = path.join(__dirname, 'sequence_lab.py');

const out = execFileSync('python', [pyScript], { encoding: 'utf8' });
assert.match(out, /R07 sequence_lab\.py PASS/);
assert.match(out, /vs causal=0\.0/);
assert.match(out, /None->EXPLORATORY/);

const key = JSON.parse(readFileSync(path.join(__dirname, '../assessment/answers.json'), 'utf8')).answers;
const near = (a, b, tol = 1e-6) => assert.ok(Math.abs(a - b) <= tol, `${a} is not within ${tol} of ${b}`);

// QT-R07.X1: 5-step causal attention, step 2 equal scores on (4,8), conv width 4, +18k vs 23k-1.2k
const x1 = key['QT-R07.X1'].fields;
assert.equal((5 * 4) / 2, x1.blocked.value); // upper triangle strictly above diagonal
near((4 + 8) / 2, x1.att.value, x1.att.tolerance);
assert.equal(4 - 1, x1.pad.value);
near(18000 - (23000 - 1200), x1.net.value, x1.net.tolerance);

// QT-R07.X2: perturb from step 7 onward -> step 6 changes -> 1 step lookahead (centred width 3)
const x2 = key['QT-R07.X2'].fields;
assert.equal(6, x2.first.value);
assert.equal(10 - 7 + 1, x2.allowed.value); // steps 7,8,9,10
assert.equal(7 - 6, x2.ahead.value);
assert.equal('A centred window of width 3', x2.cause.value);

console.log('R07 lab check PASS · causal masking, future-perturbation test, provenance & answer recounts verified');

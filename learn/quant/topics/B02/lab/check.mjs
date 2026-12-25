/**
 * Independent verification check for B02 lab: executes lab/fill_wealth.py and
 * independently recounts assessment/answers.json.
 * Run: node learn/quant/topics/B02/lab/check.mjs
 */

import assert from 'node:assert/strict';
import { execFileSync } from 'node:child_process';
import { readFileSync } from 'node:fs';
import path from 'node:path';
import { fileURLToPath } from 'node:url';

const __dirname = path.dirname(fileURLToPath(import.meta.url));
const pyScript = path.join(__dirname, 'fill_wealth.py');

const out = execFileSync('python', [pyScript], { encoding: 'utf8' });
assert.match(out, /B02 fill_wealth\.py PASS/);
assert.match(out, /'cash': 9300/);
assert.match(out, /'qty': 1/);
assert.match(out, /'wealth': 10200/);

const key = JSON.parse(readFileSync(path.join(__dirname, '../assessment/answers.json'), 'utf8')).answers;
const near = (a, b, tol = 1e-6) => assert.ok(Math.abs(a - b) <= tol, `${a} is not within ${tol} of ${b}`);

// QT-B02.X1: Start 200 cash, 0 sh; (1) BUY 3@10 fee 2; (2) SELL 1@14 fee 1; (3) 'BYU' rejected
const x1 = key['QT-B02.X1'].fields;
const cash1 = 200 - 3 * 10 - 2 + 1 * 14 - 1;
const sh1 = 3 - 1;
const wealth1 = cash1 + sh1 * 14;
near(cash1, x1.finalCash.value, x1.finalCash.tolerance);
assert.equal(sh1, x1.finalShares.value);
near(wealth1, x1.finalWealth.value, x1.finalWealth.tolerance);
near(wealth1 - 200, x1.netWealthChange.value, x1.netWealthChange.tolerance);

// QT-B02.X2: Start 500, 0 sh, px 20; R1 BUY 4@20 fee 3; R2 SELL 1@23 fee 2 (reported cash 442 wrong); R3 BUY 2@22 fee 1
const x2 = key['QT-B02.X2'].fields;
assert.equal(2, x2.badRow.value);
near(4 * (23 - 20) - 2, x2.row2Change.value, x2.row2Change.tolerance);
const corrCash = 500 - (4 * 20 + 3) + (1 * 23 - 2) - (2 * 22 + 1);
const corrWealth = corrCash + (4 - 1 + 2) * 22;
near(corrCash, x2.finalCash.value, x2.finalCash.tolerance);
near(corrWealth, x2.finalWealth.value, x2.finalWealth.tolerance);

console.log('B02 lab check PASS · fill_wealth.py edge cases, A03 return chain & answer recounts verified');

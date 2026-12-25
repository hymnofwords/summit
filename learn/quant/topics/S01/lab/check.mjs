/**
 * Runs the lab script and recounts the lesson and question numbers separately.
 * Run: node learn/quant/topics/S01/lab/check.mjs
 */

import assert from 'node:assert/strict';
import { execFileSync } from 'node:child_process';
import { readFileSync } from 'node:fs';
import path from 'node:path';
import { fileURLToPath } from 'node:url';

const __dirname = path.dirname(fileURLToPath(import.meta.url));
const out = execFileSync('python', [path.join(__dirname, 'contracts_lab.py')], { encoding: 'utf8' });
assert.match(out, /S01 contracts_lab\.py PASS/);

// JavaScript itself shows what happens to a large ID written as a number.
const read = JSON.parse('[9007199254740992, 9007199254740993, 9007199254740995]').map((n) => BigInt(n).toString());
assert.deepEqual(read, ['9007199254740992', '9007199254740992', '9007199254740996']);
assert.equal(JSON.parse('"9007199254740993"'), '9007199254740993');

// Lesson 1 and lesson 3.
assert.equal(6.5 * 3600 * 20 * 5 / 1000 / 60, 39);
assert.equal(390 * 20 / 1000, 7.8);
assert.equal(500 ** 3, 125_000_000);
assert.equal(10e6 * 40 * 8, 3.2e9);

// The lab sheet, in whole ten-thousandths.
const kept = [[100, 413000n], [300, 412500n], [40, 199900n], [10, 200550n]];
assert.equal(kept.reduce((a, [q, p]) => a + BigInt(q) * p, 0n), 175051500n);

const key = JSON.parse(readFileSync(path.join(__dirname, '../assessment/answers.json'), 'utf8')).answers;
const x1 = key['QT-S01.X1'].fields;
assert.equal(18240 * 100, x1.newTicks.value);
assert.equal((250 * 18240) / 100, x1.money.value);
assert.equal(x1.money.value * 100, x1.twice.value);
const x2 = key['QT-S01.X2'].fields;
assert.equal((4e6 * 2 * 8) / 1e6, x2.columnMb.value);
assert.equal((4e6 * 25 * 8) / 1e6, x2.rowMb.value);
assert.equal((480 * 25 * 2) / 1000, x2.budget.value);

console.log('S01 lab check PASS');

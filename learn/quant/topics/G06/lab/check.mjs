/**
 * Runs the lab script and recounts the questions separately.
 * Run: node learn/quant/topics/G06/lab/check.mjs
 */

import assert from 'node:assert/strict';
import { execFileSync } from 'node:child_process';
import { readFileSync } from 'node:fs';
import path from 'node:path';
import { fileURLToPath } from 'node:url';

const __dirname = path.dirname(fileURLToPath(import.meta.url));
const pyScript = path.join(__dirname, 'order_fsm.py');

const out = execFileSync('python', [pyScript], { encoding: 'utf8' });
assert.match(out, /G06 order_fsm\.py PASS/);

const key = JSON.parse(readFileSync(path.join(__dirname, '../assessment/answers.json'), 'utf8')).answers;
const x1 = key['QT-G06.X1'].fields;
const x2 = key['QT-G06.X2'].fields;
const near = (a, b) => assert.ok(Math.abs(a - b) < 0.006, `${a} is not ${b}`);
// Straight from the messages, with each execution counted once.
near(10000 - 2 * 990, x1.finalCash.value);
near((6 - 2) * 1000, x1.reservedAfterFill.value);
near(500 - 4 * 25 - 24, x2.cash.value);
near((8 - 4 - 3) * 25, x2.reserved.value);
assert.match(out, /exchange cancels 4 of P +cash +1525 +reserved +1100 +free +425/);

console.log('G06 lab check PASS');

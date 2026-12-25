/**
 * Runs the lab script, the lesson code and a cash count for the first question.
 * Run: node learn/quant/topics/G08/lab/check.mjs
 */

import assert from 'node:assert/strict';
import { execFileSync } from 'node:child_process';
import { readFileSync } from 'node:fs';
import path from 'node:path';
import { fileURLToPath } from 'node:url';

const __dirname = path.dirname(fileURLToPath(import.meta.url));
const pyScript = path.join(__dirname, 'dual_backtest.py');

const out = execFileSync('python', [pyScript], { encoding: 'utf8' });
assert.match(out, /G08 dual_backtest\.py PASS/);

assert.match(out, /day 5: fill \+20, position \+10, cash 425\.00, wealth 925\.00/);

// The numbers in the first question, worked straight through as a cash account.
let cash = 1000;
cash -= 202 + 2;
assert.equal(cash + 204, 1000);
cash += 2 * 207 - 4;
const key = JSON.parse(readFileSync(path.join(__dirname, '../assessment/answers.json'), 'utf8')).answers;
assert.equal(cash - 199, key['QT-G08.X1'].fields.endingWealth.value);

// The code printed in lesson 02 must run and print what the lesson says.
const lesson = readFileSync(path.join(__dirname, '../02.md'), 'utf8');
const code = /```python\n([\s\S]*?)```/.exec(lesson)[1];
assert.match(execFileSync('python', ['-c', code], { encoding: 'utf8' }), /\[1000 1000 +997 +988\]/);

console.log('G08 lab check PASS');

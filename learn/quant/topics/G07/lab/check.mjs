/**
 * Runs the lab script and recounts the questions separately.
 * Run: node learn/quant/topics/G07/lab/check.mjs
 */

import assert from 'node:assert/strict';
import { execFileSync } from 'node:child_process';
import { readFileSync } from 'node:fs';
import path from 'node:path';
import { fileURLToPath } from 'node:url';

const __dirname = path.dirname(fileURLToPath(import.meta.url));
const pyScript = path.join(__dirname, 'shortfall_lab.py');

const out = execFileSync('python', [pyScript], { encoding: 'utf8' });
assert.match(out, /G07 shortfall_lab\.py PASS/);

const key = JSON.parse(readFileSync(path.join(__dirname, '../assessment/answers.json'), 'utf8')).answers;
const x1 = key['QT-G07.X1'].fields;
const x2 = key['QT-G07.X2'].fields;
const near = (a, b) => assert.ok(Math.abs(a - b) < 0.006, `${a} is not ${b}`);
// Shortfall as the difference between two accounts, with no parts.
const ideal = 50 * 205 - 50 * 200;
const real = 30 * 205 - (30 * 203 + 10);
near(ideal, x1.paperPnl.value);
near(ideal - real, x1.totalShortfall.value);
near(20 * (205 - 200), x1.oppCost.value);
assert.ok(Math.abs((Math.max(2, 120 * 0.01) / (120 * 25)) * 1e4 - x2.feeBp.value) < x2.feeBp.tolerance);
near(Math.sqrt(9), x2.rate.value);
near(9 * Math.sqrt(9), x2.money.value);

// The lab sheet's sale.
near(200 * 50 - (80 * 49.85 + 40 * 49.8 - 6 + 80 * 49.6), 58);
near(50_000 * (5.5 / 3) ** 2, 168055.555555);

console.log('G07 lab check PASS');

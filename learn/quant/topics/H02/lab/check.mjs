/**
 * Runs the lab script and recounts the questions separately.
 * Run: node learn/quant/topics/H02/lab/check.mjs
 */

import assert from 'node:assert/strict';
import { execFileSync } from 'node:child_process';
import { readFileSync } from 'node:fs';
import path from 'node:path';
import { fileURLToPath } from 'node:url';

const __dirname = path.dirname(fileURLToPath(import.meta.url));
const pyScript = path.join(__dirname, 'performance_lab.py');

const out = execFileSync('python', [pyScript], { encoding: 'utf8' });
assert.match(out, /H02 performance_lab\.py PASS/);

const key = JSON.parse(readFileSync(path.join(__dirname, '../assessment/answers.json'), 'utf8')).answers;
const x1 = key['QT-H02.X1'].fields;
const x2 = key['QT-H02.X2'].fields;
const near = (a, b) => assert.ok(Math.abs(a - b) < 0.006, `${a} is not ${b}`);
near((100 / 125 - 1) * 100, x1.maxDdPct.value);
near((110 / 125 - 1) * 100, x1.currentDdPct.value);
assert.ok(Math.abs((125 / 110 - 1) * 100 - x1.needed.value) < x1.needed.tolerance);
near(0.8 * 2 - 0.2 * 12, x1.expectancyVal.value);
near((5500 / 5000) * (9000 / 10000) * 100 - 100, x2.twr.value);
near(9000 - 5000 - 4500, x2.gain.value);
near((Math.sqrt(1.69) - 1) * 100, x2.growth.value);
assert.match(out, /strategy 14\.35% .* investor gained 310, 2\.41%/);
assert.match(out, /yearly Sharpe 1\.46, yearly Sortino 3\.79/);
assert.match(out, /path C:.*deepest fall -30\.0%.*now -20\.0%, recovered False/);

console.log('H02 lab check PASS');

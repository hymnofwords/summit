/**
 * Runs the lab script and recounts the questions separately.
 * Run: node learn/quant/topics/G04/lab/check.mjs
 */

import assert from 'node:assert/strict';
import { execFileSync } from 'node:child_process';
import { readFileSync } from 'node:fs';
import path from 'node:path';
import { fileURLToPath } from 'node:url';

const __dirname = path.dirname(fileURLToPath(import.meta.url));
const pyScript = path.join(__dirname, 'tape_bars.py');

const out = execFileSync('python', [pyScript], { encoding: 'utf8' });
assert.match(out, /G04 tape_bars\.py PASS/);

const key = JSON.parse(readFileSync(path.join(__dirname, '../assessment/answers.json'), 'utf8')).answers;
const x1 = key['QT-G04.X1'].fields;
const x2 = key['QT-G04.X2'].fields;
const near = (a, b) => assert.ok(Math.abs(a - b) < 0.006, `${a} is not ${b}`);
near((500 * 100 + 510 * 300) / 400, x1.microTicks.value);
near(100 * 500 + 100 * 510 + 50 * 504, x1.barNotional.value);

const signs = 'BBSBSBBSB';
const buys = signs.replaceAll('S', '').length;
const sells = signs.length - buys;
assert.equal(buys - sells, x2.net.value);
assert.equal(Math.max(buys, sells), x2.larger.value);
assert.equal(Math.max(...signs.match(/B+|S+/g).map((r) => r.length)), x2.streak.value);

// The lab sheet's own tape: shares and money of the kept trades.
const kept = [[8008, 50], [8000, 150], [8008, 250], [8004, 100]];
assert.equal(kept.reduce((a, [, q]) => a + q, 0), 550);
assert.equal(kept.reduce((a, [p, q]) => a + p * q, 0), 4402800);

console.log('G04 lab check PASS');

/**
 * Runs the lab script and recounts the lessons and questions separately.
 * Run: node learn/quant/topics/S04/lab/check.mjs
 */

import assert from 'node:assert/strict';
import { execFileSync } from 'node:child_process';
import { readFileSync } from 'node:fs';
import path from 'node:path';
import { fileURLToPath } from 'node:url';

const __dirname = path.dirname(fileURLToPath(import.meta.url));
const out = execFileSync('python', [path.join(__dirname, 'paper_oms_lab.py')], { encoding: 'utf8' });
assert.match(out, /S04 paper_oms_lab\.py PASS/);
assert.match(out, /sell 130 X again: \['day loss'\]/);

// Worst case for one stock: held, waiting buys, waiting sells, price.
const reach = ([h, b, s, p]) => ({ gross: Math.max(Math.abs(h + b), Math.abs(h - s)) * p, long: (h + b) * p, short: (h - s) * p });
const total = (rows, k) => rows.map(reach).reduce((a, r) => a + r[k], 0);
// Lab orders 4 and 5: X held 100 with 50 waiting, Y with 100 waiting to be sold, Z new.
assert.equal(total([[100, 50, 0, 50], [0, 0, 100, 80], [0, 200, 0, 20]], 'gross'), 19500);
assert.equal(total([[100, 50, 0, 50], [0, 0, 100, 80], [0, 500, 0, 20]], 'long'), 17500);
assert.equal(Math.round((30000 - (30000 - 100 * 50 - 30 * 49.9 + 130 * 42)) * 100), 103700);

// Lesson 2: the order followed to its end, and the version that frees the money too early.
const c1 = 10000 - 40 * 59.9;
assert.equal(c1, 7604);
assert.equal(c1 - 7500 - 30 * 60, -1696);

const key = JSON.parse(readFileSync(path.join(__dirname, '../assessment/answers.json'), 'utf8')).answers;
const x1 = key['QT-S04.X1'].fields;
const rows = [[200, 100, 0, 60], [-100, 0, 0, 50], [0, 160, 0, 25]];
assert.equal(total(rows, 'gross'), x1.gross.value);
assert.equal(total(rows, 'long'), x1.net.value);
assert.equal((100 - 40) * 60, x1.reserved.value);
const x2 = key['QT-S04.X2'].fields;
assert.equal((18250 - 16700) / (350 - 300), x2.price.value);
assert.equal(50000 - (31000 + 17900), x2.loss.value);

console.log('S04 lab check PASS');

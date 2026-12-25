/**
 * Runs the lab script and the code in lesson 1, and recounts the lessons and questions separately.
 * Run: node learn/quant/topics/S03/lab/check.mjs
 */

import assert from 'node:assert/strict';
import { execFileSync } from 'node:child_process';
import { readFileSync } from 'node:fs';
import path from 'node:path';
import { fileURLToPath } from 'node:url';

const __dirname = path.dirname(fileURLToPath(import.meta.url));
const out = execFileSync('python', [path.join(__dirname, 'parity_stream.py')], { encoding: 'utf8' });
assert.match(out, /S03 parity_stream\.py PASS/);
assert.match(out, /no memory of IDs: cash 7994\.00, shares 0/);

// The code shown in lesson 1, on the three events of its table.
const code = readFileSync(path.join(__dirname, '../01.md'), 'utf8').match(/```python\r?\n([\s\S]*?)```/)[1];
const shown = execFileSync('python', ['-c', `log = [("BUY", 5, 100), ("BUY", 7, 101), ("SELL", 2, 103)]\n${code}\nprint(*state)`], { encoding: 'utf8' });
assert.equal(shown.trim(), '8999 10');

// A bar, decided from the finished list: a trade is in time if no earlier message had passed end + wait.
const bar = (events, end, wait) => {
  const inside = events.filter(([t]) => t < end);
  const ok = events.filter(([t], i) => t < end && !events.slice(0, i).some(([u]) => u >= end + wait));
  const sum = (rows) => rows.reduce((a, [, q]) => a + q, 0);
  return [sum(ok), sum(inside) - sum(ok)];
};
assert.deepEqual(bar([[290, 100], [303, 50], [298, 200], [312, 80], [299, 40]], 300, 10), [300, 40]);
assert.deepEqual(bar([[12, 30], [58, 20], [62, 70], [57, 50], [66, 10], [59, 40]], 60, 5), [100, 40]);
assert.deepEqual(bar([[12, 30], [58, 20], [62, 70], [57, 50], [66, 10], [59, 40]], 60, 7), [140, 0]);
assert.equal((2e6 * 250) / 1e5, 5000);

const key = JSON.parse(readFileSync(path.join(__dirname, '../assessment/answers.json'), 'utf8')).answers;
const x1 = key['QT-S03.X1'].fields;
const flow = { G1: -4 * 100 - 2, G2: -6 * 101 - 2, G3: 5 * 104 - 2 };
const cash = 3000 + flow.G1 + flow.G2 + flow.G3;
assert.equal(cash, x1.cash.value);
assert.equal(4 + 6 - 5, x1.shares.value);
assert.equal(cash + flow.G2, x1.noMemory.value);
const x2 = key['QT-S03.X2'].fields;
const events = [[280, 200], [301, 90], [295, 60], [307, 30], [298, 25], [309, 10], [299, 15]];
assert.deepEqual(bar(events, 300, 8), [x2.first.value, x2.late.value]);

console.log('S03 lab check PASS');

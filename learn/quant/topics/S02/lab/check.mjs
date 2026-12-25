/**
 * Runs the lab script and recounts the lessons and questions separately.
 * Run: node learn/quant/topics/S02/lab/check.mjs
 */

import assert from 'node:assert/strict';
import { execFileSync } from 'node:child_process';
import { readFileSync } from 'node:fs';
import path from 'node:path';
import { fileURLToPath } from 'node:url';

const __dirname = path.dirname(fileURLToPath(import.meta.url));
const out = execFileSync('python', [path.join(__dirname, 'distributed_lab.py')], { encoding: 'utf8' });
assert.match(out, /S02 distributed_lab\.py PASS/);
assert.match(out, /cash 2400, orders \['K1', 'K2', 'K3'\]/);
assert.match(out, /order 4 K4 300: refused, old owner/);

// Play a list of [owner number, order ID or null, cost] with a different method: decide each line from the lines before it.
const play = (cash, highest, lines) => {
  const ok = [];
  lines.forEach(([n, id, cost], i) => {
    const top = Math.max(highest, ...lines.slice(0, i).map(([m]) => m));
    if (n >= top && id && !ok.some((o) => o.id === id)) ok.push({ id, cost });
  });
  return { cash: cash - ok.reduce((a, o) => a + o.cost, 0), ids: ok.map((o) => o.id) };
};
const lab = play(5000, 4, [[4, 'K1', 1200], [4, 'K2', 500], [5, null, 0], [5, 'K3', 900], [4, 'K4', 300], [5, 'K3', 900]]);
assert.deepEqual(lab, { cash: 2400, ids: ['K1', 'K2', 'K3'] });

const key = JSON.parse(readFileSync(path.join(__dirname, '../assessment/answers.json'), 'utf8')).answers;
const x1 = key['QT-S02.X1'].fields;
const q1 = play(2000, 11, [[11, 'P1', 450], [12, null, 0], [12, 'P2', 600], [11, 'P3', 200], [12, 'P2', 600]]);
assert.equal(q1.cash, x1.cash.value);
assert.equal(q1.ids.length, x1.orders.value);
const x2 = key['QT-S02.X2'].fields;
let waiting = 0;
for (let s = 0; s < 45; s++) waiting += 900 - 600;
assert.equal(waiting, x2.waiting.value);
assert.ok(Math.abs(waiting / (600 - 200) - x2.clear.value) <= x2.clear.tolerance);
assert.equal(300 + 120 - 50, x2.right.value);

console.log('S02 lab check PASS');

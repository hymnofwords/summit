/**
 * Runs the lab script and recounts the questions separately.
 * Run: node learn/quant/topics/G09/lab/check.mjs
 */

import assert from 'node:assert/strict';
import { execFileSync } from 'node:child_process';
import { readFileSync } from 'node:fs';
import path from 'node:path';
import { fileURLToPath } from 'node:url';

const __dirname = path.dirname(fileURLToPath(import.meta.url));
const pyScript = path.join(__dirname, 'vendor_audit.py');

const out = execFileSync('python', [pyScript], { encoding: 'utf8' });
assert.match(out, /G09 vendor_audit\.py PASS/);

const key = JSON.parse(readFileSync(path.join(__dirname, '../assessment/answers.json'), 'utf8')).answers;
const x1 = key['QT-G09.X1'].fields;
const x2 = key['QT-G09.X2'].fields;
const near = (a, b) => assert.ok(Math.abs(a - b) < 0.006, `${a} is not ${b}`);
assert.ok(Math.abs((1 - 0.98 ** 40) * 100 - x2.chance.value) < x2.chance.tolerance);
assert.equal(5000 - (4996 - 6), x2.missing.value);

// Walk from each report down to its stocks.
const uses = { R1: ['A', 'D'], R2: ['A', 'B'], R3: ['C', 'D'], R4: ['R2'] };
const rests = (n) => (uses[n] ? uses[n].flatMap(rests) : [n]);
assert.equal(Object.keys(uses).filter((r) => rests(r).some((x) => x === 'B' || x === 'C')).length, x1.staleReports.value);
assert.match(out, /out of date: \['report 1', 'report 3', 'test 1'\]/);

// Project P3: independently replay QUANT-PLAN §6 reference tape (final wealth 992)
function replayP3(ev6Open) {
  let cash = 1000, units = 0;
  const rows = [];
  const snap = (ev, mark, order = null) => rows.push({ ev, cash, units, equity: cash + units * mark, order });
  snap(0, 0);
  snap(1, 99, 'BUY 4');
  cash -= 4 * 100 + 1; units += 4; snap(2, 100);
  snap(3, 102);
  units *= 2; snap(4, 51);
  cash += units * 0.25; snap(5, 50, 'SELL 8');
  cash += units * ev6Open - 1; units = 0; snap(6, ev6Open);
  return rows;
}
const base = replayP3(49);
assert.deepEqual(base.map((r) => [r.cash, r.units, r.equity]), [
  [1000, 0, 1000], [1000, 0, 1000], [599, 4, 999], [599, 4, 1007],
  [599, 8, 1007], [601, 8, 1001], [992, 0, 992],
]);
assert.equal((8 * 49 - 4 * 100) + (8 * 0.25) - 2, -8);
assert.equal(1000 - 8, 992);
// Future-price invariance: changing Event 6 open from 49 to 35 leaves Events 0..5 identical
const shocked = replayP3(35);
assert.deepEqual(shocked.slice(0, 6), base.slice(0, 6));
assert.deepEqual([shocked[6].cash, shocked[6].units, shocked[6].equity], [880, 0, 880]);

console.log('G09 lab check PASS');

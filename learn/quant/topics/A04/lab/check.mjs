// Enumerates die faces, verifies P0 signed journal & flipped role, and independently recounts answers.json.
import assert from 'node:assert/strict';
import { readFileSync } from 'node:fs';
import path from 'node:path';
import { fileURLToPath } from 'node:url';

const __dirname = path.dirname(fileURLToPath(import.meta.url));
const run = (bid, ask, faces = [1, 2, 3, 4, 5, 6]) => {
  const pnl = faces.map((f) => (f > ask ? ask - f : f < bid ? f - bid : 0));
  const loss = -pnl.reduce((a, b) => a + b, 0);
  return { pnl, perRoll: loss / faces.length, perFill: loss / pnl.filter((x) => x !== 0).length };
};

// Part 1
assert.deepEqual(run(3, 4).pnl, [-2, -1, 0, 0, -1, -2]);
assert.equal(run(3, 4).perRoll, 1);
assert.equal(run(3, 4).perFill, 1.5);
assert.equal(run(2.5, 4.5).perRoll, 4 / 6);
assert.equal(run(2.5, 4.5).perFill, 1);
assert.equal(run(2, 5).perRoll, 2 / 6);
assert.ok(run(1, 6).pnl.every((x) => x === 0));

// Part 2: Signed trade journal (start 100, fee 0.25/fill, rolls 1, 4, 6 at 3/4)
const journal = [
  { tradeCash: -3.0, fee: -0.25, settle: +1.0 },
  { tradeCash: 0.0, fee: 0.0, settle: 0.0 },
  { tradeCash: +4.0, fee: -0.25, settle: -6.0 },
];
const endCash = 100 + journal.reduce((s, r) => s + r.tradeCash + r.fee + r.settle, 0);
assert.equal(endCash, 95.5);
const noFeeCash = 100 + journal.reduce((s, r) => s + r.tradeCash + r.settle, 0);
assert.equal(noFeeCash, 96.0);
const flippedSignCash = 100 + (+3.0 - 0.25 + 1.0) + 0 + (4.0 - 0.25 - 6.0);
assert.equal(flippedSignCash, 101.5);

// Part 3: Flipped role (customer vs 2.5/4.5, fee 0.25/trade)
const custNet = [1, 2, 3, 4, 5, 6].map((f) => (f < 2.5 ? 2.5 - f - 0.25 : f > 4.5 ? f - 4.5 - 0.25 : 0));
assert.deepEqual(custNet, [1.25, 0.25, 0, 0, 0.25, 1.25]);
assert.equal(custNet.reduce((a, b) => a + b, 0) / 6, 0.5);
assert.equal(custNet.reduce((a, b) => a + b, 0) / 4, 0.75);

// 8-sided die vs 3/6 with 0.60 fee per customer trade: 4 trades earn 3.60 total (0.45/roll, 0.90/fill)
const eightCustNet = [1, 2, 3, 4, 5, 6, 7, 8].map((f) => (f < 3 ? 3 - f - 0.6 : f > 6 ? f - 6 - 0.6 : 0));
const eightCustTotal = eightCustNet.reduce((a, b) => a + b, 0);
const eightCustFills = eightCustNet.filter((x) => x !== 0).length;
assert.equal(eightCustFills, 4);
assert.ok(Math.abs(eightCustTotal - 3.6) < 1e-12);
assert.ok(Math.abs(eightCustTotal / 8 - 0.45) < 1e-12);
assert.ok(Math.abs(eightCustTotal / eightCustFills - 0.9) < 1e-12);

// Independent recount of assessment/answers.json
const key = JSON.parse(readFileSync(path.join(__dirname, '../assessment/answers.json'), 'utf8')).answers;
const near = (a, b, t = 1e-6) => assert.ok(Math.abs(a - b) <= t, `${a} != ${b}`);
const eight = run(3, 6, [1, 2, 3, 4, 5, 6, 7, 8]);
near(4.5, key['QT-A04.X1'].fields.fair.value, key['QT-A04.X1'].fields.fair.tolerance);
near(eight.perRoll, key['QT-A04.X1'].fields.perRoll.value, key['QT-A04.X1'].fields.perRoll.tolerance);
near(eight.perFill, key['QT-A04.X1'].fields.perFill.value, key['QT-A04.X1'].fields.perFill.tolerance);
// Breakeven uninformed share: (1-p)*0.5 = p*1.0 -> p = 1/3 informed, 2/3 uninformed
near((1 / (0.5 + 1)) * 100, key['QT-A04.X2'].fields.share.value, key['QT-A04.X2'].fields.share.tolerance);

console.log('A04 lab check PASS');

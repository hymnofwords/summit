import assert from 'node:assert/strict';
const fee = 0.02;
const pnl = (q, h) => {
  const nf = (1 - q) * Math.max(0, 1 - h / 1.2), inf = h < 1 ? q : 0;
  return (nf + inf) * (h - fee) - inf;
};
const hs = [0.2, 0.4, 0.6, 0.8, 0.99];
const best = (q) => hs.reduce((a, b) => (pnl(q, b) > pnl(q, a) ? b : a));
assert.equal(best(0.1), 0.6);
assert.equal(best(0.4), 0.99);
assert.ok(pnl(0.4, 0.2) < 0 && pnl(0.4, 0.4) < 0 && Math.abs(pnl(0.4, 0.6)) < 0.01);
// step 4: 100 arrivals, position marked at the final price
let seed = 5;
const rnd = () => (seed = (seed * 16807) % 2147483647) / 2147483647;
const sign = () => (rnd() < 0.5 ? 1 : -1);
const totals = Array.from({ length: 4000 }, () => {
  let price = 0, cash = 0, inv = 0;
  for (let i = 0; i < 100; i++) {
    const jump = sign();
    let side = 0; // +1 = the trader buys from you
    if (rnd() < 0.1) side = jump;
    else if (rnd() < 1 - 0.6 / 1.2) side = sign();
    if (side) { cash += side * price + 0.6 - fee; inv -= side; }
    price += jump;
  }
  return cash + inv * price;
});
const mean = totals.reduce((a, x) => a + x, 0) / totals.length;
const sd = Math.sqrt(totals.reduce((a, x) => a + (x - mean) ** 2, 0) / totals.length);
assert.ok(Math.abs(mean - 22) < 3, `${mean}`); assert.ok(sd > 42 && sd < 60, `${sd}`);
// lesson numbers
assert.equal(60 * 3 - 10 * 7, 110); assert.equal(20 * 6 - 10 * 4, 80);
assert.ok(Math.abs(0.36 / 0.52 - 0.692) < 0.001);
assert.ok(Math.abs(10 / Math.sqrt(4) - 5) < 1e-12 && Math.abs(Math.sqrt(4) / 20 - 0.1) < 1e-12);

// Independent recount of assessment/answers.json
import { readFileSync as _rfsP07 } from 'node:fs';
const _ansP07 = JSON.parse(_rfsP07(new URL('../assessment/answers.json', import.meta.url), 'utf8')).answers;
assert.ok(Math.abs(47 - _ansP07['QT-P07.X1'].fields.bid.value) <= 0.05);
assert.ok(Math.abs(53 - _ansP07['QT-P07.X1'].fields.ask.value) <= 0.05);
assert.ok(Math.abs(75 + 0.30 - 0.10 - _ansP07['QT-P07.X2'].fields.bid.value) <= 0.01);
assert.ok(Math.abs(75 + 0.30 + 0.10 - _ansP07['QT-P07.X2'].fields.ask.value) <= 0.01);
assert.ok(Math.abs((90 * 2 - 20 * 8) - _ansP07['QT-P07.X3'].fields.narrowTotal.value) <= 0.1);
assert.ok(Math.abs((30 * 5 - 15 * 5) - _ansP07['QT-P07.X3'].fields.wideTotal.value) <= 0.1);
assert.ok(Math.abs(200 * 0.03 - 200 * 0.01 - 200 * 0.004 - _ansP07['QT-P07.X4'].fields.total.value) <= 0.01);
assert.ok(Math.abs(40 / 2 - _ansP07['QT-P07.X5'].fields.beta.value) <= 0.05);
assert.ok(Math.abs(2 / (2 * 40) - _ansP07['QT-P07.X5'].fields.lambda.value) <= 0.001);

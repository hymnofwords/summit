import assert from 'node:assert/strict';
const avg = (a) => a.reduce((s, x) => s + x, 0) / a.length;
const close = (a, b) => assert.ok(Math.abs(a - b) < 1e-9, `${a} != ${b}`);
const mu = 0.25; // share of informed customers
// Dealer's expected profit per arrival, by enumerating every face and customer type.
function profit(faces, bid, ask) {
  return avg(faces.map((v) => {
    const est = avg(faces.filter((f) => (f > 5) === (v > 5)));
    const unin = 0.5 * (ask - v) + 0.5 * (v - bid);
    const inf = est > ask ? ask - v : est < bid ? v - bid : 0;
    return (1 - mu) * unin + mu * inf;
  }));
}
// Value given a buy (side +1) or a sell (-1), when the informed trade in that direction.
function given(faces, side) {
  let w = 0, s = 0;
  for (const v of faces) {
    const p = (1 - mu) * 0.5 + mu * ((v > 5) === (side > 0) ? 1 : 0);
    w += p; s += p * v;
  }
  return s / w;
}
const all = [1, 2, 3, 4, 5, 6, 7, 8, 9, 10];
close(avg(all), 5.5);
close(0.5 * (6.5 - 5.5) + 0.5 * (5.5 - 4.5), 1); // round 1
close(profit(all, 4.5, 6.5), 0.375);             // round 2
const ask = given(all, 1), bid = given(all, -1);
close(ask, 6.125); close(bid, 4.875);
close(profit(all, bid, ask), 0);
const even = all.filter((f) => f % 2 === 0);
const v = avg(even), a3 = given(even, 1), b3 = given(even, -1);
close(v, 6); close(a3, 3 + 5 * 5 / 7); close(b3, 3 + 5 * 9 / 19);
close(profit(even, b3, a3), 0);
const shift = -0.2 * -3;
close(shift, 0.6);
close(Math.round((b3 + shift) * 100) / 100, 5.97);
close(Math.round((a3 + shift) * 100) / 100, 7.17);
// Lesson figures and checks
const d = [1, 2, 3, 4, 5, 6], two = d.flatMap((x) => d.map((y) => [x, y]));
close(avg(two.map(([x, y]) => x * y)), 12.25);
close(avg(two.map(([x, y]) => Math.max(x, y))), 161 / 36);
close(avg(two.map(([x, y]) => Math.min(x, y))), 91 / 36);
const five = two.filter((r) => r.includes(5)).map(([x, y]) => x + y);
assert.deepEqual([five.length, five.reduce((s, x) => s + x, 0)], [11, 92]);
close(avg(two.map(([x, y]) => Math.max(x + y - 7, 0))), 35 / 36);
assert.deepEqual([6, 7, 8].map((t) => two.filter(([x, y]) => x + y === t).length), [5, 6, 5]);
const ce = (w, pay) => avg(pay.map((p) => Math.sqrt(w + p))) ** 2 - w;
close(ce(1600, [0, 4800]), 2000); close(ce(400, [0, 500]), 225);
assert.equal(Math.round(ce(100000, [0, 4800])), 2386);
// Lesson 3 quotes: ticket worth 20 or 80
const post = (p, m, buy) => {
  const h = buy ? m + (1 - m) / 2 : (1 - m) / 2, l = buy ? (1 - m) / 2 : m + (1 - m) / 2;
  return p * h / (p * h + (1 - p) * l);
};
const val = (p) => Math.round((20 + 60 * p) * 100) / 100;
const q = (p) => [val(post(p, 0.2, false)), val(post(p, 0.2, true))];
assert.deepEqual(q(0.5), [44, 56]);
assert.deepEqual(q(0.7), [56.52, 66.67]);
assert.deepEqual(q(0.6), [50, 61.54]);
assert.deepEqual(q(post(0.6, 0.2, true)), [56, 66.29]);
assert.deepEqual([val(post(0.5, 0.5, false)), val(post(0.5, 0.5, true))], [35, 65]);

// Round 4: noisy signal (80% accurate, 25% informed)
const eHigh = 0.8 * 8 + 0.2 * 3, eLow = 0.8 * 3 + 0.2 * 8;
close(eHigh, 7.0); close(eLow, 4.0);
close(0.75 * 1.0 - 0.25 * (eHigh - 6.5), 0.625);
const h4 = (0.25 * 1.5) / (0.75 + 0.25);
close(h4, 0.375); close(5.5 - h4, 5.125); close(5.5 + h4, 5.875);
close(0.75 * 0.25 - 0.25 * (eHigh - 5.75), -0.125);

// Independent recount of assessment/answers.json
import { readFileSync } from 'node:fs';
const ansE10 = JSON.parse(readFileSync(new URL('../assessment/answers.json', import.meta.url), 'utf8')).answers;
close(ansE10['QT-E10.X1'].fields.exact.value, avg([1,2,3,4].flatMap((a) => [1,2,3,4].map((b) => Math.max(a, b)))));
close(ansE10['QT-E10.X2'].fields.sure.value, ce(900, [0, 1600]));
close(ansE10['QT-E10.X2'].fields.premium.value, 800 - ce(900, [0, 1600]));
const p3b = post(0.6, 0.3, false), p3a = post(0.6, 0.3, true);
assert.ok(Math.abs((10 + 40 * p3b) - ansE10['QT-E10.X3'].fields.bid.value) < 0.005);
assert.ok(Math.abs((10 + 40 * p3a) - ansE10['QT-E10.X3'].fields.ask.value) < 0.005);
assert.ok(Math.abs(p3b - ansE10['QT-E10.X3'].fields.after.value) < 0.005);
assert.ok(Math.abs((120 - 0.6 * 4 - 1.3) - ansE10['QT-E10.X4'].fields.bid.value) < 0.01);
assert.ok(Math.abs((120 - 0.6 * 4 + 1.3) - ansE10['QT-E10.X4'].fields.ask.value) < 0.01);
const max3 = [1,2,3,4].flatMap((a) => [1,2,3,4].map((b) => [a, b])).filter(([a, b]) => Math.max(a, b) === 3).map(([a, b]) => a + b);
close(avg(max3), ansE10['QT-E10.X5'].fields.value.value);

console.log('E10 lab ok');

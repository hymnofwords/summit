// Confirms lesson figures, P5 GJR-GARCH simulation ranking + lookahead bug, and answers.json recount.
import assert from 'node:assert/strict';
import { readFileSync } from 'node:fs';
import path from 'node:path';
import { fileURLToPath } from 'node:url';

const __dirname = path.dirname(fileURLToPath(import.meta.url));
const near = (a, b, t = 6e-3) => assert.ok(Math.abs(a - b) < t, `${a} != ${b}`);

// Lesson figures
near(Math.log(102 / 98) ** 2 / (4 * Math.log(2)), 0.000577, 1e-6);
near(0.94 + 0.06 * 9, 1.48); near(0.05 + 0.72 + 0.9, 1.67); near(Math.log(0.5) / Math.log(0.98), 34.3, 0.05);
near(0.05 + 0.03 * 9 + 0.9, 1.22); near(0.05 + 0.13 * 9 + 0.9, 2.12);
const day = (h) => 2.5 + 0.98 ** (h - 1) * (1.67 - 2.5);
near(day(10), 1.81); near(Array.from({ length: 10 }, (_, i) => day(i + 1)).reduce((a, b) => a + b), 17.4, 0.05);
near((3 * (1 - 0.25)) / (1 - 0.75), 9, 1e-9);

// P5 simulation (seed = 105, 3,000 days)
let s = 105;
const rnd = () => (s = (s * 16807) % 2147483647) / 2147483647;
const gauss = () => Math.sqrt(-2 * Math.log(rnd())) * Math.cos(2 * Math.PI * rnd());
const r = []; let h = 2.5;
for (let t = 0; t < 3000; t++) {
  const rt = Math.sqrt(h) * gauss(); r.push(rt);
  h = 0.05 + (0.03 + (rt < 0 ? 0.10 : 0)) * rt * rt + 0.90 * h;
}
const fRoll = [], fEwma = [], fGarch = [], fGjr = [], fLeak = [];
let he = 2.5, hg = 2.5, hj = 2.5;
for (let t = 0; t < 3000; t++) {
  const r2 = r[t] * r[t];
  fRoll.push(t >= 60 ? r.slice(t - 60, t).reduce((a, x) => a + x * x, 0) / 60 : 2.5);
  fEwma.push(he); fGarch.push(hg); fGjr.push(hj);
  he = 0.94 * he + 0.06 * r2;
  hg = 0.05 + 0.08 * r2 + 0.90 * hg;
  hj = 0.05 + (0.03 + (r[t] < 0 ? 0.10 : 0)) * r2 + 0.90 * hj;
  fLeak.push(hj);
}
const ql = (arr, a, b) => arr.slice(a, b).reduce((sum, f, i) => sum + Math.log(f) + (r[a + i] ** 2) / f, 0) / (b - a);
const mse = (arr, a, b) => arr.slice(a, b).reduce((sum, f, i) => sum + ((r[a + i] ** 2) - f) ** 2, 0) / (b - a);
for (const [a, b, exp] of [
  [60, 3000, { gjr: 1.8576, garch: 1.8774, ewma: 1.8905, roll: 1.9582, leak: 1.7513, mGjr: 73.42, mGarch: 76.62, mEwma: 77.44, mRoll: 82.61, mLeak: 64.85 }],
  [2400, 3000, { gjr: 1.5382, garch: 1.5657, ewma: 1.5948, roll: 1.6708, leak: 1.4487, mGjr: 28.29, mGarch: 28.90, mEwma: 30.04, mRoll: 33.99, mLeak: 24.08 }]
]) {
  const qRoll = ql(fRoll, a, b), qEwma = ql(fEwma, a, b), qGarch = ql(fGarch, a, b), qGjr = ql(fGjr, a, b), qLeak = ql(fLeak, a, b);
  assert.ok(qLeak < qGjr && qGjr < qGarch && qGarch < qEwma && qEwma < qRoll);
  near(qGjr, exp.gjr, 0.002); near(qGarch, exp.garch, 0.002); near(qEwma, exp.ewma, 0.002); near(qRoll, exp.roll, 0.002); near(qLeak, exp.leak, 0.002);
  const mRoll = mse(fRoll, a, b), mEwma = mse(fEwma, a, b), mGarch = mse(fGarch, a, b), mGjr = mse(fGjr, a, b), mLeak = mse(fLeak, a, b);
  assert.ok(mLeak < mGjr && mGjr < mGarch && mGarch < mEwma && mEwma < mRoll);
  near(mGjr, exp.mGjr, 0.05); near(mGarch, exp.mGarch, 0.05); near(mEwma, exp.mEwma, 0.05); near(mRoll, exp.mRoll, 0.05); near(mLeak, exp.mLeak, 0.05);
}

// Independent recount of assessment/answers.json
const key = JSON.parse(readFileSync(path.join(__dirname, '../assessment/answers.json'), 'utf8')).answers;
const x1 = key['QT-I05.X1'].fields, x2 = key['QT-I05.X2'].fields;
const next1 = 0.1 + 0.1 * ((-2) ** 2) + 0.8 * 1.5;
const persist = 0.1 + 0.8;
const longV = 0.1 / (1 - persist);
near(next1, x1.next.value, x1.next.tolerance);
near(longV, x1.long.value, x1.long.tolerance);
near(persist, x1.persist.value, x1.persist.tolerance);
const d2 = longV + persist * (next1 - longV);
const d3 = longV + persist * (d2 - longV);
near(d3, x2.third.value, x2.third.tolerance);
near(next1 + d2 + d3, x2.total.value, x2.total.tolerance);
near(3 * next1, x2.flat.value, x2.flat.tolerance);

console.log('I05 lab check PASS');

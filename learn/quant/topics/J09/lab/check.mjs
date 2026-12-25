// Regime-break backtest (seed 909), cost-reversal flip, option repricing & answers.json recount.
import assert from 'node:assert/strict';
import { readFileSync } from 'node:fs';
import path from 'node:path';
import { fileURLToPath } from 'node:url';

const __dirname = path.dirname(fileURLToPath(import.meta.url));
const near = (a, b, t = 6e-3) => assert.ok(Math.abs(a - b) < t, `${a} != ${b}`);
const N = (x) => { const t = 1 / (1 + 0.2316419 * Math.abs(x)); const p = 1 - 0.39894228 * Math.exp((-x * x) / 2) * t * (0.31938153 + t * (-0.356563782 + t * (1.781477937 + t * (-1.821255978 + t * 1.330274429)))); return x >= 0 ? p : 1 - p; };
const sq = 0.2 * Math.sqrt(1 / 12);
const call = (S) => { const d = Math.log(S / 100) / sq + sq / 2; return S * N(d) - 100 * N(d - sq); };
const delta = N(sq / 2);
near(call(100), 2.3, 6e-3); near(delta, 0.51);
near(-(call(110) - call(100)) + delta * 10, -2.71); near(-(call(90) - call(100)) - delta * 10, -2.89);
near(-0.5 * (0.39878 / (100 * sq)) * 100, -3.45);
const lr = -2 * (490 * Math.log(0.99) + 10 * Math.log(0.01) - 490 * Math.log(0.98) - 10 * Math.log(0.02)); near(lr, 3.91);
near(Math.sqrt(2.4), 1.55); near(Math.sqrt(3.8), 1.95); near(2.326 * Math.sqrt(2.4), 3.6); near(2.326 * Math.sqrt(3.8), 4.53);

// Part 1: exact seed-909 regime break
{
  let s = 909;
  const rnd = () => (s = (s * 16807) % 2147483647) / 2147483647;
  const gauss = () => Math.sqrt(-2 * Math.log(rnd())) * Math.cos(2 * Math.PI * rnd());
  const rets = Array.from({ length: 1000 }, (_, t) => (t < 750 ? 0.01 : 0.02) * gauss());
  const histVar = (t, win) => {
    const arr = rets.slice(t - win, t).map((x) => -x).sort((a, b) => a - b);
    return arr[Math.floor(0.99 * arr.length)];
  };
  const evalVar = (win, lam) => {
    let v = 0.01 ** 2, exc = 0, maxC = 0; const flags = [];
    for (let t = 0; t < 1000; t++) {
      const lim = lam === null ? (t >= 750 ? histVar(t, win) : Infinity) : 2.326348 * Math.sqrt(v);
      if (t >= 750) { const hit = -rets[t] > lim ? 1 : 0; flags.push(hit); exc += hit; }
      if (lam !== null) v = lam * v + (1 - lam) * rets[t] * rets[t];
    }
    for (let i = 0; i <= flags.length - 10; i++) maxC = Math.max(maxC, flags.slice(i, i + 10).reduce((a, b) => a + b, 0));
    return { exc, maxC };
  };
  assert.deepEqual(evalVar(250, null), { exc: 9, maxC: 3 });
  assert.deepEqual(evalVar(0, 0.94), { exc: 3, maxC: 1 });
  assert.deepEqual(evalVar(500, null), { exc: 10, maxC: 3 });
  assert.deepEqual(evalVar(0, 0.97), { exc: 2, maxC: 1 });
}

// Part 2: cost-shock ranking reversal
const h5 = 11.0 - 40 * 0.05, l5 = 8.5 - 4 * 0.05;
const h25 = 11.0 - 40 * 0.25, l25 = 8.5 - 4 * 0.25;
assert.ok(h5 > l5 && l25 > h25);
near(h5, 9.0, 1e-9); near(l5, 8.3, 1e-9); near(h25, 1.0, 1e-9); near(l25, 7.5, 1e-9);

// Independent recount of assessment/answers.json
const key = JSON.parse(readFileSync(path.join(__dirname, '../assessment/answers.json'), 'utf8')).answers;
const x1 = key['QT-J09.X1'].fields, x3 = key['QT-J09.X3'].fields;
near(-4 * (1.2 / 2), x1.scen.value, x1.scen.tolerance);
near(2.326348 * Math.sqrt(4 + 4), x3.c0.value, x3.c0.tolerance);
near(2.326348 * Math.sqrt(4 + 4 + 2 * 0.8 * 4), x3.c8.value, x3.c8.tolerance);

console.log('J09 lab check PASS');

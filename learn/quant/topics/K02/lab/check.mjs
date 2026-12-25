import assert from 'node:assert/strict';
import { readFileSync } from 'node:fs';
import path from 'node:path';
import { fileURLToPath } from 'node:url';

const __dirname = path.dirname(fileURLToPath(import.meta.url));
let seed = 21;
const rnd = () => (seed = (seed * 16807) % 2147483647) / 2147483647;
const gauss = () => Math.sqrt(-2 * Math.log(rnd())) * Math.cos(2 * Math.PI * rnd());
const x = [], y = []; let px = 50, g = 0;
for (let t = 0; t < 600; t++) {
  px += 0.3 * gauss();
  g += -0.1 * g + 0.5 * gauss();
  x.push(px);
  y.push((2 + 0.4 * Math.max(0, Math.min(1, (t - 300) / 100))) * px + g);
}
const ols = (a, b) => {
  const n = a.length, ma = a.reduce((s, v) => s + v, 0) / n, mb = b.reduce((s, v) => s + v, 0) / n;
  const beta = a.reduce((s, v, i) => s + (v - ma) * (b[i] - mb), 0) / a.reduce((s, v) => s + (v - ma) ** 2, 0);
  return [beta, mb - beta * ma];
};
const [b0, a0] = ols(x.slice(0, 200), y.slice(0, 200));

function run(mode, stop, entry = mode === 'filter' ? 0.5 : 1.5) {
  let beta = b0, P = 1e-4, pos = 0, pnl = 0, worst = 0, trades = 0, stopped = false, hy = 0;
  for (let t = 200; t < 600; t++) {
    if (pos) pnl += pos * ((y[t] - y[t - 1]) - hy * (x[t] - x[t - 1]));
    worst = Math.min(worst, pnl);
    const e = y[t] - a0 - beta * x[t];
    if (mode === 'filter') { P += 1e-4; const S = x[t] * x[t] * P + 1.3, K = P * x[t] / S; beta += K * e; P -= K * x[t] * P; }
    const z = (y[t] - a0 - beta * x[t]) / 1.15;
    if (pos === 0 && !stopped && Math.abs(z) > entry) { pos = z > 0 ? -1 : 1; hy = beta; trades++; }
    else if (pos && (pos * z >= 0)) pos = 0;
    else if (pos && stop && Math.abs(z) > 4) { pos = 0; stopped = true; }
  }
  return { pnl: +pnl.toFixed(1), worst: +worst.toFixed(1), trades };
}

assert.ok(Math.abs(a0 + 2.1519) < 0.001 && Math.abs(b0 - 2.0502) < 0.001);
assert.deepEqual([run('frozen', false).pnl, run('frozen', true).pnl, run('filter', false).pnl], [-9.6, 3.3, 4.4]);
assert.deepEqual([run('frozen', false).worst, run('frozen', true).worst, run('filter', false).worst], [-11.8, -0.7, -6.2]);
assert.deepEqual([run('frozen', false).trades, run('frozen', true).trades, run('filter', false).trades, run('filter', false, 1.5).trades], [4, 3, 32, 0]);

// Step 3: Dickey-Fuller t-stats on frozen spread
const df = (n) => {
  const r = x.slice(0, n).map((v, i) => y[i] - a0 - b0 * v), lag = r.slice(0, -1), d = r.slice(1).map((v, i) => v - r[i]);
  const [g1, c] = ols(lag, d), m = lag.reduce((a, b) => a + b, 0) / lag.length;
  const sxx = lag.reduce((a, b) => a + (b - m) ** 2, 0), s2 = d.reduce((a, v, i) => a + (v - c - g1 * lag[i]) ** 2, 0) / (lag.length - 2);
  return g1 / Math.sqrt(s2 / sxx);
};
assert.ok(Math.abs(df(300) + 3.28) < 0.02 && Math.abs(df(600) + 0.37) < 0.02);

// Step 4: Frozen execution stress reconciliation (isolated borrow, isolated partial fill, and combined)
{
  const runStress = (fillFrac, borrowRate, feePerSide) => {
    let pos = 0, hy = 0, stopped = false, yPnl = 0, xPnl = 0, borrow = 0, fees = 0, daysIn = 0;
    for (let t = 200; t < 600; t++) {
      if (pos) {
        daysIn++;
        yPnl += pos * (y[t] - y[t - 1]);
        xPnl += -pos * fillFrac * hy * (x[t] - x[t - 1]);
        borrow += (borrowRate / 250) * (pos > 0 ? fillFrac * hy * x[t - 1] : y[t - 1]);
      }
      const z = (y[t] - a0 - b0 * x[t]) / 1.15;
      if (pos === 0 && !stopped && Math.abs(z) > 1.5) { pos = z > 0 ? -1 : 1; hy = b0; fees += feePerSide; }
      else if (pos && (pos * z >= 0)) { pos = 0; fees += feePerSide; }
      else if (pos && Math.abs(z) > 4) { pos = 0; stopped = true; fees += feePerSide; }
    }
    return { yPnl, xPnl, borrow, fees, daysIn, net: yPnl + xPnl - fees - borrow };
  };
  const borrowOnly = runStress(1.0, 0.03, 0.0);
  const partialOnly = runStress(0.6, 0.0, 0.0);
  const combined = runStress(0.6, 0.03, 0.1);
  assert.equal(combined.daysIn, 69);
  assert.ok(Math.abs(borrowOnly.borrow - 0.894) < 0.01 && Math.abs(borrowOnly.net - 2.423) < 0.01);
  assert.ok(Math.abs(partialOnly.net - 3.721) < 0.01);
  assert.ok(Math.abs(combined.yPnl - 4.327) < 0.01 && Math.abs(combined.xPnl + 0.606) < 0.01);
  assert.ok(Math.abs(combined.fees - 0.6) < 1e-9 && Math.abs(combined.borrow - 0.596) < 0.01);
  assert.ok(Math.abs(combined.net - 2.525) < 0.01);
}

// Lesson numbers & independent recount of assessment/answers.json
const near = (a, b, tol = 1e-3) => assert.ok(Math.abs(a - b) <= tol, `${a} != ${b}`);
near(Math.log(2) / 0.1, 6.93, 0.01);
near(0.5 / Math.sqrt(0.2), 1.118, 0.001);
near(1.1 * 150, 165, 1e-9);
const key = JSON.parse(readFileSync(path.join(__dirname, '../assessment/answers.json'), 'utf8')).answers;
const x1 = key['QT-K02.X1'].fields, x2 = key['QT-K02.X2'].fields, x3 = key['QT-K02.X3'].fields, x4 = key['QT-K02.X4'].fields;
near(55 / 18, x1.ratio1.value, x1.ratio1.tolerance);
near(55 / 18, x1.ratio2.value, x1.ratio2.tolerance);
near(Math.log(0.5) / Math.log(0.818730753), x2.half.value, x2.half.tolerance); // or exp(-0.2)
near(40 * 39 / 2, x3.pairs.value, 0.001);
near(780 * 0.05, x3.luck.value, 0.001);
near(0.9 * 1.25, x4.francs.value, x4.francs.tolerance);

console.log('K02 lab check PASS');

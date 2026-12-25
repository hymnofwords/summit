// Solves the grid and confirms lesson figures.
import assert from 'node:assert/strict';
const near = (a, b, t = 6e-3) => assert.ok(Math.abs(a - b) < t, `${a} != ${b}`);
const plan = (X, ks, a) => {
  let V = Array.from({ length: X + 1 }, (_, x) => ({ v: x === 0 ? 0 : Infinity, q: [] }));
  for (const k of [...ks].reverse()) {
    V = V.map((_, x) => {
      let best = { v: Infinity, q: [] };
      for (let q = 0; q <= x; q++) { const v = k * q * q + a * (x - q) ** 2 + V[x - q].v; if (v < best.v) best = { v, q: [q, ...V[x - q].q] }; }
      return best;
    });
  }
  return V[X].q;
};
assert.deepEqual(plan(100, [1, 1, 1, 1], 0), [25, 25, 25, 25]);
assert.deepEqual(plan(100, [1, 1, 1, 1], 0.5), [51, 26, 14, 9]);
assert.deepEqual(plan(100, [1, 1, 3, 1], 0.5), [52, 29, 6, 13]);
assert.deepEqual(plan(100, [1, 1, 3, 1], 0), [30, 30, 10, 30]);
plan(100, [1, 1, 1, 1], 0.5).forEach((q, i) => near(q, [50.6, 25.9, 14.1, 9.4][i], 1));
assert.ok(plan(100, [1, 1, 3, 1], 0)[2] < 25);
const K = Math.acosh(1.25); const x = [0, 1, 2, 3, 4].map((j) => Math.sinh(K * (4 - j)) / Math.sinh(4 * K));
[50.6, 25.9, 14.1, 9.4].forEach((w, i) => near(100 * (x[i] - x[i + 1]), w, 0.05));
const n = [0, 1, 2, 3].map((i) => 1e5 * (x[i] - x[i + 1]));
near(1e-6 * n.reduce((s, q) => s + q * q, 0), 3517, 1);
near(0.05 * Math.sqrt(75000 ** 2 + 50000 ** 2 + 25000 ** 2), 4677, 1);
near(0.05 * Math.sqrt([1, 2, 3].reduce((s, j) => s + (1e5 * x[j]) ** 2, 0)), 2777, 1);
const c = Math.sqrt(0.5); near((100 * Math.sinh(3 * c)) / Math.sinh(4 * c), 48.8, 0.05);
[[1, 20000], [10, 24390], [100, 24938]].forEach(([r, q]) => near((r * 1e5) / (1 + 4 * r), q, 1));

// Independent recount of assessment/answers.json
import { readFileSync as _rfsQ02 } from 'node:fs';
const _ansQ02 = JSON.parse(_rfsQ02(new URL('../assessment/answers.json', import.meta.url), 'utf8')).answers;
assert.ok(Math.abs(0.000002 * 60000 ** 2 - _ansQ02['QT-Q02.X1'].fields.atOnce.value) <= 1);
assert.ok(Math.abs(3 * 0.000002 * 20000 ** 2 - _ansQ02['QT-Q02.X1'].fields.threeSlices.value) <= 1);
assert.ok(Math.abs((100 * 3) / 4 - _ansQ02['QT-Q02.X2'].fields.nowVaryK.value) <= 0.1);
assert.ok(Math.abs(50 + 0.4 / (4 * 0.02) - _ansQ02['QT-Q02.X2'].fields.nowDrift.value) <= 0.1);

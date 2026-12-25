import assert from 'node:assert/strict';

// normal cdf by series / continued fraction, inverse by bisection
const pdf = (x) => Math.exp(-x * x / 2) / Math.sqrt(2 * Math.PI);
function cdf(x) {
  const a = Math.abs(x);
  if (a < 3) {
    let term = a, sum = a;
    for (let k = 1; k < 80; k++) { term *= a * a / (2 * k + 1); sum += term; }
    return 0.5 + Math.sign(x) * sum * pdf(a);
  }
  let f = a;
  for (let k = 60; k >= 1; k--) f = a + k / f;
  const tail = pdf(a) / f;
  return x > 0 ? 1 - tail : tail;
}
function inv(p) { let lo = -9, hi = 9; for (let i = 0; i < 80; i++) { const m = (lo + hi) / 2; if (cdf(m) < p) lo = m; else hi = m; } return lo; }
function avg(f, steps = 1200, lim = 8.5) { const h = 2 * lim / steps; let s = 0; for (let i = 0; i < steps; i++) { const x = -lim + (i + 0.5) * h; s += f(x) * pdf(x); } return s * h; }
const cond = (p, rho, m) => cdf((inv(p) - Math.sqrt(rho) * m) / Math.sqrt(1 - rho));
const near = (a, b, tol) => assert.ok(Math.abs(a - b) <= tol, `${a} != ${b}`);

// lesson 01
near((100 - 93 * 1.04) / 60, 0.0547, 5e-5); near((100 / 93 - 1.04) / 0.6, 0.0588, 5e-5);
near((100 - 93 * 1.04) / 80, 0.041, 1e-4); near((100 - 93 * 1.04) / 40, 0.082, 1e-4);
near(4 / 95, 0.0421, 5e-5); near(4 / 97, 0.0412, 5e-5);
// lesson 02
near(Math.exp(-0.03), 0.9704, 5e-5); near(Math.exp(-0.15), 0.8607, 5e-5); near(1 - Math.exp(-0.015), 0.0149, 5e-5);
near(-Math.log(0.98), 0.0202, 5e-5); near(Math.exp(-0.04) - Math.exp(-0.09), 0.0469, 5e-5); near(1 - Math.exp(-0.05), 0.0488, 5e-5);
// lesson 03
const df = [1, 2, 3].map((t) => 1.04 ** -t);
const alive = [1, 2, 3].map((t) => 0.97 ** t), dies = [1, 2, 3].map((t) => 0.97 ** (t - 1) * 0.03);
const dot = (a, b) => a.reduce((s, x, i) => s + x * b[i], 0);
const prot = 0.6 * 1e7 * dot(df, dies), fee = 0.01 * 1e7 * dot(df, alive);
near(prot, 485067, 1); near(fee, 261397, 1); near(prot / fee, 1.856, 5e-4); near(prot - fee, 223670, 1);
near(0.6 * dot(df.map((d, i) => d * [200000, 150000, 80000][i]), [0.01, 0.012, 0.014]), 2750, 1);
// lesson 04
const slice = (L, tr) => tr.map(([a, b]) => Math.min(Math.max(L - a, 0), b - a));
const t200 = [[0, 10], [10, 40], [40, 200]];
assert.deepEqual(slice(6, t200), [6, 0, 0]); assert.deepEqual(slice(25, t200), [10, 15, 0]);
assert.deepEqual(slice(70, t200), [10, 30, 30]); assert.deepEqual(slice(18, t200), [10, 8, 0]);
assert.deepEqual(slice(80, t200).map((x) => x / 10), [1, 3, 4]);
// lesson 05
for (const [rho, both] of [[0, 0.01], [0.3, 0.0216], [0.7, 0.0468]]) near(avg((m) => cond(0.1, rho, m) ** 2), both, 5e-5);
near((avg((m) => cond(0.1, 0.3, m) ** 2) - 0.01) / 0.09, 0.129, 5e-4);
const choose = (n, k) => { let v = 1; for (let i = 1; i <= k; i++) v *= (n - k + i) / i; return v; };
for (const [rho, none, many] of [[0, 0.048, 0.0002], [0.3, 0.375, 0.070]]) {
  const pk = (k) => avg((m) => { const c = cond(0.03, rho, m); return choose(100, k) * c ** k * (1 - c) ** (100 - k); }, 600);
  let low = 0; for (let k = 0; k <= 10; k++) low += pk(k);
  near(pk(0), none, 6e-4); near(1 - low, many, 5e-4);
}
// lab
const names = [[24, 0.05], [21, 0.08], [15, 0.12]], tr = [[0, 15], [15, 35], [35, 100]];
const want = { 0: [3.46, 1.14, 0.08, 0.019], 0.3: [3.13, 1.32, 0.22, 0.037], 0.7: [2.51, 1.54, 0.63, 0.062], 1: [1.8, 1.6, 1.28, 0.08] };
for (const rho of [0, 0.3, 0.7, 1]) {
  const el = [0, 0, 0], marg = [0, 0, 0]; let senior = 0;
  for (let o = 0; o < 8; o++) {
    const d = [0, 1, 2].map((i) => (o >> i) & 1);
    let pr = 0;
    if (rho === 1) {
      const cuts = [0, 0.05, 0.08, 0.12, 1];
      for (let i = 0; i < 4; i++) { const u = (cuts[i] + cuts[i + 1]) / 2; if (names.every(([, p], j) => (u < p) === !!d[j])) pr += cuts[i + 1] - cuts[i]; }
    } else {
      pr = avg((m) => names.reduce((v, [, p], j) => { const c = cond(p, rho, m); return v * (d[j] ? c : 1 - c); }, 1));
    }
    const L = names.reduce((s, [l], j) => s + l * d[j], 0), parts = slice(L, tr);
    assert.equal(parts[0] + parts[1] + parts[2], L);
    parts.forEach((x, i) => { el[i] += pr * x; }); d.forEach((x, i) => { marg[i] += pr * x; });
    if (L > 35) senior += pr;
  }
  names.forEach(([, p], i) => near(marg[i], p, 1e-6));
  el.forEach((x, i) => near(x, want[rho][i], 0.006));
  near(el[0] + el[1] + el[2], 4.68, 1e-5); near(senior, want[rho][3], 6e-4);
}
// funding example
near(95 - 96 * 0.85, 13.4, 1e-9);
// assessment
near((100 - 90.5 * 1.03) / 70, 0.0969, 5e-5);
near(Math.exp(-0.08), 0.9231, 5e-5); near(Math.exp(-0.02) - Math.exp(-0.08), 0.0571, 5e-5); near(1 - Math.exp(-0.06), 0.0582, 5e-5);
const ann = 0.95 / 1.02 + 0.95 ** 2 / 1.02 ** 2, pl = 0.75 * (0.05 / 1.02 + 0.05 * 0.95 / 1.02 ** 2);
near(pl / ann, 0.03947, 5e-6); near((pl - 0.05 * ann) * 1e6, -18935, 1);
assert.deepEqual(slice(31, [[0, 8], [8, 25], [25, 150]]), [8, 17, 6]);
near(1 - 0.8 ** 2, 0.36, 1e-12);
near(192 - 194 * 0.9, 17.4, 1e-9);
console.log('O04 lab checks pass');

// Independent recount of assessment/answers.json
import { readFileSync as _rfsO04 } from 'node:fs';
const _ansO04 = JSON.parse(_rfsO04(new URL('../assessment/answers.json', import.meta.url), 'utf8')).answers;
assert.ok(Math.abs(((100 - 90.5 * 1.03) / 70) * 100 - _ansO04['QT-O04.X1'].fields.impliedPdPct.value) <= 0.05);
assert.ok(Math.abs(Math.exp(-0.08) * 100 - _ansO04['QT-O04.X2'].fields.surv2Pct.value) <= 0.05);
assert.ok(Math.abs((Math.exp(-0.02) - Math.exp(-0.08)) * 100 - _ansO04['QT-O04.X2'].fields.uncondYr2Pct.value) <= 0.05);
assert.ok(Math.abs((1 - Math.exp(-0.06)) * 100 - _ansO04['QT-O04.X2'].fields.condYr2Pct.value) <= 0.05);
assert.equal(8, _ansO04['QT-O04.X4'].fields.equity.value);
assert.equal(17, _ansO04['QT-O04.X4'].fields.mezz.value);
assert.equal(6, _ansO04['QT-O04.X4'].fields.senior.value);
assert.ok(Math.abs((1 - 0.8 ** 2) * 100 - _ansO04['QT-O04.X5'].fields.indepFirstPct.value) <= 0.1);
assert.ok(Math.abs(0.2 ** 2 * 100 - _ansO04['QT-O04.X5'].fields.indepSecondPct.value) <= 0.1);
assert.ok(Math.abs((192 - 194 * 0.9) - _ansO04['QT-O04.X6'].fields.cashNeeded.value) <= 0.05);
assert.ok(Math.abs((200 - 194) - _ansO04['QT-O04.X6'].fields.loss.value) <= 0.05);

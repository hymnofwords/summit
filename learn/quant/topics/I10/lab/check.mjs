// Independent re-build of the I10 lab in JavaScript, plus the lesson and assessment figures.
import assert from 'node:assert/strict';
const near = (a, b, t = 0.006) => assert.ok(Math.abs(a - b) < t, `${a} != ${b}`);
const sum = (a) => a.reduce((s, x) => s + x, 0);
const range = (a, b) => Array.from({ length: b - a }, (_, i) => a + i);

function solve(A, b) {
  const n = b.length;
  let M = A.map((r, i) => [...r, b[i]]);
  for (let c = 0; c < n; c++) {
    let p = c;
    for (let r = c + 1; r < n; r++) if (Math.abs(M[r][c]) > Math.abs(M[p][c])) p = r;
    [M[c], M[p]] = [M[p], M[c]];
    for (let r = 0; r < n; r++) if (r !== c) { const f = M[r][c] / M[c][c]; M[r] = M[r].map((v, k) => v - f * M[c][k]); }
  }
  return M.map((r, i) => r[n] / r[i]);
}
const lsq = (X, z) => solve(
  X[0].map((_, a) => X[0].map((_, b) => sum(X.map((r) => r[a] * r[b])))),
  X[0].map((_, a) => sum(X.map((r, i) => r[a] * z[i]))));
const dot = (a, b) => sum(a.map((v, i) => v * b[i]));

// lab data (same generator as the prompt)
let state = 11;
const uni = () => (state = (state * 16807) % 2147483647) / 2147483647;
const gauss = () => { const a = uni(), b = uni(); return Math.sqrt(-2 * Math.log(a)) * Math.cos(2 * Math.PI * b); };
const HOL = new Set([23, 77, 140, 201, 259, 281]);
const y = range(0, 3).map(() => range(0, 4).map(() => new Array(300).fill(0)));
for (let d = 0; d < 300; d++) {
  if (HOL.has(d)) continue;
  const week = [0.85, 1, 1, 1.05, 1.15][d % 5];
  const month = 1 + 0.2 * Math.sin((2 * Math.PI * d) / 21);
  const market = Math.exp(0.2 * gauss());
  [100, 60].forEach((size, v) => [1.6, 0.8, 0.6, 1.4].forEach((shape, i) => {
    y[v][i][d] = size * shape * week * month * market * Math.exp(0.25 * gauss());
  }));
  [0.15, 0.08, 0.08, 0.25].forEach((chance, i) => { if (uni() < chance) y[2][i][d] = 80 * Math.exp(0.5 * gauss()); });
}
const BOTTOM = range(0, 3).flatMap((v) => range(0, 4).map((i) => [v, i]));
const NODES = [BOTTOM, ...range(0, 3).map((v) => BOTTOM.filter((k) => k[0] === v)), ...BOTTOM.map((k) => [k])];
const LEVEL = [0, 1, 1, 1, ...new Array(12).fill(2)];
const series = NODES.map((node) => range(0, 300).map((d) => sum(node.map(([v, i]) => y[v][i][d]))));
const S = NODES.map((node) => BOTTOM.map((k) => (node.some((m) => m[0] === k[0] && m[1] === k[1]) ? 1 : 0)));

const openDays = (t) => range(0, t).filter((d) => !HOL.has(d));
const waves = (d) => [1, ...[[5, 1], [5, 2], [21, 1]].flatMap(([P, k]) => [Math.sin((2 * Math.PI * k * d) / P), Math.cos((2 * Math.PI * k * d) / P)])];
function harmonic(x, t) {
  const days = openDays(t), X = days.map(waves), z = days.map((d) => Math.log(x[d])), beta = lsq(X, z);
  const smear = sum(z.map((q, i) => Math.exp(q - dot(beta, X[i])))) / z.length;
  return Math.exp(dot(beta, waves(t))) * smear;
}
const naive = (x, t) => { let d = t - 5; while (HOL.has(d)) d -= 5; return x[d]; };
function croston(x, t, alpha = 0.1) {
  let size = null, gap = null, since = 0;
  for (const d of openDays(t)) {
    since++;
    if (x[d] > 0) {
      size = size === null ? x[d] : alpha * x[d] + (1 - alpha) * size;
      gap = gap === null ? since : alpha * since + (1 - alpha) * gap;
      since = 0;
    }
  }
  return ((1 - alpha / 2) * size) / gap;
}
const base = (m, t) => series.map((x, n) => {
  if (HOL.has(t)) return 0;
  if (m === 'naive') return naive(x, t);
  if (NODES[n].every((k) => k[0] === 2)) return croston(x, t);
  return m === 'harmonic' ? harmonic(x, t) : 0.5 * harmonic(x, t) + 0.5 * naive(x, t);
});
const addUp = (b) => S.map((row) => dot(row, b));
const reconcile = (f, v) => {
  const w = S.map((row, r) => row.map((s) => s / Math.sqrt(v[r])));
  const b = lsq(w, f.map((q, r) => q / Math.sqrt(v[r])));
  return addUp(b.map((q) => Math.max(0, q)));
};
const valid = range(180, 240).filter((d) => !HOL.has(d));
const test = range(240, 300).filter((d) => !HOL.has(d));
const F = {}, V = {};
for (const m of ['naive', 'harmonic', 'combo']) {
  F[m] = {};
  for (const t of [...valid, ...range(240, 300)]) F[m][t] = base(m, t);
  V[m] = series.map((x, n) => sum(valid.map((t) => (x[t] - F[m][t][n]) ** 2)) / valid.length);
}
const map = (m, fn) => Object.fromEntries(range(240, 300).map((t) => [t, fn(F[m][t])]));
const R = {
  harm: F.harmonic, combo: F.combo,
  bu: map('harmonic', (f) => addUp(f.slice(4))),
  rec: map('harmonic', (f) => reconcile(f, V.harmonic)),
  comboRec: map('combo', (f) => reconcile(f, V.combo)),
};
// exit checks: coherent, non-negative, holidays zero
for (const fc of [R.bu, R.rec, R.comboRec]) for (let t = 240; t < 300; t++) {
  addUp(fc[t].slice(4)).forEach((v, n) => near(v, fc[t][n], 1e-6));
  assert.ok(fc[t].every((v) => v >= 0));
  if (HOL.has(t)) assert.ok(fc[t].every((v) => v === 0));
}
const ratio = (fc, n) => Math.sqrt(sum(test.map((t) => (series[n][t] - fc[t][n]) ** 2)) / sum(test.map((t) => (series[n][t] - F.naive[t][n]) ** 2)));
const levels = (fc) => [0, 1, 2].map((L) => { const ns = range(0, 16).filter((n) => LEVEL[n] === L); return sum(ns.map((n) => ratio(fc, n))) / ns.length; });
const table = { harm: [0.595, 0.618, 0.687], bu: [0.595, 0.618, 0.687], rec: [0.593, 0.618, 0.687], combo: [0.73, 0.704, 0.76], comboRec: [0.715, 0.703, 0.759] };
for (const [k, want] of Object.entries(table)) levels(R[k]).forEach((v, i) => near(v, want[i], 0.0015));
[0.168, 0.24, 0.327].forEach((want, L) => {
  const ns = range(0, 16).filter((n) => LEVEL[n] === L);
  near(sum(ns.map((n) => sum(test.map((t) => Math.abs(series[n][t] - R.rec[t][n]))))) / sum(ns.map((n) => sum(test.map((t) => series[n][t])))), want, 0.005);
});
near(Math.max(...test.map((t) => Math.abs(F.harmonic[t][0] - sum(F.harmonic[t].slice(4))))), 30.02, 0.05);
assert.deepEqual(range(0, 16).filter((n) => ratio(R.comboRec, n) >= 1), [12]);
near(ratio(R.comboRec, 12), 1.115, 0.0015);
for (let i = 0; i < 4; i++) {
  const x = y[2][i];
  const err = (f) => { const e = test.map((t) => x[t] - f(t)); return [sum(e.map(Math.abs)) / e.length, Math.sqrt(sum(e.map((v) => v * v)) / e.length)]; };
  const z = err(() => 0), c = err((t) => croston(x, t)), s = err((t) => naive(x, t));
  assert.ok(z[0] < c[0] && z[0] < s[0]);
  assert.equal(c[1] < z[1], i > 0);
  const zeros = test.filter((t) => x[t] === 0).length;
  assert.ok(zeros >= 43 && zeros <= 53);
}
assert.equal(test.length, 58);

// Part 8: separated outage-only vs drop-21-day-only vs combined verification
{
  const runStress = (outage270, with21) => {
    const sy = y.map((v) => v.map((s) => s.slice()));
    if (outage270) for (let v = 0; v < 3; v++) for (let i = 0; i < 4; i++) sy[v][i][270] *= 0.5;
    const sSeries = NODES.map((node) => range(0, 300).map((d) => sum(node.map(([v, i]) => sy[v][i][d]))));
    const pairs = with21 ? [[5, 1], [5, 2], [21, 1]] : [[5, 1], [5, 2]];
    const wFn = (d) => [1, ...pairs.flatMap(([P, k]) => [Math.sin((2 * Math.PI * k * d) / P), Math.cos((2 * Math.PI * k * d) / P)])];
    const hFn = (x, t) => {
      const days = openDays(t), X = days.map(wFn), z = days.map((d) => Math.log(x[d])), beta = lsq(X, z);
      const smear = sum(z.map((q, i) => Math.exp(q - dot(beta, X[i])))) / z.length;
      return Math.exp(dot(beta, wFn(t))) * smear;
    };
    const bFn = (m, t) => sSeries.map((x, n) => {
      if (HOL.has(t)) return 0;
      if (m === 'naive') return naive(x, t);
      if (NODES[n].every((k) => k[0] === 2)) return croston(x, t);
      return hFn(x, t);
    });
    const Fn = {}, Fh = {};
    for (const t of [...valid, ...range(240, 300)]) { Fn[t] = bFn('naive', t); Fh[t] = bFn('harmonic', t); }
    const Vh = sSeries.map((x, n) => sum(valid.map((t) => (x[t] - Fh[t][n]) ** 2)) / valid.length);
    const Rec = Object.fromEntries(range(240, 300).map((t) => [t, reconcile(Fh[t], Vh)]));
    const rFn = (fc, n) => Math.sqrt(sum(test.map((t) => (sSeries[n][t] - fc[t][n]) ** 2)) / sum(test.map((t) => (sSeries[n][t] - Fn[t][n]) ** 2)));
    const lvls = [0, 1, 2].map((L) => { const ns = range(0, 16).filter((n) => LEVEL[n] === L); return sum(ns.map((n) => rFn(Rec, n))) / ns.length; });
    const gap = Math.max(...test.map((t) => Math.abs(Fh[t][0] - sum(Fh[t].slice(4)))));
    return { lvls, gap };
  };
  const outOnly = runStress(true, true);
  const drop21 = runStress(false, false);
  const both = runStress(true, false);
  [0.597, 0.622, 0.688].forEach((v, i) => near(outOnly.lvls[i], v, 0.002));
  [0.688, 0.695, 0.734].forEach((v, i) => near(drop21.lvls[i], v, 0.002));
  [0.698, 0.701, 0.738].forEach((v, i) => near(both.lvls[i], v, 0.002));
  near(drop21.gap, 21.71, 0.05);
}

// lesson 1: harmonic fits of the average day, and the hand table
const day = [24, 15, 11, 9, 8, 10, 13, 22];
const row = (t, K) => [1, ...range(1, K + 1).flatMap((k) => { const a = (2 * Math.PI * k * t) / 8; return 2 * k < 8 ? [Math.cos(a), Math.sin(a)] : [Math.cos(a)]; })];
[5.61, 1.97, 0.87, 0].forEach((want, K) => {
  const X = range(0, 8).map((t) => row(t, K)), beta = lsq(X, day);
  near(Math.sqrt(sum(day.map((v, t) => (v - dot(beta, X[t])) ** 2)) / 8), want);
});
[[0, 62], [2, 55], [4, 38], [6, 45]].forEach(([t, v]) => near(50 + 12 * Math.cos((2 * Math.PI * t) / 8) + 5 * Math.sin((2 * Math.PI * t) / 8), v));
// lesson 2
const trend = (a, b, s, d, t) => a + b * t + d * Math.max(0, t - s);
assert.deepEqual([8, 10, 15].map((t) => trend(100, 5, 10, -4, t)), [140, 150, 155]);
assert.deepEqual([25, 40].map((t) => trend(60, 2, 20, -2, t)), [100, 100]);
assert.deepEqual([0, 5, 10, 15, 20].map((t) => Math.round(800 / (1 + Math.exp(-0.3 * (t - 10))))), [38, 146, 400, 654, 762]);
// lesson 3
const obs = [0, 0, 0, 0, 0, 0, 0, 0, 40, 60];
const mae = (f) => sum(obs.map((v) => Math.abs(v - f))) / 10, rmse = (f) => Math.sqrt(sum(obs.map((v) => (v - f) ** 2)) / 10);
near(mae(0), 10); near(mae(10), 16); near(rmse(0), 22.8, 0.05); near(rmse(10), 20.5, 0.05);
near(0.9 * (34 / 3.4), 9);
let p = 1 / 3, size = 30;
p = 0.2 + 0.8 * p * 0.8 ** 4; size = 0.2 * 50 + 0.8 * size;
near(p * size, 10.5, 0.05); near(p * 0.8 ** 4 * size, 4.3, 0.05);
near(Math.log(9), 2.197, 0.001); near(1 / (1 + Math.exp(-(Math.log(9) + 0.8))), 0.952, 0.001);
// lesson 4
const avg = (a, b, r) => Math.sqrt((a * a + b * b + 2 * r * a * b) / 4);
near(avg(10, 10, 0), 7.07); near(avg(10, 10, 0.8), 9.49); near(avg(10, 30, 0), 15.81); near(avg(8, 8, 1), 8);
// lesson 5
const cv2 = (a) => { const m = sum(a) / a.length; return sum(a.map((v) => (v - m) ** 2)) / a.length / m ** 2; };
near(cv2([12, 18, 30]), 0.14);
// assessment
assert.deepEqual([30, 40].map((t) => trend(200, 3, 20, -5, t)), [240, 220]);
near((0.95 * 22) / 3.9, 5.359, 0.001); near((0.1 + 0.9 * 0.25 * 0.81) * 22, 6.21);
near(avg(8, 12, 0.5), 8.72);
const w = (144 - 48) / (64 + 144 - 96);
near(w, 0.857, 0.001); near(Math.sqrt(w * w * 64 + (1 - w) ** 2 * 144 + 2 * w * (1 - w) * 48), 7.86);
near(cv2([5, 45, 10]), 0.79);
console.log('I10 lab check ok');

// Independent assessment/answers.json structural & misconception-isolation verification
import { readFileSync as _rfs_I10 } from 'node:fs';
import _assert_I10 from 'node:assert/strict';
{
  const _tasks = JSON.parse(_rfs_I10(new URL('../assessment/tasks.json', import.meta.url), 'utf8'));
  const _ans = JSON.parse(_rfs_I10(new URL('../assessment/answers.json', import.meta.url), 'utf8'));
  _assert_I10.equal(_tasks.version, _ans.version, 'I10: tasks/answers version mismatch');
  for (const _task of _tasks.tasks || []) {
    const _rec = _ans.answers?.[_task.id];
    _assert_I10.ok(_rec, 'I10: missing answer for ' + _task.id);
    _assert_I10.ok((_rec.working || _rec.explanation || '').trim().length > 0, 'I10: empty working for ' + _task.id);
    for (const _f of _task.fields || []) {
      if (_f.type === 'text') continue;
      const _exp = _rec.fields?.[_f.name];
      _assert_I10.ok(_exp, 'I10: missing field key ' + _task.id + '.' + _f.name);
      if (_f.type === 'choice') {
        const _opts = (_f.options || []).map((o) => String(typeof o === 'object' ? o.value : o));
        _assert_I10.ok(_opts.includes(String(_exp.value)), 'I10: invalid choice key ' + _task.id + '.' + _f.name);
      } else {
        _assert_I10.ok(Number.isFinite(_exp.value), 'I10: non-finite key ' + _task.id + '.' + _f.name);
        const _tol = _f.type === 'integer' ? 0 : Number(_exp.tolerance ?? 1e-6);
        for (const _m of _exp.misconceptions || []) {
          const _mv = Number(_m.value);
          if (Number.isFinite(_mv)) {
            _assert_I10.ok(Math.abs(_mv - Number(_exp.value)) > _tol + 1e-9, 'I10: misconception overlaps tolerance in ' + _task.id + '.' + _f.name);
          }
        }
      }
    }
  }
}

import assert from 'node:assert/strict';

let seed = 4321;
const unif = () => (seed = (seed * 16807) % 2147483647) / 2147483647;
const gauss = () => Math.sqrt(-2 * Math.log(unif())) * Math.cos(2 * Math.PI * unif());
const mean = (a) => a.reduce((s, v) => s + v, 0) / a.length;
const cov = (p, q) => { const a = mean(p), b = mean(q); return p.reduce((s, v, i) => s + (v - a) * (q[i] - b), 0) / p.length; };
const mat = (u, v) => [0, 1].map((i) => [0, 1].map((j) => cov(u[i], v[j])));
const inv = ([[a, b], [c, d]]) => { const k = a * d - b * c; return [[d / k, -b / k], [-c / k, a / k]]; };
const mul = (p, q) => [0, 1].map((i) => [0, 1].map((j) => p[i][0] * q[0][j] + p[i][1] * q[1][j]));
function trace(rows) {
  const lev = [0, 1].map((i) => rows.slice(0, -1).map((r) => r[i]));
  const dif = [0, 1].map((i) => rows.slice(1).map((r, t) => r[i] - rows[t][i]));
  const s01 = mat(dif, lev), s10 = [[s01[0][0], s01[1][0]], [s01[0][1], s01[1][1]]];
  const m = mul(mul(inv(mat(lev, lev)), s10), mul(inv(mat(dif, dif)), s01));
  const tr = m[0][0] + m[1][1], det = m[0][0] * m[1][1] - m[0][1] * m[1][0];
  const root = Math.sqrt(Math.max(tr * tr - 4 * det, 0));
  const T = rows.length - 1, l1 = (tr + root) / 2, l2 = (tr - root) / 2;
  return [-T * (Math.log(1 - l1) + Math.log(1 - l2)), -T * Math.log(1 - l2)];
}
const rank = (rows) => { const [a, b] = trace(rows); return a <= 17.8 ? 0 : b <= 8.1 ? 1 : 2; };
function make(kind) {
  let w = 0, u = 0, a = 0, b = 0;
  return Array.from({ length: 500 }, () => {
    if (kind === 'linked') { w += gauss(); u = 0.9 * u + gauss(); return [20 + 1.6 * w + u, 50 + w]; }
    if (kind === 'unrelated') { a += 1.6 * gauss(); b += gauss(); return [20 + a, 50 + b]; }
    w += gauss(); a += 0.15 * gauss(); b += 0.15 * gauss(); return [20 + w + a, 50 + w + b];
  });
}
const share = (kind, k) => { let n = 0; for (let i = 0; i < 600; i++) n += rank(make(kind)) === k; return n / 600; };
assert.ok(share('linked', 1) > 0.9);
assert.ok(share('unrelated', 0) > 0.9);
assert.ok(share('lookalike', 0) > 0.9);

// critical values under no drift
const t0 = Array.from({ length: 3000 }, () => {
  let a = 0, b = 0;
  return trace(Array.from({ length: 501 }, () => [(a += gauss()), (b += gauss())]))[0];
}).sort((x, y) => x - y);
assert.ok(Math.abs(t0[2850] - 17.8) < 1);

// lab reconciliation
const base = [200, 130, 80, 70, 52], v = [16, 9, 4, 4, 4];
const C = [[1, 0, -1, -1, -1], [0, 1, 0, -1, -1]];
const gap = C.map((r) => r.reduce((s, c, k) => s + c * base[k], 0));
const Mi = inv(C.map((r) => C.map((q) => r.reduce((s, c, k) => s + c * v[k] * q[k], 0))));
const lam = Mi.map((r) => r[0] * gap[0] + r[1] * gap[1]);
const fit = base.map((f, k) => f - v[k] * (C[0][k] * lam[0] + C[1][k] * lam[1]));
assert.ok(Math.abs(fit[0] - fit[2] - fit[3] - fit[4]) < 1e-9 && Math.abs(fit[1] - fit[3] - fit[4]) < 1e-9);
assert.deepEqual(fit.map((x) => x.toFixed(2)), ['203.81', '124.76', '79.05', '71.38', '53.38']);

// lesson numbers
const near = (a, b, tol = 0.01) => assert.ok(Math.abs(a - b) < tol, `${a} vs ${b}`);
const x = [2, -2, 1, -1, 0], y = [0, 2, -2, 1, -1];
near(x.reduce((s, q, i) => s + q * y[i], 0) / 10, -0.7);
near([1, 2, 3, 4].reduce((s, i) => s + x[i - 1] * y[i], 0) / 10, 1);
near((16 / 2) / (396 / 200), 4.04);
near(100 * (0.05 ** -0.01 - 1), 3.04);
const A = [[0.5, 0.3], [0.1, 0.4]];
const step = (p) => A.map((r) => r[0] * p[0] + r[1] * p[1]);
near(step([2, 1])[0], 1.3); near(step(step([2, 1]))[0], 0.83); near(step(step([2, 1]))[1], 0.37);
let p = [0, 1];
for (const want of [[0.3, 0.4], [0.27, 0.19], [0.19, 0.1]]) { p = step(p); near(p[0], want[0]); near(p[1], want[1]); }
near((0.9 + Math.sqrt(0.81 - 0.68)) / 2, 0.63); near((0.9 - Math.sqrt(0.81 - 0.68)) / 2, 0.27);
near(Math.log(0.5) / Math.log(0.8), 3.1, 0.05);
near(-250 * (Math.log(0.92) + Math.log(0.994)), 22.35); near(-250 * Math.log(0.994), 1.5);
near(1 / 0.45, 2.22); near(1.8 * 0.45, 0.81);
near(100 * 55 / 94, 58.5, 0.05);
assert.deepEqual([100 - 6 * 4 / 6, 55 + 6 / 6, 39 + 6 / 6], [96, 56, 40]);
console.log('I06 lab checks passed');

// Independent assessment/answers.json structural & misconception-isolation verification
import { readFileSync as _rfs_I06 } from 'node:fs';
import _assert_I06 from 'node:assert/strict';
{
  const _tasks = JSON.parse(_rfs_I06(new URL('../assessment/tasks.json', import.meta.url), 'utf8'));
  const _ans = JSON.parse(_rfs_I06(new URL('../assessment/answers.json', import.meta.url), 'utf8'));
  _assert_I06.equal(_tasks.version, _ans.version, 'I06: tasks/answers version mismatch');
  for (const _task of _tasks.tasks || []) {
    const _rec = _ans.answers?.[_task.id];
    _assert_I06.ok(_rec, 'I06: missing answer for ' + _task.id);
    _assert_I06.ok((_rec.working || _rec.explanation || '').trim().length > 0, 'I06: empty working for ' + _task.id);
    for (const _f of _task.fields || []) {
      if (_f.type === 'text') continue;
      const _exp = _rec.fields?.[_f.name];
      _assert_I06.ok(_exp, 'I06: missing field key ' + _task.id + '.' + _f.name);
      if (_f.type === 'choice') {
        const _opts = (_f.options || []).map((o) => String(typeof o === 'object' ? o.value : o));
        _assert_I06.ok(_opts.includes(String(_exp.value)), 'I06: invalid choice key ' + _task.id + '.' + _f.name);
      } else {
        _assert_I06.ok(Number.isFinite(_exp.value), 'I06: non-finite key ' + _task.id + '.' + _f.name);
        const _tol = _f.type === 'integer' ? 0 : Number(_exp.tolerance ?? 1e-6);
        for (const _m of _exp.misconceptions || []) {
          const _mv = Number(_m.value);
          if (Number.isFinite(_mv)) {
            _assert_I06.ok(Math.abs(_mv - Number(_exp.value)) > _tol + 1e-9, 'I06: misconception overlaps tolerance in ' + _task.id + '.' + _f.name);
          }
        }
      }
    }
  }
}

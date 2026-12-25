// Independent checks of the lab, lesson and assessment numbers.
import assert from 'node:assert/strict';
const near = (a, b, t) => assert.ok(Math.abs(a - b) <= t, `${a} != ${b}`);
const central = (f, x, h) => (f(x + h) - f(x - h)) / (2 * h);
const forward = (f, x, h) => (f(x + h) - f(x)) / h;

// Lab: value and sensitivity by two routes.
const V = (r) => 10000 / (1 + r) ** 7;
const dV = (-7 * 10000) / 1.05 ** 8;
near(V(0.05), 7106.813, 0.001);
near(dV, -47378.755, 0.001);
near(central(V, 0.05, 1e-5), dV, 1e-4);
const err = (est, h) => Math.abs(est(V, 0.05, h) - dV);
assert.ok(err(central, 1e-5) < err(central, 1e-2)); // smaller step helps...
assert.ok(err(central, 1e-13) > err(central, 1e-5)); // ...until rounding takes over
assert.ok(err(forward, 1e-14) > err(forward, 1e-8));
assert.equal(central(V, 0.05, 1e-18), 0);

// Lesson 1
near(0.8 * (0.6 * 100 - 12), 38.4, 1e-9);
near(1000 * (1 + 0.06 / 12) ** 24, 1127.16, 0.005);
// Lesson 2
near((1 + 0.06 / 12) ** 12, 1.061678, 5e-7);
near((1 + 0.06 / 365) ** 365, 1.061831, 5e-7);
near(Math.exp(0.06), 1.061837, 5e-7);
// Lesson 3
const cost = (q) => 0.002 * q * q;
[[50, 0.5], [10, 0.42], [1, 0.402], [0.01, 0.40002]].forEach(([h, v]) => near(forward(cost, 100, h), v, 1e-8));
near(cost(103), 21.218, 1e-9);
const cube = (x) => x ** 3;
near(forward(cube, 2, 0.1), 12.61, 1e-9);
near(central(cube, 2, 0.1), 12.01, 1e-9);
[[1e-2, '12.000100000'], [1e-5, '12.000000000'], [1e-11, '12.000000993'], [1e-14, '12.123635429']]
  .forEach(([h, s]) => assert.equal(central(cube, 2, h).toFixed(9), s));
assert.equal(central(cube, 2, 1e-16), 0);
const call = (s) => Math.max(s - 100, 0);
assert.equal(central(call, 100, 0.001).toFixed(6), '0.500000');
// Lesson 4
const R = (q) => (50 - 0.01 * q) * q;
near(R(1001) - R(1000), 29.99, 1e-8);
near(1500 * 1.04 ** 2, 1622.4, 1e-9);
near(500 * (1.05 ** 3 - 1.04 ** 3), 16.38, 0.001);
near(central((d) => d * Math.exp(-0.5 * d), 2, 1e-5), 0, 1e-8);
near(central((x) => (1 + 2 * x) ** 3, 1, 1e-5), 54, 1e-6);
// Lesson 5
near(200000 / 99 - 2000, 20.202, 0.001);
const P = (y) => 5 / (1 + y) + 5 / (1 + y) ** 2 + 105 / (1 + y) ** 3;
near(P(0.05), 100, 1e-9);
near(central(P, 0.05, 1e-6), -272.32, 0.005);
let lo = 0.03, hi = 0.05;
for (let i = 0; i < 60; i++) { const m = (lo + hi) / 2; if (P(m) > 101) lo = m; else hi = m; }
near((0.05 - lo) * 100, 0.36, 0.005);

// Assessment key
near(0.75 * (0.45 * 200 - 9), 60.75, 1e-9);
near(0.75 * 0.45 * 200 - 9, 58.5, 1e-9);
const V2 = (r) => 25000 / (1 + r) ** 4;
near(V2(0.06), 19802.34, 0.005);
near(central(V2, 0.06, 1e-5), -74725.82, 0.01);
near(central(V2, 0.06, 1e-3), -74725.82, 0.5);
near(central((q) => (80 - 0.02 * q) * q, 1500, 1e-3), 20, 1e-6);
near(central((r) => 800 * (1 + r / 2) ** 6, 0.08, 1e-5), 2919.97, 0.005);
near(4000000 / 390 - 10000, 256.41, 0.005);
console.log('D01 checks pass');

// Independent assessment/answers.json structural & misconception-isolation verification
import { readFileSync as _rfs_D01 } from 'node:fs';
import _assert_D01 from 'node:assert/strict';
{
  const _tasks = JSON.parse(_rfs_D01(new URL('../assessment/tasks.json', import.meta.url), 'utf8'));
  const _ans = JSON.parse(_rfs_D01(new URL('../assessment/answers.json', import.meta.url), 'utf8'));
  _assert_D01.equal(_tasks.version, _ans.version, 'D01: tasks/answers version mismatch');
  for (const _task of _tasks.tasks || []) {
    const _rec = _ans.answers?.[_task.id];
    _assert_D01.ok(_rec, 'D01: missing answer for ' + _task.id);
    _assert_D01.ok((_rec.working || _rec.explanation || '').trim().length > 0, 'D01: empty working for ' + _task.id);
    for (const _f of _task.fields || []) {
      if (_f.type === 'text') continue;
      const _exp = _rec.fields?.[_f.name];
      _assert_D01.ok(_exp, 'D01: missing field key ' + _task.id + '.' + _f.name);
      if (_f.type === 'choice') {
        const _opts = (_f.options || []).map((o) => String(typeof o === 'object' ? o.value : o));
        _assert_D01.ok(_opts.includes(String(_exp.value)), 'D01: invalid choice key ' + _task.id + '.' + _f.name);
      } else {
        _assert_D01.ok(Number.isFinite(_exp.value), 'D01: non-finite key ' + _task.id + '.' + _f.name);
        const _tol = _f.type === 'integer' ? 0 : Number(_exp.tolerance ?? 1e-6);
        for (const _m of _exp.misconceptions || []) {
          const _mv = Number(_m.value);
          if (Number.isFinite(_mv)) {
            _assert_D01.ok(Math.abs(_mv - Number(_exp.value)) > _tol + 1e-9, 'D01: misconception overlaps tolerance in ' + _task.id + '.' + _f.name);
          }
        }
      }
    }
  }
}

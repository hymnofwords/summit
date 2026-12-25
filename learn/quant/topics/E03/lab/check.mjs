// Confirms lesson, lab and assessment figures.
import assert from 'node:assert/strict';
const near = (a, b, t = 6e-4) => assert.ok(Math.abs(a - b) < t, `${a} != ${b}`);
const C = (n, k) => { let r = 1; for (let i = 1; i <= k; i++) r = (r * (n - k + i)) / i; return r; };
let big = 0, small = 0;
for (let a = 1; a <= 6; a++) for (let b = 1; b <= 6; b++) { big += Math.max(a, b); small += Math.min(a, b); }
assert.equal(big, 161); assert.equal(small, 91);
const bin = (k, n, p) => C(n, k) * p ** k * (1 - p) ** (n - k);
near(bin(6, 10, 0.6), 0.251); near(bin(8, 10, 0.6) + bin(9, 10, 0.6) + bin(10, 10, 0.6), 0.167);
near((C(5, 2) * C(15, 2)) / C(20, 4), 0.217); near(bin(2, 4, 0.25), 0.211);
near(C(15, 4) / C(20, 4), 0.282); near(bin(0, 4, 0.25), 0.316);
near(Math.exp(-3), 0.05); near((Math.exp(-3) * 9) / 2, 0.224); near(Math.exp(-6), 0.0025);
near(0.8 * 0.8 * 0.2, 0.128); near(0.8 ** 5, 0.328);
const counts = [0, 0, 0, 12, 0, 0, 0, 12];
const mean = counts.reduce((a, b) => a + b) / 8;
assert.equal(mean, 3); assert.equal(counts.reduce((a, x) => a + (x - mean) ** 2, 0) / 8, 27);
near(C(6, 2) * C(24, 3) / C(30, 5), 0.213); near(1 - Math.exp(-6), 0.9975);
near(0.9 ** 10, 0.349);

// Independent assessment/answers.json structural & misconception-isolation verification
import { readFileSync as _rfs_E03 } from 'node:fs';
import _assert_E03 from 'node:assert/strict';
{
  const _tasks = JSON.parse(_rfs_E03(new URL('../assessment/tasks.json', import.meta.url), 'utf8'));
  const _ans = JSON.parse(_rfs_E03(new URL('../assessment/answers.json', import.meta.url), 'utf8'));
  _assert_E03.equal(_tasks.version, _ans.version, 'E03: tasks/answers version mismatch');
  for (const _task of _tasks.tasks || []) {
    const _rec = _ans.answers?.[_task.id];
    _assert_E03.ok(_rec, 'E03: missing answer for ' + _task.id);
    _assert_E03.ok((_rec.working || _rec.explanation || '').trim().length > 0, 'E03: empty working for ' + _task.id);
    for (const _f of _task.fields || []) {
      if (_f.type === 'text') continue;
      const _exp = _rec.fields?.[_f.name];
      _assert_E03.ok(_exp, 'E03: missing field key ' + _task.id + '.' + _f.name);
      if (_f.type === 'choice') {
        const _opts = (_f.options || []).map((o) => String(typeof o === 'object' ? o.value : o));
        _assert_E03.ok(_opts.includes(String(_exp.value)), 'E03: invalid choice key ' + _task.id + '.' + _f.name);
      } else {
        _assert_E03.ok(Number.isFinite(_exp.value), 'E03: non-finite key ' + _task.id + '.' + _f.name);
        const _tol = _f.type === 'integer' ? 0 : Number(_exp.tolerance ?? 1e-6);
        for (const _m of _exp.misconceptions || []) {
          const _mv = Number(_m.value);
          if (Number.isFinite(_mv)) {
            _assert_E03.ok(Math.abs(_mv - Number(_exp.value)) > _tol + 1e-9, 'E03: misconception overlaps tolerance in ' + _task.id + '.' + _f.name);
          }
        }
      }
    }
  }
}

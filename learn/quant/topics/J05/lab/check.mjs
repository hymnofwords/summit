import assert from 'node:assert/strict';
const g = (p, b, f) => p * Math.log(1 + b * f) + (1 - p) * Math.log(1 - f);
const kelly = (p, b) => p - (1 - p) / b;
assert.ok(Math.abs(kelly(0.55, 1) - 0.1) < 1e-9 && Math.abs(kelly(0.99, 1 / 9) - 0.9) < 1e-9);
assert.ok(g(0.99, 1 / 9, 0.9) > 10 * g(0.55, 1, 0.1));
assert.ok(g(0.53, 1, 0.1) > 0 && g(0.95, 1 / 9, 0.9) < 0 && 0.95 / 9 - 0.05 > 0);
assert.equal(g(0.99, 1 / 9, 1), -Infinity);
// step 3: 1,000 bets, many runs
let seed = 11;
const rnd = () => (seed = (seed * 16807) % 2147483647) / 2147483647;
const logs = (p, b, f) => Array.from({ length: 3000 }, () => {
  let x = 0;
  for (let i = 0; i < 1000; i++) x += Math.log(rnd() < p ? 1 + b * f : 1 - f);
  return x;
}).sort((a, c) => a - c);
const A = logs(0.55, 1, 0.1), B = logs(0.99, 1 / 9, 0.9);
const belowStart = A.filter((x) => x < 0).length / A.length;
assert.ok(Math.abs(Math.exp(A[1500]) - 150) < 50 && belowStart > 0.04 && belowStart < 0.08);
assert.ok(Math.abs(B[1500] / Math.LN10 - 31) < 1 && B[0] > A[1500]);
// lesson numbers
assert.ok(Math.abs(g(0.6, 1, 0.1) - 0.0150) < 1e-4 && Math.abs(g(0.6, 1, 0.2) - 0.0201) < 1e-4 && Math.abs(g(0.6, 1, 0.4) + 0.0024) < 1e-4);
assert.ok(Math.abs(g(0.55, 1, 0.2) + 0.0001) < 1e-4 && Math.abs(g(0.55, 1, 0.1) - 0.0050) < 1e-4);

// Independent assessment/answers.json structural & misconception-isolation verification
import { readFileSync as _rfs_J05 } from 'node:fs';
import _assert_J05 from 'node:assert/strict';
{
  const _tasks = JSON.parse(_rfs_J05(new URL('../assessment/tasks.json', import.meta.url), 'utf8'));
  const _ans = JSON.parse(_rfs_J05(new URL('../assessment/answers.json', import.meta.url), 'utf8'));
  _assert_J05.equal(_tasks.version, _ans.version, 'J05: tasks/answers version mismatch');
  for (const _task of _tasks.tasks || []) {
    const _rec = _ans.answers?.[_task.id];
    _assert_J05.ok(_rec, 'J05: missing answer for ' + _task.id);
    _assert_J05.ok((_rec.working || _rec.explanation || '').trim().length > 0, 'J05: empty working for ' + _task.id);
    for (const _f of _task.fields || []) {
      if (_f.type === 'text') continue;
      const _exp = _rec.fields?.[_f.name];
      _assert_J05.ok(_exp, 'J05: missing field key ' + _task.id + '.' + _f.name);
      if (_f.type === 'choice') {
        const _opts = (_f.options || []).map((o) => String(typeof o === 'object' ? o.value : o));
        _assert_J05.ok(_opts.includes(String(_exp.value)), 'J05: invalid choice key ' + _task.id + '.' + _f.name);
      } else {
        _assert_J05.ok(Number.isFinite(_exp.value), 'J05: non-finite key ' + _task.id + '.' + _f.name);
        const _tol = _f.type === 'integer' ? 0 : Number(_exp.tolerance ?? 1e-6);
        for (const _m of _exp.misconceptions || []) {
          const _mv = Number(_m.value);
          if (Number.isFinite(_mv)) {
            _assert_J05.ok(Math.abs(_mv - Number(_exp.value)) > _tol + 1e-9, 'J05: misconception overlaps tolerance in ' + _task.id + '.' + _f.name);
          }
        }
      }
    }
  }
}

import assert from 'node:assert/strict';
const near = (a, b, e = 1e-9) => assert.ok(Math.abs(a - b) < e, `${a} != ${b}`);
const price = { 0: 40, 1: 40.15, 2: 40.28, 5: 40.4 };
const res = Object.values(price).map((p) => +(40.5 - 0.05 - (p + 0.05)).toFixed(2));
assert.deepEqual(res, [0.4, 0.25, 0.12, 0]);
near(25 - 24.2, 0.8, 1e-6); near(24.2 - 19, 5.2, 1e-6); near(5.2 / (5.2 + 0.8), 0.8667, 1e-3); near(25 - 20, 5);
// lesson numbers
near(210 - 200, 10); near(220 - 210, 10); near(100 * 2 * 1 * 0.05, 10); near(100 * -1 * -2 * 0.05, 10);
near(184 - 192, -8); near(10 / 12, 0.8333, 1e-3); near(500000 * 0.02, 10000); near(0.04 - 0.05, -0.01);

// Independent assessment/answers.json structural & misconception-isolation verification
import { readFileSync as _rfs_K05 } from 'node:fs';
import _assert_K05 from 'node:assert/strict';
{
  const _tasks = JSON.parse(_rfs_K05(new URL('../assessment/tasks.json', import.meta.url), 'utf8'));
  const _ans = JSON.parse(_rfs_K05(new URL('../assessment/answers.json', import.meta.url), 'utf8'));
  _assert_K05.equal(_tasks.version, _ans.version, 'K05: tasks/answers version mismatch');
  for (const _task of _tasks.tasks || []) {
    const _rec = _ans.answers?.[_task.id];
    _assert_K05.ok(_rec, 'K05: missing answer for ' + _task.id);
    _assert_K05.ok((_rec.working || _rec.explanation || '').trim().length > 0, 'K05: empty working for ' + _task.id);
    for (const _f of _task.fields || []) {
      if (_f.type === 'text') continue;
      const _exp = _rec.fields?.[_f.name];
      _assert_K05.ok(_exp, 'K05: missing field key ' + _task.id + '.' + _f.name);
      if (_f.type === 'choice') {
        const _opts = (_f.options || []).map((o) => String(typeof o === 'object' ? o.value : o));
        _assert_K05.ok(_opts.includes(String(_exp.value)), 'K05: invalid choice key ' + _task.id + '.' + _f.name);
      } else {
        _assert_K05.ok(Number.isFinite(_exp.value), 'K05: non-finite key ' + _task.id + '.' + _f.name);
        const _tol = _f.type === 'integer' ? 0 : Number(_exp.tolerance ?? 1e-6);
        for (const _m of _exp.misconceptions || []) {
          const _mv = Number(_m.value);
          if (Number.isFinite(_mv)) {
            _assert_K05.ok(Math.abs(_mv - Number(_exp.value)) > _tol + 1e-9, 'K05: misconception overlaps tolerance in ' + _task.id + '.' + _f.name);
          }
        }
      }
    }
  }
}

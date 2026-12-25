// Confirms lesson and assessment figures.
import assert from 'node:assert/strict';
const near = (a, b, t = 0.006) => assert.ok(Math.abs(a - b) < t, `${a} != ${b}`);
const dot = (a, b) => a.reduce((s, x, i) => s + x * b[i], 0);
const len = (a) => Math.sqrt(dot(a, a));
assert.equal(dot([10, -5, 20], [50, 200, 10]), -300);
assert.equal(dot([10, -5, 20], [1, -3, 0.5]), 35);
near(len([10, -5, 20]), 22.91);
near(dot([1, -2, 1], [2, -3, 1]) / (len([1, -2, 1]) * len([2, -3, 1])), 0.982, 0.001);
const d = (p, q) => len(p.map((x, i) => x - q[i]));
near(d([5, 0.25], [5.5, 2.25]), 2.06); near(d([5, 0.25], [1, 0.3]), 4.0);
near(d([4, 0], [5.25, 1.25]), 1.77); near(d([4, 0], [1.25, 1.25]), 3.02);
assert.equal(dot([4, -2], [25, 40]), 20);
near(dot([3, 4], [4, 3]) / 25, 0.96);

// Independent assessment/answers.json structural & misconception-isolation verification
import { readFileSync as _rfs_D04 } from 'node:fs';
import _assert_D04 from 'node:assert/strict';
{
  const _tasks = JSON.parse(_rfs_D04(new URL('../assessment/tasks.json', import.meta.url), 'utf8'));
  const _ans = JSON.parse(_rfs_D04(new URL('../assessment/answers.json', import.meta.url), 'utf8'));
  _assert_D04.equal(_tasks.version, _ans.version, 'D04: tasks/answers version mismatch');
  for (const _task of _tasks.tasks || []) {
    const _rec = _ans.answers?.[_task.id];
    _assert_D04.ok(_rec, 'D04: missing answer for ' + _task.id);
    _assert_D04.ok((_rec.working || _rec.explanation || '').trim().length > 0, 'D04: empty working for ' + _task.id);
    for (const _f of _task.fields || []) {
      if (_f.type === 'text') continue;
      const _exp = _rec.fields?.[_f.name];
      _assert_D04.ok(_exp, 'D04: missing field key ' + _task.id + '.' + _f.name);
      if (_f.type === 'choice') {
        const _opts = (_f.options || []).map((o) => String(typeof o === 'object' ? o.value : o));
        _assert_D04.ok(_opts.includes(String(_exp.value)), 'D04: invalid choice key ' + _task.id + '.' + _f.name);
      } else {
        _assert_D04.ok(Number.isFinite(_exp.value), 'D04: non-finite key ' + _task.id + '.' + _f.name);
        const _tol = _f.type === 'integer' ? 0 : Number(_exp.tolerance ?? 1e-6);
        for (const _m of _exp.misconceptions || []) {
          const _mv = Number(_m.value);
          if (Number.isFinite(_mv)) {
            _assert_D04.ok(Math.abs(_mv - Number(_exp.value)) > _tol + 1e-9, 'D04: misconception overlaps tolerance in ' + _task.id + '.' + _f.name);
          }
        }
      }
    }
  }
}

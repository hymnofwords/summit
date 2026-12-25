// Confirms lesson and assessment figures.
import assert from 'node:assert/strict';
const near = (a, b, t = 0.006) => assert.ok(Math.abs(a - b) < t, `${a} != ${b}`);
near(1 / (1 - 0.81), 5.263); near(Math.log(0.5) / Math.log(0.9), 6.58, 0.01);
near(1 / (1 - 0.25), 1.333); near(1 + (2 * 50 * 50) / 100, 51);
near(Math.sqrt(21), 4.583); near(20 / 21, 0.952);
near(1 / (1 - 0.64), 2.778); near(Math.log(0.5) / Math.log(0.8), 3.106);

// Independent assessment/answers.json structural & misconception-isolation verification
import { readFileSync as _rfs_I03 } from 'node:fs';
import _assert_I03 from 'node:assert/strict';
{
  const _tasks = JSON.parse(_rfs_I03(new URL('../assessment/tasks.json', import.meta.url), 'utf8'));
  const _ans = JSON.parse(_rfs_I03(new URL('../assessment/answers.json', import.meta.url), 'utf8'));
  _assert_I03.equal(_tasks.version, _ans.version, 'I03: tasks/answers version mismatch');
  for (const _task of _tasks.tasks || []) {
    const _rec = _ans.answers?.[_task.id];
    _assert_I03.ok(_rec, 'I03: missing answer for ' + _task.id);
    _assert_I03.ok((_rec.working || _rec.explanation || '').trim().length > 0, 'I03: empty working for ' + _task.id);
    for (const _f of _task.fields || []) {
      if (_f.type === 'text') continue;
      const _exp = _rec.fields?.[_f.name];
      _assert_I03.ok(_exp, 'I03: missing field key ' + _task.id + '.' + _f.name);
      if (_f.type === 'choice') {
        const _opts = (_f.options || []).map((o) => String(typeof o === 'object' ? o.value : o));
        _assert_I03.ok(_opts.includes(String(_exp.value)), 'I03: invalid choice key ' + _task.id + '.' + _f.name);
      } else {
        _assert_I03.ok(Number.isFinite(_exp.value), 'I03: non-finite key ' + _task.id + '.' + _f.name);
        const _tol = _f.type === 'integer' ? 0 : Number(_exp.tolerance ?? 1e-6);
        for (const _m of _exp.misconceptions || []) {
          const _mv = Number(_m.value);
          if (Number.isFinite(_mv)) {
            _assert_I03.ok(Math.abs(_mv - Number(_exp.value)) > _tol + 1e-9, 'I03: misconception overlaps tolerance in ' + _task.id + '.' + _f.name);
          }
        }
      }
    }
  }
}

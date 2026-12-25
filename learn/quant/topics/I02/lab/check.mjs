// Confirms lesson and assessment figures.
import assert from 'node:assert/strict';
const near = (a, b, t = 0.006) => assert.ok(Math.abs(a - b) < t, `${a} != ${b}`);
near(380 / 19, 20); near(437 / 23, 19);
near(Math.log(110) - Math.log(100), 0.0953, 1e-3);
near(Math.exp(1.5), 4.48); near((Math.E + Math.E ** 2) / 2, 5.05, 0.01);
near(Math.exp(0.005), 1.005, 1e-3); near(Math.exp(0.125), 1.133, 1e-3); near(Math.exp(0.5), 1.649, 1e-3);
near(Math.exp(4), 54.6, 0.05); near(Math.exp(4.08), 59.15, 0.05);
near(1 - 2 / 10, 0.8); near(1 - 9 / 10, 0.1);

// Independent assessment/answers.json structural & misconception-isolation verification
import { readFileSync as _rfs_I02 } from 'node:fs';
import _assert_I02 from 'node:assert/strict';
{
  const _tasks = JSON.parse(_rfs_I02(new URL('../assessment/tasks.json', import.meta.url), 'utf8'));
  const _ans = JSON.parse(_rfs_I02(new URL('../assessment/answers.json', import.meta.url), 'utf8'));
  _assert_I02.equal(_tasks.version, _ans.version, 'I02: tasks/answers version mismatch');
  for (const _task of _tasks.tasks || []) {
    const _rec = _ans.answers?.[_task.id];
    _assert_I02.ok(_rec, 'I02: missing answer for ' + _task.id);
    _assert_I02.ok((_rec.working || _rec.explanation || '').trim().length > 0, 'I02: empty working for ' + _task.id);
    for (const _f of _task.fields || []) {
      if (_f.type === 'text') continue;
      const _exp = _rec.fields?.[_f.name];
      _assert_I02.ok(_exp, 'I02: missing field key ' + _task.id + '.' + _f.name);
      if (_f.type === 'choice') {
        const _opts = (_f.options || []).map((o) => String(typeof o === 'object' ? o.value : o));
        _assert_I02.ok(_opts.includes(String(_exp.value)), 'I02: invalid choice key ' + _task.id + '.' + _f.name);
      } else {
        _assert_I02.ok(Number.isFinite(_exp.value), 'I02: non-finite key ' + _task.id + '.' + _f.name);
        const _tol = _f.type === 'integer' ? 0 : Number(_exp.tolerance ?? 1e-6);
        for (const _m of _exp.misconceptions || []) {
          const _mv = Number(_m.value);
          if (Number.isFinite(_mv)) {
            _assert_I02.ok(Math.abs(_mv - Number(_exp.value)) > _tol + 1e-9, 'I02: misconception overlaps tolerance in ' + _task.id + '.' + _f.name);
          }
        }
      }
    }
  }
}

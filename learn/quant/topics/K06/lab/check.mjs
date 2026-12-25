// Confirms lesson and assessment figures.
import assert from 'node:assert/strict';
const near = (a, b, t = 0.06) => assert.ok(Math.abs(a - b) < t, `${a} != ${b}`);
near(4 - 3 + 0.5, 1.5); near(6 * 0.3, 1.8); near(100 * ((20 / 25) ** 0.1 - 1), -2.2); near(2 + 1.5 - 2.2, 1.3);
near(2.1 - 1.8, 0.3); near(1.4 - 1.8, -0.4);
near(100 * 72 / 112, 64.3); near(100 * 45 / 85, 52.9); near(5 - 3 + 0.4, 2.4); near(100 * 66 / 102, 64.7); near(3.5 - 2.4, 1.1);

// Independent assessment/answers.json structural & misconception-isolation verification
import { readFileSync as _rfs_K06 } from 'node:fs';
import _assert_K06 from 'node:assert/strict';
{
  const _tasks = JSON.parse(_rfs_K06(new URL('../assessment/tasks.json', import.meta.url), 'utf8'));
  const _ans = JSON.parse(_rfs_K06(new URL('../assessment/answers.json', import.meta.url), 'utf8'));
  _assert_K06.equal(_tasks.version, _ans.version, 'K06: tasks/answers version mismatch');
  for (const _task of _tasks.tasks || []) {
    const _rec = _ans.answers?.[_task.id];
    _assert_K06.ok(_rec, 'K06: missing answer for ' + _task.id);
    _assert_K06.ok((_rec.working || _rec.explanation || '').trim().length > 0, 'K06: empty working for ' + _task.id);
    for (const _f of _task.fields || []) {
      if (_f.type === 'text') continue;
      const _exp = _rec.fields?.[_f.name];
      _assert_K06.ok(_exp, 'K06: missing field key ' + _task.id + '.' + _f.name);
      if (_f.type === 'choice') {
        const _opts = (_f.options || []).map((o) => String(typeof o === 'object' ? o.value : o));
        _assert_K06.ok(_opts.includes(String(_exp.value)), 'K06: invalid choice key ' + _task.id + '.' + _f.name);
      } else {
        _assert_K06.ok(Number.isFinite(_exp.value), 'K06: non-finite key ' + _task.id + '.' + _f.name);
        const _tol = _f.type === 'integer' ? 0 : Number(_exp.tolerance ?? 1e-6);
        for (const _m of _exp.misconceptions || []) {
          const _mv = Number(_m.value);
          if (Number.isFinite(_mv)) {
            _assert_K06.ok(Math.abs(_mv - Number(_exp.value)) > _tol + 1e-9, 'K06: misconception overlaps tolerance in ' + _task.id + '.' + _f.name);
          }
        }
      }
    }
  }
}

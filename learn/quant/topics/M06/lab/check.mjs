// Confirms lesson and assessment figures.
import assert from 'node:assert/strict';
const near = (a, b, t = 0.006) => assert.ok(Math.abs(a - b) < t, `${a} != ${b}`);
const A = (m) => 0.2 - 0.3 * m + 1.0 * m * m, B = (m) => 0.2 - 0.3 * m;
near(A(-0.1), 0.24, 1e-9); near(A(0.1), 0.18, 1e-9); near(B(-0.1), 0.23, 1e-9); near(B(0.1), 0.17, 1e-9);
near(A(0.05), 0.1875, 1e-9); near(A(0.3), 0.2, 1e-9); near(B(0.3), 0.11, 1e-9); near(A(-0.3), 0.38, 1e-9); near(B(-0.3), 0.29, 1e-9);
near((20 * 4 + 22 * 0.25) / 4.25, 20.12); near((30 + 33 / 9) / (10 / 9), 30.3);

// Independent assessment/answers.json structural & misconception-isolation verification
import { readFileSync as _rfs_M06 } from 'node:fs';
import _assert_M06 from 'node:assert/strict';
{
  const _tasks = JSON.parse(_rfs_M06(new URL('../assessment/tasks.json', import.meta.url), 'utf8'));
  const _ans = JSON.parse(_rfs_M06(new URL('../assessment/answers.json', import.meta.url), 'utf8'));
  _assert_M06.equal(_tasks.version, _ans.version, 'M06: tasks/answers version mismatch');
  for (const _task of _tasks.tasks || []) {
    const _rec = _ans.answers?.[_task.id];
    _assert_M06.ok(_rec, 'M06: missing answer for ' + _task.id);
    _assert_M06.ok((_rec.working || _rec.explanation || '').trim().length > 0, 'M06: empty working for ' + _task.id);
    for (const _f of _task.fields || []) {
      if (_f.type === 'text') continue;
      const _exp = _rec.fields?.[_f.name];
      _assert_M06.ok(_exp, 'M06: missing field key ' + _task.id + '.' + _f.name);
      if (_f.type === 'choice') {
        const _opts = (_f.options || []).map((o) => String(typeof o === 'object' ? o.value : o));
        _assert_M06.ok(_opts.includes(String(_exp.value)), 'M06: invalid choice key ' + _task.id + '.' + _f.name);
      } else {
        _assert_M06.ok(Number.isFinite(_exp.value), 'M06: non-finite key ' + _task.id + '.' + _f.name);
        const _tol = _f.type === 'integer' ? 0 : Number(_exp.tolerance ?? 1e-6);
        for (const _m of _exp.misconceptions || []) {
          const _mv = Number(_m.value);
          if (Number.isFinite(_mv)) {
            _assert_M06.ok(Math.abs(_mv - Number(_exp.value)) > _tol + 1e-9, 'M06: misconception overlaps tolerance in ' + _task.id + '.' + _f.name);
          }
        }
      }
    }
  }
}

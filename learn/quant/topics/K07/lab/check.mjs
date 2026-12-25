// Confirms lesson and assessment figures.
import assert from 'node:assert/strict';
const near = (a, b, t = 0.006) => assert.ok(Math.abs(a - b) < t, `${a} != ${b}`);
near(0.5 - 0.15 - 0.15 - 0.25, -0.05);
near(100 * Math.exp(0.015), 101.51); near(102.5 - 101.51, 0.99); near(100 * Math.exp(0.02), 102.02); near(102.5 - 102.02, 0.48);
near(4 / 20, 0.2); near((6 - 2) / 10, 0.4);
near(100 * Math.exp((0.04 - 0.01) * 1), 103.05); near((5 - 1) / 12.5, 0.32);

// Independent assessment/answers.json structural & misconception-isolation verification
import { readFileSync as _rfs_K07 } from 'node:fs';
import _assert_K07 from 'node:assert/strict';
{
  const _tasks = JSON.parse(_rfs_K07(new URL('../assessment/tasks.json', import.meta.url), 'utf8'));
  const _ans = JSON.parse(_rfs_K07(new URL('../assessment/answers.json', import.meta.url), 'utf8'));
  _assert_K07.equal(_tasks.version, _ans.version, 'K07: tasks/answers version mismatch');
  for (const _task of _tasks.tasks || []) {
    const _rec = _ans.answers?.[_task.id];
    _assert_K07.ok(_rec, 'K07: missing answer for ' + _task.id);
    _assert_K07.ok((_rec.working || _rec.explanation || '').trim().length > 0, 'K07: empty working for ' + _task.id);
    for (const _f of _task.fields || []) {
      if (_f.type === 'text') continue;
      const _exp = _rec.fields?.[_f.name];
      _assert_K07.ok(_exp, 'K07: missing field key ' + _task.id + '.' + _f.name);
      if (_f.type === 'choice') {
        const _opts = (_f.options || []).map((o) => String(typeof o === 'object' ? o.value : o));
        _assert_K07.ok(_opts.includes(String(_exp.value)), 'K07: invalid choice key ' + _task.id + '.' + _f.name);
      } else {
        _assert_K07.ok(Number.isFinite(_exp.value), 'K07: non-finite key ' + _task.id + '.' + _f.name);
        const _tol = _f.type === 'integer' ? 0 : Number(_exp.tolerance ?? 1e-6);
        for (const _m of _exp.misconceptions || []) {
          const _mv = Number(_m.value);
          if (Number.isFinite(_mv)) {
            _assert_K07.ok(Math.abs(_mv - Number(_exp.value)) > _tol + 1e-9, 'K07: misconception overlaps tolerance in ' + _task.id + '.' + _f.name);
          }
        }
      }
    }
  }
}

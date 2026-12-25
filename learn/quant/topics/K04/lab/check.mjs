// Confirms lesson and assessment figures.
import assert from 'node:assert/strict';
const near = (a, b, t = 0.006) => assert.ok(Math.abs(a - b) < t, `${a} != ${b}`);
near((5 * 10 + 5 * -6) / 10, 2); near(16 / Math.sqrt(25), 3.2); near(20 / 10, 2);
near(8 - 0.5 * 6 - 0.4 * 4, 3.4); near(10 / Math.sqrt(5), 4.47); near(3.4 / 4.47, 0.76);
near(3.4 - 0.5 * 5, 0.9); near(10 - 1.2 * 5, 4); near(9 - 0.8 * 5 - 0.5 * 4, 3); near(12 / Math.sqrt(9), 4);

// Independent assessment/answers.json structural & misconception-isolation verification
import { readFileSync as _rfs_K04 } from 'node:fs';
import _assert_K04 from 'node:assert/strict';
{
  const _tasks = JSON.parse(_rfs_K04(new URL('../assessment/tasks.json', import.meta.url), 'utf8'));
  const _ans = JSON.parse(_rfs_K04(new URL('../assessment/answers.json', import.meta.url), 'utf8'));
  _assert_K04.equal(_tasks.version, _ans.version, 'K04: tasks/answers version mismatch');
  for (const _task of _tasks.tasks || []) {
    const _rec = _ans.answers?.[_task.id];
    _assert_K04.ok(_rec, 'K04: missing answer for ' + _task.id);
    _assert_K04.ok((_rec.working || _rec.explanation || '').trim().length > 0, 'K04: empty working for ' + _task.id);
    for (const _f of _task.fields || []) {
      if (_f.type === 'text') continue;
      const _exp = _rec.fields?.[_f.name];
      _assert_K04.ok(_exp, 'K04: missing field key ' + _task.id + '.' + _f.name);
      if (_f.type === 'choice') {
        const _opts = (_f.options || []).map((o) => String(typeof o === 'object' ? o.value : o));
        _assert_K04.ok(_opts.includes(String(_exp.value)), 'K04: invalid choice key ' + _task.id + '.' + _f.name);
      } else {
        _assert_K04.ok(Number.isFinite(_exp.value), 'K04: non-finite key ' + _task.id + '.' + _f.name);
        const _tol = _f.type === 'integer' ? 0 : Number(_exp.tolerance ?? 1e-6);
        for (const _m of _exp.misconceptions || []) {
          const _mv = Number(_m.value);
          if (Number.isFinite(_mv)) {
            _assert_K04.ok(Math.abs(_mv - Number(_exp.value)) > _tol + 1e-9, 'K04: misconception overlaps tolerance in ' + _task.id + '.' + _f.name);
          }
        }
      }
    }
  }
}

// Confirms lesson and assessment figures.
import assert from 'node:assert/strict';
const near = (a, b, t = 0.006) => assert.ok(Math.abs(a - b) < t, `${a} != ${b}`);
near(0.8 * -2, -1.6); near(0.2 * 2, 0.4); near(0.1 / 0.15, 2 / 3); near(1 / 0.02, 50);
near(0.009 / 0.019, 0.474); near(-(0.9 * Math.log2(0.9) + 0.1 * Math.log2(0.1)), 0.469);
near(Math.max(0, 3.2 + 1.8 - 0.5), 4.5); near(4 / 0.5, 8); near((1 + 0.5) / 2, 0.75);
near(0.8 * 0.02 / (0.8 * 0.02 + 0.2 * 0.08), 0.5); near(1 / 0.04, 25);

// Independent assessment/answers.json structural & misconception-isolation verification
import { readFileSync as _rfs_I09 } from 'node:fs';
import _assert_I09 from 'node:assert/strict';
{
  const _tasks = JSON.parse(_rfs_I09(new URL('../assessment/tasks.json', import.meta.url), 'utf8'));
  const _ans = JSON.parse(_rfs_I09(new URL('../assessment/answers.json', import.meta.url), 'utf8'));
  _assert_I09.equal(_tasks.version, _ans.version, 'I09: tasks/answers version mismatch');
  for (const _task of _tasks.tasks || []) {
    const _rec = _ans.answers?.[_task.id];
    _assert_I09.ok(_rec, 'I09: missing answer for ' + _task.id);
    _assert_I09.ok((_rec.working || _rec.explanation || '').trim().length > 0, 'I09: empty working for ' + _task.id);
    for (const _f of _task.fields || []) {
      if (_f.type === 'text') continue;
      const _exp = _rec.fields?.[_f.name];
      _assert_I09.ok(_exp, 'I09: missing field key ' + _task.id + '.' + _f.name);
      if (_f.type === 'choice') {
        const _opts = (_f.options || []).map((o) => String(typeof o === 'object' ? o.value : o));
        _assert_I09.ok(_opts.includes(String(_exp.value)), 'I09: invalid choice key ' + _task.id + '.' + _f.name);
      } else {
        _assert_I09.ok(Number.isFinite(_exp.value), 'I09: non-finite key ' + _task.id + '.' + _f.name);
        const _tol = _f.type === 'integer' ? 0 : Number(_exp.tolerance ?? 1e-6);
        for (const _m of _exp.misconceptions || []) {
          const _mv = Number(_m.value);
          if (Number.isFinite(_mv)) {
            _assert_I09.ok(Math.abs(_mv - Number(_exp.value)) > _tol + 1e-9, 'I09: misconception overlaps tolerance in ' + _task.id + '.' + _f.name);
          }
        }
      }
    }
  }
}

// Confirms lesson and assessment figures.
import assert from 'node:assert/strict';
const near = (a, b, t = 0.006) => assert.ok(Math.abs(a - b) < t, `${a} != ${b}`);
const y = [100, 102, 101, 105, 107];
near(y.reduce((a, b) => a + b) / 5, 103); near(107 + 2 * (107 - 100) / 4, 110.5);
near((2 + 1 + 4 + 2) / 4, 2.25); near(2.5 / 2.25, 1.11); near(1.625 / 2.25, 0.72);
near((0.4 + 0.1 + 0.15 + 0.05) / 4, 0.175); near((0.05 + 0.3 + 0.35 + 0.25) / 4, 0.2375);
const score = (l, u, x, a = 0.2) => u - l + (2 / a) * (Math.max(l - x, 0) + Math.max(x - u, 0));
near(score(104, 110, 106), 6); near(score(104, 110, 111), 16); near(score(20, 30, 17), 40);
near((3 + 1 + 5) / 3, 3); near(2 / ((4 + 2 + 3) / 3), 0.667, 1e-3);

// Independent assessment/answers.json structural & misconception-isolation verification
import { readFileSync as _rfs_I01 } from 'node:fs';
import _assert_I01 from 'node:assert/strict';
{
  const _tasks = JSON.parse(_rfs_I01(new URL('../assessment/tasks.json', import.meta.url), 'utf8'));
  const _ans = JSON.parse(_rfs_I01(new URL('../assessment/answers.json', import.meta.url), 'utf8'));
  _assert_I01.equal(_tasks.version, _ans.version, 'I01: tasks/answers version mismatch');
  for (const _task of _tasks.tasks || []) {
    const _rec = _ans.answers?.[_task.id];
    _assert_I01.ok(_rec, 'I01: missing answer for ' + _task.id);
    _assert_I01.ok((_rec.working || _rec.explanation || '').trim().length > 0, 'I01: empty working for ' + _task.id);
    for (const _f of _task.fields || []) {
      if (_f.type === 'text') continue;
      const _exp = _rec.fields?.[_f.name];
      _assert_I01.ok(_exp, 'I01: missing field key ' + _task.id + '.' + _f.name);
      if (_f.type === 'choice') {
        const _opts = (_f.options || []).map((o) => String(typeof o === 'object' ? o.value : o));
        _assert_I01.ok(_opts.includes(String(_exp.value)), 'I01: invalid choice key ' + _task.id + '.' + _f.name);
      } else {
        _assert_I01.ok(Number.isFinite(_exp.value), 'I01: non-finite key ' + _task.id + '.' + _f.name);
        const _tol = _f.type === 'integer' ? 0 : Number(_exp.tolerance ?? 1e-6);
        for (const _m of _exp.misconceptions || []) {
          const _mv = Number(_m.value);
          if (Number.isFinite(_mv)) {
            _assert_I01.ok(Math.abs(_mv - Number(_exp.value)) > _tol + 1e-9, 'I01: misconception overlaps tolerance in ' + _task.id + '.' + _f.name);
          }
        }
      }
    }
  }
}

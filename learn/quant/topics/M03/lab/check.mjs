// Confirms lesson, lab and assessment figures.
import assert from 'node:assert/strict';
const near = (a, b, t = 0.006) => assert.ok(Math.abs(a - b) < t, `${a} != ${b}`);
const delta = 2 / 3, cash = -60 / 1.05;
near(delta * 100 + cash, 9.52); near(delta * 120 + cash * 1.05, 20, 1e-9); near(delta * 90 + cash * 1.05, 0, 1e-9);
near((0.5 * 1.2) / 1.05, 0.5714, 1e-4); near((0.5714286 * 20) / 120 * 100, 9.52);
near(10 / 1.05, 9.52); near(5 / 1.05, 4.76); near((-1 / 3) * 100 + 40 / 1.05, 4.76);
near((10 - 6 * 1.05) / 5, 0.74); near(delta * 105 + cash * 1.05 - 5, 5, 1e-9);
const q = (1.02 - 0.9) / (1.1 - 0.9); near(q, 0.6); near((q * 4) / 1.02, 2.35);

// Independent assessment/answers.json structural & misconception-isolation verification
import { readFileSync as _rfs_M03 } from 'node:fs';
import _assert_M03 from 'node:assert/strict';
{
  const _tasks = JSON.parse(_rfs_M03(new URL('../assessment/tasks.json', import.meta.url), 'utf8'));
  const _ans = JSON.parse(_rfs_M03(new URL('../assessment/answers.json', import.meta.url), 'utf8'));
  _assert_M03.equal(_tasks.version, _ans.version, 'M03: tasks/answers version mismatch');
  for (const _task of _tasks.tasks || []) {
    const _rec = _ans.answers?.[_task.id];
    _assert_M03.ok(_rec, 'M03: missing answer for ' + _task.id);
    _assert_M03.ok((_rec.working || _rec.explanation || '').trim().length > 0, 'M03: empty working for ' + _task.id);
    for (const _f of _task.fields || []) {
      if (_f.type === 'text') continue;
      const _exp = _rec.fields?.[_f.name];
      _assert_M03.ok(_exp, 'M03: missing field key ' + _task.id + '.' + _f.name);
      if (_f.type === 'choice') {
        const _opts = (_f.options || []).map((o) => String(typeof o === 'object' ? o.value : o));
        _assert_M03.ok(_opts.includes(String(_exp.value)), 'M03: invalid choice key ' + _task.id + '.' + _f.name);
      } else {
        _assert_M03.ok(Number.isFinite(_exp.value), 'M03: non-finite key ' + _task.id + '.' + _f.name);
        const _tol = _f.type === 'integer' ? 0 : Number(_exp.tolerance ?? 1e-6);
        for (const _m of _exp.misconceptions || []) {
          const _mv = Number(_m.value);
          if (Number.isFinite(_mv)) {
            _assert_M03.ok(Math.abs(_mv - Number(_exp.value)) > _tol + 1e-9, 'M03: misconception overlaps tolerance in ' + _task.id + '.' + _f.name);
          }
        }
      }
    }
  }
}

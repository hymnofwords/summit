// Confirms lesson, lab and assessment figures.
import assert from 'node:assert/strict';
const near = (a, b, t = 6e-3) => assert.ok(Math.abs(a - b) < t, `${a} != ${b}`);
const f = (p) => (1 + p) / (1 - p);
near(f(-0.2), 0.667); near(f(0.2), 1.5); near(f(0.9), 19, 1e-9); near(Math.sqrt(f(0.1)), 1.106); near(Math.sqrt(f(0.5)), 1.732);
near(1 / Math.sqrt(250), 0.063, 5e-4);
const nw = 1 + 2 * ((2 / 3) * 0.3 + (1 / 3) * 0.1);
near(nw, 1.467); near(2.3 / Math.sqrt(nw), 1.9);
near(1 + 2 * (0.8 + 0.6 + 0.4 + 0.2), 5, 1e-9);
near(0.75 / Math.sqrt(60), 0.097, 5e-4);
const nw2 = 2 + 2 * ((3 / 4) * 0.6 + (2 / 4) * 0.2 + (1 / 4) * 0);
near(nw2, 3.1, 1e-9); near(Math.sqrt(nw2 / 400), 0.088, 5e-4);

// Independent assessment/answers.json structural & misconception-isolation verification
import { readFileSync as _rfs_F05 } from 'node:fs';
import _assert_F05 from 'node:assert/strict';
{
  const _tasks = JSON.parse(_rfs_F05(new URL('../assessment/tasks.json', import.meta.url), 'utf8'));
  const _ans = JSON.parse(_rfs_F05(new URL('../assessment/answers.json', import.meta.url), 'utf8'));
  _assert_F05.equal(_tasks.version, _ans.version, 'F05: tasks/answers version mismatch');
  for (const _task of _tasks.tasks || []) {
    const _rec = _ans.answers?.[_task.id];
    _assert_F05.ok(_rec, 'F05: missing answer for ' + _task.id);
    _assert_F05.ok((_rec.working || _rec.explanation || '').trim().length > 0, 'F05: empty working for ' + _task.id);
    for (const _f of _task.fields || []) {
      if (_f.type === 'text') continue;
      const _exp = _rec.fields?.[_f.name];
      _assert_F05.ok(_exp, 'F05: missing field key ' + _task.id + '.' + _f.name);
      if (_f.type === 'choice') {
        const _opts = (_f.options || []).map((o) => String(typeof o === 'object' ? o.value : o));
        _assert_F05.ok(_opts.includes(String(_exp.value)), 'F05: invalid choice key ' + _task.id + '.' + _f.name);
      } else {
        _assert_F05.ok(Number.isFinite(_exp.value), 'F05: non-finite key ' + _task.id + '.' + _f.name);
        const _tol = _f.type === 'integer' ? 0 : Number(_exp.tolerance ?? 1e-6);
        for (const _m of _exp.misconceptions || []) {
          const _mv = Number(_m.value);
          if (Number.isFinite(_mv)) {
            _assert_F05.ok(Math.abs(_mv - Number(_exp.value)) > _tol + 1e-9, 'F05: misconception overlaps tolerance in ' + _task.id + '.' + _f.name);
          }
        }
      }
    }
  }
}

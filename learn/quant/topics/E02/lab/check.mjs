// Confirms lesson, lab and assessment figures.
import assert from 'node:assert/strict';
const near = (a, b, t = 6e-4) => assert.ok(Math.abs(a - b) < t, `${a} != ${b}`);
const post = (p, a, b) => (p * a) / (p * a + (1 - p) * b);
near(post(0.2, 0.9, 0.5), 180 / 580); near(post(0.2, 0.1, 0.5), 20 / 420);
near(post(0.01, 0.9, 0.5), 0.018); near(post(0.5, 0.9, 0.5), 0.643);
near(post(post(0.2, 0.9, 0.5), 0.9, 0.5), 0.448);
near(post(0.1, 0.8, 0.2), 0.308); near(0.99 * 0.6 * 0.45, 0.267);
near(0.8 * 0.05 + 0.2 * 0.5, 0.14); near(0.8 * 0.05 ** 2 + 0.2 * 0.5 ** 2, 0.052);
near(post(0.1, 0.8, 0.5), 0.151); near(post(post(0.1, 0.8, 0.5), 0.8, 0.5), 0.221);
// four doors, host knowingly opens one empty door: each other closed door holds 3/8
near((3 / 4) / 2, 0.375);

// Independent assessment/answers.json structural & misconception-isolation verification
import { readFileSync as _rfs_E02 } from 'node:fs';
import _assert_E02 from 'node:assert/strict';
{
  const _tasks = JSON.parse(_rfs_E02(new URL('../assessment/tasks.json', import.meta.url), 'utf8'));
  const _ans = JSON.parse(_rfs_E02(new URL('../assessment/answers.json', import.meta.url), 'utf8'));
  _assert_E02.equal(_tasks.version, _ans.version, 'E02: tasks/answers version mismatch');
  for (const _task of _tasks.tasks || []) {
    const _rec = _ans.answers?.[_task.id];
    _assert_E02.ok(_rec, 'E02: missing answer for ' + _task.id);
    _assert_E02.ok((_rec.working || _rec.explanation || '').trim().length > 0, 'E02: empty working for ' + _task.id);
    for (const _f of _task.fields || []) {
      if (_f.type === 'text') continue;
      const _exp = _rec.fields?.[_f.name];
      _assert_E02.ok(_exp, 'E02: missing field key ' + _task.id + '.' + _f.name);
      if (_f.type === 'choice') {
        const _opts = (_f.options || []).map((o) => String(typeof o === 'object' ? o.value : o));
        _assert_E02.ok(_opts.includes(String(_exp.value)), 'E02: invalid choice key ' + _task.id + '.' + _f.name);
      } else {
        _assert_E02.ok(Number.isFinite(_exp.value), 'E02: non-finite key ' + _task.id + '.' + _f.name);
        const _tol = _f.type === 'integer' ? 0 : Number(_exp.tolerance ?? 1e-6);
        for (const _m of _exp.misconceptions || []) {
          const _mv = Number(_m.value);
          if (Number.isFinite(_mv)) {
            _assert_E02.ok(Math.abs(_mv - Number(_exp.value)) > _tol + 1e-9, 'E02: misconception overlaps tolerance in ' + _task.id + '.' + _f.name);
          }
        }
      }
    }
  }
}

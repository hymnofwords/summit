// Confirms lesson, lab and assessment figures.
import assert from 'node:assert/strict';
const near = (a, b, t = 6e-3) => assert.ok(Math.abs(a - b) < t, `${a} != ${b}`);
near((1 / 0.005) ** 2, 40000, 1e-6); near(0.99 ** 100, 0.366);
const neff = (n, r) => n / (1 + (n - 1) * r);
near(neff(1000, 0.2), 4.98); near(neff(1e6, 0.2), 5, 1e-3); near(neff(500, 0.1), 9.82);
near(1900 * 0.1 / 1.9, 100, 1e-9);
near(Math.sqrt(0.2 + 0.8 / 1000), 0.448, 1e-3); near(1 / Math.sqrt(1000), 0.0316, 1e-4);
near((3 / 0.02) ** 2, 22500, 1e-6); near(neff(250, 0.05), 18.59);

// Independent assessment/answers.json structural & misconception-isolation verification
import { readFileSync as _rfs_E06 } from 'node:fs';
import _assert_E06 from 'node:assert/strict';
{
  const _tasks = JSON.parse(_rfs_E06(new URL('../assessment/tasks.json', import.meta.url), 'utf8'));
  const _ans = JSON.parse(_rfs_E06(new URL('../assessment/answers.json', import.meta.url), 'utf8'));
  _assert_E06.equal(_tasks.version, _ans.version, 'E06: tasks/answers version mismatch');
  for (const _task of _tasks.tasks || []) {
    const _rec = _ans.answers?.[_task.id];
    _assert_E06.ok(_rec, 'E06: missing answer for ' + _task.id);
    _assert_E06.ok((_rec.working || _rec.explanation || '').trim().length > 0, 'E06: empty working for ' + _task.id);
    for (const _f of _task.fields || []) {
      if (_f.type === 'text') continue;
      const _exp = _rec.fields?.[_f.name];
      _assert_E06.ok(_exp, 'E06: missing field key ' + _task.id + '.' + _f.name);
      if (_f.type === 'choice') {
        const _opts = (_f.options || []).map((o) => String(typeof o === 'object' ? o.value : o));
        _assert_E06.ok(_opts.includes(String(_exp.value)), 'E06: invalid choice key ' + _task.id + '.' + _f.name);
      } else {
        _assert_E06.ok(Number.isFinite(_exp.value), 'E06: non-finite key ' + _task.id + '.' + _f.name);
        const _tol = _f.type === 'integer' ? 0 : Number(_exp.tolerance ?? 1e-6);
        for (const _m of _exp.misconceptions || []) {
          const _mv = Number(_m.value);
          if (Number.isFinite(_mv)) {
            _assert_E06.ok(Math.abs(_mv - Number(_exp.value)) > _tol + 1e-9, 'E06: misconception overlaps tolerance in ' + _task.id + '.' + _f.name);
          }
        }
      }
    }
  }
}

// Confirms lesson, lab and assessment figures.
import assert from 'node:assert/strict';
const near = (a, b, t = 6e-4) => assert.ok(Math.abs(a - b) < t, `${a} != ${b}`);
const L = (p) => p ** 7 * (1 - p) ** 3;
near(L(0.3), 0.000075, 1e-6); near(L(0.5), 0.00098, 1e-5); near(L(0.7), 0.0022, 1e-4); near(L(0.9), 0.00048, 1e-5);
const a = 9, b = 5, n = 14;
near(a / n, 0.643); near(Math.sqrt((a * b) / (n * n * (n + 1))), 0.124);
const f = (p) => p ** 8 * (1 - p) ** 4;
near(f(0.6) / f(0.5), 1.76, 5e-3); near(f(0.5) / f(0.6), 0.57, 5e-3);
near(10000 * (1 - 0.9801) / 1.9801, 100.5, 1); near((10000 * 0.1) / 1.9, 526.3, 0.1);
near((10 * a * b * (n + 10)) / (n * n * (n + 1)), 3.67, 5e-2); near(10 * (a / n) * (b / n), 2.30, 5e-3);
const g = (p) => p ** 3 * (1 - p) ** 9;
near(g(0.2) / g(0.3), 0.986, 5e-3); near(4 / 14, 0.2857);

// Independent assessment/answers.json structural & misconception-isolation verification
import { readFileSync as _rfs_E09 } from 'node:fs';
import _assert_E09 from 'node:assert/strict';
{
  const _tasks = JSON.parse(_rfs_E09(new URL('../assessment/tasks.json', import.meta.url), 'utf8'));
  const _ans = JSON.parse(_rfs_E09(new URL('../assessment/answers.json', import.meta.url), 'utf8'));
  _assert_E09.equal(_tasks.version, _ans.version, 'E09: tasks/answers version mismatch');
  for (const _task of _tasks.tasks || []) {
    const _rec = _ans.answers?.[_task.id];
    _assert_E09.ok(_rec, 'E09: missing answer for ' + _task.id);
    _assert_E09.ok((_rec.working || _rec.explanation || '').trim().length > 0, 'E09: empty working for ' + _task.id);
    for (const _f of _task.fields || []) {
      if (_f.type === 'text') continue;
      const _exp = _rec.fields?.[_f.name];
      _assert_E09.ok(_exp, 'E09: missing field key ' + _task.id + '.' + _f.name);
      if (_f.type === 'choice') {
        const _opts = (_f.options || []).map((o) => String(typeof o === 'object' ? o.value : o));
        _assert_E09.ok(_opts.includes(String(_exp.value)), 'E09: invalid choice key ' + _task.id + '.' + _f.name);
      } else {
        _assert_E09.ok(Number.isFinite(_exp.value), 'E09: non-finite key ' + _task.id + '.' + _f.name);
        const _tol = _f.type === 'integer' ? 0 : Number(_exp.tolerance ?? 1e-6);
        for (const _m of _exp.misconceptions || []) {
          const _mv = Number(_m.value);
          if (Number.isFinite(_mv)) {
            _assert_E09.ok(Math.abs(_mv - Number(_exp.value)) > _tol + 1e-9, 'E09: misconception overlaps tolerance in ' + _task.id + '.' + _f.name);
          }
        }
      }
    }
  }
}

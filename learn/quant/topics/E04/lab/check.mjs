// Confirms lesson, lab and assessment figures.
import assert from 'node:assert/strict';
const near = (a, b, t = 6e-4) => assert.ok(Math.abs(a - b) < t, `${a} != ${b}`);
near(Math.log(2) / 0.5, 1.386); near(Math.exp(-2), 0.135); near(Math.exp(-3), 0.05);
near(Math.exp(0.125), 1.133); near(Math.sqrt(0.5), 0.707); near(Math.sqrt(12), 3.464);
// Student t with 3 degrees of freedom: closed-form CDF. Variance 3, so 3 sd = 3*sqrt(3).
const t3 = (t) => { const u = t / Math.sqrt(3); return 0.5 + (u / (1 + u * u) + Math.atan(u)) / Math.PI; };
near(2 * (1 - t3(3 * Math.sqrt(3))), 0.0139, 1e-4);
near(Math.exp(-2), 0.135); near(5 * Math.log(2), 3.466); near(Math.exp(0.1), 1.105); near(Math.exp(0.12), 1.127);
near((2.25 - 2.2) / 0.25, 0.2);

// Independent assessment/answers.json structural & misconception-isolation verification
import { readFileSync as _rfs_E04 } from 'node:fs';
import _assert_E04 from 'node:assert/strict';
{
  const _tasks = JSON.parse(_rfs_E04(new URL('../assessment/tasks.json', import.meta.url), 'utf8'));
  const _ans = JSON.parse(_rfs_E04(new URL('../assessment/answers.json', import.meta.url), 'utf8'));
  _assert_E04.equal(_tasks.version, _ans.version, 'E04: tasks/answers version mismatch');
  for (const _task of _tasks.tasks || []) {
    const _rec = _ans.answers?.[_task.id];
    _assert_E04.ok(_rec, 'E04: missing answer for ' + _task.id);
    _assert_E04.ok((_rec.working || _rec.explanation || '').trim().length > 0, 'E04: empty working for ' + _task.id);
    for (const _f of _task.fields || []) {
      if (_f.type === 'text') continue;
      const _exp = _rec.fields?.[_f.name];
      _assert_E04.ok(_exp, 'E04: missing field key ' + _task.id + '.' + _f.name);
      if (_f.type === 'choice') {
        const _opts = (_f.options || []).map((o) => String(typeof o === 'object' ? o.value : o));
        _assert_E04.ok(_opts.includes(String(_exp.value)), 'E04: invalid choice key ' + _task.id + '.' + _f.name);
      } else {
        _assert_E04.ok(Number.isFinite(_exp.value), 'E04: non-finite key ' + _task.id + '.' + _f.name);
        const _tol = _f.type === 'integer' ? 0 : Number(_exp.tolerance ?? 1e-6);
        for (const _m of _exp.misconceptions || []) {
          const _mv = Number(_m.value);
          if (Number.isFinite(_mv)) {
            _assert_E04.ok(Math.abs(_mv - Number(_exp.value)) > _tol + 1e-9, 'E04: misconception overlaps tolerance in ' + _task.id + '.' + _f.name);
          }
        }
      }
    }
  }
}

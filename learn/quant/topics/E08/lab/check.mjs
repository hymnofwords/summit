// Confirms lesson, lab and assessment figures.
import assert from 'node:assert/strict';
const near = (a, b, t = 6e-4) => assert.ok(Math.abs(a - b) < t, `${a} != ${b}`);
near(Math.log(2) / 2, 0.347); near(Math.exp(-4), 0.018); near(Math.exp(-1), 0.368);
near(Math.sqrt((0.2 * 0.8) / 10000), 0.004);
const E = Math.E;
const v = (E * E - 1) / 2 - (E - 1) ** 2;          // Var(e^U)
near(v, 0.242);
const covAnti = E - (E - 1) ** 2;                  // Cov(e^U, e^(1-U))
const pair = (v + covAnti) / 2;
near(pair, 0.0039, 1e-4); near(v / 2 / pair, 31, 0.5);
const covU = 1 - (E - 1) / 2;                      // Cov(e^U, U)
near(covU * 12, 1.69, 5e-3); near(v - covU * covU * 12, 0.0039, 1e-4); near(v / (v - covU ** 2 * 12), 61.4, 1);
near(5 * (0.5 * 1 + 0.5 * 4), 12.5, 1e-9);
near(Math.sqrt(0.25 / 400), 0.025);

// Independent assessment/answers.json structural & misconception-isolation verification
import { readFileSync as _rfs_E08 } from 'node:fs';
import _assert_E08 from 'node:assert/strict';
{
  const _tasks = JSON.parse(_rfs_E08(new URL('../assessment/tasks.json', import.meta.url), 'utf8'));
  const _ans = JSON.parse(_rfs_E08(new URL('../assessment/answers.json', import.meta.url), 'utf8'));
  _assert_E08.equal(_tasks.version, _ans.version, 'E08: tasks/answers version mismatch');
  for (const _task of _tasks.tasks || []) {
    const _rec = _ans.answers?.[_task.id];
    _assert_E08.ok(_rec, 'E08: missing answer for ' + _task.id);
    _assert_E08.ok((_rec.working || _rec.explanation || '').trim().length > 0, 'E08: empty working for ' + _task.id);
    for (const _f of _task.fields || []) {
      if (_f.type === 'text') continue;
      const _exp = _rec.fields?.[_f.name];
      _assert_E08.ok(_exp, 'E08: missing field key ' + _task.id + '.' + _f.name);
      if (_f.type === 'choice') {
        const _opts = (_f.options || []).map((o) => String(typeof o === 'object' ? o.value : o));
        _assert_E08.ok(_opts.includes(String(_exp.value)), 'E08: invalid choice key ' + _task.id + '.' + _f.name);
      } else {
        _assert_E08.ok(Number.isFinite(_exp.value), 'E08: non-finite key ' + _task.id + '.' + _f.name);
        const _tol = _f.type === 'integer' ? 0 : Number(_exp.tolerance ?? 1e-6);
        for (const _m of _exp.misconceptions || []) {
          const _mv = Number(_m.value);
          if (Number.isFinite(_mv)) {
            _assert_E08.ok(Math.abs(_mv - Number(_exp.value)) > _tol + 1e-9, 'E08: misconception overlaps tolerance in ' + _task.id + '.' + _f.name);
          }
        }
      }
    }
  }
}

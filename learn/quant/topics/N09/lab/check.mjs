// Confirms lesson and assessment figures.
import assert from 'node:assert/strict';
const near = (a, b, t = 0.001) => assert.ok(Math.abs(a - b) < t, `${a} != ${b}`);
let cash = -8 + 0.55 * 100; near(cash, 47);
cash += 0.15 * 104; near(cash, 62.6);
near(cash - 0.7 * 100, -7.4); near(cash - 0.7 * 104 + 4, -6.2);
near(20 / Math.sqrt(252), 1.26, 0.002);
const pnl = (m) => 0.5 * 0.02 * 10000 * (m * m - 0.04 / 252);
near(pnl(0), -0.016); near(pnl(0.02), 0.024); near(pnl(0.04), 0.144); near(40 * 0.05, 2);
near(0.5 * 0.03 * 2500 * (0.03 ** 2 - 0.3 ** 2 / 252), 0.0204, 1e-4);

// Independent assessment/answers.json structural & misconception-isolation verification
import { readFileSync as _rfs_N09 } from 'node:fs';
import _assert_N09 from 'node:assert/strict';
{
  const _tasks = JSON.parse(_rfs_N09(new URL('../assessment/tasks.json', import.meta.url), 'utf8'));
  const _ans = JSON.parse(_rfs_N09(new URL('../assessment/answers.json', import.meta.url), 'utf8'));
  _assert_N09.equal(_tasks.version, _ans.version, 'N09: tasks/answers version mismatch');
  for (const _task of _tasks.tasks || []) {
    const _rec = _ans.answers?.[_task.id];
    _assert_N09.ok(_rec, 'N09: missing answer for ' + _task.id);
    _assert_N09.ok((_rec.working || _rec.explanation || '').trim().length > 0, 'N09: empty working for ' + _task.id);
    for (const _f of _task.fields || []) {
      if (_f.type === 'text') continue;
      const _exp = _rec.fields?.[_f.name];
      _assert_N09.ok(_exp, 'N09: missing field key ' + _task.id + '.' + _f.name);
      if (_f.type === 'choice') {
        const _opts = (_f.options || []).map((o) => String(typeof o === 'object' ? o.value : o));
        _assert_N09.ok(_opts.includes(String(_exp.value)), 'N09: invalid choice key ' + _task.id + '.' + _f.name);
      } else {
        _assert_N09.ok(Number.isFinite(_exp.value), 'N09: non-finite key ' + _task.id + '.' + _f.name);
        const _tol = _f.type === 'integer' ? 0 : Number(_exp.tolerance ?? 1e-6);
        for (const _m of _exp.misconceptions || []) {
          const _mv = Number(_m.value);
          if (Number.isFinite(_mv)) {
            _assert_N09.ok(Math.abs(_mv - Number(_exp.value)) > _tol + 1e-9, 'N09: misconception overlaps tolerance in ' + _task.id + '.' + _f.name);
          }
        }
      }
    }
  }
}

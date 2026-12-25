// Independent check of the lab numbers, in whole cents and quarter-point ticks.
import assert from 'node:assert/strict';
const TICK_VALUE_CENTS = 1250; // 0.25 point x 50 cash = 12.50
const result = (contracts, ticks, feeCentsEach = 0) =>
  contracts * ticks * TICK_VALUE_CENTS - Math.abs(contracts) * feeCentsEach;
assert.equal(result(-3, 1), -3750);
assert.equal(result(3, 1), 3750);
assert.equal(result(-3, -1), 3750);
assert.equal(result(3, -1), -3750);
assert.equal(result(-3, 1, 125), -4125);

// Independent assessment/answers.json structural & misconception-isolation verification
import { readFileSync as _rfs_A02 } from 'node:fs';
import _assert_A02 from 'node:assert/strict';
{
  const _tasks = JSON.parse(_rfs_A02(new URL('../assessment/tasks.json', import.meta.url), 'utf8'));
  const _ans = JSON.parse(_rfs_A02(new URL('../assessment/answers.json', import.meta.url), 'utf8'));
  _assert_A02.equal(_tasks.version, _ans.version, 'A02: tasks/answers version mismatch');
  for (const _task of _tasks.tasks || []) {
    const _rec = _ans.answers?.[_task.id];
    _assert_A02.ok(_rec, 'A02: missing answer for ' + _task.id);
    _assert_A02.ok((_rec.working || _rec.explanation || '').trim().length > 0, 'A02: empty working for ' + _task.id);
    for (const _f of _task.fields || []) {
      if (_f.type === 'text') continue;
      const _exp = _rec.fields?.[_f.name];
      _assert_A02.ok(_exp, 'A02: missing field key ' + _task.id + '.' + _f.name);
      if (_f.type === 'choice') {
        const _opts = (_f.options || []).map((o) => String(typeof o === 'object' ? o.value : o));
        _assert_A02.ok(_opts.includes(String(_exp.value)), 'A02: invalid choice key ' + _task.id + '.' + _f.name);
      } else {
        _assert_A02.ok(Number.isFinite(_exp.value), 'A02: non-finite key ' + _task.id + '.' + _f.name);
        const _tol = _f.type === 'integer' ? 0 : Number(_exp.tolerance ?? 1e-6);
        for (const _m of _exp.misconceptions || []) {
          const _mv = Number(_m.value);
          if (Number.isFinite(_mv)) {
            _assert_A02.ok(Math.abs(_mv - Number(_exp.value)) > _tol + 1e-9, 'A02: misconception overlaps tolerance in ' + _task.id + '.' + _f.name);
          }
        }
      }
    }
  }
}

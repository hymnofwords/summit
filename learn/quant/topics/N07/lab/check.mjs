// Confirms lesson and assessment figures.
import assert from 'node:assert/strict';
const near = (a, b, t = 0.002) => assert.ok(Math.abs(a - b) < t, `${a} != ${b}`);
near(Math.sqrt(252 * 0.0001), 0.159);
const pk = Math.log(103 / 99) ** 2 / (4 * Math.log(2)); near(pk, 0.000566, 1e-6); near(Math.sqrt(252 * pk), 0.378);
near(20 * 0.0001 + 0.0036, 0.0056, 1e-9); near(Math.sqrt(0.0056 * 252 / 21), 0.259);
near(1 / Math.sqrt(42), 0.154); near(1 / Math.sqrt(504), 0.045);
near(Math.sqrt(0.05), 0.224);
near(0.0001 + 0.9 * 0.0003, 0.00037, 1e-8); near(0.0001 + 0.9 ** 9 * 0.0003, 0.000216, 1e-6);
near(0.015 * Math.sqrt(252), 0.238);
near(Math.sqrt((0.04 + 0.16) / 2), 0.316); near(Math.sqrt(252 * 0.0004), 0.317);

// Independent assessment/answers.json structural & misconception-isolation verification
import { readFileSync as _rfs_N07 } from 'node:fs';
import _assert_N07 from 'node:assert/strict';
{
  const _tasks = JSON.parse(_rfs_N07(new URL('../assessment/tasks.json', import.meta.url), 'utf8'));
  const _ans = JSON.parse(_rfs_N07(new URL('../assessment/answers.json', import.meta.url), 'utf8'));
  _assert_N07.equal(_tasks.version, _ans.version, 'N07: tasks/answers version mismatch');
  for (const _task of _tasks.tasks || []) {
    const _rec = _ans.answers?.[_task.id];
    _assert_N07.ok(_rec, 'N07: missing answer for ' + _task.id);
    _assert_N07.ok((_rec.working || _rec.explanation || '').trim().length > 0, 'N07: empty working for ' + _task.id);
    for (const _f of _task.fields || []) {
      if (_f.type === 'text') continue;
      const _exp = _rec.fields?.[_f.name];
      _assert_N07.ok(_exp, 'N07: missing field key ' + _task.id + '.' + _f.name);
      if (_f.type === 'choice') {
        const _opts = (_f.options || []).map((o) => String(typeof o === 'object' ? o.value : o));
        _assert_N07.ok(_opts.includes(String(_exp.value)), 'N07: invalid choice key ' + _task.id + '.' + _f.name);
      } else {
        _assert_N07.ok(Number.isFinite(_exp.value), 'N07: non-finite key ' + _task.id + '.' + _f.name);
        const _tol = _f.type === 'integer' ? 0 : Number(_exp.tolerance ?? 1e-6);
        for (const _m of _exp.misconceptions || []) {
          const _mv = Number(_m.value);
          if (Number.isFinite(_mv)) {
            _assert_N07.ok(Math.abs(_mv - Number(_exp.value)) > _tol + 1e-9, 'N07: misconception overlaps tolerance in ' + _task.id + '.' + _f.name);
          }
        }
      }
    }
  }
}

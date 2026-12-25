// Confirms lesson and assessment figures.
import assert from 'node:assert/strict';
const verdict = (n, net, hi, lo) => (n < 100 || net <= 0.0005 || hi <= lo ? 'rejected' : 'survives');
assert.equal(verdict(240, 0.0009, 0.0004, 0.0015), 'rejected');
assert.equal(verdict(150, 0.0008, 0.002, 0.001), 'survives');
assert.ok(Math.abs(1 - 0.95 ** 20 - 0.6415) < 1e-3);
assert.ok(Math.abs(1 - 0.95 ** 10 - 0.4013) < 1e-3);
assert.equal((3 - 1) / 2, 1);
assert.ok(Math.abs((0.18 - 0.10) - 0.08) < 1e-12);

// Independent assessment/answers.json structural & misconception-isolation verification
import { readFileSync as _rfs_A08 } from 'node:fs';
import _assert_A08 from 'node:assert/strict';
{
  const _tasks = JSON.parse(_rfs_A08(new URL('../assessment/tasks.json', import.meta.url), 'utf8'));
  const _ans = JSON.parse(_rfs_A08(new URL('../assessment/answers.json', import.meta.url), 'utf8'));
  _assert_A08.equal(_tasks.version, _ans.version, 'A08: tasks/answers version mismatch');
  for (const _task of _tasks.tasks || []) {
    const _rec = _ans.answers?.[_task.id];
    _assert_A08.ok(_rec, 'A08: missing answer for ' + _task.id);
    _assert_A08.ok((_rec.working || _rec.explanation || '').trim().length > 0, 'A08: empty working for ' + _task.id);
    for (const _f of _task.fields || []) {
      if (_f.type === 'text') continue;
      const _exp = _rec.fields?.[_f.name];
      _assert_A08.ok(_exp, 'A08: missing field key ' + _task.id + '.' + _f.name);
      if (_f.type === 'choice') {
        const _opts = (_f.options || []).map((o) => String(typeof o === 'object' ? o.value : o));
        _assert_A08.ok(_opts.includes(String(_exp.value)), 'A08: invalid choice key ' + _task.id + '.' + _f.name);
      } else {
        _assert_A08.ok(Number.isFinite(_exp.value), 'A08: non-finite key ' + _task.id + '.' + _f.name);
        const _tol = _f.type === 'integer' ? 0 : Number(_exp.tolerance ?? 1e-6);
        for (const _m of _exp.misconceptions || []) {
          const _mv = Number(_m.value);
          if (Number.isFinite(_mv)) {
            _assert_A08.ok(Math.abs(_mv - Number(_exp.value)) > _tol + 1e-9, 'A08: misconception overlaps tolerance in ' + _task.id + '.' + _f.name);
          }
        }
      }
    }
  }
}

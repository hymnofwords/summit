import assert from 'node:assert/strict';
// all amounts in cents
const shares = 200;
assert.equal(shares * 5000 + 600, 1000600);
assert.equal(shares * 5000 - 600, 999400);
assert.equal((shares * 5000 + 600) - (shares * 5000 - 600), 1200);
assert.equal(shares * 5010, 1002000);
assert.equal(shares * (5010 - 4990), 4000);

// Independent assessment/answers.json structural & misconception-isolation verification
import { readFileSync as _rfs_C01 } from 'node:fs';
import _assert_C01 from 'node:assert/strict';
{
  const _tasks = JSON.parse(_rfs_C01(new URL('../assessment/tasks.json', import.meta.url), 'utf8'));
  const _ans = JSON.parse(_rfs_C01(new URL('../assessment/answers.json', import.meta.url), 'utf8'));
  _assert_C01.equal(_tasks.version, _ans.version, 'C01: tasks/answers version mismatch');
  for (const _task of _tasks.tasks || []) {
    const _rec = _ans.answers?.[_task.id];
    _assert_C01.ok(_rec, 'C01: missing answer for ' + _task.id);
    _assert_C01.ok((_rec.working || _rec.explanation || '').trim().length > 0, 'C01: empty working for ' + _task.id);
    for (const _f of _task.fields || []) {
      if (_f.type === 'text') continue;
      const _exp = _rec.fields?.[_f.name];
      _assert_C01.ok(_exp, 'C01: missing field key ' + _task.id + '.' + _f.name);
      if (_f.type === 'choice') {
        const _opts = (_f.options || []).map((o) => String(typeof o === 'object' ? o.value : o));
        _assert_C01.ok(_opts.includes(String(_exp.value)), 'C01: invalid choice key ' + _task.id + '.' + _f.name);
      } else {
        _assert_C01.ok(Number.isFinite(_exp.value), 'C01: non-finite key ' + _task.id + '.' + _f.name);
        const _tol = _f.type === 'integer' ? 0 : Number(_exp.tolerance ?? 1e-6);
        for (const _m of _exp.misconceptions || []) {
          const _mv = Number(_m.value);
          if (Number.isFinite(_mv)) {
            _assert_C01.ok(Math.abs(_mv - Number(_exp.value)) > _tol + 1e-9, 'C01: misconception overlaps tolerance in ' + _task.id + '.' + _f.name);
          }
        }
      }
    }
  }
}

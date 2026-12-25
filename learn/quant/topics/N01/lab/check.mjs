import assert from 'node:assert/strict';
const call = (s) => Math.max(s - 5000, 0), put = (s) => Math.max(5000 - s, 0); // cents per unit
const t = [4000, 5000, 6000].map((s) => [call(s) - 240, put(s) - 190].map((v) => v * 100 / 100));
assert.deepEqual(t, [[-240, 810], [-240, -190], [760, -190]]);
assert.equal(call(5700) * 100 / 100, 700);
assert.equal(700 - 240, 460);
assert.equal((5000 - 190) * 100 / 100, 4810);

// Independent assessment/answers.json structural & misconception-isolation verification
import { readFileSync as _rfs_N01 } from 'node:fs';
import _assert_N01 from 'node:assert/strict';
{
  const _tasks = JSON.parse(_rfs_N01(new URL('../assessment/tasks.json', import.meta.url), 'utf8'));
  const _ans = JSON.parse(_rfs_N01(new URL('../assessment/answers.json', import.meta.url), 'utf8'));
  _assert_N01.equal(_tasks.version, _ans.version, 'N01: tasks/answers version mismatch');
  for (const _task of _tasks.tasks || []) {
    const _rec = _ans.answers?.[_task.id];
    _assert_N01.ok(_rec, 'N01: missing answer for ' + _task.id);
    _assert_N01.ok((_rec.working || _rec.explanation || '').trim().length > 0, 'N01: empty working for ' + _task.id);
    for (const _f of _task.fields || []) {
      if (_f.type === 'text') continue;
      const _exp = _rec.fields?.[_f.name];
      _assert_N01.ok(_exp, 'N01: missing field key ' + _task.id + '.' + _f.name);
      if (_f.type === 'choice') {
        const _opts = (_f.options || []).map((o) => String(typeof o === 'object' ? o.value : o));
        _assert_N01.ok(_opts.includes(String(_exp.value)), 'N01: invalid choice key ' + _task.id + '.' + _f.name);
      } else {
        _assert_N01.ok(Number.isFinite(_exp.value), 'N01: non-finite key ' + _task.id + '.' + _f.name);
        const _tol = _f.type === 'integer' ? 0 : Number(_exp.tolerance ?? 1e-6);
        for (const _m of _exp.misconceptions || []) {
          const _mv = Number(_m.value);
          if (Number.isFinite(_mv)) {
            _assert_N01.ok(Math.abs(_mv - Number(_exp.value)) > _tol + 1e-9, 'N01: misconception overlaps tolerance in ' + _task.id + '.' + _f.name);
          }
        }
      }
    }
  }
}

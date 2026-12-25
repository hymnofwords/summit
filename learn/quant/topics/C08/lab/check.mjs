import assert from 'node:assert/strict';
function run(entry, path, units, init, maint) {
  let bal = init, put = init, prev = entry; const days = [], bals = [];
  for (const p of path) {
    const d = (p - prev) * units; prev = p; bal += d; days.push(d);
    if (bal < maint) { put += init - bal; bal = init; }
    bals.push(bal);
  }
  return { days, bals, put, profit: bal - put };
}
assert.deepEqual(run(400, [396, 390, 401, 403.25], 100, 3000, 2200), { days: [-400, -600, 1100, 225], bals: [2600, 3000, 4100, 4325], put: 4000, profit: 325 });
assert.equal((403.25 - 400) * 100, 325);
const lesson = run(50, [49, 47, 48.5, 52], 100, 500, 350);
assert.deepEqual([lesson.bals, lesson.put, lesson.profit], [[400, 500, 650, 1000], 800, 200]);
assert.ok(Math.abs(0.9 * 3 / 4 * 42 - 28.35) < 1e-9);

// Independent assessment/answers.json structural & misconception-isolation verification
import { readFileSync as _rfs_C08 } from 'node:fs';
import _assert_C08 from 'node:assert/strict';
{
  const _tasks = JSON.parse(_rfs_C08(new URL('../assessment/tasks.json', import.meta.url), 'utf8'));
  const _ans = JSON.parse(_rfs_C08(new URL('../assessment/answers.json', import.meta.url), 'utf8'));
  _assert_C08.equal(_tasks.version, _ans.version, 'C08: tasks/answers version mismatch');
  for (const _task of _tasks.tasks || []) {
    const _rec = _ans.answers?.[_task.id];
    _assert_C08.ok(_rec, 'C08: missing answer for ' + _task.id);
    _assert_C08.ok((_rec.working || _rec.explanation || '').trim().length > 0, 'C08: empty working for ' + _task.id);
    for (const _f of _task.fields || []) {
      if (_f.type === 'text') continue;
      const _exp = _rec.fields?.[_f.name];
      _assert_C08.ok(_exp, 'C08: missing field key ' + _task.id + '.' + _f.name);
      if (_f.type === 'choice') {
        const _opts = (_f.options || []).map((o) => String(typeof o === 'object' ? o.value : o));
        _assert_C08.ok(_opts.includes(String(_exp.value)), 'C08: invalid choice key ' + _task.id + '.' + _f.name);
      } else {
        _assert_C08.ok(Number.isFinite(_exp.value), 'C08: non-finite key ' + _task.id + '.' + _f.name);
        const _tol = _f.type === 'integer' ? 0 : Number(_exp.tolerance ?? 1e-6);
        for (const _m of _exp.misconceptions || []) {
          const _mv = Number(_m.value);
          if (Number.isFinite(_mv)) {
            _assert_C08.ok(Math.abs(_mv - Number(_exp.value)) > _tol + 1e-9, 'C08: misconception overlaps tolerance in ' + _task.id + '.' + _f.name);
          }
        }
      }
    }
  }
}

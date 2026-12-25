import assert from 'node:assert/strict';
const HALF = 1, Q = 100, END = 1990; // cents
function book(tape) {
  let spread = 0, move = 0, cash = 0, inv = 0;
  for (const [mid, side] of tape) {
    const s = side === 'B' ? 1 : -1, px = mid - s * HALF;
    spread += s * (mid - px) * Q; move += s * (END - mid) * Q;
    cash -= s * px * Q; inv += s * Q;
  }
  assert.equal(spread + move, cash + inv * END);
  return [spread, move, inv];
}
const quiet = book([[2000, 'B'], [2000, 'S'], [2000, 'B'], [2000, 'S'], [2000, 'B'], [2000, 'S']]);
assert.deepEqual([quiet[0], quiet[2]], [600, 0]);
assert.equal(quiet[1], 0);
const busy = book([[2000,'B'],[2000,'S'],[1998,'B'],[1996,'B'],[1996,'S'],[1994,'B'],[1992,'B'],[1991,'B'],[1990,'B'],[1990,'B']]);
assert.deepEqual(busy, [1000, -1500, 600]);

// Independent assessment/answers.json structural & misconception-isolation verification
import { readFileSync as _rfs_C03 } from 'node:fs';
import _assert_C03 from 'node:assert/strict';
{
  const _tasks = JSON.parse(_rfs_C03(new URL('../assessment/tasks.json', import.meta.url), 'utf8'));
  const _ans = JSON.parse(_rfs_C03(new URL('../assessment/answers.json', import.meta.url), 'utf8'));
  _assert_C03.equal(_tasks.version, _ans.version, 'C03: tasks/answers version mismatch');
  for (const _task of _tasks.tasks || []) {
    const _rec = _ans.answers?.[_task.id];
    _assert_C03.ok(_rec, 'C03: missing answer for ' + _task.id);
    _assert_C03.ok((_rec.working || _rec.explanation || '').trim().length > 0, 'C03: empty working for ' + _task.id);
    for (const _f of _task.fields || []) {
      if (_f.type === 'text') continue;
      const _exp = _rec.fields?.[_f.name];
      _assert_C03.ok(_exp, 'C03: missing field key ' + _task.id + '.' + _f.name);
      if (_f.type === 'choice') {
        const _opts = (_f.options || []).map((o) => String(typeof o === 'object' ? o.value : o));
        _assert_C03.ok(_opts.includes(String(_exp.value)), 'C03: invalid choice key ' + _task.id + '.' + _f.name);
      } else {
        _assert_C03.ok(Number.isFinite(_exp.value), 'C03: non-finite key ' + _task.id + '.' + _f.name);
        const _tol = _f.type === 'integer' ? 0 : Number(_exp.tolerance ?? 1e-6);
        for (const _m of _exp.misconceptions || []) {
          const _mv = Number(_m.value);
          if (Number.isFinite(_mv)) {
            _assert_C03.ok(Math.abs(_mv - Number(_exp.value)) > _tol + 1e-9, 'C03: misconception overlaps tolerance in ' + _task.id + '.' + _f.name);
          }
        }
      }
    }
  }
}

// Runs the four-line rule and confirms lesson, lab and assessment figures.
import assert from 'node:assert/strict';
function run(closes, opens, { fee = 0, size = 10, window = 3, buyBelow = false, sameClose = false } = {}) {
  let cash = 0, held = 0;
  for (const t of Object.keys(closes).map(Number).sort((a, b) => a - b)) {
    const w = Array.from({ length: window }, (_, k) => closes[t - k]);
    const price = sameClose ? closes[t] : opens[t + 1];
    if (w.includes(undefined) || price === undefined) continue;
    const m = w.reduce((a, b) => a + b, 0) / window;
    const on = buyBelow ? closes[t] < m : closes[t] > m;
    const order = (on ? size : 0) - held;
    if (order) { cash -= order * price + fee; held += order; }
  }
  return [cash, held];
}
const C = { 1: 20, 2: 21, 3: 22, 4: 21, 5: 23, 6: 20 };
const O = { 4: 22.5, 5: 21, 6: 23.5, 7: 19.5 };
assert.deepEqual(run(C, O), [-55, 0]);
assert.deepEqual(run(C, O, { fee: 1 }), [-59, 0]);
assert.deepEqual(run(C, { 4: 22.5, 5: 21, 6: 23.5 }), [-250, 10]);
assert.deepEqual(run(C, O, { sameClose: true }), [-40, 0]);
const { 2: _gone, ...gap } = C;
assert.deepEqual(run(gap, O), [-40, 0]);
const opt = { size: 5, window: 2, buyBelow: true };
const C2 = { 1: 50, 2: 48, 3: 49, 4: 47, 5: 50 };
const O2 = { 3: 48.5, 4: 49.5, 5: 46.5, 6: 51 };
assert.deepEqual(run(C2, O2, opt), [27.5, 0]);
assert.deepEqual(run(C2, O2, { ...opt, fee: 0.5 }), [25.5, 0]);

// Independent assessment/answers.json structural & misconception-isolation verification
import { readFileSync as _rfs_A09 } from 'node:fs';
import _assert_A09 from 'node:assert/strict';
{
  const _tasks = JSON.parse(_rfs_A09(new URL('../assessment/tasks.json', import.meta.url), 'utf8'));
  const _ans = JSON.parse(_rfs_A09(new URL('../assessment/answers.json', import.meta.url), 'utf8'));
  _assert_A09.equal(_tasks.version, _ans.version, 'A09: tasks/answers version mismatch');
  for (const _task of _tasks.tasks || []) {
    const _rec = _ans.answers?.[_task.id];
    _assert_A09.ok(_rec, 'A09: missing answer for ' + _task.id);
    _assert_A09.ok((_rec.working || _rec.explanation || '').trim().length > 0, 'A09: empty working for ' + _task.id);
    for (const _f of _task.fields || []) {
      if (_f.type === 'text') continue;
      const _exp = _rec.fields?.[_f.name];
      _assert_A09.ok(_exp, 'A09: missing field key ' + _task.id + '.' + _f.name);
      if (_f.type === 'choice') {
        const _opts = (_f.options || []).map((o) => String(typeof o === 'object' ? o.value : o));
        _assert_A09.ok(_opts.includes(String(_exp.value)), 'A09: invalid choice key ' + _task.id + '.' + _f.name);
      } else {
        _assert_A09.ok(Number.isFinite(_exp.value), 'A09: non-finite key ' + _task.id + '.' + _f.name);
        const _tol = _f.type === 'integer' ? 0 : Number(_exp.tolerance ?? 1e-6);
        for (const _m of _exp.misconceptions || []) {
          const _mv = Number(_m.value);
          if (Number.isFinite(_mv)) {
            _assert_A09.ok(Math.abs(_mv - Number(_exp.value)) > _tol + 1e-9, 'A09: misconception overlaps tolerance in ' + _task.id + '.' + _f.name);
          }
        }
      }
    }
  }
}

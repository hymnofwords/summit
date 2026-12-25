// Confirms lesson, lab and assessment figures.
import assert from 'node:assert/strict';
const near = (a, b, t = 0.006) => assert.ok(Math.abs(a - b) < t, `${a} != ${b}`);
const solve = (Q, T, phi) => {
  let V = Array.from({ length: Q + 1 }, (_, q) => 100 * q * q);
  const pol = [];
  for (let t = T - 1; t >= 0; t--) {
    const n = [], b = [];
    for (let q = 0; q <= Q; q++) {
      let best = Infinity, a = 0;
      for (let v = 0; v <= q; v++) { const c = v * v + phi * (q - v) ** 2 + V[q - v]; if (c < best) { best = c; a = v; } }
      n.push(best); b.push(a);
    }
    V = n; pol.unshift(b);
  }
  let q = Q; const path = pol.map((p) => { const v = p[q]; q -= v; return v; });
  return { path, cost: V[Q] };
};
assert.deepEqual(solve(4, 2, 0).path, [2, 2]); assert.equal(solve(4, 2, 0).cost, 8);
assert.deepEqual(solve(4, 2, 1).path, [3, 1]); assert.equal(solve(4, 2, 1).cost, 11);
assert.deepEqual(solve(6, 3, 0).path, [2, 2, 2]);
near(5.5 / 1 * 1 - 1.25, 4.25, 1e-9); near(11 / 6 + (4 / 6) * 4.25, 4.67); near(11 / 6 + (4 / 6) * (14 / 3), 4.94);
near((4 * Math.sinh(1)) / Math.sinh(2), 1.30);

// Independent assessment/answers.json structural & misconception-isolation verification
import { readFileSync as _rfs_M05 } from 'node:fs';
import _assert_M05 from 'node:assert/strict';
{
  const _tasks = JSON.parse(_rfs_M05(new URL('../assessment/tasks.json', import.meta.url), 'utf8'));
  const _ans = JSON.parse(_rfs_M05(new URL('../assessment/answers.json', import.meta.url), 'utf8'));
  _assert_M05.equal(_tasks.version, _ans.version, 'M05: tasks/answers version mismatch');
  for (const _task of _tasks.tasks || []) {
    const _rec = _ans.answers?.[_task.id];
    _assert_M05.ok(_rec, 'M05: missing answer for ' + _task.id);
    _assert_M05.ok((_rec.working || _rec.explanation || '').trim().length > 0, 'M05: empty working for ' + _task.id);
    for (const _f of _task.fields || []) {
      if (_f.type === 'text') continue;
      const _exp = _rec.fields?.[_f.name];
      _assert_M05.ok(_exp, 'M05: missing field key ' + _task.id + '.' + _f.name);
      if (_f.type === 'choice') {
        const _opts = (_f.options || []).map((o) => String(typeof o === 'object' ? o.value : o));
        _assert_M05.ok(_opts.includes(String(_exp.value)), 'M05: invalid choice key ' + _task.id + '.' + _f.name);
      } else {
        _assert_M05.ok(Number.isFinite(_exp.value), 'M05: non-finite key ' + _task.id + '.' + _f.name);
        const _tol = _f.type === 'integer' ? 0 : Number(_exp.tolerance ?? 1e-6);
        for (const _m of _exp.misconceptions || []) {
          const _mv = Number(_m.value);
          if (Number.isFinite(_mv)) {
            _assert_M05.ok(Math.abs(_mv - Number(_exp.value)) > _tol + 1e-9, 'M05: misconception overlaps tolerance in ' + _task.id + '.' + _f.name);
          }
        }
      }
    }
  }
}

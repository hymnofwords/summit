// Confirms lesson, lab and assessment figures.
import assert from 'node:assert/strict';
const solve = ([[p, q], [r, s]], [u, v]) => { const d = p * s - q * r; return [(u * s - q * v) / d, (p * v - u * r) / d]; };
const mul = (M, x) => M.map((row) => row.reduce((t, a, i) => t + a * x[i], 0));
const near = (a, b) => a.forEach((x, i) => assert.ok(Math.abs(x - b[i]) < 1e-6, `${a} != ${b}`));
near(solve([[1, 1], [1, 3]], [-300, -500]), [-200, -100]);
near(solve([[2, 1], [1, 1]], [-50, -30]), [-20, -10]);
near(solve([[1, 1], [1, 1.0001]], [2, 2.0001]), [1, 1]);
near(solve([[1, 1], [1, 1.0001]], [2, 2.0002]), [0, 2]);
near(mul([[1, 0, 1], [0, 1, 1]], [10, 20, 5]), [15, 25]);
const C = [[2, 0], [0.5, 1]];
near(mul(C, [100, 50]), [200, 100]); near(mul(C, mul(C, [10, 0])), [40, 15]);
const P = [[0.9, 0.2], [0.1, 0.8]];
near(mul(P, mul(P, [1, 0])), [0.83, 0.17]); near(mul(P, [2 / 3, 1 / 3]), [2 / 3, 1 / 3]);
near(mul([[3, 0], [1, 1]], [40, 10]), [120, 50]);
let q = 0; const seen = []; for (let i = 0; i < 3; i++) { q = 0.8 * q + 6; seen.push(q); }
near(seen.slice(0, 2), [6, 10.8]);

// Independent assessment/answers.json structural & misconception-isolation verification
import { readFileSync as _rfs_D05 } from 'node:fs';
import _assert_D05 from 'node:assert/strict';
{
  const _tasks = JSON.parse(_rfs_D05(new URL('../assessment/tasks.json', import.meta.url), 'utf8'));
  const _ans = JSON.parse(_rfs_D05(new URL('../assessment/answers.json', import.meta.url), 'utf8'));
  _assert_D05.equal(_tasks.version, _ans.version, 'D05: tasks/answers version mismatch');
  for (const _task of _tasks.tasks || []) {
    const _rec = _ans.answers?.[_task.id];
    _assert_D05.ok(_rec, 'D05: missing answer for ' + _task.id);
    _assert_D05.ok((_rec.working || _rec.explanation || '').trim().length > 0, 'D05: empty working for ' + _task.id);
    for (const _f of _task.fields || []) {
      if (_f.type === 'text') continue;
      const _exp = _rec.fields?.[_f.name];
      _assert_D05.ok(_exp, 'D05: missing field key ' + _task.id + '.' + _f.name);
      if (_f.type === 'choice') {
        const _opts = (_f.options || []).map((o) => String(typeof o === 'object' ? o.value : o));
        _assert_D05.ok(_opts.includes(String(_exp.value)), 'D05: invalid choice key ' + _task.id + '.' + _f.name);
      } else {
        _assert_D05.ok(Number.isFinite(_exp.value), 'D05: non-finite key ' + _task.id + '.' + _f.name);
        const _tol = _f.type === 'integer' ? 0 : Number(_exp.tolerance ?? 1e-6);
        for (const _m of _exp.misconceptions || []) {
          const _mv = Number(_m.value);
          if (Number.isFinite(_mv)) {
            _assert_D05.ok(Math.abs(_mv - Number(_exp.value)) > _tol + 1e-9, 'D05: misconception overlaps tolerance in ' + _task.id + '.' + _f.name);
          }
        }
      }
    }
  }
}

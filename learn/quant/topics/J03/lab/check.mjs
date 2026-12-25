import assert from 'node:assert/strict';
const euler = (w, C) => {
  const g = C.map((row) => row.reduce((s, c, j) => s + c * w[j], 0));
  const sd = Math.sqrt(w.reduce((s, x, i) => s + x * g[i], 0));
  return { sd, parts: w.map((x, i) => (x * g[i]) / sd) };
};
const L = [[1, 0], [0.9, 0.2], [0, 1], [0.1, 0.9]];
const C = L.map((a, i) => L.map((b, j) => a[0] * b[0] + a[1] * b[1] + (i === j ? 0.2 : 0)));
const w = [0.25, 0.25, 0.25, 0.25];
const r = euler(w, C);
assert.ok(Math.abs(r.sd - 0.759) < 0.001);
assert.ok(Math.abs(r.parts.reduce((a, b) => a + b) - r.sd) < 1e-12);
assert.ok(Math.abs(r.parts[1] / r.sd - 0.263) < 0.001);
const d = C.map((row, i) => Math.sqrt(row[i]));
const one = euler(w, d.map((a) => d.map((b) => a * b)));
assert.ok(Math.abs(one.sd - 1.056) < 0.001);
// lesson numbers
const two = (wa, rho) => euler([wa, 1 - wa], [[0.01, rho * 0.02], [rho * 0.02, 0.04]]);
assert.ok(Math.abs(two(0.5, 0.3).sd - 0.1245) < 1e-4);
assert.ok(Math.abs(two(2 / 3, 0.3).sd - 0.1075) < 1e-4);
assert.ok(Math.abs(two(0.5, 1).sd - 0.15) < 1e-9);

// Independent assessment/answers.json structural & misconception-isolation verification
import { readFileSync as _rfs_J03 } from 'node:fs';
import _assert_J03 from 'node:assert/strict';
{
  const _tasks = JSON.parse(_rfs_J03(new URL('../assessment/tasks.json', import.meta.url), 'utf8'));
  const _ans = JSON.parse(_rfs_J03(new URL('../assessment/answers.json', import.meta.url), 'utf8'));
  _assert_J03.equal(_tasks.version, _ans.version, 'J03: tasks/answers version mismatch');
  for (const _task of _tasks.tasks || []) {
    const _rec = _ans.answers?.[_task.id];
    _assert_J03.ok(_rec, 'J03: missing answer for ' + _task.id);
    _assert_J03.ok((_rec.working || _rec.explanation || '').trim().length > 0, 'J03: empty working for ' + _task.id);
    for (const _f of _task.fields || []) {
      if (_f.type === 'text') continue;
      const _exp = _rec.fields?.[_f.name];
      _assert_J03.ok(_exp, 'J03: missing field key ' + _task.id + '.' + _f.name);
      if (_f.type === 'choice') {
        const _opts = (_f.options || []).map((o) => String(typeof o === 'object' ? o.value : o));
        _assert_J03.ok(_opts.includes(String(_exp.value)), 'J03: invalid choice key ' + _task.id + '.' + _f.name);
      } else {
        _assert_J03.ok(Number.isFinite(_exp.value), 'J03: non-finite key ' + _task.id + '.' + _f.name);
        const _tol = _f.type === 'integer' ? 0 : Number(_exp.tolerance ?? 1e-6);
        for (const _m of _exp.misconceptions || []) {
          const _mv = Number(_m.value);
          if (Number.isFinite(_mv)) {
            _assert_J03.ok(Math.abs(_mv - Number(_exp.value)) > _tol + 1e-9, 'J03: misconception overlaps tolerance in ' + _task.id + '.' + _f.name);
          }
        }
      }
    }
  }
}

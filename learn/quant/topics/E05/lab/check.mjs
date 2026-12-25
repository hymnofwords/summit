// Confirms lesson, lab and assessment figures.
import assert from 'node:assert/strict';
const near = (a, b, t = 6e-3) => assert.ok(Math.abs(a - b) < t, `${a} != ${b}`);
near(0.9 + 0.1 * 81, 9, 1e-9); near((0.9 - 0.1 * 729) / 27, -2.67);
near(Math.sqrt(120000), 346.41); near(Math.sqrt(80000), 282.84);
const det = (a, b, c) => 1 + 2 * a * b * c - a * a - b * b - c * c;
assert.ok(det(-0.6, -0.6, -0.6) < 0); near(det(-0.5, -0.5, -0.5), 0, 1e-12); assert.ok(det(0.9, 0.9, -0.9) < 0);
const mix = (rs) => {
  const m = rs.reduce((s, [p, mu]) => s + p * mu, 0);
  const w = rs.reduce((s, [p, , sd]) => s + p * sd * sd, 0);
  const b = rs.reduce((s, [p, mu]) => s + p * (mu - m) ** 2, 0);
  return [m, w, b];
};
const [m, w, b] = mix([[0.8, 2, 5], [0.2, -3, 20]]);
near(m, 1, 1e-9); near(w, 100, 1e-9); near(b, 4, 1e-9);
const [m2, w2, b2] = mix([[0.6, 1, 2], [0.4, -1, 4]]);
near(m2, 0.2, 1e-9); near(w2 + b2, 9.76, 1e-9);
near(9 + 16 + 2 * -0.5 * 12, 13, 1e-9);

// Independent assessment/answers.json structural & misconception-isolation verification
import { readFileSync as _rfs_E05 } from 'node:fs';
import _assert_E05 from 'node:assert/strict';
{
  const _tasks = JSON.parse(_rfs_E05(new URL('../assessment/tasks.json', import.meta.url), 'utf8'));
  const _ans = JSON.parse(_rfs_E05(new URL('../assessment/answers.json', import.meta.url), 'utf8'));
  _assert_E05.equal(_tasks.version, _ans.version, 'E05: tasks/answers version mismatch');
  for (const _task of _tasks.tasks || []) {
    const _rec = _ans.answers?.[_task.id];
    _assert_E05.ok(_rec, 'E05: missing answer for ' + _task.id);
    _assert_E05.ok((_rec.working || _rec.explanation || '').trim().length > 0, 'E05: empty working for ' + _task.id);
    for (const _f of _task.fields || []) {
      if (_f.type === 'text') continue;
      const _exp = _rec.fields?.[_f.name];
      _assert_E05.ok(_exp, 'E05: missing field key ' + _task.id + '.' + _f.name);
      if (_f.type === 'choice') {
        const _opts = (_f.options || []).map((o) => String(typeof o === 'object' ? o.value : o));
        _assert_E05.ok(_opts.includes(String(_exp.value)), 'E05: invalid choice key ' + _task.id + '.' + _f.name);
      } else {
        _assert_E05.ok(Number.isFinite(_exp.value), 'E05: non-finite key ' + _task.id + '.' + _f.name);
        const _tol = _f.type === 'integer' ? 0 : Number(_exp.tolerance ?? 1e-6);
        for (const _m of _exp.misconceptions || []) {
          const _mv = Number(_m.value);
          if (Number.isFinite(_mv)) {
            _assert_E05.ok(Math.abs(_mv - Number(_exp.value)) > _tol + 1e-9, 'E05: misconception overlaps tolerance in ' + _task.id + '.' + _f.name);
          }
        }
      }
    }
  }
}

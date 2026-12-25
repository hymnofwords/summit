// Confirms lesson, lab and assessment figures.
import assert from 'node:assert/strict';
const near = (a, b, t = 1e-3) => assert.ok(Math.abs(a - b) < t, `${a} != ${b}`);
const mid = (f, a, b, n) => { const h = (b - a) / n; let s = 0; for (let i = 0; i < n; i++) s += f(a + (i + 0.5) * h); return s * h; };
const trap = (f, a, b, n) => { const h = (b - a) / n; let s = (f(a) + f(b)) / 2; for (let i = 1; i < n; i++) s += f(a + i * h); return s * h; };
const r = (t) => 100 + 20 * t;
near(mid(r, 0, 10, 5), 2000); near(mid((t) => (50 + 0.1 * t) * r(t), 0, 10, 2000) / 2000, 50.5833);
const sq = (x) => x * x;
near(mid(sq, 0, 1, 2), 0.3125); near(trap(sq, 0, 1, 2), 0.375); near(trap(sq, 0, 1, 4), 0.34375);
const tri = (x) => (x <= 1 ? 0.5 * x : (4 - x) / 6);
near(mid(tri, 0, 1, 500) + mid(tri, 1, 4, 500), 1);
near(mid((x) => x * tri(x), 0, 1, 500) + mid((x) => x * tri(x), 1, 4, 500), 5 / 3);
near(mid(tri, 2, 4, 500), 1 / 3);
near(Math.exp(-0.155), 0.8564, 1e-4); near(0.06 * 90 / 365, 0.014795, 1e-6);
near(mid((t) => 2 * t * Math.exp(t * t), 0, 1, 2000), Math.E - 1);
near(mid((t) => 5 + 2 * t, 0, 6, 100), 66); near(0.03 * 1 + 0.07 * 2, 0.17);

// Independent assessment/answers.json structural & misconception-isolation verification
import { readFileSync as _rfs_D03 } from 'node:fs';
import _assert_D03 from 'node:assert/strict';
{
  const _tasks = JSON.parse(_rfs_D03(new URL('../assessment/tasks.json', import.meta.url), 'utf8'));
  const _ans = JSON.parse(_rfs_D03(new URL('../assessment/answers.json', import.meta.url), 'utf8'));
  _assert_D03.equal(_tasks.version, _ans.version, 'D03: tasks/answers version mismatch');
  for (const _task of _tasks.tasks || []) {
    const _rec = _ans.answers?.[_task.id];
    _assert_D03.ok(_rec, 'D03: missing answer for ' + _task.id);
    _assert_D03.ok((_rec.working || _rec.explanation || '').trim().length > 0, 'D03: empty working for ' + _task.id);
    for (const _f of _task.fields || []) {
      if (_f.type === 'text') continue;
      const _exp = _rec.fields?.[_f.name];
      _assert_D03.ok(_exp, 'D03: missing field key ' + _task.id + '.' + _f.name);
      if (_f.type === 'choice') {
        const _opts = (_f.options || []).map((o) => String(typeof o === 'object' ? o.value : o));
        _assert_D03.ok(_opts.includes(String(_exp.value)), 'D03: invalid choice key ' + _task.id + '.' + _f.name);
      } else {
        _assert_D03.ok(Number.isFinite(_exp.value), 'D03: non-finite key ' + _task.id + '.' + _f.name);
        const _tol = _f.type === 'integer' ? 0 : Number(_exp.tolerance ?? 1e-6);
        for (const _m of _exp.misconceptions || []) {
          const _mv = Number(_m.value);
          if (Number.isFinite(_mv)) {
            _assert_D03.ok(Math.abs(_mv - Number(_exp.value)) > _tol + 1e-9, 'D03: misconception overlaps tolerance in ' + _task.id + '.' + _f.name);
          }
        }
      }
    }
  }
}

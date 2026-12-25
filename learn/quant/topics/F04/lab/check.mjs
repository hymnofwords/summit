// Confirms lesson, lab and assessment figures.
import assert from 'node:assert/strict';
const near = (a, b, t = 6e-3) => assert.ok(Math.abs(a - b) < t, `${a} != ${b}`);
const fit = (x, y) => {
  const n = x.length, mx = x.reduce((a, b) => a + b) / n, my = y.reduce((a, b) => a + b) / n;
  const sxx = x.reduce((s, v) => s + (v - mx) ** 2, 0);
  const b = x.reduce((s, v, i) => s + (v - mx) * (y[i] - my), 0) / sxx;
  const res = y.map((v, i) => v - (my - b * mx) - b * x[i]);
  const sse = res.reduce((s, e) => s + e * e, 0);
  return { b, a: my - b * mx, res, sse, sxx, mx, r2: 1 - sse / y.reduce((s, v) => s + (v - my) ** 2, 0) };
};
const f = fit([-2, -1, 0, 1, 2], [-4, -0.5, 0.5, 0, 4]);
near(f.b, 1.65); near(f.a, 0); near(f.sse, 5.275); near(f.r2, 0.84); near(Math.sqrt(f.sse / 3 / f.sxx), 0.42);
const g = fit([-2, -1, 0, 1, 2, 10], [-4, -0.5, 0.5, 0, 4, 2]);
near(g.b, 0.355); near(1 / 6 + (10 - g.mx) ** 2 / g.sxx, 0.911);
near(1 / (1 - 0.95 ** 2), 10.26); near(1.25 / 0.75, 1.667); near(Math.sqrt(2), 1.414);
const h = fit([1, 2, 3, 4], [2, 3, 5, 6]);
near(h.b, 1.4); near(h.a, 0.5); near(h.r2, 0.98);

// Independent assessment/answers.json structural & misconception-isolation verification
import { readFileSync as _rfs_F04 } from 'node:fs';
import _assert_F04 from 'node:assert/strict';
{
  const _tasks = JSON.parse(_rfs_F04(new URL('../assessment/tasks.json', import.meta.url), 'utf8'));
  const _ans = JSON.parse(_rfs_F04(new URL('../assessment/answers.json', import.meta.url), 'utf8'));
  _assert_F04.equal(_tasks.version, _ans.version, 'F04: tasks/answers version mismatch');
  for (const _task of _tasks.tasks || []) {
    const _rec = _ans.answers?.[_task.id];
    _assert_F04.ok(_rec, 'F04: missing answer for ' + _task.id);
    _assert_F04.ok((_rec.working || _rec.explanation || '').trim().length > 0, 'F04: empty working for ' + _task.id);
    for (const _f of _task.fields || []) {
      if (_f.type === 'text') continue;
      const _exp = _rec.fields?.[_f.name];
      _assert_F04.ok(_exp, 'F04: missing field key ' + _task.id + '.' + _f.name);
      if (_f.type === 'choice') {
        const _opts = (_f.options || []).map((o) => String(typeof o === 'object' ? o.value : o));
        _assert_F04.ok(_opts.includes(String(_exp.value)), 'F04: invalid choice key ' + _task.id + '.' + _f.name);
      } else {
        _assert_F04.ok(Number.isFinite(_exp.value), 'F04: non-finite key ' + _task.id + '.' + _f.name);
        const _tol = _f.type === 'integer' ? 0 : Number(_exp.tolerance ?? 1e-6);
        for (const _m of _exp.misconceptions || []) {
          const _mv = Number(_m.value);
          if (Number.isFinite(_mv)) {
            _assert_F04.ok(Math.abs(_mv - Number(_exp.value)) > _tol + 1e-9, 'F04: misconception overlaps tolerance in ' + _task.id + '.' + _f.name);
          }
        }
      }
    }
  }
}

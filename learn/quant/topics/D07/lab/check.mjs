// Confirms lesson and assessment figures.
import assert from 'node:assert/strict';
const near = (a, b, t = 1e-6) => assert.ok(Math.abs(a - b) < t, `${a} != ${b}`);
const d = (f, p, i, h = 1e-5) => { const u = [...p], v = [...p]; u[i] += h; v[i] -= h; return (f(...u) - f(...v)) / (2 * h); };
const pi = (q, p) => q * (p - 10) - 0.002 * q * q;
near(d(pi, [100, 10.5], 0), 0.1); near(d(pi, [100, 10.5], 1), 100);
const f = (x, y) => x * x + 3 * y * y;
near(f(1.1, 0.9), 3.64); near(Math.hypot(2, 6), 6.325, 1e-3);
const s = (w1, w2) => 0.02 * w1 + 0.04 * w2 - (0.04 * w1 * w1 + 0.16 * w2 * w2);
near(d(s, [0.25, 0.125], 0), 0); near(d(s, [0.25, 0.125], 1), 0); near(s(0.25, 0.125), 0.005);
near(20.5 * 990 - 20000, 295); near(100 + 0.5 * -80, 60);
near(0.04 * 0.8, 0.032); near(0.16 * 0.2, 0.032);
const a = (x, y) => 3 * x * x + x * y + y * y;
near(d(a, [1, 2], 0), 8); near(d(a, [1, 2], 1), 5); near(0.6 * 8 + 0.8 * 5, 8.8);

// Independent assessment/answers.json structural & misconception-isolation verification
import { readFileSync as _rfs_D07 } from 'node:fs';
import _assert_D07 from 'node:assert/strict';
{
  const _tasks = JSON.parse(_rfs_D07(new URL('../assessment/tasks.json', import.meta.url), 'utf8'));
  const _ans = JSON.parse(_rfs_D07(new URL('../assessment/answers.json', import.meta.url), 'utf8'));
  _assert_D07.equal(_tasks.version, _ans.version, 'D07: tasks/answers version mismatch');
  for (const _task of _tasks.tasks || []) {
    const _rec = _ans.answers?.[_task.id];
    _assert_D07.ok(_rec, 'D07: missing answer for ' + _task.id);
    _assert_D07.ok((_rec.working || _rec.explanation || '').trim().length > 0, 'D07: empty working for ' + _task.id);
    for (const _f of _task.fields || []) {
      if (_f.type === 'text') continue;
      const _exp = _rec.fields?.[_f.name];
      _assert_D07.ok(_exp, 'D07: missing field key ' + _task.id + '.' + _f.name);
      if (_f.type === 'choice') {
        const _opts = (_f.options || []).map((o) => String(typeof o === 'object' ? o.value : o));
        _assert_D07.ok(_opts.includes(String(_exp.value)), 'D07: invalid choice key ' + _task.id + '.' + _f.name);
      } else {
        _assert_D07.ok(Number.isFinite(_exp.value), 'D07: non-finite key ' + _task.id + '.' + _f.name);
        const _tol = _f.type === 'integer' ? 0 : Number(_exp.tolerance ?? 1e-6);
        for (const _m of _exp.misconceptions || []) {
          const _mv = Number(_m.value);
          if (Number.isFinite(_mv)) {
            _assert_D07.ok(Math.abs(_mv - Number(_exp.value)) > _tol + 1e-9, 'D07: misconception overlaps tolerance in ' + _task.id + '.' + _f.name);
          }
        }
      }
    }
  }
}

// Confirms lesson and assessment figures.
import assert from 'node:assert/strict';
const near = (a, b, t = 0.006) => assert.ok(Math.abs(a - b) < t, `${a} != ${b}`);
const cdf = (x) => { let s = 0; const n = 20000, a = -8, h = (x - a) / n; for (let i = 0; i < n; i++) { const z = a + (i + 0.5) * h; s += Math.exp(-z * z / 2) / Math.sqrt(2 * Math.PI) * h; } return s; };
const call = (K, s) => { const d1 = (Math.log(100 / K) + s * s / 2) / s; return 100 * cdf(d1) - K * cdf(d1 - s); };
near(call(90, 0.24), 14.93); near(call(100, 0.2), 7.97); near(call(110, 0.18), 3.56); near(call(110, 0.3), 8.14);
near(call(90, 0.24) - 2 * call(100, 0.2) + call(110, 0.18), 2.56);
near(Math.log(0.9) / 0.1, -1.05); near(Math.log(1.1) / 0.3, 0.318);
near(Math.sqrt((0.01 + 0.0525 / 3) / 0.5), 0.2345, 1e-3); near(Math.sqrt(0.0525 / 0.75), 0.2646, 1e-3); near(Math.sqrt(0.05), 0.2236, 1e-3);
near(0.6 - 37.5 * 0.002, 0.525, 1e-9); near(Math.sqrt((0.0144 * 0.5 + (0.04 - 0.0072) * 0.5) / 0.75), 0.178, 1e-3);

// Lab grid: exact worst-butterfly strike (K=139, value 0.001920)
{
  const xs = [90, 100, 110].map((k) => Math.log(k / 100));
  const vs = [0.24, 0.20, 0.18];
  const smile = (K, S = 100) => {
    const x = Math.log(K / S);
    return vs.reduce((acc, v, i) => acc + v * (x - xs[(i + 1) % 3]) * (x - xs[(i + 2) % 3]) /
      ((xs[i] - xs[(i + 1) % 3]) * (xs[i] - xs[(i + 2) % 3])), 0);
  };
  const ks = Array.from({ length: 71 }, (_, i) => 70 + i);
  const g = ks.map((k) => call(k, smile(k)));
  let worstK = -1, worstB = Infinity;
  for (let i = 1; i < g.length - 1; i++) {
    const b = g[i - 1] - 2 * g[i] + g[i + 1];
    if (b < worstB) { worstB = b; worstK = ks[i]; }
  }
  assert.equal(worstK, 139);
  near(worstB, 0.00192, 0.0002);
}

// Independent assessment/answers.json structural & misconception-isolation verification
import { readFileSync as _rfs_N08 } from 'node:fs';
import _assert_N08 from 'node:assert/strict';
{
  const _tasks = JSON.parse(_rfs_N08(new URL('../assessment/tasks.json', import.meta.url), 'utf8'));
  const _ans = JSON.parse(_rfs_N08(new URL('../assessment/answers.json', import.meta.url), 'utf8'));
  _assert_N08.equal(_tasks.version, _ans.version, 'N08: tasks/answers version mismatch');
  for (const _task of _tasks.tasks || []) {
    const _rec = _ans.answers?.[_task.id];
    _assert_N08.ok(_rec, 'N08: missing answer for ' + _task.id);
    _assert_N08.ok((_rec.working || _rec.explanation || '').trim().length > 0, 'N08: empty working for ' + _task.id);
    for (const _f of _task.fields || []) {
      if (_f.type === 'text') continue;
      const _exp = _rec.fields?.[_f.name];
      _assert_N08.ok(_exp, 'N08: missing field key ' + _task.id + '.' + _f.name);
      if (_f.type === 'choice') {
        const _opts = (_f.options || []).map((o) => String(typeof o === 'object' ? o.value : o));
        _assert_N08.ok(_opts.includes(String(_exp.value)), 'N08: invalid choice key ' + _task.id + '.' + _f.name);
      } else {
        _assert_N08.ok(Number.isFinite(_exp.value), 'N08: non-finite key ' + _task.id + '.' + _f.name);
        const _tol = _f.type === 'integer' ? 0 : Number(_exp.tolerance ?? 1e-6);
        for (const _m of _exp.misconceptions || []) {
          const _mv = Number(_m.value);
          if (Number.isFinite(_mv)) {
            _assert_N08.ok(Math.abs(_mv - Number(_exp.value)) > _tol + 1e-9, 'N08: misconception overlaps tolerance in ' + _task.id + '.' + _f.name);
          }
        }
      }
    }
  }
}

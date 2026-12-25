// Confirms lesson and assessment figures.
import assert from 'node:assert/strict';
const near = (a, b, t = 0.006) => assert.ok(Math.abs(a - b) < t, `${a} != ${b}`);
near(1.2 * (1 + 2 * (100 / 110 - 1)), 0.9818, 1e-4);
near((5040 - 5000) * 100, 4000); near(1.2 * 2e6 / 500000, 4.8); near(80 * Math.exp(0.04), 83.26);
near(0.25 - 0.04, 0.21); near(0.5 * 6 * 0.09, 0.27); near(1.1 ** 2, 1.21); near(1.2 ** 2, 1.44);
const cdf = (x) => { let s = 0; const n = 4000, a = -8, h = (x - a) / n; for (let i = 0; i < n; i++) { const z = a + (i + 0.5) * h; s += Math.exp(-z * z / 2) / Math.sqrt(2 * Math.PI) * h; } return s; };
const call = (K) => { const d1 = (Math.log(100 / K) + 0.005) / 0.1; return 100 * cdf(d1) - K * cdf(d1 - 0.1); };
near(call(100), 3.99);
const strip = (step, lo, hi) => { let t = 0; for (let K = lo; K <= hi; K += step) { const c = call(K), p = c - 100 + K; t += step * (K < 100 ? p : K > 100 ? c : (p + c) / 2) / K ** 2; } return Math.sqrt(8 * t); };
near(strip(10, 70, 130), 0.216, 1e-3); near(strip(5, 70, 130), 0.204, 1e-3); near(strip(1, 50, 170), 0.2, 1e-3);
near(1.1 ** 2 - 1, 0.21); near(0.9 * 1.1111111 - 1, 0, 1e-5); near(0.7 * (1 + 3 * 0.1111111), 0.933, 1e-3);

// Independent assessment/answers.json structural & misconception-isolation verification
import { readFileSync as _rfs_N10 } from 'node:fs';
import _assert_N10 from 'node:assert/strict';
{
  const _tasks = JSON.parse(_rfs_N10(new URL('../assessment/tasks.json', import.meta.url), 'utf8'));
  const _ans = JSON.parse(_rfs_N10(new URL('../assessment/answers.json', import.meta.url), 'utf8'));
  _assert_N10.equal(_tasks.version, _ans.version, 'N10: tasks/answers version mismatch');
  for (const _task of _tasks.tasks || []) {
    const _rec = _ans.answers?.[_task.id];
    _assert_N10.ok(_rec, 'N10: missing answer for ' + _task.id);
    _assert_N10.ok((_rec.working || _rec.explanation || '').trim().length > 0, 'N10: empty working for ' + _task.id);
    for (const _f of _task.fields || []) {
      if (_f.type === 'text') continue;
      const _exp = _rec.fields?.[_f.name];
      _assert_N10.ok(_exp, 'N10: missing field key ' + _task.id + '.' + _f.name);
      if (_f.type === 'choice') {
        const _opts = (_f.options || []).map((o) => String(typeof o === 'object' ? o.value : o));
        _assert_N10.ok(_opts.includes(String(_exp.value)), 'N10: invalid choice key ' + _task.id + '.' + _f.name);
      } else {
        _assert_N10.ok(Number.isFinite(_exp.value), 'N10: non-finite key ' + _task.id + '.' + _f.name);
        const _tol = _f.type === 'integer' ? 0 : Number(_exp.tolerance ?? 1e-6);
        for (const _m of _exp.misconceptions || []) {
          const _mv = Number(_m.value);
          if (Number.isFinite(_mv)) {
            _assert_N10.ok(Math.abs(_mv - Number(_exp.value)) > _tol + 1e-9, 'N10: misconception overlaps tolerance in ' + _task.id + '.' + _f.name);
          }
        }
      }
    }
  }
}

// Confirms lesson and assessment figures.
import assert from 'node:assert/strict';
const near = (a, b, t = 0.006) => assert.ok(Math.abs(a - b) < t, `${a} != ${b}`);
const pdf = (z) => Math.exp(-z * z / 2) / Math.sqrt(2 * Math.PI);
const call = (S, K, r, s, T, q = 0) => {
  let v = 0; const n = 20000, dz = 16 / n;
  for (let i = 0; i < n; i++) { const z = -8 + (i + 0.5) * dz; v += Math.max(S * Math.exp((r - q - s * s / 2) * T + s * Math.sqrt(T) * z) - K, 0) * pdf(z) * dz; }
  return Math.exp(-r * T) * v;
};
const c = call(100, 100, 0.05, 0.2, 1);
near(c, 10.4506, 1e-3); near(c - 100 + 100 * Math.exp(-0.05), 5.5735, 1e-3);
near(100 - 100 * Math.exp(-0.05), 4.877); near(call(100, 100, 0.05, 0.2, 1, 0.03), 8.65);
near(call(100, 100, 0.05, 0.2411, 1), 12); near(call(100, 50, 0.05, 0.2, 0.1), call(100, 50, 0.05, 0.4, 0.1), 1e-4);
near(100 * Math.exp(0.02), 102.02); near(0.636831 * 100 - 53.232, 10.45);
near(call(50, 55, 0.04, 0.3, 0.5), 2.706);

// Independent assessment/answers.json structural & misconception-isolation verification
import { readFileSync as _rfs_N05 } from 'node:fs';
import _assert_N05 from 'node:assert/strict';
{
  const _tasks = JSON.parse(_rfs_N05(new URL('../assessment/tasks.json', import.meta.url), 'utf8'));
  const _ans = JSON.parse(_rfs_N05(new URL('../assessment/answers.json', import.meta.url), 'utf8'));
  _assert_N05.equal(_tasks.version, _ans.version, 'N05: tasks/answers version mismatch');
  for (const _task of _tasks.tasks || []) {
    const _rec = _ans.answers?.[_task.id];
    _assert_N05.ok(_rec, 'N05: missing answer for ' + _task.id);
    _assert_N05.ok((_rec.working || _rec.explanation || '').trim().length > 0, 'N05: empty working for ' + _task.id);
    for (const _f of _task.fields || []) {
      if (_f.type === 'text') continue;
      const _exp = _rec.fields?.[_f.name];
      _assert_N05.ok(_exp, 'N05: missing field key ' + _task.id + '.' + _f.name);
      if (_f.type === 'choice') {
        const _opts = (_f.options || []).map((o) => String(typeof o === 'object' ? o.value : o));
        _assert_N05.ok(_opts.includes(String(_exp.value)), 'N05: invalid choice key ' + _task.id + '.' + _f.name);
      } else {
        _assert_N05.ok(Number.isFinite(_exp.value), 'N05: non-finite key ' + _task.id + '.' + _f.name);
        const _tol = _f.type === 'integer' ? 0 : Number(_exp.tolerance ?? 1e-6);
        for (const _m of _exp.misconceptions || []) {
          const _mv = Number(_m.value);
          if (Number.isFinite(_mv)) {
            _assert_N05.ok(Math.abs(_mv - Number(_exp.value)) > _tol + 1e-9, 'N05: misconception overlaps tolerance in ' + _task.id + '.' + _f.name);
          }
        }
      }
    }
  }
}

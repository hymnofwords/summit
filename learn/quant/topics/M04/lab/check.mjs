// Confirms the tree table and the stability example.
import assert from 'node:assert/strict';
const near = (a, b, t) => assert.ok(Math.abs(a - b) < t, `${a} != ${b}`);
const tree = (n) => {
  const S = 100, K = 100, r = 0.05, s = 0.2, dt = 1 / n;
  const u = Math.exp(s * Math.sqrt(dt)), d = 1 / u, q = (Math.exp(r * dt) - d) / (u - d);
  let V = Array.from({ length: n + 1 }, (_, j) => Math.max(S * u ** j * d ** (n - j) - K, 0));
  while (V.length > 1) V = V.slice(1).map((v, j) => Math.exp(-r * dt) * (q * v + (1 - q) * V[j]));
  return V[0];
};
near(tree(1), 12.162, 1e-3); near(tree(2), 9.541, 1e-3); near(tree(10), 10.253, 1e-3); near(tree(101), 10.468, 1e-3); near(tree(1000), 10.4486, 1e-3);
const heat = (dt) => {
  const n = 11, lam = dt / 0.01; let u = Array(n).fill(0); u[5] = 1;
  for (let k = 0; k < 50; k++) u = u.map((v, i) => (i === 0 || i === n - 1 ? 0 : v + lam * (u[i + 1] - 2 * v + u[i - 1])));
  return Math.max(...u.map(Math.abs));
};
assert.ok(heat(0.004) < 0.03); assert.ok(heat(0.006) > 1e5);
near(14.71 ** 2 / 2, 108, 0.3); near(7.36 ** 2, 54, 0.3);

// Independent assessment/answers.json structural & misconception-isolation verification
import { readFileSync as _rfs_M04 } from 'node:fs';
import _assert_M04 from 'node:assert/strict';
{
  const _tasks = JSON.parse(_rfs_M04(new URL('../assessment/tasks.json', import.meta.url), 'utf8'));
  const _ans = JSON.parse(_rfs_M04(new URL('../assessment/answers.json', import.meta.url), 'utf8'));
  _assert_M04.equal(_tasks.version, _ans.version, 'M04: tasks/answers version mismatch');
  for (const _task of _tasks.tasks || []) {
    const _rec = _ans.answers?.[_task.id];
    _assert_M04.ok(_rec, 'M04: missing answer for ' + _task.id);
    _assert_M04.ok((_rec.working || _rec.explanation || '').trim().length > 0, 'M04: empty working for ' + _task.id);
    for (const _f of _task.fields || []) {
      if (_f.type === 'text') continue;
      const _exp = _rec.fields?.[_f.name];
      _assert_M04.ok(_exp, 'M04: missing field key ' + _task.id + '.' + _f.name);
      if (_f.type === 'choice') {
        const _opts = (_f.options || []).map((o) => String(typeof o === 'object' ? o.value : o));
        _assert_M04.ok(_opts.includes(String(_exp.value)), 'M04: invalid choice key ' + _task.id + '.' + _f.name);
      } else {
        _assert_M04.ok(Number.isFinite(_exp.value), 'M04: non-finite key ' + _task.id + '.' + _f.name);
        const _tol = _f.type === 'integer' ? 0 : Number(_exp.tolerance ?? 1e-6);
        for (const _m of _exp.misconceptions || []) {
          const _mv = Number(_m.value);
          if (Number.isFinite(_mv)) {
            _assert_M04.ok(Math.abs(_mv - Number(_exp.value)) > _tol + 1e-9, 'M04: misconception overlaps tolerance in ' + _task.id + '.' + _f.name);
          }
        }
      }
    }
  }
}

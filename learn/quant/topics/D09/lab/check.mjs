// Confirms lesson, lab and assessment figures.
import assert from 'node:assert/strict';
const near = (a, b, t = 1e-6) => assert.ok(Math.abs(a - b) < t, `${a} != ${b}`);
const g = (m) => 2 * m - (m * m) / 4;
near(g(1), 1.75); near(g(2), 3); near(g(4), 4); near(g(6), 3); near(g(8), 0); near(g(3), 3.75);
const obj = (w) => 0.5 * (0.04 * w * w + 0.16 * (1 - w) ** 2);
near(obj(0.7), 0.017); near(obj(0.71), 0.01681); near(obj(0.8), 0.016);
const lam = 0.16 * 0.3; near(lam, 0.048); near(lam - 0.04 * 0.7, 0.02);
let best = Infinity, arg = 0;
for (let i = 0; i <= 700; i++) { const v = obj(i / 1000); if (v < best) { best = v; arg = i / 1000; } }
near(arg, 0.7);
near(0.09 * 0.4, 0.036); near(0.036 - 0.01 * 0.6, 0.03);
near((3.1 - 5) ** 2, 3.61);

// Full KKT verifier check (incl. wrong-sign multiplier rejection)
const verifyKkt = (w1, w2, lam, mu, mu2, cap, cap2 = 1.0, tol = 1e-9) => {
  const c = {
    budget: Math.abs(w1 + w2 - 1) <= tol,
    cap1: w1 <= cap + tol,
    cap2: w2 <= cap2 + tol,
    mu1: mu >= -tol,
    mu2: mu2 >= -tol,
    stat1: Math.abs(0.04 * w1 - lam + mu) <= tol,
    stat2: Math.abs(0.16 * w2 - lam + mu2) <= tol,
    slack1: Math.abs(mu * (w1 - cap)) <= tol,
    slack2: Math.abs(mu2 * (w2 - cap2)) <= tol
  };
  return { ok: Object.values(c).every(Boolean), failed: Object.entries(c).filter(([, v]) => !v).map(([k]) => k) };
};
assert.equal(verifyKkt(0.7, 0.3, 0.048, 0.020, 0, 0.7).ok, true);
const badSign = verifyKkt(0.7, 0.3, 0.048, -0.020, 0, 0.7);
assert.equal(badSign.ok, false);
assert.ok(badSign.failed.includes('mu1'));
console.log('D09 lab check PASS');

// Independent assessment/answers.json structural & misconception-isolation verification
import { readFileSync as _rfs_D09 } from 'node:fs';
import _assert_D09 from 'node:assert/strict';
{
  const _tasks = JSON.parse(_rfs_D09(new URL('../assessment/tasks.json', import.meta.url), 'utf8'));
  const _ans = JSON.parse(_rfs_D09(new URL('../assessment/answers.json', import.meta.url), 'utf8'));
  _assert_D09.equal(_tasks.version, _ans.version, 'D09: tasks/answers version mismatch');
  for (const _task of _tasks.tasks || []) {
    const _rec = _ans.answers?.[_task.id];
    _assert_D09.ok(_rec, 'D09: missing answer for ' + _task.id);
    _assert_D09.ok((_rec.working || _rec.explanation || '').trim().length > 0, 'D09: empty working for ' + _task.id);
    for (const _f of _task.fields || []) {
      if (_f.type === 'text') continue;
      const _exp = _rec.fields?.[_f.name];
      _assert_D09.ok(_exp, 'D09: missing field key ' + _task.id + '.' + _f.name);
      if (_f.type === 'choice') {
        const _opts = (_f.options || []).map((o) => String(typeof o === 'object' ? o.value : o));
        _assert_D09.ok(_opts.includes(String(_exp.value)), 'D09: invalid choice key ' + _task.id + '.' + _f.name);
      } else {
        _assert_D09.ok(Number.isFinite(_exp.value), 'D09: non-finite key ' + _task.id + '.' + _f.name);
        const _tol = _f.type === 'integer' ? 0 : Number(_exp.tolerance ?? 1e-6);
        for (const _m of _exp.misconceptions || []) {
          const _mv = Number(_m.value);
          if (Number.isFinite(_mv)) {
            _assert_D09.ok(Math.abs(_mv - Number(_exp.value)) > _tol + 1e-9, 'D09: misconception overlaps tolerance in ' + _task.id + '.' + _f.name);
          }
        }
      }
    }
  }
}

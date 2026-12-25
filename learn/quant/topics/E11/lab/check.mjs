// Simulates the two copulas and recomputes lesson figures.
import assert from 'node:assert/strict';
const near = (a, b, t) => assert.ok(Math.abs(a - b) < t, `${a} != ${b}`);
let s = 12345;
const u = () => { s = (s + 0x6D2B79F5) | 0; let t = Math.imul(s ^ (s >>> 15), 1 | s); t ^= t + Math.imul(t ^ (t >>> 7), 61 | t); return ((t ^ (t >>> 14)) >>> 0) / 4294967296; };
const n = () => Math.sqrt(-2 * Math.log(1 - u())) * Math.cos(2 * Math.PI * u());
const N = 200000, rho = 0.5;
for (const [nu, spear, p5, p1] of [[0, 0.48, 0.0122, 0.0013], [4, 0.47, 0.017, 0.0028]]) {
  const X = [], Y = [];
  for (let i = 0; i < N; i++) {
    let a = n(), b = rho * a + Math.sqrt(1 - rho * rho) * n();
    if (nu) { let w = 0; for (let k = 0; k < nu; k++) w += n() ** 2; const m = Math.sqrt(nu / w); a *= m; b *= m; }
    X.push(a); Y.push(b);
  }
  const rank = (v) => { const r = new Array(N); v.map((_, i) => i).sort((p, q) => v[p] - v[q]).forEach((i, k) => (r[i] = k / N)); return r; };
  const U = rank(X), V = rank(Y);
  near(U.reduce((acc, x, i) => acc + (x - 0.5) * (V[i] - 0.5), 0) / N * 12, spear, 0.02);
  const joint = (q) => U.filter((x, i) => x < q && V[i] < q).length / N;
  near(joint(0.05), p5, 0.0012); near(joint(0.01), p1, 0.0004);
}
const data = [-1, 0, 1, 0, -1, 1, 0, 8];
const v = data.reduce((a, x) => a + x * x, 0) / data.length;
near(v, 8.5, 1e-9);
near(data.reduce((a, x) => a - 0.5 * Math.log(2 * Math.PI * v) - (x * x) / (2 * v), 0), -19.9, 0.05);
near(data.reduce((a, x) => a + Math.log(2 / (Math.PI * Math.sqrt(3))) - 2 * Math.log(1 + (x * x) / 3), 0), -16.5, 0.05);
const x = [1, 2, 3, 4, 5], y = x.map((k) => k ** 3);
const corr = (a, b) => { const ma = a.reduce((p, q) => p + q) / a.length, mb = b.reduce((p, q) => p + q) / b.length;
  let c = 0, sa = 0, sb = 0; a.forEach((q, i) => { c += (q - ma) * (b[i] - mb); sa += (q - ma) ** 2; sb += (b[i] - mb) ** 2; }); return c / Math.sqrt(sa * sb); };
near(corr(x, y), 0.943, 5e-4); near(corr([1, 2, 3, 4], [1, 3, 2, 4]), 0.8, 1e-9); near(10 / 21, 0.48, 5e-3);

// Independent assessment/answers.json structural & misconception-isolation verification
import { readFileSync as _rfs_E11 } from 'node:fs';
import _assert_E11 from 'node:assert/strict';
{
  const _tasks = JSON.parse(_rfs_E11(new URL('../assessment/tasks.json', import.meta.url), 'utf8'));
  const _ans = JSON.parse(_rfs_E11(new URL('../assessment/answers.json', import.meta.url), 'utf8'));
  _assert_E11.equal(_tasks.version, _ans.version, 'E11: tasks/answers version mismatch');
  for (const _task of _tasks.tasks || []) {
    const _rec = _ans.answers?.[_task.id];
    _assert_E11.ok(_rec, 'E11: missing answer for ' + _task.id);
    _assert_E11.ok((_rec.working || _rec.explanation || '').trim().length > 0, 'E11: empty working for ' + _task.id);
    for (const _f of _task.fields || []) {
      if (_f.type === 'text') continue;
      const _exp = _rec.fields?.[_f.name];
      _assert_E11.ok(_exp, 'E11: missing field key ' + _task.id + '.' + _f.name);
      if (_f.type === 'choice') {
        const _opts = (_f.options || []).map((o) => String(typeof o === 'object' ? o.value : o));
        _assert_E11.ok(_opts.includes(String(_exp.value)), 'E11: invalid choice key ' + _task.id + '.' + _f.name);
      } else {
        _assert_E11.ok(Number.isFinite(_exp.value), 'E11: non-finite key ' + _task.id + '.' + _f.name);
        const _tol = _f.type === 'integer' ? 0 : Number(_exp.tolerance ?? 1e-6);
        for (const _m of _exp.misconceptions || []) {
          const _mv = Number(_m.value);
          if (Number.isFinite(_mv)) {
            _assert_E11.ok(Math.abs(_mv - Number(_exp.value)) > _tol + 1e-9, 'E11: misconception overlaps tolerance in ' + _task.id + '.' + _f.name);
          }
        }
      }
    }
  }
}

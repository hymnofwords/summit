// Confirms lesson, lab and assessment figures.
import assert from 'node:assert/strict';
const near = (a, b, t = 6e-4) => assert.ok(Math.abs(a - b) < t, `${a} != ${b}`);
const step = (P, d) => d.map((_, j) => d.reduce((s, x, i) => s + x * P[i][j], 0));
const P = [[0.9, 0.1], [0.5, 0.5]];
let a = [1, 0], b = [0, 1];
const A = [], B = [];
for (let n = 1; n <= 10; n++) { a = step(P, a); b = step(P, b); A.push(a[0]); B.push(b[0]); }
[[0, 0.9], [1, 0.86], [2, 0.844], [9, 0.833]].forEach(([i, v]) => near(A[i], v));
[[0, 0.5], [1, 0.7], [2, 0.78], [9, 0.833]].forEach(([i, v]) => near(B[i], v));
const h = (i, N, p) => { const r = (1 - p) / p; return p === 0.5 ? i / N : (1 - r ** i) / (1 - r ** N); };
near(h(2, 4, 0.45), 0.401); near(h(10, 20, 0.45), 0.119); near(h(1, 3, 0.4), 0.2105);
const ruin = (p, n) => {
  let d = [0, 0, 1, 0, 0];
  for (let k = 0; k < n; k++) {
    const e = [d[0], 0, 0, 0, d[4]];
    for (let i = 1; i < 4; i++) { e[i + 1] += p * d[i]; e[i - 1] += (1 - p) * d[i]; }
    d = e;
  }
  return d[0];
};
near(ruin(0.45, 2), 0.3025); near(ruin(0.45, 4), 0.452); near(ruin(0.45, 200), 0.599); near(ruin(0.5, 4), 0.375);
const stop = (faces, rolls) => { let v = faces.reduce((s, x) => s + x) / faces.length;
  for (let k = 1; k < rolls; k++) v = faces.reduce((s, x) => s + Math.max(x, v), 0) / faces.length; return v; };
near(stop([1, 2, 3, 4, 5, 6], 2), 4.25); near(stop([1, 2, 3, 4, 5, 6], 3), 14 / 3); near(stop([1, 2, 3, 4], 2), 3);
let best = 0; for (let x = 1; x <= 6; x++) for (let y = 1; y <= 6; y++) for (let z = 1; z <= 6; z++) best += Math.max(x, y, z);
near(best / 216, 4.958);
near(step([[0.8, 0.2], [0.4, 0.6]], step([[0.8, 0.2], [0.4, 0.6]], [1, 0]))[0], 0.72, 1e-9);

// Independent assessment/answers.json structural & misconception-isolation verification
import { readFileSync as _rfs_E07 } from 'node:fs';
import _assert_E07 from 'node:assert/strict';
{
  const _tasks = JSON.parse(_rfs_E07(new URL('../assessment/tasks.json', import.meta.url), 'utf8'));
  const _ans = JSON.parse(_rfs_E07(new URL('../assessment/answers.json', import.meta.url), 'utf8'));
  _assert_E07.equal(_tasks.version, _ans.version, 'E07: tasks/answers version mismatch');
  for (const _task of _tasks.tasks || []) {
    const _rec = _ans.answers?.[_task.id];
    _assert_E07.ok(_rec, 'E07: missing answer for ' + _task.id);
    _assert_E07.ok((_rec.working || _rec.explanation || '').trim().length > 0, 'E07: empty working for ' + _task.id);
    for (const _f of _task.fields || []) {
      if (_f.type === 'text') continue;
      const _exp = _rec.fields?.[_f.name];
      _assert_E07.ok(_exp, 'E07: missing field key ' + _task.id + '.' + _f.name);
      if (_f.type === 'choice') {
        const _opts = (_f.options || []).map((o) => String(typeof o === 'object' ? o.value : o));
        _assert_E07.ok(_opts.includes(String(_exp.value)), 'E07: invalid choice key ' + _task.id + '.' + _f.name);
      } else {
        _assert_E07.ok(Number.isFinite(_exp.value), 'E07: non-finite key ' + _task.id + '.' + _f.name);
        const _tol = _f.type === 'integer' ? 0 : Number(_exp.tolerance ?? 1e-6);
        for (const _m of _exp.misconceptions || []) {
          const _mv = Number(_m.value);
          if (Number.isFinite(_mv)) {
            _assert_E07.ok(Math.abs(_mv - Number(_exp.value)) > _tol + 1e-9, 'E07: misconception overlaps tolerance in ' + _task.id + '.' + _f.name);
          }
        }
      }
    }
  }
}

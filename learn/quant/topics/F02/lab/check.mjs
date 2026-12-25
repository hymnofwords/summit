import assert from 'node:assert/strict';
let seed = 7;
const rnd = () => (seed = (seed * 16807) % 2147483647) / 2147483647;
const gauss = () => Math.sqrt(-2 * Math.log(rnd())) * Math.cos(2 * Math.PI * rnd());
function coverage(phi, n = 50, trials = 4000) {
  let hit = 0;
  for (let t = 0; t < trials; t++) {
    let x = gauss() / Math.sqrt(1 - phi * phi); const a = [];
    for (let i = 0; i < n; i++) { x = phi * x + gauss(); a.push(x); }
    const m = a.reduce((s, v) => s + v, 0) / n;
    const se = Math.sqrt(a.reduce((s, v) => s + (v - m) ** 2, 0) / (n - 1) / n);
    if (Math.abs(m) <= 1.96 * se) hit++;
  }
  return hit / trials;
}
const [a, b, c] = [coverage(0), coverage(0.5), coverage(0.8)];
assert.ok(a > 0.92 && a < 0.96, `${a}`); assert.ok(b > 0.68 && b < 0.76, `${b}`); assert.ok(c > 0.42 && c < 0.50, `${c}`);
assert.ok(Math.abs(0.7 ** 7 * 0.3 ** 3 - 0.00222) < 1e-5);

// Independent assessment/answers.json structural & misconception-isolation verification
import { readFileSync as _rfs_F02 } from 'node:fs';
import _assert_F02 from 'node:assert/strict';
{
  const _tasks = JSON.parse(_rfs_F02(new URL('../assessment/tasks.json', import.meta.url), 'utf8'));
  const _ans = JSON.parse(_rfs_F02(new URL('../assessment/answers.json', import.meta.url), 'utf8'));
  _assert_F02.equal(_tasks.version, _ans.version, 'F02: tasks/answers version mismatch');
  for (const _task of _tasks.tasks || []) {
    const _rec = _ans.answers?.[_task.id];
    _assert_F02.ok(_rec, 'F02: missing answer for ' + _task.id);
    _assert_F02.ok((_rec.working || _rec.explanation || '').trim().length > 0, 'F02: empty working for ' + _task.id);
    for (const _f of _task.fields || []) {
      if (_f.type === 'text') continue;
      const _exp = _rec.fields?.[_f.name];
      _assert_F02.ok(_exp, 'F02: missing field key ' + _task.id + '.' + _f.name);
      if (_f.type === 'choice') {
        const _opts = (_f.options || []).map((o) => String(typeof o === 'object' ? o.value : o));
        _assert_F02.ok(_opts.includes(String(_exp.value)), 'F02: invalid choice key ' + _task.id + '.' + _f.name);
      } else {
        _assert_F02.ok(Number.isFinite(_exp.value), 'F02: non-finite key ' + _task.id + '.' + _f.name);
        const _tol = _f.type === 'integer' ? 0 : Number(_exp.tolerance ?? 1e-6);
        for (const _m of _exp.misconceptions || []) {
          const _mv = Number(_m.value);
          if (Number.isFinite(_mv)) {
            _assert_F02.ok(Math.abs(_mv - Number(_exp.value)) > _tol + 1e-9, 'F02: misconception overlaps tolerance in ' + _task.id + '.' + _f.name);
          }
        }
      }
    }
  }
}

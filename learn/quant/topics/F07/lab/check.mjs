// Confirms lesson, lab and assessment figures.
import assert from 'node:assert/strict';
const near = (a, b, t = 6e-3) => assert.ok(Math.abs(a - b) < t, `${a} != ${b}`);
const ar = (s, m, beta, alpha = 0) => s.map((v, i) => v - alpha - beta * m[i]);
const sum = (a) => a.reduce((x, y) => x + y, 0);
const a = ar([1.1, 4.0, -0.9], [0.5, 1.0, -1.0], 1.2);
near(a[0], 0.5); near(a[1], 2.8); near(a[2], 0.3); near(sum(a), 3.6);
near(2 * Math.sqrt(3), 3.46); near((2 * Math.sqrt(3)) / 10, 0.35); near((2 * Math.sqrt(3)) / Math.sqrt(30), 0.63);
near(ar([-3], [-2.5], 0.8)[0], -1);
near(ar([-2], [1], 1.5, 0.1)[0], -3.6);
// lab question 2
const l = ar([0.2, 5.1, 1.3], [-0.5, 1.5, 1.0], 1.2);
near(l[0], 0.8); near(l[1], 3.3); near(l[2], 0.1); near(sum(l), 4.2);
// lab question 3: seeded placebo run. With beta 1.2 the abnormal return is just the noise.
let seed = 7;
const rand = () => (seed = (seed * 48271) % 2147483647) / 2147483647;
const gauss = () => Math.sqrt(-2 * Math.log(rand())) * Math.cos(2 * Math.PI * rand());
const noise = Array.from({ length: 500 }, () => 2 * gauss());
const runs = Array.from({ length: 1000 }, () => {
  let total = 0;
  for (let e = 0; e < 30; e++) { const d = 1 + Math.floor(rand() * 498); total += noise[d - 1] + noise[d] + noise[d + 1]; }
  return total / 30;
});
const centre = sum(runs) / runs.length;
near(centre, 0, 0.3);
near(Math.sqrt(sum(runs.map((v) => (v - centre) ** 2)) / runs.length), 0.63, 0.08);

// Independent assessment/answers.json structural & misconception-isolation verification
import { readFileSync as _rfs_F07 } from 'node:fs';
import _assert_F07 from 'node:assert/strict';
{
  const _tasks = JSON.parse(_rfs_F07(new URL('../assessment/tasks.json', import.meta.url), 'utf8'));
  const _ans = JSON.parse(_rfs_F07(new URL('../assessment/answers.json', import.meta.url), 'utf8'));
  _assert_F07.equal(_tasks.version, _ans.version, 'F07: tasks/answers version mismatch');
  for (const _task of _tasks.tasks || []) {
    const _rec = _ans.answers?.[_task.id];
    _assert_F07.ok(_rec, 'F07: missing answer for ' + _task.id);
    _assert_F07.ok((_rec.working || _rec.explanation || '').trim().length > 0, 'F07: empty working for ' + _task.id);
    for (const _f of _task.fields || []) {
      if (_f.type === 'text') continue;
      const _exp = _rec.fields?.[_f.name];
      _assert_F07.ok(_exp, 'F07: missing field key ' + _task.id + '.' + _f.name);
      if (_f.type === 'choice') {
        const _opts = (_f.options || []).map((o) => String(typeof o === 'object' ? o.value : o));
        _assert_F07.ok(_opts.includes(String(_exp.value)), 'F07: invalid choice key ' + _task.id + '.' + _f.name);
      } else {
        _assert_F07.ok(Number.isFinite(_exp.value), 'F07: non-finite key ' + _task.id + '.' + _f.name);
        const _tol = _f.type === 'integer' ? 0 : Number(_exp.tolerance ?? 1e-6);
        for (const _m of _exp.misconceptions || []) {
          const _mv = Number(_m.value);
          if (Number.isFinite(_mv)) {
            _assert_F07.ok(Math.abs(_mv - Number(_exp.value)) > _tol + 1e-9, 'F07: misconception overlaps tolerance in ' + _task.id + '.' + _f.name);
          }
        }
      }
    }
  }
}

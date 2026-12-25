// Confirms lesson and assessment figures.
import assert from 'node:assert/strict';
const near = (a, b, t = 0.006) => assert.ok(Math.abs(a - b) < t, `${a} != ${b}`);
near(0.5 / 1.25, 0.4); near(2 / 5, 0.4);
near(10 + 0.8 * 5, 14); near(10 + 0.64 * 5, 13.2); near(10 + 0.512 * 5, 12.56);
const l1 = 0.3 * 14 + 0.7 * 10; near(l1, 11.2); near(0.3 * 8 + 0.7 * l1, 10.24);
near(0.3 * 0.49, 0.147); near(-1 / (1 + 1), -0.5);
const d = [-2, 0, 2, 0, 0]; const g = (k) => d.slice(k).reduce((s, v, i) => s + v * d[i], 0);
near(g(1) / g(0), 0); near(g(2) / g(0), -0.5);
near(20 + 0.5 * (26 - 20), 23); near(20 + 0.25 * 6, 21.5); near(-0.4 / 1.16, -0.345, 1e-3);
// Step 3 over-differencing identity: stationary AR(1) phi=0.6 -> diff lag-1 acf = (phi-1)/2 = -0.20
near((0.6 - 1) / 2, -0.20, 1e-9);
// ETS additive vs multiplicative update at level 10, y=14, alpha=0.3
near(10 + 0.3 * (14 - 10), 11.2, 1e-9);
near(10 * (1 + 0.3 * ((14 - 10) / 10)), 11.2, 1e-9);
console.log('I04 lab check PASS');

// Independent assessment/answers.json structural & misconception-isolation verification
import { readFileSync as _rfs_I04 } from 'node:fs';
import _assert_I04 from 'node:assert/strict';
{
  const _tasks = JSON.parse(_rfs_I04(new URL('../assessment/tasks.json', import.meta.url), 'utf8'));
  const _ans = JSON.parse(_rfs_I04(new URL('../assessment/answers.json', import.meta.url), 'utf8'));
  _assert_I04.equal(_tasks.version, _ans.version, 'I04: tasks/answers version mismatch');
  for (const _task of _tasks.tasks || []) {
    const _rec = _ans.answers?.[_task.id];
    _assert_I04.ok(_rec, 'I04: missing answer for ' + _task.id);
    _assert_I04.ok((_rec.working || _rec.explanation || '').trim().length > 0, 'I04: empty working for ' + _task.id);
    for (const _f of _task.fields || []) {
      if (_f.type === 'text') continue;
      const _exp = _rec.fields?.[_f.name];
      _assert_I04.ok(_exp, 'I04: missing field key ' + _task.id + '.' + _f.name);
      if (_f.type === 'choice') {
        const _opts = (_f.options || []).map((o) => String(typeof o === 'object' ? o.value : o));
        _assert_I04.ok(_opts.includes(String(_exp.value)), 'I04: invalid choice key ' + _task.id + '.' + _f.name);
      } else {
        _assert_I04.ok(Number.isFinite(_exp.value), 'I04: non-finite key ' + _task.id + '.' + _f.name);
        const _tol = _f.type === 'integer' ? 0 : Number(_exp.tolerance ?? 1e-6);
        for (const _m of _exp.misconceptions || []) {
          const _mv = Number(_m.value);
          if (Number.isFinite(_mv)) {
            _assert_I04.ok(Math.abs(_mv - Number(_exp.value)) > _tol + 1e-9, 'I04: misconception overlaps tolerance in ' + _task.id + '.' + _f.name);
          }
        }
      }
    }
  }
}

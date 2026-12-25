// Confirms lesson figures and the scaling claims with a seeded simulation.
import assert from 'node:assert/strict';
const near = (a, b, t) => assert.ok(Math.abs(a - b) < t, `${a} != ${b}`);
near(0.2 / Math.sqrt(252), 0.0126, 1e-4); near(0.2 / Math.sqrt(52), 0.0277, 1e-4);
near(Math.sqrt(200 / Math.PI), 7.98, 0.01); near(Math.sqrt(20000 / Math.PI), 79.79, 0.01);
near((2 * 0.2 / 0.08) ** 2, 25, 1e-9);
let s = 12345;
const u = () => { s = (s * 48271) % 2147483647; return s / 2147483647; };
const z = () => Math.sqrt(-2 * Math.log(u())) * Math.cos(2 * Math.PI * u());
const n = 4096, inc = Array.from({ length: n }, () => z() / Math.sqrt(n));
near(inc.reduce((a, x) => a + x * x, 0), 1, 0.1);
near(inc.reduce((a, x) => a + Math.abs(x), 0), Math.sqrt(2 * n / Math.PI), 2);

// Independent assessment/answers.json structural & misconception-isolation verification
import { readFileSync as _rfs_M01 } from 'node:fs';
import _assert_M01 from 'node:assert/strict';
{
  const _tasks = JSON.parse(_rfs_M01(new URL('../assessment/tasks.json', import.meta.url), 'utf8'));
  const _ans = JSON.parse(_rfs_M01(new URL('../assessment/answers.json', import.meta.url), 'utf8'));
  _assert_M01.equal(_tasks.version, _ans.version, 'M01: tasks/answers version mismatch');
  for (const _task of _tasks.tasks || []) {
    const _rec = _ans.answers?.[_task.id];
    _assert_M01.ok(_rec, 'M01: missing answer for ' + _task.id);
    _assert_M01.ok((_rec.working || _rec.explanation || '').trim().length > 0, 'M01: empty working for ' + _task.id);
    for (const _f of _task.fields || []) {
      if (_f.type === 'text') continue;
      const _exp = _rec.fields?.[_f.name];
      _assert_M01.ok(_exp, 'M01: missing field key ' + _task.id + '.' + _f.name);
      if (_f.type === 'choice') {
        const _opts = (_f.options || []).map((o) => String(typeof o === 'object' ? o.value : o));
        _assert_M01.ok(_opts.includes(String(_exp.value)), 'M01: invalid choice key ' + _task.id + '.' + _f.name);
      } else {
        _assert_M01.ok(Number.isFinite(_exp.value), 'M01: non-finite key ' + _task.id + '.' + _f.name);
        const _tol = _f.type === 'integer' ? 0 : Number(_exp.tolerance ?? 1e-6);
        for (const _m of _exp.misconceptions || []) {
          const _mv = Number(_m.value);
          if (Number.isFinite(_mv)) {
            _assert_M01.ok(Math.abs(_mv - Number(_exp.value)) > _tol + 1e-9, 'M01: misconception overlaps tolerance in ' + _task.id + '.' + _f.name);
          }
        }
      }
    }
  }
}

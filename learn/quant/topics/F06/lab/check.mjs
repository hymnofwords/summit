// Runs the lab and confirms lesson and assessment figures.
import assert from 'node:assert/strict';
const near = (a, b, t = 6e-3) => assert.ok(Math.abs(a - b) < t, `${a} != ${b}`);
const sig = (z) => 1 / (1 + Math.exp(-z));
let s = 99;
const u = () => { s = (s + 0x6D2B79F5) | 0; let t = Math.imul(s ^ (s >>> 15), 1 | s); t ^= t + Math.imul(t ^ (t >>> 7), 61 | t); return ((t ^ (t >>> 14)) >>> 0) / 4294967296; };
const data = Array.from({ length: 4000 }, () => { const x = 2 * u(); return [x, u() < sig(1 - 2 * x) ? 1 : 0]; });
const train = data.slice(0, 3000), test = data.slice(3000);
let a = 0, b = 0;
for (let k = 0; k < 3000; k++) {
  let ga = 0, gb = 0;
  for (const [x, y] of train) { const e = sig(a + b * x) - y; ga += e; gb += e * x; }
  a -= (1.5 * ga) / 3000; b -= (1.5 * gb) / 3000;
}
near(a, 1, 0.25); near(b, -2, 0.25);
const rate = train.reduce((t, [, y]) => t + y, 0) / 3000;
const brier = (f) => test.reduce((t, [x, y]) => t + (f(x) - y) ** 2, 0) / 1000;
const ll = (f) => -test.reduce((t, [x, y]) => t + Math.log(y ? f(x) : 1 - f(x)), 0) / 1000;
assert.ok(brier((x) => sig(a + b * x)) < brier(() => rate));
assert.ok(ll((x) => sig(a + b * x)) < ll(() => rate));
near(sig(-1), 0.27); near(sig(1), 0.73); near(Math.exp(2), 7.39); near(1 + Math.log(9) / 2, 2.1);
near(0.1 * 0.81 + 0.9 * 0.01, 0.09, 1e-9); near(-(0.1 * Math.log(0.1) + 0.9 * Math.log(0.9)), 0.325, 5e-4);
near(-Math.log(0.001), 6.9, 0.01); near(12 * 0.8 - 10, -0.4, 1e-9);
near((0.01 + 0.04) / 2, 0.025, 1e-9);

// Independent assessment/answers.json structural & misconception-isolation verification
import { readFileSync as _rfs_F06 } from 'node:fs';
import _assert_F06 from 'node:assert/strict';
{
  const _tasks = JSON.parse(_rfs_F06(new URL('../assessment/tasks.json', import.meta.url), 'utf8'));
  const _ans = JSON.parse(_rfs_F06(new URL('../assessment/answers.json', import.meta.url), 'utf8'));
  _assert_F06.equal(_tasks.version, _ans.version, 'F06: tasks/answers version mismatch');
  for (const _task of _tasks.tasks || []) {
    const _rec = _ans.answers?.[_task.id];
    _assert_F06.ok(_rec, 'F06: missing answer for ' + _task.id);
    _assert_F06.ok((_rec.working || _rec.explanation || '').trim().length > 0, 'F06: empty working for ' + _task.id);
    for (const _f of _task.fields || []) {
      if (_f.type === 'text') continue;
      const _exp = _rec.fields?.[_f.name];
      _assert_F06.ok(_exp, 'F06: missing field key ' + _task.id + '.' + _f.name);
      if (_f.type === 'choice') {
        const _opts = (_f.options || []).map((o) => String(typeof o === 'object' ? o.value : o));
        _assert_F06.ok(_opts.includes(String(_exp.value)), 'F06: invalid choice key ' + _task.id + '.' + _f.name);
      } else {
        _assert_F06.ok(Number.isFinite(_exp.value), 'F06: non-finite key ' + _task.id + '.' + _f.name);
        const _tol = _f.type === 'integer' ? 0 : Number(_exp.tolerance ?? 1e-6);
        for (const _m of _exp.misconceptions || []) {
          const _mv = Number(_m.value);
          if (Number.isFinite(_mv)) {
            _assert_F06.ok(Math.abs(_mv - Number(_exp.value)) > _tol + 1e-9, 'F06: misconception overlaps tolerance in ' + _task.id + '.' + _f.name);
          }
        }
      }
    }
  }
}

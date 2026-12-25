// Confirms lesson figures and the attenuation effect in the lab.
import assert from 'node:assert/strict';
const near = (a, b, t = 6e-3) => assert.ok(Math.abs(a - b) < t, `${a} != ${b}`);
near(Math.sqrt(0.64 * 100 + 0.04 * 400), 8.94); near(3 + 1.5 * 6, 12, 1e-9); near(2 + 0.6 * 5, 5, 1e-9);
near(0.04 / Math.sqrt(240) * 100, 0.258, 5e-4); near(0.5 / (4 / Math.sqrt(240)), 1.94);
const m = [0.8, 1.1], price = (x) => 0.5 * (m[0] * x[0] + m[1] * x[1]);
near(price([100, 100]), 95, 1e-9); near(price([130, 80]), 96, 1e-9); near(price([80, 130]), 103.5, 1e-9);
near(100 / 95, 1.053, 5e-4); near(105 / 96, 1.094, 5e-4); near(105 / 103.5, 1.0145, 5e-4);
near(6 / Math.sqrt(240), 0.387, 5e-4);
let s = 7;
const u = () => { s = (s + 0x6D2B79F5) | 0; let t = Math.imul(s ^ (s >>> 15), 1 | s); t ^= t + Math.imul(t ^ (t >>> 7), 61 | t); return ((t ^ (t >>> 14)) >>> 0) / 4294967296; };
const z = () => Math.sqrt(-2 * Math.log(1 - u())) * Math.cos(2 * Math.PI * u());
const mean = (a) => a.reduce((x, y) => x + y) / a.length;
const slope = (x, y) => { const mx = mean(x), my = mean(y); let c = 0, v = 0; x.forEach((a, i) => { c += (a - mx) * (y[i] - my); v += (a - mx) ** 2; }); return c / v; };
let trueSum = 0, estSum = 0;
for (let r = 0; r < 200; r++) {
  const mkt = Array.from({ length: 240 }, () => 0.5 + 4 * z());
  const betas = Array.from({ length: 20 }, (_, i) => 0.5 + i / 19);
  const rets = betas.map((b) => mkt.map((f) => b * f + 6 * z()));
  const avg = rets.map(mean), est = rets.map((y) => slope(mkt, y));
  trueSum += slope(betas, avg) - mean(mkt); estSum += slope(est, avg) - mean(mkt);
}
assert.ok(estSum / 200 < trueSum / 200, 'estimated betas should flatten the slope on average');

// Independent assessment/answers.json structural & misconception-isolation verification
import { readFileSync as _rfs_F08 } from 'node:fs';
import _assert_F08 from 'node:assert/strict';
{
  const _tasks = JSON.parse(_rfs_F08(new URL('../assessment/tasks.json', import.meta.url), 'utf8'));
  const _ans = JSON.parse(_rfs_F08(new URL('../assessment/answers.json', import.meta.url), 'utf8'));
  _assert_F08.equal(_tasks.version, _ans.version, 'F08: tasks/answers version mismatch');
  for (const _task of _tasks.tasks || []) {
    const _rec = _ans.answers?.[_task.id];
    _assert_F08.ok(_rec, 'F08: missing answer for ' + _task.id);
    _assert_F08.ok((_rec.working || _rec.explanation || '').trim().length > 0, 'F08: empty working for ' + _task.id);
    for (const _f of _task.fields || []) {
      if (_f.type === 'text') continue;
      const _exp = _rec.fields?.[_f.name];
      _assert_F08.ok(_exp, 'F08: missing field key ' + _task.id + '.' + _f.name);
      if (_f.type === 'choice') {
        const _opts = (_f.options || []).map((o) => String(typeof o === 'object' ? o.value : o));
        _assert_F08.ok(_opts.includes(String(_exp.value)), 'F08: invalid choice key ' + _task.id + '.' + _f.name);
      } else {
        _assert_F08.ok(Number.isFinite(_exp.value), 'F08: non-finite key ' + _task.id + '.' + _f.name);
        const _tol = _f.type === 'integer' ? 0 : Number(_exp.tolerance ?? 1e-6);
        for (const _m of _exp.misconceptions || []) {
          const _mv = Number(_m.value);
          if (Number.isFinite(_mv)) {
            _assert_F08.ok(Math.abs(_mv - Number(_exp.value)) > _tol + 1e-9, 'F08: misconception overlaps tolerance in ' + _task.id + '.' + _f.name);
          }
        }
      }
    }
  }
}

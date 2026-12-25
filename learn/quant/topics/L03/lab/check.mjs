let seed = 11;
const rnd = () => (seed = (seed * 16807) % 2147483647) / 2147483647;
const gauss = () => Math.sqrt(-2 * Math.log(rnd())) * Math.cos(2 * Math.PI * rnd());
const path = (drifts) => { let p = 100; return drifts.map((d) => (p += d + 0.5 * gauss())); };
const trend = path([...Array(150).fill(0.3), -12, ...Array(100).fill(-0.3)]);
const chop = path(Array.from({ length: 250 }, (_, i) => (Math.floor(i / 8) % 2 ? -1.2 : 1.2)));
const ema = (x, span) => { const a = 2 / (span + 1); let m = x[0]; return x.map((v) => (m += a * (v - m))); };
const sig = (x, f, s) => { const a = ema(x, f), b = ema(x, s); return x.map((_, i) => (a[i] - b[i])); };
const clip = (v) => Math.max(-2, Math.min(2, v));
const rules = {
  '05 slow long-only': (x) => sig(x, 16, 64).map((d) => (d > 0 ? 1 : 0)),
  '06 slow symmetric': (x) => sig(x, 16, 64).map((d) => (d > 0 ? 1 : -1)),
  '07 strength': (x) => sig(x, 16, 64).map((d) => clip(d / 4)),
  '08 fast': (x) => sig(x, 4, 16).map((d) => clip(d / 1.5)),
  '09 blend': (x) => { const a = rules['07 strength'](x), b = rules['08 fast'](x); return a.map((v, i) => (v + b[i]) / 2); },
};
const run = (cost) => Object.fromEntries(Object.entries(rules).map(([k, r]) => [k, [trend, chop].map((x) => {
  const pos = r(x); let gross = 0, turn = 0, size = 0;
  for (let i = 1; i < x.length; i++) { const held = i >= 2 ? pos[i - 1] : 0; gross += held * (x[i] - x[i - 1]); turn += Math.abs(pos[i] - pos[i - 1]); size += Math.abs(held); }
  return { gross: +gross.toFixed(1), turn: +turn.toFixed(1), net: +(gross - cost * turn).toFixed(1), size: +(size / (x.length - 1)).toFixed(2) };
})]));

import assert from 'node:assert/strict';
const r = run(0.5), free = run(0);
assert.equal(r['05 slow long-only'][0].net, 26.1);
assert.equal(r['06 slow symmetric'][0].net, 46.7);
assert.equal(r['07 strength'][0].net, 53.1);
assert.equal(r['08 fast'][0].net, 55.3);
assert.equal(r['09 blend'][0].net, 54.7);
assert.equal(r['06 slow symmetric'][1].net, -82.1);
assert.equal(r['08 fast'][1].net, -158);
assert.equal(r['09 blend'][1].net, -101.9);
assert.ok(free['08 fast'][1].gross > free['08 fast'][1].net - 1e-9);
const two = run(1);
assert.equal(two['08 fast'][0].net, 43.7);
assert.equal(two['08 fast'][1].net, -207.5);
const per = (k, j) => r[k][j].net / r[k][j].size;
assert.ok(per('05 slow long-only', 1) < per('06 slow symmetric', 1));
assert.ok(Math.abs(per('09 blend', 0) - 49) < 1 && Math.abs(per('05 slow long-only', 0) - 40) < 1);
// lesson numbers
const p = [100, 100, 101, 103, 106, 108, 107, 104, 101, 99];
const mean = (n, i) => p.slice(i - n + 1, i + 1).reduce((a, b) => a + b, 0) / n;
assert.ok(Math.abs(mean(2, 7) - mean(5, 7) + 0.1) < 1e-9);
assert.ok(Math.abs(mean(2, 5) - mean(5, 5) - 3.4) < 1e-9);

// Independent assessment/answers.json structural & misconception-isolation verification
import { readFileSync as _rfs_L03 } from 'node:fs';
import _assert_L03 from 'node:assert/strict';
{
  const _tasks = JSON.parse(_rfs_L03(new URL('../assessment/tasks.json', import.meta.url), 'utf8'));
  const _ans = JSON.parse(_rfs_L03(new URL('../assessment/answers.json', import.meta.url), 'utf8'));
  _assert_L03.equal(_tasks.version, _ans.version, 'L03: tasks/answers version mismatch');
  for (const _task of _tasks.tasks || []) {
    const _rec = _ans.answers?.[_task.id];
    _assert_L03.ok(_rec, 'L03: missing answer for ' + _task.id);
    _assert_L03.ok((_rec.working || _rec.explanation || '').trim().length > 0, 'L03: empty working for ' + _task.id);
    for (const _f of _task.fields || []) {
      if (_f.type === 'text') continue;
      const _exp = _rec.fields?.[_f.name];
      _assert_L03.ok(_exp, 'L03: missing field key ' + _task.id + '.' + _f.name);
      if (_f.type === 'choice') {
        const _opts = (_f.options || []).map((o) => String(typeof o === 'object' ? o.value : o));
        _assert_L03.ok(_opts.includes(String(_exp.value)), 'L03: invalid choice key ' + _task.id + '.' + _f.name);
      } else {
        _assert_L03.ok(Number.isFinite(_exp.value), 'L03: non-finite key ' + _task.id + '.' + _f.name);
        const _tol = _f.type === 'integer' ? 0 : Number(_exp.tolerance ?? 1e-6);
        for (const _m of _exp.misconceptions || []) {
          const _mv = Number(_m.value);
          if (Number.isFinite(_mv)) {
            _assert_L03.ok(Math.abs(_mv - Number(_exp.value)) > _tol + 1e-9, 'L03: misconception overlaps tolerance in ' + _task.id + '.' + _f.name);
          }
        }
      }
    }
  }
}

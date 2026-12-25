import assert from 'node:assert/strict';
const close = (a, b, t = 0.006) => assert.ok(Math.abs(a - b) <= t, `${a} != ${b}`);
const cashVol = (price, vol, mult, fx) => price * vol * mult * fx;
const budget = (capital, target) => (capital * target) / 16;

// lessons
close(cashVol(400, 0.015, 50, 0.8), 240);
close(cashVol(400, 0.015, 250, 0.8), 1200);
close(cashVol(120, 0.0025, 1000, 0.8), 240);
close(cashVol(2000, 0.01, 10, 1), 200);
close(budget(100000, 0.16), 1000);
close(1000 / 240, 4.17); close(500 / 240, 2.08); close(100 / 240, 0.42);
close((1000 / 240) * 16000, 66667, 1); close((1000 / 240) * 96000, 400000, 1);
close(240 * 16 / 0.16, 24000);
assert.equal(Math.floor(25000 / 1500), 16);
assert.equal(Math.trunc(-4.6), -4); assert.equal(Math.floor(-4.6), -5);
close(64000 + 32000, 96000); close(4 * 1500 + 2 * 1200, 8400);
close(64000 * 0.1 + 32000 * 0.1, 9600);
close(Math.hypot(1000, 1000), 1414, 1);
close(Math.sqrt(252), 15.9, 0.03);

// lab: [forecast, price, vol, mult, fx, age, margin]
const rows = {
  metal: [10, 180, 0.012, 250, 0.8, 0, 3000], metal_big: [10, 180, 0.012, 500, 0.8, 0, 6000],
  energy: [-15, 62, 0.022, 100, 0.8, 1, 900], stuck: [10, 95, 0, 1000, 1, 0, 2000],
  asia: [8, 30000, 0.011, 100, 0.0052, 5, 1500], rates: [20, 98, 0.0003, 2500, 0.85, 0, 400],
  giant: [5, 15000, 0.014, 50, 1, 0, 45000],
};
function size([f, price, vol, mult, fx, age, margin], capital) {
  if (age > 1) return ['STALE_FX'];
  if (!(vol > 0)) return ['NO_RISK'];
  const one = price * mult * fx;
  const risk = (Math.abs(f) / 10) * budget(capital, 0.12) / cashVol(price, vol, mult, fx);
  const allowed = Math.min(risk, (3 * capital) / one, (0.25 * capital) / margin);
  const n = Math.trunc(Math.sign(f) * (allowed + 1e-9));
  return [n === 0 ? 'TOO_SMALL' : allowed < risk ? 'CAPPED' : 'OK', n, n * one, Math.abs(n) * margin];
}
const run = (c) => Object.fromEntries(Object.entries(rows).map(([k, r]) => [k, size(r, c)]));
const big = run(250000);
assert.deepEqual(Object.values(big).map((r) => r[1] ?? r[0]), [4, 2, -25, 'NO_RISK', 'STALE_FX', 3, 0]);
assert.equal(big.rates[0], 'CAPPED'); assert.equal(big.giant[0], 'TOO_SMALL');
const totals = (o) => Object.values(o).filter((r) => r.length > 1)
  .reduce(([g, n, m], r) => [g + Math.abs(r[2]), n + r[2], m + r[3]], [0, 0, 0]);
totals(big).forEach((v, i) => close(v, [1036750, 788750, 47700][i], 0.5));
const small = run(25000);
assert.deepEqual(Object.values(small).map((r) => r[1] ?? r[0]), [0, 0, -2, 'NO_RISK', 'STALE_FX', 0, 0]);
totals(small).forEach((v, i) => close(v, [9920, -9920, 1800][i], 0.5));

// assessment
const d = budget(2000000, 0.2);
close(cashVol(75, 0.02, 1000, 0.9), 1350); close(0.5 * d / 1350, 9.26); close(0.5 * d / 135, 92.59);
close(9 * 1350, 12150); close(92 * 135, 12420);
close(150000 + 200000, 350000); close(-50000 / 175000, -0.29);
close(3 * 4000 + 5 * 2500, 24500); close(24500 / 175000, 0.14);
close(0.2 / (0.005 * 16), 2.5); close(2.5 * 0.04, 0.1); close(0.2 / 16, 0.0125);

// Independent assessment/answers.json structural & misconception-isolation verification
import { readFileSync as _rfs_J01 } from 'node:fs';
import _assert_J01 from 'node:assert/strict';
{
  const _tasks = JSON.parse(_rfs_J01(new URL('../assessment/tasks.json', import.meta.url), 'utf8'));
  const _ans = JSON.parse(_rfs_J01(new URL('../assessment/answers.json', import.meta.url), 'utf8'));
  _assert_J01.equal(_tasks.version, _ans.version, 'J01: tasks/answers version mismatch');
  for (const _task of _tasks.tasks || []) {
    const _rec = _ans.answers?.[_task.id];
    _assert_J01.ok(_rec, 'J01: missing answer for ' + _task.id);
    _assert_J01.ok((_rec.working || _rec.explanation || '').trim().length > 0, 'J01: empty working for ' + _task.id);
    for (const _f of _task.fields || []) {
      if (_f.type === 'text') continue;
      const _exp = _rec.fields?.[_f.name];
      _assert_J01.ok(_exp, 'J01: missing field key ' + _task.id + '.' + _f.name);
      if (_f.type === 'choice') {
        const _opts = (_f.options || []).map((o) => String(typeof o === 'object' ? o.value : o));
        _assert_J01.ok(_opts.includes(String(_exp.value)), 'J01: invalid choice key ' + _task.id + '.' + _f.name);
      } else {
        _assert_J01.ok(Number.isFinite(_exp.value), 'J01: non-finite key ' + _task.id + '.' + _f.name);
        const _tol = _f.type === 'integer' ? 0 : Number(_exp.tolerance ?? 1e-6);
        for (const _m of _exp.misconceptions || []) {
          const _mv = Number(_m.value);
          if (Number.isFinite(_mv)) {
            _assert_J01.ok(Math.abs(_mv - Number(_exp.value)) > _tol + 1e-9, 'J01: misconception overlaps tolerance in ' + _task.id + '.' + _f.name);
          }
        }
      }
    }
  }
}

import assert from 'node:assert/strict';

// A leg is [type, strike, qty, price]. type: 'C' call, 'P' put, 'S' share. qty > 0 bought, < 0 sold.
const two = (x) => Math.round(x * 100) / 100 + 0;
const worth = (type, k, s) => type === 'C' ? Math.max(s - k, 0) : type === 'P' ? Math.max(k - s, 0) : s;
const profit = (legs, s) => two(legs.reduce((t, [type, k, q, price]) => t + q * (worth(type, k, s) - price), 0));

function analyse(legs) {
  const kinks = [...new Set(legs.filter(([t]) => t !== 'S').map(([, k]) => k))].sort((a, b) => a - b);
  const xs = [0, ...kinks];
  const ys = xs.map((x) => profit(legs, x));
  // Slope above the highest strike: calls and shares move, puts are dead.
  const slope = legs.reduce((t, [type, , q]) => t + (type === 'P' ? 0 : q), 0);
  const points = [];
  const flats = [];
  for (let i = 0; i < xs.length; i++) {
    if (ys[i] === 0) points.push(xs[i]);
    const a = ys[i];
    const b = ys[i + 1];
    if (b === undefined) {
      if (slope !== 0 && a !== 0 && a / slope < 0) points.push(two(xs[i] - a / slope));
      if (slope === 0 && a === 0) flats.push([xs[i], Infinity]);
    } else if (a === 0 && b === 0) flats.push([xs[i], xs[i + 1]]);
    else if (a * b < 0) points.push(two(xs[i] - a * (xs[i + 1] - xs[i]) / (b - a)));
  }
  // Drop points that belong to a flat zero stretch; the stretch reports them.
  const breakEvens = [...new Set(points)].filter((p) => !flats.some(([lo, hi]) => p >= lo && p <= hi));
  return {
    kinks,
    lowSlope: legs.reduce((t, [type, , q]) => t + (type === 'P' ? -q : type === 'S' ? q : 0), 0),
    highSlope: slope,
    breakEvens,
    flats,
    max: slope > 0 ? 'unlimited' : Math.max(...ys),
    min: slope < 0 ? 'unlimited' : Math.min(...ys)
  };
}

const positions = {
  A: [['C', 200, 1, 9], ['C', 220, -1, 3]],
  B: [['P', 190, -1, 5.5], ['C', 210, -1, 4.5]],
  C: [['C', 200, 1, 9], ['C', 210, -2, 5.5]],
  D: [['S', 0, 1, 200], ['P', 190, 1, 5.5], ['C', 215, -1, 3.2]],
  E: [['P', 190, -1, 4.5], ['C', 210, 1, 4.5]],
  F: [['C', 200, 1, 9], ['C', 210, -2, 5.5], ['C', 230, 2, 1.5]]
};
const got = Object.fromEntries(Object.entries(positions).map(([n, legs]) => [n, analyse(legs)]));
console.log(JSON.stringify(got, (k, v) => v === Infinity ? 'inf' : v));

// Independent check: a fine grid must change sign exactly where the engine says.
for (const [name, legs] of Object.entries(positions)) {
  for (const x of got[name].breakEvens) assert.ok(Math.abs(profit(legs, x)) < 0.011, `${name} at ${x}`);
  let changes = 0;
  let last = 0;
  for (let i = 0; i <= 50000; i++) {
    const sign = Math.sign(profit(legs, i / 100));
    if (sign && last && sign !== last) changes++;
    if (sign) last = sign;
  }
  assert.ok(changes <= got[name].breakEvens.length + got[name].flats.length, name);
  assert.ok(changes >= got[name].breakEvens.length, name);
}

export { analyse };

// Independent assessment/answers.json structural & misconception-isolation verification
import { readFileSync as _rfs_N03 } from 'node:fs';
import _assert_N03 from 'node:assert/strict';
{
  const _tasks = JSON.parse(_rfs_N03(new URL('../assessment/tasks.json', import.meta.url), 'utf8'));
  const _ans = JSON.parse(_rfs_N03(new URL('../assessment/answers.json', import.meta.url), 'utf8'));
  _assert_N03.equal(_tasks.version, _ans.version, 'N03: tasks/answers version mismatch');
  for (const _task of _tasks.tasks || []) {
    const _rec = _ans.answers?.[_task.id];
    _assert_N03.ok(_rec, 'N03: missing answer for ' + _task.id);
    _assert_N03.ok((_rec.working || _rec.explanation || '').trim().length > 0, 'N03: empty working for ' + _task.id);
    for (const _f of _task.fields || []) {
      if (_f.type === 'text') continue;
      const _exp = _rec.fields?.[_f.name];
      _assert_N03.ok(_exp, 'N03: missing field key ' + _task.id + '.' + _f.name);
      if (_f.type === 'choice') {
        const _opts = (_f.options || []).map((o) => String(typeof o === 'object' ? o.value : o));
        _assert_N03.ok(_opts.includes(String(_exp.value)), 'N03: invalid choice key ' + _task.id + '.' + _f.name);
      } else {
        _assert_N03.ok(Number.isFinite(_exp.value), 'N03: non-finite key ' + _task.id + '.' + _f.name);
        const _tol = _f.type === 'integer' ? 0 : Number(_exp.tolerance ?? 1e-6);
        for (const _m of _exp.misconceptions || []) {
          const _mv = Number(_m.value);
          if (Number.isFinite(_mv)) {
            _assert_N03.ok(Math.abs(_mv - Number(_exp.value)) > _tol + 1e-9, 'N03: misconception overlaps tolerance in ' + _task.id + '.' + _f.name);
          }
        }
      }
    }
  }
}

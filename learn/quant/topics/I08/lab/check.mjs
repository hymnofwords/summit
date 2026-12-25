import assert from 'node:assert/strict';

const near = (a, b, tol = 0.0006) => assert.ok(Math.abs(a - b) <= tol, `${a} != ${b}`);
const sum = (a) => a.reduce((s, v) => s + v, 0);
const rms = (a) => Math.sqrt(sum(a.map((v) => v * v)) / a.length);
const ols = (x, y) => sum(x.map((v, i) => v * y[i])) / sum(x.map((v) => v * v));

function data(seed = 7, n = 600) {
  let s = seed;
  const u = () => (s = (s * 48271) % 2147483647) / 2147483647;
  const z = () => Math.sqrt(-2 * Math.log(u())) * Math.cos(2 * Math.PI * u());
  let beta = 1.2;
  const xs = [], ys = [], bs = [];
  for (let t = 0; t < n; t++) {
    beta += 0.03 * z();
    const x = z();
    xs.push(x); bs.push(beta); ys.push(beta * x + 1.5 * z());
  }
  return { xs, ys, bs };
}

// scalar filter; keeps [predicted x, predicted P, x, P, surprise, S, K] per step
function filter(ys, H, F, Q, R, x, P) {
  return ys.map((y, t) => {
    const a = F * x, Pp = F * F * P + Q, S = H[t] * H[t] * Pp + R, K = (Pp * H[t]) / S, e = y - H[t] * a;
    x = a + K * e; P = (1 - K * H[t]) * Pp;
    return { a, Pp, x, P, e, S, K };
  });
}
function smooth(f, F) {
  const s = f.map((r) => r.x), v = f.map((r) => r.P);
  for (let t = f.length - 2; t >= 0; t--) {
    const C = (f[t].P * F) / f[t + 1].Pp;
    s[t] += C * (s[t + 1] - f[t + 1].a);
    v[t] += C * C * (v[t + 1] - f[t + 1].Pp);
  }
  return s;
}

// lessons 3 and 4
const three = filter([104, 99, 103], [1, 1, 1], 1, 1, 4, 100, 3);
[102, 100.71, 101.64].forEach((v, i) => near(three[i].x, v, 0.005));
[2, 1.71, 1.62].forEach((v, i) => near(three[i].P, v, 0.005));
const sm = smooth(three, 1);
near(sm[1], 101.3, 0.005); near(sm[0], 101.53, 0.005);
const Ps = (1 + Math.sqrt(17)) / 2;
near(Ps / (Ps + 4), 0.39);
for (const [q, k] of [[0.01, 0.05], [100, 0.96]]) {
  const p = (q + Math.sqrt(q * q + 16 * q)) / 2;
  near(p / (p + 4), k, 0.005);
}
// lesson 2
let p = 2;
for (const v of [2.28, 2.46, 2.57]) { p = 0.64 * p + 1; near(p, v, 0.005); }
near(1 / (1 - 0.64), 2.78, 0.005);
// lesson 5
const two = filter([3, 1], [2, 0.1], 1, 0.01, 1, 1, 0.04);
near(two[0].x, 1.083); near(two[1].x, 1.088); near(two[1].P, 0.052);
near(3 - two[0].x * 2, 0.833);

// lesson 3 diagnostics: wrong Q shows up in the surprises
{
  const { ys } = data(3, 4000); // reuse the noise stream for a local level series
  let level = 0, s = 99;
  const u = () => (s = (s * 48271) % 2147483647) / 2147483647;
  const z = () => Math.sqrt(-2 * Math.log(u())) * Math.cos(2 * Math.PI * u());
  const obs = ys.map(() => { level += z(); return level + 2 * z(); });
  const stats = (Q) => {
    const e = filter(obs, obs.map(() => 1), 1, Q, 4, 0, 10).map((r) => r.e / Math.sqrt(r.S));
    return { lag: sum(e.slice(1).map((v, i) => v * e[i])) / sum(e.map((v) => v * v)), v: rms(e) ** 2 };
  };
  near(stats(1).v, 1, 0.1); near(stats(1).lag, 0, 0.05);
  assert.ok(stats(0.01).lag > 0.2 && stats(0.01).v > 1.5);
  assert.ok(stats(100).lag < -0.2);
}

// lab
function run(xs, ys, Q = 0.0009, R = 2.25) {
  const fx = ols(xs.slice(0, 100), ys.slice(0, 100));
  const f = filter(ys.slice(100), xs.slice(100), 1, Q, R, fx, 0.04);
  return {
    fx, f,
    fixed: f.map(() => fx),
    roll: f.map((_, i) => ols(xs.slice(40 + i, 100 + i), ys.slice(40 + i, 100 + i))),
    filt: f.map((r) => r.a),
  };
}
const betaErr = (e, bs) => rms(e.map((v, i) => v - bs[100 + i]));
const hedgeErr = (e, xs, ys) => rms(e.map((v, i) => ys[100 + i] - v * xs[100 + i]));
const moves = (e) => sum(e.slice(1).map((v, i) => Math.abs(v - e[i]))) / (e.length - 1);

const { xs, ys, bs } = data();
const r = run(xs, ys);
near(r.fx, 0.908);
near(Math.min(...bs.slice(100)), -0.2, 0.005); near(Math.max(...bs.slice(100)), 0.77, 0.005);
near(betaErr(r.fixed, bs), 0.625); near(betaErr(r.roll, bs), 0.259); near(betaErr(r.filt, bs), 0.252);
near(hedgeErr(r.fixed, xs, ys), 1.627); near(hedgeErr(r.roll, xs, ys), 1.545);
near(hedgeErr(r.filt, xs, ys), 1.539); near(hedgeErr(bs.slice(100), xs, ys), 1.523);
near(moves(r.filt), 0.019);
for (const [q, err, mv] of [[0.09, 0.502, 0.18], [0.000009, 0.39, 0.005]]) {
  const w = run(xs, ys, q).filt;
  near(betaErr(w, bs), err); near(moves(w), mv);
}
near(betaErr(smooth(r.f, 1), bs), 0.165);
const x2 = xs.slice(), y2 = ys.slice();
x2[400] = y2[400] = 1e6;
const r2 = run(x2, y2);
for (const k of ['fixed', 'roll', 'filt']) assert.deepEqual(r2[k].slice(0, 301), r[k].slice(0, 301));
assert.notEqual(r2.filt[301], r.filt[301]);
const wins = [0, 0, 0];
for (let seed = 1; seed <= 20; seed++) {
  const d = data(seed), m = run(d.xs, d.ys);
  const e = [m.fixed, m.roll, m.filt].map((v) => betaErr(v, d.bs));
  wins[e.indexOf(Math.min(...e))]++;
}
assert.deepEqual(wins, [1, 3, 16]);

// assessment
near(0.25 * 8 + 1, 3); near(0.25 * 3 + 1, 1.75); near(1 / 0.75, 1.3333);
const x3 = filter([58], [1], 1, 2, 9, 50, 5)[0];
near(x3.Pp, 7); near(x3.S, 16); near(x3.K, 0.4375); near(x3.x, 53.5); near(x3.P, 3.9375);
near(20 + (3 / 4) * 2, 21.5);
const x5 = filter([-1.2], [-3], 1, 0.01, 2, 0.7, 0.09)[0];
near(x5.e, 0.9); near(x5.x, 0.607); near(x5.P, 0.069);
console.log('I08 checks pass');

// Independent assessment/answers.json structural & misconception-isolation verification
import { readFileSync as _rfs_I08 } from 'node:fs';
import _assert_I08 from 'node:assert/strict';
{
  const _tasks = JSON.parse(_rfs_I08(new URL('../assessment/tasks.json', import.meta.url), 'utf8'));
  const _ans = JSON.parse(_rfs_I08(new URL('../assessment/answers.json', import.meta.url), 'utf8'));
  _assert_I08.equal(_tasks.version, _ans.version, 'I08: tasks/answers version mismatch');
  for (const _task of _tasks.tasks || []) {
    const _rec = _ans.answers?.[_task.id];
    _assert_I08.ok(_rec, 'I08: missing answer for ' + _task.id);
    _assert_I08.ok((_rec.working || _rec.explanation || '').trim().length > 0, 'I08: empty working for ' + _task.id);
    for (const _f of _task.fields || []) {
      if (_f.type === 'text') continue;
      const _exp = _rec.fields?.[_f.name];
      _assert_I08.ok(_exp, 'I08: missing field key ' + _task.id + '.' + _f.name);
      if (_f.type === 'choice') {
        const _opts = (_f.options || []).map((o) => String(typeof o === 'object' ? o.value : o));
        _assert_I08.ok(_opts.includes(String(_exp.value)), 'I08: invalid choice key ' + _task.id + '.' + _f.name);
      } else {
        _assert_I08.ok(Number.isFinite(_exp.value), 'I08: non-finite key ' + _task.id + '.' + _f.name);
        const _tol = _f.type === 'integer' ? 0 : Number(_exp.tolerance ?? 1e-6);
        for (const _m of _exp.misconceptions || []) {
          const _mv = Number(_m.value);
          if (Number.isFinite(_mv)) {
            _assert_I08.ok(Math.abs(_mv - Number(_exp.value)) > _tol + 1e-9, 'I08: misconception overlaps tolerance in ' + _task.id + '.' + _f.name);
          }
        }
      }
    }
  }
}

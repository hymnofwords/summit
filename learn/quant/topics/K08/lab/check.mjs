import assert from 'node:assert/strict';
const close = (a, b, tol = 0.051) => assert.ok(Math.abs(a - b) <= tol, `${a} != ${b}`);
const mean = (a) => a.reduce((s, x) => s + x, 0) / a.length;
const path = (r) => r.reduce((v, x) => [...v, v.at(-1) * (1 + x / 100)], [100]);
const drawdown = (r) => { let peak = 100, d = 0; for (const v of path(r)) { peak = Math.max(peak, v); d = Math.max(d, 1 - v / peak); } return 100 * d; };

// lesson 1
close(mean([-30, 20, 10, 10]), 2.5); close(mean([20, 10, 10]), 13.3);
close(mean([14, 11, 12, 3, 5, 1]), 7.7); close(mean([14, 11, 12]), 12.3); close(mean([3, 5, 1]), 3);

// lesson 3
const truth = [4, -12, -8, 6, 10, 2];
let prev = 0;
const rep = truth.map((x) => (prev = 0.5 * x + 0.5 * prev));
[2, -5, -6.5, -0.25, 4.875, 3.4375].forEach((x, i) => close(rep[i], x, 1e-9));
close(drawdown(truth), 19.0); close(drawdown(rep), 11.4);
close(path(truth)[3], 84.2); close(path(rep)[4], 90.4); close(Math.sqrt(0.5 / 1.5), 0.58, 0.005);

// long simulation: volatility, autocorrelation and lagged market sensitivity
let s = 7;
const u = () => (s = (s * 16807) % 2147483647) / 2147483647;
const n = () => Math.sqrt(-2 * Math.log(u())) * Math.cos(2 * Math.PI * u());
const cov = (a, b) => { const x = mean(a), y = mean(b); return mean(a.map((v, i) => (v - x) * (b[i] - y))); };
const m = [], t = [];
for (let i = 0; i < 200000; i++) { const k = 8 * n(); m.push(k); t.push(0.8 * k + 3 * n()); }
prev = 0;
const o = t.map((x) => (prev = 0.5 * x + 0.5 * prev));
close(Math.sqrt(cov(o, o) / cov(t, t)), 0.58, 0.01);
close(cov(o.slice(1), o.slice(0, -1)) / cov(o, o), 0.5, 0.01);
[0.4, 0.2, 0.1, 0.05].forEach((b, L) => close(cov(o.slice(L), m.slice(0, m.length - L)) / cov(m, m), b, 0.01));

// lesson 4
const irr = (flows) => { let lo = -0.9, hi = 5; for (let i = 0; i < 100; i++) { const r = (lo + hi) / 2; flows.reduce((a, [k, c]) => a + c / (1 + r) ** k, 0) > 0 ? (lo = r) : (hi = r); } return 100 * lo; };
close(irr([[0, -100], [1, 130]]), 30); close(irr([[0, -100], [6, 250]]), 16.5); close(irr([[0, -100], [2, 30], [5, 110]]), 8.1);
close(30 / 1.2 + 110 / 1.5, 98.3);

// lesson 5: month-end against monthly average changes of a random walk
let w = 0; const avg = [], end = [];
for (let k = 0; k < 100000; k++) { let sum = 0; for (let d = 0; d < 21; d++) { w += n(); sum += w; } avg.push(sum / 21); end.push(w); }
const ac = (a) => { const d = a.slice(1).map((v, i) => v - a[i]); return cov(d.slice(1), d.slice(0, -1)) / cov(d, d); };
close(ac(end), 0, 0.01); close(ac(avg), 0.25, 0.015);

// lab part C
const reported = [1.6, 2.0, -1.2, -4.4, -3.2, -0.4, 2.4, 3.6];
const unsmooth = (a) => reported.map((x, i) => (x - a * (i ? reported[i - 1] : 1.0)) / (1 - a));
[2.5, 2.6, -6, -9.2, -1.4, 3.8, 6.6, 5.4].forEach((x, i) => close(unsmooth(0.6)[i], x, 1e-9));
[1.86, 2.17, -2.57, -5.77, -2.69, 0.8, 3.6, 4.11].forEach((x, i) => close(unsmooth(0.3)[i], x, 0.006));
close(drawdown(reported), 8.9); close(drawdown(unsmooth(0.6)), 15.8); close(drawdown(unsmooth(0.3)), 10.7);

// assessment
close(mean([9, 13, 2, 4, 0]), 5.6); close(mean([2, 4, 0]), 2);
close(9 - 4 - 1, 4);
close((-1 - 0.75 * 3) / 0.25, -13, 1e-9); close(5 / Math.sqrt(0.4 / 1.6), 10, 1e-9);
close(260 / 1.4 / 200, 0.93, 0.005);
console.log('K08 checks pass');

// Independent assessment/answers.json structural & misconception-isolation verification
import { readFileSync as _rfs_K08 } from 'node:fs';
import _assert_K08 from 'node:assert/strict';
{
  const _tasks = JSON.parse(_rfs_K08(new URL('../assessment/tasks.json', import.meta.url), 'utf8'));
  const _ans = JSON.parse(_rfs_K08(new URL('../assessment/answers.json', import.meta.url), 'utf8'));
  _assert_K08.equal(_tasks.version, _ans.version, 'K08: tasks/answers version mismatch');
  for (const _task of _tasks.tasks || []) {
    const _rec = _ans.answers?.[_task.id];
    _assert_K08.ok(_rec, 'K08: missing answer for ' + _task.id);
    _assert_K08.ok((_rec.working || _rec.explanation || '').trim().length > 0, 'K08: empty working for ' + _task.id);
    for (const _f of _task.fields || []) {
      if (_f.type === 'text') continue;
      const _exp = _rec.fields?.[_f.name];
      _assert_K08.ok(_exp, 'K08: missing field key ' + _task.id + '.' + _f.name);
      if (_f.type === 'choice') {
        const _opts = (_f.options || []).map((o) => String(typeof o === 'object' ? o.value : o));
        _assert_K08.ok(_opts.includes(String(_exp.value)), 'K08: invalid choice key ' + _task.id + '.' + _f.name);
      } else {
        _assert_K08.ok(Number.isFinite(_exp.value), 'K08: non-finite key ' + _task.id + '.' + _f.name);
        const _tol = _f.type === 'integer' ? 0 : Number(_exp.tolerance ?? 1e-6);
        for (const _m of _exp.misconceptions || []) {
          const _mv = Number(_m.value);
          if (Number.isFinite(_mv)) {
            _assert_K08.ok(Math.abs(_mv - Number(_exp.value)) > _tol + 1e-9, 'K08: misconception overlaps tolerance in ' + _task.id + '.' + _f.name);
          }
        }
      }
    }
  }
}

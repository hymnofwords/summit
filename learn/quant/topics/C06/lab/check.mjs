import assert from 'node:assert/strict';
const near = (a, b, tol = 0.006) => assert.ok(Math.abs(a - b) <= tol, `${a} != ${b}`);
const npv = (cf, r) => cf.reduce((s, c, t) => s + c / (1 + r) ** t, 0);

function forecast(sales, growth, { margin, dep, capex, wc, tax = 0.25 }) {
  let s = sales, w = wc * sales;
  return growth.map((g) => {
    s *= 1 + g;
    const nw = wc * s;
    const fcf = margin * s * (1 - tax) + (dep - capex) * s - (nw - w);
    w = nw;
    return fcf;
  });
}
function value(fcf, r, g, debt, cash, shares, extra = [0, 0, 0]) {
  if (g >= r) return null;
  const tv = (fcf.at(-1) * (1 + g)) / (r - g);
  const firm = npv([0, ...fcf.map((c, i) => c + extra[i])], r) + tv / (1 + r) ** fcf.length;
  return { firm, share: (firm - debt + cash) / shares, tvShare: tv / (1 + r) ** fcf.length / firm };
}

// lab
const pine = forecast(800, [0.08, 0.06, 0.04], { margin: 0.15, dep: 0.04, capex: 0.06, wc: 0.2 });
[67.12, 74.35, 80.78].forEach((v, i) => near(pine[i], v));
const rA = 0.8 * 0.115 + 0.2 * 0.06 * 0.75, rB = 0.5 * 0.14 + 0.5 * 0.075 * 0.75;
near(rA, 0.101, 1e-9); near(rB, 0.098125, 1e-9);
const shock = [-70, 0, 50];
near(value(pine, rA, 0.03, 250, 40, 50).share, 17.02);
near(value(pine, rB, 0.03, 250, 40, 50).share, 17.92);
[[rA, [14.18, 16.49, 19.57]], [rB, [14.88, 17.40, 20.78]]].forEach(([r, want]) =>
  [0.02, 0.03, 0.04].forEach((g, i) => near(value(pine, r, g, 250, 40, 50, shock).share, want[i])));
assert.equal(value(pine, rA, rA, 250, 40, 50), null);
near(npv([-200, 480, -286], 0.1), 0, 1e-9); near(npv([-200, 480, -286], 0.3), 0, 1e-9);
near(npv([-200, 480, -286], 0.15), 1.13);

// lessons
near(2 / (0.1 - 0.04), 33.33);
const h = forecast(500, [0.1, 0.08, 0.06], { margin: 0.16, dep: 0.05, capex: 0.07, wc: 0.15 });
[47.5, 52.8, 57.6].forEach((v, i) => near(h[i], v, 0.05));
const hr = value([47.5, 52.8, 57.6], 0.084, 0.03, 400, 20, 50);
near(hr.firm, 996.5, 0.05); near(hr.share, 12.33); near(hr.tvShare, 0.866, 0.001);
const bad = value(forecast(500, [0.02, 0.01, 0.01], { margin: 0.12, dep: 0.05, capex: 0.07, wc: 0.15 }), 0.084, 0.02, 400, 20, 50);
const base = value(h, 0.084, 0.03, 400, 20, 50);
const good = value(forecast(500, [0.14, 0.12, 0.09], { margin: 0.18, dep: 0.05, capex: 0.07, wc: 0.15 }), 0.084, 0.03, 400, 20, 50);
near(bad.share, 3.11); near(base.share, 12.34); near(good.share, 17.0);
near(0.25 * bad.share + 0.5 * base.share + 0.25 * good.share, 11.2);
const avg = forecast(500, [0.09, 0.0725, 0.055], { margin: 0.155, dep: 0.05, capex: 0.07, wc: 0.15 });
near(value(avg, 0.084, 0.0275, 400, 20, 50).share, 10.53);
[[0.074, [12.69, 16.9, 23.57]], [0.084, [9.49, 12.33, 16.46]], [0.094, [7.16, 9.19, 11.98]]].forEach(([r, want]) =>
  [0.02, 0.03, 0.04].forEach((g, i) => near(value([47.5, 52.8, 57.6], r, g, 400, 20, 50).share, want[i])));
near(npv([-1000, 600, 400, 200], 0.08), 57.3, 0.05); near(npv([-1000, 100, 400, 800], 0.08), 70.6, 0.05);
near(npv([0, 500, 0, -600], 0.09544511501), 0, 1e-6); // E minus F
near(npv([-100, 230, -132], 0.15), 0.19); near(npv([-100, 230, -132], 0.05), -0.68);
for (let r = -0.9; r < 20; r += 0.01) assert.ok(npv([100, -300, 250], r) > 0);
near((1 + 2 / 98) ** (365 / 20) - 1, 0.446, 0.001);

// assessment
near((1.5 * 1.05) / 0.06, 26.25);
near(npv([-200, 260], 0.09), 38.53); near(npv([-900, 1090], 0.09), 100);
near(npv([-700, 830], 830 / 700 - 1), 0, 1e-9);
near(npv([-100, 250, -156], 0.2), 0, 1e-9); near(npv([-100, 250, -156], 0.3), 0, 1e-9);
near(npv([-100, 250, -156], 0.25), 0.16);
near(0.75 * 0.13 + 0.25 * 0.07 * 0.8, 0.1115, 1e-9); near(80 / (0.1115 - 0.03), 981.60, 0.05);
near(440 * 0.12 * 0.75 + 16 - 22 - 6, 27.6, 1e-9);
near((1 + 1 / 99) ** (365 / 30) - 1, 0.1301, 0.0002);
console.log('C06 lab ok');

// Independent assessment/answers.json structural & misconception-isolation verification
import { readFileSync as _rfs_C06 } from 'node:fs';
import _assert_C06 from 'node:assert/strict';
{
  const _tasks = JSON.parse(_rfs_C06(new URL('../assessment/tasks.json', import.meta.url), 'utf8'));
  const _ans = JSON.parse(_rfs_C06(new URL('../assessment/answers.json', import.meta.url), 'utf8'));
  _assert_C06.equal(_tasks.version, _ans.version, 'C06: tasks/answers version mismatch');
  for (const _task of _tasks.tasks || []) {
    const _rec = _ans.answers?.[_task.id];
    _assert_C06.ok(_rec, 'C06: missing answer for ' + _task.id);
    _assert_C06.ok((_rec.working || _rec.explanation || '').trim().length > 0, 'C06: empty working for ' + _task.id);
    for (const _f of _task.fields || []) {
      if (_f.type === 'text') continue;
      const _exp = _rec.fields?.[_f.name];
      _assert_C06.ok(_exp, 'C06: missing field key ' + _task.id + '.' + _f.name);
      if (_f.type === 'choice') {
        const _opts = (_f.options || []).map((o) => String(typeof o === 'object' ? o.value : o));
        _assert_C06.ok(_opts.includes(String(_exp.value)), 'C06: invalid choice key ' + _task.id + '.' + _f.name);
      } else {
        _assert_C06.ok(Number.isFinite(_exp.value), 'C06: non-finite key ' + _task.id + '.' + _f.name);
        const _tol = _f.type === 'integer' ? 0 : Number(_exp.tolerance ?? 1e-6);
        for (const _m of _exp.misconceptions || []) {
          const _mv = Number(_m.value);
          if (Number.isFinite(_mv)) {
            _assert_C06.ok(Math.abs(_mv - Number(_exp.value)) > _tol + 1e-9, 'C06: misconception overlaps tolerance in ' + _task.id + '.' + _f.name);
          }
        }
      }
    }
  }
}

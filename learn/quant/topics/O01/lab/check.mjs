import assert from 'node:assert/strict';
function swap(z1, z2, fix, par, K, N, f) {
  const d1 = 1 / (1 + z1), d2 = 1 / (1 + z2) ** 2;
  const f2 = f ?? (par * (d1 + d2) - fix * d1) / d2;
  return { d1, d2, f2, payFixed: N * ((fix - K) * d1 + (f2 - K) * d2), fixed: N * K * (d1 + d2), float: N * (fix * d1 + f2 * d2) };
}
const near = (a, b, e = 0.6) => assert.ok(Math.abs(a - b) < e, `${a} vs ${b}`);
const lab = swap(0.02, 0.025, 0.023, 0.028, 0.032, 5e6);
near(-lab.payFixed, 38644); near(lab.fixed, 309153); near(lab.float, 270509); near(lab.f2, 0.03315, 1e-5);
near(-(swap(0.02, 0.025, 0.023, 0.028, 0.032, 5e6, lab.f2 + 1e-4).payFixed - lab.payFixed), -476);
near(-(swap(0.0201, 0.0251, 0.023, 0.028, 0.032, 5e6, lab.f2).payFixed - lab.payFixed), -3);
near(swap(0.02, 0.025, 0.023, 0.028, 0.028, 5e6).payFixed, 0, 1e-6);
const les = swap(0.03, 0.035, 0.034, 0.039, 0.035, 1e7);
near(les.payFixed, 76175); near(les.float, 742710); near(les.fixed, 666535); near(les.f2, 0.04420, 1e-5);
near(swap(0.03, 0.035, 0.034, 0.039, 0.035, 1e7, les.f2 + 1e-4).payFixed - les.payFixed, 934);
near(swap(0.0301, 0.0351, 0.034, 0.039, 0.035, 1e7, les.f2).payFixed - les.payFixed, -16);
near(1250 / (1 + 0.045 * 0.25), 1236.09, 0.01);
near(swap(0.04, 0.045, 0.044, 0.05, 0.047, 2e6).payFixed, 11264);

// Independent recount of assessment/answers.json
import { readFileSync as _rfsO01 } from 'node:fs';
const _ansO01 = JSON.parse(_rfsO01(new URL('../assessment/answers.json', import.meta.url), 'utf8')).answers;
const _d1 = 1 / 1.04, _d2 = 1 / 1.045 ** 2;
const _f2 = ((0.05 * (_d1 + _d2) - 0.044 * _d1) / _d2) * 100;
const _swapVal = 2000000 * (0.05 - 0.047) * (_d1 + _d2);
assert.ok(Math.abs(_f2 - _ansO01['QT-O01.X1'].fields.forwardPct.value) <= 0.02);
assert.ok(Math.abs(_swapVal - _ansO01['QT-O01.X1'].fields.value.value) <= 5);
assert.ok(Math.abs(5000000 * 0.06 * (92 / 360) - _ansO01['QT-O01.X2'].fields.act360.value) <= 0.5);
assert.ok(Math.abs(5000000 * 0.06 * (90 / 360) - _ansO01['QT-O01.X2'].fields.thirty360.value) <= 0.5);

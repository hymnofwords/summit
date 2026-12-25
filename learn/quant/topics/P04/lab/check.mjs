// Confirms lesson and assessment figures.
import assert from 'node:assert/strict';
const near = (a, b, t = 0.006) => assert.ok(Math.abs(a - b) < t, `${a} != ${b}`);
near(Math.exp(-2), 0.135, 1e-3);
const vr = (c) => { const m = c.reduce((s, v) => s + v, 0) / c.length; return c.reduce((s, v) => s + (v - m) ** 2, 0) / c.length / m; };
near(vr([0, 0, 9, 1, 0]), 6.2);
near(1 + 0.8 * Math.exp(-1), 1.29); near(1 / 0.6, 1.667); near(3 / 0.75, 4);
near(0.5 * 0.9 ** 10, 0.17); near(0.5 / Math.sqrt(10), 0.16); near(0.5 * 0.9 ** 100, 0.000013, 1e-6);
near((5 + 16) / 5, 4.2);
near(5 / (1 - 0.6), 12.5); near(vr([1, 1, 1, 13]), 6.75);

// Independent recount of assessment/answers.json
import { readFileSync as _rfsP04 } from 'node:fs';
const _ansP04 = JSON.parse(_rfsP04(new URL('../assessment/answers.json', import.meta.url), 'utf8')).answers;
assert.ok(Math.abs(3 / 5 - _ansP04['QT-P04.X1'].fields.branching.value) <= 0.01);
assert.ok(Math.abs(5 / (1 - 3 / 5) - _ansP04['QT-P04.X1'].fields.longRunRate.value) <= 0.05);
const _xs = [1, 1, 1, 13], _m = 4, _v = _xs.reduce((s, x) => s + (x - _m) ** 2, 0) / _xs.length;
assert.ok(Math.abs(_v / _m - _ansP04['QT-P04.X2'].fields.vmr.value) <= 0.05);

// Calibrates the two trees and confirms lesson figures.
import assert from 'node:assert/strict';
const near = (a, b, t = 6e-3) => assert.ok(Math.abs(a - b) < t, `${a} != ${b}`);
const solve = (v) => { let lo = 0, hi = 0.2; for (let i = 0; i < 100; i++) { const x = (lo + hi) / 2; const p = (0.5 * (1 / (1 + x + v) + 1 / (1 + x - v))) / 1.04; if (p > 0.92) lo = x; else hi = x; } return lo; };
const price = (v, call) => { const x = solve(v); const at = (r) => (call ? Math.min(105 / (1 + r), 100) : 105 / (1 + r)) + 5; return (0.5 * (at(x + v) + at(x - v))) / 1.04; };
near(solve(0.01) * 100, 4.525, 1e-3); near(solve(0.02) * 100, 4.553, 1e-3);
near(price(0.01, false), 101.41); near(price(0.02, false), 101.41);
near(price(0.01, true), 100.72); near(price(0.02, true), 100.26); near(price(0, true), 100.96);
near((0.5 * (1 / 1.05 + 1 / 1.03)) / 1.04, 0.924642, 1e-6); near(1 / 1.04 ** 2, 0.924556, 1e-6);
near(Math.sqrt(1 / 0.924642) - 1, 0.03995, 1e-5);
near(Math.log(2) / 0.2, 3.47); near(4 - 3 * Math.exp(-1), 2.896, 1e-3); near(1 / Math.sqrt(0.4), 1.58);
near(0.01 ** 2 * 10, 0.001, 1e-12); near(1e6 * 0.5 * 0.003, 1500, 1e-6);

// Independent recount of assessment/answers.json
import { readFileSync as _rfsO03 } from 'node:fs';
const _ansO03 = JSON.parse(_rfsO03(new URL('../assessment/answers.json', import.meta.url), 'utf8')).answers;
const _z2 = (0.5 * (1 / 1.04 + 1 / 1.02)) / 1.03;
const _y2 = (Math.sqrt(1 / _z2) - 1) * 100;
const _str = (4 + 0.5 * (104 / 1.04 + 104 / 1.02)) / 1.03;
const _cal = (4 + 0.5 * (Math.min(100, 104 / 1.04) + Math.min(100, 104 / 1.02))) / 1.03;
assert.ok(Math.abs(_z2 - _ansO03['QT-O03.X1'].fields.zeroPrice.value) <= 0.0005);
assert.ok(Math.abs(_y2 - _ansO03['QT-O03.X1'].fields.yieldPct.value) <= 0.01);
assert.ok(Math.abs(_str - _ansO03['QT-O03.X2'].fields.straight.value) <= 0.05);
assert.ok(Math.abs(_cal - _ansO03['QT-O03.X2'].fields.callable.value) <= 0.05);

// Confirms lesson and assessment figures.
import assert from 'node:assert/strict';
const near = (a, b, t = 0.002) => assert.ok(Math.abs(a - b) < t, `${a} != ${b}`);
near(-(0.02 ** 2) / 4, -0.0001, 1e-9); near(2 * Math.sqrt(0.0004), 0.04, 1e-9);
const cdf = (x) => { let s = 0; const n = 20000, a = -8, h = (x - a) / n; for (let i = 0; i < n; i++) { const z = a + (i + 0.5) * h; s += Math.exp(-z * z / 2) / Math.sqrt(2 * Math.PI) * h; } return s; };
near(cdf(-1.5), 0.067); near(cdf(0.5) - cdf(-1.5), 0.625); near(1 - cdf(0.5), 0.309); near(1 - cdf(1), 0.159);
near(0.5 + 0.2 * 1 + 0.7 * 4, 3.5, 1e-9); near(0.5 / (1 - 0.9), 5, 1e-9); near(0.5 + 2 + 2.8, 5.3, 1e-9);
near(2 * Math.sqrt(0.0009), 0.06, 1e-9); near(1 + 0.1 * 6 + 0.8 * 5, 5.6, 1e-9); near(1 / 0.1, 10, 1e-9);

// Independent recount of assessment/answers.json
import { readFileSync as _rfsP09 } from 'node:fs';
const _ansP09 = JSON.parse(_rfsP09(new URL('../assessment/answers.json', import.meta.url), 'utf8')).answers;
assert.ok(Math.abs(2 * Math.sqrt(0.0009) - _ansP09['QT-P09.X1'].fields.spread.value) <= 0.001);
assert.ok(Math.abs((1 + 0.1 * 6 + 0.8 * 5) - _ansP09['QT-P09.X2'].fields.nextGap.value) <= 0.01);
assert.ok(Math.abs(1 / (1 - 0.1 - 0.8) - _ansP09['QT-P09.X2'].fields.longRun.value) <= 0.05);

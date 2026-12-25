// Confirms lesson and assessment figures.
import assert from 'node:assert/strict';
const near = (a, b, t = 1e-3) => assert.ok(Math.abs(a - b) < t, `${a} != ${b}`);
const up = (a, b) => (a === 0 ? 1 : b === 0 ? 0 : 0.5 * (up(a - 1, b) + up(a, b - 1)));
near(up(1, 1), 0.5); near(up(1, 2), 0.75); near(up(1, 3), 0.875); near(up(2, 1), 0.25); near(up(2, 3), 0.6875); near(up(2, 4), 0.8125); near(up(3, 1), 0.125);
const h = (n, N, p) => { const r = (1 - p) / p; return p === 0.5 ? 1 - n / N : (r ** n - r ** N) / (1 - r ** N); };
near(h(2, 4, 0.4), 0.6923); near(h(3, 10, 0.5), 0.7); near(h(1, 3, 0.4), 0.7895);

// Independent recount of assessment/answers.json
import { readFileSync as _rfsP03 } from 'node:fs';
const _ansP03 = JSON.parse(_rfsP03(new URL('../assessment/answers.json', import.meta.url), 'utf8')).answers;
const _r = 0.6 / 0.4;
assert.ok(Math.abs((_r - _r ** 3) / (1 - _r ** 3) - _ansP03['QT-P03.X1'].fields.probEmpty.value) <= 0.002);
assert.ok(Math.abs(0.5 ** 3 - _ansP03['QT-P03.X2'].fields.probUp.value) <= 0.001);

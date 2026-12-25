// Confirms lesson and assessment figures.
import assert from 'node:assert/strict';
const near = (a, b, t = 0.006) => assert.ok(Math.abs(a - b) < t, `${a} != ${b}`);
const r = (q) => 100 - q * 0.1 * 4;
near(r(5), 98); near(r(-3), 101.2); near(r(2), 99.2);
const w = 0.4 + 20 * Math.log(1 + 0.1 / 1.5); near(w, 1.69); near(98 - w / 2, 97.155); near(98 + w / 2, 98.845);
near((0.01 + 0.00002 * 500) * 500, 10); near(0.02 - 0.1 * 0.3, -0.01); near(0.05 - 0.2 * 0.2, 0.01); near(0.04 - 0.15 * 0.4, -0.02); near(0.15 * 0.4, 0.06);

// Independent recount of assessment/answers.json
import { readFileSync as _rfsQ04 } from 'node:fs';
const _ansQ04 = JSON.parse(_rfsQ04(new URL('../assessment/answers.json', import.meta.url), 'utf8')).answers;
assert.ok(Math.abs((100 - 2 * 0.1 * 2 ** 2 * 1) - _ansQ04['QT-Q04.X1'].fields.reservation.value) <= 0.01);
assert.ok(Math.abs((0.04 - 0.15 * 0.40) - _ansQ04['QT-Q04.X2'].fields.expectedResult.value) <= 0.005);
assert.ok(Math.abs((0.15 * 0.40) - _ansQ04['QT-Q04.X2'].fields.breakEvenHalfSpread.value) <= 0.005);

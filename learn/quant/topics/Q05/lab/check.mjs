// Confirms lesson and assessment figures.
import assert from 'node:assert/strict';
const near = (a, b, t = 1e-9) => assert.ok(Math.abs(a - b) < t, `${a} != ${b}`);
const v = (r) => 2 - 2 * r;
near(v(0.9), 0.2); near(v(0.5), 1); near(v(0.8), 0.4); near(v(0.7), 0.6);
near(10 + 0.003, 10.003); near(10.002 - 0.002, 10); near(800 / 1000, 0.8);
near(20.01 + 0.004, 20.014); near(20.012 - 0.001, 20.011); near(1000 - 600 * 1.5, 100);

// Independent recount of assessment/answers.json
import { readFileSync as _rfsQ05 } from 'node:fs';
const _ansQ05 = JSON.parse(_rfsQ05(new URL('../assessment/answers.json', import.meta.url), 'utf8')).answers;
assert.ok(Math.abs((20.010 + 0.004) - _ansQ05['QT-Q05.X1'].fields.effX.value) <= 0.0005);
assert.ok(Math.abs((20.012 - 0.001) - _ansQ05['QT-Q05.X1'].fields.effY.value) <= 0.0005);
assert.equal(1.5 * (1000 - 600), _ansQ05['QT-Q05.X2'].fields.neededLeg2.value);

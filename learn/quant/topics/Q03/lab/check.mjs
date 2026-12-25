// Confirms lesson and assessment figures.
import assert from 'node:assert/strict';
const near = (a, b, t = 0.005) => assert.ok(Math.abs(a - b) < t, `${a} != ${b}`);
const p = (r, T) => 1 - Math.exp(-r * T);
near(p(1, 5), 0.99); near(p(Math.exp(-1), 5), 0.84); near(p(Math.exp(-2), 5), 0.49); near(p(0.2, 10), 0.86);
const fill = (size, vol, ahead) => Math.min(size, Math.max(0, vol - ahead));
assert.equal(fill(200, 400, 500), 0); assert.equal(fill(200, 600, 500), 100); assert.equal(fill(200, 800, 500), 200); assert.equal(fill(300, 1150, 1000), 150);
const c = (q, u = 0.04) => q * -0.01 + (1 - q) * u;
near(c(0.5), 0.015, 1e-9); near(c(0.6), 0.01, 1e-9); near(c(0.7), 0.005, 1e-9); near(c(0.8, 0.06), 0.004, 1e-9);
near(c(0.4, 0.03), 0.014, 1e-9); near(50000 * 0.1, 5000); near(45000 / 9, 5000);

// Independent recount of assessment/answers.json
import { readFileSync as _rfsQ03 } from 'node:fs';
const _ansQ03 = JSON.parse(_rfsQ03(new URL('../assessment/answers.json', import.meta.url), 'utf8')).answers;
assert.ok(Math.abs((0.4 * -0.01 + 0.6 * 0.03) - _ansQ03['QT-Q03.X1'].fields.expectedCost.value) <= 0.001);
assert.ok(Math.abs((0.03 - 0.01) / (0.03 - -0.01) - _ansQ03['QT-Q03.X1'].fields.breakEven.value) <= 0.01);
assert.equal(Math.round((45000 * 0.1) / 0.9), _ansQ03['QT-Q03.X3'].fields.shares.value);

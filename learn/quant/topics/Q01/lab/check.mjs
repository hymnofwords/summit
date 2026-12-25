import assert from 'node:assert/strict';
const actual = [2000, 1000, 5000, 1000, 2000], forecast = [2000, 1000, 1000, 1000, 2000], price = [50, 50.1, 50.5, 50.4, 50.3];
const avg = (q) => q.reduce((a, x, i) => a + x * price[i], 0) / q.reduce((a, b) => a + b, 0);
const vwap = avg(actual);
assert.ok(Math.abs(vwap - 50.33) < 0.01);
const twap = [280, 280, 280, 280, 280];
const fv = forecast.map((f) => (1400 * f) / 7000);
const pov = (rate) => { let left = 1400; return actual.map((v) => { const q = Math.min(left, Math.round(rate * v)); left -= q; return q; }); };
assert.deepEqual(fv, [400, 200, 200, 200, 400]);
assert.deepEqual(pov(0.2), [400, 200, 800, 0, 0]);
assert.ok(Math.abs(avg(twap) - 50.26) < 0.001 && Math.abs(avg(fv) - 50.23) < 0.01 && Math.abs(avg(pov(0.2)) - 50.30) < 0.01, `${avg(fv)} ${avg(pov(0.2))}`);
assert.deepEqual(pov(0.1), [200, 100, 500, 100, 200]);
assert.ok(Math.abs((1400 - 1100) * (50.3 - 50) - 90) < 1e-9);
// lesson numbers
const lv = [3000, 1000, 1000, 1000, 4000], lp = [100, 100.2, 100.4, 100.6, 101];
const la = (q) => q.reduce((a, x, i) => a + x * lp[i], 0) / q.reduce((a, b) => a + b, 0);
assert.ok(Math.abs(la(lv) - 100.52) < 1e-9 && Math.abs(la([400, 400, 400, 400, 400]) - 100.44) < 1e-9 && Math.abs(la([600, 200, 200, 200, 800]) - 100.52) < 1e-9);

// Independent recount of assessment/answers.json
import { readFileSync as _rfsQ01 } from 'node:fs';
const _ansQ01 = JSON.parse(_rfsQ01(new URL('../assessment/answers.json', import.meta.url), 'utf8')).answers;
assert.ok(Math.abs((80.50 - 80.20) - _ansQ01['QT-Q01.X1'].fields.delay.value) <= 0.005);
assert.ok(Math.abs((80.20 - 79.90) - _ansQ01['QT-Q01.X1'].fields.trading.value) <= 0.005);
assert.ok(Math.abs((80.50 - 79.90) - _ansQ01['QT-Q01.X1'].fields.total.value) <= 0.005);
assert.ok(Math.abs((40 + 41) / 2 - _ansQ01['QT-Q01.X2'].fields.twap.value) <= 0.01);
assert.ok(Math.abs((500 * 40 + 1500 * 41) / 2000 - _ansQ01['QT-Q01.X2'].fields.vwap.value) <= 0.01);
assert.ok(Math.abs(4000 * 0.15 - _ansQ01['QT-Q01.X3'].fields.execution.value) <= 0.5);
assert.ok(Math.abs(1000 * (29.60 - 30.00) - _ansQ01['QT-Q01.X3'].fields.opportunity.value) <= 0.5);
assert.ok(Math.abs(600 - 400 - _ansQ01['QT-Q01.X3'].fields.total.value) <= 0.5);
assert.equal(Math.round((27000 * 0.1) / 0.9), _ansQ01['QT-Q01.X4'].fields.shares.value);
assert.equal(Math.round((600 * 1000) / 4000), _ansQ01['QT-Q01.X5'].fields.interval3.value);

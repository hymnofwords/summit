import assert from 'node:assert/strict';
let shares = 10; const w = [1000];
shares += 10 * 2 / 99; w.push(shares * 99);
shares *= 2; w.push(shares * 50);
w.push(shares * 51);
assert.deepEqual(w.map((x) => x.toFixed(2)), ['1000.00', '1010.00', '1020.20', '1040.61']);
const growth = ((99 + 2) / 100) * ((2 * 50) / 99) * (51 / 50);
assert.ok(Math.abs(1000 * growth - w[3]) < 1e-9);
// lesson factors
assert.equal((49.5 / (50 * 0.98) - 1).toFixed(6), '0.010204');
assert.ok(Math.abs(49.5 / (50 * 49.5 / 50.5) - 1.01) < 1e-12);

// Independent recount of assessment/answers.json
import { readFileSync as _rfsG03 } from 'node:fs';
const _ansG03 = JSON.parse(_rfsG03(new URL('../assessment/answers.json', import.meta.url), 'utf8')).answers;
assert.ok(Math.abs(((2 * (62 + 1)) / 120 - 1) * 100 - _ansG03['QT-G03.X1'].fields.totalReturnPct.value) <= _ansG03['QT-G03.X1'].fields.totalReturnPct.tolerance);
assert.equal(Math.floor(75 * 1.5), _ansG03['QT-G03.X2'].fields.shares.value);
assert.ok(Math.abs((75 * 1.5 - 112) * 40 - _ansG03['QT-G03.X2'].fields.cashInLieu.value) <= _ansG03['QT-G03.X2'].fields.cashInLieu.tolerance);
assert.equal(_ansG03['QT-G03.X3'].fields.direction.value, 'Returns overstated by about the dividend yield');
assert.equal(_ansG03['QT-G03.X4'].fields.unchanged.value, 'Ratio of two prices before the split');

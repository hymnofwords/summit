// Confirms lesson and lab figures.
import assert from 'node:assert/strict';
const near = (a, b, t = 6e-3) => assert.ok(Math.abs(a - b) < t, `${a} != ${b}`);
near(850 / 190, 4.47); near(8500 * 10, 85000);
const D = 0.625 * 2 + 0.375 * 18, C = 0.625 * 5 + 0.375 * 420;
near(D, 8); near(C, 160.6, 0.05);
const chg = (d, c, y) => (-d * y + 0.5 * c * y * y) * 100;
near(chg(D, C, 0.01), -7.2); near(chg(8, 75, 0.01), -7.63); near(0.375 * 18 * 0.5, 3.375);
near(1e7 * 0.05 - 1e7 * 0.02, 300000);
near(-650 + 5 * 80, -250);
near(-90 + 90 + 0.5 * 0.05 * 18 ** 2 - 920 * 4 * 0.03, -102.3, 0.05);
near(1000 * 1050 * 0.15, 157500);
near((47 - 40) / (50 - 40), 0.7); near((28 - 20) / (30 - 20), 0.8);

// Independent recount of assessment/answers.json
import { readFileSync as _rfsO05 } from 'node:fs';
const _ansO05 = JSON.parse(_rfsO05(new URL('../assessment/answers.json', import.meta.url), 'utf8')).answers;
assert.ok(Math.abs(((5000000 * 0.004) / (5000000 * 0.03)) * 100 - _ansO05['QT-O05.X1'].fields.roePct.value) <= 0.1);
assert.equal(5000000 * (0.08 - 0.03), _ansO05['QT-O05.X1'].fields.extraCash.value);
assert.ok(Math.abs(((76 - 62) / (80 - 62)) * 100 - _ansO05['QT-O05.X3'].fields.probPct.value) <= 0.3);
assert.equal(80 - 76, _ansO05['QT-O05.X3'].fields.gain.value);
assert.equal(76 - 62, _ansO05['QT-O05.X3'].fields.loss.value);
assert.ok(Math.abs(((76 - 70) / (80 - 70)) * 100 - _ansO05['QT-O05.X3'].fields.probAt70Pct.value) <= 0.2);

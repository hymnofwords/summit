// Confirms lab and lesson figures.
import assert from 'node:assert/strict';
const near = (a, b, t = 6e-3) => assert.ok(Math.abs(a - b) < t, `${a} != ${b}`);
const rev = (q, f, b) => (q * (f + b) + 80000 * (80 - f)) / 1e6;
[[100000, 60, -2, 7.4], [100000, 60, -15, 6.1], [100000, 110, -2, 8.4], [100000, -5, -10, 5.3], [50000, 60, -2, 4.5]].forEach(([q, f, b, w]) => near(rev(q, f, b), w, 1e-9));
near(80000 * 30 / 1e6, 2.4, 1e-9);
near(80 * Math.exp(0.07), 85.8, 0.01); near(0.07 - Math.log(76 / 80), 0.121, 1e-3);
near(0.07 - Math.log(53 / 50), 0.0117, 1e-3); near(1 - 0.9 ** 2, 0.19, 1e-9);
near(100000 * 30 / 1e6, 3, 1e-9);

// Independent recount of assessment/answers.json
import { readFileSync as _rfsO07 } from 'node:fs';
const _ansO07 = JSON.parse(_rfsO07(new URL('../assessment/answers.json', import.meta.url), 'utf8')).answers;
assert.ok(Math.abs((0.04 + 0.02 - Math.log(94 / 100)) * 100 - _ansO07['QT-O07.X1'].fields.conveniencePct.value) <= 0.15);
assert.equal(-3 - 6, _ansO07['QT-O07.X2'].fields.localPrice.value);
assert.equal(50 - (-3), _ansO07['QT-O07.X2'].fields.hedgeGain.value);
assert.equal(-9 + 53, _ansO07['QT-O07.X2'].fields.effectivePrice.value);

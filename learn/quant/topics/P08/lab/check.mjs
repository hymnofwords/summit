import assert from 'node:assert/strict';
const value = (I, slope) => {
  const p = 0.5 + slope * I, fill = p * 0.2 + (1 - p);
  return { all: 0.5 + (2 * p - 1), filled: 0.5 + (p * 0.2 - (1 - p)) / fill };
};
const v = value(0.6, 0.35);
assert.ok(Math.abs(v.all - 0.92) < 1e-9);
assert.ok(Math.abs(v.filled - 0.157) < 0.002, `${v.filled}`);
assert.ok(value(0.35, 0.35).filled < 0 && value(0.37, 0.35).filled > 0);
assert.ok(value(-0.7, 0.35).all > 0 && value(-0.73, 0.35).all < 0);
assert.ok(Math.abs(value(0.6, 0.1).filled + 0.094) < 0.002, `${value(0.6, 0.1).filled}`);
// lesson numbers
assert.ok(Math.abs(0.5 + (0.18 - 0.36) / 0.54 - 1 / 6) < 1e-9);
assert.ok(Math.abs((100.01 * 900 + 99.99 * 100) / 1000 - 100.008) < 1e-9);

// Independent recount of assessment/answers.json
import { readFileSync as _rfsP08 } from 'node:fs';
const _ansP08 = JSON.parse(_rfsP08(new URL('../assessment/answers.json', import.meta.url), 'utf8')).answers;
assert.ok(Math.abs((300 - 700) / 1000 - _ansP08['QT-P08.X1'].fields.imbalance.value) <= 0.01);
assert.ok(Math.abs((50.02 * 300 + 49.98 * 700) / 1000 - _ansP08['QT-P08.X1'].fields.weightedPrice.value) <= 0.001);
assert.ok(Math.abs(0.5 + (0.7 - 0.3) - _ansP08['QT-P08.X2'].fields.uncond.value) <= 0.01);
assert.ok(Math.abs(0.5 + (0.7 * 0.2 - 0.3 * 0.8) / (0.7 * 0.2 + 0.3 * 0.8) - _ansP08['QT-P08.X2'].fields.givenFill.value) <= 0.01);
assert.ok(Math.abs(((0.9 - 1) ** 2 + 0.2 ** 2 + 0.6 ** 2) / 3 - _ansP08['QT-P08.X4'].fields.brier.value) <= 0.002);
assert.ok(Math.abs(1000 * 0.05 - _ansP08['QT-P08.X5'].fields.plainTotal.value) <= 0.1);
assert.ok(Math.abs(300 * 0.12 - _ansP08['QT-P08.X5'].fields.modelTotal.value) <= 0.1);

// Confirms lesson and assessment figures.
import assert from 'node:assert/strict';
const near = (a, b, t = 0.006) => assert.ok(Math.abs(a - b) < t, `${a} != ${b}`);
const G = [0, 1, 0.7, 0.5, 0.4];
near(G[2] + G[1], 1.7); near(G[3] + G[2], 1.2); near(-G[3] + G[2], 0.2);
near(0.8 * 0.4 + 0.2 * -1.6, 0); near(2 * (1 - -0.5), 3);
near(Math.sqrt(4), 2); near(Math.sqrt(100), 10); near((1 - 0.5) / 2, 0.25);
near(G[1] + G[3], 1.5); near(3 * (-1 - 0.4), -4.2);

// Independent recount of assessment/answers.json
import { readFileSync as _rfsP06 } from 'node:fs';
const _ansP06 = JSON.parse(_rfsP06(new URL('../assessment/answers.json', import.meta.url), 'utf8')).answers;
assert.ok(Math.abs((0.5 + 1.0) - _ansP06['QT-P06.X1'].fields.change.value) <= 0.01);
assert.ok(Math.abs(3 * (1 - 0.4) - _ansP06['QT-P06.X2'].fields.buyMove.value) <= 0.01);
assert.ok(Math.abs(3 * (-1 - 0.4) - _ansP06['QT-P06.X2'].fields.sellMove.value) <= 0.01);
assert.ok(Math.abs((0.7 * 1.8 + 0.3 * -4.2) - _ansP06['QT-P06.X2'].fields.expectedMove.value) <= 0.01);

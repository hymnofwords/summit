// Confirms lesson, lab and assessment figures.
import assert from 'node:assert/strict';
const near = (a, b, t = 6e-3) => assert.ok(Math.abs(a - b) < t, `${a} != ${b}`);
[[5, 7], [10, 2], [12, 0], [15, -3]].forEach(([bp, net]) => near(12 - (bp * 100) / 100, net, 1e-9));
near(0.02 * Math.sqrt(0.01) * 1e4, 20); near(0.02 * Math.sqrt(0.04) * 1e4, 40);
const net = (x) => 25 - 200 * Math.sqrt(x);
near(net(0.0025), 15); near(net(0.01), 5); near(net(0.015625), 0);
let best = 0, bx = 0;
for (let x = 1e-5; x < 0.0156; x += 1e-5) if (x * net(x) > best) { best = x * net(x); bx = x; }
near(bx, 0.00694, 2e-5); near(net(bx), 8.33, 0.02); near(best * 100, 5.8, 0.05);
near(3 / Math.sqrt(12), 0.866); near(900 / 60, 15, 1e-9); near(4 * 8, 32, 1e-9);
near(1 / 144, (4 / 9) * (1 / 64), 1e-9); assert.equal(-10 * 3, -30);

// Independent recount of assessment/answers.json
import { readFileSync as _rfsH07 } from 'node:fs';
const _ansH07 = JSON.parse(_rfsH07(new URL('../assessment/answers.json', import.meta.url), 'utf8')).answers;
assert.ok(Math.abs((9 - 60 * 0.08) - _ansH07['QT-H07.X1'].fields.netPct.value) <= 0.01);
assert.ok(Math.abs(((9 / 60) * 100) - _ansH07['QT-H07.X1'].fields.breakEvenBp.value) <= 0.05);
assert.ok(Math.abs((9 - 60 * 0.16) - _ansH07['QT-H07.X1'].fields.doubleCostNetPct.value) <= 0.01);
assert.equal(_ansH07['QT-H07.X1'].fields.verdict.value, 'Reject');
assert.ok(Math.abs(Math.sqrt(9) - _ansH07['QT-H07.X2'].fields.unitFactor.value) <= 0.01);
assert.ok(Math.abs(9 * Math.sqrt(9) - _ansH07['QT-H07.X2'].fields.cashFactor.value) <= 0.01);

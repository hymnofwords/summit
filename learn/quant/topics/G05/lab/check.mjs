import assert from 'node:assert/strict';
const wealth = (cash, holdings, liab = 0) => cash + holdings - liab;
assert.equal(wealth(10000 - 200 * 20 + 80 * 23, 120 * 22), 10000 + 80 * 3 + 120 * 2);
assert.equal(wealth(10000 + 100 * 50 - 40 * 46, -60 * 47, 12), 10000 + 40 * 4 + 60 * 3 - 12);
assert.equal(wealth(10000 + 5000, -100 * 48.5, 150), 10000);
assert.equal(wealth(10000 + 2 * 50 * (296 - 300), 0), 9600);
assert.equal(2 * 50 * 296, 29600);
// lesson
assert.equal(wealth(5000 - 3004 + 50, 100 * 31), 5000 + 100 + 50 - 4);
assert.equal((40000 * 0.06 / 360 * 30).toFixed(2), '200.00');
assert.equal(2000 / 1.25 - 2000 / 1.28, 37.5);

// KITE/LARK 10-session market: Day 7 stale-mark age + Day 9 final cash/wealth check
const cashDay4 = +(10000 - (38 * 101.05 + 1) - (60 * 42.55 + 1)).toFixed(2);
assert.equal(cashDay4, 3605.10);
const owedDay7 = 38 * 1 + 60 * 20;
const kiteDay7Mark = 76 * 54;
const kiteDay7MarkAge = 7 - 6; // last observed KITE close was Day 6
assert.equal(owedDay7, 1238);
assert.equal(kiteDay7Mark, 4104);
assert.equal(kiteDay7MarkAge, 1);
assert.equal(+(cashDay4 + owedDay7 + kiteDay7Mark).toFixed(2), 8947.10);
const cashDay9 = +(cashDay4 + owedDay7 + (40 * 52.45 - 1) + (36 * 52.45 - 1)).toFixed(2);
assert.equal(cashDay9, 8827.30);

// Independent recount of assessment/answers.json
import { readFileSync as _rfsG05 } from 'node:fs';
const _ansG05 = JSON.parse(_rfsG05(new URL('../assessment/answers.json', import.meta.url), 'utf8')).answers;
const _avgG05 = (300 * 15 + 100 * 19) / 400;
const _cashG05 = 20000 - 300 * 15 - 100 * 19 + 250 * 18;
assert.ok(Math.abs(250 * (18 - _avgG05) - _ansG05['QT-G05.X1'].fields.realised.value) <= 0.01);
assert.ok(Math.abs(150 * (17 - _avgG05) - _ansG05['QT-G05.X1'].fields.unrealised.value) <= 0.01);
assert.ok(Math.abs(_cashG05 - _ansG05['QT-G05.X1'].fields.cash.value) <= 0.01);
assert.ok(Math.abs(_cashG05 + 150 * 17 - _ansG05['QT-G05.X1'].fields.wealth.value) <= 0.01);
assert.ok(Math.abs(50 * (44 - 40) - _ansG05['QT-G05.X2'].fields.realised.value) <= 0.01);
assert.equal(50 - 80, _ansG05['QT-G05.X2'].fields.newPos.value);
assert.equal(44, _ansG05['QT-G05.X2'].fields.shortBasis.value);
assert.equal(3 * 20 * 4000, _ansG05['QT-G05.X3'].fields.overstatement.value);
assert.equal(50000 - 1000 + 2800, _ansG05['QT-G05.X4'].fields.expectedWealth.value);
assert.equal(52300 - 51800, _ansG05['QT-G05.X4'].fields.gap.value);

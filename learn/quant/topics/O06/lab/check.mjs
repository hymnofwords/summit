import assert from 'node:assert/strict';
let seed = 5;
const rnd = () => (seed = (seed * 16807) % 2147483647) / 2147483647;
const gauss = () => Math.sqrt(-2 * Math.log(rnd())) * Math.cos(2 * Math.PI * rnd());
const N = (x) => { const t = 1 / (1 + 0.2316419 * Math.abs(x)); const p = 0.3989423 * Math.exp(-x * x / 2) * t * (0.3193815 + t * (-0.3565638 + t * (1.781478 + t * (-1.821256 + t * 1.330274)))); return x > 0 ? 1 - p : p; };
const C = (S, K, v) => S * N(Math.log(S / K) / v + v / 2) - K * N(Math.log(S / K) / v - v / 2);
const cont = C(100, 100, 0.2) - (100 / 90) * C(81, 100, 0.2);
assert.ok(Math.abs(cont - 6.47) < 0.01);
let daily = 0, coarse = 0; const P = 20000;
for (let p = 0; p < P; p++) {
  let x = Math.log(100), a = true, b = true;
  for (let i = 1; i <= 250; i++) {
    x += -0.02 / 250 + 0.2 * Math.sqrt(1 / 250) * gauss();
    if (x <= Math.log(90)) { a = false; if (i % 25 === 0) b = false; }
  }
  const pay = Math.max(Math.exp(x) - 100, 0); if (a) daily += pay; if (b) coarse += pay;
}
assert.ok(daily / P > cont && coarse / P > daily / P, `${daily / P} ${coarse / P}`);
assert.ok(Math.abs(daily / P - 6.7) < 0.3 && Math.abs(coarse / P - 7.3) < 0.3);
let ar = 0, ge = 0;
for (let p = 0; p < P; p++) {
  let x = Math.log(100), s = 0, l = 0;
  for (let i = 0; i < 50; i++) { x += -0.02 / 50 + 0.2 * Math.sqrt(1 / 50) * gauss(); s += Math.exp(x); l += x; }
  ar += Math.max(s / 50 - 100, 0); ge += Math.max(Math.exp(l / 50) - 100, 0);
}
assert.ok(Math.abs(ge / P - 4.50) < 0.2 && ar > ge);
assert.ok(Math.abs((ar - ge) / P - 0.17) < 0.02, `${(ar - ge) / P}`);
// Exact discrete geometric-average Asian call on 50 observations j/50 (j=1..50, excluding t=0) = 4.50074
{
  const n = 50, sig = 0.2;
  const meanLnG = Math.log(100) - 0.5 * sig * sig * (n + 1) / (2 * n);
  const varLnG = sig * sig * (n + 1) * (2 * n + 1) / (6 * n * n);
  const sdG = Math.sqrt(varLnG);
  const d1 = (meanLnG + varLnG - Math.log(100)) / sdG;
  const geomExact = Math.exp(meanLnG + 0.5 * varLnG) * N(d1) - 100 * N(d1 - sdG);
  assert.ok(Math.abs(geomExact - 4.50074) < 0.0001, `geomExact=${geomExact}`);
}
// lesson numbers
assert.ok(Math.abs((C(100, 100, 0.1) + C(100, 100, 0.3)) / 2 - 7.96) < 0.01);
assert.ok(Math.abs((C(100, 130, 0.1) + C(100, 130, 0.3)) / 2 - 1.79) < 0.01);
assert.ok(Math.abs(C(100, 130, 0.236) - 1.79) < 0.02);
assert.ok(Math.abs((C(100, 99.5, 0.2) - C(100, 100.5, 0.2)) * 10 - 4.6) < 0.01);
assert.ok(Math.abs((4 / 9) * 150 + (5 / 9) * 80 - 111.11) < 0.01);

// Independent recount of assessment/answers.json
import { readFileSync as _rfsO06 } from 'node:fs';
const _ansO06 = JSON.parse(_rfsO06(new URL('../assessment/answers.json', import.meta.url), 'utf8')).answers;
assert.equal(52 - 50, _ansO06['QT-O06.X1'].fields.ordinary.value);
assert.equal((50 + 44 + 58 + 52) / 4 - 50, _ansO06['QT-O06.X1'].fields.average.value);
assert.equal(58 - 50, _ansO06['QT-O06.X1'].fields.lookback.value);
assert.equal(0, _ansO06['QT-O06.X1'].fields.downAndOut.value);
assert.ok(Math.abs(9.1 - 2.3 - _ansO06['QT-O06.X2'].fields.knockOut.value) <= 0.01);
const _pO06 = (200 - 150) / (260 - 150);
assert.ok(Math.abs((_pO06 * 260 + (1 - _pO06) * 180 - 200) - _ansO06['QT-O06.X4'].fields.abandonValue.value) <= 0.1);

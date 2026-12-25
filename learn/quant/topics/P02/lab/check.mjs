import assert from 'node:assert/strict';
let seed = 99;
const rnd = () => (seed = (seed * 16807) % 2147483647) / 2147483647;
const N = 20000, half = 0.04;
const sign = Array.from({ length: N }, () => (rnd() < 0.5 ? 1 : -1));
function run(impact) {
  let v = 100; const mid = [], px = [];
  for (const s of sign) { mid.push(v); px.push(v + s * half); v += impact * s; }
  const spreads = (h) => { let sum = 0, n = 0; for (let i = 0; i + h < N; i++, n++) sum += 2 * sign[i] * (px[i] - mid[i + h]); return sum / n; };
  const effective = px.reduce((a, p, i) => a + 2 * sign[i] * (p - mid[i]), 0) / N;
  const rv = (step) => { let s = 0; for (let i = step; i < N; i += step) s += (px[i] - px[i - step]) ** 2; return s; };
  return { effective, spreads, rv };
}
const flat = run(0);
for (const h of [1, 10, 100]) assert.ok(Math.abs(flat.spreads(h) - 0.08) < 0.003);
assert.ok(flat.rv(1) / flat.rv(10) > 7 && flat.rv(1) / flat.rv(10) < 13);
assert.ok(flat.rv(10) / flat.rv(100) > 7 && flat.rv(10) / flat.rv(100) < 14);
const hit = run(0.01);
assert.ok(Math.abs(hit.effective - 0.08) < 1e-9);
assert.ok(Math.abs(hit.spreads(1) - 0.06) < 0.002);
assert.ok(Math.abs(hit.spreads(10) - 0.06) < 0.006);

// Independent recount of assessment/answers.json
import { readFileSync as _rfsP02 } from 'node:fs';
const _ansP02 = JSON.parse(_rfsP02(new URL('../assessment/answers.json', import.meta.url), 'utf8')).answers;
assert.ok(Math.abs((250.10 - 249.90) - _ansP02['QT-P02.X1'].fields.quoted.value) <= 0.005);
assert.ok(Math.abs(2 * (250.08 - 250.00) - _ansP02['QT-P02.X1'].fields.effective.value) <= 0.005);
assert.ok(Math.abs(2 * (250.08 - 250.05) - _ansP02['QT-P02.X1'].fields.realised.value) <= 0.005);
assert.ok(Math.abs((0.20 / 250) * 1e4 - _ansP02['QT-P02.X2'].fields.quotedBp.value) <= 0.05);
assert.ok(Math.abs(40000 / 25000 - _ansP02['QT-P02.X3'].fields.factor1525.value) <= 0.02);
assert.ok(Math.abs(9000 / 12000 - _ansP02['QT-P02.X3'].fields.factor1100.value) <= 0.02);
assert.ok(Math.abs(0.5 * 0 + 0.5 * -0.02 - _ansP02['QT-P02.X5'].fields.avgNext.value) <= 0.001);

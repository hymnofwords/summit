// Confirms lesson, lab and assessment figures.
import assert from 'node:assert/strict';
const near = (a, b, t) => assert.ok(Math.abs(a - b) < t, `${a} != ${b}`);
const pdf = (x) => Math.exp(-x * x / 2) / Math.sqrt(2 * Math.PI);
const N = (x) => { if (x < 0) return 1 - N(-x); let s = 0, h = x / 2000; for (let i = 0; i < 2000; i++) s += pdf((i + 0.5) * h) * h; return 0.5 + s; };
const black = (F, K, v, T) => { if (F <= 0 || K <= 0) throw new Error('positive inputs needed'); const sd = v * Math.sqrt(T), d1 = (Math.log(F / K) + sd * sd / 2) / sd; return F * N(d1) - K * N(d1 - sd); };
const bach = (F, K, v, T) => { const sd = v * Math.sqrt(T), d = (F - K) / sd; return (F - K) * N(d) + sd * pdf(d); };
near(0.95 * 1e6 * 0.25 * black(0.04, 0.04, 0.2, 1), 756.7, 0.5);
near(black(0.04, 0.04, 0.2, 1), 0.003186, 1e-6); near(bach(0.04, 0.04, 0.008, 1), 0.003192, 1e-6);
near(1e7 * 4.4 * black(0.04, 0.04, 0.2, 1), 140195, 100);
assert.throws(() => black(-0.002, 0.04, 0.2, 1));
near(0.5 * 0.01 ** 2 * 2 * 2.25, 0.000225, 1e-9);
near((0.25 * 0.04 ** 2 * 0.2 ** 2 * 5) / 1.01, 0.0000792, 1e-7);
near(100 * Math.exp(-0.4 * 0.2 * 0.1 * 2), 98.41, 5e-3);
near(100 * Math.exp(0.5 * 0.2 * 0.1 * 2), 102.02, 5e-3); near(100 * Math.exp(-0.5 * 0.2 * 0.1 * 2), 98.02, 5e-3);
near(0.96 * 2e6 * 0.5 * black(0.03, 0.03, 0.25, 1), 2864.9, 1);
near(50 * Math.exp(0.5 * 0.3 * 0.12), 50.91, 5e-3);

// Independent recount of assessment/answers.json
import { readFileSync as _rfsO02 } from 'node:fs';
const _ansO02 = JSON.parse(_rfsO02(new URL('../assessment/answers.json', import.meta.url), 'utf8')).answers;
assert.ok(Math.abs(0.25 * 0.03 * 10000 - _ansO02['QT-O02.X1'].fields.normalBp.value) <= 2);
assert.ok(Math.abs(50 * Math.exp(-(-0.5) * 0.30 * 0.12 * 1) - _ansO02['QT-O02.X3'].fields.quantoForward.value) <= 0.05);

// Confirms lesson and assessment figures.
import assert from 'node:assert/strict';
const near = (a, b, t = 1e-4) => assert.ok(Math.abs(a - b) < t, `${a} != ${b}`);
const walk = (lv, q) => { let c = 0, l = q; for (const [p, s] of lv) { const k = Math.min(l, s); c += k * p; l -= k; if (!l) return c / q; } throw new Error('short'); };
const book = [[10, 100], [10.01, 200], [10.03, 300]];
near(walk(book, 400), 10.0125); near(walk(book, 300), 10.0067); assert.throws(() => walk(book, 700));
near((0.01 + 0.005 - 0.005) / 3, 0.0033);
near(0.02 * Math.sqrt(0.01), 0.002); near(0.02 * Math.sqrt(0.04), 0.004); near(0.02 * Math.sqrt(0.09), 0.006); near(0.02 * Math.sqrt(0.0225), 0.003);
near((50.06 - 50) / 50, 0.0012, 1e-6);
near(walk([[20, 50], [20.02, 150]], 200), 20.015);

// Independent recount of assessment/answers.json
import { readFileSync as _rfsP05 } from 'node:fs';
const _ansP05 = JSON.parse(_rfsP05(new URL('../assessment/answers.json', import.meta.url), 'utf8')).answers;
const _avg = (50 * 20.00 + 150 * 20.02) / 200;
assert.ok(Math.abs(_avg - _ansP05['QT-P05.X1'].fields.avgPrice.value) <= 0.001);
assert.ok(Math.abs(_avg - (19.99 + 20.00) / 2 - _ansP05['QT-P05.X1'].fields.costVsMid.value) <= 0.001);

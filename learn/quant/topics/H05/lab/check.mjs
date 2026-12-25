// Confirms lesson figures and that the search-aware null is the stricter one.
import assert from 'node:assert/strict';
const near = (a, b, t = 6e-3) => assert.ok(Math.abs(a - b) < t, `${a} != ${b}`);
near(2 * 4 - 9, -1, 1e-9); near(13 / 1000, 0.013, 1e-9); near(Math.sqrt(0.01 * 0.99 / 999), 0.003, 5e-4);
const dd = (v) => { let p = v[0], w = 0; for (const x of v) { p = Math.max(p, x); w = Math.max(w, 1 - x / p); } return w; };
near(dd([100, 110, 99, 104, 90, 120]), 0.182, 5e-4); near(dd([100, 120, 96, 130, 117]), 0.2, 1e-9);
let s = 3;
const u = () => { s = (s + 0x6D2B79F5) | 0; let t = Math.imul(s ^ (s >>> 15), 1 | s); t ^= t + Math.imul(t ^ (t >>> 7), 61 | t); return ((t ^ (t >>> 14)) >>> 0) / 4294967296; };
const run = (r, k) => { let tot = 0; for (let t = k; t < r.length; t++) { let m = 0; for (let j = 1; j <= k; j++) m += r[t - j]; if (m > 0) tot += r[t]; } return tot; };
const shuffle = (a) => { const b = a.slice(); for (let i = b.length - 1; i > 0; i--) { const j = Math.floor(u() * (i + 1)); [b[i], b[j]] = [b[j], b[i]]; } return b; };
let sumA = 0, sumB = 0;
for (let rep = 0; rep < 20; rep++) {
  const r = Array.from({ length: 500 }, () => u() - 0.5);
  const all = Array.from({ length: 20 }, (_, i) => run(r, i + 1));
  const best = Math.max(...all), k = all.indexOf(best) + 1;
  let a = 0, b = 0;
  for (let m = 0; m < 99; m++) {
    const x = shuffle(r);
    if (run(x, k) >= best) a++;
    if (Math.max(...Array.from({ length: 20 }, (_, i) => run(x, i + 1))) >= best) b++;
  }
  sumA += (a + 1) / 100; sumB += (b + 1) / 100;
}
assert.ok(sumB > 2 * sumA, 'search-aware p-values should be much larger on average');

// Independent recount of assessment/answers.json
import { readFileSync as _rfsH05 } from 'node:fs';
const _ansH05 = JSON.parse(_rfsH05(new URL('../assessment/answers.json', import.meta.url), 'utf8')).answers;
assert.ok(Math.abs((3 + 1) / (199 + 1) - _ansH05['QT-H05.X1'].fields.pValue.value) <= 0.001);
assert.ok(Math.abs(1 / (199 + 1) - _ansH05['QT-H05.X1'].fields.resolution.value) <= 0.0005);
assert.equal(0.5, _ansH05['QT-H05.X2'].fields.pctLower.value);
assert.equal(2 * 3 - 7, _ansH05['QT-H05.X2'].fields.basicLower.value);

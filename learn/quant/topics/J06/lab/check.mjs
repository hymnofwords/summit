// Exact discrete tail measures and a heavy-tail simulation.
import assert from 'node:assert/strict';
const near = (a, b, t = 6e-3) => assert.ok(Math.abs(a - b) < t, `${a} != ${b}`);
const dist = [[100, 0.01], [10, 0.03], [0, 0.96]];
const es = (a) => { let left = 1 - a, s = 0; for (const [l, p] of dist) { const take = Math.min(p, left); s += take * l; left -= take; } return s / (1 - a); };
near(es(0.95), 26); near(es(0.99), 100);
near(0.96 ** 2, 0.9216);
let s = 9;
const u = () => { s = (s + 0x6D2B79F5) | 0; let t = Math.imul(s ^ (s >>> 15), 1 | s); t ^= t + Math.imul(t ^ (t >>> 7), 61 | t); return ((t ^ (t >>> 14)) >>> 0) / 4294967296; };
const z = () => Math.sqrt(-2 * Math.log(1 - u())) * Math.cos(2 * Math.PI * u());
const t3 = () => { const n = z(); const c = z() ** 2 + z() ** 2 + z() ** 2; return n / Math.sqrt(c / 3) / Math.sqrt(3); };
const x = Array.from({ length: 400000 }, t3).sort((a, b) => b - a);
near(x[4000], 2.62, 0.06); near(x.slice(0, 4000).reduce((a, b) => a + b) / 4000, 4.04, 0.2);
const v = 2 + 3.2 * (0.2 ** -0.25 - 1); near(v, 3.585, 1e-3); near((v + 0.8 - 0.5) / 0.75, 5.18);
const p0 = 0.99 ** 250; near(p0, 0.081, 1e-3);
let term = p0, cum = p0; for (let k = 1; k <= 4; k++) { term *= ((251 - k) / k) * (0.01 / 0.99); cum += term; }
near(1 - cum, 0.108, 1e-3); near(0.99 ** 100, 0.366, 1e-3);

// Independently recount assessment/answers.json
import { readFileSync } from 'node:fs';
const key = JSON.parse(readFileSync(new URL('../assessment/answers.json', import.meta.url), 'utf8')).answers;
const qdist = [[200, 0.02], [20, 0.08], [0, 0.90]];
let left = 0.05, qsum = 0, qvar = 0;
for (const [loss, p] of qdist) {
  if (left > 0) { qvar = loss; const take = Math.min(p, left); qsum += take * loss; left -= take; }
}
near(qvar, key['QT-J06.X1'].fields.var.value, key['QT-J06.X1'].fields.var.tolerance);
near(qsum / 0.05, key['QT-J06.X1'].fields.es.value, key['QT-J06.X1'].fields.es.tolerance);
assert.equal(Math.round(0.01 * 500), key['QT-J06.X2'].fields.obs.value);
near(0.99 ** 60, key['QT-J06.X3'].fields.chance.value, key['QT-J06.X3'].fields.chance.tolerance);
console.log('J06 lab check PASS');

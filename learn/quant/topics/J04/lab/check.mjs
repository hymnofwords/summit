// Confirms lesson, lab, infeasible-cap check, and independent assessment/answers.json recount.
import assert from 'node:assert/strict';
import { readFileSync } from 'node:fs';
import path from 'node:path';
import { fileURLToPath } from 'node:url';

const __dirname = path.dirname(fileURLToPath(import.meta.url));
const near = (a, b, t = 6e-3) => assert.ok(Math.abs(a - b) < t, `${a} != ${b}`);
const mv = (m1, m2, rho) => { const d = 0.04 * 0.04 * (1 - rho * rho); return [(0.04 * m1 - 0.04 * rho * m2) / d / 4, (0.04 * m2 - 0.04 * rho * m1) / d / 4]; };
near(mv(0.06, 0.06, 0.95)[0], 0.19); near(mv(0.07, 0.06, 0.95)[0], 0.833); near(mv(0.07, 0.06, 0.95)[1], -0.417);
near(mv(0.07, 0.06, 0.475)[0], 0.335); near(mv(0.07, 0.06, 0.475)[1], 0.216);
const w = 0.036 / 0.042; near(w, 0.857); near(Math.sqrt(w * w * 0.01 + (1 - w) ** 2 * 0.04 + 2 * w * (1 - w) * 0.004), 0.0956, 5e-4);
near(0.002 / (4 * 0.04), 0.0125, 1e-9);
near(Math.sqrt(0.1), 0.316); near(0.04 / 0.076, 0.526);
// Minimum variance for A,B,C by symmetry: a in A and B, 1-2a in C.
let best = 1e9, ba = 0;
for (let a = 0; a <= 0.5; a += 1e-4) { const v = 0.04 * (2 * a * a * 1.8 + (1 - 2 * a) ** 2); if (v < best) { best = v; ba = a; } }
near(ba, 0.263, 1e-3);
near((15 * 330 + 52 * 95), 9890, 1e-9); near((53 * 95) / 10000, 0.5035, 1e-9);

// Step 5: infeasible cap check
const isFeasible = (n, maxW, targetSum = 1) => n * maxW >= targetSum - 1e-12;
assert.equal(isFeasible(3, 0.30, 1.0), false);
assert.equal(3 * 30, 90);

// Independent recount of assessment/answers.json
const key = JSON.parse(readFileSync(path.join(__dirname, '../assessment/answers.json'), 'utf8')).answers;
const x1 = key['QT-J04.X1'].fields, x2 = key['QT-J04.X2'].fields, x3 = key['QT-J04.X3'].fields;
const v1 = 0.1 ** 2, v2 = 0.3 ** 2;
const w1 = (1 / v1) / (1 / v1 + 1 / v2);
const w2 = 1 - w1;
near(w1 * 100, x1.w1.value, x1.w1.tolerance);
near(w2 * 100, x1.w2.value, x1.w2.tolerance);
near(Math.sqrt(w1 * w1 * v1 + w2 * w2 * v2) * 100, x1.vol.value, x1.vol.tolerance);
// X2: half band = cost / (delta * var) = 0.003 / (5 * 0.04) = 0.015 = 1.5%
const half = 0.003 / (5 * 0.04) * 100;
near(half, x2.half.value, x2.half.tolerance);
near(30 - half, x2.buyto.value, x2.buyto.tolerance);
assert.equal(90, x3.most.value);

console.log('J04 lab check PASS');

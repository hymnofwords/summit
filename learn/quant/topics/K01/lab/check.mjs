// Confirms lesson, lab (via Python for exact RNG match), and assessment figures.
import assert from 'node:assert/strict';
import { execFileSync } from 'node:child_process';
import { readFileSync } from 'node:fs';
import path from 'node:path';
import { fileURLToPath } from 'node:url';

const __dirname = path.dirname(fileURLToPath(import.meta.url));
const near = (a, b, t = 0.006) => assert.ok(Math.abs(a - b) < t, `${a} != ${b}`);

// Lesson figures
near(0.8 * 1 - 0.2 * 5, -0.2);
near(Math.log(0.5) / Math.log(0.95), 13.51);
near(Math.log(2) / 0.05, 13.86);
near(Math.log(0.5) / Math.log(0.8), 3.106);
near((45.5 - 50) / 2, -2.25);
near(100 * 2 * 0.0005, 0.1, 1e-9);
near(0.5 * 0.0004 * 250, 0.05, 1e-9);

// Independently recount assessment/answers.json
const key = JSON.parse(readFileSync(path.join(__dirname, '../assessment/answers.json'), 'utf8')).answers;
const x1 = key['QT-K01.X1'].fields;
const x2 = key['QT-K01.X2'].fields;
near(0.4 * 3 - 0.6 * 1, x1.avg.value, x1.avg.tolerance);
near(60 * 2 * 0.0008 * 100, x1.cost.value, x1.cost.tolerance);
near(Math.log(0.5) / Math.log(0.9), x2.half.value, x2.half.tolerance);

// Run lab checks in Python (exact Mersenne Twister match with solution.md)
const py = `
import random, math
def series(phi, seed=9, n=5000, vol=0.01):
    rng = random.Random(seed); r, out = 0.0, []
    for _ in range(n):
        r = phi * r + rng.gauss(0, vol * math.sqrt(1 - phi * phi)); out.append(r)
    return out
def run(r, side, cost=0.0005, bug=False, lag=1, rebal=1):
    pos, g_sum, n_sum, t_sum, wg, wn = 0, 0.0, 0.0, 0.0, 1.0, 1.0
    start = 1 if bug else lag
    for t in range(start, len(r)):
        new = side * (1 if r[t] > 0 else -1) if bug else (side * (1 if r[t-lag] > 0 else -1) if (t - start) % rebal == 0 else pos)
        turn = abs(new - pos); g = new * r[t]; nt = g - cost * turn
        g_sum += g; n_sum += nt; t_sum += turn; wg *= 1 + g; wn *= 1 + nt; pos = new
    y = len(r) / 250.0
    return g_sum/y*100, n_sum/y*100, (wg**(1/y)-1)*100, (wn**(1/y)-1)*100, t_sum/y
tr = series(0.15); rv = series(-0.15)
assert abs(run(tr, 1)[0] - 30.24) < 0.05 and abs(run(tr, 1)[1] - 19.05) < 0.05
assert abs(run(tr, 1)[2] - 33.65) < 0.05 and abs(run(tr, 1)[3] - 19.52) < 0.05
assert abs(run(tr, 1, rebal=5)[4] - 52.0) < 0.2
assert abs(run(tr, 1, lag=2)[0] - 0.46) < 0.05
assert abs(run(tr, 1, bug=True)[0] - 197.80) < 0.1
assert abs(run(rv, -1)[0] - 25.06) < 0.05 and abs(run(rv, -1)[1] - 11.69) < 0.05
assert abs(run(rv, -1, lag=2)[0] - (-1.42)) < 0.05
rng = random.Random(9); s, sp = 0.0, []
for _ in range(5000): s = 0.85 * s + rng.gauss(0, 1.0); sp.append(s)
pos, gs, ns, ts = 0, 0.0, 0.0, 0.0
for t in range(1, len(sp)):
    nw = -1 if sp[t-1] > 1 else (1 if sp[t-1] < -1 else 0)
    turn = abs(nw - pos); g = nw * (sp[t] - sp[t-1]); gs += g; ns += g - 0.05*turn; ts += turn; pos = nw
assert abs(gs/20 - 49.00) < 0.1 and abs(ns/20 - 45.12) < 0.1
print("OK")
`;
const out = execFileSync('python', ['-c', py], { encoding: 'utf8' });
assert.match(out, /OK/);
console.log('K01 lab check PASS');

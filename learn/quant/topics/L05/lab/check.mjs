import assert from 'node:assert/strict';
import { readFileSync } from 'node:fs';
import path from 'node:path';
import { fileURLToPath } from 'node:url';

const __dirname = path.dirname(fileURLToPath(import.meta.url));
const near = (a, b, t = 1e-6) => assert.ok(Math.abs(a - b) <= t, `${a} != ${b}`);
const data = [[2, [2, 4, -2, 2, 4, 2], -0.3, 1.4], [5, [5, -5, 10, 0, 5, 5], 0.4, 1.0], [1, [-1, 1, 0, -1, 2, 1], 0.1, 0.8], [4, [-4, -4, 0, -4, 4, 0], 0.2, 0.6]];
const sums = data.map(([v, c]) => c.reduce((a, b) => a + b, 0) / v);
assert.deepEqual(sums, [6, 4, 2, -2]);
const cls = sums.reduce((a, b) => a + b, 0) / 4;
assert.equal(cls, 2.5);
const byRank = (s) => s.map((x) => (s.filter((y) => y < x).length + 1 - 2.5) / 2);
const p = { 17: sums.map(Math.sign), 18: sums.map(() => Math.sign(cls)), 19: byRank(sums.map((s) => s - cls)), 20: byRank(data.map((d) => d[2])) };
const sum = (a) => a.reduce((x, y) => x + y, 0);
const exp = (w) => sum(w.map((x, i) => x * data[i][3]));
assert.deepEqual(p[19], [0.75, 0.25, -0.25, -0.75]); assert.deepEqual(p[20], [-0.75, 0.75, -0.25, 0.25]);
assert.deepEqual(byRank(sums.map((s) => cls - s)), p[19].map((x) => -x));
assert.deepEqual([17, 18, 19, 20].map((k) => sum(p[k])), [2, 4, 0, 0]);
assert.deepEqual([17, 18, 19, 20].map((k) => +exp(p[k]).toFixed(2)), [2.6, 3.8, 0.65, -0.35]);

// Part 2: 60-day multi-day 4-contract factor check
{
  let s = 77;
  const r = () => (s = (s * 16807) % 2147483647) / 2147483647;
  const gs = () => Math.sqrt(-2 * Math.log(r())) * Math.cos(2 * Math.PI * r());
  const betas = [1.4, 1.0, 0.8, 0.6], carries = [-0.3, 0.4, 0.1, 0.2], vols = [2, 5, 1, 4];
  const chg = [[], [], [], []];
  for (let t = 0; t < 60; t++) {
    const f = 0.25 + gs();
    for (let i = 0; i < 4; i++) chg[i].push(vols[i] * (betas[i] * f * 0.4 + 0.5 * gs()));
  }
  const st = Object.fromEntries(['17', '18', '19', '20'].map((k) => [k, { pos: [0, 0, 0, 0], gross: 0, turn: 0, bSum: 0, n: 0 }]));
  for (let t = 6; t < 60; t++) {
    const sig = [0, 1, 2, 3].map((i) => chg[i].slice(t - 6, t).reduce((a, b) => a + b, 0) / vols[i]);
    const c = sig.reduce((a, b) => a + b, 0) / 4;
    const w = { '17': sig.map((v) => (v >= 0 ? 1 : -1)), '18': [0, 1, 2, 3].map(() => (c >= 0 ? 1 : -1)), '19': byRank(sig.map((v) => v - c)), '20': byRank(carries) };
    for (const [k, nw] of Object.entries(w)) {
      const o = st[k];
      for (let i = 0; i < 4; i++) { o.turn += Math.abs(nw[i] - o.pos[i]); o.gross += nw[i] * (chg[i][t] / vols[i]); }
      o.bSum += nw.reduce((a, x, i) => a + x * betas[i], 0); o.n++; o.pos = nw;
    }
  }
  near(st['17'].gross, -4.69, 0.02); near(st['17'].bSum / st['17'].n, 1.311, 0.005);
  near(st['18'].gross, -0.74, 0.02); near(st['18'].bSum / st['18'].n, 1.548, 0.005);
  near(st['19'].gross, -0.55, 0.02); near(st['19'].bSum / st['19'].n, 0.181, 0.005);
  near(st['20'].gross, -3.56, 0.02); near(st['20'].bSum / st['20'].n, -0.350, 0.005);
}

// Independently recount assessment/answers.json
const key = JSON.parse(readFileSync(path.join(__dirname, '../assessment/answers.json'), 'utf8')).answers;
const x1 = key['QT-L05.X1'].fields, x2 = key['QT-L05.X2'].fields, x3 = key['QT-L05.X3'].fields, x4 = key['QT-L05.X4'].fields;
near(3 / 2, x1.m1.value, x1.m1.tolerance);
near(-2 / 4, x1.m2.value, x1.m2.tolerance);
near(1 / 1, x1.m3.value, x1.m3.tolerance);
near(1.5 - 0.5 + 1, x1.sum.value, x1.sum.tolerance);
near((0.2 + 0.8 + 1.7) / 3 - 0.6, x2.cls.value, 0.002);
// x2 class mean check
const s2 = [-0.4, 0.2, 1.1]; const c2 = sum(s2) / 3;
near(c2, x2.cls.value, x2.cls.tolerance);
near(s2[0] - c2, x2.r1.value, x2.r1.tolerance);
near(s2[1] - c2, x2.r2.value, x2.r2.tolerance);
near(s2[2] - c2, x2.r3.value, x2.r3.tolerance);
near(0, x4.net.value, x4.net.tolerance);
near(-0.4, x4.expo.value, x4.expo.tolerance);

console.log('L05 lab check PASS');

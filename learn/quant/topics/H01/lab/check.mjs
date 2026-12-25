import assert from 'node:assert/strict';
import { createHash } from 'node:crypto';
const near = (a, b, e = 1e-9) => assert.ok(Math.abs(a - b) < e, `${a} != ${b}`);
const sum = (a) => a.reduce((x, y) => x + y, 0);

function judge(all, warm, signal, cost) {
  const r = all.slice(warm);
  const pos = r.map((_, i) => (signal(all.slice(0, warm + i)) ? 1 : 0));
  const changes = pos.filter((p, i) => p !== (i ? pos[i - 1] : 0)).length;
  const w = sum(pos) / pos.length;
  const net = (c) => sum(pos.map((p, i) => p * r[i])) - changes * c;
  const bench = (c) => w * sum(r) - w * c;
  return { pos, changes, w, rule: net(cost), bench: bench(cost), D: net(cost) - bench(cost), D2: net(2 * cost) - bench(2 * cost) };
}
const verdict = ({ D, D2 }) => (D <= 0 || D2 <= 0 ? 'reject' : D >= 0.5 ? 'pass' : 'inconclusive');

// lab
const days = [0.5, -0.3, 0.6, -2.5, 1.8, 0.4, -0.2, -3.0, 1.2, 0.9, -0.6];
const trend = judge(days, 3, (past) => sum(past.slice(-3)) > 1e-9, 0.1);
const rev = judge(days, 3, (past) => past.at(-1) <= -2, 0.1);
assert.deepEqual(trend.pos, [1, 0, 0, 0, 1, 0, 0, 0]);
assert.deepEqual(rev.pos, [0, 1, 0, 0, 0, 1, 0, 0]);
for (const [x, rule, D, D2, v] of [[trend, -5.9, -5.375, -5.75, 'reject'], [rev, 2.6, 3.125, 2.75, 'pass']]) {
  assert.equal(x.changes, 4); near(x.w, 0.25); near(x.rule, rule); near(x.bench, -0.525); near(x.D, D); near(x.D2, D2); assert.equal(verdict(x), v);
}
near(sum(days.slice(3)), -2);

// lesson 03 five days
const f = [1.0, -2.0, 0.5, 1.5, -0.5], p = [1, 1, 0, 1, 0];
const ch = p.filter((x, i) => x !== (i ? p[i - 1] : 0)).length;
near(sum(p.map((x, i) => x * f[i])) - ch * 0.1, 0.1); near(0.6 * sum(f) - 0.6 * 0.1, 0.24);
near(0.6 * 12, 7.2); near(10 / Math.sqrt(4), 5); near(10 / Math.sqrt(25), 2); near((10 / 1.5) ** 2, 44.44, 0.01);

// lesson 04
near(1 - 0.95 ** 12, 0.46, 0.001);
let s = 7; const u = () => (s = (s * 16807) % 2147483647) / 2147483647;
const z = () => Math.sqrt(-2 * Math.log(u())) * Math.cos(2 * Math.PI * u());
let best = 0; for (let k = 0; k < 100000; k++) best += Math.max(...Array.from({ length: 12 }, () => 5 * z()));
near(best / 100000, 8.15, 0.1);

// lesson 05 hash chain
const log = ['1 | protocol | trend rule T, 12 trials, pass at 2% a year', '2 | run | trial 1: failed, price file had duplicate days',
  '3 | run | trial 1 rerun: net gap 0.4% a year', '4 | amendment | cost 0.10% raised to 0.15%, reason: new fee schedule',
  '5 | abandoned | idea: trade only on Mondays, never run'];
const chain = (entries) => entries.reduce((hs, t) => [...hs, createHash('sha256').update((hs.at(-1) ?? 'start') + '\n' + t).digest('hex').slice(0, 8)], []);
assert.deepEqual(chain(log), ['03ab28ac', 'd7d811cc', 'fc4c5a60', 'cc8ffcf4', '5fbb4607']);
const edited = chain([log[0] + '.', ...log.slice(1)]);
assert.ok(edited.every((h, i) => h !== chain(log)[i]));

// assessment
const q = [1, 0, 0, 1], g = [2, -1, 0.5, 1];
near(sum(q.map((x, i) => x * g[i])) - 3 * 0.2, 2.4); near(0.5 * sum(g) - 0.5 * 0.2, 1.15);
near(1 - 0.95 ** 24, 0.708, 0.001);
console.log('H01 checks pass');

// Independent recount of assessment/answers.json
import { readFileSync as _rfsH01 } from 'node:fs';
const _ansH01 = JSON.parse(_rfsH01(new URL('../assessment/answers.json', import.meta.url), 'utf8')).answers;
assert.equal(_ansH01['QT-H01.X2'].fields.eligible.value, 'L only');
assert.ok(Math.abs((2.4 - 1.15) - _ansH01['QT-H01.X3'].fields.d.value) <= 0.01);
assert.equal(4 * 3 * 2, _ansH01['QT-H01.X4'].fields.trials.value);
assert.ok(Math.abs((1 - 0.95 ** 24) * 100 - _ansH01['QT-H01.X4'].fields.chancePct.value) <= 0.5);
assert.equal(_ansH01['QT-H01.X5'].fields.verdict.value, 'Inconclusive under the original plan');

/**
 * Runs the lab script and the code in lesson 3, and recounts the lessons and questions separately.
 * Run: node learn/quant/topics/S05/lab/check.mjs
 */

import assert from 'node:assert/strict';
import { execFileSync } from 'node:child_process';
import { readFileSync } from 'node:fs';
import path from 'node:path';
import { fileURLToPath } from 'node:url';

const __dirname = path.dirname(fileURLToPath(import.meta.url));
const python = (...args) => execFileSync('python', args, { encoding: 'utf8' });
const out = python(path.join(__dirname, 'perf_matcher.py'), '--time');
assert.match(out, /S05 perf_matcher\.py PASS/);
assert.match(out, /identical fills and waiting orders: 30 of 30/);
// Times differ on every run, so only their order is checked.
const times = [...out.matchAll(/(plain|fast): p50 ([\d.]+), p95 ([\d.]+), p99 ([\d.]+) microseconds, peak memory (\d+) kB, dropped 0/g)];
assert.equal(times.length, 2);
for (const [, , a, b, c, kb] of times) assert.ok(+a <= +b && +b <= +c && +kb > 0);

// The code shown in lesson 3 holds its own comparison.
python('-c', readFileSync(path.join(__dirname, '../03.md'), 'utf8').match(/```python\r?\n([\s\S]*?)```/)[1]);

// Percentile by counting: the smallest value that at least p percent do not exceed.
const stats = (groups) => {
  const n = groups.reduce((a, [q]) => a + q, 0);
  const at = (p) => groups.map(([, t]) => t).sort((a, b) => a - b).find((t) => groups.reduce((a, [q, u]) => a + (u <= t ? q : 0), 0) * 100 >= p * n);
  return { mean: groups.reduce((a, [q, t]) => a + q * t, 0) / n, p50: at(50), p95: at(95), p99: at(99) };
};
assert.deepEqual(stats([[940, 10], [45, 60], [15, 900]]), { mean: 25.6, p50: 10, p95: 60, p99: 900 });
assert.deepEqual(stats([[184, 12], [11, 90], [5, 2000]]), { mean: 65.99, p50: 12, p95: 90, p99: 2000 });
assert.deepEqual(stats([[190, 5], [10, 300]]), { mean: 19.75, p50: 5, p95: 5, p99: 300 });
assert.equal(stats([[900, 10], [100, 500]]).p99, 500);

const key = JSON.parse(readFileSync(path.join(__dirname, '../assessment/answers.json'), 'utf8')).answers;
const x1 = key['QT-S05.X1'].fields;
const s = stats([[470, 8], [20, 50], [10, 700]]);
assert.ok(Math.abs(s.mean - x1.mean.value) <= x1.mean.tolerance);
assert.deepEqual([s.p95, s.p99], [x1.p95.value, x1.p99.value]);
const x2 = key['QT-S05.X2'].fields;
assert.equal(3 + 2 + 30 / 3 + 5, x2.total.value);
const waiting = (12000 - 9000) * 20;
assert.equal(waiting, x2.waiting.value);
assert.ok(Math.abs(waiting / 9000 - x2.wait.value) <= x2.wait.tolerance);

console.log('S05 lab check PASS');

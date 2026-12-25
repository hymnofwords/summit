/**
 * Runs lab/desk_lab.py (P10 frozen tape, queue rules, failure injection, latency)
 * and independently recounts assessment/answers.json.
 * Run: node learn/quant/topics/T06/lab/check.mjs
 */

import assert from 'node:assert/strict';
import { execFileSync } from 'node:child_process';
import { readFileSync } from 'node:fs';
import path from 'node:path';
import { fileURLToPath } from 'node:url';

const __dirname = path.dirname(fileURLToPath(import.meta.url));
const out = execFileSync('python', [path.join(__dirname, 'desk_lab.py')], { encoding: 'utf8' });
assert.match(out, /T06 desk_lab\.py PASS/);
assert.match(out, /pessimistic\s*:\s*fill=\s*0/);
assert.match(out, /proportional:\s*fill=\s*30/);
assert.match(out, /optimistic\s*:\s*fill=\s*100/);
assert.match(out, /missing=\[1005\]/);
assert.match(out, /Case A.*200 > 120 -> BLOCKED/);
assert.match(out, /Case B.*110 <= 120 -> ALLOWED/);
assert.match(out, /filled=40, cancelled=40, working=0/);
assert.match(out, /dedup=70 vs buggy_double_book=110/);
assert.match(out, /total_system=\s*0\.2 ms \| queue_wait=\s*0\.1 ms/);
assert.match(out, /total_system=\s*2\.0 ms \| queue_wait=\s*1\.9 ms/);
assert.match(out, /total_system=10\.0 ms \| queue_wait=\s*9\.9 ms/);

// Independent JS verification of queue rules, gap detection, total vs queue wait & skew
const fill = (ahead) => Math.max(0, Math.min(100, 180 - ahead));
assert.deepEqual([200, 200 - 150 * 200 / 600, 50].map(fill), [0, 30, 100]);
const gaps = (seq) => seq.filter((n, i) => i && n !== seq[i - 1] + 1);
assert.deepEqual(gaps([1041, 1042, 1045]), [1045]);
const totalMs = (a) => 1000 / (10000 - a);
const queueMs = (a) => totalMs(a) - 1000 / 10000;
[[5000, 0.2, 0.1], [9500, 2.0, 1.9], [9900, 10.0, 9.9]].forEach(([a, t, q]) => {
  assert.ok(Math.abs(totalMs(a) - t) < 1e-9);
  assert.ok(Math.abs(queueMs(a) - q) < 1e-9);
});
const q = (inv) => [100 - 0.05 - 0.01 * inv, 100 + 0.05 - 0.01 * inv].map((x) => x.toFixed(2));
assert.deepEqual(q(3), ['99.92', '100.02']);
assert.deepEqual(q(-3), ['99.98', '100.08']);

// Independent recount of assessment/answers.json
const key = JSON.parse(readFileSync(path.join(__dirname, '../assessment/answers.json'), 'utf8')).answers;
const x1 = key['QT-T06.X1'].fields;
const x2 = key['QT-T06.X2'].fields;
const near = (a, b, t = 1e-6) => assert.ok(Math.abs(a - b) <= t, `${a} != ${b}`);
assert.ok(x1.pess.value <= x1.prop.value && x1.prop.value <= x1.opt.value);
assert.equal(x1.pess.value, 0);
assert.equal(x1.opt.value, 100);
near(1 / (20 - 10), x2.d10.value, x2.d10.tolerance);
near(1 / (20 - 19), x2.d19.value, x2.d19.tolerance);

console.log('T06 lab check PASS');

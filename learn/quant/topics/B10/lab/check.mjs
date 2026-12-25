/**
 * Independent verification check for B10 lab: executes lab/research_runner.py and
 * independently recounts assessment/answers.json.
 * Run: node learn/quant/topics/B10/lab/check.mjs
 */

import assert from 'node:assert/strict';
import { execFileSync } from 'node:child_process';
import { readFileSync } from 'node:fs';
import path from 'node:path';
import { fileURLToPath } from 'node:url';

const __dirname = path.dirname(fileURLToPath(import.meta.url));
const pyScript = path.join(__dirname, 'research_runner.py');

const out = execFileSync('python', [pyScript], { encoding: 'utf8' });
assert.match(out, /B10 research_runner\.py PASS/);

const key = JSON.parse(readFileSync(path.join(__dirname, '../assessment/answers.json'), 'utf8')).answers;
const near = (a, b, tol = 1e-6) => assert.ok(Math.abs(a - b) <= tol, `${a} is not within ${tol} of ${b}`);

// QT-B10.X1: 3 tracked (src, tests, configs), 3 ignored (raw csv, .env, outputs), exit 0, 0 personal paths
const x1 = key['QT-B10.X1'].fields;
assert.equal(3, x1.trackedCount.value);
assert.equal(3, x1.ignoredCount.value);
assert.equal(0, x1.successExitCode.value);
assert.equal(0, x1.pathsInManifest.value);

// QT-B10.X2: n_obs equal, mean_ret diff 1e-12 <= 1e-9, worst_day diff 0.0023 > 1e-9; script version v3 vs v4
const x2 = key['QT-B10.X2'].fields;
const diffs = [
  Math.abs(250 - 250) > 0,
  Math.abs(0.000412000001 - 0.000412000000) > 1e-9,
  Math.abs(-0.0287 - (-0.0310)) > 1e-9,
];
assert.equal(diffs.filter(Boolean).length, x2.outside.value);
near(Math.abs(-0.0287 - (-0.0310)), x2.worstDiff.value, x2.worstDiff.tolerance);
assert.equal('script version', x2.cause.value);

// Project P1 Step 7: keyed audit rejects conflicting duplicates instead of silently keeping first
const rows = [
  { date: '2026-11-09', ret: 0.012 },
  { date: '2026-11-10', ret: -0.004 },
  { date: '2026-11-11', ret: 0.007 },
  { date: '2026-11-11', ret: 0.015 }, // conflicting duplicate
  { date: '2026-11-12', ret: 0.001 },
];
const byDate = new Map();
for (const r of rows) {
  const arr = byDate.get(r.date) || [];
  arr.push(r.ret);
  byDate.set(r.date, arr);
}
const accepted = [], quarantined = [];
for (const [date, vals] of byDate.entries()) {
  const uniq = new Set(vals);
  if (uniq.size === 1) accepted.push({ date, ret: vals[0] });
  else quarantined.push({ date, vals, reason: 'conflicting_duplicate' });
}
assert.equal(accepted.length, 3);
assert.equal(quarantined.length, 1);
assert.deepEqual(quarantined[0].vals, [0.007, 0.015]);

console.log('B10 lab check PASS · clean-cwd portable manifest, seed control, duplicate audit & answer recounts verified');

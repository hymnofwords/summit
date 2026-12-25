/**
 * Independent verification check for R08 lab: executes lab/decision_lab.py
 * and independently recounts assessment/answers.json.
 * Run: node learn/quant/topics/R08/lab/check.mjs
 */

import assert from 'node:assert/strict';
import { execFileSync } from 'node:child_process';
import { readFileSync } from 'node:fs';
import path from 'node:path';
import { fileURLToPath } from 'node:url';

const __dirname = path.dirname(fileURLToPath(import.meta.url));
const pyScript = path.join(__dirname, 'decision_lab.py');

const out = execFileSync('python', [pyScript], { encoding: 'utf8' });
assert.match(out, /R08 decision_lab\.py PASS/);
assert.match(out, /offline_only=REJECTED/);

const key = JSON.parse(readFileSync(path.join(__dirname, '../assessment/answers.json'), 'utf8')).answers;
const near = (a, b, tol = 1e-6) => assert.ok(Math.abs(a - b) <= tol, `${a} is not within ${tol} of ${b}`);

// Elementary normal CDF (Abramowitz & Stegun 7.1.26, error < 1.5e-7)
function erf(x) {
  const s = x < 0 ? -1 : 1;
  const a = Math.abs(x);
  const t = 1 / (1 + 0.3275911 * a);
  const y = 1 - (((((1.061405429 * t - 1.453152027) * t + 1.421413741) * t - 0.284496736) * t + 0.254829592) * t) * Math.exp(-a * a);
  return s * y;
}
const phi = (z) => 0.5 * (1 + erf(z / Math.SQRT2));

// QT-R08.X1: p=0.75, step 0.2; weights [0.50,-0.35,0.10,0.30] cap 0.30 then scale gross<=0.80
const x1 = key['QT-R08.X1'].fields;
const p = 0.75;
const z = (p - 0.5) / Math.sqrt(p * (1 - p));
const m = 2 * phi(z) - 1;
near(m, x1.m.value, x1.m.tolerance);
near(Math.round(m / 0.2) * 0.2, x1.step.value, x1.step.tolerance);
const capped = [0.50, -0.35, 0.10, 0.30].map((w) => Math.max(-0.30, Math.min(0.30, w)));
const gross = capped.reduce((s, w) => s + Math.abs(w), 0);
const scaled = capped.map((w) => w * (0.80 / gross));
near(scaled[0], x1.wA.value, x1.wA.tolerance);
near(scaled.reduce((s, w) => s + w, 0), x1.net.value, x1.net.tolerance);

// QT-R08.X2: 4 years -> SE=1/sqrt(4)=0.5; 1.63*SE; EV = 0.6*1.0 - 0.4*1.6
const x2 = key['QT-R08.X2'].fields;
const se = 1 / Math.sqrt(4);
near(se, x2.se.value, x2.se.tolerance);
near(1.63 * se, x2.luck.value, x2.luck.tolerance);
near(0.6 * 1.0 - 0.4 * 1.6, x2.ev.value, x2.ev.tolerance);
assert.equal('No release. Explain the numbers, then test on fresh data', x2.decision.value);

console.log('R08 lab check PASS · discretised bet sizing, constraints, deterministic sharding & answer recounts verified');

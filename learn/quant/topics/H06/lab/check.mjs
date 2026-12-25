/**
 * Runs the lab script and recounts both questions day by day.
 * Run: node learn/quant/topics/H06/lab/check.mjs
 */

import assert from 'node:assert/strict';
import { execFileSync } from 'node:child_process';
import { readFileSync } from 'node:fs';
import path from 'node:path';
import { fileURLToPath } from 'node:url';

const __dirname = path.dirname(fileURLToPath(import.meta.url));
const pyScript = path.join(__dirname, 'validation_lab.py');

const out = execFileSync('python', [pyScript], { encoding: 'utf8' });
assert.match(out, /H06 validation_lab\.py PASS/);
assert.match(out, /fixed horizon: test 10, purged 8, embargoed 2, train 30/);
assert.match(out, /5 blocks, 2 tested: splits and paths 10 4/);

// Second, separate count for the questions: mark days one by one, no interval rule.
function split(rows, test, embargo) {
  const days = ([a, b]) => Array.from({ length: b - a + 1 }, (_, i) => a + i);
  const used = new Set(test.flatMap((i) => days(rows[i])));
  const last = Math.max(...used);
  const count = { purged: 0, embargoed: 0, train: 0 };
  rows.forEach((r, i) => {
    if (test.includes(i)) return;
    if (days(r).some((d) => used.has(d))) count.purged++;
    else if (r[0] > last && r[0] <= last + embargo) count.embargoed++;
    else count.train++;
  });
  return count;
}
const key = JSON.parse(readFileSync(path.join(__dirname, '../assessment/answers.json'), 'utf8')).answers;
const hundred = Array.from({ length: 100 }, (_, t) => [t, t + 5]);
const x1 = split(hundred, Array.from({ length: 20 }, (_, i) => 40 + i), 3);
const f1 = key['QT-H06.X1'].fields;
assert.deepEqual(x1, { purged: f1.purgedCount.value, embargoed: f1.embargoCount.value, train: f1.cleanTrainCount.value });
const x2 = split([[1, 3], [3, 6], [5, 9], [9, 12], [8, 8], [10, 11], [11, 14], [12, 13]], [2], 2);
const f2 = key['QT-H06.X2'].fields;
assert.deepEqual(x2, { purged: f2.purged.value, embargoed: f2.embargoed.value, train: f2.train.value });

// Verify Beta(241, 161) posterior CDF at p* = 0.580350 (~21.59%) using Simpson rule
const logGamma = (z) => {
  const g = 7, c = [0.99999999999980993, 676.5203681218851, -1259.1392167224028, 771.32342877765313, -176.61502916214059, 12.507343278686905, -0.13857109526572012, 9.9843695780195716e-6, 1.5056327351493116e-7];
  if (z < 0.5) return Math.log(Math.PI / Math.sin(Math.PI * z)) - logGamma(1 - z);
  z -= 1; let x = c[0]; for (let i = 1; i < g + 2; i++) x += c[i] / (z + i);
  const t = z + g + 0.5;
  return 0.5 * Math.log(2 * Math.PI) + (z + 0.5) * Math.log(t) - t + Math.log(x);
};
const logB = logGamma(241) + logGamma(161) - logGamma(402);
const bpdf = (x) => (x <= 0 || x >= 1 ? 0 : Math.exp(240 * Math.log(x) + 160 * Math.log(1 - x) - logB));
const pStar = 0.58035, N = 1000, h = pStar / N;
let cdf = bpdf(0) + bpdf(pStar);
for (let i = 1; i < N; i++) cdf += (i % 2 ? 4 : 2) * bpdf(i * h);
cdf *= h / 3;
assert.ok(Math.abs(cdf * 100 - 21.59) < 0.05, `Beta(241,161) CDF expected ~21.59%, got ${(cdf * 100).toFixed(2)}%`);

console.log('H06 lab check PASS');

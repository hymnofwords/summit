/**
 * Runs lab/study_lab.py (P7 rehearsal Study 1 with next-close clock, ledger check & restart dedup)
 * and independently verifies lesson figures and assessment/answers.json.
 * Run: node learn/quant/topics/T03/lab/check.mjs
 */

import assert from 'node:assert/strict';
import { execFileSync } from 'node:child_process';
import { readFileSync } from 'node:fs';
import path from 'node:path';
import { fileURLToPath } from 'node:url';

const __dirname = path.dirname(fileURLToPath(import.meta.url));
const out = execFileSync('python', [path.join(__dirname, 'study_lab.py')], { encoding: 'utf8' });
assert.match(out, /T03 study_lab\.py PASS/);
assert.match(out, /slow_daily\s+\|\s+\+7\.0%\s+\|\s+\+5\.5%\s+\|\s+\+0\.7%/);
assert.match(out, /slow_hold_flip\s+\|\s+\+7\.7%\s+\|\s+\+6\.5%\s+\|\s+\+2\.8%/);
assert.match(out, /fast_reversal\s+\|\s+-22\.0%\s+\|\s+-35\.0%\s+\|\s+-74\.1%/);
assert.match(out, /passive_hold\s+\|\s+-31\.6%\s+\|\s+-32\.0%\s+\|\s+-33\.3%/);
assert.match(out, /flat_cash\s+\|\s+\+0\.0%\s+\|\s+\+0\.0%\s+\|\s+\+0\.0%\s+\|\s+0\.0%\s+\|\s+0\.00\s+\|\s+0\.0\s+\|\s+n\/a\s+n\/a/);
assert.match(out, /Smallest revealing clock case.*PASS/);
assert.match(out, /Independent ledger reconciliation: PASS/);
assert.match(out, /Future-price invariance.*PASS/);
assert.match(out, /cash=8827\.30, KITE=0, LARK=0, duplicates_ignored=1/);

// Independent JS check of the smallest revealing next-close case (100->110->121->109)
const tiny = [100, 110, 121, 109];
let cash = 0, units = 0, pending = null;
const rows = tiny.map((px, i) => {
  if (pending !== null) { const tr = pending - units; cash -= tr * px; units = pending; pending = null; }
  const wealth = cash + units * px;
  if (i === 1) pending = 1; // decide to buy 1 after observing 110
  return { i, px, units, cash, wealth };
});
assert.equal(rows[2].wealth, 0, 'must earn 0 on 110->121 when decision is made at 110');
assert.equal(rows[3].wealth, -12, 'must lose 12 on 121->109 after filling at 121');

// Lesson figures
assert.ok(Math.abs(1 - 0.95 ** 20 - 0.64) < 5e-3);
assert.ok(Math.abs(1 / Math.sqrt(3) - 0.58) < 5e-3);
assert.equal(6 / 8, 0.75);
assert.equal(9 / 18, 0.5);

// Independent recount of assessment/answers.json
const key = JSON.parse(readFileSync(path.join(__dirname, '../assessment/answers.json'), 'utf8')).answers;
const x3 = key['QT-T03.X3'].fields;
assert.ok(Math.abs(x3.loss.value - 14) <= (x3.loss.tolerance || 0.01));

console.log('T03 lab check PASS');

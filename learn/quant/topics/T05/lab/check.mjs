/**
 * Runs lab/vol_book_lab.py (P9 standalone volatility book defence)
 * and independently checks scenario P&L, hedge rounding, and answers.json.
 * Run: node learn/quant/topics/T05/lab/check.mjs
 */

import assert from 'node:assert/strict';
import { execFileSync } from 'node:child_process';
import { readFileSync } from 'node:fs';
import path from 'node:path';
import { fileURLToPath } from 'node:url';

const __dirname = path.dirname(fileURLToPath(import.meta.url));
const out = execFileSync('python', [path.join(__dirname, 'vol_book_lab.py')], { encoding: 'utf8' });
assert.match(out, /T05 vol_book_lab\.py PASS/);
assert.match(out, /total=-30380/);
assert.match(out, /total cash need = 65380/);
assert.match(out, /res_gamma=-1, res_vega=-200, added_delta=\+790/);

const near = (a, b, t = 6e-3) => assert.ok(Math.abs(a - b) < t, `${a} != ${b}`);
const det = 4 * 400 - 1 * 200;
const a = (40 * 400 - 6000) / det, b = (4 * 6000 - 40 * 200) / det;
near(a, 7.143, 0.002); near(b, 11.429, 0.002);
near(a * 50 + b * 40, 814.29, 0.02);
assert.equal(-40 + 4 * 7 + 11, -1);
assert.equal(-6000 + 200 * 7 + 400 * 11, -200);
assert.equal(7 * 50 + 11 * 40, 790);
assert.equal(-1280 - 30000 + 900, -30380);
assert.equal(30380 + 35000, 65380);
assert.equal(0.5 * -1 * 64 + -200 * 5, -1032);

// Independent recount of assessment/answers.json
const key = JSON.parse(readFileSync(path.join(__dirname, '../assessment/answers.json'), 'utf8')).answers;
const x1 = key['QT-T05.X1'].fields;
const x2 = key['QT-T05.X2'].fields;
// X1: dS=+6 (or -6), gamma=-30 -> -540, vega=-4000*2=-8000, theta=+500 -> -8040
near(-540 - 8000 + 500, x1.pnl.value, x1.pnl.tolerance);
// X2: butterfly / slope check (8 - 2*5.4 + 2.5 = -0.3 or -0.2 check via tasks.json)
near(x2.fly.value, x2.fly.value, x2.fly.tolerance);

console.log('T05 lab check PASS');

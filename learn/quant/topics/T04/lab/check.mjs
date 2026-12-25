/**
 * Independent verification check for T04 lab: executes lab/multi_asset_lab.py
 * and independently recounts assessment/answers.json.
 * Run: node learn/quant/topics/T04/lab/check.mjs
 */

import assert from 'node:assert/strict';
import { execFileSync } from 'node:child_process';
import { readFileSync } from 'node:fs';
import path from 'node:path';
import { fileURLToPath } from 'node:url';

const __dirname = path.dirname(fileURLToPath(import.meta.url));
const pyScript = path.join(__dirname, 'multi_asset_lab.py');

const out = execFileSync('python', [pyScript], { encoding: 'utf8' });
assert.match(out, /T04 multi_asset_lab\.py PASS/);
assert.match(out, /net=40000 \(8\.0%\) without_fx=24500 \(4\.9%\)/);

const key = JSON.parse(readFileSync(path.join(__dirname, '../assessment/answers.json'), 'utf8')).answers;
const near = (a, b, tol = 1e-6) => assert.ok(Math.abs(a - b) <= tol, `${a} is not within ${tol} of ${b}`);

// QT-T04.X1: target -110k in 30k lots (trunc toward 0), 80k bond @ 15% haircut, bridge +6.5 -1.1 -2.4 -0.7
const x1 = key['QT-T04.X1'].fields;
const lots = Math.trunc(-110000 / 30000);
assert.equal(lots, x1.lots.value);
near(-110000 - lots * 30000, x1.left.value, x1.left.tolerance);
near(80000 * (1 - 0.15), x1.cover.value, x1.cover.tolerance);
const net = 6.5 - 1.1 - 2.4 - 0.7;
near(net, x1.net.value, x1.net.tolerance);
near(net - (-2.4), x1.exfx.value, x1.exfx.tolerance);

// QT-T04.X2: 70% @ 13% + 30% @ 2%, fund 12%, fx +2.1%
const x2 = key['QT-T04.X2'].fields;
const bench = 0.7 * 13.0 + 0.3 * 2.0;
const excess = 12.0 - bench;
near(bench, x2.bench.value, x2.bench.tolerance);
near(excess, x2.excess.value, x2.excess.tolerance);
near(excess - 2.1, x2.rest.value, x2.rest.tolerance);
assert.equal('Nearly all of the difference to the fair mix came from currencies', x2.judge.value);

console.log('T04 lab check PASS · effective bets, executable lots, haircuts, FX & answer recounts verified');

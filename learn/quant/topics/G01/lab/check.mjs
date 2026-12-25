/**
 * Independent verification check for G01 lab: executes lab/instrument_master.py
 * and independently recounts assessment/answers.json.
 * Run: node learn/quant/topics/G01/lab/check.mjs
 */

import assert from 'node:assert/strict';
import { execFileSync } from 'node:child_process';
import { readFileSync } from 'node:fs';
import path from 'node:path';
import { fileURLToPath } from 'node:url';

const __dirname = path.dirname(fileURLToPath(import.meta.url));
const pyScript = path.join(__dirname, 'instrument_master.py');

const out = execFileSync('python', [pyScript], { encoding: 'utf8' });
assert.match(out, /G01 instrument_master\.py PASS/);

const key = JSON.parse(readFileSync(path.join(__dirname, '../assessment/answers.json'), 'utf8')).answers;
const near = (a, b, tol = 1e-6) => assert.ok(Math.abs(a - b) <= tol, `${a} is not within ${tol} of ${b}`);

// QT-G01.X1: rev1 8000 [Dec10 21:00Z, Dec14 15:00Z), rev2 8120 [Dec14 15:00Z, inf); 3 * 50 * 2.00
const x1 = key['QT-G01.X1'].fields;
assert.equal(8000, x1.closeDec11.value);
assert.equal(8120, x1.closeDec14.value);
assert.equal(2, x1.storedRows.value);
near(3 * 50 * 2.0, x1.multiplierPnl.value, x1.multiplierPnl.tolerance);

// QT-G01.X2: decision at 14:00:00 UTC; a (rec 13:41:05) & c (rec 13:59:50) usable; b rec 14:00:20 (+20s)
const x2 = key['QT-G01.X2'].fields;
const records = [
  { id: 'a', ev: '13:40:00', rec: '13:41:05', px: 52.10 },
  { id: 'b', ev: '13:55:00', rec: '14:00:20', px: 52.60 },
  { id: 'c', ev: '13:50:00', rec: '13:59:50', px: 52.30 },
  { id: 'd', ev: '14:00:00', rec: '14:00:02', px: 52.55 },
];
const usable = records.filter((r) => r.rec <= '14:00:00');
const newest = usable.sort((u, v) => v.ev.localeCompare(u.ev))[0];
assert.equal(usable.length, x2.usable.value);
near(newest.px, x2.price.value, x2.price.tolerance);
assert.equal(20, x2.wait.value);

console.log('G01 lab check PASS · ticker reuse, multi-venue closes, bitemporal revisions & answer recounts verified');

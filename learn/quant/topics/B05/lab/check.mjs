/**
 * Independent verification check for B05 lab: executes lab/ledger_sqlite.py and
 * independently recounts assessment/answers.json.
 * Run: node learn/quant/topics/B05/lab/check.mjs
 */

import assert from 'node:assert/strict';
import { execFileSync } from 'node:child_process';
import { readFileSync } from 'node:fs';
import path from 'node:path';
import { fileURLToPath } from 'node:url';

const __dirname = path.dirname(fileURLToPath(import.meta.url));
const pyScript = path.join(__dirname, 'ledger_sqlite.py');

const out = execFileSync('python', [pyScript], { encoding: 'utf8' });
assert.match(out, /B05 ledger_sqlite\.py PASS/);
assert.match(out, /\('ORD-2', 4, 0, 4\)/);

const key = JSON.parse(readFileSync(path.join(__dirname, '../assessment/answers.json'), 'utf8')).answers;
const near = (a, b, tol = 1e-6) => assert.ok(Math.abs(a - b) <= tol, `${a} is not within ${tol} of ${b}`);

// QT-B05.X1: ORD-A qty 10 (F1 4, F2 3 committed); ORD-B qty 6 (Batch 2 rolled back, then retried twice)
const x1 = key['QT-B05.X1'].fields;
assert.equal(4 + 3, x1.ordAFilled.value);
assert.equal(6, x1.ordBOpenAfterCrash.value);
assert.equal(2, x1.fillsAfterCrash.value);
assert.equal(4, x1.fillsAfterDoubleRetry.value);

// QT-B05.X2: Z-1 qty 20, 3 fills (6,4,5) x 4 messages
const x2 = key['QT-B05.X2'].fields;
const fills = [6, 4, 5];
const msgs = 4;
assert.equal(fills.length * msgs, x2.joinedRows.value);
near(fills.reduce((a, b) => a + b, 0) * msgs, x2.reportedFilled.value, x2.reportedFilled.tolerance);
near(20 - fills.reduce((a, b) => a + b, 0), x2.trueOpen.value, x2.trueOpen.tolerance);

console.log('B05 lab check PASS · SQLite LEFT JOIN, rollback, retry, index & answer recounts verified');

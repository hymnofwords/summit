/**
 * Independent verification check for T08 lab: executes lab/defence_lab.py
 * and independently recounts assessment/answers.json.
 * Run: node learn/quant/topics/T08/lab/check.mjs
 */

import assert from 'node:assert/strict';
import { execFileSync } from 'node:child_process';
import { readFileSync } from 'node:fs';
import path from 'node:path';
import { fileURLToPath } from 'node:url';

const __dirname = path.dirname(fileURLToPath(import.meta.url));
const pyScript = path.join(__dirname, 'defence_lab.py');

const out = execFileSync('python', [pyScript], { encoding: 'utf8' });
assert.match(out, /T08 defence_lab\.py PASS/);
assert.match(out, /negative_result_ok=True dissent_kept=1/);
assert.match(out, /cost_headroom=PASS rejection_precedence=PASS boundary_equality=PASS/);
assert.match(out, /part_a_fee_shock:.*ledger result 370/);

const key = JSON.parse(readFileSync(path.join(__dirname, '../assessment/answers.json'), 'utf8')).answers;
const near = (a, b, tol = 1e-6) => assert.ok(Math.abs(a - b) <= tol, `${a} is not within ${tol} of ${b}`);

// QT-T08.X1: 49 months, mean 0.50%, sd 1.4%, costs 0.35%, undeclared holiday calendar
const x1 = key['QT-T08.X1'].fields;
const se = 1.4 / Math.sqrt(49);
near(se, x1.se.value, x1.se.tolerance);
near(0.50 - 2 * se, x1.low.value, x1.low.tolerance);
near(0.50 - 0.35, x1.double.value, x1.double.tolerance);
assert.equal('Not released: declare the file and repeat the run', x1.status.value);

// QT-T08.X2: B1 fills 18@40.00 + 5@40.20, B2 fills 12@40.50; first error at step 4
const x2 = key['QT-T08.X2'].fields;
assert.equal(4, x2.first.value);
assert.equal(18 + 5 + 12, x2.position.value);
near(18 * 40.00 + 5 * 40.20 + 12 * 40.50, x2.cash.value, x2.cash.tolerance);
assert.equal('Send a replacement only after the exchange has confirmed the cancelled amount', x2.rule.value);

console.log('T08 lab check PASS · full programme defence gates, preserved dissent & answer recounts verified');

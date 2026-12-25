/**
 * Runs the lab script and recounts both questions.
 * Run: node learn/quant/topics/H03/lab/check.mjs
 */

import assert from 'node:assert/strict';
import { execFileSync } from 'node:child_process';
import { readFileSync } from 'node:fs';
import path from 'node:path';
import { fileURLToPath } from 'node:url';

const __dirname = path.dirname(fileURLToPath(import.meta.url));
const pyScript = path.join(__dirname, 'walkforward_lab.py');

const out = execFileSync('python', [pyScript], { encoding: 'utf8' });
assert.match(out, /H03 walkforward_lab\.py PASS/);
assert.match(out, /fit before close 18: last training row 14/);
assert.match(out, /shuffled 0\.79, forward -0\.04/);

// Count both questions straight from the definition of a finished outcome.
const key = JSON.parse(readFileSync(path.join(__dirname, '../assessment/answers.json'), 'utf8')).answers;
const before = Array.from({ length: 20 }, (_, t) => t);
const known = before.filter((t) => t + 4 <= 20);
const f1 = key['QT-H03.X1'].fields;
assert.equal(known.at(-1), f1.latestKnown.value);
assert.equal(before.filter((t) => t + 4 < 20).at(-1), f1.latestDisjoint.value);
assert.equal(before.length - known.length, f1.leftOut.value);
assert.equal(known.length, f1.trainRows.value);
const rolling = Array.from({ length: 50 }, (_, t) => t).filter((t) => t + 10 <= 50).slice(-25);
const f2 = key['QT-H03.X2'].fields;
assert.deepEqual([rolling[0], rolling.at(-1), 4 * (6 * 3 + 1)], [f2.first.value, f2.last.value, f2.models.value]);

console.log('H03 lab check PASS');

import assert from 'node:assert/strict';
import { readFileSync } from 'node:fs';
import path from 'node:path';
import { fileURLToPath } from 'node:url';

const __dirname = path.dirname(fileURLToPath(import.meta.url));
const near = (a, b, t = 1e-4) => assert.ok(Math.abs(a - b) <= t, `${a} != ${b}`);

// Lab Steps 1-4
assert.equal(100 * 80 + 50 * 40, 10000);
assert.equal(100 * 79 + 100 * 1 + 2000, 10000);
assert.equal(200 * 39.5 + 100 + 2000, 10000);
assert.equal(10000 / 1.25, 8000);
assert.equal(10000 / 1.28, 7812.5);
assert.equal((10000 / 1.2804).toFixed(2), '7810.06');

// Step 5: conflicting duplicate dividend (1.00 vs 1.20 USD on 100 shares @ 1.2800)
const diffUsd = 100 * (1.20 - 1.00);
near(diffUsd, 20.00, 1e-9);
near(diffUsd / 1.28, 15.625, 1e-6);

// Lesson numbers
assert.equal((1 / 1.1002).toFixed(5), '0.90893'); assert.equal((1 / 1.1).toFixed(5), '0.90909');
assert.equal((1.1 / 1.2504).toFixed(5), '0.87972'); assert.equal((1.1002 / 1.25).toFixed(5), '0.88016');
assert.equal((1 / 150.03).toFixed(6), '0.006665'); assert.equal((1 / 150).toFixed(6), '0.006667');
assert.equal(20000 * 0.03 * 30 / 360, 50);

// Independently recount assessment/answers.json
const key = JSON.parse(readFileSync(path.join(__dirname, '../assessment/answers.json'), 'utf8')).answers;
const x1 = key['QT-C09.X1'].fields, x2 = key['QT-C09.X2'].fields, x3 = key['QT-C09.X3'].fields, x4 = key['QT-C09.X4'].fields;
assert.equal(60 * 3, x1.shares.value);
assert.equal((150 - 3) / 3, x1.price.value);
assert.equal(60 * 3, x1.receivable.value);
assert.equal(180 * 49 + 180, x1.total.value);
const nav = (8300000 - 100000) / 400000;
near(nav, x2.nav.value, x2.nav.tolerance);
near(((20.35 - nav) / nav) * 100, x2.premium.value, x2.premium.tolerance);
near(1 / 0.6503, x3.bid.value, x3.bid.tolerance);
near(1 / 0.6500, x3.ask.value, x3.ask.tolerance);
near(((1.08 * 0.90) - 1) * 100, x4.ret.value, x4.ret.tolerance);

console.log('C09 lab check PASS');

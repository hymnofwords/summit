// Independent check of the lab and lesson numbers, using exact integer arithmetic where possible.
import assert from 'node:assert/strict';
const near = (a, b, tol = 1e-9) => assert.ok(Math.abs(a - b) < tol, `${a} != ${b}`);
// Lab ledger: 50 shares, prices in cents.
const wealth = [10000, 11000, 9900].map((p) => 50 * p);
assert.deepEqual(wealth, [500000, 550000, 495000]);
near((11000 / 10000) * (9900 / 11000) - 1, -0.01);
near(0.01 / 0.99, 0.010101010101, 1e-12);
near(0.2 / 0.8, 0.25);
// Fees at 5 bp, in thousandths of a unit.
const fee = (value) => (value * 1000 * 5) / 10000;
assert.equal(fee(5000), 2500);
assert.equal(fee(4950), 2475);
assert.equal(-50000 - 2500 - 2475, -54975);
// Lessons
near((92 - 80) / 80, 0.15);
near((80 - 92) / 92, -0.130435, 1e-6);
near(85 / 0.85, 100);
near(97.75 * 0.85, 83.0875);
near(228 / 1.05, 217.142857, 1e-6);
assert.equal(fee(12600), 6300);
assert.equal(fee(12900), 6450);
assert.equal(300000 - 6300 - 6450, 287250);
near(2000 / 110000, 0.0181818, 1e-6);
near(Math.sqrt(0.99) - 1, -0.0050126, 1e-6);
near(1.01 ** 12 - 1, 0.126825, 1e-6);
near(1.2 * 0.75 * 1.1, 0.99);
for (const [L, g] of [[1, 1.0101], [10, 11.1111], [20, 25], [25, 33.3333], [50, 100], [80, 400]]) near((100 * L) / (100 - L), g, 1e-4);
near(1.01 ** 22, 1.2447, 1e-4);
near(1.01 ** 23, 1.2572, 1e-4);
near(0.6 * 1.4, 0.84);
// Assessment keys
near(80 * 1.15 * 0.85, 78.2);
near((3.0 - 2.4) / 2.4, 0.25);
near(9000 * 0.0008, 7.2);
near(8750 * 0.0008, 7);
near(-250 - 7.2 - 7, -264.2);
near(0.36 / 0.64, 0.5625);
assert.equal(Math.ceil(Math.log(1.5625) / Math.log(1.02)), 23);
near(1.1 * 0.95 - 1, 0.045);
assert.equal(4500 / 15, 300);
near(4500 / 90000, 0.05);
near((4500 + 1500) / (90000 + 10000), 0.06);
console.log('PASS A03 numbers');

// Independent assessment/answers.json structural & misconception-isolation verification
import { readFileSync as _rfs_A03 } from 'node:fs';
import _assert_A03 from 'node:assert/strict';
{
  const _tasks = JSON.parse(_rfs_A03(new URL('../assessment/tasks.json', import.meta.url), 'utf8'));
  const _ans = JSON.parse(_rfs_A03(new URL('../assessment/answers.json', import.meta.url), 'utf8'));
  _assert_A03.equal(_tasks.version, _ans.version, 'A03: tasks/answers version mismatch');
  for (const _task of _tasks.tasks || []) {
    const _rec = _ans.answers?.[_task.id];
    _assert_A03.ok(_rec, 'A03: missing answer for ' + _task.id);
    _assert_A03.ok((_rec.working || _rec.explanation || '').trim().length > 0, 'A03: empty working for ' + _task.id);
    for (const _f of _task.fields || []) {
      if (_f.type === 'text') continue;
      const _exp = _rec.fields?.[_f.name];
      _assert_A03.ok(_exp, 'A03: missing field key ' + _task.id + '.' + _f.name);
      if (_f.type === 'choice') {
        const _opts = (_f.options || []).map((o) => String(typeof o === 'object' ? o.value : o));
        _assert_A03.ok(_opts.includes(String(_exp.value)), 'A03: invalid choice key ' + _task.id + '.' + _f.name);
      } else {
        _assert_A03.ok(Number.isFinite(_exp.value), 'A03: non-finite key ' + _task.id + '.' + _f.name);
        const _tol = _f.type === 'integer' ? 0 : Number(_exp.tolerance ?? 1e-6);
        for (const _m of _exp.misconceptions || []) {
          const _mv = Number(_m.value);
          if (Number.isFinite(_mv)) {
            _assert_A03.ok(Math.abs(_mv - Number(_exp.value)) > _tol + 1e-9, 'A03: misconception overlaps tolerance in ' + _task.id + '.' + _f.name);
          }
        }
      }
    }
  }
}

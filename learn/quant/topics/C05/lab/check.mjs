import assert from 'node:assert/strict';
const near = (a, b, tol = 0.005) => assert.ok(Math.abs(a - b) <= tol, `${a} != ${b}`);

function year(open, e) {
  const operating = e.sales - e.cogs - e.opex - e.dep;
  const pretax = operating - e.interest;
  const tax = pretax * e.taxRate;
  const profit = pretax - tax;
  const c = {
    cash: open.cash + e.collected - e.paidSuppliers - e.opex - e.interest - tax - e.capex + e.borrow - e.repay + e.issue - e.dividend,
    rec: open.rec + e.sales - e.collected,
    inv: open.inv + e.bought - e.cogs,
    equip: open.equip + e.capex - e.dep,
    pay: open.pay + e.bought - e.paidSuppliers,
    loan: open.loan + e.borrow - e.repay,
    capital: open.capital + e.issue,
    retained: open.retained + profit - e.dividend
  };
  const assets = c.cash + c.rec + c.inv + c.equip;
  assert.equal(assets, c.pay + c.loan + c.capital + c.retained, 'balance sheet');
  const cfo = profit + e.dep - (c.rec - open.rec) - (c.inv - open.inv) + (c.pay - open.pay);
  const cfi = 0 - e.capex;
  const cff = e.borrow - e.repay + e.issue - e.dividend;
  assert.equal(open.cash + cfo + cfi + cff, c.cash, 'cash reconciliation');
  return { close: c, operating, profit, tax, assets, cfo, cfi, cff };
}

// Lesson 04: Orchard Press
const o0 = { cash: 200, rec: 100, inv: 150, equip: 600, pay: 90, loan: 400, capital: 300, retained: 260 };
const o1 = year(o0, { sales: 1200, collected: 1160, bought: 540, paidSuppliers: 520, cogs: 500, opex: 400, dep: 100, capex: 150, interest: 40, taxRate: 0.25, borrow: 0, repay: 50, issue: 80, dividend: 30 });
assert.deepEqual([o1.profit, o1.tax, o1.operating, o1.assets, o1.cfo, o1.cfi, o1.cff, o1.close.cash], [120, 40, 200, 1190, 160, -150, 0, 210]);
near(120 / 130, 0.92);

// Lesson 05 ratios
const avgAssets = (1050 + o1.assets) / 2;
const avgEquity = (300 + 260 + o1.close.capital + o1.close.retained) / 2;
assert.deepEqual([avgAssets, avgEquity], [1120, 645]);
near(1200 / avgAssets, 1.07);
near(120 / avgEquity, 0.186, 0.0005);
near(0.1 * 1.0714 * 1.7364, 0.186, 0.0005);
near((210 + 140 + 190) / 110, 4.9, 0.05);
near((210 + 140) / 110, 3.2, 0.05);
near(350 / 730, 0.48);
for (const [m, t, l] of [[0.02, 5, 2], [0.25, 0.8, 1], [0.05, 1, 4]]) near(m * t * l, 0.2, 1e-9);

// Lesson 01
assert.deepEqual([80 - 0.02 * 1000, 55 - 0.02 * 2500], [60, 5]);
const split = (v) => [Math.min(v, 100), Math.max(v - 100, 0)];
assert.deepEqual([split(110), split(180), split(30)], [[100, 10], [100, 80], [30, 0]]);
assert.deepEqual([(180 + 30) / 2, (100 + 30) / 2, (80 + 0) / 2], [105, 65, 40]);

// Lesson 02
near(542 / 520 - 1, 0.0423, 0.00005);
near(1.08 / 1.06 - 1, 0.0189, 0.00005);
near(1.03 / 1.05 - 1, -0.0190, 0.00005);
near(1.04 / 1.07 - 1, -0.0280, 0.00005);
near(100 / 1.05 ** 10, 61.39);
near(100 / 1.07 ** 10, 50.83);

// Lesson 03
assert.equal((540 - 300) - (-400 + 540), 100);
assert.equal(1200 / 4 - 1200 / 6, 100);

// Lab: Fennel Soap
const f0 = { cash: 500, rec: 0, inv: 200, equip: 800, pay: 100, loan: 600, capital: 500, retained: 300 };
const y1 = year(f0, { sales: 1600, collected: 1400, bought: 700, paidSuppliers: 650, cogs: 640, opex: 600, dep: 160, capex: 0, interest: 60, taxRate: 0.2, borrow: 0, repay: 100, issue: 0, dividend: 0 });
const y2 = year(y1.close, { sales: 2000, collected: 1800, bought: 900, paidSuppliers: 880, cogs: 800, opex: 700, dep: 200, capex: 500, interest: 50, taxRate: 0.2, borrow: 300, repay: 0, issue: 300, dividend: 40 });
assert.deepEqual([y1.operating, y1.tax, y1.profit, y1.assets, y1.cfo, y1.cfi, y1.cff], [200, 28, 112, 1562, 62, 0, -100]);
assert.deepEqual([y2.operating, y2.tax, y2.profit, y2.assets, y2.cfo, y2.cfi, y2.cff], [300, 50, 200, 2342, 120, -500, 560]);
assert.deepEqual([y1.close.cash, y2.close.cash, y1.close.retained, y2.close.retained], [462, 642, 412, 572]);
near(y1.profit / 200, 0.56);
near(y2.profit / 250, 0.80);
near(y2.profit / y1.profit - 1, 0.79);
near(0.8 / 0.56 - 1, 0.43);

// Topic check
assert.deepEqual([60 - 0.03 * 800, 35 - 0.03 * 1300], [36, -4]);
near(1.05 / 1.08 - 1, -0.0278, 0.00005);
assert.deepEqual([45 * 40 - 45 * 25, -60 * 25 + 1000, 800, 15 * 25], [675, -500, 800, 375]);
assert.equal(-500 + 800 + 375, 675);
assert.deepEqual([90 + 35 - 50 + 20 - 15, -70, 40 + 25 - 30], [80, -70, 35]);
assert.equal(80 + 80 - 70 + 35, 125);
near(0.04 * 3 * 2.5, 0.30, 1e-9);
near(0.18 * 1.2 * 1.25, 0.27, 1e-9);
near(0.04 * 3, 0.12, 1e-9);
near(0.18 * 1.2, 0.216, 1e-9);
console.log('C05 checks PASS');

// Independent assessment/answers.json structural & misconception-isolation verification
import { readFileSync as _rfs_C05 } from 'node:fs';
import _assert_C05 from 'node:assert/strict';
{
  const _tasks = JSON.parse(_rfs_C05(new URL('../assessment/tasks.json', import.meta.url), 'utf8'));
  const _ans = JSON.parse(_rfs_C05(new URL('../assessment/answers.json', import.meta.url), 'utf8'));
  _assert_C05.equal(_tasks.version, _ans.version, 'C05: tasks/answers version mismatch');
  for (const _task of _tasks.tasks || []) {
    const _rec = _ans.answers?.[_task.id];
    _assert_C05.ok(_rec, 'C05: missing answer for ' + _task.id);
    _assert_C05.ok((_rec.working || _rec.explanation || '').trim().length > 0, 'C05: empty working for ' + _task.id);
    for (const _f of _task.fields || []) {
      if (_f.type === 'text') continue;
      const _exp = _rec.fields?.[_f.name];
      _assert_C05.ok(_exp, 'C05: missing field key ' + _task.id + '.' + _f.name);
      if (_f.type === 'choice') {
        const _opts = (_f.options || []).map((o) => String(typeof o === 'object' ? o.value : o));
        _assert_C05.ok(_opts.includes(String(_exp.value)), 'C05: invalid choice key ' + _task.id + '.' + _f.name);
      } else {
        _assert_C05.ok(Number.isFinite(_exp.value), 'C05: non-finite key ' + _task.id + '.' + _f.name);
        const _tol = _f.type === 'integer' ? 0 : Number(_exp.tolerance ?? 1e-6);
        for (const _m of _exp.misconceptions || []) {
          const _mv = Number(_m.value);
          if (Number.isFinite(_mv)) {
            _assert_C05.ok(Math.abs(_mv - Number(_exp.value)) > _tol + 1e-9, 'C05: misconception overlaps tolerance in ' + _task.id + '.' + _f.name);
          }
        }
      }
    }
  }
}

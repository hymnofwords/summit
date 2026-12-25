/**
 * Independent verification check for A01 lab fixture DS00 against shared/ledger.mjs.
 * Run: node learn/quant/topics/A01/lab/check.mjs
 */

import assert from 'node:assert/strict';
import { readFileSync } from 'node:fs';
import path from 'node:path';
import { fileURLToPath } from 'node:url';
import { replayEvents } from '../../../shared/ledger.mjs';

const __dirname = path.dirname(fileURLToPath(import.meta.url));
const ds00 = JSON.parse(readFileSync(path.resolve(__dirname, '../../../shared/fixtures/ds00-tickets.json'), 'utf8'));

// Case 1: partial fill (1 @ 7.00) then cancel remainder
{
  const c = ds00.cases.a01_partial_then_cancel;
  const { state, steps } = replayEvents(c.initial, c.events);
  const last = steps.at(-1).snapshot;
  assert.equal(last.buyer.cash, c.expected.buyerCash);
  assert.equal(last.buyer.reservedCash, c.expected.buyerReservedCash);
  assert.equal(last.buyer.units, c.expected.buyerUnits);
  assert.equal(last.buyer.equity, c.expected.buyerEquity);
  assert.equal(last.seller.cash, c.expected.sellerCash);
  assert.equal(last.seller.units, c.expected.sellerUnits);
  assert.equal(last.conservation.totalCash, c.expected.totalCash);
  assert.equal(last.conservation.totalUnits, c.expected.totalUnits);
  // Check order state conservation: qty = filled + cancelled + remaining
  const ord = state.orders['ORD-1'];
  assert.equal(ord.filled + ord.cancelled + ord.remaining, ord.qty);
  assert.equal(ord.filled, 1);
  assert.equal(ord.cancelled, 1);
  assert.equal(ord.remaining, 0);
  // Check submit step did NOT move ownership
  const afterSubmit = steps[1].snapshot;
  assert.equal(afterSubmit.buyer.cash, 10000);
  assert.equal(afterSubmit.buyer.reservedCash, 1400);
  assert.equal(afterSubmit.buyer.units, 0);
  // Check cancel_request step did NOT release reserve prematurely
  const afterCancelReq = steps[3].snapshot;
  assert.equal(afterCancelReq.buyer.reservedCash, 700);
}

// Case 2: full fill (2 @ 7.00)
{
  const c = ds00.cases.a01_full_fill;
  const { steps } = replayEvents(c.initial, c.events);
  const last = steps.at(-1).snapshot;
  assert.equal(last.buyer.cash, c.expected.buyerCash);
  assert.equal(last.buyer.units, c.expected.buyerUnits);
  assert.equal(last.seller.cash, c.expected.sellerCash);
  assert.equal(last.seller.units, c.expected.sellerUnits);
  assert.equal(last.conservation.totalCash, c.expected.totalCash);
  assert.equal(last.conservation.totalUnits, c.expected.totalUnits);
}

// Case 3: later resale at 6.50 leaves 99.50 cash (-0.50 realised)
{
  const c = ds00.cases.a01_later_sale_loss;
  const cashAfterBuy = c.initial.buyerCash - 700;
  const cashAfterSale = cashAfterBuy + c.salePriceTicks;
  assert.equal(cashAfterSale, c.expectedCashAfterSale);
  assert.equal(cashAfterSale - c.initial.buyerCash, c.expectedRealisedPnl);
}

// Case 4: duplicate fill rejected
{
  const c = ds00.cases.a01_duplicate_fill_fault;
  const { state, steps } = replayEvents(c.initial, c.events);
  const last = steps.at(-1);
  assert.equal(last.ok, false);
  assert.equal(last.code, c.expectedRejectedCode);
  assert.equal(last.snapshot.buyer.cash, c.expectedBuyerCash);
  assert.equal(last.snapshot.buyer.units, c.expectedBuyerUnits);
  assert.equal(state.rejected.length, 1);
}

// Case 5: limit breach rejected
{
  const c = ds00.cases.a01_limit_breach_fault;
  const { steps } = replayEvents(c.initial, c.events);
  assert.equal(steps.at(-1).ok, false);
  assert.equal(steps.at(-1).code, c.expectedRejectedCode);
}

console.log('A01 lab check PASS · 5/5 DS00 cases verified');

// Independent assessment/answers.json structural & misconception-isolation verification
import { readFileSync as _rfs_A01 } from 'node:fs';
import _assert_A01 from 'node:assert/strict';
{
  const _tasks = JSON.parse(_rfs_A01(new URL('../assessment/tasks.json', import.meta.url), 'utf8'));
  const _ans = JSON.parse(_rfs_A01(new URL('../assessment/answers.json', import.meta.url), 'utf8'));
  _assert_A01.equal(_tasks.version, _ans.version, 'A01: tasks/answers version mismatch');
  for (const _task of _tasks.tasks || []) {
    const _rec = _ans.answers?.[_task.id];
    _assert_A01.ok(_rec, 'A01: missing answer for ' + _task.id);
    _assert_A01.ok((_rec.working || _rec.explanation || '').trim().length > 0, 'A01: empty working for ' + _task.id);
    for (const _f of _task.fields || []) {
      if (_f.type === 'text') continue;
      const _exp = _rec.fields?.[_f.name];
      _assert_A01.ok(_exp, 'A01: missing field key ' + _task.id + '.' + _f.name);
      if (_f.type === 'choice') {
        const _opts = (_f.options || []).map((o) => String(typeof o === 'object' ? o.value : o));
        _assert_A01.ok(_opts.includes(String(_exp.value)), 'A01: invalid choice key ' + _task.id + '.' + _f.name);
      } else {
        _assert_A01.ok(Number.isFinite(_exp.value), 'A01: non-finite key ' + _task.id + '.' + _f.name);
        const _tol = _f.type === 'integer' ? 0 : Number(_exp.tolerance ?? 1e-6);
        for (const _m of _exp.misconceptions || []) {
          const _mv = Number(_m.value);
          if (Number.isFinite(_mv)) {
            _assert_A01.ok(Math.abs(_mv - Number(_exp.value)) > _tol + 1e-9, 'A01: misconception overlaps tolerance in ' + _task.id + '.' + _f.name);
          }
        }
      }
    }
  }
}

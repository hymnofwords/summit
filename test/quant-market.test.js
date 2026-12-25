import assert from 'node:assert/strict';
import { execFileSync } from 'node:child_process';
import { readFileSync } from 'node:fs';
import path from 'node:path';
import test from 'node:test';
import { fileURLToPath } from 'node:url';

const __dirname = path.dirname(fileURLToPath(import.meta.url));
const MARKET_DIR = path.resolve(__dirname, '../learn/quant/shared/market');
const MARKET = JSON.parse(readFileSync(path.join(MARKET_DIR, 'market.json'), 'utf8'));

/**
 * Independent second ledger counter in JS. Does NOT import or call replay.py.
 */
function independentReplay(m, { dropDelisted = false, countRepeats = false, useLatest = false } = {}) {
  const stocks = Object.keys(m.prices).filter((s) => !(dropDelisted && m.delistings.some((d) => d.stock === s)));
  let cash = m.startCash;
  const shares = Object.fromEntries(stocks.map((s) => [s, 0]));
  const mark = {};
  let owed = [];
  const booked = new Set();
  const orders = [];
  const days = [];

  const getClose = (stock, day, atDay) => {
    const row = m.prices[stock].find((r) => r.day === day);
    if (!row) return null;
    let px = row.close;
    for (const c of m.corrections) {
      if (c.stock === stock && c.day === day && (useLatest || c.knownBeforeOpenOfDay <= atDay)) {
        px = c.close;
      }
    }
    return px;
  };

  const getTotalRet = (stock, first, last) => {
    const start = getClose(stock, first, last);
    const end = getClose(stock, last, last);
    if (start === null || end === null) return null;
    let sh = 1;
    let divCash = 0;
    for (let d = first + 1; d <= last; d++) {
      for (const s of m.splits) if (s.stock === stock && s.day === d) sh *= s.newForOne;
      for (const dv of m.dividends) if (dv.stock === stock && dv.exDay === d) divCash += sh * dv.perShare;
    }
    return (sh * end + divCash) / start - 1;
  };

  const isListed = (stock, day) => !m.delistings.some((d) => d.stock === stock && day >= d.day);

  for (let day = 1; day <= m.sessions.length; day++) {
    // Before open: splits, dividends, delistings, cash settlement.
    for (const s of m.splits) {
      if (s.day === day && shares[s.stock] !== undefined) {
        shares[s.stock] *= s.newForOne;
        if (mark[s.stock] !== undefined) mark[s.stock] /= s.newForOne;
      }
    }
    for (const dv of m.dividends) {
      if (dv.exDay === day && shares[dv.stock]) {
        owed.push({ payDay: dv.payDay, amount: shares[dv.stock] * dv.perShare });
      }
    }
    for (const dl of m.delistings) {
      if (dl.day === day && shares[dl.stock] !== undefined) {
        owed.push({ payDay: dl.payDay, amount: shares[dl.stock] * dl.payout });
        shares[dl.stock] = 0;
      }
    }
    for (const o of owed) if (o.payDay === day) cash += o.amount;
    owed = owed.filter((o) => o.payDay !== day);

    // At open: fills.
    for (const f of m.fills) {
      if (f.day !== day || !f.id || !stocks.includes(f.stock)) continue;
      const ord = orders.find((o) => o.tradeDay === day && o.stock === f.stock);
      if (!ord) continue;
      if (booked.has(f.id) && !countRepeats) continue;
      booked.add(f.id);
      const row = m.prices[f.stock].find((r) => r.day === day);
      const side = f.quantity > 0 ? 1 : -1;
      const fillPx = row.open + side * m.costs.halfSpread;
      cash -= f.quantity * fillPx + m.costs.feePerFill;
      shares[f.stock] += f.quantity;
      ord.filled += f.quantity;
    }

    // After close: mark & decide.
    for (const s of stocks) {
      const c = getClose(s, day, day);
      if (c !== null) mark[s] = c;
    }
    const due = owed.reduce((acc, o) => acc + o.amount, 0);
    const equity = stocks.reduce((acc, s) => acc + shares[s] * (mark[s] ?? 0), 0);
    days.push({ day, cash, owed: due, ...shares, wealth: cash + due + equity });

    if (day === m.sessions.length) break;
    for (const s of stocks) {
      if (day <= m.rule.lookback || !isListed(s, day + 1)) continue;
      const r = getTotalRet(s, day - m.rule.lookback, day);
      if (r === null) continue;
      if (r > 0 && shares[s] === 0) {
        const size = Math.floor(m.rule.budget / getClose(s, day, day));
        orders.push({ decided: day, tradeDay: day + 1, stock: s, quantity: size, filled: 0 });
      } else if (r <= 0 && shares[s] > 0) {
        orders.push({ decided: day, tradeDay: day + 1, stock: s, quantity: -shares[s], filled: 0 });
      }
    }
  }
  return { orders, days };
}

test('Shared market replay.py reports expected orders, dedup, hindsight shift, and final wealth', () => {
  const out = execFileSync('python', [path.join(MARKET_DIR, 'replay.py')], { encoding: 'utf8' });
  assert.match(out, /decided day 3, traded day 4: KITE order 38, filled 38/);
  assert.match(out, /decided day 3, traded day 4: LARK order 95, filled 60/);
  assert.match(out, /decided day 8, traded day 9: KITE order -76, filled -76/);
  assert.match(out, /F3 came again and was ignored/);
  assert.match(out, /10\s+8827\.30\s+0\.00\s+0\s+0\s+8827\.30/);
  assert.match(out, /with the corrected price used too early, orders decided on days \[3, 4, 5, 6\]/);
  assert.match(out, /booking F3 twice: -40 KITE/);
});

test('Independent JS ledger counter matches replay.py day by day and confirms survivorship trap', () => {
  const { orders, days } = independentReplay(MARKET);
  assert.equal(orders.length, 3);
  const last = days[days.length - 1];
  assert.ok(Math.abs(last.wealth - 8827.30) < 1e-9, `expected 8827.30, got ${last.wealth}`);
  assert.equal(last.KITE, 0);
  assert.equal(last.LARK, 0);
  assert.equal(last.owed, 0);

  // Compare every day's wealth against replay.py stdout.
  const out = execFileSync('python', [path.join(MARKET_DIR, 'replay.py')], { encoding: 'utf8' });
  for (const d of days) {
    const lineRe = new RegExp(`^\\s*${d.day}\\s+${d.cash.toFixed(2)}\\s+${d.owed.toFixed(2)}\\s+${d.KITE}\\s+${d.LARK}\\s+${d.wealth.toFixed(2)}`, 'm');
    assert.match(out, lineRe, `Day ${d.day} mismatch between JS counter and replay.py`);
  }

  // Survivorship trap: dropping delisted LARK flips -1,172.70 into +181.30.
  const noLark = independentReplay(MARKET, { dropDelisted: true }).days.at(-1);
  assert.ok(Math.abs((noLark.wealth - MARKET.startCash) - 181.30) < 1e-9);
  assert.ok(Math.abs((last.wealth - MARKET.startCash) - (-1172.70)) < 1e-9);

  // Repeat-fill trap: booking F3 twice leaves -40 KITE.
  const dup = independentReplay(MARKET, { countRepeats: true }).days.at(-1);
  assert.equal(dup.KITE, -40);
});

test('Mutating future prices leaves all earlier orders identical', () => {
  const py = `
import copy, json, sys
sys.path.insert(0, ${JSON.stringify(MARKET_DIR)})
import replay
m1 = json.loads(open(${JSON.stringify(path.join(MARKET_DIR, 'market.json'))}, encoding='utf-8').read())
m2 = copy.deepcopy(m1)
for r in m2['prices']['KITE']:
    if r['day'] == 9: r['close'] = 123.0
    if r['day'] == 10: r['close'] = 999.0
o1 = [o for o in replay.replay(m1)[0] if o['decided'] <= 8]
o2 = [o for o in replay.replay(m2)[0] if o['decided'] <= 8]
assert o1 == o2, (o1, o2)
print('INVARIANT_OK')
`;
  const out = execFileSync('python', ['-c', py], { encoding: 'utf8' });
  assert.match(out, /INVARIANT_OK/);
});

test('1,250-session companion series exists, has exact length, and the fast rule trails the slow one under next-close execution', () => {
  const histPath = path.join(MARKET_DIR, 'history_1250.json');
  const hist = JSON.parse(readFileSync(histPath, 'utf8'));
  assert.equal(hist.sessionCount, 1250);
  assert.equal(hist.sessions.length, 1250);
  assert.equal(hist.prices.KITE.length, 1250);
  assert.equal(hist.prices.LARK.length, 1250);
  assert.ok(hist.sessions.at(-1) < MARKET.sessions[0], 'companion history must end strictly before market.json');
  const out = execFileSync('python', [path.join(MARKET_DIR, 'history_1250.py')], { encoding: 'utf8' });
  assert.match(out, /history_1250\.py PASS/);
  assert.match(out, /KITE.*FAST gross=-11\.1% net@20bp=-282\.5%.*SLOW gross=\+160\.9% net@20bp=\+144\.3%/);
});

test('Next-close clock: smallest revealing case, edge cases, and early-fill detector', () => {
  function runNextClose(closes, decideAtClose) {
    let units = 0, cash = 0, pending = null;
    const rows = [];
    for (let k = 0; k < closes.length; k++) {
      if (pending !== null && closes[k] !== null) {
        const tr = pending - units;
        cash -= tr * closes[k];
        units = pending;
        pending = null;
      }
      const mark = closes[k] ?? closes.slice(0, k).reverse().find((x) => x !== null);
      rows.push({ idx: k, units, cash, wealth: cash + units * mark, deferred: pending !== null });
      const d = decideAtClose(k, closes);
      if (d !== undefined && k + 1 < closes.length) pending = d;
    }
    return rows;
  }

  // 1. Smallest revealing case: 100 -> 110 -> 121 -> 109 (buy 1 after observing 110 -> fills at 121)
  const r = runNextClose([100, 110, 121, 109], (k) => (k === 1 ? 1 : undefined));
  assert.equal(r[2].wealth, 0, 'must earn 0 on 110->121');
  assert.equal(r[3].wealth, -12, 'must lose 12 on 121->109');
  // Deliberately early fill would falsely credit +11 on interval 110->121 -> must fail clock check
  const earlyPnl = 1 * (121 - 110);
  assert.notEqual(r[2].wealth, earlyPnl);

  // 2. Gap move & zero move after execution
  const gap = runNextClose([100, 100, 130, 130], (k) => (k === 0 ? 1 : undefined));
  assert.equal(gap[1].wealth, 0);
  assert.equal(gap[2].wealth, 30);
  assert.equal(gap[3].wealth, 30);

  // 3. Delayed quote (missing observation defers fill until next valid price)
  const del = runNextClose([100, null, 115, 120], (k) => (k === 0 ? 1 : undefined));
  assert.equal(del[1].units, 0);
  assert.equal(del[1].deferred, true);
  assert.equal(del[2].units, 1);
  assert.equal(del[2].wealth, 0);
  assert.equal(del[3].wealth, 5);

  // 4. Signal reversal & final unfilled order
  const rev = runNextClose([100, 105, 100, 95, 200], (k) => (k === 0 ? 1 : k === 1 ? -1 : k === 4 ? 10 : undefined));
  assert.equal(rev[1].units, 1);
  assert.equal(rev[2].units, -1); // reversed at close 2 (100)
  assert.equal(rev[3].units, -1); // earned +5 on 100->95
  assert.equal(rev[4].units, -1); // final order at close 4 stays unfilled
});

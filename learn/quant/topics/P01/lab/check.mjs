import assert from 'node:assert/strict';
const msgs = []; let seq = 0; const emit = (m) => msgs.push({ seq: ++seq, ...m });
const makeBook = () => new Map(); // id -> {side, px, qty, t}
const ex = makeBook(); let clock = 0;
const best = (side) => [...ex.entries()].filter(([, o]) => o.side === side)
  .sort((a, b) => (side === 'sell' ? a[1].px - b[1].px : b[1].px - a[1].px) || a[1].t - b[1].t)[0];
const fills = [];
function submit(id, side, qty, px) {
  const other = side === 'buy' ? 'sell' : 'buy';
  for (let top = best(other); qty > 0 && top && (side === 'buy' ? top[1].px <= px : top[1].px >= px); top = best(other)) {
    const [oid, o] = top, n = Math.min(qty, o.qty);
    o.qty -= n; qty -= n; fills.push([oid, n, o.px]); emit({ type: 'E', id: oid, qty: n });
    if (o.qty === 0) ex.delete(oid);
  }
  if (qty > 0) { ex.set(id, { side, px, qty, t: ++clock }); emit({ type: 'A', id, side, px, qty }); }
}
function cancel(id, qty) { const o = ex.get(id); o.qty -= qty; emit({ type: 'C', id, qty }); if (o.qty === 0) ex.delete(id); }
function remove(id) { ex.delete(id); emit({ type: 'D', id }); }
function reader(messages) {
  const book = makeBook(); let last = 0;
  for (const m of messages) {
    if (m.seq !== last + 1) return { gap: [last, m.seq], book };
    last = m.seq;
    if (m.type === 'A') book.set(m.id, { side: m.side, px: m.px, qty: m.qty });
    else if (m.type === 'D') book.delete(m.id);
    else { const o = book.get(m.id); o.qty -= m.qty; if (o.qty === 0) book.delete(m.id); }
  }
  return { book };
}
const view = (b) => [...b.entries()].map(([id, o]) => `${o.side} ${o.px} ${id} ${o.qty}`).sort();
const steps = [
  () => submit('b1', 'buy', 100, 99), () => submit('b2', 'buy', 200, 99), () => submit('s1', 'sell', 150, 101),
  () => submit('s9', 'sell', 150, 99), () => cancel('b2', 50), () => { remove('s1'); submit('s2', 'sell', 80, 100); },
  () => submit('b3', 'buy', 100, 100), () => submit('s3', 'sell', 60, 102),
];
for (const step of steps) { step(); assert.deepEqual(view(reader(msgs).book), view(ex)); }
assert.deepEqual(fills, [['b1', 100, 99], ['b2', 50, 99], ['s2', 80, 100]]);
assert.deepEqual(view(ex), ['buy 100 b3 20', 'buy 99 b2 100', 'sell 102 s3 60']);
assert.ok(reader(msgs.filter((m) => m.seq !== 4)).gap);

// Independent recount of assessment/answers.json
import { readFileSync as _rfsP01 } from 'node:fs';
const _ansP01 = JSON.parse(_rfsP01(new URL('../assessment/answers.json', import.meta.url), 'utf8')).answers;
assert.equal(40 + 70, _ansP01['QT-P01.X1'].fields.at55.value);
assert.equal(130 - 110, _ansP01['QT-P01.X1'].fields.at56.value);
assert.equal(100 - 20, _ansP01['QT-P01.X1'].fields.remP.value);
assert.equal(300 - 100, _ansP01['QT-P01.X2'].fields.sizeX.value);
assert.equal(120, _ansP01['QT-P01.X2'].fields.sizeZ.value);
assert.equal(7403 - 7400 - 1, _ansP01['QT-P01.X3'].fields.missingCount.value);

import assert from 'node:assert/strict';
function sell(book, qty, limit) { // price-time book, prices in cents
  const b = book.map((o) => ({ ...o })).sort((x, y) => y.px - x.px || x.seq - y.seq);
  const fills = [];
  for (const o of b) {
    if (qty === 0 || o.px < limit) break;
    const n = Math.min(qty, o.qty);
    o.qty -= n; qty -= n; fills.push([o.id, n, o.px]);
  }
  return { fills, rest: qty, book: b.filter((o) => o.qty > 0).map((o) => [o.id, o.qty]) };
}
const book = [{ id: 'P', qty: 300, px: 2510, seq: 1 }, { id: 'Q', qty: 200, px: 2510, seq: 2 }, { id: 'R', qty: 500, px: 2508, seq: 3 }];
assert.deepEqual(sell(book, 600, 2508), { fills: [['P', 300, 2510], ['Q', 200, 2510], ['R', 100, 2508]], rest: 0, book: [['R', 400]] });
assert.deepEqual(sell(book, 600, 2510), { fills: [['P', 300, 2510], ['Q', 200, 2510]], rest: 100, book: [['R', 500]] });
book[0].seq = 4;
assert.equal(sell(book, 100, 2510).fills[0][0], 'Q');

// Independent assessment/answers.json structural & misconception-isolation verification
import { readFileSync as _rfs_C02 } from 'node:fs';
import _assert_C02 from 'node:assert/strict';
{
  const _tasks = JSON.parse(_rfs_C02(new URL('../assessment/tasks.json', import.meta.url), 'utf8'));
  const _ans = JSON.parse(_rfs_C02(new URL('../assessment/answers.json', import.meta.url), 'utf8'));
  _assert_C02.equal(_tasks.version, _ans.version, 'C02: tasks/answers version mismatch');
  for (const _task of _tasks.tasks || []) {
    const _rec = _ans.answers?.[_task.id];
    _assert_C02.ok(_rec, 'C02: missing answer for ' + _task.id);
    _assert_C02.ok((_rec.working || _rec.explanation || '').trim().length > 0, 'C02: empty working for ' + _task.id);
    for (const _f of _task.fields || []) {
      if (_f.type === 'text') continue;
      const _exp = _rec.fields?.[_f.name];
      _assert_C02.ok(_exp, 'C02: missing field key ' + _task.id + '.' + _f.name);
      if (_f.type === 'choice') {
        const _opts = (_f.options || []).map((o) => String(typeof o === 'object' ? o.value : o));
        _assert_C02.ok(_opts.includes(String(_exp.value)), 'C02: invalid choice key ' + _task.id + '.' + _f.name);
      } else {
        _assert_C02.ok(Number.isFinite(_exp.value), 'C02: non-finite key ' + _task.id + '.' + _f.name);
        const _tol = _f.type === 'integer' ? 0 : Number(_exp.tolerance ?? 1e-6);
        for (const _m of _exp.misconceptions || []) {
          const _mv = Number(_m.value);
          if (Number.isFinite(_mv)) {
            _assert_C02.ok(Math.abs(_mv - Number(_exp.value)) > _tol + 1e-9, 'C02: misconception overlaps tolerance in ' + _task.id + '.' + _f.name);
          }
        }
      }
    }
  }
}

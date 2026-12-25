// Enumerates every draw for the lab deck and checks each stated number.
import assert from 'node:assert/strict';
const deck = ['R1', 'R2', 'R3', 'B1', 'B2', 'G1'];
const same = ([a, b]) => a[0] === b[0];
const gold = ([a, b]) => a[0] === 'G' || b[0] === 'G';
const all = deck.flatMap((a) => deck.map((b) => [a, b]));
const ordered = all.filter(([a, b]) => a !== b);
const unordered = ordered.filter(([a, b]) => deck.indexOf(a) < deck.indexOf(b));
assert.equal(ordered.length, 30);
assert.equal(unordered.length, 15);
assert.equal(ordered.filter(same).length, 8);
assert.equal(unordered.filter(same).length, 4);
assert.equal(ordered.filter(gold).length, 10);
assert.equal(unordered.filter(gold).length, 5);
const weights = {};
for (const [a, b] of unordered) {
  const key = [a[0], b[0]].sort().join('');
  weights[key] = (weights[key] || 0) + 1;
}
assert.deepEqual(weights, { RR: 3, BR: 6, GR: 3, BB: 1, BG: 2 });
assert.equal(all.length, 36);
assert.equal(all.filter(same).length, 14);

// Independent assessment/answers.json structural & misconception-isolation verification
import { readFileSync as _rfs_E01 } from 'node:fs';
import _assert_E01 from 'node:assert/strict';
{
  const _tasks = JSON.parse(_rfs_E01(new URL('../assessment/tasks.json', import.meta.url), 'utf8'));
  const _ans = JSON.parse(_rfs_E01(new URL('../assessment/answers.json', import.meta.url), 'utf8'));
  _assert_E01.equal(_tasks.version, _ans.version, 'E01: tasks/answers version mismatch');
  for (const _task of _tasks.tasks || []) {
    const _rec = _ans.answers?.[_task.id];
    _assert_E01.ok(_rec, 'E01: missing answer for ' + _task.id);
    _assert_E01.ok((_rec.working || _rec.explanation || '').trim().length > 0, 'E01: empty working for ' + _task.id);
    for (const _f of _task.fields || []) {
      if (_f.type === 'text') continue;
      const _exp = _rec.fields?.[_f.name];
      _assert_E01.ok(_exp, 'E01: missing field key ' + _task.id + '.' + _f.name);
      if (_f.type === 'choice') {
        const _opts = (_f.options || []).map((o) => String(typeof o === 'object' ? o.value : o));
        _assert_E01.ok(_opts.includes(String(_exp.value)), 'E01: invalid choice key ' + _task.id + '.' + _f.name);
      } else {
        _assert_E01.ok(Number.isFinite(_exp.value), 'E01: non-finite key ' + _task.id + '.' + _f.name);
        const _tol = _f.type === 'integer' ? 0 : Number(_exp.tolerance ?? 1e-6);
        for (const _m of _exp.misconceptions || []) {
          const _mv = Number(_m.value);
          if (Number.isFinite(_mv)) {
            _assert_E01.ok(Math.abs(_mv - Number(_exp.value)) > _tol + 1e-9, 'E01: misconception overlaps tolerance in ' + _task.id + '.' + _f.name);
          }
        }
      }
    }
  }
}

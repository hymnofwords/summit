import assert from 'node:assert/strict';
const a = [10, -5, 8, -12, 6], b = [-1, 2, 1, -0.5, 1.5], vol = [0.2, 0.2, 0.4, 0.4, 0.2];
const pnl = (na, nb) => a.reduce((s, x, i) => s + 10 * na[i] * x + 100 * nb[i] * b[i], 0);
const cash = 52000 * 0.15, m = 1 / Math.sqrt(0.5), zero = [0, 0, 0, 0, 0];
const v1 = pnl([1, 1, 1, 1, 1], zero);
const n2 = vol.map(() => Math.round(cash / 1000));
const n3 = vol.map((v) => Math.round(cash / (5000 * v)));
const exA = vol.map((v) => (cash * 0.5 * m) / (5000 * v)), exB = vol.map(() => (cash * 0.5 * m) / 2400);
const n4a = exA.map(Math.round), n4b = exB.map(Math.round);
assert.deepEqual(n3, [8, 8, 4, 4, 8]); assert.deepEqual(n4a, [6, 6, 3, 3, 6]); assert.deepEqual(n4b, [2, 2, 2, 2, 2]);
assert.equal(v1, 70); assert.equal(pnl(n2, zero), 560); assert.equal(pnl(n3, zero), 720); assert.equal(pnl(n4a, n4b), 1140);
assert.ok(Math.abs(pnl(exA, exB) - 1185) < 5, `${pnl(exA, exB)}`);
assert.equal(Math.round((4000 * 0.15 * 0.5 * m) / 1000), 0); assert.equal(Math.round((4000 * 0.15 * 0.5 * m) / 2400), 0);
// lesson numbers
const mm = 1 / Math.sqrt(0.4375);
assert.ok(Math.abs(mm - 1.51) < 0.005);
assert.equal(Math.round((100000 * 0.2 * 0.25 * mm) / 3200), 2);
assert.ok(Math.abs(6400 * Math.sqrt(7) - 16933) < 1);
assert.equal(Math.round((20000 * 0.2 * 0.25 * mm) / 3200), 0);

// Independent assessment/answers.json structural & misconception-isolation verification
import { readFileSync as _rfs_L02 } from 'node:fs';
import _assert_L02 from 'node:assert/strict';
{
  const _tasks = JSON.parse(_rfs_L02(new URL('../assessment/tasks.json', import.meta.url), 'utf8'));
  const _ans = JSON.parse(_rfs_L02(new URL('../assessment/answers.json', import.meta.url), 'utf8'));
  _assert_L02.equal(_tasks.version, _ans.version, 'L02: tasks/answers version mismatch');
  for (const _task of _tasks.tasks || []) {
    const _rec = _ans.answers?.[_task.id];
    _assert_L02.ok(_rec, 'L02: missing answer for ' + _task.id);
    _assert_L02.ok((_rec.working || _rec.explanation || '').trim().length > 0, 'L02: empty working for ' + _task.id);
    for (const _f of _task.fields || []) {
      if (_f.type === 'text') continue;
      const _exp = _rec.fields?.[_f.name];
      _assert_L02.ok(_exp, 'L02: missing field key ' + _task.id + '.' + _f.name);
      if (_f.type === 'choice') {
        const _opts = (_f.options || []).map((o) => String(typeof o === 'object' ? o.value : o));
        _assert_L02.ok(_opts.includes(String(_exp.value)), 'L02: invalid choice key ' + _task.id + '.' + _f.name);
      } else {
        _assert_L02.ok(Number.isFinite(_exp.value), 'L02: non-finite key ' + _task.id + '.' + _f.name);
        const _tol = _f.type === 'integer' ? 0 : Number(_exp.tolerance ?? 1e-6);
        for (const _m of _exp.misconceptions || []) {
          const _mv = Number(_m.value);
          if (Number.isFinite(_mv)) {
            _assert_L02.ok(Math.abs(_mv - Number(_exp.value)) > _tol + 1e-9, 'L02: misconception overlaps tolerance in ' + _task.id + '.' + _f.name);
          }
        }
      }
    }
  }
}

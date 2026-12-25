import assert from 'node:assert/strict';
const S = [['A', 40, 0.2, 3, 1.6, true], ['B', 25, 0.3, -1, 1.3, true], ['C', 10, 0.5, 2, 1.1, true], ['D', 5, 0.9, -4, 0.9, true], ['E', -8, 0.7, 1, 0.8, true], ['F', -30, 1.2, -6, 0.6, false]];
const book = (score) => { const r = [...S].sort((a, b) => score(b) - score(a)); return { long: r.slice(0, 2), short: r.slice(-2) }; };
const beta = (b) => 50 * b.long.reduce((s, x) => s + x[4], 0) - 50 * b.short.reduce((s, x) => s + x[4], 0);
const names = (l) => l.map((x) => x[0]).sort().join('');
const mom = book((x) => x[1]), val = book((x) => x[2]), rev = book((x) => -x[3]);
assert.deepEqual([names(mom.long), names(mom.short)], ['AB', 'EF']);
assert.deepEqual([names(val.long), names(val.short)], ['DF', 'AB']);
assert.deepEqual([names(rev.long), names(rev.short)], ['DF', 'AC']);
const near = (a, b) => assert.ok(Math.abs(a - b) < 1e-9, `${a}`);
near(beta(mom), 75); near(beta(val), -70); near(beta(rev), -60);
near(50 * (1.6 + 1.3) - 50 * 0.8, 105); near(50 * (1.6 + 1.3) - 50 * (0.8 + 0.9), 60);
assert.ok(Math.abs(85 / 1.45 - 58.6) < 0.05);
// lesson numbers
near(100 * 2.5 / 4.5, 55.55555555555556); near(100 * 1.4 - 100 * 0.7, 70); near(80 * 0.002 * 50, 8);

// Independent assessment/answers.json structural & misconception-isolation verification
import { readFileSync as _rfs_K03 } from 'node:fs';
import _assert_K03 from 'node:assert/strict';
{
  const _tasks = JSON.parse(_rfs_K03(new URL('../assessment/tasks.json', import.meta.url), 'utf8'));
  const _ans = JSON.parse(_rfs_K03(new URL('../assessment/answers.json', import.meta.url), 'utf8'));
  _assert_K03.equal(_tasks.version, _ans.version, 'K03: tasks/answers version mismatch');
  for (const _task of _tasks.tasks || []) {
    const _rec = _ans.answers?.[_task.id];
    _assert_K03.ok(_rec, 'K03: missing answer for ' + _task.id);
    _assert_K03.ok((_rec.working || _rec.explanation || '').trim().length > 0, 'K03: empty working for ' + _task.id);
    for (const _f of _task.fields || []) {
      if (_f.type === 'text') continue;
      const _exp = _rec.fields?.[_f.name];
      _assert_K03.ok(_exp, 'K03: missing field key ' + _task.id + '.' + _f.name);
      if (_f.type === 'choice') {
        const _opts = (_f.options || []).map((o) => String(typeof o === 'object' ? o.value : o));
        _assert_K03.ok(_opts.includes(String(_exp.value)), 'K03: invalid choice key ' + _task.id + '.' + _f.name);
      } else {
        _assert_K03.ok(Number.isFinite(_exp.value), 'K03: non-finite key ' + _task.id + '.' + _f.name);
        const _tol = _f.type === 'integer' ? 0 : Number(_exp.tolerance ?? 1e-6);
        for (const _m of _exp.misconceptions || []) {
          const _mv = Number(_m.value);
          if (Number.isFinite(_mv)) {
            _assert_K03.ok(Math.abs(_mv - Number(_exp.value)) > _tol + 1e-9, 'K03: misconception overlaps tolerance in ' + _task.id + '.' + _f.name);
          }
        }
      }
    }
  }
}

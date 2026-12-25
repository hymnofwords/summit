import assert from 'node:assert/strict';
let seed = 12345;
const rnd = () => (seed = (seed * 16807) % 2147483647) / 2147483647;
let sum = 0, anyB = 0, anyBH = 0, lo = 100, hi = 0; const R = 4000, m = 100;
for (let k = 0; k < R; k++) {
  const p = Array.from({ length: m }, rnd).sort((a, b) => a - b);
  const plain = p.filter((x) => x < 0.05).length;
  sum += plain; lo = Math.min(lo, plain); hi = Math.max(hi, plain);
  if (p[0] < 0.05 / m) anyB++;
  if (p.some((x, i) => x <= (0.05 * (i + 1)) / m)) anyBH++;
}
assert.ok(Math.abs(sum / R - 5) < 0.2); assert.ok(lo <= 1 && hi >= 11);
assert.ok(anyB / R > 0.035 && anyB / R < 0.065); assert.ok(anyBH / R > 0.035 && anyBH / R < 0.065);
// lesson
assert.ok(Math.abs(1 - 0.95 ** 20 - 0.64) < 0.002);
assert.equal(2 * (7.5 ** 2 / 37.5 + 7.5 ** 2 / 62.5), 4.8);
const pv = [0.004, 0.011, 0.019, 0.035, 0.21, 0.6];
assert.equal(Math.max(...pv.map((x, i) => (x <= (0.05 * (i + 1)) / 6 ? i + 1 : 0))), 3);
assert.ok(Math.abs(2.75 ** -3 - 0.048) < 0.001);

// Independent assessment/answers.json structural & misconception-isolation verification
import { readFileSync as _rfs_F03 } from 'node:fs';
import _assert_F03 from 'node:assert/strict';
{
  const _tasks = JSON.parse(_rfs_F03(new URL('../assessment/tasks.json', import.meta.url), 'utf8'));
  const _ans = JSON.parse(_rfs_F03(new URL('../assessment/answers.json', import.meta.url), 'utf8'));
  _assert_F03.equal(_tasks.version, _ans.version, 'F03: tasks/answers version mismatch');
  for (const _task of _tasks.tasks || []) {
    const _rec = _ans.answers?.[_task.id];
    _assert_F03.ok(_rec, 'F03: missing answer for ' + _task.id);
    _assert_F03.ok((_rec.working || _rec.explanation || '').trim().length > 0, 'F03: empty working for ' + _task.id);
    for (const _f of _task.fields || []) {
      if (_f.type === 'text') continue;
      const _exp = _rec.fields?.[_f.name];
      _assert_F03.ok(_exp, 'F03: missing field key ' + _task.id + '.' + _f.name);
      if (_f.type === 'choice') {
        const _opts = (_f.options || []).map((o) => String(typeof o === 'object' ? o.value : o));
        _assert_F03.ok(_opts.includes(String(_exp.value)), 'F03: invalid choice key ' + _task.id + '.' + _f.name);
      } else {
        _assert_F03.ok(Number.isFinite(_exp.value), 'F03: non-finite key ' + _task.id + '.' + _f.name);
        const _tol = _f.type === 'integer' ? 0 : Number(_exp.tolerance ?? 1e-6);
        for (const _m of _exp.misconceptions || []) {
          const _mv = Number(_m.value);
          if (Number.isFinite(_mv)) {
            _assert_F03.ok(Math.abs(_mv - Number(_exp.value)) > _tol + 1e-9, 'F03: misconception overlaps tolerance in ' + _task.id + '.' + _f.name);
          }
        }
      }
    }
  }
}

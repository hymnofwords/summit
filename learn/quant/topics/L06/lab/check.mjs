// Confirms lesson and assessment figures.
import assert from 'node:assert/strict';
const near = (a, b, t = 0.006) => assert.ok(Math.abs(a - b) < t, `${a} != ${b}`);
const bo = (x, lo, hi) => 40 * (x - (hi + lo) / 2) / (hi - lo);
near(bo(108, 90, 110), 16); near(bo(115, 90, 110), 30); near(bo(90, 90, 110), -20); near(bo(45, 40, 60), -10); near(bo(75, 50, 70), 30);
const skew = (x) => { const m = x.reduce((s, v) => s + v, 0) / x.length; const k = (p) => x.reduce((s, v) => s + (v - m) ** p, 0) / x.length; return k(3) / k(2) ** 1.5; };
near(skew([2, 1, 0, -1, -2, -12]), -1.49); near(skew([2, 1, 0, -1, -2]), 0);
near(skew([1, 1, 1, 1, -4]), -1.5); near(Math.sqrt(6 / 250), 0.155);

// Independent assessment/answers.json structural & misconception-isolation verification
import { readFileSync as _rfs_L06 } from 'node:fs';
import _assert_L06 from 'node:assert/strict';
{
  const _tasks = JSON.parse(_rfs_L06(new URL('../assessment/tasks.json', import.meta.url), 'utf8'));
  const _ans = JSON.parse(_rfs_L06(new URL('../assessment/answers.json', import.meta.url), 'utf8'));
  _assert_L06.equal(_tasks.version, _ans.version, 'L06: tasks/answers version mismatch');
  for (const _task of _tasks.tasks || []) {
    const _rec = _ans.answers?.[_task.id];
    _assert_L06.ok(_rec, 'L06: missing answer for ' + _task.id);
    _assert_L06.ok((_rec.working || _rec.explanation || '').trim().length > 0, 'L06: empty working for ' + _task.id);
    for (const _f of _task.fields || []) {
      if (_f.type === 'text') continue;
      const _exp = _rec.fields?.[_f.name];
      _assert_L06.ok(_exp, 'L06: missing field key ' + _task.id + '.' + _f.name);
      if (_f.type === 'choice') {
        const _opts = (_f.options || []).map((o) => String(typeof o === 'object' ? o.value : o));
        _assert_L06.ok(_opts.includes(String(_exp.value)), 'L06: invalid choice key ' + _task.id + '.' + _f.name);
      } else {
        _assert_L06.ok(Number.isFinite(_exp.value), 'L06: non-finite key ' + _task.id + '.' + _f.name);
        const _tol = _f.type === 'integer' ? 0 : Number(_exp.tolerance ?? 1e-6);
        for (const _m of _exp.misconceptions || []) {
          const _mv = Number(_m.value);
          if (Number.isFinite(_mv)) {
            _assert_L06.ok(Math.abs(_mv - Number(_exp.value)) > _tol + 1e-9, 'L06: misconception overlaps tolerance in ' + _task.id + '.' + _f.name);
          }
        }
      }
    }
  }
}

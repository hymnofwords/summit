// Confirms lesson and lab figures.
import assert from 'node:assert/strict';
const near = (a, b, t = 1e-4) => assert.ok(Math.abs(a - b) < t, `${a} != ${b}`);
const w1 = (0.18 - 0.08) / 0.26, w2 = 1 - w1;
near(w1, 0.3846); near(0.04 * w1 * w1 + 0.09 * w2 * w2, 0.04);
near(0.02 * w1 + 0.03 * w2, 0.02615); near(Math.abs(w1 - 0.5) + Math.abs(w2 - 0.5), 0.2308);
let best = 0;
for (let i = 0; i <= 1000; i++) for (let j = 0; j <= 1000; j++) {
  const a = i / 1000, b = j / 1000;
  if (a + b <= 1 + 1e-9 && Math.abs(a - 0.5) + Math.abs(b - 0.5) <= 0.4 + 1e-9 && 0.04 * a * a + 0.09 * b * b <= 0.04 + 1e-9) best = Math.max(best, 0.02 * a + 0.03 * b);
}
near(best, 0.02615, 5e-5);
near(0.03 * 70 + 0.02 * 30, 2.7); near(Math.cos(Math.PI / 8), 0.9239);
assert.equal(Math.max(4 - 5, 9 - 5, 13 - 10, 0), 4);

// Independent assessment/answers.json structural & misconception-isolation verification
import { readFileSync as _rfs_D08 } from 'node:fs';
import _assert_D08 from 'node:assert/strict';
{
  const _tasks = JSON.parse(_rfs_D08(new URL('../assessment/tasks.json', import.meta.url), 'utf8'));
  const _ans = JSON.parse(_rfs_D08(new URL('../assessment/answers.json', import.meta.url), 'utf8'));
  _assert_D08.equal(_tasks.version, _ans.version, 'D08: tasks/answers version mismatch');
  for (const _task of _tasks.tasks || []) {
    const _rec = _ans.answers?.[_task.id];
    _assert_D08.ok(_rec, 'D08: missing answer for ' + _task.id);
    _assert_D08.ok((_rec.working || _rec.explanation || '').trim().length > 0, 'D08: empty working for ' + _task.id);
    for (const _f of _task.fields || []) {
      if (_f.type === 'text') continue;
      const _exp = _rec.fields?.[_f.name];
      _assert_D08.ok(_exp, 'D08: missing field key ' + _task.id + '.' + _f.name);
      if (_f.type === 'choice') {
        const _opts = (_f.options || []).map((o) => String(typeof o === 'object' ? o.value : o));
        _assert_D08.ok(_opts.includes(String(_exp.value)), 'D08: invalid choice key ' + _task.id + '.' + _f.name);
      } else {
        _assert_D08.ok(Number.isFinite(_exp.value), 'D08: non-finite key ' + _task.id + '.' + _f.name);
        const _tol = _f.type === 'integer' ? 0 : Number(_exp.tolerance ?? 1e-6);
        for (const _m of _exp.misconceptions || []) {
          const _mv = Number(_m.value);
          if (Number.isFinite(_mv)) {
            _assert_D08.ok(Math.abs(_mv - Number(_exp.value)) > _tol + 1e-9, 'D08: misconception overlaps tolerance in ' + _task.id + '.' + _f.name);
          }
        }
      }
    }
  }
}

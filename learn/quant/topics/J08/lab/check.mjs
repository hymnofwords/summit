// Confirms attribution reconciliation and figures.
import assert from 'node:assert/strict';
const near = (a, b, t = 1e-9) => assert.ok(Math.abs(a - b) < t, `${a} != ${b}`);
const split = (wp, wb, rp, rb) => {
  const Rb = wb.reduce((s, w, i) => s + w * rb[i], 0);
  const Rp = wp.reduce((s, w, i) => s + w * rp[i], 0);
  const a = wp.reduce((s, w, i) => s + (w - wb[i]) * (rb[i] - Rb), 0);
  const sel = wb.reduce((s, w, i) => s + w * (rp[i] - rb[i]), 0);
  const x = wp.reduce((s, w, i) => s + (w - wb[i]) * (rp[i] - rb[i]), 0);
  near(a + sel + x, Rp - Rb);
  return [Rp, Rb, a, sel, x];
};
[9.6, 8, 0.5, 0.8, 0.3].forEach((v, i) => near(split([0.7, 0.3], [0.6, 0.4], [12, 4], [10, 5])[i], v));
[8, 8, -0.5, 0.8, -0.3].forEach((v, i) => near(split([0.5, 0.5], [0.6, 0.4], [12, 4], [10, 5])[i], v));
near(2 + 7.2 + 2 + 0.8, 12); near(2 + 7.2 + 2 + 0.3 + 0.5, 12); near(10 - 0.3 - 0.9 - 0.8 - 1.5, 6.5);
near(6.5 * 0.75, 4.875); near(1.5 * 0.8, 1.2);

// Independent assessment/answers.json structural & misconception-isolation verification
import { readFileSync as _rfs_J08 } from 'node:fs';
import _assert_J08 from 'node:assert/strict';
{
  const _tasks = JSON.parse(_rfs_J08(new URL('../assessment/tasks.json', import.meta.url), 'utf8'));
  const _ans = JSON.parse(_rfs_J08(new URL('../assessment/answers.json', import.meta.url), 'utf8'));
  _assert_J08.equal(_tasks.version, _ans.version, 'J08: tasks/answers version mismatch');
  for (const _task of _tasks.tasks || []) {
    const _rec = _ans.answers?.[_task.id];
    _assert_J08.ok(_rec, 'J08: missing answer for ' + _task.id);
    _assert_J08.ok((_rec.working || _rec.explanation || '').trim().length > 0, 'J08: empty working for ' + _task.id);
    for (const _f of _task.fields || []) {
      if (_f.type === 'text') continue;
      const _exp = _rec.fields?.[_f.name];
      _assert_J08.ok(_exp, 'J08: missing field key ' + _task.id + '.' + _f.name);
      if (_f.type === 'choice') {
        const _opts = (_f.options || []).map((o) => String(typeof o === 'object' ? o.value : o));
        _assert_J08.ok(_opts.includes(String(_exp.value)), 'J08: invalid choice key ' + _task.id + '.' + _f.name);
      } else {
        _assert_J08.ok(Number.isFinite(_exp.value), 'J08: non-finite key ' + _task.id + '.' + _f.name);
        const _tol = _f.type === 'integer' ? 0 : Number(_exp.tolerance ?? 1e-6);
        for (const _m of _exp.misconceptions || []) {
          const _mv = Number(_m.value);
          if (Number.isFinite(_mv)) {
            _assert_J08.ok(Math.abs(_mv - Number(_exp.value)) > _tol + 1e-9, 'J08: misconception overlaps tolerance in ' + _task.id + '.' + _f.name);
          }
        }
      }
    }
  }
}

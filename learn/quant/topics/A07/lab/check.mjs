// Confirms lesson, lab and assessment figures.
import assert from 'node:assert/strict';
const near = (a, b, t = 0.005) => assert.ok(Math.abs(a - b) < t, `${a} != ${b}`);
const TAU = 2 * Math.PI;
const f = (m) => [Math.cos(TAU * m / 1440), Math.sin(TAU * m / 1440)];
const d = (p, q) => Math.hypot(p[0] - q[0], p[1] - q[1]);
near(d(f(1439), f(1)), 0.0087, 1e-4); near(d(f(0), f(720)), 2);
near(f(180)[1], f(540)[1], 1e-12); near(f(180)[0], -f(540)[0], 1e-12);
for (let m = 0; m < 1440; m++) {
  const [c, s] = f(m);
  assert.equal(Math.round(((Math.atan2(s, c) + TAU) % TAU) / TAU * 1440) % 1440, m);
}
near(Math.sin(90), 0.894); near(Math.hypot(3, 4), 5); near(Math.atan2(4, 3), 0.927);
near(Math.hypot(2, 0.05), 2.0); near(Math.hypot(0.1, 2.5), 2.5); near(Math.hypot(1, 2), 2.236);
near(Math.hypot(5, 12), 13); near(Math.hypot(8, 15), 17); near((1 * 1) / Math.SQRT2, 0.707);

// Independent assessment/answers.json structural & misconception-isolation verification
import { readFileSync as _rfs_A07 } from 'node:fs';
import _assert_A07 from 'node:assert/strict';
{
  const _tasks = JSON.parse(_rfs_A07(new URL('../assessment/tasks.json', import.meta.url), 'utf8'));
  const _ans = JSON.parse(_rfs_A07(new URL('../assessment/answers.json', import.meta.url), 'utf8'));
  _assert_A07.equal(_tasks.version, _ans.version, 'A07: tasks/answers version mismatch');
  for (const _task of _tasks.tasks || []) {
    const _rec = _ans.answers?.[_task.id];
    _assert_A07.ok(_rec, 'A07: missing answer for ' + _task.id);
    _assert_A07.ok((_rec.working || _rec.explanation || '').trim().length > 0, 'A07: empty working for ' + _task.id);
    for (const _f of _task.fields || []) {
      if (_f.type === 'text') continue;
      const _exp = _rec.fields?.[_f.name];
      _assert_A07.ok(_exp, 'A07: missing field key ' + _task.id + '.' + _f.name);
      if (_f.type === 'choice') {
        const _opts = (_f.options || []).map((o) => String(typeof o === 'object' ? o.value : o));
        _assert_A07.ok(_opts.includes(String(_exp.value)), 'A07: invalid choice key ' + _task.id + '.' + _f.name);
      } else {
        _assert_A07.ok(Number.isFinite(_exp.value), 'A07: non-finite key ' + _task.id + '.' + _f.name);
        const _tol = _f.type === 'integer' ? 0 : Number(_exp.tolerance ?? 1e-6);
        for (const _m of _exp.misconceptions || []) {
          const _mv = Number(_m.value);
          if (Number.isFinite(_mv)) {
            _assert_A07.ok(Math.abs(_mv - Number(_exp.value)) > _tol + 1e-9, 'A07: misconception overlaps tolerance in ' + _task.id + '.' + _f.name);
          }
        }
      }
    }
  }
}

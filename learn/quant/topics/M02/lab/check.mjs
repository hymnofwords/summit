// Confirms lesson and assessment figures.
import assert from 'node:assert/strict';
const near = (a, b, t = 0.006) => assert.ok(Math.abs(a - b) < t, `${a} != ${b}`);
const W = [0, 0.4, -0.1, 0.7, 0.2];
let sum = 0, q = 0;
for (let i = 0; i < W.length - 1; i++) { const d = W[i + 1] - W[i]; sum += W[i] * d; q += d * d; }
near(sum, (W.at(-1) ** 2 - q) / 2, 1e-12);
near(100 * Math.exp(0.08), 108.33); near(100 * Math.exp(0.06), 106.18);
near(Math.log(2) / 5, 0.1386, 1e-4); near(Math.exp(-2.5), 0.0821, 1e-3); near(1 - 5 * 0.5, -1.5);
near(10 + 4 * Math.exp(-2), 10.54); near(2 * 0.3 - 1 * 0.5 - 4 * 0.2, -0.7, 1e-12);
near(50 * Math.exp(0.1), 55.26); near(50 * Math.exp(0.1 - 0.08), 51.01);

// Independent assessment/answers.json structural & misconception-isolation verification
import { readFileSync as _rfs_M02 } from 'node:fs';
import _assert_M02 from 'node:assert/strict';
{
  const _tasks = JSON.parse(_rfs_M02(new URL('../assessment/tasks.json', import.meta.url), 'utf8'));
  const _ans = JSON.parse(_rfs_M02(new URL('../assessment/answers.json', import.meta.url), 'utf8'));
  _assert_M02.equal(_tasks.version, _ans.version, 'M02: tasks/answers version mismatch');
  for (const _task of _tasks.tasks || []) {
    const _rec = _ans.answers?.[_task.id];
    _assert_M02.ok(_rec, 'M02: missing answer for ' + _task.id);
    _assert_M02.ok((_rec.working || _rec.explanation || '').trim().length > 0, 'M02: empty working for ' + _task.id);
    for (const _f of _task.fields || []) {
      if (_f.type === 'text') continue;
      const _exp = _rec.fields?.[_f.name];
      _assert_M02.ok(_exp, 'M02: missing field key ' + _task.id + '.' + _f.name);
      if (_f.type === 'choice') {
        const _opts = (_f.options || []).map((o) => String(typeof o === 'object' ? o.value : o));
        _assert_M02.ok(_opts.includes(String(_exp.value)), 'M02: invalid choice key ' + _task.id + '.' + _f.name);
      } else {
        _assert_M02.ok(Number.isFinite(_exp.value), 'M02: non-finite key ' + _task.id + '.' + _f.name);
        const _tol = _f.type === 'integer' ? 0 : Number(_exp.tolerance ?? 1e-6);
        for (const _m of _exp.misconceptions || []) {
          const _mv = Number(_m.value);
          if (Number.isFinite(_mv)) {
            _assert_M02.ok(Math.abs(_mv - Number(_exp.value)) > _tol + 1e-9, 'M02: misconception overlaps tolerance in ' + _task.id + '.' + _f.name);
          }
        }
      }
    }
  }
}

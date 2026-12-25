// Confirms lesson and assessment figures.
import assert from 'node:assert/strict';
const near = (a, b, t = 1e-4) => assert.ok(Math.abs(a - b) < t, `${a} != ${b}`);
const e = Math.exp;
near(e(0.1) - 1.1, 0.00517, 1e-5); near(0.5 * e(0.1) * 0.01, 0.00553, 1e-5);
near(100 * e(-0.5), 60.653, 1e-3); near(100 * e(-0.6), 54.881, 1e-3);
const p0 = 100 * e(-0.5); near(p0 - 10 * p0 * 0.01, 54.59, 0.01); near(p0 - 0.1 * p0 + 0.5 * 100 * p0 * 1e-4, 54.89, 0.01);
near(Math.sqrt(0.95 * 0.89), 0.9195); near(Math.log(0.95 / 0.89), 0.0652);
let s = 0; for (let i = 0; i < 4; i++) s += 1 / Math.sqrt((i + 0.5) / 4) / 4; near(s, 1.6988, 1e-3);
assert.equal(1 - Math.cos(1e-8), 0); near(2 * Math.sin(0.5e-8) ** 2, 5e-17, 1e-20);
const P = (y) => 5 * e(-y) + 105 * e(-2 * y); near(P(0.05), 99.764, 1e-3);
const d = (P(0.05 + 1e-6) - P(0.05 - 1e-6)) / 2e-6; near(d, -194.772, 1e-2); near(1 / d, -0.005134, 1e-6);
const dB = -500 * e(-0.25); near(dB, -389.4, 1e-2); near(-d / dB, -0.5, 1e-3);
near(Math.log(1.02), 0.0198026, 1e-6);

// Independent assessment/answers.json structural & misconception-isolation verification
import { readFileSync as _rfs_D11 } from 'node:fs';
import _assert_D11 from 'node:assert/strict';
{
  const _tasks = JSON.parse(_rfs_D11(new URL('../assessment/tasks.json', import.meta.url), 'utf8'));
  const _ans = JSON.parse(_rfs_D11(new URL('../assessment/answers.json', import.meta.url), 'utf8'));
  _assert_D11.equal(_tasks.version, _ans.version, 'D11: tasks/answers version mismatch');
  for (const _task of _tasks.tasks || []) {
    const _rec = _ans.answers?.[_task.id];
    _assert_D11.ok(_rec, 'D11: missing answer for ' + _task.id);
    _assert_D11.ok((_rec.working || _rec.explanation || '').trim().length > 0, 'D11: empty working for ' + _task.id);
    for (const _f of _task.fields || []) {
      if (_f.type === 'text') continue;
      const _exp = _rec.fields?.[_f.name];
      _assert_D11.ok(_exp, 'D11: missing field key ' + _task.id + '.' + _f.name);
      if (_f.type === 'choice') {
        const _opts = (_f.options || []).map((o) => String(typeof o === 'object' ? o.value : o));
        _assert_D11.ok(_opts.includes(String(_exp.value)), 'D11: invalid choice key ' + _task.id + '.' + _f.name);
      } else {
        _assert_D11.ok(Number.isFinite(_exp.value), 'D11: non-finite key ' + _task.id + '.' + _f.name);
        const _tol = _f.type === 'integer' ? 0 : Number(_exp.tolerance ?? 1e-6);
        for (const _m of _exp.misconceptions || []) {
          const _mv = Number(_m.value);
          if (Number.isFinite(_mv)) {
            _assert_D11.ok(Math.abs(_mv - Number(_exp.value)) > _tol + 1e-9, 'D11: misconception overlaps tolerance in ' + _task.id + '.' + _f.name);
          }
        }
      }
    }
  }
}

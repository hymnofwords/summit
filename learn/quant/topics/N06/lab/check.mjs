// Confirms lesson and assessment figures.
import assert from 'node:assert/strict';
const near = (a, b, t = 0.006) => assert.ok(Math.abs(a - b) < t, `${a} != ${b}`);
const pdf = (z) => Math.exp(-z * z / 2) / Math.sqrt(2 * Math.PI);
const cdf = (x) => { let s = 0; const n = 4000, a = -8, h = (x - a) / n; for (let i = 0; i < n; i++) s += pdf(a + (i + 0.5) * h) * h; return s; };
const call = (S, v, T) => { const d1 = (Math.log(S / 100) + (0.05 + v * v / 2) * T) / (v * Math.sqrt(T)); return S * cdf(d1) - 100 * Math.exp(-0.05 * T) * cdf(d1 - v * Math.sqrt(T)); };
const c = call(100, 0.2, 1);
near(cdf(0.35), 0.6368, 1e-3); near((call(101, 0.2, 1) - 2 * c + call(99, 0.2, 1)), 0.0188, 1e-3);
near((call(100, 0.2001, 1) - call(100, 0.1999, 1)) / 2e-4, 37.52, 0.02);
near(-(call(100, 0.2, 1.0001) - call(100, 0.2, 0.9999)) / 2e-4, -6.41, 0.02);
near(call(102, 0.21, 1 - 1 / 365) - c, 1.661, 2e-3);
near(call(115, 0.3, 1 - 1 / 365) - c, 14.39, 0.01);

// Independent assessment/answers.json structural & misconception-isolation verification
import { readFileSync as _rfs_N06 } from 'node:fs';
import _assert_N06 from 'node:assert/strict';
{
  const _tasks = JSON.parse(_rfs_N06(new URL('../assessment/tasks.json', import.meta.url), 'utf8'));
  const _ans = JSON.parse(_rfs_N06(new URL('../assessment/answers.json', import.meta.url), 'utf8'));
  _assert_N06.equal(_tasks.version, _ans.version, 'N06: tasks/answers version mismatch');
  for (const _task of _tasks.tasks || []) {
    const _rec = _ans.answers?.[_task.id];
    _assert_N06.ok(_rec, 'N06: missing answer for ' + _task.id);
    _assert_N06.ok((_rec.working || _rec.explanation || '').trim().length > 0, 'N06: empty working for ' + _task.id);
    for (const _f of _task.fields || []) {
      if (_f.type === 'text') continue;
      const _exp = _rec.fields?.[_f.name];
      _assert_N06.ok(_exp, 'N06: missing field key ' + _task.id + '.' + _f.name);
      if (_f.type === 'choice') {
        const _opts = (_f.options || []).map((o) => String(typeof o === 'object' ? o.value : o));
        _assert_N06.ok(_opts.includes(String(_exp.value)), 'N06: invalid choice key ' + _task.id + '.' + _f.name);
      } else {
        _assert_N06.ok(Number.isFinite(_exp.value), 'N06: non-finite key ' + _task.id + '.' + _f.name);
        const _tol = _f.type === 'integer' ? 0 : Number(_exp.tolerance ?? 1e-6);
        for (const _m of _exp.misconceptions || []) {
          const _mv = Number(_m.value);
          if (Number.isFinite(_mv)) {
            _assert_N06.ok(Math.abs(_mv - Number(_exp.value)) > _tol + 1e-9, 'N06: misconception overlaps tolerance in ' + _task.id + '.' + _f.name);
          }
        }
      }
    }
  }
}

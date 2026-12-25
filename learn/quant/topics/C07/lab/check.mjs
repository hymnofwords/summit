import assert from 'node:assert/strict';
const d1 = 0.97, d2 = (98.5 - 4 * d1) / 104;
assert.ok(Math.abs(d2 - 0.909808) < 1e-6);
const z1 = 1 / d1 - 1, z2 = 1 / Math.sqrt(d2) - 1;
const p = (a, b) => 4 / (1 + a) + 104 / (1 + b) ** 2;
assert.ok(Math.abs(p(z1, z2) - 98.5) < 1e-9);
const one = p(z1 + 1e-4, z2) - 98.5, two = p(z1, z2 + 1e-4) - 98.5, both = p(z1 + 1e-4, z2 + 1e-4) - 98.5;
assert.ok(Math.abs(one + 0.00038) < 1e-5 && Math.abs(two + 0.01805) < 1e-5 && Math.abs(both + 0.01842) < 1e-5);
let lo = 0, hi = 0.2;
for (let i = 0; i < 60; i++) { const m = (lo + hi) / 2; if (p(m, m) > 98.5) lo = m; else hi = m; }
assert.ok(Math.abs(lo - 0.04804) < 1e-5);
assert.ok(Math.abs(p(lo + 1e-4, lo + 1e-4) - 98.5 + 0.0184) < 1e-4);
// lesson numbers
const b = (y) => 6 / (1 + y) + 6 / (1 + y) ** 2 + 106 / (1 + y) ** 3;
assert.equal(b(0.05).toFixed(2), '102.72'); assert.equal(b(0.03).toFixed(2), '108.49'); assert.equal(b(0.07).toFixed(2), '97.38');

// Independent assessment/answers.json structural & misconception-isolation verification
import { readFileSync as _rfs_C07 } from 'node:fs';
import _assert_C07 from 'node:assert/strict';
{
  const _tasks = JSON.parse(_rfs_C07(new URL('../assessment/tasks.json', import.meta.url), 'utf8'));
  const _ans = JSON.parse(_rfs_C07(new URL('../assessment/answers.json', import.meta.url), 'utf8'));
  _assert_C07.equal(_tasks.version, _ans.version, 'C07: tasks/answers version mismatch');
  for (const _task of _tasks.tasks || []) {
    const _rec = _ans.answers?.[_task.id];
    _assert_C07.ok(_rec, 'C07: missing answer for ' + _task.id);
    _assert_C07.ok((_rec.working || _rec.explanation || '').trim().length > 0, 'C07: empty working for ' + _task.id);
    for (const _f of _task.fields || []) {
      if (_f.type === 'text') continue;
      const _exp = _rec.fields?.[_f.name];
      _assert_C07.ok(_exp, 'C07: missing field key ' + _task.id + '.' + _f.name);
      if (_f.type === 'choice') {
        const _opts = (_f.options || []).map((o) => String(typeof o === 'object' ? o.value : o));
        _assert_C07.ok(_opts.includes(String(_exp.value)), 'C07: invalid choice key ' + _task.id + '.' + _f.name);
      } else {
        _assert_C07.ok(Number.isFinite(_exp.value), 'C07: non-finite key ' + _task.id + '.' + _f.name);
        const _tol = _f.type === 'integer' ? 0 : Number(_exp.tolerance ?? 1e-6);
        for (const _m of _exp.misconceptions || []) {
          const _mv = Number(_m.value);
          if (Number.isFinite(_mv)) {
            _assert_C07.ok(Math.abs(_mv - Number(_exp.value)) > _tol + 1e-9, 'C07: misconception overlaps tolerance in ' + _task.id + '.' + _f.name);
          }
        }
      }
    }
  }
}

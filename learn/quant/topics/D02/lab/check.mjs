import assert from 'node:assert/strict';
const price = (y) => [1, 2, 3, 4, 5].reduce((s, t) => s + (t === 5 ? 106 : 6) / (1 + y) ** t, 0);
const slope = (y) => [1, 2, 3, 4, 5].reduce((s, t) => s - (t * (t === 5 ? 106 : 6)) / (1 + y) ** (t + 1), 0);

function bisect(f, lo, hi, xtol = 1e-10, ftol = 1e-7) {
  let flo = f(lo);
  const fhi = f(hi);
  if ((flo > 0) === (fhi > 0)) return { status: 'no bracket' };
  for (let i = 1; i <= 200; i++) {
    const mid = (lo + hi) / 2, fm = f(mid);
    if ((fm > 0) === (flo > 0)) { lo = mid; flo = fm; } else hi = mid;
    if (hi - lo <= xtol) return Math.abs(fm) <= ftol ? { status: 'ok', x: mid, steps: i } : { status: 'residual large' };
  }
  return { status: 'step limit' };
}
function newton(f, d, x, ftol = 1e-10) {
  for (let i = 0; i <= 50; i++) {
    if (Math.abs(f(x)) <= ftol) return { status: 'ok', x, steps: i };
    x -= f(x) / d(x);
  }
  return { status: 'step limit' };
}

const miss = (y) => price(y) - 103.75;
const a = bisect(miss, 0, 0.1), b = newton(miss, slope, 0.1);
assert.equal(a.status, 'ok');
assert.equal(b.status, 'ok');
assert.ok(Math.abs(a.x - b.x) < 1e-8);
assert.ok(Math.abs(b.x - 0.051307) < 1e-6);
assert.ok(b.steps < a.steps);
assert.ok(Math.abs(a.x - b.x) <= Math.abs(miss(a.x)) / Math.abs(slope(0.1)) + 1e-12);
assert.equal(bisect((y) => price(y) - 135, 0, 0.2).status, 'no bracket');
assert.equal(bisect((x) => 1 / (x - 0.3), 0, 1).status, 'residual large');

// Independent assessment/answers.json structural & misconception-isolation verification
import { readFileSync as _rfs_D02 } from 'node:fs';
import _assert_D02 from 'node:assert/strict';
{
  const _tasks = JSON.parse(_rfs_D02(new URL('../assessment/tasks.json', import.meta.url), 'utf8'));
  const _ans = JSON.parse(_rfs_D02(new URL('../assessment/answers.json', import.meta.url), 'utf8'));
  _assert_D02.equal(_tasks.version, _ans.version, 'D02: tasks/answers version mismatch');
  for (const _task of _tasks.tasks || []) {
    const _rec = _ans.answers?.[_task.id];
    _assert_D02.ok(_rec, 'D02: missing answer for ' + _task.id);
    _assert_D02.ok((_rec.working || _rec.explanation || '').trim().length > 0, 'D02: empty working for ' + _task.id);
    for (const _f of _task.fields || []) {
      if (_f.type === 'text') continue;
      const _exp = _rec.fields?.[_f.name];
      _assert_D02.ok(_exp, 'D02: missing field key ' + _task.id + '.' + _f.name);
      if (_f.type === 'choice') {
        const _opts = (_f.options || []).map((o) => String(typeof o === 'object' ? o.value : o));
        _assert_D02.ok(_opts.includes(String(_exp.value)), 'D02: invalid choice key ' + _task.id + '.' + _f.name);
      } else {
        _assert_D02.ok(Number.isFinite(_exp.value), 'D02: non-finite key ' + _task.id + '.' + _f.name);
        const _tol = _f.type === 'integer' ? 0 : Number(_exp.tolerance ?? 1e-6);
        for (const _m of _exp.misconceptions || []) {
          const _mv = Number(_m.value);
          if (Number.isFinite(_mv)) {
            _assert_D02.ok(Math.abs(_mv - Number(_exp.value)) > _tol + 1e-9, 'D02: misconception overlaps tolerance in ' + _task.id + '.' + _f.name);
          }
        }
      }
    }
  }
}

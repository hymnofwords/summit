import assert from 'node:assert/strict';
const near = (a, b, e = 0.005) => assert.ok(Math.abs(a - b) < e, `${a} != ${b}`);
const sum = (x) => x.reduce((s, v) => s + v, 0);
const cap = (x) => Math.max(-20, Math.min(20, x));
const scalar = (x) => 10 / (sum(x.map(Math.abs)) / x.length);
const corr = (a, b) => {
  const da = a.map((v) => v - sum(a) / a.length), db = b.map((v) => v - sum(b) / b.length);
  return sum(da.map((v, i) => v * db[i])) / Math.sqrt(sum(da.map((v) => v * v)) * sum(db.map((v) => v * v)));
};
const mult = (w, R) => 1 / Math.sqrt(sum(w.map((a, i) => sum(w.map((b, j) => a * b * R[i][j])))));
const band = (t, held, width) => {
  let traded = 0;
  const path = t.map((x) => { if (Math.abs(x - held) > width * Math.abs(x)) { traded += Math.abs(x - held); held = x; } return held; });
  return { path, traded };
};

const A = [0.3, 0.5, 0.9, 1.4, 0.7, 0.2, -0.4, -0.6, -0.5, 0.4, 0.6, 0.5];
const B = [2.0, -1.0, 1.0, 2.0, -2.0, -3.0, 1.0, -2.0, 3.0, 3.0, -1.0, 2.0];
near(scalar(A), 120 / 7); near(scalar(B), 120 / 23);
const a = A.map((v) => cap(v * scalar(A))), b = B.map((v) => cap(v * scalar(B)));
assert.equal(a[3], 20);
near(corr(a, a), 1, 1e-9); near(mult([0.5, 0.5], [[1, 1], [1, 1]]), 1, 1e-9);
const r = corr(a, b); near(r, 0.0515);
const m = mult([0.5, 0.5], [[1, r], [r, 1]]); near(m, 1.379);
const mix = a.map((v, i) => cap((m * (v + b[i])) / 2));
[10.74, 2.31, 14.24, 20, 1.08, -8.43, -1.13, -14.29, 4.88, 15.52, 3.49, 13.11].forEach((v, i) => near(mix[i], v, 0.006));
a.forEach((v, i) => near((v + v + b[i]) / 3, (2 / 3) * v + (1 / 3) * b[i], 1e-9));
near(mult([1 / 3, 1 / 3, 1 / 3], [[1, 1, r], [1, 1, r], [r, r, 1]]), 1.315);

const targets = [60, 63, 58, 61, 65, 68, 70, 74, 77, 79, 52, 50, 53, -30];
const narrow = band(targets, 60, 0.1), wide = band(targets, 60, 0.25);
assert.deepEqual(narrow.path, [60, 60, 60, 60, 60, 68, 68, 68, 77, 77, 52, 52, 52, -30]);
assert.equal(narrow.traded, 124); assert.equal(band(targets, 60, 0).traded, 144);
assert.deepEqual(wide.path, [60, 60, 60, 60, 60, 60, 60, 60, 60, 60, 60, 60, 60, -30]);
assert.equal(wide.traded, 90);

// lesson numbers
near(corr([8, 2, -6, -4], [6, -2, -2, -2]), 0.843);
near(mult([0.25, 0.25, 0.5], [[1, 0.8, 0.2], [0.8, 1, 0.2], [0.2, 0.2, 1]]), 1.319);
near(mult([2 / 3, 1 / 3], [[1, 0], [0, 1]]), 1.342); near(mult([1 / 3, 1 / 3, 1 / 3], [[1, 0, 0], [0, 1, 0], [0, 0, 1]]), 1.732);
assert.deepEqual(band([40, 43, 39, 42, 38, 41, 40], 40, 0.1), { path: Array(7).fill(40), traded: 0 });
assert.deepEqual(band([40, 42, 43, 44, 45, 48, 49, 46, 30, -20], 40, 0.1), { path: [40, 40, 40, 40, 45, 45, 45, 45, 30, -20], traded: 70 });
const raw = [4, -9, 12, 31, 8, -6, -24, 3];
near(sum(raw.map(Math.abs)) / 8, 12.125); near(sum(raw.map((v) => Math.abs(cap(v)))) / 8, 10.25);

// assessment answers
near(scalar([1.5, -0.5, 2, -3, 0.5]), 6.667);
near(corr([6, -2, 2, -6], [2, 2, -2, -2]), 0.447);
near(mult([0.6, 0.4], [[1, 0.3], [0.3, 1]]), 1.227);
near(mult([2 / 3, 1 / 3], [[1, 0.25], [0.25, 1]]), 1.225);
near(mult([1 / 3, 1 / 3, 1 / 3], [[1, 0.25, 0.25], [0.25, 1, 0.25], [0.25, 0.25, 1]]), 1.414);
assert.deepEqual(band([26, 27, 27, 29, 31, 30, 12, 0], 25, 0.1), { path: [25, 25, 25, 29, 29, 29, 12, 0], traded: 33 });
assert.equal(band([26, 27, 27, 29, 31, 30, 12, 0], 25, 0).traded, 37);
console.log('J02 lab ok');

// Independent assessment/answers.json structural & misconception-isolation verification
import { readFileSync as _rfs_J02 } from 'node:fs';
import _assert_J02 from 'node:assert/strict';
{
  const _tasks = JSON.parse(_rfs_J02(new URL('../assessment/tasks.json', import.meta.url), 'utf8'));
  const _ans = JSON.parse(_rfs_J02(new URL('../assessment/answers.json', import.meta.url), 'utf8'));
  _assert_J02.equal(_tasks.version, _ans.version, 'J02: tasks/answers version mismatch');
  for (const _task of _tasks.tasks || []) {
    const _rec = _ans.answers?.[_task.id];
    _assert_J02.ok(_rec, 'J02: missing answer for ' + _task.id);
    _assert_J02.ok((_rec.working || _rec.explanation || '').trim().length > 0, 'J02: empty working for ' + _task.id);
    for (const _f of _task.fields || []) {
      if (_f.type === 'text') continue;
      const _exp = _rec.fields?.[_f.name];
      _assert_J02.ok(_exp, 'J02: missing field key ' + _task.id + '.' + _f.name);
      if (_f.type === 'choice') {
        const _opts = (_f.options || []).map((o) => String(typeof o === 'object' ? o.value : o));
        _assert_J02.ok(_opts.includes(String(_exp.value)), 'J02: invalid choice key ' + _task.id + '.' + _f.name);
      } else {
        _assert_J02.ok(Number.isFinite(_exp.value), 'J02: non-finite key ' + _task.id + '.' + _f.name);
        const _tol = _f.type === 'integer' ? 0 : Number(_exp.tolerance ?? 1e-6);
        for (const _m of _exp.misconceptions || []) {
          const _mv = Number(_m.value);
          if (Number.isFinite(_mv)) {
            _assert_J02.ok(Math.abs(_mv - Number(_exp.value)) > _tol + 1e-9, 'J02: misconception overlaps tolerance in ' + _task.id + '.' + _f.name);
          }
        }
      }
    }
  }
}

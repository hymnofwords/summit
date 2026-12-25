import assert from 'node:assert/strict';
const S = 10, r = 0.05, T = 1;
const tree = (k, v, N) => {
  const dt = T / N, u = Math.exp(v * Math.sqrt(dt)), d = 1 / u, p = (Math.exp(r * dt) - d) / (u - d);
  let values = Array.from({ length: N + 1 }, (_, i) => (S * u ** i * d ** (N - i)) ** k);
  for (let n = N; n > 0; n--) values = values.slice(1).map((up, i) => Math.exp(-r * dt) * (p * up + (1 - p) * values[i]));
  return values[0];
};
const sq = (v) => 100 * Math.exp(r + v * v), cube = (v) => 1000 * Math.exp(2 * r + 3 * v * v);
assert.ok(Math.abs(sq(0.2) - 109.42) < 0.01 && Math.abs(sq(0.25) - 111.91) < 0.01);
assert.ok(Math.abs(tree(2, 0.2, 100) - 109.41) < 0.01);
assert.ok(Math.abs(cube(0.2) - 1246.08) < 0.01 && Math.abs(cube(0.25) - 1333.09) < 0.01);
assert.ok(Math.abs(tree(3, 0.2, 1000) - cube(0.2)) < 0.3);
// step 3: simulation of the cube
let seed = 3;
const rnd = () => (seed = (seed * 16807) % 2147483647) / 2147483647;
const gauss = () => Math.sqrt(-2 * Math.log(rnd())) * Math.cos(2 * Math.PI * rnd());
let sum = 0, sum2 = 0; const M = 200000;
for (let i = 0; i < M; i++) {
  const x = Math.exp(-r) * (S * Math.exp(r - 0.02 + 0.2 * gauss())) ** 3;
  sum += x; sum2 += x * x;
}
const se = Math.sqrt((sum2 / M - (sum / M) ** 2) / M);
assert.ok(Math.abs(sum / M - cube(0.2)) < 3 * se && se > 1.5 && se < 2.2, `${sum / M} ${se}`);
// lesson numbers
assert.ok(Math.abs(90 / 585 - 0.1538) < 0.001);
assert.ok(Math.abs(900 / (900 + 450) - 2 / 3) < 1e-9);
assert.ok(Math.abs(4 * (9 / 13) ** 2 + 9 * (4 / 13) ** 2 - 36 / 13) < 1e-12);
assert.ok(Math.abs((Math.sqrt(1 + 1e-10) - 1) - 1e-10 / (Math.sqrt(1 + 1e-10) + 1)) > 1e-18);

// Independent assessment/answers.json structural & misconception-isolation verification
import { readFileSync as _rfs_T02 } from 'node:fs';
import _assert_T02 from 'node:assert/strict';
{
  const _tasks = JSON.parse(_rfs_T02(new URL('../assessment/tasks.json', import.meta.url), 'utf8'));
  const _ans = JSON.parse(_rfs_T02(new URL('../assessment/answers.json', import.meta.url), 'utf8'));
  _assert_T02.equal(_tasks.version, _ans.version, 'T02: tasks/answers version mismatch');
  for (const _task of _tasks.tasks || []) {
    const _rec = _ans.answers?.[_task.id];
    _assert_T02.ok(_rec, 'T02: missing answer for ' + _task.id);
    _assert_T02.ok((_rec.working || _rec.explanation || '').trim().length > 0, 'T02: empty working for ' + _task.id);
    for (const _f of _task.fields || []) {
      if (_f.type === 'text') continue;
      const _exp = _rec.fields?.[_f.name];
      _assert_T02.ok(_exp, 'T02: missing field key ' + _task.id + '.' + _f.name);
      if (_f.type === 'choice') {
        const _opts = (_f.options || []).map((o) => String(typeof o === 'object' ? o.value : o));
        _assert_T02.ok(_opts.includes(String(_exp.value)), 'T02: invalid choice key ' + _task.id + '.' + _f.name);
      } else {
        _assert_T02.ok(Number.isFinite(_exp.value), 'T02: non-finite key ' + _task.id + '.' + _f.name);
        const _tol = _f.type === 'integer' ? 0 : Number(_exp.tolerance ?? 1e-6);
        for (const _m of _exp.misconceptions || []) {
          const _mv = Number(_m.value);
          if (Number.isFinite(_mv)) {
            _assert_T02.ok(Math.abs(_mv - Number(_exp.value)) > _tol + 1e-9, 'T02: misconception overlaps tolerance in ' + _task.id + '.' + _f.name);
          }
        }
      }
    }
  }
}

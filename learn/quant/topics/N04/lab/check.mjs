import assert from 'node:assert/strict';

const two = (x) => Math.round(x * 100) / 100 + 0;

function solve({ S, K, u, d, R, n, american }) {
  if (!(d < R && R < u)) throw new RangeError('need d < R < u');
  const q = (R - d) / (u - d);
  const price = (i, j) => S * u ** j * d ** (i - j);
  const put = (s) => Math.max(K - s, 0);
  let V = Array.from({ length: n + 1 }, (_, j) => put(price(n, j)));
  const nodes = {};
  for (let i = n - 1; i >= 0; i--) {
    V = Array.from({ length: i + 1 }, (_, j) => {
      const wait = (q * V[j + 1] + (1 - q) * V[j]) / R;
      const now = put(price(i, j));
      const value = american ? Math.max(wait, now) : wait;
      const shares = (V[j + 1] - V[j]) / (price(i, j) * (u - d));
      const cash = wait - shares * price(i, j);
      nodes[`${i},${j}`] = { wait, now, value, shares, cash, exercise: american && now > wait };
      return value;
    });
  }
  return { value: V[0], nodes, price };
}

const base = { S: 60, K: 62, u: 1.1, d: 0.9, R: 1.01, n: 4 };
assert.throws(() => solve({ ...base, R: 1.12, american: true }), RangeError);

const am = solve({ ...base, american: true });
assert.equal(two(am.value), 5.07);
assert.equal(two(solve({ ...base, american: false }).value), 4.7);
assert.equal(two(am.value - solve({ ...base, american: false }).value), 0.38);

const expected = {
  '3,3': [0, 0, 0, 0, 0], '3,2': [1.42, 0, 1.42, -0.244, 17.39], '3,1': [7.93, 8.54, 8.54, -1, 61.39],
  '3,0': [17.65, 18.26, 18.26, -1, 61.39], '2,2': [0.63, 0, 0.63, -0.098, 7.75], '2,1': [4.58, 2.6, 4.58, -0.599, 40.16],
  '2,0': [12.79, 13.4, 13.4, -1, 61.39], '1,1': [2.39, 0, 2.39, -0.299, 22.12], '1,0': [8.46, 8, 8.46, -0.817, 52.56],
  '0,0': [5.07, 2, 5.07, -0.507, 35.46]
};
for (const [key, [wait, now, value, shares, cash]] of Object.entries(expected)) {
  const x = am.nodes[key];
  assert.deepEqual([two(x.wait), two(x.now), two(x.value), Math.round(x.shares * 1000) / 1000 + 0, two(x.cash)],
    [wait, now, value, shares, cash], key);
}

const exercised = Object.entries(am.nodes).filter(([, x]) => x.exercise).map(([k]) => k).sort();
assert.deepEqual(exercised, ['2,0', '3,0', '3,1']);

// Each holding pays for the value needed at both successors (before any exercise surplus).
for (const [key, x] of Object.entries(am.nodes)) {
  const [i, j] = key.split(',').map(Number);
  if (i === base.n - 1) continue;
  for (const k of [j, j + 1]) {
    const worth = x.shares * am.price(i + 1, k) + x.cash * base.R;
    assert.ok(Math.abs(worth - am.nodes[`${i + 1},${k}`].value) < 1e-9, `${key} -> ${k}`);
  }
}

// Independent assessment/answers.json structural & misconception-isolation verification
import { readFileSync as _rfs_N04 } from 'node:fs';
import _assert_N04 from 'node:assert/strict';
{
  const _tasks = JSON.parse(_rfs_N04(new URL('../assessment/tasks.json', import.meta.url), 'utf8'));
  const _ans = JSON.parse(_rfs_N04(new URL('../assessment/answers.json', import.meta.url), 'utf8'));
  _assert_N04.equal(_tasks.version, _ans.version, 'N04: tasks/answers version mismatch');
  for (const _task of _tasks.tasks || []) {
    const _rec = _ans.answers?.[_task.id];
    _assert_N04.ok(_rec, 'N04: missing answer for ' + _task.id);
    _assert_N04.ok((_rec.working || _rec.explanation || '').trim().length > 0, 'N04: empty working for ' + _task.id);
    for (const _f of _task.fields || []) {
      if (_f.type === 'text') continue;
      const _exp = _rec.fields?.[_f.name];
      _assert_N04.ok(_exp, 'N04: missing field key ' + _task.id + '.' + _f.name);
      if (_f.type === 'choice') {
        const _opts = (_f.options || []).map((o) => String(typeof o === 'object' ? o.value : o));
        _assert_N04.ok(_opts.includes(String(_exp.value)), 'N04: invalid choice key ' + _task.id + '.' + _f.name);
      } else {
        _assert_N04.ok(Number.isFinite(_exp.value), 'N04: non-finite key ' + _task.id + '.' + _f.name);
        const _tol = _f.type === 'integer' ? 0 : Number(_exp.tolerance ?? 1e-6);
        for (const _m of _exp.misconceptions || []) {
          const _mv = Number(_m.value);
          if (Number.isFinite(_mv)) {
            _assert_N04.ok(Math.abs(_mv - Number(_exp.value)) > _tol + 1e-9, 'N04: misconception overlaps tolerance in ' + _task.id + '.' + _f.name);
          }
        }
      }
    }
  }
}

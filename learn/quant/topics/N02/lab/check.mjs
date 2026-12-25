import assert from 'node:assert/strict';

const K = 60, D = 0.975, KD = K * D, bid = 61.20, ask = 61.24, fees = 0.07;
const sets = { A: [4.00, 4.20, 1.22, 1.32], B: [4.40, 4.50, 1.20, 1.26], C: [4.02, 4.10, 1.18, 1.22] };
const two = (x) => Math.round(x * 100) / 100 + 0;

const got = Object.fromEntries(Object.entries(sets).map(([name, [cb, ca, pb, pa]]) => {
  const conv = cb - pa - ask + KD;
  const rev = bid - ca + pb - KD;
  return [name, [
    K + (cb - pa) / D, K + (ca - pb) / D,
    (cb + ca) / 2 - (pb + pa) / 2 - ((bid + ask) / 2 - KD),
    conv, conv - fees, rev, rev - fees
  ].map(two)];
}));

assert.deepEqual(got, {
  A: [62.75, 63.06, 0.11, -0.06, -0.13, -0.28, -0.35],
  B: [63.22, 63.38, 0.5, 0.4, 0.33, -0.6, -0.67],
  C: [62.87, 62.99, 0.14, 0.06, -0.01, -0.22, -0.29]
});

// The conversion package ends flat at any final price.
for (const s of [0, 45, 60, 75, 200]) {
  assert.equal(two(s + Math.max(K - s, 0) - Math.max(s - K, 0) - KD / D), 0);
}

// Independent assessment/answers.json structural & misconception-isolation verification
import { readFileSync as _rfs_N02 } from 'node:fs';
import _assert_N02 from 'node:assert/strict';
{
  const _tasks = JSON.parse(_rfs_N02(new URL('../assessment/tasks.json', import.meta.url), 'utf8'));
  const _ans = JSON.parse(_rfs_N02(new URL('../assessment/answers.json', import.meta.url), 'utf8'));
  _assert_N02.equal(_tasks.version, _ans.version, 'N02: tasks/answers version mismatch');
  for (const _task of _tasks.tasks || []) {
    const _rec = _ans.answers?.[_task.id];
    _assert_N02.ok(_rec, 'N02: missing answer for ' + _task.id);
    _assert_N02.ok((_rec.working || _rec.explanation || '').trim().length > 0, 'N02: empty working for ' + _task.id);
    for (const _f of _task.fields || []) {
      if (_f.type === 'text') continue;
      const _exp = _rec.fields?.[_f.name];
      _assert_N02.ok(_exp, 'N02: missing field key ' + _task.id + '.' + _f.name);
      if (_f.type === 'choice') {
        const _opts = (_f.options || []).map((o) => String(typeof o === 'object' ? o.value : o));
        _assert_N02.ok(_opts.includes(String(_exp.value)), 'N02: invalid choice key ' + _task.id + '.' + _f.name);
      } else {
        _assert_N02.ok(Number.isFinite(_exp.value), 'N02: non-finite key ' + _task.id + '.' + _f.name);
        const _tol = _f.type === 'integer' ? 0 : Number(_exp.tolerance ?? 1e-6);
        for (const _m of _exp.misconceptions || []) {
          const _mv = Number(_m.value);
          if (Number.isFinite(_mv)) {
            _assert_N02.ok(Math.abs(_mv - Number(_exp.value)) > _tol + 1e-9, 'N02: misconception overlaps tolerance in ' + _task.id + '.' + _f.name);
          }
        }
      }
    }
  }
}

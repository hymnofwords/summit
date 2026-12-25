// Confirms lesson, lab and assessment figures.
import assert from 'node:assert/strict';
const near = (a, b, t = 0.006) => assert.ok(Math.abs(a - b) < t, `${a} != ${b}`);
const disc = (f, r) => f.reduce((s, [d, c]) => s + c / (1 + r) ** (d / 365), 0);
const back = (f, r) => {
  let v = 0, last = null;
  for (const [d, c] of [...f].sort((a, b) => b[0] - a[0])) {
    if (last !== null) v /= (1 + r) ** ((last - d) / 365);
    v += c; last = d;
  }
  return v / (1 + r) ** (last / 365);
};
const flows = [[90, 100], [200, 100], [365, 1100]];
near(disc(flows, 0.08), 1212.51); near(back(flows, 0.08), disc(flows, 0.08), 1e-6);
near(disc(flows, 0), 1300); near(1000 * 1.05 ** 10, 1628.89);
near(Math.log(2) / Math.log(1.05), 14.21);
near(100 * (1.1 ** 3 - 1) / 0.1, 331); near(1.01 ** 12 - 1, 0.126825, 1e-6);
near((1 + 0.12 / 365) ** 365 - 1, 0.12747, 1e-5); near(Math.exp(0.12) - 1, 0.12750, 1e-5);
near(1.02 ** 4 - 1, 0.08243, 1e-5); near(500 / 1.06 ** 3, 419.81);
near(100 * (1 - 1.1 ** -3) / 0.1, 248.69); near(Math.log(1.1) + Math.log(0.9), Math.log(0.99), 1e-12);
near(disc([[30, 50], [120, 50], [300, 550]], 0.06), 623.09);
near(Math.log(1.2) + Math.log(0.75) + Math.log(1.1), Math.log(0.99), 1e-12);

// Independent assessment/answers.json structural & misconception-isolation verification
import { readFileSync as _rfs_A06 } from 'node:fs';
import _assert_A06 from 'node:assert/strict';
{
  const _tasks = JSON.parse(_rfs_A06(new URL('../assessment/tasks.json', import.meta.url), 'utf8'));
  const _ans = JSON.parse(_rfs_A06(new URL('../assessment/answers.json', import.meta.url), 'utf8'));
  _assert_A06.equal(_tasks.version, _ans.version, 'A06: tasks/answers version mismatch');
  for (const _task of _tasks.tasks || []) {
    const _rec = _ans.answers?.[_task.id];
    _assert_A06.ok(_rec, 'A06: missing answer for ' + _task.id);
    _assert_A06.ok((_rec.working || _rec.explanation || '').trim().length > 0, 'A06: empty working for ' + _task.id);
    for (const _f of _task.fields || []) {
      if (_f.type === 'text') continue;
      const _exp = _rec.fields?.[_f.name];
      _assert_A06.ok(_exp, 'A06: missing field key ' + _task.id + '.' + _f.name);
      if (_f.type === 'choice') {
        const _opts = (_f.options || []).map((o) => String(typeof o === 'object' ? o.value : o));
        _assert_A06.ok(_opts.includes(String(_exp.value)), 'A06: invalid choice key ' + _task.id + '.' + _f.name);
      } else {
        _assert_A06.ok(Number.isFinite(_exp.value), 'A06: non-finite key ' + _task.id + '.' + _f.name);
        const _tol = _f.type === 'integer' ? 0 : Number(_exp.tolerance ?? 1e-6);
        for (const _m of _exp.misconceptions || []) {
          const _mv = Number(_m.value);
          if (Number.isFinite(_mv)) {
            _assert_A06.ok(Math.abs(_mv - Number(_exp.value)) > _tol + 1e-9, 'A06: misconception overlaps tolerance in ' + _task.id + '.' + _f.name);
          }
        }
      }
    }
  }
}

// Confirms lesson, lab and assessment figures.
import assert from 'node:assert/strict';
const near = (a, b, t = 1e-2) => assert.ok(Math.abs(a - b) < t, `${a} != ${b}`);
const p = (q, fee = 6, imp = 0) => (0.4 - imp * q) * q - fee;
near(p(15), 0); near(p(20), 2); near(p(90), 30);
near(100 - Math.sqrt(7000), 16.33); near(100 + Math.sqrt(7000), 183.67);
near(p(100, 6, 0.002), 14); near(p(150, 6, 0.002), 9); near(p(100, 25, 0.002), -5);
const block = (q) => 0.4 * q - 6 * Math.ceil(q / 100);
near(block(100), 34); near(block(101), 28.4); near(block(115), 34);
near(block(200), 68); near(block(201), 62.4);
const x = (q) => -0.001 * q * q + 0.25 * q - 8;
near(0.25 * 35 - 8, 0.75); near((250 - Math.sqrt(30500)) / 2, 37.68); near((250 + Math.sqrt(30500)) / 2, 212.32); near(x(125), 7.625);

// Independent assessment/answers.json structural & misconception-isolation verification
import { readFileSync as _rfs_A05 } from 'node:fs';
import _assert_A05 from 'node:assert/strict';
{
  const _tasks = JSON.parse(_rfs_A05(new URL('../assessment/tasks.json', import.meta.url), 'utf8'));
  const _ans = JSON.parse(_rfs_A05(new URL('../assessment/answers.json', import.meta.url), 'utf8'));
  _assert_A05.equal(_tasks.version, _ans.version, 'A05: tasks/answers version mismatch');
  for (const _task of _tasks.tasks || []) {
    const _rec = _ans.answers?.[_task.id];
    _assert_A05.ok(_rec, 'A05: missing answer for ' + _task.id);
    _assert_A05.ok((_rec.working || _rec.explanation || '').trim().length > 0, 'A05: empty working for ' + _task.id);
    for (const _f of _task.fields || []) {
      if (_f.type === 'text') continue;
      const _exp = _rec.fields?.[_f.name];
      _assert_A05.ok(_exp, 'A05: missing field key ' + _task.id + '.' + _f.name);
      if (_f.type === 'choice') {
        const _opts = (_f.options || []).map((o) => String(typeof o === 'object' ? o.value : o));
        _assert_A05.ok(_opts.includes(String(_exp.value)), 'A05: invalid choice key ' + _task.id + '.' + _f.name);
      } else {
        _assert_A05.ok(Number.isFinite(_exp.value), 'A05: non-finite key ' + _task.id + '.' + _f.name);
        const _tol = _f.type === 'integer' ? 0 : Number(_exp.tolerance ?? 1e-6);
        for (const _m of _exp.misconceptions || []) {
          const _mv = Number(_m.value);
          if (Number.isFinite(_mv)) {
            _assert_A05.ok(Math.abs(_mv - Number(_exp.value)) > _tol + 1e-9, 'A05: misconception overlaps tolerance in ' + _task.id + '.' + _f.name);
          }
        }
      }
    }
  }
}

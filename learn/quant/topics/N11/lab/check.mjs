// Confirms lesson and assessment figures.
import assert from 'node:assert/strict';
const near = (a, b, t = 0.001) => assert.ok(Math.abs(a - b) < t, `${a} != ${b}`);
near((0.04 - 0.01) / 0.4, 0.075); near((0.04 - 0.09) / 0.4, -0.125); near((0.04 - 0.36) / 0.4, -0.8); near((0.04 - 0.16) / 0.4, -0.3);
near(59 / 60 * 0.0175 - 0.32 / 60, 0.0119, 2e-4); near(0.95 * 0.0175 - 0.05 * 0.32, 0.0006, 1e-4);
near(0.32 / 0.0175, 18.3, 0.1); near((59 / 60) ** 36, 0.546, 0.005);
near(20 / 0.21, 95.24, 0.01); near(95 * 0.0175, 1.6625, 0.01); near((0.0625 - 0.25) / 0.5, -0.375);

// Execute lab solution Python code and verify positive-equity margin ruin & cap cost
import { spawnSync } from 'node:child_process';
import { readFileSync } from 'node:fs';
{
  const solMd = readFileSync(new URL('./solution.md', import.meta.url), 'utf8').replace(/\r\n/g, '\n');
  const pyCode = solMd.match(/```python\n([\s\S]*?)```/)[1];
  const res = spawnSync(process.env.PYTHON || 'python', ['-I', '-c', pyCode], { encoding: 'utf8' });
  assert.equal(res.status, 0, res.stderr);
  assert.match(res.stdout, /uncapped: mean=159\.3 worst=69\.6 ruins=1736\/2000 pos_eq_margin_ruins=1736\/2000 no_crash_3y=0\.551/);
  assert.match(res.stdout, /capped_0\.25_cost_0\.25: mean=211\.7 worst=63\.4 ruins=471\/2000 pos_eq_margin_ruins=471\/2000 no_crash_3y=0\.551/);
}

// Independent assessment/answers.json structural & misconception-isolation verification
import { readFileSync as _rfs_N11 } from 'node:fs';
import _assert_N11 from 'node:assert/strict';
{
  const _tasks = JSON.parse(_rfs_N11(new URL('../assessment/tasks.json', import.meta.url), 'utf8'));
  const _ans = JSON.parse(_rfs_N11(new URL('../assessment/answers.json', import.meta.url), 'utf8'));
  _assert_N11.equal(_tasks.version, _ans.version, 'N11: tasks/answers version mismatch');
  for (const _task of _tasks.tasks || []) {
    const _rec = _ans.answers?.[_task.id];
    _assert_N11.ok(_rec, 'N11: missing answer for ' + _task.id);
    _assert_N11.ok((_rec.working || _rec.explanation || '').trim().length > 0, 'N11: empty working for ' + _task.id);
    for (const _f of _task.fields || []) {
      if (_f.type === 'text') continue;
      const _exp = _rec.fields?.[_f.name];
      _assert_N11.ok(_exp, 'N11: missing field key ' + _task.id + '.' + _f.name);
      if (_f.type === 'choice') {
        const _opts = (_f.options || []).map((o) => String(typeof o === 'object' ? o.value : o));
        _assert_N11.ok(_opts.includes(String(_exp.value)), 'N11: invalid choice key ' + _task.id + '.' + _f.name);
      } else {
        _assert_N11.ok(Number.isFinite(_exp.value), 'N11: non-finite key ' + _task.id + '.' + _f.name);
        const _tol = _f.type === 'integer' ? 0 : Number(_exp.tolerance ?? 1e-6);
        for (const _m of _exp.misconceptions || []) {
          const _mv = Number(_m.value);
          if (Number.isFinite(_mv)) {
            _assert_N11.ok(Math.abs(_mv - Number(_exp.value)) > _tol + 1e-9, 'N11: misconception overlaps tolerance in ' + _task.id + '.' + _f.name);
          }
        }
      }
    }
  }
}

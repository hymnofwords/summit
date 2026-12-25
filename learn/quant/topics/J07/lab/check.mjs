// Plays the account through and confirms figures.
import assert from 'node:assert/strict';
const near = (a, b, t = 1) => assert.ok(Math.abs(a - b) < t, `${a} != ${b}`);
let bonds = 5e6, loan = 4.5e6, cash = 2e5;
const call = (h) => { const c = loan - h * bonds; loan -= c; cash -= c; return c; };
bonds *= 0.97; near(call(0.9), 135000); near(cash, 65000); near(bonds + cash - loan, 550000);
near(call(0.8), 485000); near(cash, -420000); near(bonds + cash - loan, 550000);
const V = 420000 / (0.98 - 0.8); near(V, 2333333);
bonds -= V; cash += 0.98 * V; loan -= cash; cash = 0; near(loan, 0.8 * bonds); near(550000 - bonds + loan, 46667);
const before = bonds; bonds *= 0.98; near(before - bonds, 50333, 10); near(loan - 0.8 * bonds, 40267, 10);
near(200000 / 4.5e6 * 100, 4.44, 0.01); near((1 / 0.7 - 1) * 100, 42.9, 0.05);

// Independent assessment/answers.json structural & misconception-isolation verification
import { readFileSync as _rfs_J07 } from 'node:fs';
import _assert_J07 from 'node:assert/strict';
{
  const _tasks = JSON.parse(_rfs_J07(new URL('../assessment/tasks.json', import.meta.url), 'utf8'));
  const _ans = JSON.parse(_rfs_J07(new URL('../assessment/answers.json', import.meta.url), 'utf8'));
  _assert_J07.equal(_tasks.version, _ans.version, 'J07: tasks/answers version mismatch');
  for (const _task of _tasks.tasks || []) {
    const _rec = _ans.answers?.[_task.id];
    _assert_J07.ok(_rec, 'J07: missing answer for ' + _task.id);
    _assert_J07.ok((_rec.working || _rec.explanation || '').trim().length > 0, 'J07: empty working for ' + _task.id);
    for (const _f of _task.fields || []) {
      if (_f.type === 'text') continue;
      const _exp = _rec.fields?.[_f.name];
      _assert_J07.ok(_exp, 'J07: missing field key ' + _task.id + '.' + _f.name);
      if (_f.type === 'choice') {
        const _opts = (_f.options || []).map((o) => String(typeof o === 'object' ? o.value : o));
        _assert_J07.ok(_opts.includes(String(_exp.value)), 'J07: invalid choice key ' + _task.id + '.' + _f.name);
      } else {
        _assert_J07.ok(Number.isFinite(_exp.value), 'J07: non-finite key ' + _task.id + '.' + _f.name);
        const _tol = _f.type === 'integer' ? 0 : Number(_exp.tolerance ?? 1e-6);
        for (const _m of _exp.misconceptions || []) {
          const _mv = Number(_m.value);
          if (Number.isFinite(_mv)) {
            _assert_J07.ok(Math.abs(_mv - Number(_exp.value)) > _tol + 1e-9, 'J07: misconception overlaps tolerance in ' + _task.id + '.' + _f.name);
          }
        }
      }
    }
  }
}

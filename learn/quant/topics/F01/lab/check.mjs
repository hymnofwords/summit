import assert from 'node:assert/strict';
const mean = (a) => a.reduce((x, y) => x + y, 0) / a.length;
const med = (a) => { const s = [...a].sort((x, y) => x - y), m = s.length >> 1; return s.length % 2 ? s[m] : (s[m - 1] + s[m]) / 2; };
const all = [12, 8, 5, 3, -4, -90], live = all.slice(0, -1);
assert.deepEqual([mean(all), med(all), Math.min(...all)], [-11, 4, -90]);
assert.deepEqual([mean(live), med(live), Math.min(...live)], [4.8, 5, -4]);
const x = [0.4, -0.2, 0.1, 0.3, -0.5, 0.2, 0.0, -0.1, 0.6, -6.0];
assert.ok(Math.abs(mean(x) + 0.52) < 1e-9); assert.ok(Math.abs(med(x) - 0.05) < 1e-9);
const sd = (a) => Math.sqrt(a.reduce((s, v) => s + (v - mean(a)) ** 2, 0) / (a.length - 1));
assert.equal(sd(x).toFixed(2), '1.95'); assert.equal(sd(x.slice(0, -1)).toFixed(2), '0.33'); assert.equal(mean(x.slice(0, -1)).toFixed(2), '0.09');
assert.ok(Math.abs(med(x.map((v) => Math.abs(v - 0.05))) - 0.25) < 1e-9);
assert.ok(Math.abs(mean([9, 7, 4, -2, -45]) + 5.4) < 1e-9); assert.equal(mean([9, 7, 4, -2]), 4.5);

// Independent assessment/answers.json structural & misconception-isolation verification
import { readFileSync as _rfs_F01 } from 'node:fs';
import _assert_F01 from 'node:assert/strict';
{
  const _tasks = JSON.parse(_rfs_F01(new URL('../assessment/tasks.json', import.meta.url), 'utf8'));
  const _ans = JSON.parse(_rfs_F01(new URL('../assessment/answers.json', import.meta.url), 'utf8'));
  _assert_F01.equal(_tasks.version, _ans.version, 'F01: tasks/answers version mismatch');
  for (const _task of _tasks.tasks || []) {
    const _rec = _ans.answers?.[_task.id];
    _assert_F01.ok(_rec, 'F01: missing answer for ' + _task.id);
    _assert_F01.ok((_rec.working || _rec.explanation || '').trim().length > 0, 'F01: empty working for ' + _task.id);
    for (const _f of _task.fields || []) {
      if (_f.type === 'text') continue;
      const _exp = _rec.fields?.[_f.name];
      _assert_F01.ok(_exp, 'F01: missing field key ' + _task.id + '.' + _f.name);
      if (_f.type === 'choice') {
        const _opts = (_f.options || []).map((o) => String(typeof o === 'object' ? o.value : o));
        _assert_F01.ok(_opts.includes(String(_exp.value)), 'F01: invalid choice key ' + _task.id + '.' + _f.name);
      } else {
        _assert_F01.ok(Number.isFinite(_exp.value), 'F01: non-finite key ' + _task.id + '.' + _f.name);
        const _tol = _f.type === 'integer' ? 0 : Number(_exp.tolerance ?? 1e-6);
        for (const _m of _exp.misconceptions || []) {
          const _mv = Number(_m.value);
          if (Number.isFinite(_mv)) {
            _assert_F01.ok(Math.abs(_mv - Number(_exp.value)) > _tol + 1e-9, 'F01: misconception overlaps tolerance in ' + _task.id + '.' + _f.name);
          }
        }
      }
    }
  }
}

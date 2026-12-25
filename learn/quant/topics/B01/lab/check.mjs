// Runs the lab solution in a fresh Python process for each case. Usage: node lab/check.mjs
import assert from 'node:assert/strict';
import { readFileSync } from 'node:fs';
import { spawnSync } from 'node:child_process';

const md = readFileSync(new URL('./solution.md', import.meta.url), 'utf8').replace(/\r\n/g, '\n');
const code = md.match(/```python\n([\s\S]*?)```/)[1];
const run = (src, q, p) =>
  spawnSync(process.env.PYTHON || 'python', ['-I', '-c', src], { input: `${q}\n${p}\n`, encoding: 'utf8' });

assert.match(run(code, '15', '8.40').stdout, /Order value: 126\.00\s*$/);
assert.match(run(code, '25', '8.40').stdout, /Order value: 210\.00\s*$/);
assert.match(run(code, 'fifteen', '8.40').stderr, /ValueError/);

const unconverted = code.replace('quantity * price', 'quantity_text * price_text').replace('{total:.2f}', '{total}');
assert.match(run(unconverted, '15', '8.40').stderr, /TypeError: can't multiply sequence by non-int of type 'str'/);
const joined = code.replace('quantity * price', 'quantity_text + price_text').replace('{total:.2f}', '{total}');
assert.match(run(joined, '15', '8.40').stdout, /Order value: 158\.40\s*$/);

console.log('B01 lab check PASS');

// Independent assessment/answers.json structural & misconception-isolation verification
import { readFileSync as _rfs_B01 } from 'node:fs';
import _assert_B01 from 'node:assert/strict';
{
  const _tasks = JSON.parse(_rfs_B01(new URL('../assessment/tasks.json', import.meta.url), 'utf8'));
  const _ans = JSON.parse(_rfs_B01(new URL('../assessment/answers.json', import.meta.url), 'utf8'));
  _assert_B01.equal(_tasks.version, _ans.version, 'B01: tasks/answers version mismatch');
  for (const _task of _tasks.tasks || []) {
    const _rec = _ans.answers?.[_task.id];
    _assert_B01.ok(_rec, 'B01: missing answer for ' + _task.id);
    _assert_B01.ok((_rec.working || _rec.explanation || '').trim().length > 0, 'B01: empty working for ' + _task.id);
    for (const _f of _task.fields || []) {
      if (_f.type === 'text') continue;
      const _exp = _rec.fields?.[_f.name];
      _assert_B01.ok(_exp, 'B01: missing field key ' + _task.id + '.' + _f.name);
      if (_f.type === 'choice') {
        const _opts = (_f.options || []).map((o) => String(typeof o === 'object' ? o.value : o));
        _assert_B01.ok(_opts.includes(String(_exp.value)), 'B01: invalid choice key ' + _task.id + '.' + _f.name);
      } else {
        _assert_B01.ok(Number.isFinite(_exp.value), 'B01: non-finite key ' + _task.id + '.' + _f.name);
        const _tol = _f.type === 'integer' ? 0 : Number(_exp.tolerance ?? 1e-6);
        for (const _m of _exp.misconceptions || []) {
          const _mv = Number(_m.value);
          if (Number.isFinite(_mv)) {
            _assert_B01.ok(Math.abs(_mv - Number(_exp.value)) > _tol + 1e-9, 'B01: misconception overlaps tolerance in ' + _task.id + '.' + _f.name);
          }
        }
      }
    }
  }
}

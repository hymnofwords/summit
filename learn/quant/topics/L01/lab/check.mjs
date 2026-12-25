import assert from 'node:assert/strict';
const near = (a, b, e = 0.005) => assert.ok(Math.abs(a - b) < e, `${a} != ${b}`);
const r2 = (x) => Math.round(x * 100 + 1e-7) / 100;

// Daily ledger: each day = [list of price cash, fees], interest on the last closing balance.
function ledger(start, rate, days) {
  let bal = start, interest = 0; const out = [];
  days.forEach(([cash, fee], i) => {
    const int = i ? r2(bal * rate) : 0;
    bal = r2(bal + cash - fee + int); interest += int; out.push([int, bal]);
  });
  return { bal, interest: r2(interest), out };
}
function series(old, neu) { // old = [Mon,Tue,Wed], neu = [Wed,Thu,Fri]
  const gap = neu[0] - old[2], k = neu[0] / old[2], tail = neu.slice(1);
  return {
    raw: [...old, ...tail],
    diff: [...old.map((p) => p + gap), ...tail],
    ratio: [...old.map((p) => p * k), ...tail],
    chain: (old[2] / old[0]) * (neu[2] / neu[0]) - 1
  };
}

// Lesson 3 and 4
const L = series([96, 98, 100], [104, 103, 106]);
assert.deepEqual(L.diff, [100, 102, 104, 103, 106]);
near(L.ratio[0], 99.84); near(L.ratio[1], 101.92); near(L.chain, 0.0617, 0.0001); near(L.ratio[4] / L.ratio[0] - 1, L.chain, 1e-9);
const a = ledger(20000, 0.0001, [[(96 - 96.05) * 200, 4], [400, 0], [(99.95 - 98) * 200 + (104 - 104.05) * 200, 8], [-200, 0], [600, 0]]);
assert.deepEqual(a.out, [[0, 19986], [2, 20388], [2.04, 20762.04], [2.08, 20564.12], [2.06, 21166.18]]);
near((99.95 - 96.05) * 200 + (106 - 104.05) * 200 - 12 + a.interest, a.bal - 20000);

// Lesson 5
near(14 * 25 * 3 * 0.83, 871.5); near((2414 * 0.83 - 2400 * 0.85) * 75, -2728.5); near(12000 * 0.02, 240);

// Lab
const B = series([250, 253, 248], [240, 243, 241]);
assert.deepEqual(B.diff, [242, 245, 240, 243, 241]);
near(B.ratio[0], 241.94); near(B.ratio[1], 244.84);
const b = ledger(30000, 0.0002, [[(250 - 250.2) * 150, 9], [3 * 150, 0], [(247.8 - 253) * 150 + (240 - 240.2) * 150, 18], [450, 0], [-300, 0]]);
assert.deepEqual(b.out, [[0, 29961], [5.99, 30416.99], [6.08, 29595.07], [5.92, 30050.99], [6.01, 29757]]);
near(b.interest, 24); near(-240 - 27 + 24, b.bal - 30000); near(-1 * 150 - 0.6 * 150 - 27 + 24, -243);
near(B.chain * 100, -0.387, 0.0005); near(B.ratio[4] / B.ratio[0] - 1, B.chain, 1e-9); near((241 / 242 - 1) * 100, -0.413, 0.0005);

// Assessment
const X = series([50, 52, 55], [52, 53, 56]);
near(X.diff[0], 47); near(X.ratio[0], 47.27); near(X.chain * 100, 18.46);
near((310 - 301.5) * 80 + (305.5 - 308) * 80 - 24, 456);
near(0.25 * 40 / 1.25, 8); near((794 - 800) * 40 * 5 / 1.2, -1000);

// Dates used in lessons and tasks
const back = (iso, n, hol = []) => {
  const d = new Date(iso + 'T00:00:00Z');
  while (n) { d.setUTCDate(d.getUTCDate() - 1); if (d.getUTCDay() % 6 && !hol.includes(d.toISOString().slice(0, 10))) n--; }
  return d.toISOString().slice(0, 10);
};
assert.equal(back('2027-02-25', 3), '2027-02-22');
assert.equal(back('2027-03-19', 3), '2027-03-16');
assert.equal(back('2027-06-09', 2), '2027-06-07');
assert.equal(back('2027-04-30', 3, ['2027-04-28']), '2027-04-26');
for (const [d, wd] of [['2027-02-25', 4], ['2027-03-16', 2], ['2027-03-19', 5], ['2027-06-09', 3], ['2027-06-21', 1], ['2027-04-30', 5], ['2027-05-14', 5], ['2027-04-28', 3]])
  assert.equal(new Date(d + 'T00:00:00Z').getUTCDay(), wd, d);

// Independent assessment/answers.json structural & misconception-isolation verification
import { readFileSync as _rfs_L01 } from 'node:fs';
import _assert_L01 from 'node:assert/strict';
{
  const _tasks = JSON.parse(_rfs_L01(new URL('../assessment/tasks.json', import.meta.url), 'utf8'));
  const _ans = JSON.parse(_rfs_L01(new URL('../assessment/answers.json', import.meta.url), 'utf8'));
  _assert_L01.equal(_tasks.version, _ans.version, 'L01: tasks/answers version mismatch');
  for (const _task of _tasks.tasks || []) {
    const _rec = _ans.answers?.[_task.id];
    _assert_L01.ok(_rec, 'L01: missing answer for ' + _task.id);
    _assert_L01.ok((_rec.working || _rec.explanation || '').trim().length > 0, 'L01: empty working for ' + _task.id);
    for (const _f of _task.fields || []) {
      if (_f.type === 'text') continue;
      const _exp = _rec.fields?.[_f.name];
      _assert_L01.ok(_exp, 'L01: missing field key ' + _task.id + '.' + _f.name);
      if (_f.type === 'choice') {
        const _opts = (_f.options || []).map((o) => String(typeof o === 'object' ? o.value : o));
        _assert_L01.ok(_opts.includes(String(_exp.value)), 'L01: invalid choice key ' + _task.id + '.' + _f.name);
      } else {
        _assert_L01.ok(Number.isFinite(_exp.value), 'L01: non-finite key ' + _task.id + '.' + _f.name);
        const _tol = _f.type === 'integer' ? 0 : Number(_exp.tolerance ?? 1e-6);
        for (const _m of _exp.misconceptions || []) {
          const _mv = Number(_m.value);
          if (Number.isFinite(_mv)) {
            _assert_L01.ok(Math.abs(_mv - Number(_exp.value)) > _tol + 1e-9, 'L01: misconception overlaps tolerance in ' + _task.id + '.' + _f.name);
          }
        }
      }
    }
  }
}

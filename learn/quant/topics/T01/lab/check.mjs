import assert from 'node:assert/strict';
// Part A: stop-or-draw value by backward induction
const value = (win) => {
  const V = (g, b) => (g + b === 0 ? 0 : Math.max(0,
    (g ? (g / (g + b)) * (win + V(g - 1, b)) : 0) + (b ? (b / (g + b)) * (-1 + V(g, b - 1)) : 0)));
  return V;
};
const near = (a, b) => assert.ok(Math.abs(a - b) < 1e-9, `${a} != ${b}`);
near(value(1)(3, 3), 17 / 20); near(value(2)(3, 3), 15 / 4);
// lesson 3 grid and assessment game
for (const [g, b, v] of [[1, 1, 1 / 2], [2, 1, 4 / 3], [1, 2, 0], [2, 2, 2 / 3], [4, 3, 58 / 35], [2, 3, 1 / 5]]) near(value(1)(g, b), v);

// Part B: search every reachable tray position
const reach = (start) => {
  const seen = new Set([start.join()]); const todo = [start];
  while (todo.length) {
    const s = todo.pop();
    for (let to = 0; to < 3; to++) {
      const n = s.map((x, i) => (i === to ? x + 2 : x - 1));
      if (n.every((x) => x >= 0) && !seen.has(n.join())) { seen.add(n.join()); todo.push(n); }
    }
  }
  return [...seen].map((k) => k.split(',').map(Number));
};
assert.ok(!reach([8, 13, 15]).some((s) => s.includes(36)));
assert.ok(reach([7, 13, 16]).some((s) => s.includes(36)));
let t = [6, 15, 15]; for (let i = 0; i < 15; i++) t = [t[0] + 2, t[1] - 1, t[2] - 1];
assert.deepEqual(t, [36, 0, 0]);

// Part C: fast against slow
const stretches = (q) => q.flatMap((_, i) => q.slice(i).map((__, j) => q.slice(i, i + j + 1)));
const sum = (a) => a.reduce((x, y) => x + y, 0);
const slowLong = (q, k) => Math.max(0, ...stretches(q).filter((s) => sum(s) === k).map((s) => s.length));
const count = (q, k) => stretches(q).filter((s) => sum(s) === k).length;
const longest = (q, k) => {
  const first = new Map([[0, 0]]); let p = 0, best = 0;
  q.forEach((x, i) => { p += x; if (first.has(p - k)) best = Math.max(best, i + 1 - first.get(p - k)); if (!first.has(p)) first.set(p, i + 1); });
  return best;
};
const lab = [3, -1, 2, -4, 1, 1, -2, 5, -5, -3];
assert.equal(longest(lab, 0), 9); assert.equal(longest(lab, 2), 7);
let seed = 7; const rnd = () => (seed = (seed * 16807) % 2147483647);
for (let r = 0; r < 500; r++) {
  const q = Array.from({ length: rnd() % 10 }, () => (rnd() % 7) - 3); const k = (rnd() % 5) - 2;
  assert.equal(longest(q, k), slowLong(q, k));
}

// lessons
assert.equal(count([2, -1, -1, 3, -3], 0), 3); assert.equal(count([1, -1, 1, -1], 0), 4); assert.equal(count([0, 0, 0], 0), 6);
assert.equal(37 * 48, 1776); near(92 / 1.15, 80); assert.equal(7 + 49 * 6, 301);
const free = (n, d) => { let c = 0; for (let r = 1; r <= d; r++) { const len = Math.floor((n - r) / d) + 1; c += Math.ceil(len / 2); } return c; };
assert.equal(free(30, 5), 15);

// assessment
assert.equal(73 * 68, 4964); near(87 / 1.16, 75); assert.equal(free(40, 4), 20);
const totals = Array.from({ length: 16 }, (_, w) => 4 * w - 3 * (15 - w));
assert.ok(!totals.includes(10)); assert.ok(totals.includes(11));
const a = [4, -4, 1, 2, -3, 4, -4];
assert.equal(count(a, 0), 7); assert.equal(count(a, 4), 4);
let all = 0, even = 0;
for (let i = 1; i <= 7; i++) for (let j = i + 1; j <= 7; j++) for (let k = j + 1; k <= 7; k++) { all++; if ((i * j * k) % 2 === 0) even++; }
assert.equal(all, 35); assert.equal(even, 31);
console.log('T01 check ok');

// Independent assessment/answers.json structural & misconception-isolation verification
import { readFileSync as _rfs_T01 } from 'node:fs';
import _assert_T01 from 'node:assert/strict';
{
  const _tasks = JSON.parse(_rfs_T01(new URL('../assessment/tasks.json', import.meta.url), 'utf8'));
  const _ans = JSON.parse(_rfs_T01(new URL('../assessment/answers.json', import.meta.url), 'utf8'));
  _assert_T01.equal(_tasks.version, _ans.version, 'T01: tasks/answers version mismatch');
  for (const _task of _tasks.tasks || []) {
    const _rec = _ans.answers?.[_task.id];
    _assert_T01.ok(_rec, 'T01: missing answer for ' + _task.id);
    _assert_T01.ok((_rec.working || _rec.explanation || '').trim().length > 0, 'T01: empty working for ' + _task.id);
    for (const _f of _task.fields || []) {
      if (_f.type === 'text') continue;
      const _exp = _rec.fields?.[_f.name];
      _assert_T01.ok(_exp, 'T01: missing field key ' + _task.id + '.' + _f.name);
      if (_f.type === 'choice') {
        const _opts = (_f.options || []).map((o) => String(typeof o === 'object' ? o.value : o));
        _assert_T01.ok(_opts.includes(String(_exp.value)), 'T01: invalid choice key ' + _task.id + '.' + _f.name);
      } else {
        _assert_T01.ok(Number.isFinite(_exp.value), 'T01: non-finite key ' + _task.id + '.' + _f.name);
        const _tol = _f.type === 'integer' ? 0 : Number(_exp.tolerance ?? 1e-6);
        for (const _m of _exp.misconceptions || []) {
          const _mv = Number(_m.value);
          if (Number.isFinite(_mv)) {
            _assert_T01.ok(Math.abs(_mv - Number(_exp.value)) > _tol + 1e-9, 'T01: misconception overlaps tolerance in ' + _task.id + '.' + _f.name);
          }
        }
      }
    }
  }
}

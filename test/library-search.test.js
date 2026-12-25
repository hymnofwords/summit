import test from 'node:test';
import assert from 'node:assert/strict';
import { existsSync } from 'node:fs';
import { loadCatalog } from '../src/core/catalog.js';

test('Library search: exact titles first, codes as people write them, and help with spelling', () => {
  const catalog = loadCatalog();
  const find = (q, more = {}) => catalog.queryProblems({ q, pageSize: 100, ...more });
  const ids = (q, more) => find(q, more).items.map((p) => p.id);
  try {
    for (const spoilerFree of [true, false]) {
      const got = ids('two sum', { spoilerFree });
      assert.deepEqual(got.slice(0, 3), ['LeetCode:1', 'Problem set:two-sum', 'Kattis:twosum']);
      assert.ok(got.includes('CSES:1640'), 'the words in another order are still found');
      assert.ok(got.indexOf('LeetCode:167') < got.indexOf('CSES:1640'), 'the phrase beats scattered words');
    }
    assert.equal(ids('leetcode two sum')[0], 'LeetCode:1');
    assert.equal(ids('0-1 knapsack')[0], 'DMOJ:dmopc17c2p1');
    for (const code of ['4A', '4/A', 'Codeforces:4/A']) assert.equal(ids(code)[0], 'Codeforces:4/A');

    const typo = find('binary serch');
    assert.equal(typo.corrected, 'binary search');
    assert.match(typo.items[0].title, /^binary search$/i);
    assert.equal(find('binary search').corrected, undefined);
    assert.equal(find('zzzz qqqq').total, 0);

    const pages = [1, 2].flatMap((page) => ids('knapsack', { page, pageSize: 20 }));
    assert.equal(new Set(pages).size, 40, 'pages do not repeat problems');
  } finally {
    catalog.close();
  }
});

test('Problem set: every statement is offline once its texts were fetched', { skip: !existsSync(new URL('../data/problem-set-statements.json', import.meta.url)) }, () => {
  const catalog = loadCatalog();
  try {
    const { total, items } = catalog.queryProblems({ platform: 'Problem set', scope: 'offline', pageSize: 200 });
    assert.equal(total, 501);
    for (const p of items) assert.match(catalog.getExtraStatement(p.id).content_text, /Example|Input/, p.id);
  } finally {
    catalog.close();
  }
});

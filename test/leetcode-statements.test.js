import test from 'node:test';
import assert from 'node:assert/strict';
import { readFileSync } from 'node:fs';
import { loadCatalog } from '../src/core/catalog.js';

test('every statement written for a paid LeetCode problem is complete and in the catalog', () => {
  const texts = Object.entries(JSON.parse(readFileSync(new URL('../data/leetcode-statements.json', import.meta.url), 'utf8')));
  const catalog = loadCatalog();
  const find = catalog.catalogDb.prepare(`SELECT p.has_offline, p.access, e.content_text FROM problems p
    JOIN extra_statements e ON e.problem_id = p.id WHERE p.id = ?`);
  const wrong = [];
  for (const [id, text] of texts) {
    const row = find.get(id);
    if (!row || row.has_offline !== 1 || row.access !== 'Premium' || row.content_text !== text) wrong.push(`${id} catalog`);
    if (!/## Function\n\n```cpp\n[^]+## Example 1\n\n[^]+## Limits\n\n- /.test(text)) wrong.push(`${id} sections`);
  }
  catalog.close();
  assert.equal(texts.length, 89);
  assert.deepEqual(wrong, []);
});

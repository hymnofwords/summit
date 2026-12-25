import test from 'node:test';
import assert from 'node:assert/strict';
import { loadCatalog } from '../src/core/catalog.js';
import { createDayPlanner } from '../src/core/day-plan.js';
import { loadLadder } from '../src/core/ladder.js';
import { loadLearn } from '../src/core/learn.js';

const catalog = loadCatalog();
const ladder = loadLadder();
const learn = loadLearn();
const planDay = createDayPlanner(ladder, catalog, learn);
const days = [...ladder.daysByNum.values()].map((d) => planDay(d, { band: 1500 }));
test.after(() => { learn.close(); catalog.close(); });

test('every line of every Ladder day opens something', () => {
  const dead = [];
  for (const d of days) {
    if (d.kind === 'study' && (!d.lessons.length || !d.topicArticle)) dead.push(`${d.day} lesson`);
    if (d.kind !== 'study' && d.kind !== 'rest' && !d.go) dead.push(`${d.day} room`);
    for (const part of d.practiceParts) if (!part.problems.length && !part.go) dead.push(`${d.day} ${part.text}`);
    for (const r of d.reviews) if (!r.articleId) dead.push(`${d.day} review ${r.block}`);
  }
  assert.deepEqual(dead, []);
});

test('a problem set becomes that many readable problems with the right tag and rating', () => {
  const lookup = catalog.catalogDb.prepare('SELECT platform, tags, rating_num, has_offline, is_blind_pool FROM problems WHERE id = ?');
  const wrong = [];
  let sets = 0;
  for (const d of days) {
    const seen = new Set();
    for (const part of d.practiceParts) {
      for (const p of part.problems) {
        if (seen.has(p.id)) wrong.push(`${d.day} ${p.id} twice`);
        seen.add(p.id);
      }
      const m = part.text.match(/(\d+) problems? (?:tagged “([^”]+)”, )?rated (\d+)(?:–(\d+))?/);
      if (!m || part.go) continue;
      sets++;
      if (part.problems.length !== Number(m[1])) wrong.push(`${d.day} ${part.text}: ${part.problems.length}`);
      for (const p of part.problems) {
        const row = lookup.get(p.id);
        const fits = row.platform === 'Codeforces' && row.has_offline && !row.is_blind_pool
          && row.rating_num >= Number(m[3]) && row.rating_num <= Number(m[4] || m[3]) && (!m[2] || row.tags.split(' | ').includes(m[2]));
        if (!fits) wrong.push(`${d.day} ${p.id} does not fit "${part.text}"`);
      }
    }
  }
  assert.ok(sets > 900, String(sets));
  assert.deepEqual(wrong, []);
});

test('the problems of a day stay the same, and solved ones are marked', () => {
  const day = ladder.daysByNum.get(352);
  const first = planDay(day);
  const id = first.practiceParts[0].problems[0].id;
  const again = planDay(day, { solved: new Set([id]) });
  assert.deepEqual(again.practiceParts.map((p) => p.problems.map((x) => x.id)), first.practiceParts.map((p) => p.problems.map((x) => x.id)));
  assert.equal(again.practiceParts[0].problems[0].solved, true);
  assert.equal(first.lessons[0].id, 'GR-03.02');
  assert.deepEqual(planDay(ladder.daysByNum.get(90)).go, { view: 'contests', contest: { platform: 'AtCoder', q: 'abc' } });
});

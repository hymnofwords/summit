import test from 'node:test';
import assert from 'node:assert/strict';
import { mkdtempSync, rmSync } from 'node:fs';
import os from 'node:os';
import path from 'node:path';
import { createSummitApp } from '../src/server.js';

test('DSA Map: every topic and problem opens, help is recorded, and a round locks it', async () => {
  const dir = mkdtempSync(path.join(os.tmpdir(), 'summit-dsa-'));
  const app = createSummitApp({ dataDir: dir });
  await new Promise((resolve) => app.server.listen(0, '127.0.0.1', resolve));
  const base = `http://127.0.0.1:${app.server.address().port}`;
  const call = async (method, url, body) => {
    const res = await fetch(base + url, {
      method, headers: { 'Content-Type': 'application/json' }, body: body ? JSON.stringify(body) : undefined
    });
    return { status: res.status, data: await res.json() };
  };
  const detail = async (slug) => (await call('GET', `/api/problems/detail?id=${encodeURIComponent(`Problem set:${slug}`)}`)).data;
  try {
    const { tiers } = (await call('GET', '/api/learn/dsa')).data;
    assert.deepEqual(tiers.map((t) => t.topics.length), [5, 15, 12, 5]);

    const slugs = [];
    for (const { slug } of tiers.flatMap((t) => t.topics)) {
      const { topic } = (await call('GET', `/api/learn/dsa/${slug}`)).data;
      assert.ok(topic.primer.length > 500, `${slug} has a primer`);
      slugs.push(...topic.problems.map((p) => p.slug));
    }
    assert.equal(new Set(slugs).size, 176);
    for (const slug of slugs) {
      const p = app.catalog.getProblem(`Problem set:${slug}`);
      assert.ok(p, `${slug} is in the library`);
      assert.ok((await detail(slug)).hasLesson, `${slug} has a lesson`);
    }

    const [first, second] = slugs;
    assert.equal((await call('POST', '/api/learn/dsa/open', { slug: first })).status, 200);
    assert.equal((await detail(first)).knownAssistance, 'hint_1');
    const lesson = (await call('POST', '/api/learn/dsa/lesson', { slug: first })).data;
    assert.match(lesson.html, /<pre|<code/);
    assert.equal((await detail(first)).knownAssistance, 'editorial');
    assert.notEqual((await detail(second)).knownAssistance, 'editorial');

    const random = (await call('POST', '/api/learn/dsa/random', { tier: 4 })).data;
    assert.deepEqual(Object.keys(random), ['problemId'], 'a random problem does not name its topic');
    assert.equal((await call('GET', '/api/learn/dsa/nothing')).status, 404);
    assert.equal((await call('POST', '/api/learn/dsa/lesson', { slug: 'nothing' })).status, 404);

    const round = (await call('POST', '/api/contests', { title: 'Round', kind: 'custom_drill', autoSelectCount: 2, durationMin: 60 })).data;
    assert.equal((await call('POST', `/api/contests/${round.id}/start`, {})).status, 200);
    for (const [method, url, body] of [['GET', '/api/learn/dsa'], ['GET', '/api/learn/dsa/two-pointers'], ['POST', '/api/learn/dsa/lesson', { slug: second }]]) {
      const r = await call(method, url, body);
      assert.ok(r.status >= 400 || r.data.fairModeLocked, `${url} is locked during a round`);
      assert.ok(!r.data.tiers && !r.data.html);
    }
  } finally {
    await new Promise((resolve) => app.server.close(resolve));
    app.storage.close();
    app.learn.close();
    app.bookManager.close();
    app.catalog.close?.();
    rmSync(dir, { recursive: true, force: true, maxRetries: 5 });
  }
});

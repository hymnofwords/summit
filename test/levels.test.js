import test from 'node:test';
import assert from 'node:assert/strict';
import { mkdtempSync, rmSync } from 'node:fs';
import os from 'node:os';
import path from 'node:path';
import { createSummitApp } from '../src/server.js';

async function withApp(run) {
  const dir = mkdtempSync(path.join(os.tmpdir(), 'summit-levels-'));
  const clock = { now: new Date('2026-12-17T10:00:00.000Z') };
  const app = createSummitApp({ dataDir: dir, nowFn: () => clock.now });
  await new Promise((resolve) => app.server.listen(0, '127.0.0.1', resolve));
  const base = `http://127.0.0.1:${app.server.address().port}`;
  const get = async (url) => (await fetch(base + url)).json();
  const post = async (url, body) => {
    const res = await fetch(base + url, { method: 'POST', headers: { 'Content-Type': 'application/json' }, body: JSON.stringify(body) });
    return { status: res.status, ...(await res.json()) };
  };
  try {
    app.storage.updateProfile({ timezone: 'UTC' }, clock.now.toISOString());
    await run({ app, clock, get, post });
  } finally {
    await new Promise((resolve) => app.server.close(resolve));
    app.storage.close();
    app.learn.close();
    app.bookManager.close();
    app.catalog.close?.();
    rmSync(dir, { recursive: true, force: true, maxRetries: 10, retryDelay: 50 });
  }
}

test('every Ladder phase can be chosen as the level of a new account', async () => {
  await withApp(async ({ clock, get, post }) => {
    const { levels } = await get('/api/bootstrap');
    assert.deepEqual(levels.map((l) => l.phase), [0, 1, 2, 3, 4, 5, 6, 7, 8]);
    for (const level of levels) {
      const made = await post('/api/accounts', { username: `Level ${level.phase}`, level: level.phase, timezone: 'UTC' });
      assert.equal(made.status, 201);
      assert.equal(made.dayTracker.calendarDay, level.startDay);
      assert.equal(made.dayTracker.nextUncompletedDay, level.startDay);
      assert.equal(made.dayTracker.missedDaysCount, 0);
      assert.equal(made.profile.setup_completed, true);
    }
    // The next calendar day is the next Ladder day, and the skipped phases are not reported as missed.
    clock.now = new Date('2026-12-18T10:00:00.000Z');
    const { dayTracker } = await get('/api/today');
    assert.equal(dayTracker.calendarDay, levels[8].startDay + 1);
    assert.deepEqual(dayTracker.missedDays.map((d) => d.day), [levels[8].startDay]);
    const overview = await get('/api/ladder/overview');
    assert.equal(overview.currentPhase, 8);
    assert.equal((await post('/api/accounts', { username: 'Nobody', level: 9 })).status, 400);
  });
});

test('changing level keeps finished work, and choosing the same level again moves nothing', async () => {
  await withApp(async ({ clock, get, post }) => {
    await post('/api/accounts', { username: 'Asha', level: 2, timezone: 'UTC', claimDefault: true });
    await post('/api/ladder/days/85', { completed: true });
    clock.now = new Date('2026-12-27T10:00:00.000Z');
    assert.equal((await post('/api/setup/level', { level: 2 })).dayTracker.calendarDay, 95);
    const up = await post('/api/setup/level', { level: 4 });
    assert.equal(up.dayTracker.calendarDay, 351);
    assert.equal(up.dayTracker.completedDaysCount, 1);
    assert.equal(up.profile.starting_stage, 'C');
    assert.equal(up.profile.practice_band, 1400);
    // Back at the earlier level the account continues at its first open day.
    assert.equal((await post('/api/setup/level', { level: 2 })).dayTracker.calendarDay, 86);
    const { account } = await get('/api/bootstrap');
    assert.deepEqual(account.accounts[0].dayAnchor, { day: 86, date: '2026-12-27' });
    const reset = await post('/api/account/reset', { confirmation: 'RESET' });
    assert.equal(reset.dayTracker.calendarDay, 1);
  });
});

test('every study day has lessons, and other days repeat the last study day', async () => {
  await withApp(async ({ app, get, post }) => {
    const { daysByNum } = (await import('../src/core/ladder.js')).loadLadder();
    const { lessonsOfDay } = await import('../src/core/day-lessons.js');
    const ladder = { daysByNum };
    const empty = [];
    for (const [n, day] of daysByNum) {
      const found = lessonsOfDay(ladder, app.learn, n);
      if (!found.lessons.length || (day.kind === 'study' && found.fromDay !== n)) empty.push(`${n} ${day.title}`);
    }
    assert.deepEqual(empty, []);
    assert.deepEqual(lessonsOfDay(ladder, app.learn, 351).reviews, [{ title: 'Dynamic programming I', articleId: 'DP-01' }]);
    assert.equal(lessonsOfDay(ladder, app.learn, 600).lessons[0].title, 'Subtree queries with a BIT');
    await post('/api/accounts', { username: 'Ben', level: 5, timezone: 'UTC' });
    const { dayLessons } = await get('/api/bootstrap');
    assert.equal(dayLessons.day, 561);
    assert.equal(dayLessons.lessons[0].articleId, 'DS-09');
  });
});

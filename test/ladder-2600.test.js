import test from 'node:test';
import assert from 'node:assert/strict';
import { mkdtempSync, rmSync } from 'node:fs';
import os from 'node:os';
import path from 'node:path';
import { createSummitApp } from '../src/server.js';

function makeTempDir() {
  return mkdtempSync(path.join(os.tmpdir(), 'summit-ladder-'));
}
function safeCleanup(dir) {
  try { rmSync(dir, { recursive: true, force: true, maxRetries: 10, retryDelay: 50 }); } catch {}
}

test('0 -> 2600 Ladder: Loads all 1,918 days / 274 weeks / 9 phases, tracks Day 1 ascent, auto-links offline problems & persists snippets/gates', async () => {
  const dir = makeTempDir();
  const { server, storage, catalog } = createSummitApp({ dataDir: dir });
  await new Promise((r) => server.listen(0, '127.0.0.1', r));
  const base = `http://127.0.0.1:${server.address().port}`;

  try {
    // 1. Fresh overview starts cleanly on Day 1 (Phase 0, Week 1)
    const ov1 = await (await fetch(`${base}/api/ladder/overview`)).json();
    assert.equal(ov1.stats.totalDays, 1918);
    assert.equal(ov1.stats.totalWeeks, 274);
    assert.equal(ov1.stats.totalPhases, 9);
    assert.equal(ov1.stats.totalBlocks, 155);
    assert.equal(ov1.stats.totalReviews, 629);
    assert.equal(ov1.stats.totalSnippets, 74);
    assert.equal(ov1.currentDay, 1);
    assert.equal(ov1.currentPhase, 0);
    assert.equal(ov1.currentWeek, 1);
    assert.equal(ov1.nextGate.gateDay, 84);

    // 2. Complete Day 1 -> advances active rung to Day 2
    const done1 = await (await fetch(`${base}/api/ladder/days/1`, {
      method: 'POST', headers: { 'Content-Type': 'application/json' },
      body: JSON.stringify({ completed: true })
    })).json();
    assert.equal(done1.day.completed, true);
    assert.equal(done1.currentDay, 2);

    // 3. Query Day 414 & verify auto-linked offline CSES problem + review line
    const d414Res = await (await fetch(`${base}/api/ladder/days?day=414`)).json();
    assert.equal(d414Res.days.length, 1);
    const d414 = d414Res.days[0];
    assert.equal(d414.day, 414);
    assert.ok(d414.matchedProblems.some((p) => p.id === 'CSES:1145' && p.hasOffline === true));
    assert.ok(d414.reviews.length >= 1);

    // 4. Global search across all 1,918 days
    const searchRes = await (await fetch(`${base}/api/ladder/days?q=segment+tree&limit=20`)).json();
    assert.ok(searchRes.total >= 15);

    // 5. Toggle snippet & save Phase 1 gate
    const firstKey = ov1.snippets[0].key;
    await fetch(`${base}/api/ladder/snippets`, {
      method: 'POST', headers: { 'Content-Type': 'application/json' },
      body: JSON.stringify({ snippetKey: firstKey, completed: true })
    });
    await fetch(`${base}/api/ladder/gates`, {
      method: 'POST', headers: { 'Content-Type': 'application/json' },
      body: JSON.stringify({ phase: 1, passed: true, ratingAtGate: 950 })
    });

    const ov2 = await (await fetch(`${base}/api/ladder/overview`)).json();
    assert.equal(ov2.stats.completedDays, 1);
    assert.equal(ov2.stats.completedSnippets, 1);
    assert.equal(ov2.phases.find((p) => p.phase === 1).gatePassed, true);
    assert.equal(ov2.phases.find((p) => p.phase === 1).gateRating, 950);
  } finally {
    await new Promise((r) => server.close(r));
    storage.close();
    catalog.close();
    safeCleanup(dir);
  }
});

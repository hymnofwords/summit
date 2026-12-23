import test from 'node:test';
import assert from 'node:assert/strict';
import { existsSync, mkdtempSync, rmSync } from 'node:fs';
import os from 'node:os';
import path from 'node:path';
import { createSummitApp } from '../src/server.js';

function makeTempDir() {
  return mkdtempSync(path.join(os.tmpdir(), 'summit-account-today-'));
}
function safeCleanup(dir) {
  try { rmSync(dir, { recursive: true, force: true, maxRetries: 10, retryDelay: 50 }); } catch {}
}

test('Today auto-advances Day 1 -> Day 2 -> Day 5 automatically across calendar days', async () => {
  const dir = makeTempDir();
  let fakeNow = new Date('2026-12-17T10:00:00.000Z');
  const { server, storage, catalog } = createSummitApp({ dataDir: dir, nowFn: () => fakeNow });
  await new Promise((r) => server.listen(0, '127.0.0.1', r));
  const base = `http://127.0.0.1:${server.address().port}`;

  try {
    storage.updateProfile({ timezone: 'UTC' }, fakeNow.toISOString());

    // Day 1 on 2026-12-17
    const t1 = await (await fetch(`${base}/api/today`)).json();
    assert.equal(t1.dayTracker.startDate, '2026-12-17');
    assert.equal(t1.dayTracker.todayDate, '2026-12-17');
    assert.equal(t1.dayTracker.calendarDay, 1);
    assert.equal(t1.dayTracker.todayDay.day, 1);
    assert.equal(t1.dayTracker.missedDaysCount, 0);

    // Complete Day 1
    await fetch(`${base}/api/ladder/days/1`, {
      method: 'POST', headers: { 'Content-Type': 'application/json' },
      body: JSON.stringify({ completed: true })
    });

    // Advance clock to next calendar day (2026-12-18) -> automatically Day 2!
    fakeNow = new Date('2026-12-18T09:00:00.000Z');
    const t2 = await (await fetch(`${base}/api/today`)).json();
    assert.equal(t2.dayTracker.todayDate, '2026-12-18');
    assert.equal(t2.dayTracker.calendarDay, 2);
    assert.equal(t2.dayTracker.todayDay.day, 2);
    assert.equal(t2.dayTracker.missedDaysCount, 0);

    const ov2 = await (await fetch(`${base}/api/ladder/overview`)).json();
    assert.equal(ov2.calendarDay, 2);
    assert.equal(ov2.startDate, '2026-12-17');

    // Advance 3 more days to 2026-12-21 -> automatically Day 5, with Days 2, 3, 4 listed in catch-up!
    fakeNow = new Date('2026-12-21T15:00:00.000Z');
    const t5 = await (await fetch(`${base}/api/today`)).json();
    assert.equal(t5.dayTracker.calendarDay, 5);
    assert.equal(t5.dayTracker.todayDay.day, 5);
    assert.equal(t5.dayTracker.missedDaysCount, 3);
    assert.deepEqual(t5.dayTracker.missedDays.map((m) => m.day), [2, 3, 4]);
  } finally {
    await new Promise((r) => server.close(r));
    storage.close();
    catalog.close();
    safeCleanup(dir);
  }
});

test('Accounts, Setup & Level hiding, Choose Setup Again, and strict RESET confirmation', async () => {
  const dir = makeTempDir();
  let fakeNow = new Date('2026-12-17T10:00:00.000Z');
  const { server, storage, catalog } = createSummitApp({ dataDir: dir, nowFn: () => fakeNow });
  await new Promise((r) => server.listen(0, '127.0.0.1', r));
  const base = `http://127.0.0.1:${server.address().port}`;

  try {
    storage.updateProfile({ timezone: 'UTC' }, fakeNow.toISOString());

    // 1. Fresh state: Setup & Level is visible (setupHidden === false)
    const boot0 = await (await fetch(`${base}/api/bootstrap`)).json();
    assert.equal(boot0.setupHidden, false);
    assert.equal(boot0.account.accountCreated, false);

    // 2. Claim first account as "Clay"
    const acc1Res = await (await fetch(`${base}/api/accounts`, {
      method: 'POST', headers: { 'Content-Type': 'application/json' },
      body: JSON.stringify({ username: 'Clay', language: 'C++20', claimDefault: true })
    })).json();
    assert.equal(acc1Res.account.username, 'Clay');
    assert.equal(acc1Res.account.accountCreated, true);

    // 3. Choose starting stage / complete setup -> Setup & Level hides automatically!
    await fetch(`${base}/api/placement/manual`, {
      method: 'POST', headers: { 'Content-Type': 'application/json' },
      body: JSON.stringify({ startingStage: 'B', practiceBand: 1100 })
    });
    const bootAfterSetup = await (await fetch(`${base}/api/bootstrap`)).json();
    assert.equal(bootAfterSetup.setupHidden, true);
    assert.equal(bootAfterSetup.profile.setup_completed, true);
    assert.equal(bootAfterSetup.profile.starting_stage, 'B');

    // Record some progress on Clay's account (Day 1, snippet, attempt)
    await fetch(`${base}/api/ladder/days/1`, {
      method: 'POST', headers: { 'Content-Type': 'application/json' },
      body: JSON.stringify({ completed: true })
    });
    await fetch(`${base}/api/attempts`, {
      method: 'POST', headers: { 'Content-Type': 'application/json' },
      body: JSON.stringify({ problemId: 'CSES:1068', verdict: 'AC', assistanceLevel: 'none', durationSec: 300 })
    });

    // 4. Create a second isolated account ("AltUser") on a later day -> completely separate DB!
    fakeNow = new Date('2026-12-20T10:00:00.000Z');
    const acc2Res = await (await fetch(`${base}/api/accounts`, {
      method: 'POST', headers: { 'Content-Type': 'application/json' },
      body: JSON.stringify({ username: 'AltUser', language: 'C++20', timezone: 'UTC' })
    })).json();
    assert.equal(acc2Res.account.username, 'AltUser');
    assert.equal(acc2Res.account.accounts.length, 2);
    assert.equal(acc2Res.dayTracker.calendarDay, 1);
    assert.equal(acc2Res.profile.setup_completed, false);

    const altOv = await (await fetch(`${base}/api/ladder/overview`)).json();
    assert.equal(altOv.stats.completedDays, 0);

    // Switch back to Clay -> Clay's progress is intact and Clay is now on Day 4!
    const switchRes = await (await fetch(`${base}/api/accounts/acc_default/switch`, {
      method: 'POST', headers: { 'Content-Type': 'application/json' },
      body: '{}'
    })).json();
    assert.equal(switchRes.account.username, 'Clay');
    assert.equal(switchRes.dayTracker.calendarDay, 4);

    const clayAcc = await (await fetch(`${base}/api/accounts`)).json();
    assert.equal(clayAcc.stats.completedDays, 1);
    assert.equal(clayAcc.stats.attempts, 1);

    // 5. Reset validation: wrong or lowercase confirmation MUST be rejected (400)
    const badReset1 = await fetch(`${base}/api/account/reset`, {
      method: 'POST', headers: { 'Content-Type': 'application/json' },
      body: JSON.stringify({ confirmation: 'reset' })
    });
    assert.equal(badReset1.status, 400);

    const badReset2 = await fetch(`${base}/api/account/reset`, {
      method: 'POST', headers: { 'Content-Type': 'application/json' },
      body: JSON.stringify({ confirmation: '' })
    });
    assert.equal(badReset2.status, 400);

    // 6. Reset with exact "RESET" wipes progress, creates safety recovery copy, resets to Day 1, and reveals Setup & Level!
    const goodResetRes = await fetch(`${base}/api/account/reset`, {
      method: 'POST', headers: { 'Content-Type': 'application/json' },
      body: JSON.stringify({ confirmation: 'RESET' })
    });
    assert.equal(goodResetRes.status, 200);
    const resetBody = await goodResetRes.json();
    assert.equal(resetBody.reset, true);
    assert.ok(existsSync(resetBody.recoveryFile));
    assert.equal(resetBody.account.username, 'Clay'); // Account name preserved
    assert.equal(resetBody.account.startDate, '2026-12-20'); // Restarted at Day 1 today
    assert.equal(resetBody.dayTracker.calendarDay, 1);
    assert.equal(resetBody.profile.setup_completed, false);
    assert.equal(resetBody.profile.placement_status, 'not_started');

    const bootAfterReset = await (await fetch(`${base}/api/bootstrap`)).json();
    assert.equal(bootAfterReset.setupHidden, false);

    const clayAccAfter = await (await fetch(`${base}/api/accounts`)).json();
    assert.equal(clayAccAfter.stats.completedDays, 0);
    assert.equal(clayAccAfter.stats.attempts, 0);
  } finally {
    await new Promise((r) => server.close(r));
    storage.close();
    catalog.close();
    safeCleanup(dir);
  }
});

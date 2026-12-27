import test from 'node:test';
import assert from 'node:assert/strict';
import { mkdtempSync, readFileSync, rmSync } from 'node:fs';
import os from 'node:os';
import path from 'node:path';
import { createSummitApp } from '../src/server.js';

const NOTE = 'PRIVATE-NOTE-MARK';

test('Fair Mode keeps Ladder content and private notes out of every response until the round ends', async () => {
  const dir = mkdtempSync(path.join(os.tmpdir(), 'summit-fair-'));
  const app = createSummitApp({ dataDir: dir });
  await new Promise((resolve) => app.server.listen(0, '127.0.0.1', resolve));
  const base = `http://127.0.0.1:${app.server.address().port}`;
  const call = async (method, url, body) => {
    const res = await fetch(base + url, {
      method, headers: { 'Content-Type': 'application/json' }, body: body ? JSON.stringify(body) : undefined
    });
    const text = await res.text();
    return { status: res.status, text, data: JSON.parse(text) };
  };
  try {
    assert.equal((await call('POST', '/api/ladder/days/1', { completed: true, note: NOTE })).status, 200);
    assert.equal((await call('POST', '/api/ladder/gates', { phase: 1, passed: true, note: NOTE })).status, 200);
    const before = (await call('GET', '/api/ladder/overview')).data;
    assert.equal(before.snippets.length, 74);

    const round = (await call('POST', '/api/contests', { title: 'Round', kind: 'custom_drill', autoSelectCount: 2, durationMin: 60 })).data;
    assert.equal((await call('POST', `/api/contests/${round.id}/start`, {})).status, 200);

    const day = app.catalog && JSON.parse(readFileSync(path.resolve(import.meta.dirname, '../data/ladder-2600.json'), 'utf8')).days[0];
    const reads = ['/api/bootstrap', '/api/accounts', '/api/ladder/overview', '/api/ladder/days?day=1', '/api/ladder/days?q=day',
      '/api/today', '/api/today?regenerate=1', '/api/modules', '/api/progress', '/api/reviews', '/api/contests', `/api/contests/${round.id}`];
    for (const url of reads) {
      const r = await call('GET', url);
      assert.ok(!r.text.includes(NOTE), `${url} returned the private note`);
      assert.ok(!r.text.includes(before.snippets[0].name), `${url} returned a snippet`);
      assert.ok(!r.text.includes(JSON.stringify(day.learn)), `${url} returned the Ladder day`);
    }
    const overview = (await call('GET', '/api/ladder/overview')).data;
    assert.deepEqual(overview, { fairModeLocked: true, contestActive: true });
    assert.equal((await call('GET', '/api/today')).data.fairModeLocked, true);
    assert.equal((await call('GET', '/api/accounts')).data.dayTracker.calendarDay, 1);

    for (const [url, body] of [['/api/ladder/days/1', { completed: true }], ['/api/ladder/snippets', { snippetKey: before.snippets[0].key }],
      ['/api/ladder/gates', { phase: 1 }], ['/api/today/item', { itemId: 'x', action: 'defer' }]]) {
      const r = await call('POST', url, body);
      assert.equal(r.status, 403, url);
      assert.ok(!r.text.includes(NOTE), url);
    }

    assert.equal((await call('POST', `/api/contests/${round.id}/freeze`, {})).status, 200);
    const after = (await call('GET', '/api/ladder/overview')).data;
    assert.equal(after.snippets.length, 74);
    assert.equal((await call('GET', '/api/ladder/days?day=1')).data.days[0].userNote, NOTE);
    assert.equal((await call('GET', '/api/today')).data.dayTracker.todayDay.userNote, NOTE);
  } finally {
    await new Promise((resolve) => app.server.close(resolve));
    app.storage.close();
    app.learn.close();
    app.bookManager.close();
    app.catalog.close?.();
    rmSync(dir, { recursive: true, force: true, maxRetries: 5 });
  }
});

test('Service, backups, package and executable carry one version', () => {
  const root = path.resolve(import.meta.dirname, '..');
  const { version } = JSON.parse(readFileSync(path.join(root, 'package.json'), 'utf8'));
  assert.equal(version, '2.2.1');
  for (const f of ['src/server.js', 'src/core/storage.js', 'scripts/build-exe.js']) {
    assert.doesNotMatch(readFileSync(path.join(root, f), 'utf8'), /['"]2\.\d\.\d/, `${f} has its own version number`);
  }
});

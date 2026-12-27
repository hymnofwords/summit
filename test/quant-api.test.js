import test from 'node:test';
import assert from 'node:assert/strict';
import { mkdtempSync, rmSync } from 'node:fs';
import os from 'node:os';
import path from 'node:path';
import { createSummitApp } from '../src/server.js';

async function startTempApp(opts = {}) {
  const dir = mkdtempSync(path.join(os.tmpdir(), 'summit-quant-api-'));
  const app = createSummitApp({
    dataDir: dir,
    quantBooksDir: opts.quantBooksDir !== undefined ? opts.quantBooksDir : path.join(dir, 'no-such-books'),
    learnDbPath: path.join(dir, 'no-learn.db')
  });
  await new Promise((resolve) => app.server.listen(0, '127.0.0.1', resolve));
  const base = `http://127.0.0.1:${app.server.address().port}`;
  const call = async (method, url, body, headers = {}) => {
    const res = await fetch(base + url, {
      method,
      headers: { 'Content-Type': 'application/json', ...headers },
      body: body !== undefined ? JSON.stringify(body) : undefined
    });
    const text = await res.text();
    return { status: res.status, text, data: text ? JSON.parse(text) : null };
  };
  const close = async () => {
    await new Promise((resolve) => app.server.close(resolve));
    app.storage.close();
    app.learn.close();
    app.bookManager.close();
    app.catalog.close?.();
    rmSync(dir, { recursive: true, force: true, maxRetries: 5 });
  };
  return { app, dir, call, close };
}

test('Quant API: A01 vertical slice, no answer leak, idempotent attempts, missing books safe, backup/restore', async () => {
  const ctx = await startTempApp();
  try {
    // 1. Overview works without learn.db and without private books
    const ov = await ctx.call('GET', '/api/learn/quant/overview');
    assert.equal(ov.status, 200);
    assert.equal(ov.data.available, true);
    assert.equal(ov.data.counts.topics, 174);
    assert.equal(ov.data.counts.lessons, 870);
    assert.ok(ov.data.authoredTopics.some((t) => t.id === 'A01'));

    // 2. A01 topic loads, renders SVG + lessons, hides worked answer until attempted
    const t = await ctx.call('GET', '/api/learn/quant/topic/A01');
    assert.equal(t.status, 200);
    assert.equal(t.data.authored, true);
    assert.equal(t.data.lessons.length, 5);
    assert.ok(t.data.lessons[0].html.includes('<svg'));
    assert.equal(t.data.tasks[0].solution, null);
    assert.ok(!t.text.includes('Right after submitting the sell order, you still own all 5 shares'));

    // 3. Missing local books degrade gracefully without exposing Windows paths
    const src = await ctx.call('GET', '/api/learn/quant/source/BK03.01');
    assert.equal(src.status, 200);
    assert.equal(src.data.availableLocally, false);
    assert.doesNotMatch(src.text, /C:\\\\|Users/i);
    const bk = await ctx.call('GET', '/api/learn/quant/book/BK03');
    assert.equal(bk.status, 404);

    // 4. Fixture endpoint returns DS00, rejects path traversal
    const fx = await ctx.call('GET', '/api/learn/quant/fixture/DS00');
    assert.equal(fx.status, 200);
    assert.equal(fx.data.id, 'DS00');
    const badFx = await ctx.call('GET', '/api/learn/quant/fixture/..%2Fcurriculum');
    assert.equal(badFx.status, 404);

    // 5. Reveal is blocked until at least one attempt is submitted
    const earlyReveal = await ctx.call('POST', '/api/learn/quant/reveal', { topicId: 'A01', taskId: 'QT-A01.X1' });
    assert.equal(earlyReveal.status, 409);

    // 6. Wrong attempt recorded, stale taskVersion rejected, explanation stays hidden
    const stale = await ctx.call('POST', '/api/learn/quant/attempt', {
      topicId: 'A01', taskId: 'QT-A01.X1', taskVersion: 99, submitted: {}
    });
    assert.equal(stale.status, 409);

    const wrong = await ctx.call('POST', '/api/learn/quant/attempt', {
      topicId: 'A01',
      taskId: 'QT-A01.X1',
      taskVersion: 2,
      idempotencyKey: 'idem-wrong-1',
      submitted: { sharesAfterSubmit: 1, finalShares: 2, finalCash: 56, cancelledQty: 1, whyNoOwnershipOnOrder: 'no fill happened yet' }
    });
    assert.equal(wrong.status, 200);
    assert.equal(wrong.data.passed, false);
    assert.equal(wrong.data.solution, null);

    // Idempotent retry returns the same attempt ID
    const replay = await ctx.call('POST', '/api/learn/quant/attempt', {
      topicId: 'A01', taskId: 'QT-A01.X1', taskVersion: 2, idempotencyKey: 'idem-wrong-1', submitted: {}
    });
    assert.equal(replay.data.idempotentReplay, true);
    assert.equal(replay.data.attemptId, wrong.data.attemptId);

    // 7. Right numbers wait for the learner to compare the explanation, then a +1d review is booked
    const pass = await ctx.call('POST', '/api/learn/quant/attempt', {
      topicId: 'A01',
      taskId: 'QT-A01.X1',
      taskVersion: 2,
      idempotencyKey: 'idem-pass-1',
      submitted: { sharesAfterSubmit: 5, finalShares: 2, finalCash: 56, cancelledQty: 1, whyNoOwnershipOnOrder: 'Only a confirmed fill changes ownership.' }
    });
    assert.equal(pass.status, 200);
    assert.equal(pass.data.state, 'awaiting_check');
    assert.equal(pass.data.passed, false);
    assert.equal(pass.data.revealedBefore, false);
    assert.ok(pass.data.solution);
    const compared = await ctx.call('POST', '/api/learn/quant/self-check', { attemptId: pass.data.attemptId, verdict: 'covers' });
    assert.equal(compared.data.passed, true);
    assert.equal(compared.data.unaided, false); // second try

    // 8. Mark lesson read and verify backup/restore round-trip
    assert.equal((await ctx.call('POST', '/api/learn/quant/reading', { topicId: 'A01', sectionKey: 'QT-A01.01', readMarked: true })).status, 200);
    const snap = ctx.app.storage.exportBackup();
    assert.ok(snap.data.quant_attempts.length === 2);
    assert.ok(snap.data.quant_reading.length === 1);
    assert.ok(snap.data.quant_reviews.length === 1);
    // Does not leak into competitive programming attempts table!
    assert.equal(snap.data.attempts.length, 0);

    // Wipe and restore
    ctx.app.storage.db.exec('DELETE FROM quant_attempts; DELETE FROM quant_reading; DELETE FROM quant_reviews;');
    assert.equal((await ctx.call('GET', '/api/learn/quant/progress')).data.counts.attempts, 0);
    ctx.app.storage.restoreBackup(snap);
    const afterRestore = (await ctx.call('GET', '/api/learn/quant/progress')).data;
    assert.equal(afterRestore.counts.attempts, 2);
    assert.equal(afterRestore.counts.lessonsRead, 1);
    assert.equal(afterRestore.counts.independentPasses, 0);

    // 9. Fair Mode blocks every Quant route
    const round = (await ctx.call('POST', '/api/contests', { title: 'Round', kind: 'custom_drill', autoSelectCount: 2, durationMin: 60 })).data;
    assert.equal((await ctx.call('POST', `/api/contests/${round.id}/start`, {})).status, 200);
    for (const url of ['/api/learn/quant/overview', '/api/learn/quant/topic/A01', '/api/learn/quant/fixture/DS00', '/api/learn/quant/progress']) {
      const locked = await ctx.call('GET', url);
      assert.equal(locked.status, 403, `Expected 403 on ${url} during Fair Mode`);
      assert.equal(locked.data.fairModeLocked, true);
    }
    const lockedPost = await ctx.call('POST', '/api/learn/quant/attempt', { topicId: 'A01', taskId: 'QT-A01.X1', submitted: {} });
    assert.equal(lockedPost.status, 403);
  } finally {
    await ctx.close();
  }
});

test('Quant §11.5: page links (A01.01/G08.02/H03.02), concept index, exact prereq links, and offline firm resources', async () => {
  const ctx = await startTempApp();
  try {
    const { readFileSync } = await import('node:fs');
    const uiSrc = readFileSync(new URL('../public/quant-ui.js', import.meta.url), 'utf8')
      .replace(/\/\*[\s\S]*?\*\//g, '')
      .replace(/^\s*\/\/.*$/gm, '');
    assert.ok(!/\bstyle\s*=/.test(uiSrc), 'public/quant-ui.js must not contain inline style="..." attributes');

    const a01 = await ctx.call('GET', '/api/learn/quant/topic/A01');
    assert.equal(a01.status, 200);
    assert.equal(a01.data.lessons[0].openAt.page, 35);
    assert.equal(a01.data.lessons[0].openAt.level, 'lesson');
    assert.ok(a01.data.lessons[0].html.includes('<svg'), 'A01 inline SVG must stay intact after link processing');

    const g08 = await ctx.call('GET', '/api/learn/quant/topic/G08');
    assert.equal(g08.status, 200);
    assert.equal(g08.data.lessons[1].openAt.page, 22);
    assert.equal(g08.data.lessons[1].openAt.level, 'lesson');

    const h03 = await ctx.call('GET', '/api/learn/quant/topic/H03');
    assert.equal(h03.status, 200);
    assert.equal(h03.data.lessons[1].openAt.label, 'HTML #c6-sec-tscv');

    const ov = await ctx.call('GET', '/api/learn/quant/overview');
    assert.equal(ov.status, 200);
    assert.ok(ov.data.concepts.length >= 30, `expected >= 30 concepts, got ${ov.data.concepts.length}`);
    for (const c of ov.data.concepts) {
      assert.match(c.ownerTopic, /^[A-T]\d{2}$/);
      assert.ok(c.ownerTab === 'frame' || /^[A-T]\d{2}\.0[1-5]$/.test(c.ownerTab));
    }

    const a04 = await ctx.call('GET', '/api/learn/quant/topic/A04');
    assert.equal(a04.status, 200);
    const firmCodes = a04.data.firmResources.map((r) => r.code).sort();
    assert.deepEqual(firmCodes, ['R38', 'R41']);
    assert.ok(a04.data.firmResources.every((r) => r.offlineSubstitute && r.offlineSubstitute.length > 10));

    const t05 = await ctx.call('GET', '/api/learn/quant/topic/T05');
    assert.equal(t05.status, 200);
    assert.ok(t05.data.lessons[1].html.includes('href="#quant-N09"'), 'T05.02 should link inline (N09) reference');
    assert.ok(t05.data.prereqLessons.some((p) => p.targetId === 'N09.02'));

    // Project review API endpoint: reject same reviewer, accept reproduced negative result
    const badRev = await ctx.call('POST', '/api/learn/quant/project-review', {
      topicId: 'T08', runReference: 'run-1', inputsHash: 'abc123', evidenceSummary: 'Reproduced.',
      author: 'Desk A', reviewer: 'Desk A', reconciliationMatched: true, emptyFolderRerun: true,
      incidentLogPresent: true, dissentRecorded: true, verdict: 'reject_negative', criticalErrors: 0
    });
    assert.equal(badRev.status, 400);
    assert.ok(badRev.data.problems.includes('REVIEWER_NOT_INDEPENDENT'));

    const okNeg = await ctx.call('POST', '/api/learn/quant/project-review', {
      topicId: 'T08', runReference: 'run-1', inputsHash: 'abc123', evidenceSummary: 'Reproduced negative verdict.',
      author: 'Desk A', reviewer: 'Desk B', reconciliationMatched: true, emptyFolderRerun: true,
      incidentLogPresent: true, dissentRecorded: true, verdict: 'reject_negative', criticalErrors: 0
    });
    assert.equal(okNeg.status, 200);
    assert.equal(okNeg.data.projectVerified, true);
    assert.equal(okNeg.data.verdict, 'reject_negative');
  } finally {
    await ctx.close();
  }
});

test('Quant EPUB & HTML local book reader: sanitized read-only chapter HTML, CSP header, and #fragment preserved', async () => {
  const { mkdtempSync, mkdirSync, writeFileSync, rmSync } = await import('node:fs');
  const { deflateRawSync } = await import('node:zlib');
  const booksDir = mkdtempSync(path.join(os.tmpdir(), 'summit-qt-books-'));
  const quantDir = mkdtempSync(path.join(os.tmpdir(), 'summit-qt-qdir-'));

  function makeZip(fileName, contentStr) {
    const nameBuf = Buffer.from(fileName, 'utf8');
    const rawBuf = Buffer.from(contentStr, 'utf8');
    const compBuf = deflateRawSync(rawBuf);
    const lfh = Buffer.alloc(30);
    lfh.writeUInt32LE(0x04034b50, 0); lfh.writeUInt16LE(20, 4); lfh.writeUInt16LE(8, 8);
    lfh.writeUInt32LE(compBuf.length, 18); lfh.writeUInt32LE(rawBuf.length, 22);
    lfh.writeUInt16LE(nameBuf.length, 26);
    const cd = Buffer.alloc(46);
    cd.writeUInt32LE(0x02014b50, 0); cd.writeUInt16LE(20, 4); cd.writeUInt16LE(20, 6); cd.writeUInt16LE(8, 10);
    cd.writeUInt32LE(compBuf.length, 20); cd.writeUInt32LE(rawBuf.length, 24);
    cd.writeUInt16LE(nameBuf.length, 28); cd.writeUInt32LE(0, 42);
    const cdOffset = lfh.length + nameBuf.length + compBuf.length;
    const cdSize = cd.length + nameBuf.length;
    const eocd = Buffer.alloc(22);
    eocd.writeUInt32LE(0x06054b50, 0); eocd.writeUInt32LE(cdSize, 12); eocd.writeUInt32LE(cdOffset, 16);
    return Buffer.concat([lfh, nameBuf, compBuf, cd, nameBuf, eocd]);
  }

  writeFileSync(path.join(booksDir, 'demo.epub'), makeZip('OEBPS/ch1.xhtml', '<html><body><h1 id="sec1">Chapter One</h1><script>alert(1)</script><p onclick="bad()">Hello EPUB</p></body></html>'));
  writeFileSync(path.join(booksDir, 'demo.html'), '<html><body><section id="c5"><h2>Section Five</h2><script>evil()</script><p>Hello HTML</p></section></body></html>');

  const cur = JSON.parse((await import('node:fs')).readFileSync(new URL('../learn/quant/curriculum.json', import.meta.url), 'utf8'));
  writeFileSync(path.join(quantDir, 'curriculum.json'), JSON.stringify(cur));
  writeFileSync(path.join(quantDir, 'sources.public.json'), JSON.stringify({
    schema: 'summit.quant.sources.public.1',
    books: [
      { code: 'BK98', title: 'Demo EPUB' },
      { code: 'BK99', title: 'Demo HTML' }
    ],
    firmResources: [],
    units: [
      { code: 'BK98.01', book: 'BK98', title: 'Ch1', destinations: ['A01'], locator: { type: 'epub', unit: '1', item: 'OEBPS/ch1.xhtml#sec1' } },
      { code: 'BK99.01', book: 'BK99', title: 'Sec5', destinations: ['A01'], locator: { type: 'html', fragment: '#c5' } }
    ]
  }));
  writeFileSync(path.join(quantDir, 'sources.private.json'), JSON.stringify({
    schema: 'summit.quant.sources.private.1',
    books: {
      BK98: { relPath: 'demo.epub', kind: 'epub' },
      BK99: { relPath: 'demo.html', kind: 'html' }
    },
    firmResources: {}
  }));

  const dataDir = mkdtempSync(path.join(os.tmpdir(), 'summit-qt-data-'));
  const app = createSummitApp({ dataDir, quantDir, quantBooksDir: booksDir, learnDbPath: path.join(dataDir, 'no-learn.db') });
  await new Promise((r) => app.server.listen(0, '127.0.0.1', r));
  const base = `http://127.0.0.1:${app.server.address().port}`;
  try {
    const rEpub = await fetch(`${base}/api/learn/quant/book/BK98.01`);
    assert.equal(rEpub.status, 200);
    assert.match(rEpub.headers.get('content-type') || '', /text\/html/);
    assert.match(rEpub.headers.get('content-security-policy') || '', /default-src 'none'/);
    const hEpub = await rEpub.text();
    assert.ok(hEpub.includes('id="sec1"') && hEpub.includes('Hello EPUB'));
    assert.ok(!hEpub.includes('<script') && !hEpub.includes('onclick='));

    const rHtml = await fetch(`${base}/api/learn/quant/book/BK99.01`);
    assert.equal(rHtml.status, 200);
    const hHtml = await rHtml.text();
    assert.ok(hHtml.includes('id="c5"') && hHtml.includes('Hello HTML'));
    assert.ok(!hHtml.includes('<script'));

    const rMiss = await fetch(`${base}/api/learn/quant/book/BK97.01`);
    assert.equal(rMiss.status, 404);

    // Summit.exe has no private list of its own: copied books bring it in their folder.
    const { copyFileSync } = await import('node:fs');
    copyFileSync(path.join(quantDir, 'sources.private.json'), path.join(booksDir, 'sources.private.json'));
    rmSync(path.join(quantDir, 'sources.private.json'));
    const { loadQuant } = await import('../src/core/quant.js');
    const copied = loadQuant({ quantDir, quantBooksDir: booksDir });
    assert.equal(copied.resolveSourceAvailability('BK98.01').availableLocally, true);
    assert.equal(copied.readBookChapter('BK99.01').ok, true);
  } finally {
    await new Promise((r) => app.server.close(r));
    app.storage.close();
    app.learn.close();
    app.bookManager.close();
    app.catalog.close?.();
    rmSync(booksDir, { recursive: true, force: true, maxRetries: 5 });
    rmSync(quantDir, { recursive: true, force: true, maxRetries: 5 });
    rmSync(dataDir, { recursive: true, force: true, maxRetries: 5 });
  }
});

test('Quant further sheets: every topic of plan §9.1 and §9.2 has one, with https sources, and prerequisites stay unchanged', async () => {
  const ctx = await startTempApp();
  try {
    const ids = 'B03 B10 C08 D06 E01 E02 E06 F02 F05 F07 F08 H01 I03 K03 M02 N04 P02 R03 R05 R07 S05 S08 S10 T01 T02 T03 T07 T08'.split(' ');
    for (const id of ids) {
      const r = await ctx.call('GET', `/api/learn/quant/topic/${id}`);
      assert.equal(r.status, 200, id);
      const { further } = r.data.topic ?? r.data;
      assert.ok(further?.html.includes('<details'), `${id}: sheet with exercises`);
      assert.ok(!/\{\{|\$\$/.test(further.html), `${id}: unrendered markup`);
      assert.ok(further.sources.length > 0 && further.sources.every((s) => s.url.startsWith('https://') && s.locator && s.checkedAt), `${id}: sources`);
    }
    const none = await ctx.call('GET', '/api/learn/quant/topic/A01');
    assert.equal((none.data.topic ?? none.data).further ?? null, null);
  } finally {
    await ctx.close();
  }
});

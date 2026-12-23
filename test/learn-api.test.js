import test from 'node:test';
import assert from 'node:assert/strict';
import { mkdtempSync, readFileSync, rmSync, writeFileSync, mkdirSync } from 'node:fs';
import os from 'node:os';
import path from 'node:path';
import { deflateRawSync } from 'node:zlib';
import { DatabaseSync } from 'node:sqlite';
import { createSummitApp } from '../src/server.js';
import { buildLearn } from '../scripts/build-learn.js';
import { generateLearnMiniFixture } from './helpers/generate-learn-mini.js';

const MINI_DIR = generateLearnMiniFixture();

function makeTempDir(prefix = 'summit-learn-api-') {
  return mkdtempSync(path.join(os.tmpdir(), prefix));
}
function safeCleanup(dir) {
  try { rmSync(dir, { recursive: true, force: true, maxRetries: 10, retryDelay: 50 }); } catch {}
}

/**
 * Minimal zero-dependency ZIP writer for creating a valid synthetic EPUB fixture in tests.
 */
function buildZipBuffer(files) {
  const localChunks = [];
  const cdChunks = [];
  let offset = 0;

  const crc32Table = new Uint32Array(256);
  for (let i = 0; i < 256; i++) {
    let c = i;
    for (let k = 0; k < 8; k++) c = (c & 1) ? (0xedb88320 ^ (c >>> 1)) : (c >>> 1);
    crc32Table[i] = c >>> 0;
  }
  const crc32 = (buf) => {
    let c = 0xffffffff;
    for (let i = 0; i < buf.length; i++) c = crc32Table[(c ^ buf[i]) & 0xff] ^ (c >>> 8);
    return (c ^ 0xffffffff) >>> 0;
  };

  for (const f of files) {
    const nameBuf = Buffer.from(f.name, 'utf8');
    const rawBuf = Buffer.isBuffer(f.data) ? f.data : Buffer.from(f.data, 'utf8');
    const compBuf = f.store ? rawBuf : deflateRawSync(rawBuf);
    const method = f.store ? 0 : 8;
    const crc = crc32(rawBuf);

    const lh = Buffer.alloc(30);
    lh.writeUInt32LE(0x04034b50, 0);
    lh.writeUInt16LE(20, 4);
    lh.writeUInt16LE(0, 6);
    lh.writeUInt16LE(method, 8);
    lh.writeUInt32LE(crc, 14);
    lh.writeUInt32LE(compBuf.length, 18);
    lh.writeUInt32LE(rawBuf.length, 22);
    lh.writeUInt16LE(nameBuf.length, 26);
    lh.writeUInt16LE(0, 28);
    localChunks.push(lh, nameBuf, compBuf);

    const cd = Buffer.alloc(46);
    cd.writeUInt32LE(0x02014b50, 0);
    cd.writeUInt16LE(20, 4);
    cd.writeUInt16LE(20, 6);
    cd.writeUInt16LE(0, 8);
    cd.writeUInt16LE(method, 10);
    cd.writeUInt32LE(crc, 16);
    cd.writeUInt32LE(compBuf.length, 20);
    cd.writeUInt32LE(rawBuf.length, 24);
    cd.writeUInt16LE(nameBuf.length, 28);
    cd.writeUInt16LE(offset, 42);
    cdChunks.push(cd, nameBuf);

    offset += lh.length + nameBuf.length + compBuf.length;
  }

  const cdBuf = Buffer.concat(cdChunks);
  const eocd = Buffer.alloc(22);
  eocd.writeUInt32LE(0x06054b50, 0);
  eocd.writeUInt16LE(files.length, 8);
  eocd.writeUInt16LE(files.length, 10);
  eocd.writeUInt32LE(cdBuf.length, 12);
  eocd.writeUInt32LE(offset, 16);

  return Buffer.concat([...localChunks, cdBuf, eocd]);
}

function createFixtureBooksDir(rootTmp) {
  const booksDir = path.join(rootTmp, 'Books');
  mkdirSync(booksDir, { recursive: true });

  // Small generated PDF fixture for CPH
  const pdfContent = `%PDF-1.4\n1 0 obj << /Type /Catalog /Pages 2 0 R >> endobj\n2 0 obj << /Type /Pages /Count 2 /Kids [3 0 R 4 0 R] >> endobj\n${'A'.repeat(250)}\n%%EOF\n`;
  writeFileSync(path.join(booksDir, "3 CP - Competitive Programmer's Handbook (Laaksonen).pdf"), pdfContent, 'latin1');

  // Small generated EPUB fixture for TOUR with <script>, onclick, external link, and PNG image
  const pngBytes = Buffer.from('89504e470d0a1a0a0000000d49484452000000010000000108060000001f15c4890000000a49444154789c63000100000500010d0a2db40000000049454e44ae426082', 'hex');
  const epubBuf = buildZipBuffer([
    { name: 'mimetype', data: 'application/epub+zip', store: true },
    {
      name: 'META-INF/container.xml',
      data: `<?xml version="1.0"?><container version="1.0" xmlns="urn:oasis:names:tc:opendocument:xmlns:container"><rootfiles><rootfile full-path="OEBPS/content.opf" media-type="application/oebps-package+xml"/></rootfiles></container>`
    },
    {
      name: 'OEBPS/content.opf',
      data: `<?xml version="1.0"?><package xmlns="http://www.idpf.org/2007/opf" version="3.0"><manifest><item id="nav" href="nav.xhtml" media-type="application/xhtml+xml" properties="nav"/><item id="c1" href="xhtml/ch01.xhtml" media-type="application/xhtml+xml"/><item id="img1" href="images/fig.png" media-type="image/png"/></manifest><spine><itemref idref="c1"/></spine></package>`
    },
    {
      name: 'OEBPS/nav.xhtml',
      data: `<html><body><nav epub:type="toc"><ol><li><a href="xhtml/ch01.xhtml">1 The Basics</a></li></ol></nav></body></html>`
    },
    {
      name: 'OEBPS/xhtml/ch01.xhtml',
      data: `<html><head><title>1 The Basics</title><style>body{color:red}</style></head><body><h1 onclick="evil()">Basics</h1><script>alert("xss")</script><p>Hello <a href="https://example.org/ref">External</a></p><img src="../images/fig.png" alt="Figure"/></body></html>`
    },
    { name: 'OEBPS/images/fig.png', data: pngBytes }
  ]);
  const registry = JSON.parse(readFileSync(path.join(MINI_DIR, 'books.json'), 'utf8'));
  writeFileSync(
    path.join(booksDir, registry.books.find((b) => b.code === 'TOUR').file),
    epubBuf
  );

  return { booksDir, pdfContent, pngBytes };
}

test('Learn API §18: Routes, search, level/draft filters, Fair Mode lock, PDF Range, EPUB sanitisation, recorded disclosure & per-account state', async () => {
  const tmp = makeTempDir();
  const learnDbPath = path.join(tmp, 'learn.db');
  const buildReport = buildLearn({ learnDir: MINI_DIR, outPath: learnDbPath, strict: false, cacheDir: path.join(tmp, 'cache') });
  assert.equal(buildReport.ok, true, JSON.stringify(buildReport.errors));

  const { booksDir, pdfContent, pngBytes } = createFixtureBooksDir(tmp);
  const dataDir = path.join(tmp, 'user-data');
  const { server, storage, catalog, learn, bookManager } = createSummitApp({ dataDir, learnDbPath, booksDir });
  await new Promise((r) => server.listen(0, '127.0.0.1', r));
  const base = `http://127.0.0.1:${server.address().port}`;

  try {
    // 1. Overview, invalid/unknown IDs (400 / 404), drafts toggle & level filter
    const ov = await (await fetch(`${base}/api/learn/overview`)).json();
    assert.equal(ov.available, true);
    assert.equal(ov.counts.articles, 4); // draft build includes DP-01
    assert.equal(ov.booksTotalCount, 25); // G16: dynamic book count
    assert.equal(ov.booksFoundCount, 2);  // fixture dir has CPH + TOUR

    // Turn showDrafts OFF -> DP-01 hidden!
    const setRes = await (await fetch(`${base}/api/learn/settings`, {
      method: 'PATCH', headers: { 'Content-Type': 'application/json' },
      body: JSON.stringify({ showDrafts: false, maxLevelMode: '2', includeBeyond: false, collapseAboveLevel: true })
    })).json();
    assert.equal(setRes.settings.collapseAboveLevel, true); // G2
    const listNoDraft = await (await fetch(`${base}/api/learn/articles`)).json();
    assert.ok(!listNoDraft.articles.some((a) => a.id === 'DP-01'));
    // Reading level maxLevelMode='2' filters /api/learn/articles to levelMin <= 2 (excludes L4 DS-08)
    assert.ok(!listNoDraft.articles.some((a) => a.id === 'DS-08'));
    assert.ok(listNoDraft.articles.some((a) => a.id === 'CON-01') && listNoDraft.articles.some((a) => a.id === 'SRC-03'));
    const listAllLevels = await (await fetch(`${base}/api/learn/articles?maxLevel=all`)).json();
    assert.ok(listAllLevels.articles.some((a) => a.id === 'DS-08'));
    assert.equal((await fetch(`${base}/api/learn/articles/DP-01`)).status, 404);
    assert.equal((await fetch(`${base}/api/learn/articles/NOT-VALID`)).status, 400);
    assert.equal((await fetch(`${base}/api/learn/sections/BAD`)).status, 400);
    assert.equal((await fetch(`${base}/api/learn/sections/DS-99.01`)).status, 404);

    // Level filter marks L6 section aboveLevel=true when maxLevel=2; G2 & G4 flags present
    const srcArt = await (await fetch(`${base}/api/learn/articles/SRC-03?maxLevel=2`)).json();
    assert.equal(srcArt.practiceCount, 1); // count only; no problem IDs leaked!
    assert.equal(srcArt.problems, undefined);
    assert.equal(srcArt.practiceRevealed, false);
    assert.equal(srcArt.collapseAboveLevel, true);
    assert.equal(srcArt.sections.find((s) => s.id === 'SRC-03.01').aboveLevel, false);
    assert.equal(srcArt.sections.find((s) => s.id === 'SRC-03.03').aboveLevel, true);

    // Redirect follows DS-08.99 -> DS-08.01 and returns prevTitle/nextTitle (G16)
    const redirSec = await (await fetch(`${base}/api/learn/sections/DS-08.99`)).json();
    assert.equal(redirSec.section.id, 'DS-08.01');
    assert.equal(redirSec.redirectedFrom, 'DS-08.99');
    assert.equal(redirSec.prevTitle, null);
    assert.ok(redirSec.nextTitle && redirSec.nextTitle.length > 0);

    // G12: Constraints index returns MathML boundHtml & complexityHtml
    const cIdx = await (await fetch(`${base}/api/learn/index/constraints`)).json();
    assert.ok(cIdx.rows.length > 0);
    assert.match(cIdx.rows[0].boundHtml, /<math /);
    assert.match(cIdx.rows[0].complexityHtml, /<math /);

    // 2. Search: article title ranking (G9), synonyms, exact ID jump, FTS injection safety, REF-15 beyond filter
    const sArt = await (await fetch(`${base}/api/learn/search?q=${encodeURIComponent('Segment Tree')}`)).json();
    assert.equal(sArt.results[0].kind, 'article');
    assert.equal(sArt.results[0].id, 'DS-08');
    assert.ok(!sArt.results[0].snippetHtml.includes('\\log'));

    const sSyn = await (await fetch(`${base}/api/learn/search?q=bisection`)).json();
    assert.ok(sSyn.results.some((r) => r.articleId === 'SRC-03'));

    const sExact = await (await fetch(`${base}/api/learn/search?q=DS-08.01`)).json();
    assert.equal(sExact.exactJump.kind, 'section');
    assert.equal(sExact.exactJump.id, 'DS-08.01');

    const sBookJump = await (await fetch(`${base}/api/learn/search?q=CLRS:590`)).json();
    assert.equal(sBookJump.exactJump.kind, 'book');
    assert.equal(sBookJump.exactJump.bookCode, 'CLRS');
    assert.equal(sBookJump.exactJump.page, 590);

    const sInject = await fetch(`${base}/api/learn/search?q=${encodeURIComponent('"OR NOT (*:) AND [foo]')}`);
    assert.equal(sInject.status, 200);

    // REF-15 hidden by default, shown only with beyond=1
    const sNoBeyond = await (await fetch(`${base}/api/learn/search?q=simplex&beyond=0`)).json();
    assert.equal(sNoBeyond.results.length, 0);
    const sWithBeyond = await (await fetch(`${base}/api/learn/search?q=simplex&beyond=1`)).json();
    assert.ok(sWithBeyond.results.some((r) => r.id === 'REF-15.001'));

    // 3. PDF Range route (200, 206, suffix range, 416, headers on PDF route ONLY, 400 traversal, 404 unknown)
    const pdfFull = await fetch(`${base}/api/learn/book/CPH`);
    assert.equal(pdfFull.status, 200);
    assert.equal(pdfFull.headers.get('x-frame-options'), 'SAMEORIGIN');
    assert.match(pdfFull.headers.get('content-security-policy'), /frame-ancestors 'self'/);
    assert.equal(pdfFull.headers.get('accept-ranges'), 'bytes');

    // Non-book route keeps strict X-Frame-Options: DENY
    const healthRes = await fetch(`${base}/api/health`);
    assert.equal(healthRes.headers.get('x-frame-options'), 'DENY');

    const pdfRange = await fetch(`${base}/api/learn/book/CPH`, { headers: { Range: 'bytes=0-19' } });
    assert.equal(pdfRange.status, 206);
    assert.equal(await pdfRange.text(), pdfContent.slice(0, 20));

    const pdfSuffix = await fetch(`${base}/api/learn/book/CPH`, { headers: { Range: 'bytes=-10' } });
    assert.equal(pdfSuffix.status, 206);
    assert.equal(await pdfSuffix.text(), pdfContent.slice(-10));

    const pdfBadRange = await fetch(`${base}/api/learn/book/CPH`, { headers: { Range: 'bytes=99999-100000' } });
    assert.equal(pdfBadRange.status, 416);

    assert.equal((await fetch(`${base}/api/learn/book/UNKNOWN`)).status, 404);
    assert.equal((await fetch(`${base}/api/learn/book/..%2Fsecret`)).status, 400);

    // 4. EPUB reader sanitisation & strict manifest asset check
    const tocRes = await (await fetch(`${base}/api/learn/book/TOUR/toc`)).json();
    assert.equal(tocRes.chapters.length, 1);
    assert.equal(tocRes.chapters[0].href, 'OEBPS/xhtml/ch01.xhtml');

    const chapRes = await (await fetch(`${base}/api/learn/book/TOUR/chapter?href=OEBPS/xhtml/ch01.xhtml`)).json();
    assert.ok(!chapRes.html.includes('<script'));
    assert.ok(!chapRes.html.includes('onclick'));
    assert.ok(!chapRes.html.includes('<style'));
    assert.match(chapRes.html, /data-external="1"/);
    assert.match(chapRes.html, /\/api\/learn\/book\/TOUR\/asset\?href=OEBPS%2Fimages%2Ffig\.png/);

    const assetRes = await fetch(`${base}/api/learn/book/TOUR/asset?href=OEBPS/images/fig.png`);
    assert.equal(assetRes.status, 200);
    assert.equal(assetRes.headers.get('content-type'), 'image/png');
    assert.deepEqual(Buffer.from(await assetRes.arrayBuffer()), pngBytes);

    assert.equal((await fetch(`${base}/api/learn/book/TOUR/asset?href=../etc/passwd`)).status, 404);

    // 5. Raw code route
    const codeRes = await fetch(`${base}/api/learn/code?path=DS-08/segtree.teach.cpp`);
    assert.equal(codeRes.status, 200);
    assert.match(await codeRes.text(), /struct SegTree/);
    assert.equal((await fetch(`${base}/api/learn/code?path=../../package.json`)).status, 404);

    // 6. Recorded disclosure flows (§15.3 & §15.4)
    const sug = await (await fetch(`${base}/api/learn/stuck/suggest`, {
      method: 'POST', headers: { 'Content-Type': 'application/json' },
      body: JSON.stringify({ problemId: 'CSES:1620', confirm: true })
    })).json();
    assert.equal(sug.assistanceRecorded, 'hint_1');
    const expRow = storage.db.prepare('SELECT highest_assistance FROM problem_exposure WHERE problem_id = ?').get('CSES:1620');
    assert.equal(expRow.highest_assistance, 'hint_1');

    // Subsequent AC attempt on CSES:1620 MUST NOT count as independent!
    const attRes = await (await fetch(`${base}/api/attempts`, {
      method: 'POST', headers: { 'Content-Type': 'application/json' },
      body: JSON.stringify({ problemId: 'CSES:1620', verdict: 'AC', assistanceLevel: 'none', durationSec: 200 })
    })).json();
    assert.equal(attRes.attempt.is_independent, 0);

    // Practice reveal marks all listed problems as hint_1, sets practiceRevealed, and writes only 1 learn_events row (G4)
    const rev1 = await (await fetch(`${base}/api/learn/practice/reveal`, {
      method: 'POST', headers: { 'Content-Type': 'application/json' },
      body: JSON.stringify({ articleId: 'DS-08', confirm: true })
    })).json();
    assert.equal(rev1.exposureRecorded, 2);
    assert.equal(rev1.alreadyRevealed, false);
    assert.equal(storage.db.prepare('SELECT highest_assistance FROM problem_exposure WHERE problem_id = ?').get('CSES:1648').highest_assistance, 'hint_1');
    const dsAfterRev = await (await fetch(`${base}/api/learn/articles/DS-08`)).json();
    assert.equal(dsAfterRev.practiceRevealed, true);
    const rev2 = await (await fetch(`${base}/api/learn/practice/reveal`, {
      method: 'POST', headers: { 'Content-Type': 'application/json' },
      body: JSON.stringify({ articleId: 'DS-08', confirm: true })
    })).json();
    assert.equal(rev2.exposureRecorded, 2);
    assert.equal(rev2.alreadyRevealed, true);
    const evCount = storage.db.prepare(`SELECT COUNT(*) AS c FROM learn_events WHERE kind = 'practice_reveal' AND target_id = 'DS-08'`).get().c;
    assert.equal(evCount, 1);

    // 7. User state round trip, per-account isolation, and v4 backup/restore (+ v3 backward compatibility)
    await fetch(`${base}/api/learn/state/reading`, {
      method: 'POST', headers: { 'Content-Type': 'application/json' },
      body: JSON.stringify({ sectionId: 'DS-08.01', scrollPct: 45, read: true })
    });
    await fetch(`${base}/api/learn/state/bookmark`, {
      method: 'POST', headers: { 'Content-Type': 'application/json' },
      body: JSON.stringify({ sectionId: 'DS-08.01', label: 'Important' })
    });
    await fetch(`${base}/api/learn/state/note`, {
      method: 'POST', headers: { 'Content-Type': 'application/json' },
      body: JSON.stringify({ sectionId: 'DS-08.01', body: 'Remember 4*n allocation' })
    });
    await fetch(`${base}/api/learn/state/quiz`, {
      method: 'POST', headers: { 'Content-Type': 'application/json' },
      body: JSON.stringify({ sectionId: 'DS-08.01', questionKey: 'q_stable01', result: 'got-it' })
    });
    await fetch(`${base}/api/learn/state/checklist`, {
      method: 'POST', headers: { 'Content-Type': 'application/json' },
      body: JSON.stringify({ level: 4, targetId: 'DS-08.01', ticked: true })
    });

    const st1 = await (await fetch(`${base}/api/learn/state?sectionId=DS-08.01`)).json();
    assert.equal(st1.read, true);
    assert.equal(st1.scrollPct, 45);
    assert.equal(st1.bookmarked, true);
    assert.equal(st1.note, 'Remember 4*n allocation');
    assert.equal(st1.quiz[0].questionKey, 'q_stable01');
    assert.equal(st1.quiz[0].result, 'got-it');

    // G7: GET /api/learn/notes returns hydrated notes list
    const notesList = await (await fetch(`${base}/api/learn/notes`)).json();
    assert.equal(notesList.notes.length, 1);
    assert.equal(notesList.notes[0].sectionId, 'DS-08.01');
    assert.equal(notesList.notes[0].body, 'Remember 4*n allocation');

    // Export v4 backup, switch to new account (isolated!), switch back, restore v4 backup & older v3 backup
    const v4Backup = storage.exportBackup();
    assert.equal(v4Backup.dbSchemaVersion, 4);
    assert.equal(v4Backup.counts.learn_notes, 1);

    await fetch(`${base}/api/accounts`, {
      method: 'POST', headers: { 'Content-Type': 'application/json' },
      body: JSON.stringify({ username: 'SecondUser' })
    });
    const stSecond = await (await fetch(`${base}/api/learn/state?sectionId=DS-08.01`)).json();
    assert.equal(stSecond.read, false);
    assert.equal(stSecond.note, '');

    await fetch(`${base}/api/accounts/acc_default/switch`, { method: 'POST', body: '{}' });

    // Restore older v3 backup (without learn_* tables) -> succeeds and clears learn_* cleanly
    const v3Backup = structuredClone(v4Backup);
    v3Backup.dbSchemaVersion = 3;
    for (const t of ['learn_reading', 'learn_bookmarks', 'learn_notes', 'learn_quiz', 'learn_checklist', 'learn_settings', 'learn_events']) {
      delete v3Backup.data[t];
      delete v3Backup.counts[t];
    }
    storage.restoreBackup(v3Backup);
    assert.equal(storage.getLearnSectionState('DS-08.01').read, false);

    // Restore v4 backup -> brings Learn state back intact!
    storage.restoreBackup(v4Backup);
    assert.equal(storage.getLearnSectionState('DS-08.01').note, 'Remember 4*n allocation');

    // 8. Fair Mode locks EVERY Learn route (overview -> fairModeLocked, all others -> 403)
    const contest = await (await fetch(`${base}/api/contests`, {
      method: 'POST', headers: { 'Content-Type': 'application/json' },
      body: JSON.stringify({ title: 'Fair Lock Test', kind: 'custom_drill', autoSelectCount: 2, durationMin: 60 })
    })).json();
    await fetch(`${base}/api/contests/${contest.id}/start`, { method: 'POST', body: '{}' });

    const fmOv = await (await fetch(`${base}/api/learn/overview`)).json();
    assert.equal(fmOv.fairModeLocked, true);

    const lockedGets = [
      '/api/learn/articles',
      '/api/learn/articles/DS-08',
      '/api/learn/sections/DS-08.01',
      '/api/learn/search?q=tree',
      '/api/learn/index/constraints',
      '/api/learn/shelves/REF-01',
      '/api/learn/cards/REF-01.001',
      '/api/learn/ladder-links?fromDay=1&toDay=7',
      '/api/learn/module-links?module=B08',
      '/api/learn/books',
      '/api/learn/book/CPH',
      '/api/learn/book/TOUR/toc',
      '/api/learn/book/TOUR/chapter?href=OEBPS/xhtml/ch01.xhtml',
      '/api/learn/book/TOUR/asset?href=OEBPS/images/fig.png',
      '/api/learn/code?path=DS-08/segtree.teach.cpp',
      '/api/learn/state?sectionId=DS-08.01',
      '/api/learn/bookmarks',
      '/api/learn/notes'
    ];
    for (const ep of lockedGets) {
      const r = await fetch(`${base}${ep}`);
      assert.equal(r.status, 403, `Expected 403 during Fair Mode for GET ${ep}`);
    }
    for (const [ep, payload] of [
      ['/api/learn/state/reading', { sectionId: 'DS-08.01', read: true }],
      ['/api/learn/state/bookmark', { sectionId: 'DS-08.01' }],
      ['/api/learn/state/note', { sectionId: 'DS-08.01', body: 'x' }],
      ['/api/learn/state/quiz', { sectionId: 'DS-08.01', questionNo: 1, result: 'got-it' }],
      ['/api/learn/state/checklist', { level: 4, targetId: 'DS-08.01', ticked: true }],
      ['/api/learn/stuck/suggest', { problemId: 'CSES:1068', confirm: true }],
      ['/api/learn/practice/reveal', { articleId: 'DS-08', confirm: true }]
    ]) {
      const r = await fetch(`${base}${ep}`, {
        method: 'POST', headers: { 'Content-Type': 'application/json' },
        body: JSON.stringify(payload)
      });
      assert.equal(r.status, 403, `Expected 403 during Fair Mode for POST ${ep}`);
    }

    // Freeze contest -> restores access!
    await fetch(`${base}/api/contests/${contest.id}/freeze`, { method: 'POST', body: '{}' });
    const afterFreeze = await (await fetch(`${base}/api/learn/overview`)).json();
    assert.equal(afterFreeze.available, true);
    assert.equal(afterFreeze.fairModeLocked, undefined);
  } finally {
    await new Promise((r) => server.close(r));
    learn.close();
    bookManager.close();
    storage.close();
    catalog.close();
    safeCleanup(tmp);
  }
});

test('Learn API §18 & N-L7: Missing books folder, missing learn.db, and newer learn.db schema degrade gracefully', async () => {
  const tmp = makeTempDir('summit-learn-degrade-');
  try {
    // 1. Missing learn.db + missing books dir -> clean available:false, no crash
    const app1 = createSummitApp({
      dataDir: path.join(tmp, 'd1'),
      learnDbPath: path.join(tmp, 'does-not-exist.db'),
      booksDir: path.join(tmp, 'missing-books')
    });
    await new Promise((r) => app1.server.listen(0, '127.0.0.1', r));
    const b1 = `http://127.0.0.1:${app1.server.address().port}`;
    const ov1 = await (await fetch(`${b1}/api/learn/overview`)).json();
    assert.equal(ov1.available, false);
    const bk1 = await (await fetch(`${b1}/api/learn/books`)).json();
    assert.equal(bk1.foundCount, 0);
    assert.equal(bk1.totalCount, 25); // G8: falls back to learn/books.json even when learn.db is absent

    // G13: public/learn-ui.js must contain zero inline style="..." attributes and zero compass emoji
    const learnUiSrc = readFileSync(path.resolve(process.cwd(), 'public/learn-ui.js'), 'utf8');
    const codeOnly = learnUiSrc.replace(/\/\*[\s\S]*?\*\//g, '');
    assert.equal(/\bstyle\s*=/.test(codeOnly), false, 'public/learn-ui.js must have zero inline style="..." attributes (G13)');
    assert.equal(codeOnly.includes('🧭'), false, 'public/learn-ui.js must not contain emoji (G13)');
    await new Promise((r) => app1.server.close(r));
    app1.learn.close(); app1.bookManager.close(); app1.storage.close(); app1.catalog.close();

    // 2. Newer schema_version in learn.db -> disables Learn cleanly with message
    const newerDbPath = path.join(tmp, 'newer.db');
    const db = new DatabaseSync(newerDbPath);
    db.exec('CREATE TABLE meta (key TEXT PRIMARY KEY, value TEXT NOT NULL);');
    db.prepare('INSERT INTO meta (key, value) VALUES (?, ?)').run('schema_version', '99');
    db.close();

    const app2 = createSummitApp({
      dataDir: path.join(tmp, 'd2'),
      learnDbPath: newerDbPath,
      booksDir: path.join(tmp, 'missing-books')
    });
    await new Promise((r) => app2.server.listen(0, '127.0.0.1', r));
    const b2 = `http://127.0.0.1:${app2.server.address().port}`;
    const ov2 = await (await fetch(`${b2}/api/learn/overview`)).json();
    assert.equal(ov2.available, false);
    assert.equal(ov2.newerSchema, true);
    assert.match(ov2.reason, /newer than this app/i);
    await new Promise((r) => app2.server.close(r));
    app2.learn.close(); app2.bookManager.close(); app2.storage.close(); app2.catalog.close();
  } finally {
    safeCleanup(tmp);
  }
});

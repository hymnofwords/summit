/**
 * Opt-in Learn performance suite (LEARN-ARCHITECTURE §18, N-L7).
 * Generates a synthetic 189-article / 1,500-section / ~4,000,000-word Learn corpus,
 * compiles data/learn.db, and asserts every §18 performance budget:
 *   - Full build < 60 s
 *   - Search p95 over 200 mixed queries < 200 ms
 *   - GET /api/learn/articles/:id p95 < 100 ms
 *   - GET /api/learn/sections/:id p95 < 100 ms
 *   - Server RSS after 100 random section opens < 300 MB
 */

import { mkdtempSync, mkdirSync, readFileSync, rmSync, writeFileSync } from 'node:fs';
import os from 'node:os';
import path from 'node:path';
import { fileURLToPath } from 'node:url';
import assert from 'node:assert/strict';
import { buildLearn } from './build-learn.js';
import { createSummitApp } from '../src/server.js';

const __dirname = path.dirname(fileURLToPath(import.meta.url));
const ROOT = path.resolve(__dirname, '..');

const VOCAB = [
  'segment', 'tree', 'binary', 'search', 'monotone', 'dynamic', 'programming', 'graph', 'dijkstra',
  'shortest', 'path', 'centroid', 'decomposition', 'fenwick', 'bitmask', 'modulo', 'prime', 'sieve',
  'combinatorics', 'convex', 'hull', 'trick', 'flow', 'matching', 'bipartite', 'suffix', 'automaton',
  'persistent', 'lazy', 'propagation', 'invariant', 'greedy', 'exchange', 'prefix', 'difference',
  'palindrome', 'polynomial', 'transform', 'matrix', 'exponentiation', 'expected', 'value', 'linearity',
  'grundy', 'nim', 'geometry', 'cross', 'product', 'centroid', 'rerooting', 'euler', 'tour', 'lca'
];

function makeParagraph(seed, wordCount) {
  const words = [];
  let x = (seed * 2654435761) >>> 0;
  for (let i = 0; i < wordCount; i++) {
    x = (Math.imul(x, 1664525) + 1013904223) >>> 0;
    words.push(VOCAB[x % VOCAB.length]);
  }
  return words.join(' ') + '.';
}

function percentile(arr, p) {
  const sorted = [...arr].sort((a, b) => a - b);
  const idx = Math.min(sorted.length - 1, Math.floor((p / 100) * sorted.length));
  return sorted[idx];
}

async function runPerf() {
  const tmp = mkdtempSync(path.join(os.tmpdir(), 'summit-learn-perf-'));
  const learnDir = path.join(tmp, 'learn');
  const outDb = path.join(tmp, 'learn.db');
  const dataDir = path.join(tmp, 'user');

  try {
    mkdirSync(learnDir, { recursive: true });
    writeFileSync(path.join(learnDir, 'books.json'), readFileSync(path.join(ROOT, 'learn', 'books.json'), 'utf8'));

    // Generate 189 articles * 8 sections = 1,512 sections * ~2,650 words ≈ 4,000,000 words!
    const DOMAINS = ['LNG', 'CPX', 'MTH', 'SRC', 'SRT', 'GRD', 'DS', 'BITS', 'DP', 'GR', 'TR', 'NT', 'CMB', 'PRB', 'GAM', 'STR', 'GEO', 'ALG', 'ADH', 'CON', 'RARE'];
    const sectionIds = [];
    const articleIds = [];
    const baseParaCache = Array.from({ length: 16 }, (_, k) => makeParagraph(k + 1, 265));
    const genStart = Date.now();

    for (let a = 0; a < 189; a++) {
      const dom = DOMAINS[a % DOMAINS.length];
      const num = String(Math.floor(a / DOMAINS.length) + 1).padStart(2, '0');
      const artId = `${dom}-${num}`;
      const lv = Math.min(8, Math.floor(a / 21));
      articleIds.push(artId);
      const artDir = path.join(learnDir, 'articles', dom.toLowerCase(), `${artId}-topic`);
      mkdirSync(artDir, { recursive: true });

      const prevArt = a > 0 && lv > 0 ? articleIds[a - 1] : null;
      writeFileSync(path.join(artDir, 'article.json'), JSON.stringify({
        id: artId,
        title: `${VOCAB[a % VOCAB.length]} technique ${a + 1}`,
        aliases: [VOCAB[(a + 5) % VOCAB.length]],
        summaryLine: `Synthetic benchmark article ${artId}.`,
        status: 'done',
        version: 1,
        updated: '2026-12-17',
        hard: lv >= 6,
        prereqs: prevArt ? [prevArt] : [],
        cfTags: ['data structures'],
        ladderBlocks: [],
        modules: [],
        sources: [{ book: 'CPH', section: 'Core', pages: [13, 15], role: 'required', note: 'Bench' }],
        exercises: [],
        practice: [],
        external: [],
        related: [],
        sectionOrder: null
      }));

      writeFileSync(path.join(artDir, 'article.md'), `## The 60-second version\nSummary for ${artId}.\n\n## Use this when\n- Fast lookup.\n\n## When you're stuck on a problem like this\n- Check invariants.\n\n## Cheat card\nRun in $O(n \\log n)$.\n`);

      for (let s = 1; s <= 8; s++) {
        const secId = `${artId}.${String(s).padStart(2, '0')}`;
        sectionIds.push(secId);
        // 10 paragraphs * 265 words = 2,650 words/section -> 1,512 * 2,650 = ~4.0M words
        const body = Array.from({ length: 10 }, (_, p) => `### Part ${p + 1}\n${baseParaCache[(a + s + p) % baseParaCache.length]}`).join('\n\n');
        writeFileSync(path.join(artDir, `${String(s).padStart(2, '0')}-sec.md`), `---\nid: ${secId}\ntitle: Section ${s} of ${artId}\nlevel: L${lv}\nhard: false\nprereqs: []\ncues: ["${VOCAB[(a + s) % VOCAB.length]}"]\n---\n${body}\n`);
      }
    }

    console.log(`Generated 189 articles / ${sectionIds.length} sections (~4M words) in ${Date.now() - genStart} ms`);

    const buildStart = Date.now();
    const report = buildLearn({ learnDir, outPath: outDb, strict: true, cacheDir: null });
    const buildSec = (Date.now() - buildStart) / 1000;
    console.log(`Full cold build: ${buildSec.toFixed(2)}s · words=${report.counts.words.toLocaleString()} · ok=${report.ok}`);
    assert.equal(report.ok, true, JSON.stringify(report.errors.slice(0, 5)));
    assert.ok(buildSec < 60, `Build took ${buildSec.toFixed(2)}s (budget < 60s)`);

    const { server, storage, catalog, learn, bookManager } = createSummitApp({ dataDir, learnDbPath: outDb });
    await new Promise((r) => server.listen(0, '127.0.0.1', r));
    const base = `http://127.0.0.1:${server.address().port}`;

    try {
      // 200 mixed search queries
      const searchTimes = [];
      for (let i = 0; i < 200; i++) {
        const q = `${VOCAB[i % VOCAB.length]} ${VOCAB[(i * 7 + 3) % VOCAB.length]}`;
        const t0 = performance.now();
        const r = await fetch(`${base}/api/learn/search?q=${encodeURIComponent(q)}`);
        await r.json();
        searchTimes.push(performance.now() - t0);
      }
      const searchP95 = percentile(searchTimes, 95);

      // 100 article opens
      const artTimes = [];
      for (let i = 0; i < 100; i++) {
        const id = articleIds[(i * 17) % articleIds.length];
        const t0 = performance.now();
        const r = await fetch(`${base}/api/learn/articles/${id}`);
        await r.json();
        artTimes.push(performance.now() - t0);
      }
      const artP95 = percentile(artTimes, 95);

      // 100 random section opens + RSS check
      const secTimes = [];
      for (let i = 0; i < 100; i++) {
        const id = sectionIds[(i * 31) % sectionIds.length];
        const t0 = performance.now();
        const r = await fetch(`${base}/api/learn/sections/${id}`);
        await r.json();
        secTimes.push(performance.now() - t0);
      }
      const secP95 = percentile(secTimes, 95);
      const rssMb = process.memoryUsage().rss / (1024 * 1024);

      console.log(`Search p95 (200 queries):  ${searchP95.toFixed(2)} ms (budget < 200 ms)`);
      console.log(`Article p95 (100 opens):   ${artP95.toFixed(2)} ms (budget < 100 ms)`);
      console.log(`Section p95 (100 opens):   ${secP95.toFixed(2)} ms (budget < 100 ms)`);
      console.log(`Resident memory (RSS):     ${rssMb.toFixed(1)} MB (budget < 300 MB)`);

      assert.ok(searchP95 < 200, `Search p95 ${searchP95}ms >= 200ms`);
      assert.ok(artP95 < 100, `Article p95 ${artP95}ms >= 100ms`);
      assert.ok(secP95 < 100, `Section p95 ${secP95}ms >= 100ms`);
      assert.ok(rssMb < 300, `RSS ${rssMb.toFixed(1)}MB >= 300MB`);
      console.log('ALL LEARN PERFORMANCE BUDGETS PASSED!');
    } finally {
      await new Promise((r) => server.close(r));
      learn.close(); bookManager.close(); storage.close(); catalog.close();
    }
  } finally {
    try { rmSync(tmp, { recursive: true, force: true, maxRetries: 10, retryDelay: 50 }); } catch {}
  }
}

runPerf().catch((err) => {
  console.error(err);
  process.exit(1);
});

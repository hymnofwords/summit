import test from 'node:test';
import assert from 'node:assert/strict';
import { cpSync, mkdtempSync, readFileSync, rmSync, writeFileSync } from 'node:fs';
import { DatabaseSync } from 'node:sqlite';
import os from 'node:os';
import path from 'node:path';
import { fileURLToPath } from 'node:url';
import { buildLearn } from '../scripts/build-learn.js';
import { LearnStore } from '../src/core/learn.js';
import { generateLearnMiniFixture } from './helpers/generate-learn-mini.js';

const __dirname = path.dirname(fileURLToPath(import.meta.url));
const ROOT = path.resolve(__dirname, '..');
const MINI_DIR = generateLearnMiniFixture();

function makeTempDir(prefix = 'summit-learn-build-') {
  return mkdtempSync(path.join(os.tmpdir(), prefix));
}
function safeCleanup(dir) {
  try { rmSync(dir, { recursive: true, force: true, maxRetries: 10, retryDelay: 50 }); } catch {}
}

function cloneMiniTo(dest) {
  cpSync(MINI_DIR, dest, { recursive: true });
}

test('Learn Build §18: learn-mini builds in strict mode, deterministic content hash, and --only matches full build', () => {
  const tmp = makeTempDir();
  try {
    const out1 = path.join(tmp, 'learn1.db');
    const out2 = path.join(tmp, 'learn2.db');
    const outOnly = path.join(tmp, 'learn-only.db');
    const cache = path.join(tmp, 'cache');

    const r1 = buildLearn({ learnDir: MINI_DIR, outPath: out1, strict: true, cacheDir: cache });
    assert.equal(r1.ok, true, JSON.stringify(r1.errors));
    assert.equal(r1.counts.articles, 3); // draft DP-01 excluded in strict mode
    assert.equal(r1.counts.sections, 8);
    assert.equal(r1.counts.shelves, 2);
    assert.equal(r1.counts.shelfCards, 3);
    assert.equal(r1.counts.books, 25);

    const r2 = buildLearn({ learnDir: MINI_DIR, outPath: out2, strict: true, cacheDir: cache });
    assert.equal(r2.ok, true);
    assert.equal(r2.contentHash, r1.contentHash);

    const rOnly = buildLearn({ learnDir: MINI_DIR, outPath: outOnly, strict: true, onlyIds: ['DS-08'], cacheDir: cache });
    assert.equal(rOnly.ok, true);
    assert.equal(rOnly.contentHash, r1.contentHash);
    assert.deepEqual(rOnly.counts, r1.counts);

    // §22 (G9, G11, G12): verify article FTS rows, SVG figure data-size & data-vb-width, and MathML constraints
    const db = new DatabaseSync(out1, { open: true, readOnly: true });
    try {
      const artFts = db.prepare(`SELECT doc_id, kind, title FROM learn_fts WHERE kind = 'article'`).all();
      assert.equal(artFts.length, 3);
      assert.ok(artFts.some((r) => r.doc_id === 'DS-08'));

      const dsSec = db.prepare(`SELECT html FROM sections WHERE id = 'DS-08.01'`).get();
      assert.match(dsSec.html, /<figure class="learn-figure" data-size="s" data-vb-width="240">/);

      const cRow = db.prepare(`SELECT bound_html, complexity_html FROM constraints_table LIMIT 1`).get();
      assert.match(cRow.bound_html, /<math /);
      assert.match(cRow.complexity_html, /<math /);
    } finally {
      db.close();
    }
  } finally {
    safeCleanup(tmp);
  }
});

test('Learn Build §18: Every broken validator rule fails with expected rule and file:line', () => {
  const cases = [
    {
      name: 'unknown-link',
      expectedRule: 'unknown-link',
      mutate: (d) => {
        const p = path.join(d, 'articles/con/CON-01-judges/01-io-and-verdicts.md');
        writeFileSync(p, readFileSync(p, 'utf8') + '\nBroken link [[DS-99.01]].\n');
      }
    },
    {
      name: 'page-out-of-range',
      expectedRule: 'page-out-of-range',
      mutate: (d) => {
        const p = path.join(d, 'articles/con/CON-01-judges/01-io-and-verdicts.md');
        writeFileSync(p, readFileSync(p, 'utf8') + '\nBad page [[book:CPH:9999]].\n');
      }
    },
    {
      name: 'unknown-book',
      expectedRule: 'unknown-book',
      mutate: (d) => {
        const p = path.join(d, 'articles/con/CON-01-judges/01-io-and-verdicts.md');
        writeFileSync(p, readFileSync(p, 'utf8') + '\nMissing book [[book:NOBOOK:10]].\n');
      }
    },
    {
      name: 'unknown-practice-id',
      expectedRule: 'unknown-practice-id',
      mutate: (d) => {
        const p = path.join(d, 'articles/ds/DS-08-segment-tree-1/article.json');
        const j = JSON.parse(readFileSync(p, 'utf8'));
        j.practice.push({ id: 'FAKE:999999', order: 9 });
        writeFileSync(p, JSON.stringify(j, null, 2));
      }
    },
    {
      name: 'unknown-module',
      expectedRule: 'unknown-module',
      mutate: (d) => {
        const p = path.join(d, 'articles/ds/DS-08-segment-tree-1/article.json');
        const j = JSON.parse(readFileSync(p, 'utf8'));
        j.modules.push('Z99');
        writeFileSync(p, JSON.stringify(j, null, 2));
      }
    },
    {
      name: 'prereq-cycle',
      expectedRule: 'prereq-cycle',
      mutate: (d) => {
        const p = path.join(d, 'articles/con/CON-01-judges/article.json');
        const j = JSON.parse(readFileSync(p, 'utf8'));
        j.prereqs = ['DS-08 (forward)'];
        writeFileSync(p, JSON.stringify(j, null, 2));
      }
    },
    {
      name: 'level-regression',
      expectedRule: 'level-regression',
      mutate: (d) => {
        const p = path.join(d, 'articles/src/SRC-03-binary-search/01-sorted-array.md');
        writeFileSync(p, readFileSync(p, 'utf8').replace('prereqs: [CON-01.02]', 'prereqs: [DS-08.01]'));
      }
    },
    {
      name: 'unreachable-article',
      expectedRule: 'unreachable-article',
      mutate: (d) => {
        const p = path.join(d, 'articles/src/SRC-03-binary-search/article.json');
        const j = JSON.parse(readFileSync(p, 'utf8'));
        j.prereqs = [];
        writeFileSync(p, JSON.stringify(j, null, 2));
        const s = path.join(d, 'articles/src/SRC-03-binary-search/01-sorted-array.md');
        writeFileSync(s, readFileSync(s, 'utf8').replace('prereqs: [CON-01.02]', 'prereqs: []'));
      }
    },
    {
      name: 'http-in-body',
      expectedRule: 'http-in-body',
      mutate: (d) => {
        const p = path.join(d, 'articles/con/CON-01-judges/01-io-and-verdicts.md');
        writeFileSync(p, readFileSync(p, 'utf8') + '\nVisit https://example.com/spoiler now.\n');
      }
    },
    {
      name: 'disallowed-html',
      expectedRule: 'disallowed-html',
      mutate: (d) => {
        const p = path.join(d, 'articles/con/CON-01-judges/01-io-and-verdicts.md');
        writeFileSync(p, readFileSync(p, 'utf8') + '\n<script>alert(1)</script>\n');
      }
    },
    {
      name: 'svg-unsafe',
      expectedRule: 'svg-unsafe',
      mutate: (d) => {
        const p = path.join(d, 'articles/ds/DS-08-segment-tree-1/img/tree.svg');
        writeFileSync(p, readFileSync(p, 'utf8').replace('<circle ', '<circle onclick="evil()" '));
      }
    },
    {
      name: 'unsupported-tex',
      expectedRule: 'unsupported-tex',
      mutate: (d) => {
        const p = path.join(d, 'articles/con/CON-01-judges/01-io-and-verdicts.md');
        writeFileSync(p, readFileSync(p, 'utf8') + '\nBad formula $\\boguscommand{x}$.\n');
      }
    },
    {
      name: 'missing-include',
      expectedRule: 'missing-include',
      mutate: (d) => {
        const p = path.join(d, 'articles/ds/DS-08-segment-tree-1/01-building-the-tree.md');
        writeFileSync(p, readFileSync(p, 'utf8') + '\n{{code: DS-08/missing.cpp}}\n');
      }
    },
    {
      name: 'stale-stress',
      expectedRule: 'stale-stress',
      mutate: (d) => {
        const p = path.join(d, 'code/DS-08/segtree.teach.cpp');
        writeFileSync(p, readFileSync(p, 'utf8') + '\n// modified after stress run\n');
      }
    },
    {
      name: 'duplicate-section-id',
      expectedRule: 'duplicate-section-id',
      mutate: (d) => {
        const p = path.join(d, 'articles/con/CON-01-judges/02-limits-and-complexity.md');
        writeFileSync(p, readFileSync(p, 'utf8').replace('id: CON-01.02', 'id: CON-01.01'));
      }
    },
    {
      name: 'missing-frame-heading',
      expectedRule: 'missing-frame-heading',
      mutate: (d) => {
        const p = path.join(d, 'articles/con/CON-01-judges/article.md');
        writeFileSync(p, '## The 60-second version\nOnly one heading.\n');
      }
    },
    {
      name: 'unknown-front-matter-key',
      expectedRule: 'unknown-front-matter-key',
      mutate: (d) => {
        const p = path.join(d, 'articles/con/CON-01-judges/01-io-and-verdicts.md');
        writeFileSync(p, readFileSync(p, 'utf8').replace('hard: false', 'hard: false\nsecretKey: oops'));
      }
    },
    {
      name: 'coverage-unmapped',
      expectedRule: 'coverage-unmapped',
      mutate: (d) => {
        const p = path.join(d, 'coverage/ladder.csv');
        writeFileSync(p, readFileSync(p, 'utf8') + '4,Unmapped study day,\n');
      }
    }
  ];

  for (const tc of cases) {
    const tmp = makeTempDir(`learn-broken-${tc.name}-`);
    try {
      const brokenDir = path.join(tmp, 'learn');
      cloneMiniTo(brokenDir);
      tc.mutate(brokenDir);
      const report = buildLearn({
        learnDir: brokenDir,
        outPath: path.join(tmp, 'out.db'),
        strict: true,
        cacheDir: path.join(tmp, 'cache')
      });
      assert.equal(report.ok, false, `Expected "${tc.name}" to fail strict build`);
      const matched = report.errors.find((e) => e.rule === tc.expectedRule);
      assert.ok(matched, `Expected rule "${tc.expectedRule}" in "${tc.name}", got: ${JSON.stringify(report.errors)}`);
      assert.ok(matched.file && matched.line >= 1, `Expected file:line for "${tc.name}", got: ${JSON.stringify(matched)}`);
    } finally {
      safeCleanup(tmp);
    }
  }
});

test('A build published while the app reads the old library reaches the running app (R04-01)', () => {
  const tmp = makeTempDir();
  const outPath = path.join(tmp, 'learn.db');
  const cacheDir = path.join(tmp, 'cache');
  assert.equal(buildLearn({ learnDir: MINI_DIR, outPath, strict: true, cacheDir }).ok, true);
  const store = new LearnStore(outPath);
  try {
    assert.equal(store.db.prepare('SELECT COUNT(*) AS c FROM articles').get().c, 3);
    assert.equal(buildLearn({ learnDir: MINI_DIR, outPath, strict: false, cacheDir }).ok, true);
    store.lastStatCheck = 0;
    assert.equal(store.maybeReload(), true);
    assert.equal(store.db.prepare('SELECT COUNT(*) AS c FROM articles').get().c, 4);
  } finally {
    store.close();
    safeCleanup(tmp);
  }
});

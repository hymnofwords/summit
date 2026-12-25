/**
 * Learn content compiler & validator (LEARN-ARCHITECTURE §8 & §9).
 * Compiles learn/ plain files into one read-only SQLite database (data/learn.db).
 * Zero npm dependencies; uses Node's built-in node:sqlite.
 *
 * Usage:
 *   node scripts/build-learn.js [--strict | --draft] [--only ID[,ID...]] [--learn-dir learn] [--out data/learn.db] [--report learn-build-report.json]
 */

import { createHash } from 'node:crypto';
import { existsSync, mkdirSync, readdirSync, readFileSync, renameSync, unlinkSync, writeFileSync } from 'node:fs';
import path from 'node:path';
import { fileURLToPath } from 'node:url';
import { DatabaseSync } from 'node:sqlite';
import {
  CARD_FM_KEYS,
  escHtml,
  LearnFormatError,
  parseFrontMatter,
  parseLevelInt,
  renderLearnMarkdown,
  SECTION_FM_KEYS
} from './lib/learn-markdown.js';
import { extractCppRegion, highlightCpp } from './lib/highlight-cpp.js';
import { sanitizeSvg } from './lib/svg-sanitize.js';
import { texToMathML } from './lib/tex2mathml.js';
import { evaluateCoverage } from './learn-coverage.js';

const __dirname = path.dirname(fileURLToPath(import.meta.url));
const ROOT = path.resolve(__dirname, '..');

export const LEARN_SCHEMA_VERSION = 1;
export const RENDERER_VERSION = 5;

export const ARTICLE_ID_RE = /^(LNG|CPX|MTH|SRC|SRT|GRD|DS|BITS|DP|GR|TR|NT|CMB|PRB|GAM|STR|GEO|ALG|ADH|CON|RARE|ARC|OS|NET|DIS|DB|SE|PL|CMP|TOC|AI|GFX|SEC|CRY|SYM|HSH|PUB|KEY|ADV)-\d{2}$/;
export const SECTION_ID_RE = /^(LNG|CPX|MTH|SRC|SRT|GRD|DS|BITS|DP|GR|TR|NT|CMB|PRB|GAM|STR|GEO|ALG|ADH|CON|RARE|ARC|OS|NET|DIS|DB|SE|PL|CMP|TOC|AI|GFX|SEC|CRY|SYM|HSH|PUB|KEY|ADV)-\d{2}\.\d{2}$/;
export const SHELF_ID_RE = /^REF-\d{2}$/;
export const CARD_ID_RE = /^REF-\d{2}\.\d{3}$/;
export const INDEX_ID_RE = /^IDX-(constraints|symptoms|stuck|cf-tags|cses|acl|L[0-8])$/;

const REQUIRED_FRAME_HEADINGS = [
  'The 60-second version',
  'Use this when',
  "When you're stuck on a problem like this",
  'Cheat card'
];

const DEFAULT_SYNONYMS = [
  ['dsu', 'disjoint set union'],
  ['union find', 'disjoint set union'],
  ['ufds', 'disjoint set union'],
  ['segtree', 'segment tree'],
  ['bit', 'fenwick tree'],
  ['fenwick', 'binary indexed tree'],
  ['lca', 'lowest common ancestor'],
  ['scc', 'strongly connected components'],
  ['mst', 'minimum spanning tree'],
  ['hld', 'heavy light decomposition'],
  ['cht', 'convex hull trick'],
  ['fft', 'fast fourier transform'],
  ['ntt', 'number theoretic transform'],
  ['dp', 'dynamic programming'],
  ['bfs', 'breadth first search'],
  ['dfs', 'depth first search'],
  ['kmp', 'knuth morris pratt'],
  ['crt', 'chinese remainder theorem'],
  ['gcd', 'greatest common divisor']
];

function sha256Text(text) {
  return createHash('sha256').update(String(text)).digest('hex');
}

function sha256File(filePath) {
  return createHash('sha256').update(readFileSync(filePath)).digest('hex');
}

function relPosix(base, target) {
  return path.relative(base, target).replaceAll('\\', '/');
}

function parseStressFile(filePath) {
  const raw = readFileSync(filePath, 'utf8').replace(/\r\n/g, '\n');
  const out = { result: '', tests: 0, edgeCases: 0, testedAt: '', files: {} };
  for (const line of raw.split('\n')) {
    const trimmed = line.trim();
    if (!trimmed) continue;
    const colon = trimmed.indexOf(':');
    if (colon <= 0) continue;
    const k = trimmed.slice(0, colon).trim();
    const v = trimmed.slice(colon + 1).trim();
    if (k === 'result') out.result = v;
    else if (k === 'tests') out.tests = Number(v || 0);
    else if (k === 'edgeCases') out.edgeCases = Number(v || 0);
    else if (k === 'testedAt') out.testedAt = v;
    else if (k === 'files') {
      for (const tok of v.split(/\s+/)) {
        const eq = tok.indexOf('=');
        if (eq > 0) {
          const fk = tok.slice(0, eq).trim();
          const fv = tok.slice(eq + 1).trim().replace(/^sha256:/, '');
          out.files[fk] = fv;
        }
      }
    }
  }
  return out;
}

function parsePrereqEntry(raw) {
  const s = String(raw || '').trim();
  const fwd = /\(forward\)\s*$/i.test(s);
  const id = s.replace(/\s*\(forward\)\s*$/i, '').trim();
  return { id, forward: fwd };
}

function matchGlobFiles(dir, pattern) {
  if (!existsSync(dir)) return [];
  const escaped = pattern.replace(/[.+^${}()|[\]\\]/g, '\\$&').replace(/\*/g, '.*');
  const re = new RegExp(`^${escaped}$`);
  return readdirSync(dir)
    .filter((f) => re.test(f))
    .sort((a, b) => a.localeCompare(b, undefined, { numeric: true }));
}

function buildBookshelfHtml(art, booksByCode) {
  const sources = art.sources || [];
  const exercises = art.exercises || [];
  if (sources.length === 0 && exercises.length === 0) return '';
  const rows = sources.map((s) => {
    const book = booksByCode.get(s.book);
    const isPdf = !book || book.kind === 'pdf';
    let locAttr = '';
    let pageLabel = '';
    if (isPdf && Array.isArray(s.pages)) {
      const pFrom = s.pages[0];
      const pTo = s.pages[1] ?? pFrom;
      locAttr = `data-page="${pFrom}"`;
      pageLabel = pFrom === pTo ? `p. ${pFrom}` : `pp. ${pFrom}–${pTo}`;
      if (book?.pageOffset) {
        const prFrom = Math.max(1, pFrom - book.pageOffset);
        pageLabel += ` (printed p. ${prFrom})`;
      }
    } else if (s.chapter) {
      locAttr = `data-chapter="${escHtml(s.chapter)}"`;
      pageLabel = s.chapter;
    }
    return `<div class="bookshelf-row" data-book-code="${escHtml(s.book)}">
      <a class="book-link" href="#" data-book="${escHtml(s.book)}" ${locAttr}><strong>${escHtml(s.book)}</strong> · ${escHtml(s.section || '')} (${escHtml(pageLabel)})</a>
      <span class="pill ${s.role === 'required' ? 'pill-info' : ''}">${escHtml(s.role || 'also')}</span>
      ${s.note ? `<div class="small muted">${escHtml(s.note)}</div>` : ''}
    </div>`;
  }).join('\n');

  const exRows = exercises.length > 0
    ? `<div class="bookshelf-exercises"><h4>Exercises worth doing</h4><ul>${exercises.map((ex) =>
        `<li><a class="book-link" href="#" data-book="${escHtml(ex.book)}" data-page="${escHtml(ex.page)}">${escHtml(ex.book)} ${escHtml(ex.ref)} (p. ${escHtml(ex.page)})</a></li>`
      ).join('')}</ul></div>`
    : '';

  return `<div class="learn-bookshelf-list">${rows}${exRows}</div>`;
}

function buildExternalHtml(art) {
  const refs = art.external || [];
  if (refs.length === 0) return '';
  return `<ul class="learn-external-list">${refs.map((r) =>
    `<li><a href="${escHtml(r.url)}" target="_blank" rel="noopener noreferrer">${escHtml(r.title)} ↗</a></li>`
  ).join('')}</ul>`;
}

function splitFrameProse(articleMdText, fileRel) {
  const text = String(articleMdText || '').replace(/\r\n/g, '\n');
  const lines = text.split('\n');
  const blocks = [];
  let curHeading = null;
  let curStartLine = 1;
  let curLines = [];

  for (let i = 0; i < lines.length; i++) {
    const m = lines[i].match(/^##\s+(.+)$/);
    if (m) {
      if (curHeading !== null) {
        blocks.push({ heading: curHeading, startLine: curStartLine, body: curLines.join('\n') });
      }
      curHeading = m[1].trim();
      curStartLine = i + 1;
      curLines = [];
    } else if (curHeading !== null) {
      curLines.push(lines[i]);
    } else if (lines[i].trim()) {
      throw new LearnFormatError('Content before the first ## heading in article.md is not allowed.', {
        file: fileRel, line: i + 1, col: 1, rule: 'missing-frame-heading'
      });
    }
  }
  if (curHeading !== null) {
    blocks.push({ heading: curHeading, startLine: curStartLine, body: curLines.join('\n') });
  }

  const foundHeadings = blocks.map((b) => b.heading);
  if (foundHeadings.length !== REQUIRED_FRAME_HEADINGS.length
      || REQUIRED_FRAME_HEADINGS.some((req, idx) => foundHeadings[idx] !== req)) {
    throw new LearnFormatError(
      `article.md must contain the four ## headings in exact order: ${REQUIRED_FRAME_HEADINGS.join(' | ')} (found: ${foundHeadings.join(' | ') || 'none'}).`,
      { file: fileRel, line: 1, col: 1, rule: 'missing-frame-heading' }
    );
  }
  return blocks;
}

function createLearnDbSchema(db) {
  db.exec(`
    CREATE TABLE meta (key TEXT PRIMARY KEY, value TEXT NOT NULL);

    CREATE TABLE books (
      code TEXT PRIMARY KEY, title TEXT NOT NULL, file TEXT NOT NULL,
      kind TEXT NOT NULL CHECK (kind IN ('pdf','epub')),
      page_count INTEGER, page_offset INTEGER, bytes INTEGER, sha256 TEXT,
      licence TEXT NOT NULL, reuse TEXT NOT NULL, level_min INTEGER, level_max INTEGER,
      epub_toc_json TEXT
    );

    CREATE TABLE articles (
      id TEXT PRIMARY KEY, domain TEXT NOT NULL, title TEXT NOT NULL, aliases_json TEXT NOT NULL,
      summary_line TEXT NOT NULL, status TEXT NOT NULL, version INTEGER NOT NULL, updated TEXT NOT NULL,
      hard INTEGER NOT NULL, level_min INTEGER NOT NULL, level_max INTEGER NOT NULL,
      frame_html TEXT NOT NULL,
      bookshelf_html TEXT NOT NULL, external_html TEXT NOT NULL,
      word_count INTEGER NOT NULL, read_minutes INTEGER NOT NULL, sort_key INTEGER NOT NULL
    );

    CREATE TABLE sections (
      id TEXT PRIMARY KEY, article_id TEXT NOT NULL REFERENCES articles(id), ord INTEGER NOT NULL,
      title TEXT NOT NULL, level INTEGER NOT NULL, hard INTEGER NOT NULL,
      html TEXT NOT NULL, toc_json TEXT NOT NULL,
      cues_json TEXT NOT NULL, word_count INTEGER NOT NULL, read_minutes INTEGER NOT NULL
    );
    CREATE INDEX sections_article ON sections(article_id, ord);

    CREATE TABLE prereqs  (from_id TEXT NOT NULL, to_id TEXT NOT NULL, PRIMARY KEY (from_id, to_id));
    CREATE TABLE related  (article_id TEXT NOT NULL, related_id TEXT NOT NULL, ord INTEGER NOT NULL);
    CREATE TABLE sources  (article_id TEXT NOT NULL, ord INTEGER NOT NULL, book_code TEXT NOT NULL,
                           section_title TEXT NOT NULL, page_from INTEGER, page_to INTEGER, chapter TEXT,
                           role TEXT NOT NULL CHECK (role IN ('required','also')), note TEXT NOT NULL);
    CREATE TABLE exercises(article_id TEXT NOT NULL, book_code TEXT NOT NULL, ref TEXT NOT NULL, page INTEGER);
    CREATE TABLE practice (article_id TEXT NOT NULL, ord INTEGER NOT NULL, problem_id TEXT NOT NULL,
                           PRIMARY KEY (article_id, problem_id));
    CREATE TABLE external_refs (article_id TEXT NOT NULL, ord INTEGER NOT NULL, title TEXT NOT NULL, url TEXT NOT NULL);

    CREATE TABLE shelves (id TEXT PRIMARY KEY, title TEXT NOT NULL, contest_path INTEGER NOT NULL, ord INTEGER NOT NULL);
    CREATE TABLE shelf_cards (id TEXT PRIMARY KEY, shelf_id TEXT NOT NULL REFERENCES shelves(id), ord INTEGER NOT NULL,
                              title TEXT NOT NULL, level INTEGER, book_code TEXT, page_from INTEGER, page_to INTEGER,
                              html TEXT NOT NULL, word_count INTEGER NOT NULL);

    CREATE TABLE ladder_links (day INTEGER PRIMARY KEY, section_ids_json TEXT NOT NULL);
    CREATE TABLE module_links (module_id TEXT NOT NULL, target_id TEXT NOT NULL, ord INTEGER NOT NULL);
    CREATE TABLE tag_map      (cf_tag TEXT NOT NULL, target_id TEXT NOT NULL, ord INTEGER NOT NULL);
    CREATE TABLE cses_map     (cses_section TEXT NOT NULL, target_id TEXT NOT NULL, ord INTEGER NOT NULL);
    CREATE TABLE acl_map      (acl_module TEXT NOT NULL, target_id TEXT NOT NULL, ord INTEGER NOT NULL);
    CREATE TABLE constraints_table (ord INTEGER PRIMARY KEY, bound TEXT NOT NULL, complexity TEXT NOT NULL,
                                    bound_html TEXT NOT NULL DEFAULT '', complexity_html TEXT NOT NULL DEFAULT '',
                                    targets_json TEXT NOT NULL, sources_json TEXT NOT NULL);
    CREATE TABLE symptoms     (ord INTEGER PRIMARY KEY, phrase TEXT NOT NULL, targets_json TEXT NOT NULL);
    CREATE TABLE checklists   (level INTEGER NOT NULL, ord INTEGER NOT NULL, target_id TEXT NOT NULL, text TEXT NOT NULL,
                               PRIMARY KEY (level, ord));
    CREATE TABLE index_pages  (id TEXT PRIMARY KEY, title TEXT NOT NULL, html TEXT NOT NULL);
    CREATE TABLE redirects    (old_id TEXT PRIMARY KEY, new_id TEXT NOT NULL);
    CREATE TABLE synonyms     (term TEXT NOT NULL, expands_to TEXT NOT NULL);

    CREATE TABLE code_files (path TEXT PRIMARY KEY, article_id TEXT NOT NULL, kind TEXT NOT NULL,
                             sha256 TEXT NOT NULL, stress_result TEXT, stress_tests INTEGER, tested_at TEXT,
                             source TEXT NOT NULL);

    CREATE VIRTUAL TABLE learn_fts USING fts5(
      doc_id UNINDEXED, kind UNINDEXED, article_id UNINDEXED, level UNINDEXED, contest_path UNINDEXED, status UNINDEXED,
      title, aliases, headings, cues, body,
      tokenize = 'unicode61 remove_diacritics 2', prefix = '2 3'
    );
  `);
}

export function buildLearn({
  learnDir = path.join(ROOT, 'learn'),
  outPath = path.join(ROOT, 'data', 'learn.db'),
  strict = false,
  onlyIds = null,
  reportPath = null,
  cacheDir = path.join(ROOT, 'data', '.learn-cache'),
  catalogDbPath = path.join(ROOT, 'data', 'catalog.db'),
  publicBooks = false,
  ladderPath = path.join(ROOT, 'data', 'ladder-2600.json'),
  summitDataPath = path.join(ROOT, 'data', 'Summit-Data.json')
} = {}) {
  const startedAt = Date.now();
  const errors = [];
  const warnings = [];
  const onlySet = onlyIds && onlyIds.length > 0 ? new Set(onlyIds) : null;

  const addError = (message, { file = '', line = 1, col = 1, rule = 'error' } = {}) => {
    errors.push({ file, line, col, rule, message });
  };
  const addWarning = (message, { file = '', line = 1, col = 1, rule = 'warning' } = {}) => {
    warnings.push({ file, line, col, rule, message });
  };

  // 1. Load registries & external datasets
  // books.json is the private local registry; books.public.json is the tracked fallback
  const localBooksJson = path.join(learnDir, 'books.json');
  const booksJsonPath = !publicBooks && existsSync(localBooksJson) ? localBooksJson : path.join(learnDir, 'books.public.json');
  let booksList = [];
  const booksByCode = new Map();
  if (existsSync(booksJsonPath)) {
    const rawBooks = JSON.parse(readFileSync(booksJsonPath, 'utf8'));
    booksList = rawBooks.books || [];
    for (const b of booksList) booksByCode.set(b.code, b);
  } else {
    addError('Missing learn/books.json registry.', { file: 'books.json', rule: 'missing-registry' });
  }

  const redirectsPath = path.join(learnDir, 'redirects.json');
  const redirects = existsSync(redirectsPath)
    ? JSON.parse(readFileSync(redirectsPath, 'utf8'))
    : {};

  // Open catalog.db read-only to validate practice IDs
  let catalogDb = null;
  let hasCatalogProblemStmt = null;
  if (catalogDbPath && existsSync(catalogDbPath)) {
    catalogDb = new DatabaseSync(catalogDbPath, { readOnly: true });
    hasCatalogProblemStmt = catalogDb.prepare('SELECT 1 FROM problems WHERE id = ? LIMIT 1');
  }
  const hasCatalogProblem = (pid) => {
    if (!hasCatalogProblemStmt) return true;
    return Boolean(hasCatalogProblemStmt.get(pid));
  };

  // Load valid module IDs from Summit-Data.json
  const validModuleIds = new Set();
  if (summitDataPath && existsSync(summitDataPath)) {
    const sd = JSON.parse(readFileSync(summitDataPath, 'utf8'));
    for (const m of (sd.modules || [])) validModuleIds.add(m.id);
  }

  // Load Ladder data for block validation
  let ladderData = null;
  const validLadderBlocks = new Set();
  if (ladderPath && existsSync(ladderPath)) {
    ladderData = JSON.parse(readFileSync(ladderPath, 'utf8'));
    for (const b of (ladderData.blocks || [])) validLadderBlocks.add(b.id);
  }

  if (cacheDir) mkdirSync(cacheDir, { recursive: true });

  // Deterministic input fingerprint collector
  const inputHashes = [];
  const recordInputHash = (rel, content) => {
    inputHashes.push(`${rel}:${sha256Text(content)}`);
  };

  if (existsSync(booksJsonPath)) recordInputHash('books.json', readFileSync(booksJsonPath, 'utf8'));
  if (existsSync(redirectsPath)) recordInputHash('redirects.json', readFileSync(redirectsPath, 'utf8'));

  // Helper to validate a book reference (code + PDF page range or EPUB chapter)
  const validateBookRef = (bookCode, pageFrom, pageTo, chapter, ctx) => {
    const book = booksByCode.get(bookCode);
    if (!book) {
      addError(`Unknown book code "${bookCode}".`, { ...ctx, rule: 'unknown-book' });
      return;
    }
    if (book.kind === 'pdf') {
      if (pageFrom !== null && pageFrom !== undefined) {
        const p1 = Number(pageFrom);
        const p2 = pageTo !== null && pageTo !== undefined ? Number(pageTo) : p1;
        if (!Number.isInteger(p1) || !Number.isInteger(p2) || p1 < 1 || p2 < p1 || (book.pageCount && p2 > book.pageCount)) {
          addError(`Book "${bookCode}" page ${p1}${p2 !== p1 ? `–${p2}` : ''} out of range (1..${book.pageCount}).`, { ...ctx, rule: 'page-out-of-range' });
        }
      }
    } else if (book.kind === 'epub' && chapter) {
      const toc = book.epubToc || [];
      if (toc.length > 0) {
        const cleanChap = String(chapter).replaceAll('\\', '/');
        const ok = toc.some((c) => c.href === cleanChap || path.posix.basename(c.href) === cleanChap);
        if (!ok) {
          addError(`Unknown EPUB chapter "${chapter}" in book "${bookCode}".`, { ...ctx, rule: 'unknown-book' });
        }
      }
    }
  };

  // Code file store + stress validation cache per article
  const codeFilesMap = new Map(); // relCodePath -> row
  const stressCheckedArticles = new Set();

  const validateArticleStress = (artId, articleCodeDir) => {
    if (stressCheckedArticles.has(artId)) return null;
    stressCheckedArticles.add(artId);
    const stressPath = path.join(articleCodeDir, 'stress.txt');
    if (!existsSync(stressPath)) return null;
    const relStress = relPosix(learnDir, stressPath);
    recordInputHash(relStress, readFileSync(stressPath, 'utf8'));
    const stress = parseStressFile(stressPath);
    if (stress.result !== 'PASS') {
      const msg = `stress.txt for ${artId} has result "${stress.result}" (expected PASS).`;
      if (strict) addError(msg, { file: relStress, line: 1, rule: 'stale-stress' });
      else addWarning(msg, { file: relStress, line: 1, rule: 'stale-stress' });
    }
    // Check recorded hashes against actual files in articleCodeDir
    const filesInDir = existsSync(articleCodeDir) ? readdirSync(articleCodeDir) : [];
    for (const [key, expectedHash] of Object.entries(stress.files)) {
      let targetFile = null;
      if (key === 'teach') targetFile = filesInDir.find((f) => f.endsWith('.teach.cpp'));
      else if (key === 'contest') targetFile = filesInDir.find((f) => f.endsWith('.contest.cpp'));
      else if (key === 'brute') targetFile = filesInDir.includes('brute.cpp') ? 'brute.cpp' : null;
      else if (key === 'gen') targetFile = filesInDir.includes('gen.cpp') ? 'gen.cpp' : null;
      else if (filesInDir.includes(key)) targetFile = key;

      if (!targetFile) continue;
      const actualHash = sha256File(path.join(articleCodeDir, targetFile));
      if (expectedHash && actualHash !== expectedHash) {
        const msg = `Stale stress result for ${artId}: "${targetFile}" changed since stress.txt was generated.`;
        if (strict) addError(msg, { file: relStress, line: 1, rule: 'stale-stress' });
        else addWarning(msg, { file: relStress, line: 1, rule: 'stale-stress' });
      }
    }
    return stress;
  };

  // Build include resolvers scoped to an article directory
  const makeResolvers = (artId, artDir, sectionId) => {
    const codeRoot = path.join(learnDir, 'code');

    const resolveCode = (codeRelPath, region, ctx) => {
      const fullPath = path.resolve(codeRoot, codeRelPath);
      const relCheck = path.relative(codeRoot, fullPath);
      if (!relCheck || relCheck.startsWith('..') || path.isAbsolute(relCheck) || !existsSync(fullPath)) {
        throw new LearnFormatError(`Missing code include "${codeRelPath}".`, { ...ctx, rule: 'missing-include' });
      }
      const rawSource = readFileSync(fullPath, 'utf8');
      const relKey = codeRelPath.replaceAll('\\', '/');
      recordInputHash(`code/${relKey}`, rawSource);
      const stress = validateArticleStress(artId, path.dirname(fullPath));

      const kind = relKey.endsWith('.teach.cpp') ? 'teach' : relKey.endsWith('.contest.cpp') ? 'contest' : 'other';
      codeFilesMap.set(relKey, {
        path: relKey,
        articleId: artId,
        kind,
        sha256: sha256Text(rawSource),
        stressResult: stress?.result || null,
        stressTests: stress?.tests || null,
        testedAt: stress?.testedAt || null,
        source: rawSource
      });

      let snippet;
      try {
        snippet = extractCppRegion(rawSource, region);
      } catch (err) {
        throw new LearnFormatError(err.message, { ...ctx, rule: 'missing-include' });
      }
      const highlighted = highlightCpp(snippet);
      const lineCount = snippet ? snippet.split('\n').length : 0;
      const caption = region ? `${path.posix.basename(relKey)} (${region})` : path.posix.basename(relKey);
      return {
        lineCount,
        caption,
        html: `<figure class="code-block" data-code-path="${escHtml(relKey)}"${region ? ` data-code-region="${escHtml(region)}"` : ''}><figcaption>${escHtml(caption)}</figcaption><pre><code>${highlighted}</code></pre></figure>`
      };
    };

    const resolveTrace = (traceRelPath, ctx) => {
      const fullPath = path.resolve(codeRoot, traceRelPath);
      const relCheck = path.relative(codeRoot, fullPath);
      if (!relCheck || relCheck.startsWith('..') || path.isAbsolute(relCheck) || !existsSync(fullPath)) {
        throw new LearnFormatError(`Missing trace include "${traceRelPath}".`, { ...ctx, rule: 'missing-include' });
      }
      const raw = readFileSync(fullPath, 'utf8');
      recordInputHash(`code/${traceRelPath.replaceAll('\\', '/')}`, raw);
      return raw;
    };

    const resolveImage = (imgRelPath, alt, ctx, { size = null } = {}) => {
      const fullPath = path.resolve(artDir, imgRelPath);
      const relCheck = path.relative(artDir, fullPath);
      if (!relCheck || relCheck.startsWith('..') || path.isAbsolute(relCheck) || !existsSync(fullPath)) {
        throw new LearnFormatError(`Missing SVG image "${imgRelPath}".`, { ...ctx, rule: 'missing-include' });
      }
      const rawSvg = readFileSync(fullPath, 'utf8');
      recordInputHash(relPosix(learnDir, fullPath), rawSvg);
      const { svg, removed, viewBoxWidth } = sanitizeSvg(rawSvg, {
        idPrefix: `${sectionId}_${path.basename(imgRelPath, '.svg')}`,
        titleText: alt || path.basename(imgRelPath, '.svg')
      });
      if (removed.length > 0) {
        throw new LearnFormatError(`Unsafe SVG construct(s) in "${imgRelPath}": ${removed.join(', ')}.`, { ...ctx, rule: 'svg-unsafe' });
      }
      const resolvedSize = size || (viewBoxWidth && viewBoxWidth <= 320 ? 's' : viewBoxWidth && viewBoxWidth <= 560 ? 'm' : 'l');
      const vbAttr = viewBoxWidth ? ` data-vb-width="${viewBoxWidth}"` : '';
      const figcap = alt ? `<figcaption>${escHtml(alt)}</figcaption>` : '';
      return { html: `<figure class="learn-figure" data-size="${resolvedSize}"${vbAttr}>${svg}${figcap}</figure>` };
    };

    const resolveFrames = (pattern, caption, ctx) => {
      const dirPart = path.dirname(pattern);
      const globPart = path.basename(pattern);
      const targetDir = path.resolve(artDir, dirPart);
      const files = matchGlobFiles(targetDir, globPart).filter((f) => f.toLowerCase().endsWith('.svg'));
      if (files.length === 0) {
        throw new LearnFormatError(`No SVG frames matched "${pattern}".`, { ...ctx, rule: 'missing-include' });
      }
      const framesHtml = files.map((fname, idx) => {
        const full = path.join(targetDir, fname);
        const rawSvg = readFileSync(full, 'utf8');
        recordInputHash(relPosix(learnDir, full), rawSvg);
        const { svg, removed } = sanitizeSvg(rawSvg, {
          idPrefix: `${sectionId}_f${idx + 1}`,
          titleText: `${caption || 'Step'} (frame ${idx + 1} of ${files.length})`
        });
        if (removed.length > 0) {
          throw new LearnFormatError(`Unsafe SVG construct(s) in frame "${fname}": ${removed.join(', ')}.`, { ...ctx, rule: 'svg-unsafe' });
        }
        return `<div class="learn-frame-slide${idx === 0 ? '' : ' hidden'}" data-frame-index="${idx}">${svg}</div>`;
      }).join('\n');
      const figcap = caption ? `<figcaption>${escHtml(caption)}</figcaption>` : '';
      return {
        html: `<figure class="learn-frames" data-frame-count="${files.length}"><div class="learn-frames-stage">${framesHtml}</div>${figcap}</figure>`
      };
    };

    return { resolveCode, resolveTrace, resolveImage, resolveFrames };
  };

  // 2. Discover & parse Articles
  const articles = [];
  const sections = [];
  const allSectionsById = new Map();
  const allArticlesById = new Map();
  const targetRegistry = new Map(); // id -> { id, kind, title, level }

  const articlesRoot = path.join(learnDir, 'articles');
  if (existsSync(articlesRoot)) {
    const domainDirs = readdirSync(articlesRoot, { withFileTypes: true })
      .filter((d) => d.isDirectory())
      .map((d) => d.name)
      .sort();

    let sortKey = 0;
    for (const domainFolder of domainDirs) {
      const domainPath = path.join(articlesRoot, domainFolder);
      const artFolders = readdirSync(domainPath, { withFileTypes: true })
        .filter((d) => d.isDirectory())
        .map((d) => d.name)
        .sort();

      for (const artFolder of artFolders) {
        const artDir = path.join(domainPath, artFolder);
        const artJsonPath = path.join(artDir, 'article.json');
        const artMdPath = path.join(artDir, 'article.md');
        if (!existsSync(artJsonPath)) continue;

        const artJsonRel = relPosix(learnDir, artJsonPath);
        const artJsonRaw = readFileSync(artJsonPath, 'utf8');
        recordInputHash(artJsonRel, artJsonRaw);

        let meta;
        try {
          meta = JSON.parse(artJsonRaw);
        } catch (err) {
          addError(`Invalid JSON in article.json: ${err.message}`, { file: artJsonRel, line: 1, rule: 'article-json' });
          continue;
        }

        const artId = meta.id;
        if (!ARTICLE_ID_RE.test(String(artId || ''))) {
          addError(`Invalid article ID "${artId}".`, { file: artJsonRel, line: 1, rule: 'invalid-id' });
          continue;
        }
        if (allArticlesById.has(artId)) {
          addError(`Duplicate article ID "${artId}".`, { file: artJsonRel, line: 1, rule: 'duplicate-article-id' });
          continue;
        }
        if (!['draft', 'review', 'done'].includes(meta.status)) {
          addError(`Invalid article status "${meta.status}" (expected draft, review, or done).`, { file: artJsonRel, line: 1, rule: 'article-json' });
          continue;
        }
        if (strict && meta.status === 'draft') {
          continue; // Strict builds exclude drafts from output (§8.1)
        }

        // Validate article.json references
        for (const s of (meta.sources || [])) {
          const pFrom = Array.isArray(s.pages) ? s.pages[0] : null;
          const pTo = Array.isArray(s.pages) ? (s.pages[1] ?? s.pages[0]) : null;
          validateBookRef(s.book, pFrom, pTo, s.chapter || null, { file: artJsonRel, line: 1 });
        }
        for (const ex of (meta.exercises || [])) {
          validateBookRef(ex.book, ex.page, ex.page, null, { file: artJsonRel, line: 1 });
        }
        for (const pr of (meta.practice || [])) {
          if (!hasCatalogProblem(pr.id)) {
            addError(`Unknown practice problem ID "${pr.id}" in article ${artId}.`, { file: artJsonRel, line: 1, rule: 'unknown-practice-id' });
          }
        }
        for (const modId of (meta.modules || [])) {
          if (validModuleIds.size > 0 && !validModuleIds.has(modId)) {
            addError(`Unknown module ID "${modId}" in article ${artId}.`, { file: artJsonRel, line: 1, rule: 'unknown-module' });
          }
        }
        for (const blkId of (meta.ladderBlocks || [])) {
          if (validLadderBlocks.size > 0 && !validLadderBlocks.has(Number(blkId))) {
            addError(`Unknown ladder block ${blkId} in article ${artId}.`, { file: artJsonRel, line: 1, rule: 'unknown-ladder-block' });
          }
        }
        for (const ext of (meta.external || [])) {
          if (!/^https?:\/\//i.test(String(ext.url || ''))) {
            addError(`External reference URL "${ext.url}" must start with http:// or https://.`, { file: artJsonRel, line: 1, rule: 'article-json' });
          }
        }

        // Parse & render article.md (4 required ## headings in order)
        let frameHtml = '';
        let frameDeferredLinks = [];
        let frameInternalLinks = [];
        let frameBookLinks = [];
        let frameSearchChunks = [];
        let frameWords = 0;
        let frameMinutes = 0;
        if (!existsSync(artMdPath)) {
          addError(`Missing article.md for ${artId}.`, { file: relPosix(learnDir, artMdPath), line: 1, rule: 'missing-frame-heading' });
        } else {
          const artMdRel = relPosix(learnDir, artMdPath);
          const artMdRaw = readFileSync(artMdPath, 'utf8');
          recordInputHash(artMdRel, artMdRaw);
          try {
            const blocks = splitFrameProse(artMdRaw, artMdRel);
            const resolvers = makeResolvers(artId, artDir, `${artId}.frame`);
            const classes = ['learn-60s', 'learn-usewhen', 'learn-stuck-questions', 'learn-cheat-card'];
            const renderedBlocks = blocks.map((blk, bIdx) => {
              const r = renderLearnMarkdown(blk.body, {
                file: artMdRel,
                lineOffset: blk.startLine,
                allowH2: false,
                ...resolvers
              });
              frameDeferredLinks.push(...r.deferredLinks);
              frameInternalLinks.push(...r.internalLinks);
              frameBookLinks.push(...r.bookLinks);
              if (r.searchText) frameSearchChunks.push(r.searchText);
              frameWords += r.wordCount;
              frameMinutes += r.readMinutes;
              return `<div class="${classes[bIdx]}" data-frame-part="${bIdx}"><h2>${escHtml(blk.heading)}</h2>${r.html}</div>`;
            });
            frameHtml = renderedBlocks.join('\n');
          } catch (err) {
            if (err instanceof LearnFormatError) {
              addError(err.message, { file: err.file || artMdRel, line: err.line, col: err.col, rule: err.rule });
            } else {
              addError(err.message, { file: artMdRel, line: 1, rule: 'format' });
            }
          }
        }

        // Discover & compile section markdown files (NN-*.md)
        const secFiles = readdirSync(artDir)
          .filter((f) => /^\d{2}-.*\.md$/i.test(f))
          .sort((a, b) => a.localeCompare(b, undefined, { numeric: true }));

        const artSections = [];
        for (let sIdx = 0; sIdx < secFiles.length; sIdx++) {
          const secFile = secFiles[sIdx];
          const secPath = path.join(artDir, secFile);
          const secRel = relPosix(learnDir, secPath);
          const secRaw = readFileSync(secPath, 'utf8');
          recordInputHash(secRel, secRaw);

          let parsedFm;
          try {
            parsedFm = parseFrontMatter(secRaw, {
              file: secRel,
              allowedKeys: SECTION_FM_KEYS,
              requiredKeys: ['id', 'title', 'level']
            });
          } catch (err) {
            addError(err.message, { file: err.file || secRel, line: err.line || 1, col: err.col || 1, rule: err.rule || 'front-matter' });
            continue;
          }

          const fm = parsedFm.frontMatter;
          const secId = String(fm.id);
          if (!SECTION_ID_RE.test(secId) || !secId.startsWith(`${artId}.`)) {
            addError(`Invalid section ID "${secId}" in article ${artId}.`, { file: secRel, line: 2, rule: 'invalid-id' });
            continue;
          }
          if (allSectionsById.has(secId)) {
            addError(`Duplicate section ID "${secId}".`, { file: secRel, line: 2, rule: 'duplicate-section-id' });
            continue;
          }

          let levelInt;
          try {
            levelInt = parseLevelInt(fm.level, { file: secRel, line: 2 });
          } catch (err) {
            addError(err.message, { file: secRel, line: 2, rule: err.rule });
            continue;
          }

          // Incremental cache lookup for untouched sections when --only is used or unchanged
          const useCache = Boolean(cacheDir) && (!onlySet || !onlySet.has(artId));
          const cacheKey = sha256Text(`${RENDERER_VERSION}|${secRel}|${secRaw}`);
          const cacheFile = cacheDir ? path.join(cacheDir, `${cacheKey}.json`) : null;

          let rendered = null;
          if (useCache && cacheFile && existsSync(cacheFile) && !secRaw.includes('{{code:') && !secRaw.includes('{{trace:') && !secRaw.includes('{{frames:') && !secRaw.includes('![')) {
            try {
              rendered = JSON.parse(readFileSync(cacheFile, 'utf8'));
            } catch {
              rendered = null;
            }
          }

          if (!rendered) {
            try {
              const resolvers = makeResolvers(artId, artDir, secId);
              rendered = renderLearnMarkdown(parsedFm.body, {
                file: secRel,
                lineOffset: parsedFm.bodyLineOffset,
                allowH2: false,
                ...resolvers
              });
              if (cacheFile && !secRaw.includes('{{code:') && !secRaw.includes('{{trace:') && !secRaw.includes('{{frames:') && !secRaw.includes('![')) {
                writeFileSync(cacheFile, JSON.stringify(rendered), 'utf8');
              }
            } catch (err) {
              if (err instanceof LearnFormatError) {
                addError(err.message, { file: err.file || secRel, line: err.line, col: err.col, rule: err.rule });
              } else {
                addError(err.message, { file: secRel, line: 1, rule: 'format' });
              }
              continue;
            }
          }

          const secPrereqs = Array.isArray(fm.prereqs) ? fm.prereqs.map(parsePrereqEntry) : [];
          const cues = Array.isArray(fm.cues) ? fm.cues.map(String) : [];
          const secObj = {
            id: secId,
            articleId: artId,
            ord: sIdx + 1,
            title: String(fm.title),
            level: levelInt,
            hard: Boolean(fm.hard),
            prereqs: secPrereqs,
            cues,
            html: rendered.html,
            toc: rendered.toc,
            headings: rendered.headings,
            wordCount: rendered.wordCount,
            readMinutes: rendered.readMinutes,
            searchText: rendered.searchText,
            internalLinks: rendered.internalLinks,
            bookLinks: rendered.bookLinks,
            deferredLinks: rendered.deferredLinks,
            file: secRel
          };

          allSectionsById.set(secId, secObj);
          artSections.push(secObj);
          sections.push(secObj);
          targetRegistry.set(secId, { id: secId, kind: 'section', title: secObj.title, level: secObj.level });
        }

        // Apply optional article.json sectionOrder
        if (Array.isArray(meta.sectionOrder) && meta.sectionOrder.length > 0) {
          const orderIdx = new Map(meta.sectionOrder.map((id, idx) => [id, idx]));
          artSections.sort((a, b) => (orderIdx.get(a.id) ?? 999) - (orderIdx.get(b.id) ?? 999));
          artSections.forEach((s, idx) => { s.ord = idx + 1; });
        }

        const levels = artSections.map((s) => s.level);
        const levelMin = levels.length ? Math.min(...levels) : 0;
        const levelMax = levels.length ? Math.max(...levels) : 0;
        const totalWords = frameWords + artSections.reduce((acc, s) => acc + s.wordCount, 0);
        const totalMinutes = frameMinutes + artSections.reduce((acc, s) => acc + s.readMinutes, 0);

        const artObj = {
          id: artId,
          domain: artId.split('-')[0],
          title: String(meta.title || artId),
          aliases: Array.isArray(meta.aliases) ? meta.aliases.map(String) : [],
          summaryLine: String(meta.summaryLine || ''),
          status: meta.status,
          version: Number(meta.version || 1),
          updated: String(meta.updated || ''),
          hard: Boolean(meta.hard),
          levelMin,
          levelMax,
          prereqs: Array.isArray(meta.prereqs) ? meta.prereqs.map(parsePrereqEntry) : [],
          cfTags: Array.isArray(meta.cfTags) ? meta.cfTags.map(String) : [],
          ladderBlocks: Array.isArray(meta.ladderBlocks) ? meta.ladderBlocks.map(Number) : [],
          modules: Array.isArray(meta.modules) ? meta.modules.map(String) : [],
          sources: Array.isArray(meta.sources) ? meta.sources : [],
          exercises: Array.isArray(meta.exercises) ? meta.exercises : [],
          practice: Array.isArray(meta.practice) ? meta.practice : [],
          external: Array.isArray(meta.external) ? meta.external : [],
          related: Array.isArray(meta.related) ? meta.related.map(String) : [],
          frameHtml,
          frameSearchText: frameSearchChunks.join(' · ').trim(),
          sectionTitles: artSections.map((s) => s.title),
          frameDeferredLinks,
          frameInternalLinks,
          frameBookLinks,
          bookshelfHtml: buildBookshelfHtml(meta, booksByCode),
          externalHtml: buildExternalHtml(meta),
          wordCount: totalWords,
          readMinutes: Math.max(1, totalMinutes),
          sortKey: ++sortKey,
          file: artJsonRel
        };

        allArticlesById.set(artId, artObj);
        articles.push(artObj);
        targetRegistry.set(artId, { id: artId, kind: 'article', title: artObj.title, level: artObj.levelMin });
        targetRegistry.set(`${artId}.frame`, { id: `${artId}.frame`, kind: 'article', title: artObj.title, level: artObj.levelMin });
      }
    }
  }

  // 3. Discover & compile Reference Shelves (learn/shelves/REF-NN-slug/)
  const shelves = [];
  const shelfCards = [];
  const shelvesRoot = path.join(learnDir, 'shelves');
  if (existsSync(shelvesRoot)) {
    const shelfDirs = readdirSync(shelvesRoot, { withFileTypes: true })
      .filter((d) => d.isDirectory())
      .map((d) => d.name)
      .sort();

    for (const sFolder of shelfDirs) {
      const sDir = path.join(shelvesRoot, sFolder);
      const sJsonPath = path.join(sDir, 'shelf.json');
      if (!existsSync(sJsonPath)) continue;
      const sJsonRel = relPosix(learnDir, sJsonPath);
      const sJsonRaw = readFileSync(sJsonPath, 'utf8');
      recordInputHash(sJsonRel, sJsonRaw);
      const sMeta = JSON.parse(sJsonRaw);
      if (!SHELF_ID_RE.test(String(sMeta.id || ''))) {
        addError(`Invalid shelf ID "${sMeta.id}".`, { file: sJsonRel, line: 1, rule: 'invalid-id' });
        continue;
      }
      const shelfObj = {
        id: sMeta.id,
        title: String(sMeta.title || sMeta.id),
        contestPath: sMeta.contestPath !== false,
        ord: Number(sMeta.order ?? sMeta.ord ?? shelves.length + 1)
      };
      shelves.push(shelfObj);
      targetRegistry.set(shelfObj.id, { id: shelfObj.id, kind: 'shelf', title: shelfObj.title, level: null });

      const cardFiles = readdirSync(sDir)
        .filter((f) => /^\d{3}-.*\.md$/i.test(f))
        .sort((a, b) => a.localeCompare(b, undefined, { numeric: true }));

      for (let cIdx = 0; cIdx < cardFiles.length; cIdx++) {
        const cPath = path.join(sDir, cardFiles[cIdx]);
        const cRel = relPosix(learnDir, cPath);
        const cRaw = readFileSync(cPath, 'utf8');
        recordInputHash(cRel, cRaw);

        let parsed;
        try {
          parsed = parseFrontMatter(cRaw, { file: cRel, allowedKeys: CARD_FM_KEYS, requiredKeys: ['id', 'title'] });
        } catch (err) {
          addError(err.message, { file: err.file || cRel, line: err.line || 1, rule: err.rule || 'front-matter' });
          continue;
        }
        const fm = parsed.frontMatter;
        const cardId = String(fm.id);
        if (!CARD_ID_RE.test(cardId) || !cardId.startsWith(`${shelfObj.id}.`)) {
          addError(`Invalid shelf card ID "${cardId}".`, { file: cRel, line: 2, rule: 'invalid-id' });
          continue;
        }
        let levelInt = null;
        if (fm.level !== undefined && fm.level !== '') {
          try { levelInt = parseLevelInt(fm.level, { file: cRel, line: 2 }); } catch (err) {
            addError(err.message, { file: cRel, line: 2, rule: err.rule });
          }
        }
        const pFrom = Array.isArray(fm.pages) ? Number(fm.pages[0]) : null;
        const pTo = Array.isArray(fm.pages) ? Number(fm.pages[1] ?? fm.pages[0]) : null;
        if (fm.book) validateBookRef(String(fm.book), pFrom, pTo, null, { file: cRel, line: 2 });

        let rendered;
        try {
          const resolvers = makeResolvers(shelfObj.id, sDir, cardId);
          rendered = renderLearnMarkdown(parsed.body, {
            file: cRel,
            lineOffset: parsed.bodyLineOffset,
            allowH2: false,
            ...resolvers
          });
        } catch (err) {
          addError(err.message, { file: err.file || cRel, line: err.line || 1, rule: err.rule || 'format' });
          continue;
        }

        const cardObj = {
          id: cardId,
          shelfId: shelfObj.id,
          contestPath: shelfObj.contestPath,
          ord: cIdx + 1,
          title: String(fm.title),
          level: levelInt,
          bookCode: fm.book ? String(fm.book) : null,
          pageFrom: pFrom,
          pageTo: pTo,
          html: rendered.html,
          headings: rendered.headings,
          cues: Array.isArray(fm.cues) ? fm.cues.map(String) : [],
          wordCount: rendered.wordCount,
          searchText: rendered.searchText,
          internalLinks: rendered.internalLinks,
          bookLinks: rendered.bookLinks,
          deferredLinks: rendered.deferredLinks,
          file: cRel
        };
        shelfCards.push(cardObj);
        targetRegistry.set(cardId, { id: cardId, kind: 'card', title: cardObj.title, level: cardObj.level });
      }
    }
  }

  // Register standard Index pages so [[IDX-*]] links resolve
  const indexPageMeta = [
    ['IDX-constraints', 'Constraint → Technique Table'],
    ['IDX-symptoms', 'Symptom & Pattern Index'],
    ['IDX-stuck', 'When You Are Stuck — Method'],
    ['IDX-cf-tags', 'Index by Codeforces Tag'],
    ['IDX-cses', 'Index by CSES Section'],
    ['IDX-acl', 'Index by AtCoder Library Module']
  ];
  for (let lv = 0; lv <= 8; lv++) indexPageMeta.push([`IDX-L${lv}`, `Level L${lv} Checklist`]);
  for (const [id, title] of indexPageMeta) {
    targetRegistry.set(id, { id, kind: 'index', title, level: null });
  }

  // 4. Load index data (constraints.json, symptoms.json, stuck-ladder.md, checklists/L*.json, synonyms.json)
  const indexDir = path.join(learnDir, 'index');
  let constraintsRows = [];
  let symptomsRows = [];
  const checklistRows = [];
  const indexPages = [];
  const synonymsList = [...DEFAULT_SYNONYMS];

  const resolveTargetWithRedirect = (rawId) => {
    let cur = String(rawId || '').trim();
    const seen = new Set();
    while (redirects[cur] && !seen.has(cur)) {
      seen.add(cur);
      cur = redirects[cur];
    }
    return targetRegistry.get(cur) || null;
  };

  if (existsSync(indexDir)) {
    const cPath = path.join(indexDir, 'constraints.json');
    if (existsSync(cPath)) {
      const raw = readFileSync(cPath, 'utf8');
      recordInputHash('index/constraints.json', raw);
      const parsed = JSON.parse(raw);
      const renderConstraintMath = (rawExpr) => {
        const s = String(rawExpr || '').trim();
        if (!s) return '';
        // If already wrapped in $...$, render directly; otherwise convert common ASCII math shorthand to TeX
        const stripped = s.startsWith('$') && s.endsWith('$') && s.length > 2 ? s.slice(1, -1).trim() : null;
        const tex = stripped ?? s
          .replace(/<=/g, '\\le ')
          .replace(/>=/g, '\\ge ')
          .replace(/≤/g, '\\le ')
          .replace(/≥/g, '\\ge ')
          .replace(/·/g, ' \\cdot ')
          .replace(/\*/g, ' \\cdot ')
          .replace(/\b(\d+)e(\d+)\b/gi, (_, coef, exp) => (coef === '1' ? `10^{${exp}}` : `${coef} \\cdot 10^{${exp}}`))
          .replace(/\blog\b/g, '\\log ')
          .replace(/\bsqrt\(([^)]+)\)/g, '\\sqrt{$1}');
        try {
          return texToMathML(tex, { display: false });
        } catch {
          return escHtml(s);
        }
      };
      constraintsRows = parsed.map((row, idx) => {
        const targets = (row.techniques || []).map((t) => {
          const res = resolveTargetWithRedirect(t);
          if (!res) addError(`Unknown target "${t}" in constraints.json.`, { file: 'index/constraints.json', line: idx + 1, rule: 'unknown-link' });
          return res ? res.id : t;
        });
        const bound = String(row.bound || '');
        const complexity = String(row.complexity || '');
        return {
          ord: idx + 1,
          bound,
          complexity,
          boundHtml: renderConstraintMath(bound),
          complexityHtml: renderConstraintMath(complexity),
          targets,
          sources: row.sources || []
        };
      });
    }

    const sPath = path.join(indexDir, 'symptoms.json');
    if (existsSync(sPath)) {
      const raw = readFileSync(sPath, 'utf8');
      recordInputHash('index/symptoms.json', raw);
      const parsed = JSON.parse(raw);
      symptomsRows = parsed.map((row, idx) => {
        const targets = (row.targets || []).map((t) => {
          const res = resolveTargetWithRedirect(t);
          if (!res) addError(`Unknown target "${t}" in symptoms.json.`, { file: 'index/symptoms.json', line: idx + 1, rule: 'unknown-link' });
          return res ? res.id : t;
        });
        return { ord: idx + 1, phrase: String(row.phrase || ''), targets };
      });
    }

    const synPath = path.join(indexDir, 'synonyms.json');
    if (existsSync(synPath)) {
      const raw = readFileSync(synPath, 'utf8');
      recordInputHash('index/synonyms.json', raw);
      const parsed = JSON.parse(raw);
      if (Array.isArray(parsed)) {
        for (const pair of parsed) {
          if (Array.isArray(pair) && pair.length >= 2) synonymsList.push([String(pair[0]), String(pair[1])]);
        }
      } else if (parsed && typeof parsed === 'object') {
        for (const [k, v] of Object.entries(parsed)) {
          synonymsList.push([String(k), Array.isArray(v) ? v.join(' ') : String(v)]);
        }
      }
    }

    const stuckPath = path.join(indexDir, 'stuck-ladder.md');
    if (existsSync(stuckPath)) {
      const raw = readFileSync(stuckPath, 'utf8');
      recordInputHash('index/stuck-ladder.md', raw);
      try {
        const rendered = renderLearnMarkdown(raw, { file: 'index/stuck-ladder.md', allowH2: true });
        indexPages.push({ id: 'IDX-stuck', title: 'When You Are Stuck — Method', html: rendered.html, deferredLinks: rendered.deferredLinks, bookLinks: rendered.bookLinks });
      } catch (err) {
        addError(err.message, { file: 'index/stuck-ladder.md', line: err.line || 1, rule: err.rule || 'format' });
      }
    }

    const chkDir = path.join(indexDir, 'checklists');
    if (existsSync(chkDir)) {
      for (let lv = 0; lv <= 8; lv++) {
        const lp = path.join(chkDir, `L${lv}.json`);
        if (!existsSync(lp)) continue;
        const raw = readFileSync(lp, 'utf8');
        recordInputHash(`index/checklists/L${lv}.json`, raw);
        const list = JSON.parse(raw);
        list.forEach((item, idx) => {
          const res = resolveTargetWithRedirect(item.section);
          if (!res) {
            addError(`Unknown checklist target "${item.section}" in L${lv}.json.`, { file: `index/checklists/L${lv}.json`, line: idx + 1, rule: 'unknown-link' });
          }
          checklistRows.push({ level: lv, ord: idx + 1, targetId: res ? res.id : String(item.section), text: String(item.text || '') });
        });
      }
    }
  }

  // 5. Pass-2 Link Resolution & Validation (internal [[...]] and book [[book:...]])
  const finalizeDeferredLinks = (html, deferredLinks, bookLinks) => {
    let out = html;
    for (const dl of deferredLinks) {
      const target = resolveTargetWithRedirect(dl.target);
      if (!target) {
        addError(`Unknown internal link target "[[${dl.target}]]".`, { file: dl.file, line: dl.line, rule: 'unknown-link' });
        continue;
      }
      const label = dl.label || target.title;
      const lvlAttr = target.level !== null && target.level !== undefined ? ` data-level="${target.level}"` : '';
      const anchor = `<a class="learn-link" href="#" data-learn-target="${escHtml(target.id)}"${lvlAttr}>${escHtml(label)}</a>`;
      out = out.replace(dl.token, anchor);
    }
    for (const bl of bookLinks) {
      validateBookRef(bl.book, bl.page, bl.page, bl.chapter, { file: bl.file, line: bl.line });
    }
    return out;
  };

  for (const art of articles) {
    art.frameHtml = finalizeDeferredLinks(art.frameHtml, art.frameDeferredLinks, art.frameBookLinks);
    for (const relId of art.related) {
      if (!resolveTargetWithRedirect(relId)) {
        addError(`Unknown related target "${relId}" in article ${art.id}.`, { file: art.file, line: 1, rule: 'unknown-link' });
      }
    }
  }
  for (const sec of sections) {
    sec.html = finalizeDeferredLinks(sec.html, sec.deferredLinks, sec.bookLinks);
  }
  for (const card of shelfCards) {
    card.html = finalizeDeferredLinks(card.html, card.deferredLinks, card.bookLinks);
  }
  for (const ip of indexPages) {
    ip.html = finalizeDeferredLinks(ip.html, ip.deferredLinks || [], ip.bookLinks || []);
  }

  // 6. Validate Prerequisite Graph (§8.2 step 8): no cycles, no level regressions, reachability from L0
  const prereqEdges = []; // { fromId (dependent), toId (prereq) }
  const prereqAdj = new Map(); // node -> prereqIds[]
  const unlockAdj = new Map(); // prereqId -> dependentIds[]

  const getNodeLevel = (id) => {
    if (allSectionsById.has(id)) return allSectionsById.get(id).level;
    if (allArticlesById.has(id)) return allArticlesById.get(id).levelMin;
    return null;
  };

  const registerPrereq = (fromId, fromLevel, prEntry, file) => {
    const resolved = resolveTargetWithRedirect(prEntry.id);
    if (!resolved) {
      addError(`Unknown prerequisite "${prEntry.id}" referenced by ${fromId}.`, { file, line: 1, rule: 'unknown-link' });
      return;
    }
    const toId = resolved.id;
    const toLevel = getNodeLevel(toId);
    if (!prEntry.forward && fromLevel !== null && toLevel !== null && toLevel > fromLevel) {
      addError(`Level regression: ${fromId} (L${fromLevel}) depends on higher-level ${toId} (L${toLevel}) without "(forward)".`, {
        file, line: 1, rule: 'level-regression'
      });
    }
    prereqEdges.push({ fromId, toId });
    if (!prereqAdj.has(fromId)) prereqAdj.set(fromId, []);
    prereqAdj.get(fromId).push(toId);
    if (!unlockAdj.has(toId)) unlockAdj.set(toId, []);
    unlockAdj.get(toId).push(fromId);
  };

  for (const art of articles) {
    for (const pr of art.prereqs) registerPrereq(art.id, art.levelMin, pr, art.file);
  }
  for (const sec of sections) {
    for (const pr of sec.prereqs) registerPrereq(sec.id, sec.level, pr, sec.file);
  }

  // Cycle detection via 3-color DFS
  const color = new Map(); // 0=unvisited, 1=visiting, 2=done
  const dfsCycle = (node, stack) => {
    color.set(node, 1);
    for (const nxt of (prereqAdj.get(node) || [])) {
      const c = color.get(nxt) || 0;
      if (c === 1) {
        const cyclePath = [...stack.slice(stack.indexOf(nxt)), nxt].join(' -> ');
        const file = allSectionsById.get(node)?.file || allArticlesById.get(node)?.file || '';
        addError(`Prerequisite cycle detected: ${cyclePath}.`, { file, line: 1, rule: 'prereq-cycle' });
        return;
      }
      if (c === 0) dfsCycle(nxt, [...stack, nxt]);
    }
    color.set(node, 2);
  };
  for (const node of prereqAdj.keys()) {
    if ((color.get(node) || 0) === 0) dfsCycle(node, [node]);
  }

  // Reachability from L0 (every published article reachable from L0 articles/sections)
  const reachable = new Set();
  const queue = [];
  const enqueueNode = (id) => {
    if (!reachable.has(id)) {
      reachable.add(id);
      queue.push(id);
    }
  };
  for (const art of articles) {
    if (art.levelMin === 0) enqueueNode(art.id);
  }
  for (const sec of sections) {
    if (sec.level === 0) enqueueNode(sec.id);
  }
  // Link articles <-> their sections for reachability traversal
  const sectionsByArticle = new Map();
  for (const sec of sections) {
    if (!sectionsByArticle.has(sec.articleId)) sectionsByArticle.set(sec.articleId, []);
    sectionsByArticle.get(sec.articleId).push(sec.id);
  }
  while (queue.length > 0) {
    const cur = queue.shift();
    if (allArticlesById.has(cur)) {
      for (const sid of (sectionsByArticle.get(cur) || [])) enqueueNode(sid);
    }
    if (allSectionsById.has(cur)) {
      enqueueNode(allSectionsById.get(cur).articleId);
    }
    for (const dep of (unlockAdj.get(cur) || [])) {
      enqueueNode(dep);
    }
  }
  if (articles.some((a) => a.levelMin === 0)) {
    for (const art of articles) {
      if (art.status !== 'draft' && !reachable.has(art.id)) {
        addError(`Published article ${art.id} (L${art.levelMin}) is not reachable from L0 via prerequisites.`, {
          file: art.file, line: 1, rule: 'unreachable-article'
        });
      }
    }
  }

  // 7. Coverage Matrices (§8.2 step 9)
  const cov = evaluateCoverage({
    learnDir,
    strict,
    resolveTarget: resolveTargetWithRedirect,
    booksByCode,
    ladderData,
    validModuleIds,
    articlesList: articles
  });
  errors.push(...cov.errors);
  warnings.push(...cov.warnings);

  if (catalogDb) catalogDb.close();

  // Compute deterministic content hash
  inputHashes.sort();
  const contentHash = sha256Text(`${LEARN_SCHEMA_VERSION}|${RENDERER_VERSION}|${strict ? 'strict' : 'draft'}|${inputHashes.join('\n')}`);

  const counts = {
    books: booksList.length,
    articles: articles.length,
    sections: sections.length,
    shelves: shelves.length,
    shelfCards: shelfCards.length,
    codeFiles: codeFilesMap.size,
    words: articles.reduce((a, x) => a + x.wordCount, 0) + shelfCards.reduce((a, x) => a + x.wordCount, 0),
    warnings: warnings.length,
    errors: errors.length
  };

  const report = {
    ok: errors.length === 0,
    mode: strict ? 'strict' : 'draft',
    builtAt: new Date().toISOString(),
    durationMs: Date.now() - startedAt,
    contentHash,
    counts,
    coverage: cov.report,
    warnings,
    errors
  };

  if (reportPath) {
    mkdirSync(path.dirname(reportPath), { recursive: true });
    writeFileSync(reportPath, JSON.stringify(report, null, 2) + '\n', 'utf8');
  }

  if (errors.length > 0) {
    return report;
  }

  // 8. Atomic SQLite DB Write (§8.2 step 10)
  mkdirSync(path.dirname(outPath), { recursive: true });
  const tmpPath = `${outPath}.tmp.${process.pid}`;
  if (existsSync(tmpPath)) unlinkSync(tmpPath);

  const db = new DatabaseSync(tmpPath);
  try {
    db.exec('PRAGMA synchronous = OFF; PRAGMA journal_mode = MEMORY;');
    createLearnDbSchema(db);

    db.exec('BEGIN');
    const insMeta = db.prepare('INSERT INTO meta (key, value) VALUES (?, ?)');
    insMeta.run('schema_version', String(LEARN_SCHEMA_VERSION));
    insMeta.run('built_at', report.builtAt);
    insMeta.run('build_mode', report.mode);
    insMeta.run('content_hash', contentHash);
    insMeta.run('renderer_version', String(RENDERER_VERSION));
    insMeta.run('counts_json', JSON.stringify(counts));

    const insBook = db.prepare(`
      INSERT INTO books (code, title, file, kind, page_count, page_offset, bytes, sha256, licence, reuse, level_min, level_max, epub_toc_json)
      VALUES (?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?)
    `);
    for (const b of booksList) {
      insBook.run(
        b.code, b.title, b.file, b.kind,
        b.pageCount ?? null, b.pageOffset ?? null, b.bytes ?? null, b.sha256 ?? null,
        b.licence || 'copyrighted', b.reuse || 'own-words',
        Array.isArray(b.levels) ? b.levels[0] : null,
        Array.isArray(b.levels) ? (b.levels[1] ?? b.levels[0]) : null,
        b.epubToc ? JSON.stringify(b.epubToc) : null
      );
    }

    const insArt = db.prepare(`
      INSERT INTO articles (id, domain, title, aliases_json, summary_line, status, version, updated, hard, level_min, level_max, frame_html, bookshelf_html, external_html, word_count, read_minutes, sort_key)
      VALUES (?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?)
    `);
    const insRel = db.prepare('INSERT INTO related (article_id, related_id, ord) VALUES (?, ?, ?)');
    const insSrc = db.prepare('INSERT INTO sources (article_id, ord, book_code, section_title, page_from, page_to, chapter, role, note) VALUES (?, ?, ?, ?, ?, ?, ?, ?, ?)');
    const insEx = db.prepare('INSERT INTO exercises (article_id, book_code, ref, page) VALUES (?, ?, ?, ?)');
    const insPrac = db.prepare('INSERT OR IGNORE INTO practice (article_id, ord, problem_id) VALUES (?, ?, ?)');
    const insExt = db.prepare('INSERT INTO external_refs (article_id, ord, title, url) VALUES (?, ?, ?, ?)');
    const insSyn = db.prepare('INSERT INTO synonyms (term, expands_to) VALUES (?, ?)');

    for (const art of articles) {
      insArt.run(
        art.id, art.domain, art.title, JSON.stringify(art.aliases), art.summaryLine, art.status,
        art.version, art.updated, art.hard ? 1 : 0, art.levelMin, art.levelMax,
        art.frameHtml, art.bookshelfHtml, art.externalHtml, art.wordCount, art.readMinutes, art.sortKey
      );
      art.related.forEach((rid, idx) => insRel.run(art.id, rid, idx + 1));
      art.sources.forEach((s, idx) => {
        const pFrom = Array.isArray(s.pages) ? s.pages[0] : null;
        const pTo = Array.isArray(s.pages) ? (s.pages[1] ?? s.pages[0]) : null;
        insSrc.run(art.id, idx + 1, s.book, s.section || '', pFrom, pTo, s.chapter || null, s.role === 'required' ? 'required' : 'also', s.note || '');
      });
      art.exercises.forEach((ex) => insEx.run(art.id, ex.book, ex.ref || '', ex.page ?? null));
      art.practice.forEach((pr, idx) => insPrac.run(art.id, pr.order ?? idx + 1, pr.id));
      art.external.forEach((ex, idx) => insExt.run(art.id, idx + 1, ex.title || ex.url, ex.url));
      for (const alias of art.aliases) {
        if (alias.trim()) insSyn.run(alias.trim().toLowerCase(), art.title.toLowerCase());
      }
    }

    const insSec = db.prepare(`
      INSERT INTO sections (id, article_id, ord, title, level, hard, html, toc_json, cues_json, word_count, read_minutes)
      VALUES (?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?)
    `);
    const insFts = db.prepare(`
      INSERT INTO learn_fts (doc_id, kind, article_id, level, contest_path, status, title, aliases, headings, cues, body)
      VALUES (?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?)
    `);

    // G9: Index articles themselves (kind='article') so article title matches rank first
    for (const art of articles) {
      insFts.run(
        art.id, 'article', art.id, art.levelMin, 1, art.status,
        art.title,
        art.aliases.join(' '),
        (art.sectionTitles || []).join(' · '),
        (art.cfTags || []).join(' '),
        [art.summaryLine, art.frameSearchText].filter(Boolean).join(' · ')
      );
    }

    for (const sec of sections) {
      const art = allArticlesById.get(sec.articleId);
      insSec.run(
        sec.id, sec.articleId, sec.ord, sec.title, sec.level, sec.hard ? 1 : 0,
        sec.html, JSON.stringify(sec.toc), JSON.stringify(sec.cues), sec.wordCount, sec.readMinutes
      );
      insFts.run(
        sec.id, 'section', sec.articleId, sec.level, 1, art.status,
        `${sec.title} — ${art.title}`,
        art.aliases.join(' '),
        sec.headings.join(' · '),
        sec.cues.join(' · '),
        sec.searchText
      );
    }

    const insPrereq = db.prepare('INSERT OR IGNORE INTO prereqs (from_id, to_id) VALUES (?, ?)');
    for (const e of prereqEdges) insPrereq.run(e.fromId, e.toId);

    const insShelf = db.prepare('INSERT INTO shelves (id, title, contest_path, ord) VALUES (?, ?, ?, ?)');
    for (const sh of shelves) insShelf.run(sh.id, sh.title, sh.contestPath ? 1 : 0, sh.ord);

    const insCard = db.prepare(`
      INSERT INTO shelf_cards (id, shelf_id, ord, title, level, book_code, page_from, page_to, html, word_count)
      VALUES (?, ?, ?, ?, ?, ?, ?, ?, ?, ?)
    `);
    for (const c of shelfCards) {
      insCard.run(c.id, c.shelfId, c.ord, c.title, c.level, c.bookCode, c.pageFrom, c.pageTo, c.html, c.wordCount);
      insFts.run(
        c.id, 'card', c.shelfId, c.level ?? 0, c.contestPath ? 1 : 0, 'done',
        c.title, '', c.headings.join(' '), c.cues.join(' '), c.searchText
      );
    }

    const insLadderLink = db.prepare('INSERT INTO ladder_links (day, section_ids_json) VALUES (?, ?)');
    for (const [day, ids] of cov.ladderLinks.entries()) insLadderLink.run(day, JSON.stringify(ids));

    const insModLink = db.prepare('INSERT INTO module_links (module_id, target_id, ord) VALUES (?, ?, ?)');
    for (const m of cov.moduleLinks) insModLink.run(m.moduleId, m.targetId, m.ord);

    const insTag = db.prepare('INSERT INTO tag_map (cf_tag, target_id, ord) VALUES (?, ?, ?)');
    for (const t of cov.tagMap) insTag.run(t.cfTag, t.targetId, t.ord);

    const insCses = db.prepare('INSERT INTO cses_map (cses_section, target_id, ord) VALUES (?, ?, ?)');
    for (const c of cov.csesMap) insCses.run(c.csesSection, c.targetId, c.ord);

    const insAcl = db.prepare('INSERT INTO acl_map (acl_module, target_id, ord) VALUES (?, ?, ?)');
    for (const a of cov.aclMap) insAcl.run(a.aclModule, a.targetId, a.ord);

    const insCon = db.prepare('INSERT INTO constraints_table (ord, bound, complexity, bound_html, complexity_html, targets_json, sources_json) VALUES (?, ?, ?, ?, ?, ?, ?)');
    for (const c of constraintsRows) insCon.run(c.ord, c.bound, c.complexity, c.boundHtml, c.complexityHtml, JSON.stringify(c.targets), JSON.stringify(c.sources));

    const insSym = db.prepare('INSERT INTO symptoms (ord, phrase, targets_json) VALUES (?, ?, ?)');
    for (const s of symptomsRows) insSym.run(s.ord, s.phrase, JSON.stringify(s.targets));

    const insChk = db.prepare('INSERT INTO checklists (level, ord, target_id, text) VALUES (?, ?, ?, ?)');
    for (const ch of checklistRows) insChk.run(ch.level, ch.ord, ch.targetId, ch.text);

    const insIdxPage = db.prepare('INSERT INTO index_pages (id, title, html) VALUES (?, ?, ?)');
    for (const ip of indexPages) insIdxPage.run(ip.id, ip.title, ip.html);

    const insRedir = db.prepare('INSERT INTO redirects (old_id, new_id) VALUES (?, ?)');
    for (const [oldId, newId] of Object.entries(redirects)) insRedir.run(oldId, String(newId));

    for (const [term, exp] of synonymsList) insSyn.run(term.toLowerCase(), exp.toLowerCase());

    const insCode = db.prepare(`
      INSERT INTO code_files (path, article_id, kind, sha256, stress_result, stress_tests, tested_at, source)
      VALUES (?, ?, ?, ?, ?, ?, ?, ?)
    `);
    for (const cf of codeFilesMap.values()) {
      insCode.run(cf.path, cf.articleId, cf.kind, cf.sha256, cf.stressResult, cf.stressTests, cf.testedAt, cf.source);
    }

    db.exec('COMMIT');
    db.exec('ANALYZE;');
    db.exec('VACUUM;');
  } finally {
    db.close();
  }

  const nextPath = `${outPath}.next`;
  try {
    renameSync(tmpPath, outPath);
    if (existsSync(nextPath)) unlinkSync(nextPath);
  } catch (err) {
    // Windows cannot replace a file that a running app has open. The app swaps it in itself (LearnStore).
    if (!['EPERM', 'EBUSY', 'EACCES'].includes(err.code)) throw err;
    renameSync(tmpPath, nextPath);
    report.waiting = nextPath;
  }
  return report;
}

if (process.argv[1] && path.resolve(process.argv[1]) === fileURLToPath(import.meta.url)) {
  const args = process.argv.slice(2);
  let strict = false;
  let onlyIds = null;
  let learnDir = path.join(ROOT, 'learn');
  let outPath = path.join(ROOT, 'data', 'learn.db');
  let reportPath = null;

  for (let i = 0; i < args.length; i++) {
    if (args[i] === '--strict') strict = true;
    else if (args[i] === '--draft') strict = false;
    else if (args[i] === '--only' && args[i + 1]) onlyIds = args[++i].split(',').map((s) => s.trim()).filter(Boolean);
    else if (args[i] === '--learn-dir' && args[i + 1]) learnDir = path.resolve(args[++i]);
    else if (args[i] === '--out' && args[i + 1]) outPath = path.resolve(args[++i]);
    else if (args[i] === '--report' && args[i + 1]) reportPath = path.resolve(args[++i]);
  }

  const report = buildLearn({ learnDir, outPath, strict, onlyIds, reportPath });
  console.log(`Learn build (${report.mode}) finished in ${report.durationMs} ms · hash=${report.contentHash.slice(0, 12)}`);
  console.log(`  Articles: ${report.counts.articles} · Sections: ${report.counts.sections} · Shelves: ${report.counts.shelves} (${report.counts.shelfCards} cards) · Words: ${report.counts.words}`);
  if (report.waiting) console.log(`  Summit is open: the new library waits in ${report.waiting} and the app loads it on the next visit to Learn.`);
  if (report.warnings.length > 0) {
    console.log(`  Warnings (${report.warnings.length}):`);
    for (const w of report.warnings.slice(0, 15)) console.log(`    [WARN ${w.rule}] ${w.file}:${w.line} ${w.message}`);
  }
  if (report.errors.length > 0) {
    console.error(`  Errors (${report.errors.length}):`);
    for (const e of report.errors) console.error(`    [ERR ${e.rule}] ${e.file}:${e.line} ${e.message}`);
    process.exit(1);
  }
}

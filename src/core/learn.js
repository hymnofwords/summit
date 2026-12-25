/**
 * Runtime read-only Learn query module (LEARN-ARCHITECTURE §10).
 * Opens data/learn.db read-only, hot-reloads on mtime change (at most once/sec),
 * validates schema version, and enforces no-silent-disclosure invariants.
 */

import { existsSync, readFileSync, renameSync, statSync } from 'node:fs';
import path from 'node:path';
import { fileURLToPath } from 'node:url';
import { DatabaseSync } from 'node:sqlite';

const __dirname = path.dirname(fileURLToPath(import.meta.url));
export const DEFAULT_LEARN_DB = path.resolve(__dirname, '../../data/learn.db');
const LOCAL_BOOKS_JSON = path.resolve(__dirname, '../../learn/books.json');
export const DEFAULT_BOOKS_JSON = existsSync(LOCAL_BOOKS_JSON)
  ? LOCAL_BOOKS_JSON
  : path.resolve(__dirname, '../../learn/books.public.json');
export const SUPPORTED_LEARN_SCHEMA_VERSION = 1;

export const ARTICLE_ID_RE = /^(LNG|CPX|MTH|SRC|SRT|GRD|DS|BITS|DP|GR|TR|NT|CMB|PRB|GAM|STR|GEO|ALG|ADH|CON|RARE|ARC|OS|NET|DIS|DB|SE|PL|CMP|TOC|AI|GFX|SEC|CRY|SYM|HSH|PUB|KEY|ADV)-\d{2}$/;
export const SECTION_ID_RE = /^(LNG|CPX|MTH|SRC|SRT|GRD|DS|BITS|DP|GR|TR|NT|CMB|PRB|GAM|STR|GEO|ALG|ADH|CON|RARE|ARC|OS|NET|DIS|DB|SE|PL|CMP|TOC|AI|GFX|SEC|CRY|SYM|HSH|PUB|KEY|ADV)-\d{2}\.\d{2}$/;
export const SHELF_ID_RE = /^REF-\d{2}$/;
export const CARD_ID_RE = /^REF-\d{2}\.\d{3}$/;
export const BOOK_CODE_RE = /^[A-Z0-9-]{2,12}$/;

const DOMAIN_NAMES = {
  LNG: 'C++ Language & Tools',
  CPX: 'Complexity & Analysis',
  MTH: 'Maths & Proof',
  SRC: 'Search & Brute Force',
  SRT: 'Sorting & Selection',
  GRD: 'Greedy',
  DS: 'Data Structures',
  BITS: 'Bits & Bitmasks',
  DP: 'Dynamic Programming',
  GR: 'Graphs',
  TR: 'Trees',
  NT: 'Number Theory',
  CMB: 'Combinatorics',
  PRB: 'Probability & Randomisation',
  GAM: 'Games',
  STR: 'Strings',
  GEO: 'Geometry',
  ALG: 'Linear Algebra & Transforms',
  ADH: 'Problem Solving & Ad Hoc',
  CON: 'Contest Craft',
  RARE: 'Rare Topics',
  ARC: 'Computer Architecture',
  OS: 'Operating Systems',
  NET: 'Computer Networks',
  DIS: 'Distributed & Parallel Systems',
  DB: 'Databases',
  SE: 'Software Engineering',
  PL: 'Programming Languages',
  CMP: 'Compilers & Interpreters',
  TOC: 'Theory of Computation',
  AI: 'Artificial Intelligence',
  GFX: 'Computer Graphics',
  SEC: 'Cybersecurity',
  CRY: 'Foundations of Cryptography',
  SYM: 'Ciphers',
  HSH: 'Hashes, MACs & Randomness',
  PUB: 'Public-Key Cryptography',
  KEY: 'Keys, Identity & Secure Systems',
  ADV: 'Advanced Protocols'
};

function escHtml(s) {
  return String(s ?? '')
    .replaceAll('&', '&amp;')
    .replaceAll('<', '&lt;')
    .replaceAll('>', '&gt;')
    .replaceAll('"', '&quot;')
    .replaceAll("'", '&#39;');
}

function safeJson(text, fallback) {
  try { return JSON.parse(text); } catch { return fallback; }
}

function sanitizeFtsTerm(raw) {
  return String(raw || '')
    .replace(/["*^():{}\[\]~\\+\-]/g, ' ')
    .replace(/\s+/g, ' ')
    .trim();
}

export class LearnStore {
  constructor(dbPath = DEFAULT_LEARN_DB) {
    this.dbPath = dbPath;
    this.db = null;
    this.mtimeMs = 0;
    this.lastStatCheck = 0;
    this.available = false;
    this.newerSchema = false;
    this.meta = {};
    this._openIfAvailable();
  }

  _openIfAvailable() {
    // A build that finished while this app had the library open waits as "<name>.next".
    const next = `${this.dbPath}.next`;
    if (this.dbPath && existsSync(next)) {
      this._closeDb();
      this.mtimeMs = 0;
      try { renameSync(next, this.dbPath); } catch { /* another window still reads the old one: try again later */ }
    }
    if (!this.dbPath || !existsSync(this.dbPath)) {
      this._closeDb();
      this.available = false;
      this.newerSchema = false;
      this.mtimeMs = 0;
      return;
    }
    try {
      const st = statSync(this.dbPath);
      if (this.db && st.mtimeMs === this.mtimeMs) return;
      this._closeDb();
      const db = new DatabaseSync(this.dbPath, { readOnly: true });
      const metaRows = db.prepare('SELECT key, value FROM meta').all();
      const meta = Object.fromEntries(metaRows.map((r) => [r.key, r.value]));
      const schemaVer = Number(meta.schema_version || 1);
      if (schemaVer > SUPPORTED_LEARN_SCHEMA_VERSION) {
        db.close();
        this.available = false;
        this.newerSchema = true;
        this.meta = meta;
        this.mtimeMs = st.mtimeMs;
        return;
      }
      this.db = db;
      this.meta = meta;
      this.mtimeMs = st.mtimeMs;
      this.available = true;
      this.newerSchema = false;
    } catch {
      this._closeDb();
      this.available = false;
    }
  }

  _closeDb() {
    if (this.db) {
      try { this.db.close(); } catch {}
      this.db = null;
    }
  }

  /**
   * Hot reload check (at most once per second, §10.2).
   */
  maybeReload() {
    const now = Date.now();
    if (now - this.lastStatCheck < 1000) return this.available;
    this.lastStatCheck = now;
    this._openIfAvailable();
    return this.available;
  }

  close() {
    this._closeDb();
  }

  resolveRedirect(id) {
    if (!this.db) return { id, redirectedFrom: null };
    let cur = String(id || '').trim();
    const orig = cur;
    const seen = new Set();
    const stmt = this.db.prepare('SELECT new_id FROM redirects WHERE old_id = ?');
    while (!seen.has(cur)) {
      seen.add(cur);
      const row = stmt.get(cur);
      if (!row) break;
      cur = row.new_id;
    }
    return { id: cur, redirectedFrom: cur !== orig ? orig : null };
  }

  overview({ includeDrafts = false } = {}) {
    this.maybeReload();
    if (!this.available) {
      return {
        available: false,
        newerSchema: this.newerSchema,
        reason: this.newerSchema
          ? 'Learn data is newer than this app.'
          : 'Learn content has not been built yet (npm run build-learn).'
      };
    }

    const statusClause = includeDrafts ? '' : `WHERE status != 'draft'`;
    const artRows = this.db.prepare(`SELECT id, domain, status, level_min, level_max FROM articles ${statusClause}`).all();
    const secRows = this.db.prepare(`
      SELECT s.id, s.article_id, s.level, a.status
      FROM sections s JOIN articles a ON a.id = s.article_id
      ${includeDrafts ? '' : `WHERE a.status != 'draft'`}
    `).all();

    const levels = [];
    for (let lv = 0; lv <= 8; lv++) {
      const aCount = artRows.filter((a) => a.level_min <= lv && a.level_max >= lv).length;
      const sCount = secRows.filter((s) => s.level === lv).length;
      levels.push({ level: lv, articles: aCount, sections: sCount });
    }

    const domMap = new Map();
    for (const a of artRows) {
      domMap.set(a.domain, (domMap.get(a.domain) || 0) + 1);
    }
    const domains = Array.from(domMap.entries())
      .sort((a, b) => a[0].localeCompare(b[0]))
      .map(([code, count]) => ({ code, name: DOMAIN_NAMES[code] || code, articles: count }));

    const shelves = this.db.prepare(`
      SELECT s.id, s.title, s.contest_path, s.ord,
             (SELECT COUNT(*) FROM shelf_cards c WHERE c.shelf_id = s.id) AS card_count
      FROM shelves s ORDER BY s.ord ASC
    `).all().map((s) => ({
      id: s.id,
      title: s.title,
      contestPath: Boolean(s.contest_path),
      ord: s.ord,
      cardCount: s.card_count
    }));

    return {
      available: true,
      newerSchema: false,
      builtAt: this.meta.built_at || null,
      buildMode: this.meta.build_mode || 'draft',
      contentHash: this.meta.content_hash || null,
      counts: safeJson(this.meta.counts_json, { articles: artRows.length, sections: secRows.length }),
      levels,
      domains,
      shelves
    };
  }

  listArticles({ level = null, maxLevel = null, domain = '', status = '', includeDrafts = false } = {}) {
    this.maybeReload();
    if (!this.available) return [];
    const where = [];
    const params = [];

    if (!includeDrafts) where.push(`status != 'draft'`);
    if (status) { where.push('status = ?'); params.push(status); }
    if (domain) { where.push('domain = ?'); params.push(String(domain).toUpperCase()); }
    if (level !== null && level !== '' && Number.isFinite(Number(level))) {
      const lv = Number(level);
      where.push('level_min <= ? AND level_max >= ?');
      params.push(lv, lv);
    } else if (maxLevel !== null && maxLevel !== '' && maxLevel !== 'all' && Number.isFinite(Number(maxLevel))) {
      where.push('level_min <= ?');
      params.push(Number(maxLevel));
    }

    const sql = `
      SELECT id, domain, title, summary_line, status, version, updated, hard, level_min, level_max, word_count, read_minutes, sort_key
      FROM articles
      ${where.length ? 'WHERE ' + where.join(' AND ') : ''}
      ORDER BY level_min ASC, sort_key ASC
    `;
    const rows = this.db.prepare(sql).all(...params);
    const secCountStmt = this.db.prepare('SELECT id, level FROM sections WHERE article_id = ? ORDER BY ord ASC');

    return rows.map((r) => {
      const secs = secCountStmt.all(r.id);
      return {
        id: r.id,
        domain: r.domain,
        domainName: DOMAIN_NAMES[r.domain] || r.domain,
        title: r.title,
        summaryLine: r.summary_line,
        status: r.status,
        version: r.version,
        updated: r.updated,
        hard: Boolean(r.hard),
        levelMin: r.level_min,
        levelMax: r.level_max,
        wordCount: r.word_count,
        minutes: r.read_minutes,
        sectionIds: secs.map((s) => s.id),
        sectionCount: secs.length
      };
    });
  }

  getArticle(rawId, { maxLevel = null, includeDrafts = false } = {}) {
    this.maybeReload();
    if (!this.available) return null;
    const { id: resolvedId, redirectedFrom } = this.resolveRedirect(rawId);
    const artId = resolvedId.replace(/\.frame$/, '');

    const row = this.db.prepare('SELECT * FROM articles WHERE id = ?').get(artId);
    if (!row) return null;
    if (!includeDrafts && row.status === 'draft') return null;

    const maxLv = (maxLevel !== null && maxLevel !== '' && maxLevel !== 'all' && Number.isFinite(Number(maxLevel)))
      ? Number(maxLevel)
      : null;

    const secs = this.db.prepare(
      'SELECT id, ord, title, level, hard, word_count, read_minutes FROM sections WHERE article_id = ? ORDER BY ord ASC'
    ).all(artId).map((s) => ({
      id: s.id,
      ord: s.ord,
      title: s.title,
      level: s.level,
      hard: Boolean(s.hard),
      wordCount: s.word_count,
      minutes: s.read_minutes,
      aboveLevel: maxLv !== null && s.level > maxLv
    }));

    const related = this.db.prepare(`
      SELECT r.related_id, a.title, a.level_min, a.summary_line, a.status
      FROM related r
      LEFT JOIN articles a ON a.id = r.related_id
      WHERE r.article_id = ?
      ORDER BY r.ord ASC
    `).all(artId)
      .filter((r) => includeDrafts || r.status !== 'draft')
      .map((r) => ({ id: r.related_id, title: r.title || r.related_id, levelMin: r.level_min ?? 0, summaryLine: r.summary_line || '' }));

    const prereqs = this.db.prepare('SELECT to_id FROM prereqs WHERE from_id = ?').all(artId).map((r) => {
      const a = this.db.prepare('SELECT id, title, level_min FROM articles WHERE id = ?').get(r.to_id);
      if (a) return { id: a.id, title: a.title, level: a.level_min, kind: 'article' };
      const s = this.db.prepare('SELECT id, title, level FROM sections WHERE id = ?').get(r.to_id);
      if (s) return { id: s.id, title: s.title, level: s.level, kind: 'section' };
      return { id: r.to_id, title: r.to_id, level: null, kind: 'unknown' };
    });

    const practiceCount = this.db.prepare('SELECT COUNT(*) AS c FROM practice WHERE article_id = ?').get(artId).c;
    const sources = this.db.prepare('SELECT * FROM sources WHERE article_id = ? ORDER BY ord ASC').all(artId);
    const exercises = this.db.prepare('SELECT * FROM exercises WHERE article_id = ?').all(artId);
    const externalRefs = this.db.prepare('SELECT title, url FROM external_refs WHERE article_id = ? ORDER BY ord ASC').all(artId);

    return {
      redirectedFrom,
      article: {
        id: row.id,
        domain: row.domain,
        domainName: DOMAIN_NAMES[row.domain] || row.domain,
        title: row.title,
        aliases: safeJson(row.aliases_json, []),
        summaryLine: row.summary_line,
        status: row.status,
        version: row.version,
        updated: row.updated,
        hard: Boolean(row.hard),
        levelMin: row.level_min,
        levelMax: row.level_max,
        frameHtml: row.frame_html,
        bookshelfHtml: row.bookshelf_html,
        externalHtml: row.external_html,
        wordCount: row.word_count,
        minutes: row.read_minutes
      },
      sections: secs,
      prereqs,
      related,
      sources,
      exercises,
      externalRefs,
      practiceCount
    };
  }

  getSection(rawId, { includeDrafts = false } = {}) {
    this.maybeReload();
    if (!this.available) return null;
    const { id: resolvedId, redirectedFrom } = this.resolveRedirect(rawId);

    const row = this.db.prepare(`
      SELECT s.*, a.title AS article_title, a.status AS article_status, a.version AS article_version, a.domain
      FROM sections s
      JOIN articles a ON a.id = s.article_id
      WHERE s.id = ?
    `).get(resolvedId);
    if (!row) return null;
    if (!includeDrafts && row.article_status === 'draft') return null;

    const siblings = this.db.prepare(
      'SELECT id, title, level FROM sections WHERE article_id = ? ORDER BY ord ASC'
    ).all(row.article_id);
    const idx = siblings.findIndex((x) => x.id === row.id);

    return {
      redirectedFrom,
      section: {
        id: row.id,
        articleId: row.article_id,
        ord: row.ord,
        title: row.title,
        level: row.level,
        hard: Boolean(row.hard),
        html: row.html,
        toc: safeJson(row.toc_json, []),
        cues: safeJson(row.cues_json, []),
        wordCount: row.word_count,
        minutes: row.read_minutes
      },
      article: {
        id: row.article_id,
        title: row.article_title,
        domain: row.domain,
        status: row.article_status,
        version: row.article_version
      },
      prevId: idx > 0 ? siblings[idx - 1].id : null,
      prevTitle: idx > 0 ? siblings[idx - 1].title : null,
      nextId: idx >= 0 && idx < siblings.length - 1 ? siblings[idx + 1].id : null,
      nextTitle: idx >= 0 && idx < siblings.length - 1 ? siblings[idx + 1].title : null
    };
  }

  getShelf(shelfId) {
    this.maybeReload();
    if (!this.available) return null;
    const shelf = this.db.prepare('SELECT * FROM shelves WHERE id = ?').get(shelfId);
    if (!shelf) return null;
    const cards = this.db.prepare(
      'SELECT id, shelf_id, ord, title, level, book_code, page_from, page_to, word_count FROM shelf_cards WHERE shelf_id = ? ORDER BY ord ASC'
    ).all(shelfId).map((c) => ({
      id: c.id,
      shelfId: c.shelf_id,
      ord: c.ord,
      title: c.title,
      level: c.level,
      bookCode: c.book_code,
      pageFrom: c.page_from,
      pageTo: c.page_to,
      wordCount: c.word_count
    }));
    return {
      id: shelf.id,
      title: shelf.title,
      contestPath: Boolean(shelf.contest_path),
      ord: shelf.ord,
      cards
    };
  }

  getCard(cardId) {
    this.maybeReload();
    if (!this.available) return null;
    const { id: resolvedId, redirectedFrom } = this.resolveRedirect(cardId);
    const c = this.db.prepare(`
      SELECT c.*, s.title AS shelf_title, s.contest_path
      FROM shelf_cards c
      JOIN shelves s ON s.id = c.shelf_id
      WHERE c.id = ?
    `).get(resolvedId);
    if (!c) return null;
    return {
      redirectedFrom,
      card: {
        id: c.id,
        shelfId: c.shelf_id,
        shelfTitle: c.shelf_title,
        contestPath: Boolean(c.contest_path),
        title: c.title,
        level: c.level,
        bookCode: c.book_code,
        pageFrom: c.page_from,
        pageTo: c.page_to,
        html: c.html,
        wordCount: c.word_count
      }
    };
  }

  search(rawQuery, { maxLevel = null, includeBeyond = false, includeDrafts = false, limit = 20 } = {}) {
    this.maybeReload();
    const t0 = Date.now();
    if (!this.available) return { results: [], tookMs: 0, exactJump: null };

    const q = String(rawQuery || '').trim().slice(0, 200);
    if (!q) return { results: [], tookMs: 0, exactJump: null };

    // 1. Exact ID jump (section, article, card, shelf, index, or BOOK:PAGE)
    const upper = q.toUpperCase();
    const bookJumpMatch = q.match(/^([A-Z0-9-]{2,12}):(\d+|[^:\s]+\.x?html)$/i);
    if (bookJumpMatch) {
      const bCode = bookJumpMatch[1].toUpperCase();
      const loc = bookJumpMatch[2];
      const book = this.book(bCode);
      if (book) {
        const isPage = /^\d+$/.test(loc);
        return {
          tookMs: Date.now() - t0,
          exactJump: { kind: 'book', bookCode: book.code, page: isPage ? Number(loc) : null, chapter: isPage ? null : loc, title: book.title },
          results: [{
            id: `${book.code}:${loc}`,
            kind: 'book',
            articleId: null,
            bookCode: book.code,
            page: isPage ? Number(loc) : null,
            chapter: isPage ? null : loc,
            title: `${book.title} (${isPage ? `p. ${loc}` : loc})`,
            level: book.levelMin ?? 0,
            snippetHtml: `Open <mark>${escHtml(book.code)}</mark> at ${escHtml(isPage ? `page ${loc}` : loc)}`
          }]
        };
      }
    }

    if (SECTION_ID_RE.test(upper)) {
      const sec = this.getSection(upper, { includeDrafts });
      if (sec) {
        return {
          tookMs: Date.now() - t0,
          exactJump: { kind: 'section', id: sec.section.id, articleId: sec.article.id },
          results: [{
            id: sec.section.id, kind: 'section', articleId: sec.article.id,
            title: `${sec.section.title} — ${sec.article.title}`, level: sec.section.level,
            snippetHtml: `Direct jump to <mark>${escHtml(sec.section.id)}</mark>`
          }]
        };
      }
    }
    if (ARTICLE_ID_RE.test(upper)) {
      const art = this.getArticle(upper, { includeDrafts });
      if (art) {
        return {
          tookMs: Date.now() - t0,
          exactJump: { kind: 'article', id: art.article.id },
          results: [{
            id: art.article.id, kind: 'article', articleId: art.article.id,
            title: art.article.title, level: art.article.levelMin,
            snippetHtml: escHtml(art.article.summaryLine)
          }]
        };
      }
    }
    if (CARD_ID_RE.test(upper)) {
      const card = this.getCard(upper);
      if (card) {
        return {
          tookMs: Date.now() - t0,
          exactJump: { kind: 'card', id: card.card.id, shelfId: card.card.shelfId },
          results: [{
            id: card.card.id, kind: 'card', articleId: card.card.shelfId,
            title: card.card.title, level: card.card.level ?? 0,
            snippetHtml: `Direct jump to <mark>${escHtml(card.card.id)}</mark>`
          }]
        };
      }
    }

    // 2. Build safe FTS5 query with synonym expansion
    const cleaned = sanitizeFtsTerm(q);
    if (!cleaned) return { results: [], tookMs: Date.now() - t0, exactJump: null };

    const rawTerms = cleaned.split(/\s+/).filter(Boolean).slice(0, 12);
    const synStmt = this.db.prepare('SELECT expands_to FROM synonyms WHERE term = ?');
    const exprGroups = rawTerms.map((term) => {
      const low = term.toLowerCase();
      const syns = synStmt.all(low).map((r) => sanitizeFtsTerm(r.expands_to)).filter(Boolean);
      const basePart = low.length >= 2 ? `"${low}"*` : `"${low}"`;
      if (syns.length === 0) return basePart;
      const expanded = syns.slice(0, 3).map((s) => `"${s}"`);
      return `(${[basePart, ...expanded].join(' OR ')})`;
    });

    // Also check whole-phrase synonym match (e.g. "union find")
    const phraseSyns = rawTerms.length > 1
      ? synStmt.all(cleaned.toLowerCase()).map((r) => sanitizeFtsTerm(r.expands_to)).filter(Boolean)
      : [];
    let ftsExpr = exprGroups.join(' AND ');
    if (phraseSyns.length > 0) {
      ftsExpr = `(${ftsExpr}) OR (${phraseSyns.slice(0, 2).map((s) => `"${s}"`).join(' OR ')})`;
    }

    const where = ['learn_fts MATCH ?'];
    const params = [ftsExpr];
    if (!includeBeyond) where.push('contest_path = 1');
    if (!includeDrafts) where.push(`status != 'draft'`);

    const cap = Math.max(1, Math.min(50, Number(limit || 20)));
    const fetchCap = Math.min(100, cap * 3);

    const rows = this.db.prepare(`
      SELECT doc_id, kind, article_id, level, contest_path, status, title,
             snippet(learn_fts, 10, char(1), char(2), '…', 20) AS raw_snippet,
             bm25(learn_fts, 0,0,0,0,0,0, 10.0, 8.0, 5.0, 6.0, 1.0) AS rank_score
      FROM learn_fts
      WHERE ${where.join(' AND ')}
      ORDER BY rank_score ASC
      LIMIT ?
    `).all(...params, fetchCap);

    const maxLv = (maxLevel !== null && maxLevel !== '' && maxLevel !== 'all' && Number.isFinite(Number(maxLevel)))
      ? Number(maxLevel)
      : null;

    // BM25 scores in SQLite FTS5 are negative (more negative = better match).
    const qLower = cleaned.toLowerCase();
    const ranked = rows.map((r) => {
      let score = Number(r.rank_score || 0);
      if (r.kind === 'article' && String(r.title || '').toLowerCase().includes(qLower)) score -= 3.0; // G9: article title match ranks first
      else if (r.kind === 'article') score -= 0.4;
      if (maxLv !== null && Number(r.level) <= maxLv) score -= 0.75; // mild boost for reader's level
      if (Number(r.contest_path) === 0) score += 2.5;                // demote beyond-contests slightly
      const safeSnippet = escHtml(r.raw_snippet || '')
        .replaceAll('\x01', '<mark>')
        .replaceAll('\x02', '</mark>');
      return {
        id: r.doc_id,
        kind: r.kind,
        articleId: r.article_id,
        title: r.title,
        level: Number(r.level || 0),
        contestPath: Boolean(r.contest_path),
        status: r.status,
        snippetHtml: safeSnippet,
        score
      };
    });

    ranked.sort((a, b) => a.score - b.score);
    return {
      results: ranked.slice(0, cap),
      tookMs: Date.now() - t0,
      exactJump: null
    };
  }

  _hydrateTargetList(ids) {
    const out = [];
    const secStmt = this.db.prepare('SELECT id, article_id, title, level FROM sections WHERE id = ?');
    const artStmt = this.db.prepare('SELECT id, title, level_min FROM articles WHERE id = ?');
    const cardStmt = this.db.prepare('SELECT id, shelf_id, title, level FROM shelf_cards WHERE id = ?');
    for (const id of ids) {
      const s = secStmt.get(id);
      if (s) { out.push({ id: s.id, articleId: s.article_id, kind: 'section', title: s.title, level: s.level }); continue; }
      const a = artStmt.get(id);
      if (a) { out.push({ id: a.id, articleId: a.id, kind: 'article', title: a.title, level: a.level_min }); continue; }
      const c = cardStmt.get(id);
      if (c) { out.push({ id: c.id, articleId: c.shelf_id, kind: 'card', title: c.title, level: c.level ?? 0 }); continue; }
      out.push({ id, articleId: null, kind: 'unknown', title: id, level: null });
    }
    return out;
  }

  indexPage(kind, { level = null } = {}) {
    this.maybeReload();
    if (!this.available) return null;

    if (kind === 'constraints') {
      const rows = this.db.prepare('SELECT * FROM constraints_table ORDER BY ord ASC').all();
      return {
        kind: 'constraints',
        title: 'Constraint → Technique Table',
        rows: rows.map((r) => ({
          ord: r.ord,
          bound: r.bound,
          complexity: r.complexity,
          boundHtml: r.bound_html || escHtml(r.bound),
          complexityHtml: r.complexity_html || escHtml(r.complexity),
          targets: this._hydrateTargetList(safeJson(r.targets_json, [])),
          sources: safeJson(r.sources_json, [])
        }))
      };
    }
    if (kind === 'symptoms') {
      const rows = this.db.prepare('SELECT * FROM symptoms ORDER BY ord ASC').all();
      return {
        kind: 'symptoms',
        title: 'Symptom & Pattern Index',
        rows: rows.map((r) => ({
          ord: r.ord,
          phrase: r.phrase,
          targets: this._hydrateTargetList(safeJson(r.targets_json, []))
        }))
      };
    }
    if (kind === 'stuck') {
      const row = this.db.prepare('SELECT * FROM index_pages WHERE id = ?').get('IDX-stuck');
      return {
        kind: 'stuck',
        title: row?.title || 'When You Are Stuck — Method',
        html: row?.html || '<p>Read the problem twice, work small cases by hand, and check the constraint and symptom tables.</p>'
      };
    }
    if (kind === 'cf-tags') {
      const rows = this.db.prepare('SELECT cf_tag, target_id FROM tag_map ORDER BY cf_tag ASC, ord ASC').all();
      const byTag = new Map();
      for (const r of rows) {
        if (!byTag.has(r.cf_tag)) byTag.set(r.cf_tag, []);
        byTag.get(r.cf_tag).push(r.target_id);
      }
      return {
        kind: 'cf-tags',
        title: 'Index by Codeforces Tag',
        groups: Array.from(byTag.entries()).map(([tag, ids]) => ({
          name: tag,
          targets: this._hydrateTargetList(ids)
        }))
      };
    }
    if (kind === 'cses') {
      const rows = this.db.prepare('SELECT cses_section, target_id FROM cses_map ORDER BY cses_section ASC, ord ASC').all();
      const bySec = new Map();
      for (const r of rows) {
        if (!bySec.has(r.cses_section)) bySec.set(r.cses_section, []);
        bySec.get(r.cses_section).push(r.target_id);
      }
      return {
        kind: 'cses',
        title: 'Index by CSES Section',
        groups: Array.from(bySec.entries()).map(([sec, ids]) => ({
          name: sec,
          targets: this._hydrateTargetList(ids)
        }))
      };
    }
    if (kind === 'acl') {
      const rows = this.db.prepare('SELECT acl_module, target_id FROM acl_map ORDER BY acl_module ASC, ord ASC').all();
      const byMod = new Map();
      for (const r of rows) {
        if (!byMod.has(r.acl_module)) byMod.set(r.acl_module, []);
        byMod.get(r.acl_module).push(r.target_id);
      }
      return {
        kind: 'acl',
        title: 'Index by AtCoder Library Module',
        groups: Array.from(byMod.entries()).map(([mod, ids]) => ({
          name: mod,
          targets: this._hydrateTargetList(ids)
        }))
      };
    }
    if (kind === 'checklist') {
      const lv = Math.max(0, Math.min(8, Number(level ?? 0)));
      const rows = this.db.prepare('SELECT level, ord, target_id, text FROM checklists WHERE level = ? ORDER BY ord ASC').all(lv);
      return {
        kind: 'checklist',
        level: lv,
        title: `Level L${lv} Checklist`,
        items: rows.map((r) => ({
          level: r.level,
          ord: r.ord,
          targetId: r.target_id,
          text: r.text
        }))
      };
    }
    return null;
  }

  /** Every section of these articles, in reading order. */
  sectionsOf(articleIds, { includeDrafts = false } = {}) {
    if (!this.available) return [];
    const stmt = this.db.prepare(`
      SELECT s.id, s.article_id, s.title, s.level, a.status, a.title AS article_title
      FROM sections s JOIN articles a ON a.id = s.article_id
      WHERE s.article_id = ? ORDER BY s.ord
    `);
    return articleIds.flatMap((id) => stmt.all(id)).map((s) => ({
      id: s.id, articleId: s.article_id, title: s.title, level: s.level,
      comingSoon: !includeDrafts && s.status === 'draft', articleTitle: s.article_title
    }));
  }

  ladderLinks(fromDay, toDay, { includeDrafts = false } = {}) {
    this.maybeReload();
    if (!this.available) return {};
    const start = Math.max(1, Number(fromDay || 1));
    const end = Math.min(start + 30, Math.max(start, Number(toDay || start)));
    const rows = this.db.prepare('SELECT day, section_ids_json FROM ladder_links WHERE day BETWEEN ? AND ?').all(start, end);
    const secStmt = this.db.prepare(`
      SELECT s.id, s.article_id, s.title, s.level, a.status
      FROM sections s JOIN articles a ON a.id = s.article_id
      WHERE s.id = ?
    `);
    const out = {};
    for (const r of rows) {
      const ids = safeJson(r.section_ids_json, []);
      out[String(r.day)] = ids.map((sid) => {
        const s = secStmt.get(sid);
        if (!s) return { id: sid, title: sid, level: null, comingSoon: true };
        const comingSoon = !includeDrafts && s.status === 'draft';
        return { id: s.id, articleId: s.article_id, title: s.title, level: s.level, comingSoon };
      });
    }
    return out;
  }

  moduleLinks(moduleId, { includeDrafts = false } = {}) {
    this.maybeReload();
    if (!this.available) return [];
    const rows = this.db.prepare('SELECT target_id FROM module_links WHERE module_id = ? ORDER BY ord ASC').all(moduleId);
    const ids = rows.map((r) => r.target_id);
    return this._hydrateTargetList(ids).filter((t) => {
      if (includeDrafts) return true;
      const a = this.db.prepare('SELECT status FROM articles WHERE id = ?').get(t.articleId || t.id);
      return !a || a.status !== 'draft';
    });
  }

  /** Practice problems of every Learn topic that teaches this module, in teaching order. */
  moduleProblemIds(moduleId) {
    this.maybeReload();
    if (!this.available) return [];
    return this.db.prepare(
      `SELECT p.problem_id AS id, MIN(m.ord * 1000 + p.ord) AS ord FROM module_links m
       JOIN practice p ON p.article_id = m.target_id
       WHERE m.module_id = ? GROUP BY p.problem_id ORDER BY 2`
    ).all(moduleId).map((r) => r.id);
  }

  /**
   * Used ONLY by the recorded "Suggest concepts" flow (§15.3) and Review revisit links (§15.5).
   */
  tagTargets(cfTags = [], { includeDrafts = false } = {}) {
    this.maybeReload();
    if (!this.available) return [];
    const seen = new Set();
    const ids = [];
    const stmt = this.db.prepare('SELECT target_id FROM tag_map WHERE cf_tag = ? ORDER BY ord ASC');
    for (const raw of cfTags) {
      const tag = String(raw || '').trim().toLowerCase();
      if (!tag) continue;
      for (const r of stmt.all(tag)) {
        if (!seen.has(r.target_id)) {
          seen.add(r.target_id);
          ids.push(r.target_id);
        }
      }
    }
    return this._hydrateTargetList(ids).filter((t) => {
      if (includeDrafts) return true;
      const a = this.db.prepare('SELECT status FROM articles WHERE id = ?').get(t.articleId || t.id);
      return !a || a.status !== 'draft';
    });
  }

  /**
   * The Learn sections that teach what a problem needs, each with the evidence behind it (`basis`).
   * Reads data/problem-links.db (scripts/build-problem-links.py), and falls back to the problem's tags.
   * Used ONLY by the recorded "Suggest concepts" flow (§15.3).
   */
  problemTargets(problem, { includeDrafts = false } = {}) {
    this.maybeReload();
    if (!this.available) return [];
    const file = path.join(path.dirname(this.dbPath), 'problem-links.db');
    let rows = [];
    if (existsSync(file)) {
      const db = new DatabaseSync(file, { readOnly: true });
      try {
        rows = db.prepare('SELECT target_id, basis FROM links WHERE problem_id = ? ORDER BY ord').all(problem.id);
      } finally {
        db.close();
      }
    }
    const status = this.db.prepare('SELECT status FROM articles WHERE id = ?');
    const targets = this._hydrateTargetList(rows.map((r) => r.target_id))
      .map((t, i) => ({ ...t, basis: rows[i].basis }))
      .filter((t) => t.kind !== 'unknown' && (includeDrafts || status.get(t.articleId)?.status !== 'draft'));
    return targets.length ? targets : this.tagTargets(problem.tags || [], { includeDrafts }).map((t) => ({ ...t, basis: 'tags' }));
  }

  /** The practice ladder of an article (§15.4). */
  practiceFor(articleId) {
    this.maybeReload();
    if (!this.available) return [];
    return this.db.prepare('SELECT ord, problem_id FROM practice WHERE article_id = ? ORDER BY ord ASC')
      .all(articleId)
      .map((r) => ({ order: r.ord, id: r.problem_id }));
  }

  book(code) {
    this.maybeReload();
    if (!this.available) return null;
    const r = this.db.prepare('SELECT * FROM books WHERE code = ?').get(String(code || '').toUpperCase());
    if (!r) return null;
    return {
      code: r.code,
      title: r.title,
      file: r.file,
      kind: r.kind,
      pageCount: r.page_count,
      pageOffset: r.page_offset,
      bytes: r.bytes,
      sha256: r.sha256,
      licence: r.licence,
      reuse: r.reuse,
      levelMin: r.level_min,
      levelMax: r.level_max,
      epubToc: safeJson(r.epub_toc_json, [])
    };
  }

  listBooks() {
    this.maybeReload();
    if (this.available) {
      return this.db.prepare('SELECT * FROM books ORDER BY code ASC').all().map((r) => ({
        code: r.code,
        title: r.title,
        file: r.file,
        kind: r.kind,
        pageCount: r.page_count,
        pageOffset: r.page_offset,
        bytes: r.bytes,
        sha256: r.sha256,
        licence: r.licence,
        reuse: r.reuse,
        levelMin: r.level_min,
        levelMax: r.level_max,
        epubToc: safeJson(r.epub_toc_json, [])
      }));
    }
    // G8 fallback: read learn/books.json even when learn.db is not built yet so Settings shows local book availability
    if (existsSync(DEFAULT_BOOKS_JSON)) {
      try {
        const reg = JSON.parse(readFileSync(DEFAULT_BOOKS_JSON, 'utf8'));
        return (reg.books || []).map((b) => ({
          code: b.code,
          title: b.title,
          file: b.file,
          kind: b.kind,
          pageCount: b.pageCount ?? null,
          pageOffset: b.pageOffset ?? null,
          bytes: b.bytes ?? null,
          sha256: b.sha256 ?? null,
          licence: b.licence || 'copyrighted',
          reuse: b.reuse || 'own-words',
          levelMin: Array.isArray(b.levels) ? b.levels[0] : null,
          levelMax: Array.isArray(b.levels) ? (b.levels[1] ?? b.levels[0]) : null,
          epubToc: b.epubToc || []
        }));
      } catch {
        return [];
      }
    }
    return [];
  }

  getCodeFile(relPath) {
    this.maybeReload();
    if (!this.available) return null;
    const clean = String(relPath || '').replaceAll('\\', '/').trim();
    if (!clean) return null;
    return this.db.prepare('SELECT * FROM code_files WHERE path = ?').get(clean) || null;
  }

  getAllChecklistTotals() {
    this.maybeReload();
    if (!this.available) return {};
    const rows = this.db.prepare('SELECT level, COUNT(*) AS c FROM checklists GROUP BY level').all();
    return Object.fromEntries(rows.map((r) => [String(r.level), r.c]));
  }
}

export function loadLearn(dbPath = DEFAULT_LEARN_DB) {
  const store = new LearnStore(dbPath);
  return store;
}

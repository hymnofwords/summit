import { DatabaseSync } from 'node:sqlite';
import { readFileSync, existsSync } from 'node:fs';
import path from 'node:path';
import { fileURLToPath } from 'node:url';
import { correctSpelling, makeRanker, plainWords } from './search-rank.js';

const __dirname = path.dirname(fileURLToPath(import.meta.url));
export const DEFAULT_CATALOG_PATH = path.resolve(__dirname, '../../data/Summit-Data.json');
export const DEFAULT_CATALOG_DB_PATH = path.resolve(__dirname, '../../data/catalog.db');

export const SUPPORTED_SCHEMA = 'summit.curriculum.2';
export const REQUIRED_LESSON_FIELDS = [
  'Prerequisites',
  'Intuition',
  'Theory',
  'Proof',
  'Visualization',
  'Implementation',
  'Counterexample',
  'Practice',
  'Hints and editorial',
  'Advanced variation',
  'Mastery exam',
  'Retention'
];

export const VALID_STAGES = new Set(['A', 'B', 'C', 'D', 'E', 'F', 'G']);

export class CatalogValidationError extends Error {
  constructor(errors) {
    super(`Curriculum catalog validation failed (${errors.length} issue${errors.length === 1 ? '' : 's'}): ${errors.slice(0, 5).join('; ')}`);
    this.name = 'CatalogValidationError';
    this.errors = errors;
  }
}

function normalizeDbProblemRow(row) {
  if (!row) return null;
  let prerequisites = [];
  let extraPrerequisites = [];
  try { prerequisites = JSON.parse(row.prerequisites_json || '[]'); } catch {}
  try { extraPrerequisites = JSON.parse(row.extra_prereqs_json || '[]'); } catch {}

  return {
    id: row.id,
    platform: row.platform,
    externalId: row.code,
    title: row.title,
    series: row.series || '',
    url: row.url,
    home: row.home_module || null,
    stage: row.stage || null,
    prerequisites,
    extraPrerequisites,
    objective: row.objective || '',
    role: row.role || 'Practice',
    spoiler: true,
    hideTags: true,
    rating: row.rating_num !== null && row.rating_num !== undefined ? Number(row.rating_num) : null,
    ratingLabel: row.rating_label || (row.rating_num !== null && row.rating_num !== undefined ? String(row.rating_num) : ''),
    difficultyScore: row.difficulty_score !== null && row.difficulty_score !== undefined ? Number(row.difficulty_score) : 1400,
    difficultyTier: row.difficulty_tier || 'Medium',
    difficultyLabel: row.difficulty_label || row.rating_label || 'Medium',
    tags: row.tags ? row.tags.split('|').map((s) => s.trim()).filter(Boolean) : [],
    source: row.source || '',
    localPath: row.local_path || '',
    reviewPath: row.review_path || '',
    hasOffline: Boolean(row.has_offline || row.local_path),
    groupKey: row.group_key || row.id,
    solves: row.solves ?? null,
    contestId: row.contest_id || '',
    slot: row.slot || '',
    publishedDate: row.published_date || '',
    format: row.format || '',
    access: row.access || 'Free',
    isInteractive: Boolean(row.is_interactive),
    isBaseline604: Boolean(row.is_baseline_604),
    isOriginalLadder: Boolean(row.is_original_ladder),
    isBlindPool: Boolean(row.is_blind_pool),
    exposedByCurriculum: Boolean(row.exposed_by_curriculum),
    sourceCheck: row.source_check || '',
    solutionReview: row.solution_review || ''
  };
}

/**
 * Validate and index a Summit 2.0 curriculum JSON payload (96 modules + 604 baseline).
 */
export function validateAndIndexCatalog(raw) {
  const errors = [];

  if (!raw || typeof raw !== 'object') {
    throw new CatalogValidationError(['Catalog root must be a JSON object.']);
  }
  if (raw.schema !== SUPPORTED_SCHEMA) {
    errors.push(`Unsupported curriculum schema "${String(raw.schema)}"; expected "${SUPPORTED_SCHEMA}".`);
  }
  if (!Array.isArray(raw.stages) || raw.stages.length === 0) errors.push('Missing or empty "stages" array.');
  if (!Array.isArray(raw.modules) || raw.modules.length === 0) errors.push('Missing or empty "modules" array.');
  if (!Array.isArray(raw.resources)) errors.push('Missing "resources" array.');
  if (!Array.isArray(raw.practice)) errors.push('Missing "practice" array.');
  if (!Array.isArray(raw.codeforces)) errors.push('Missing "codeforces" array.');
  if (errors.length > 0) throw new CatalogValidationError(errors);

  const stagesById = new Map();
  for (const s of raw.stages) {
    if (!s?.id || !VALID_STAGES.has(s.id)) {
      errors.push(`Invalid stage ID "${String(s?.id)}".`);
      continue;
    }
    if (stagesById.has(s.id)) {
      errors.push(`Duplicate stage ID "${s.id}".`);
      continue;
    }
    stagesById.set(s.id, s);
  }

  const resourcesByKey = new Map();
  const allowedHosts = new Set([
    'cses.fi', 'codeforces.com', 'atcoder.jp', 'usaco.org', 'icpcarchive.github.io',
    'ioinformatics.org', 'www.codechef.com', 'open.kattis.com', 'dmoj.ca',
    'oj.uz', 'judge.yosupo.jp', 'www.spoj.com', 'leetcode.com', 'projecteuler.net'
  ]);
  for (const r of raw.resources) {
    if (!r?.key || typeof r.key !== 'string') {
      errors.push('Resource entry missing string "key".');
      continue;
    }
    if (resourcesByKey.has(r.key)) {
      errors.push(`Duplicate resource key "${r.key}".`);
      continue;
    }
    if (typeof r.url !== 'string' || !r.url.startsWith('https://')) {
      errors.push(`Resource "${r.key}" has invalid non-HTTPS URL "${String(r.url)}".`);
    } else {
      try { allowedHosts.add(new URL(r.url).hostname); } catch { errors.push(`Resource "${r.key}" has malformed URL "${r.url}".`); }
    }
    resourcesByKey.set(r.key, r);
  }

  const modulesById = new Map();
  for (const m of raw.modules) {
    if (!m?.id || typeof m.id !== 'string') {
      errors.push('Module entry missing string "id".');
      continue;
    }
    if (modulesById.has(m.id)) {
      errors.push(`Duplicate module ID "${m.id}".`);
      continue;
    }
    if (!VALID_STAGES.has(m.stage) || !stagesById.has(m.stage)) {
      errors.push(`Module "${m.id}" references invalid stage "${String(m.stage)}".`);
    }
    if (!m.lesson || typeof m.lesson !== 'object') {
      errors.push(`Module "${m.id}" missing "lesson" object.`);
    } else {
      for (const field of REQUIRED_LESSON_FIELDS) {
        if (typeof m.lesson[field] !== 'string' || m.lesson[field].trim() === '') {
          errors.push(`Module "${m.id}" missing required lesson field "${field}".`);
        }
      }
    }
    for (const rk of (m.resourceKeys || [])) {
      if (!resourcesByKey.has(rk)) {
        errors.push(`Module "${m.id}" references unknown resource key "${rk}".`);
      }
    }
    modulesById.set(m.id, m);
  }

  for (const m of modulesById.values()) {
    for (const pre of (m.prerequisites || [])) {
      if (!modulesById.has(pre)) errors.push(`Module "${m.id}" has absent prerequisite "${pre}".`);
      if (pre === m.id) errors.push(`Module "${m.id}" has self-referential prerequisite.`);
    }
  }

  const color = new Map();
  const stack = [];
  const detectCycle = (id) => {
    color.set(id, 1);
    stack.push(id);
    const mod = modulesById.get(id);
    for (const pre of (mod?.prerequisites || [])) {
      if (!modulesById.has(pre)) continue;
      const c = color.get(pre) || 0;
      if (c === 1) {
        const startIdx = stack.indexOf(pre);
        errors.push(`Circular prerequisite detected: ${[...stack.slice(startIdx), pre].join(' -> ')}.`);
      } else if (c === 0) detectCycle(pre);
    }
    stack.pop();
    color.set(id, 2);
  };
  for (const id of modulesById.keys()) {
    if ((color.get(id) || 0) === 0) detectCycle(id);
  }

  const problemsById = new Map();
  const csesSections = new Map();
  const atcoderSeries = new Map();
  const cfRatings = new Set();

  const registerProblem = (record) => {
    if (!record.id || typeof record.id !== 'string' || !record.id.includes(':')) {
      errors.push(`Problem missing canonical "Platform:ID" key: "${String(record.id)}".`);
      return;
    }
    if (problemsById.has(record.id)) {
      errors.push(`Duplicate canonical problem ID "${record.id}".`);
      return;
    }
    if (typeof record.url !== 'string' || !record.url.startsWith('https://')) {
      errors.push(`Problem "${record.id}" has invalid URL "${String(record.url)}".`);
    } else {
      try { allowedHosts.add(new URL(record.url).hostname); } catch { errors.push(`Problem "${record.id}" has malformed URL "${record.url}".`); }
    }
    problemsById.set(record.id, record);
  };

  for (const p of raw.practice) {
    const [platform, rawId] = String(p.id || '').split(':');
    if (p.home && !modulesById.has(p.home)) errors.push(`Problem "${p.id}" references absent home module "${p.home}".`);
    for (const pre of (p.prerequisites || [])) {
      if (!modulesById.has(pre)) errors.push(`Problem "${p.id}" references absent prerequisite module "${pre}".`);
    }
    const normalized = {
      id: p.id,
      platform,
      externalId: rawId,
      title: p.title,
      series: p.series,
      url: p.url,
      home: p.home,
      stage: p.home ? p.home[0] : null,
      prerequisites: Array.isArray(p.prerequisites) ? p.prerequisites : [],
      extraPrerequisites: Array.isArray(p.extra) ? p.extra : [],
      objective: p.objective || '',
      role: p.role || 'Topic practice',
      spoiler: p.spoiler !== false,
      hideTags: false,
      rating: null,
      ratingLabel: '',
      difficultyScore: 1400,
      difficultyTier: 'Medium',
      difficultyLabel: 'Medium',
      tags: [],
      localPath: '',
      reviewPath: '',
      hasOffline: false,
      groupKey: p.id,
      access: 'Free',
      isInteractive: false,
      isBaseline604: true,
      isOriginalLadder: false,
      isBlindPool: false,
      sourceCheck: p.sourceCheck || '',
      solutionReview: p.solutionReview || '',
      exposedByCurriculum: p.role === 'Exposed B08 example'
    };
    registerProblem(normalized);
    if (platform === 'CSES') {
      if (!csesSections.has(p.series)) csesSections.set(p.series, []);
      csesSections.get(p.series).push(normalized.id);
    } else if (platform === 'AtCoder') {
      if (!atcoderSeries.has(p.series)) atcoderSeries.set(p.series, []);
      atcoderSeries.get(p.series).push(normalized.id);
    }
  }

  for (const cf of raw.codeforces) {
    const [platform, rawId] = String(cf.id || '').split(':');
    cfRatings.add(cf.rating);
    const normalized = {
      id: cf.id,
      platform,
      externalId: rawId,
      title: cf.title,
      series: `CF ${cf.rating}`,
      url: cf.url,
      home: null,
      stage: ratingToStage(cf.rating),
      prerequisites: [],
      extraPrerequisites: [],
      objective: '',
      role: cf.role || 'Independent candidate',
      spoiler: true,
      hideTags: cf.hideTags !== false,
      rating: cf.rating,
      ratingLabel: String(cf.rating),
      difficultyScore: cf.rating || 1400,
      difficultyTier: (cf.rating || 1400) < 1200 ? 'Easy' : (cf.rating || 1400) < 1600 ? 'Medium' : (cf.rating || 1400) < 2000 ? 'Hard' : (cf.rating || 1400) < 2300 ? 'Expert' : (cf.rating || 1400) < 2600 ? 'Master' : 'Grandmaster',
      difficultyLabel: cf.rating ? `${cf.rating} · ${(cf.rating) < 1200 ? 'Easy' : (cf.rating) < 1600 ? 'Medium' : (cf.rating) < 2000 ? 'Hard' : (cf.rating) < 2300 ? 'Expert' : (cf.rating) < 2600 ? 'Master' : 'Grandmaster'}` : 'Medium',
      tags: [],
      localPath: '',
      reviewPath: '',
      hasOffline: false,
      groupKey: cf.id,
      access: 'Free',
      isInteractive: false,
      isBaseline604: true,
      isOriginalLadder: true,
      isBlindPool: cf.role === 'Blind A' || cf.role === 'Blind B',
      sourceCheck: cf.sourceCheck || '',
      solutionReview: 'Requires independent validation',
      exposedByCurriculum: false
    };
    registerProblem(normalized);
  }

  for (const m of modulesById.values()) {
    for (const pid of (m.practiceIds || [])) {
      if (!problemsById.has(pid)) errors.push(`Module "${m.id}" links to absent problem "${pid}".`);
    }
  }

  if (errors.length > 0) throw new CatalogValidationError(errors);

  const csesCount = Array.from(csesSections.values()).reduce((a, b) => a + b.length, 0);
  const atcoderCounts = Object.fromEntries(Array.from(atcoderSeries.entries()).map(([k, v]) => [k, v.length]));

  const catalog = {
    schema: raw.schema,
    version: raw.version,
    auditDate: raw.auditDate,
    policy: raw.policy || {},
    stages: raw.stages,
    stagesById,
    modules: raw.modules,
    modulesById,
    resources: raw.resources,
    resourcesByKey,
    problems: Array.from(problemsById.values()), // Baseline 604 array (fast in-memory)
    problemsById,                                // Baseline 604 Map
    csesSections: Object.fromEntries(csesSections.entries()),
    atcoderSeries: Object.fromEntries(atcoderSeries.entries()),
    allowedHosts,
    catalogDb: null,
    hasFullLibrary: false,
    collections: [],
    provenance: [],
    inventory: {
      moduleCount: modulesById.size,
      lessonFieldCount: raw.modules.reduce((acc, m) => acc + Object.keys(m.lesson).length, 0),
      resourceCount: resourcesByKey.size,
      totalProblems: problemsById.size,
      baselineProblems: problemsById.size,
      fullLibraryProblems: problemsById.size,
      collectionCount: 3,
      offlineReadingsCount: 0,
      libraryLocalReadingsCount: 0,
      extraPublicStatementsCount: 0,
      offlineCompleteContestsCount: 0,
      offlineBlindPoolCount: 0,
      editorialRefsCount: 0,
      blindPoolCount: 38,
      archivedContestsCount: 3,
      aliasCount: 0,
      csesCount,
      csesSectionCount: csesSections.size,
      atcoderCounts,
      codeforcesCount: raw.codeforces.length,
      codeforcesBands: Array.from(cfRatings).sort((a, b) => a - b)
    }
  };

  attachCatalogMethods(catalog);
  return catalog;
}

function attachCatalogMethods(catalog) {
  catalog.getProblem = (id) => {
    if (!id) return null;
    if (catalog.catalogDb) {
      const row = catalog.catalogDb.prepare('SELECT * FROM problems WHERE id = ?').get(String(id));
      if (row) return normalizeDbProblemRow(row);
    }
    return catalog.problemsById.get(String(id)) || null;
  };

  catalog.hasProblem = (id) => Boolean(catalog.getProblem(id));

  catalog.getExtraStatement = (id) => {
    if (!id || !catalog.catalogDb) return null;
    try {
      return catalog.catalogDb.prepare(
        'SELECT problem_id, source, format, time_limit, memory_limit, content_text FROM extra_statements WHERE problem_id = ?'
      ).get(String(id)) || null;
    } catch {
      return null;
    }
  };

  catalog.resolveGroupKey = (id) => {
    if (!id) return null;
    if (catalog.catalogDb) {
      const row = catalog.catalogDb.prepare('SELECT group_key FROM problems WHERE id = ?').get(String(id));
      if (row?.group_key) return row.group_key;
      const ali = catalog.catalogDb.prepare('SELECT primary_id FROM aliases WHERE alt_id = ?').get(String(id));
      if (ali?.primary_id) return ali.primary_id;
    }
    return catalog.problemsById.get(String(id))?.groupKey || String(id);
  };

  catalog.getGroupMemberIds = (groupKey) => {
    if (!groupKey) return [];
    if (catalog.catalogDb) {
      const rows = catalog.catalogDb.prepare('SELECT id FROM problems WHERE group_key = ?').all(String(groupKey));
      if (rows.length > 0) return rows.map((r) => r.id);
    }
    return [String(groupKey)];
  };

  /**
   * Fast indexed + FTS5 search across all 64,317 problems (or baseline 604).
   * Spoiler-free mode NEVER searches against tags or objective!
   */
  let wordCounts = null;
  const titleWords = () => {
    if (!wordCounts) {
      wordCounts = new Map();
      for (const { title } of catalog.catalogDb.prepare('SELECT title FROM problems').iterate()) {
        for (const w of new Set(plainWords(title).split(' '))) if (w.length > 2) wordCounts.set(w, (wordCounts.get(w) || 0) + 1);
      }
    }
    return wordCounts;
  };

  catalog.queryProblems = (filters = {}) => {
    const {
      scope = 'all',
      platform = '',
      stage = '',
      moduleId = '',
      series = '',
      minRating = null,
      maxRating = null,
      ratingLabel = '',
      difficulty = '',
      blindOnly = false,
      hasOffline = false,
      access = '',
      q = '',
      spoilerFree = true,
      contestActive = false,
      page = 1,
      pageSize = 50
    } = filters;
    const cleanQ = String(q || '').trim();
    const limit = Math.max(1, Math.min(200, Number(pageSize || 50)));
    const offset = Math.max(0, (Math.max(1, Number(page || 1)) - 1) * limit);

    if (!catalog.catalogDb) {
      // Fallback to baseline 604 in-memory array
      let list = catalog.problems;
      if (platform) list = list.filter((p) => p.platform === platform);
      if (!contestActive && stage) list = list.filter((p) => p.stage === stage);
      if (!contestActive && moduleId) list = list.filter((p) => p.home === moduleId);
      if (!contestActive && series) list = list.filter((p) => p.series === series);
      if (blindOnly) list = list.filter((p) => p.isBlindPool);
      if (cleanQ) {
        const lq = cleanQ.toLowerCase();
        list = list.filter((p) => {
          const hay = (spoilerFree || contestActive)
            ? `${p.id} ${p.title} ${p.platform} ${p.externalId}`.toLowerCase()
            : `${p.id} ${p.title} ${p.series} ${p.home || ''} ${p.objective || ''}`.toLowerCase();
          return hay.includes(lq);
        });
      }
      return { total: list.length, items: list.slice(offset, offset + limit) };
    }

    const where = [];
    const params = [];
    const fromSql = 'FROM problems p';

    if (scope === 'baseline') where.push('p.is_baseline_604 = 1');
    else if (scope === 'offline') where.push('p.has_offline = 1');
    else if (scope === 'external') where.push('p.has_offline = 0');
    if (platform) { where.push('p.platform = ?'); params.push(platform); }
    if (!contestActive && stage) { where.push('p.stage = ?'); params.push(stage); }
    if (!contestActive && moduleId) { where.push('p.home_module = ?'); params.push(moduleId); }
    if (!contestActive && series) { where.push('p.series = ?'); params.push(series); }
    if (minRating !== null && minRating !== '' && Number.isFinite(Number(minRating))) {
      where.push('p.difficulty_score >= ?'); params.push(Number(minRating));
    }
    if (maxRating !== null && maxRating !== '' && Number.isFinite(Number(maxRating))) {
      where.push('p.difficulty_score <= ?'); params.push(Number(maxRating));
    }
    if (ratingLabel) { where.push('p.rating_label = ?'); params.push(ratingLabel); }
    if (difficulty) { where.push('p.difficulty_tier = ?'); params.push(difficulty); }
    if (blindOnly) where.push('p.is_blind_pool = 1');
    if (hasOffline) where.push('p.has_offline = 1');
    if (access) { where.push('p.access = ?'); params.push(access); }

    if (cleanQ) {
      // Exact canonical ID / code prefix or FTS5 spoiler-free search (NEVER touches tags/objective in spoilerFree/contestActive!)
      const ftsTokens = cleanQ.replace(/[^a-zA-Z0-9_/:\-\s]/g, ' ').trim().split(/\s+/).filter((t) => /[a-zA-Z0-9]/.test(t));
      const ftsExpr = ftsTokens.map((t) => `"${t}"*`).join(' AND ');
      // "1788B" is how people write Codeforces 1788/B.
      const cfId = `Codeforces:${cleanQ.toUpperCase().replace(/^(\d+)\s*([A-Z]\d?)$/, '$1/$2')}`;
      if (!spoilerFree && !contestActive && cleanQ.length >= 2) {
        // In spoilers-visible mode, allow matching tags/objective/module too
        const like = `%${cleanQ}%`;
        where.push(`(p.id LIKE ? OR p.title LIKE ? OR p.series LIKE ? OR p.tags LIKE ? OR p.home_module LIKE ? OR p.objective LIKE ? OR p.id = ?${ftsExpr ? ' OR p.rowid IN (SELECT rowid FROM problems_fts WHERE problems_fts MATCH ?)' : ''})`);
        params.push(like, like, like, like, like, like, cfId, ...(ftsExpr ? [ftsExpr] : []));
      } else if (ftsExpr && !cleanQ.includes(':') && !cleanQ.includes('/')) {
        where.push('(p.id = ? OR p.rowid IN (SELECT rowid FROM problems_fts WHERE problems_fts MATCH ?))');
        params.push(cfId, ftsExpr);
      } else {
        const like = `%${cleanQ}%`;
        where.push('(p.id LIKE ? OR p.code LIKE ? OR p.title LIKE ?)');
        params.push(like, like, like);
      }
    }

    const whereSql = where.length > 0 ? `WHERE ${where.join(' AND ')}` : '';
    const total = catalog.catalogDb.prepare(`SELECT COUNT(*) AS c ${fromSql} ${whereSql}`).get(...params).c;
    if (!total && cleanQ && !filters.corrected) {
      const corrected = correctSpelling(cleanQ, titleWords());
      if (corrected) {
        const found = catalog.queryProblems({ ...filters, q: corrected, corrected });
        if (found.total) return { ...found, corrected };
      }
    }
    // With a search the best fit comes first, otherwise the curriculum and then the easier problems.
    const byFit = cleanQ ? 'search_rank(?, p.id, p.code, p.title, p.platform), ' : '';
    const rows = catalog.catalogDb.prepare(
      `SELECT p.* ${fromSql} ${whereSql} ORDER BY ${byFit}p.is_baseline_604 DESC, ${cleanQ ? 'p.solves DESC, ' : ''}p.rating_num IS NULL, p.rating_num ASC, p.id ASC LIMIT ? OFFSET ?`
    ).all(...params, ...(cleanQ ? [cleanQ] : []), limit, offset);

    return { total, items: rows.map(normalizeDbProblemRow) };
  };

  /**
   * Draw unseen non-interactive blind Codeforces candidates from the 7,966-task blind pool (or fallback to full 11,598 CF pool).
   */
  catalog.drawCfCandidates = ({ targetBand, count = 2, excludeIds = new Set(), excludeGroupKeys = new Set(), blindFirst = true, offlineOnly = true } = {}) => {
    const picked = [];
    const seenGroups = new Set(excludeGroupKeys);
    const seenIds = new Set(excludeIds);

    const tryBand = (band, requireOffline) => {
      if (catalog.catalogDb) {
        const offlineClause = requireOffline ? 'AND has_offline = 1' : '';
        const rows = catalog.catalogDb.prepare(
          `SELECT * FROM problems
           WHERE platform = 'Codeforces' AND rating_num = ? AND is_interactive = 0 AND role != 'Guided' ${offlineClause}
           ORDER BY is_blind_pool DESC, solves DESC, id ASC
           LIMIT 120`
        ).all(band);
        for (const row of rows) {
          if (seenIds.has(row.id) || seenGroups.has(row.group_key)) continue;
          seenIds.add(row.id);
          seenGroups.add(row.group_key);
          picked.push(normalizeDbProblemRow(row));
          if (picked.length >= count) return;
        }
      } else {
        const rows = catalog.problems
          .filter((p) => p.platform === 'Codeforces' && p.rating === band && !p.isInteractive && p.role !== 'Guided')
          .sort((a, b) => (blindFirst ? (b.isBlindPool ? 1 : 0) - (a.isBlindPool ? 1 : 0) : 0));
        for (const p of rows) {
          if (seenIds.has(p.id) || seenGroups.has(p.groupKey)) continue;
          seenIds.add(p.id);
          seenGroups.add(p.groupKey);
          picked.push(p);
          if (picked.length >= count) return;
        }
      }
    };

    for (const delta of [0, 100, -100, 200, -200, 300, -300, 400, -400]) {
      tryBand(targetBand + delta, offlineOnly);
      if (picked.length >= count) break;
    }
    if (picked.length < count && offlineOnly) {
      for (const delta of [0, 100, -100, 200, -200, 300, -300, 400, -400]) {
        tryBand(targetBand + delta, false);
        if (picked.length >= count) break;
      }
    }
    return picked;
  };

  catalog.queryArchivedContests = ({ platform = '', division = '', q = '', offlineOnly = true, limit = 40, offset = 0 } = {}) => {
    if (!catalog.catalogDb) return { total: 0, contests: [] };
    const where = [];
    const params = [];
    if (offlineOnly) where.push('offline_task_count = task_count AND task_count > 0');
    if (platform) { where.push('platform = ?'); params.push(platform); }
    if (division) { where.push('division = ?'); params.push(division); }
    if (q && String(q).trim()) {
      const like = `%${String(q).trim()}%`;
      where.push('(title LIKE ? OR contest_id LIKE ? OR key LIKE ?)');
      params.push(like, like, like);
    }
    const whereSql = where.length > 0 ? `WHERE ${where.join(' AND ')}` : '';
    const total = catalog.catalogDb.prepare(`SELECT COUNT(*) AS c FROM archived_contests ${whereSql}`).get(...params).c;
    const rows = catalog.catalogDb.prepare(
      `SELECT * FROM archived_contests ${whereSql} ORDER BY start_date DESC, key DESC LIMIT ? OFFSET ?`
    ).all(...params, Math.min(20000, Number(limit || 40)), Math.max(0, Number(offset || 0)));

    return {
      total,
      contests: rows.map((r) => ({
        key: r.key,
        platform: r.platform,
        contestId: r.contest_id,
        title: r.title,
        division: r.division,
        startDate: r.start_date,
        durationMin: r.duration_min,
        scoringRule: r.scoring_rule,
        url: r.url,
        taskCount: r.task_count,
        offlineTaskCount: r.offline_task_count ?? 0,
        allOffline: (r.offline_task_count ?? 0) === r.task_count && r.task_count > 0
      }))
    };
  };

  catalog.getArchivedContest = (key) => {
    if (!catalog.catalogDb) return null;
    const row = catalog.catalogDb.prepare('SELECT * FROM archived_contests WHERE key = ?').get(String(key));
    if (!row) return null;
    const tasks = catalog.catalogDb.prepare(
      'SELECT slot_order, slot, problem_id, task_url FROM archived_contest_tasks WHERE contest_key = ? ORDER BY slot_order ASC'
    ).all(row.key);
    return {
      key: row.key,
      platform: row.platform,
      contestId: row.contest_id,
      title: row.title,
      division: row.division,
      startDate: row.start_date,
      durationMin: row.duration_min,
      scoringRule: row.scoring_rule,
      url: row.url,
      taskCount: tasks.length,
      problemIds: tasks.map((t) => t.problem_id),
      slots: tasks.map((t) => ({ slot: t.slot, problemId: t.problem_id, taskUrl: t.task_url }))
    };
  };

  catalog.close = () => {
    if (catalog.catalogDb) {
      try { catalog.catalogDb.close(); } catch {}
    }
  };
}

export function loadCatalog(catalogPath = DEFAULT_CATALOG_PATH, catalogDbPath = DEFAULT_CATALOG_DB_PATH) {
  let text;
  try {
    text = readFileSync(catalogPath, 'utf8');
  } catch (err) {
    throw new CatalogValidationError([`Could not read curriculum catalog at "${catalogPath}": ${err.message}`]);
  }
  let parsed;
  try {
    parsed = JSON.parse(text);
  } catch (err) {
    throw new CatalogValidationError([`Malformed curriculum JSON: ${err.message}`]);
  }
  const catalog = validateAndIndexCatalog(parsed);

  // Attach compiled 64,317-problem read-only SQLite library if present!
  if (catalogDbPath && existsSync(catalogDbPath)) {
    const db = new DatabaseSync(catalogDbPath, { readOnly: true });
    catalog.catalogDb = db;
    let rank = null;
    let ranked = null;
    db.function('search_rank', { deterministic: true }, (query, id, code, title, platform) => {
      if (query !== ranked) { rank = makeRanker(query); ranked = query; }
      return rank(id, code, title, platform);
    });
    catalog.hasFullLibrary = true;

    const metaRows = Object.fromEntries(db.prepare('SELECT key, value FROM meta').all().map((r) => [r.key, r.value]));
    catalog.collections = db.prepare('SELECT * FROM collections').all();
    catalog.provenance = db.prepare('SELECT * FROM provenance ORDER BY id ASC').all();

    // Hydrate baseline 604 in-memory map with offline local_path, has_offline, difficulty, review_path, group_key, and tags from catalog.db
    for (const [id, baseProb] of catalog.problemsById.entries()) {
      const dbRow = db.prepare('SELECT local_path, review_path, has_offline, difficulty_score, difficulty_tier, difficulty_label, group_key, tags, is_blind_pool FROM problems WHERE id = ?').get(id);
      if (dbRow) {
        baseProb.localPath = dbRow.local_path || '';
        baseProb.reviewPath = dbRow.review_path || '';
        baseProb.hasOffline = Boolean(dbRow.has_offline || dbRow.local_path);
        baseProb.difficultyScore = dbRow.difficulty_score ?? 1400;
        baseProb.difficultyTier = dbRow.difficulty_tier || 'Medium';
        baseProb.difficultyLabel = dbRow.difficulty_label || 'Medium';
        baseProb.groupKey = dbRow.group_key || id;
        baseProb.tags = dbRow.tags ? dbRow.tags.split('|').map((s) => s.trim()).filter(Boolean) : [];
        if (dbRow.is_blind_pool) baseProb.isBlindPool = true;
      }
    }

    const totalArch = db.prepare('SELECT COUNT(*) AS c FROM archived_contests').get().c;
    const offlineBlindCnt = db.prepare('SELECT COUNT(*) AS c FROM problems WHERE is_blind_pool = 1 AND has_offline = 1').get().c;
    const offlineCompleteCnt = Number(metaRows.offline_complete_contests || 0);
    const externalOnlyCnt = Math.max(0, Number(metaRows.total_problems || 64317) - Number(metaRows.offline_readings || 0));
    catalog.inventory.fullLibraryProblems = Number(metaRows.total_problems || 64317);
    catalog.inventory.collectionCount = catalog.collections.length;
    catalog.inventory.offlineReadingsCount = Number(metaRows.offline_readings || 0);
    catalog.inventory.externalOnlyCount = externalOnlyCnt;
    catalog.inventory.libraryLocalReadingsCount = Number(metaRows.library_local_readings || 0);
    catalog.inventory.extraPublicStatementsCount = Number(metaRows.extra_public_statements || 0);
    catalog.inventory.offlineCompleteContestsCount = offlineCompleteCnt;
    catalog.inventory.offlineBlindPoolCount = offlineBlindCnt;
    catalog.inventory.editorialRefsCount = Number(metaRows.editorial_refs || 0);
    catalog.inventory.blindPoolCount = Number(metaRows.blind_pool_count || 0);
    catalog.inventory.archivedContestsCount = totalArch;
    catalog.inventory.aliasCount = Number(metaRows.alias_count || 0);
  }

  return catalog;
}

export function ratingToStage(rating) {
  if (!rating || rating <= 800) return 'A';
  if (rating <= 1100) return 'B';
  if (rating <= 1400) return 'C';
  if (rating <= 1700) return 'D';
  if (rating <= 1900) return 'E';
  if (rating <= 2200) return 'F';
  return 'G';
}

export function stageToDefaultBand(stage) {
  const map = { A: 800, B: 1000, C: 1300, D: 1600, E: 1850, F: 2100, G: 2400 };
  return map[stage] || 800;
}

/**
 * Strip all spoilers (tags, objective, editorial reviewPath, home module, blind titles)
 * whenever viewing a problem in spoiler-free mode or active Fair Mode contest.
 */
export function sanitizeProblemForView(problem, { spoilerFree = true, contestActive = false, hideBlindTitle = false } = {}) {
  const mustHide = spoilerFree || contestActive;
  const displayTitle = (contestActive || (hideBlindTitle && problem.isBlindPool))
    ? `${problem.platform} ${problem.externalId}`
    : problem.title;

  // Offline reading copy is allowed for statement reading (Papers/ or IOI/), NEVER Solutions/!
  const safeLocalPath = (!contestActive && problem.localPath && !problem.localPath.startsWith('Solutions/'))
    ? problem.localPath
    : '';

  return {
    id: problem.id,
    platform: problem.platform,
    externalId: problem.externalId,
    title: displayTitle,
    series: contestActive ? problem.platform : problem.series,
    url: problem.url,
    rating: contestActive ? null : problem.rating,
    ratingLabel: contestActive ? '' : (problem.ratingLabel || (problem.rating !== null && problem.rating !== undefined ? String(problem.rating) : '')),
    difficultyScore: contestActive ? null : (problem.difficultyScore ?? 1400),
    difficultyTier: contestActive ? '' : (problem.difficultyTier || 'Medium'),
    difficultyLabel: contestActive ? 'Hidden' : (problem.difficultyLabel || 'Medium'),
    access: problem.access || 'Free',
    format: problem.format || '',
    hasOfflineReading: Boolean(problem.hasOffline || problem.localPath),
    localPath: safeLocalPath,
    hasEditorial: Boolean(problem.reviewPath),
    reviewPath: mustHide ? null : (problem.reviewPath || null),
    tags: mustHide ? [] : (problem.tags || []),
    stage: mustHide ? null : problem.stage,
    home: mustHide ? null : problem.home,
    prerequisites: mustHide ? [] : (problem.prerequisites || []),
    extraPrerequisites: mustHide ? [] : (problem.extraPrerequisites || []),
    objective: mustHide ? null : problem.objective,
    role: contestActive ? 'Contest task' : (mustHide ? (problem.isBlindPool ? 'Blind candidate' : 'Practice') : problem.role),
    isBaseline604: Boolean(problem.isBaseline604),
    isBlindPool: Boolean(problem.isBlindPool),
    exposedByCurriculum: Boolean(problem.exposedByCurriculum),
    sourceCheck: problem.sourceCheck || '',
    solutionReview: problem.solutionReview || '',
    spoilersHidden: mustHide
  };
}

export function isAllowlistedUrl(urlString, catalog) {
  try {
    const parsed = new URL(urlString);
    if (parsed.protocol !== 'https:') return false;
    return catalog.allowedHosts.has(parsed.hostname);
  } catch {
    return false;
  }
}

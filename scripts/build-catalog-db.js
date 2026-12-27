import { DatabaseSync } from 'node:sqlite';
import { readFileSync, readdirSync, existsSync, rmSync, mkdirSync } from 'node:fs';
import path from 'node:path';
import { fileURLToPath } from 'node:url';
import { cleanStatement } from '../src/core/saved-statements.js';

const __dirname = path.dirname(fileURLToPath(import.meta.url));
const ROOT = path.resolve(__dirname, '..');
const SUMMIT_DATA_PATH = path.join(ROOT, 'data', 'Summit-Data.json');
const DEFAULT_LIBRARY_DIR = process.env.SUMMIT_LIBRARY_DIR
  || path.resolve(ROOT, '..', 'Summit Library', 'Collection');
const EXTRA_STMT_DB_PATH = path.join(ROOT, 'data', 'extra-statements.db');
const SITE_STMT_DB_PATH = path.join(ROOT, 'data', 'site-statements.db');
const PROJECT_EULER_PATH = path.join(ROOT, 'data', 'project-euler.json');
const PROBLEM_SET_PATH = path.join(ROOT, 'data', 'problem-set.json');
const DSA_PATH = path.join(ROOT, 'data', 'dsa.json');
const PROBLEM_SET_STATEMENTS_PATH = path.join(ROOT, 'data', 'problem-set-statements.json');
const LEETCODE_STATEMENTS_PATH = path.join(ROOT, 'data', 'leetcode-statements.json');
const UPDATES_PATH = path.join(ROOT, 'data', 'catalog-updates.json');
const OUT_DB_PATH = process.env.SUMMIT_CATALOG_OUT
  || path.join(ROOT, 'data', 'catalog.db');

function parseCsv(text) {
  const rows = [];
  let row = [];
  let field = '';
  let inQuotes = false;
  for (let i = 0; i < text.length; i++) {
    const ch = text[i];
    if (inQuotes) {
      if (ch === '"') {
        if (text[i + 1] === '"') { field += '"'; i++; }
        else inQuotes = false;
      } else {
        field += ch;
      }
    } else if (ch === '"') {
      inQuotes = true;
    } else if (ch === ',') {
      row.push(field);
      field = '';
    } else if (ch === '\r') {
      continue;
    } else if (ch === '\n') {
      row.push(field);
      if (row.length > 1 || row[0] !== '') rows.push(row);
      row = [];
      field = '';
    } else {
      field += ch;
    }
  }
  if (field !== '' || row.length > 0) {
    row.push(field);
    rows.push(row);
  }
  if (rows.length === 0) return [];
  const header = rows[0].map((h) => h.replace(/^\uFEFF/, '').trim());
  return rows.slice(1).map((r) => {
    const obj = {};
    for (let j = 0; j < header.length; j++) obj[header[j]] = r[j] ?? '';
    return obj;
  });
}

function scoreToTier(score) {
  if (score < 1200) return 'Easy';
  if (score < 1600) return 'Medium';
  if (score < 2000) return 'Hard';
  if (score < 2300) return 'Expert';
  if (score < 2600) return 'Master';
  return 'Grandmaster';
}

function computeDifficulty(o, { ratingNum, ratingLabel, stage, solves, slot, series, extraText }) {
  const plat = String(o.platform || '');
  const s = String(series || '').toLowerCase();
  const sl = String(slot || '').toUpperCase().replace(/[^A-Z]/g, '');

  // 1. Codeforces
  if (plat === 'Codeforces') {
    if (ratingNum !== null && ratingNum >= 800 && ratingNum <= 3500) {
      return { score: ratingNum, tier: scoreToTier(ratingNum), label: `${ratingNum} · ${scoreToTier(ratingNum)}` };
    }
    const slotBase = { A: 800, B: 1100, C: 1400, D: 1700, E: 2000, F: 2300, G: 2500, H: 2700 }[sl[0]] ?? 1400;
    let est = slotBase;
    if (s.includes('div. 4')) est = Math.max(800, slotBase - 200);
    else if (s.includes('div. 3')) est = Math.max(800, slotBase - 100);
    else if (s.includes('div. 1') && !s.includes('div. 2')) est = Math.min(3200, slotBase + 700);
    if (solves !== null) {
      if (solves >= 15000) est = Math.min(est, 900);
      else if (solves >= 6000) est = Math.round((est + 1100) / 2);
      else if (solves < 100) est = Math.max(est, 2300);
      else if (solves < 400) est = Math.max(est, 1900);
    }
    est = Math.round(est / 100) * 100;
    return { score: est, tier: scoreToTier(est), label: `~${est} · ${scoreToTier(est)}` };
  }

  // 2. AtCoder
  if (plat === 'AtCoder') {
    if (ratingNum !== null) {
      const clamped = Math.max(400, Math.min(3500, ratingNum));
      const cfEq = Math.max(800, Math.min(3400, Math.round((clamped + 300) / 100) * 100));
      const displayNum = Math.max(100, ratingNum);
      return { score: cfEq, tier: scoreToTier(cfEq), label: `AC ${displayNum} · ${scoreToTier(cfEq)}` };
    }
    let est = 1400;
    const codeL = String(o.code || '').toLowerCase();
    if (codeL.startsWith('dp_')) {
      const idx = Math.max(0, (codeL.charCodeAt(3) || 97) - 97);
      est = idx <= 4 ? 1100 : idx <= 11 ? 1500 : idx <= 18 ? 1900 : 2250;
    } else if (codeL.startsWith('practice2_')) {
      est = 1900;
    } else if (codeL.startsWith('typical90_')) {
      est = 1600;
    } else if (/^abc/.test(codeL) || s.includes('abc')) {
      est = { A: 800, B: 900, C: 1100, D: 1350, E: 1650, F: 1950, G: 2250, H: 2500 }[sl[0]] ?? 1300;
    } else if (/^arc/.test(codeL) || s.includes('arc')) {
      est = { A: 1400, B: 1750, C: 2050, D: 2350, E: 2650, F: 2900 }[sl[0]] ?? 1900;
    } else if (/^agc/.test(codeL) || s.includes('agc')) {
      est = { A: 1850, B: 2250, C: 2550, D: 2800, E: 3000, F: 3200 }[sl[0]] ?? 2400;
    } else {
      est = { A: 1100, B: 1400, C: 1700, D: 2000, E: 2300, F: 2550 }[sl[0]] ?? 1600;
    }
    return { score: est, tier: scoreToTier(est), label: `~${est} · ${scoreToTier(est)}` };
  }

  // 3. LeetCode (100% official Easy / Medium / Hard)
  if (plat === 'LeetCode') {
    const rl = String(ratingLabel || '').toLowerCase();
    if (rl === 'easy') return { score: 1000, tier: 'Easy', label: 'Easy' };
    if (rl === 'hard') return { score: 1900, tier: 'Hard', label: 'Hard' };
    return { score: 1450, tier: 'Medium', label: 'Medium' };
  }

  // 4. Kattis (100% official 1.0 - 9.9 scale)
  if (plat === 'Kattis') {
    const nums = String(ratingLabel || '').match(/\d+(?:\.\d+)?/g);
    const val = nums && nums.length > 0
      ? nums.reduce((a, b) => a + Number(b), 0) / nums.length
      : (ratingNum ?? 3.5);
    const est = Math.max(800, Math.min(2800, Math.round((700 + val * 220) / 50) * 50));
    const shown = ratingLabel || val.toFixed(1);
    return { score: est, tier: scoreToTier(est), label: `${shown} · ${scoreToTier(est)}` };
  }

  // 5. DMOJ (100% official point scale 1p - 50p)
  if (plat === 'DMOJ') {
    const pts = ratingNum !== null ? ratingNum : 10;
    let est = 1400;
    if (pts <= 3) est = 850;
    else if (pts <= 5) est = 1050;
    else if (pts <= 7) est = 1300;
    else if (pts <= 10) est = 1550;
    else if (pts <= 12) est = 1800;
    else if (pts <= 15) est = 2050;
    else if (pts <= 20) est = 2300;
    else if (pts <= 30) est = 2550;
    else est = 2800;
    return { score: est, tier: scoreToTier(est), label: `${pts}p · ${scoreToTier(est)}` };
  }

  // 6. CodeChef (official rating OR calibrated from solves count)
  if (plat === 'CodeChef') {
    if (ratingNum !== null && ratingNum >= 100 && ratingNum <= 4000) {
      return { score: ratingNum, tier: scoreToTier(ratingNum), label: `${ratingNum} · ${scoreToTier(ratingNum)}` };
    }
    let est = 1600;
    if (solves !== null) {
      if (solves >= 10000) est = 900;
      else if (solves >= 5000) est = 1100;
      else if (solves >= 2500) est = 1400;
      else if (solves >= 1000) est = 1750;
      else if (solves >= 400) est = 2050;
      else if (solves >= 150) est = 2350;
      else if (solves >= 40) est = 2600;
      else est = 2800;
    }
    return { score: est, tier: scoreToTier(est), label: `~${est} · ${scoreToTier(est)}` };
  }

  // 7. USACO (official Bronze / Silver / Gold / Platinum division)
  if (plat === 'USACO') {
    if (s.includes('bronze')) return { score: 1000, tier: 'Easy', label: 'Bronze · Easy' };
    if (s.includes('silver')) return { score: 1450, tier: 'Medium', label: 'Silver · Medium' };
    if (s.includes('gold')) return { score: 1850, tier: 'Hard', label: 'Gold · Hard' };
    if (s.includes('platinum')) return { score: 2350, tier: 'Master', label: 'Platinum · Master' };
    return { score: 1700, tier: 'Hard', label: 'USACO · Hard' };
  }

  // 8. CSES (mapped directly from authoritative Summit Stage A..G)
  if (plat === 'CSES' && !String(o.contest ?? '')) {
    const stMap = { A: 950, B: 1250, C: 1500, D: 1750, E: 1950, F: 2150, G: 2400 };
    const est = stMap[stage] || 1500;
    return { score: est, tier: scoreToTier(est), label: `~${est} · ${scoreToTier(est)}` };
  }

  // 9. IOI
  if (plat === 'IOI') {
    const codeL = String(o.code || '').toLowerCase();
    const est = /[14]$/.test(codeL) ? 2200 : /[25]$/.test(codeL) ? 2400 : 2600;
    return { score: est, tier: scoreToTier(est), label: `IOI · ${scoreToTier(est)}` };
  }

  // 10. ICPC World Finals and regionals
  if (plat === 'ICPC') {
    if (!s.startsWith('world finals')) return { score: 1900, tier: 'Hard', label: 'Regional · Hard' };
    return { score: 2400, tier: 'Master', label: 'World Finals · Master' };
  }

  if (plat === 'Other contests') return { score: 1900, tier: 'Hard', label: 'Local contest · Hard' };

  // 11. Library Checker (calibrated by algorithmic domain)
  if (plat === 'Library Checker') {
    if (s === 'sample') return { score: 850, tier: 'Easy', label: 'Sample · Easy' };
    if (s === 'big_integer' || s === 'other') return { score: 1500, tier: 'Medium', label: 'LibCheck · Medium' };
    if (s === 'tree' || s === 'graph' || s === 'string') return { score: 1900, tier: 'Hard', label: 'LibCheck · Hard' };
    if (s === 'data_structure' || s === 'number_theory') return { score: 2100, tier: 'Expert', label: 'LibCheck · Expert' };
    return { score: 2400, tier: 'Master', label: 'LibCheck · Master' };
  }

  // 12. oj.uz (National & International Olympiads)
  if (plat === 'oj.uz') {
    if (s.includes('coci')) return { score: 1800, tier: 'Hard', label: 'COCI · Hard' };
    if (s.includes('koi') || s.includes('noi')) return { score: 2050, tier: 'Expert', label: `${series || 'Olympiad'} · Expert` };
    if (s.includes('ioi') || s.includes('apio') || s.includes('izho')) return { score: 2450, tier: 'Master', label: `${series || 'Olympiad'} · Master` };
    return { score: 2250, tier: 'Expert', label: `${series || 'Olympiad'} · Expert` };
  }

  // 13. SPOJ (statement-keyword & constraint heuristic)
  if (plat === 'SPOJ') {
    const txt = String(extraText || '').toLowerCase();
    let est = 1450;
    if (/segment tree|fenwick|suffix|heavy-light|centroid|treap|fft|flow|matching|convex hull|mobius|bitmask|sqrt/.test(txt)) {
      est = 1950;
    } else if (/dynamic programming|shortest path|dijkstra|bfs|dfs|graph|tree|binary search|prime|modulo|gcd|combinator/.test(txt)) {
      est = 1500;
    } else if (txt.length > 0 && txt.length < 480) {
      est = 1050;
    }
    return { score: est, tier: scoreToTier(est), label: `~${est} · ${scoreToTier(est)}` };
  }

  // 14. Project Euler (log-scaled estimate from official "Solved By" count)
  if (plat === 'Project Euler') {
    let est = 1600;
    if (solves !== null && solves > 0) {
      if (solves >= 200000) est = 800;
      else if (solves >= 100000) est = 900;
      else if (solves >= 50000) est = 1100;
      else if (solves >= 25000) est = 1300;
      else if (solves >= 12000) est = 1500;
      else if (solves >= 6000) est = 1700;
      else if (solves >= 3000) est = 1900;
      else if (solves >= 1500) est = 2100;
      else if (solves >= 700) est = 2300;
      else if (solves >= 350) est = 2500;
      else if (solves >= 150) est = 2700;
      else est = 2900;
    }
    return { score: est, tier: scoreToTier(est), label: `~${est} · ${scoreToTier(est)}` };
  }

  // 15. Problem set (bronze, silver, gold, platinum arrive in ratingLabel)
  if (plat === 'Problem set') {
    const est = { bronze: 1000, silver: 1400, gold: 1800, platinum: 2100 }[ratingLabel];
    return { score: est, tier: scoreToTier(est), label: `~${est} · ${scoreToTier(est)}` };
  }

  return { score: 1400, tier: 'Medium', label: '~1400 · Medium' };
}

function ratingToStage(rating) {
  if (rating === null || rating === undefined || !Number.isFinite(rating)) return null;
  if (rating <= 800) return 'A';
  if (rating <= 1100) return 'B';
  if (rating <= 1400) return 'C';
  if (rating <= 1700) return 'D';
  if (rating <= 1900) return 'E';
  if (rating <= 2200) return 'F';
  return 'G';
}

function compareSlots(a, b) {
  const sA = String(a || '');
  const sB = String(b || '');
  const mA = sA.match(/^([A-Za-z]*)(\d*)(.*)$/);
  const mB = sB.match(/^([A-Za-z]*)(\d*)(.*)$/);
  if (mA && mB) {
    if (mA[1] !== mB[1]) return mA[1].localeCompare(mB[1]);
    const nA = mA[2] ? Number(mA[2]) : -1;
    const nB = mB[2] ? Number(mB[2]) : -1;
    if (nA !== nB) return nA - nB;
  }
  return sA.localeCompare(sB);
}

console.log('Building Summit 2.0 compiled catalog SQLite database...');
console.log('Library source:', DEFAULT_LIBRARY_DIR);

if (!existsSync(path.join(DEFAULT_LIBRARY_DIR, 'Data', 'Questions.jsonl'))) {
  throw new Error(`Questions.jsonl not found under "${DEFAULT_LIBRARY_DIR}". Set SUMMIT_LIBRARY_DIR.`);
}

const t0 = performance.now();
const summitData = JSON.parse(readFileSync(SUMMIT_DATA_PATH, 'utf8'));

// Index baseline 604 from Summit-Data.json so every module mapping, prereq, and exposure flag is preserved verbatim!
const baselinePracticeMap = new Map(summitData.practice.map((p) => [p.id, p]));
const baselineCfMap = new Map(summitData.codeforces.map((p) => [p.id, p]));

// Load Blind candidates (7,966 CF + LeetCode blind)
const blindCfSet = new Set();
const blindCfRows = parseCsv(readFileSync(path.join(DEFAULT_LIBRARY_DIR, 'Study', 'Blind candidates.csv'), 'utf8'));
for (const r of blindCfRows) {
  if (r.Key) blindCfSet.add(r.Key.trim());
}
const blindLcSet = new Set();
const lcBlindPath = path.join(DEFAULT_LIBRARY_DIR, 'Data', 'LeetCode blind.csv');
if (existsSync(lcBlindPath)) {
  for (const r of parseCsv(readFileSync(lcBlindPath, 'utf8'))) {
    const k = (r.Key || r.ID || (r.Number ? `LeetCode:${r.Number}` : '')).trim();
    if (k) blindLcSet.add(k);
  }
}

// Practice problems of Learn lessons: the lesson gives their technique away, so they cannot be blind candidates.
const learnPracticeSet = new Set();
const learnArticlesDir = path.join(ROOT, 'learn', 'articles');
if (existsSync(learnArticlesDir)) {
  for (const rel of readdirSync(learnArticlesDir, { recursive: true })) {
    if (path.basename(rel) !== 'article.json') continue;
    const article = JSON.parse(readFileSync(path.join(learnArticlesDir, rel), 'utf8'));
    for (const p of article.practice || []) learnPracticeSet.add(p.id);
  }
}

// Contests and problems published since the library snapshot (scripts/update-catalog.py)
const updates = existsSync(UPDATES_PATH)
  ? JSON.parse(readFileSync(UPDATES_PATH, 'utf8'))
  : { problems: {}, contests: [], cf_tasks: {}, atcoder_slots: [], leetcode_slots: [], other_contests: [], aliases: {} };

// Load Codeforces aliases (Primary key -> Alternative key)
const aliasRows = parseCsv(readFileSync(path.join(DEFAULT_LIBRARY_DIR, 'Data', 'Codeforces aliases.csv'), 'utf8'));
const aliasToPrimary = new Map();
for (const r of aliasRows) {
  const pri = (r['Primary key'] || '').trim();
  const alt = (r['Alternative key'] || '').trim();
  if (pri && alt) aliasToPrimary.set(alt, pri);
}
for (const [alt, pri] of Object.entries(updates.aliases)) aliasToPrimary.set(alt, pri);

// Load Coverage Summary & Provenance
const coverageSummary = parseCsv(readFileSync(path.join(DEFAULT_LIBRARY_DIR, 'Data', 'Coverage summary.csv'), 'utf8'));
const provenanceRows = parseCsv(readFileSync(path.join(DEFAULT_LIBRARY_DIR, 'Data', 'Provenance.csv'), 'utf8'));

// Load additional permitted public offline statements (if fetched via scripts/fetch-public-statements.py)
const extraStatementsMap = new Map();
if (existsSync(EXTRA_STMT_DB_PATH)) {
  const extraDb = new DatabaseSync(EXTRA_STMT_DB_PATH, { readOnly: true });
  for (const r of extraDb.prepare('SELECT problem_id, source, format, time_limit, memory_limit, content_text FROM extra_statements').all()) {
    if (r.problem_id && r.content_text && r.content_text.trim().length >= 40) {
      extraStatementsMap.set(r.problem_id, r);
    }
  }
  extraDb.close();
  console.log(`Loaded ${extraStatementsMap.size} extra public offline statements from ${EXTRA_STMT_DB_PATH}`);
}

// Statements from the sites that allow it (scripts/fetch-site-statements.py, then build-site-statements.py). Only on this computer.
if (existsSync(SITE_STMT_DB_PATH)) {
  const siteDb = new DatabaseSync(SITE_STMT_DB_PATH, { readOnly: true });
  for (const r of siteDb.prepare('SELECT * FROM extra_statements').all()) {
    if (extraStatementsMap.has(r.problem_id)) continue;
    extraStatementsMap.set(r.problem_id, r.format === 'HTML' ? { ...r, content_text: cleanStatement(r.content_text) } : r);
  }
  siteDb.close();
}

// Statements in Summit's own words, written by scripts/write-leetcode-statements.py
for (const [id, text] of Object.entries(JSON.parse(readFileSync(LEETCODE_STATEMENTS_PATH, 'utf8')))) {
  extraStatementsMap.set(id, { source: 'Summit (own wording)', format: 'Text', content_text: text });
}

// Problems of the DSA Map, also in Summit's own words (scripts/build-dsa.js)
for (const p of JSON.parse(readFileSync(DSA_PATH, 'utf8')).flatMap((t) => t.problems)) {
  extraStatementsMap.set(`Problem set:${p.slug}`, { source: 'Summit (own wording)', format: 'Text', content_text: p.statement });
}

// The other Problem set statements, as the source site wrote them (scripts/fetch-problem-set-statements.py). Only on this computer.
if (existsSync(PROBLEM_SET_STATEMENTS_PATH)) {
  for (const [id, s] of Object.entries(JSON.parse(readFileSync(PROBLEM_SET_STATEMENTS_PATH, 'utf8')))) {
    extraStatementsMap.set(id, { source: 'AlgoBlazer', format: 'HTML', time_limit: s.time_limit, memory_limit: s.memory_limit, content_text: cleanStatement(s.html) });
  }
}

// Recreate catalog.db cleanly
mkdirSync(path.dirname(OUT_DB_PATH), { recursive: true });
if (existsSync(OUT_DB_PATH)) rmSync(OUT_DB_PATH);
if (existsSync(`${OUT_DB_PATH}-wal`)) rmSync(`${OUT_DB_PATH}-wal`);
if (existsSync(`${OUT_DB_PATH}-shm`)) rmSync(`${OUT_DB_PATH}-shm`);

const db = new DatabaseSync(OUT_DB_PATH);
db.exec(`
  PRAGMA journal_mode = OFF;
  PRAGMA synchronous = OFF;
  PRAGMA temp_store = MEMORY;

  CREATE TABLE meta (
    key TEXT PRIMARY KEY,
    value TEXT NOT NULL
  );

  CREATE TABLE collections (
    name TEXT PRIMARY KEY,
    judge_records INTEGER NOT NULL,
    offline_readings INTEGER NOT NULL,
    solution_refs INTEGER NOT NULL,
    explanation TEXT NOT NULL
  );

  CREATE TABLE provenance (
    id INTEGER PRIMARY KEY AUTOINCREMENT,
    source TEXT NOT NULL,
    address TEXT NOT NULL,
    scope TEXT NOT NULL
  );

  CREATE TABLE aliases (
    alt_id TEXT PRIMARY KEY,
    primary_id TEXT NOT NULL
  );

  CREATE TABLE problems (
    id TEXT PRIMARY KEY,
    platform TEXT NOT NULL,
    code TEXT NOT NULL,
    title TEXT NOT NULL,
    url TEXT NOT NULL,
    series TEXT NOT NULL DEFAULT '',
    rating_num INTEGER,
    rating_label TEXT NOT NULL DEFAULT '',
    difficulty_score INTEGER NOT NULL DEFAULT 1400,
    difficulty_tier TEXT NOT NULL DEFAULT 'Medium',
    difficulty_label TEXT NOT NULL DEFAULT 'Medium',
    tags TEXT NOT NULL DEFAULT '',
    source TEXT NOT NULL DEFAULT '',
    local_path TEXT NOT NULL DEFAULT '',
    review_path TEXT NOT NULL DEFAULT '',
    has_offline INTEGER NOT NULL DEFAULT 0,
    group_key TEXT NOT NULL,
    solves INTEGER,
    contest_id TEXT NOT NULL DEFAULT '',
    slot TEXT NOT NULL DEFAULT '',
    published_date TEXT NOT NULL DEFAULT '',
    format TEXT NOT NULL DEFAULT '',
    access TEXT NOT NULL DEFAULT 'Free',
    is_interactive INTEGER NOT NULL DEFAULT 0,
    is_baseline_604 INTEGER NOT NULL DEFAULT 0,
    is_original_ladder INTEGER NOT NULL DEFAULT 0,
    is_blind_pool INTEGER NOT NULL DEFAULT 0,
    exposed_by_curriculum INTEGER NOT NULL DEFAULT 0,
    home_module TEXT,
    stage TEXT,
    prerequisites_json TEXT NOT NULL DEFAULT '[]',
    extra_prereqs_json TEXT NOT NULL DEFAULT '[]',
    objective TEXT NOT NULL DEFAULT '',
    role TEXT NOT NULL DEFAULT 'Practice',
    source_check TEXT NOT NULL DEFAULT '',
    solution_review TEXT NOT NULL DEFAULT ''
  );

  CREATE TABLE extra_statements (
    problem_id TEXT PRIMARY KEY,
    source TEXT NOT NULL,
    format TEXT NOT NULL,
    time_limit TEXT NOT NULL DEFAULT '',
    memory_limit TEXT NOT NULL DEFAULT '',
    content_text TEXT NOT NULL
  );

  CREATE TABLE archived_contests (
    key TEXT PRIMARY KEY,
    platform TEXT NOT NULL,
    contest_id TEXT NOT NULL,
    title TEXT NOT NULL,
    division TEXT NOT NULL DEFAULT '',
    start_date TEXT NOT NULL DEFAULT '',
    duration_min INTEGER NOT NULL,
    scoring_rule TEXT NOT NULL,
    url TEXT NOT NULL DEFAULT '',
    task_count INTEGER NOT NULL DEFAULT 0,
    offline_task_count INTEGER NOT NULL DEFAULT 0
  );

  CREATE TABLE archived_contest_tasks (
    contest_key TEXT NOT NULL,
    slot_order INTEGER NOT NULL,
    slot TEXT NOT NULL,
    problem_id TEXT NOT NULL,
    task_url TEXT NOT NULL DEFAULT '',
    PRIMARY KEY (contest_key, slot_order)
  );
`);

db.exec('BEGIN');

// 1. Insert collections & provenance
const insCol = db.prepare('INSERT INTO collections (name, judge_records, offline_readings, solution_refs, explanation) VALUES (?, ?, ?, ?, ?)');
for (const c of coverageSummary) {
  insCol.run(c.Collection, Number(c['Judge records'] || 0), Number(c['Distinct offline readings'] || 0), Number(c['Distinct solution references'] || 0), c.Explanation || '');
}
insCol.run('Other contests', 0, 0, 0, 'University, provincial and open contests from the ICPC contest archive that are not part of ICPC');
const insProv = db.prepare('INSERT INTO provenance (source, address, scope) VALUES (?, ?, ?)');
for (const p of provenanceRows) {
  insProv.run(p.Source || '', p.Address || '', p.Scope || '');
}
const insAlias = db.prepare('INSERT OR REPLACE INTO aliases (alt_id, primary_id) VALUES (?, ?)');
for (const [alt, pri] of aliasToPrimary.entries()) {
  insAlias.run(alt, pri);
}

// 2. Insert the problems of Questions.jsonl, with newer ratings and solve counts, then those published since
const questions = readFileSync(path.join(DEFAULT_LIBRARY_DIR, 'Data', 'Questions.jsonl'), 'utf8').split(/\r?\n/)
  .filter((line) => line.trim())
  .map((line) => {
    const o = JSON.parse(line);
    const newer = updates.problems[o.id];
    delete updates.problems[o.id];
    return { ...o, ...newer };
  })
  .concat(Object.values(updates.problems).map((o) => ({ ...o, isNew: true })));
const insProb = db.prepare(`
  INSERT INTO problems (
    id, platform, code, title, url, series, rating_num, rating_label,
    difficulty_score, difficulty_tier, difficulty_label, tags, source,
    local_path, review_path, has_offline, group_key, solves, contest_id, slot, published_date, format,
    access, is_interactive, is_baseline_604, is_original_ladder, is_blind_pool,
    exposed_by_curriculum, home_module, stage, prerequisites_json, extra_prereqs_json,
    objective, role, source_check, solution_review
  ) VALUES (?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?)
`);
const insExtra = db.prepare(`
  INSERT OR REPLACE INTO extra_statements (problem_id, source, format, time_limit, memory_limit, content_text)
  VALUES (?, ?, ?, ?, ?, ?)
`);

const problemIds = new Set();
const offlineProblemIds = new Set();
const cfTasksByContest = new Map();
let totalInserted = 0;
let localLibraryCount = 0;
let extraStmtCount = 0;
let offlineCount = 0;
let reviewCount = 0;
let blindCount = 0;

for (const o of questions) {
  const id = String(o.id);
  problemIds.add(id);

  const basePractice = baselinePracticeMap.get(id);
  const baseCf = baselineCfMap.get(id);
  const isBaseline = (basePractice || baseCf) ? 1 : 0;
  const isOriginalLadder = baseCf ? 1 : 0;

  let ratingNum = null;
  let ratingLabel = '';
  if (typeof o.rating === 'number' && Number.isFinite(o.rating)) {
    ratingNum = Math.round(o.rating);
    ratingLabel = String(ratingNum);
  } else if (typeof o.rating === 'string' && o.rating.trim() !== '') {
    const trimmed = o.rating.trim();
    if (/^-?\d+(\.\d+)?$/.test(trimmed)) {
      ratingNum = Math.round(Number(trimmed));
      ratingLabel = String(ratingNum);
    } else {
      ratingLabel = trimmed; // e.g., LeetCode "Easy" / "Medium" / "Hard"
    }
  }
  if (ratingNum === null && baseCf?.rating) {
    ratingNum = baseCf.rating;
    ratingLabel = String(ratingNum);
  }

  const tagsStr = String(o.tags || '');
  const isInteractive = tagsStr.toLowerCase().includes('interactive') ? 1 : 0;
  const isBlind = (((blindCfSet.has(id) || blindLcSet.has(id)) && !learnPracticeSet.has(id)) || baseCf?.role === 'Blind A' || baseCf?.role === 'Blind B') ? 1 : 0;
  if (isBlind) blindCount++;

  const localPath = String(o.local || '');
  const reviewPath = String(o.review || '');
  const extraStmt = (!localPath && extraStatementsMap.has(id)) ? extraStatementsMap.get(id) : null;
  const hasOffline = (localPath || extraStmt) ? 1 : 0;
  if (localPath) localLibraryCount++;
  if (extraStmt) {
    extraStmtCount++;
    insExtra.run(id, extraStmt.source, extraStmt.format, extraStmt.time_limit || '', extraStmt.memory_limit || '', extraStmt.content_text);
  }
  if (hasOffline) {
    offlineCount++;
    offlineProblemIds.add(id);
  }
  if (reviewPath) reviewCount++;

  // Canonical group key unifies Codeforces aliases!
  const rawGroup = String(o.group || id);
  const groupKey = aliasToPrimary.get(id) || aliasToPrimary.get(rawGroup) || rawGroup;

  const homeModule = basePractice?.home || o.module || null;
  const stage = homeModule ? homeModule[0] : (o.platform === 'Codeforces' ? ratingToStage(ratingNum) : null);
  const prereqs = basePractice?.prerequisites || [];
  const extraPrereqs = basePractice?.extra || [];
  const objective = basePractice?.objective || o.objective || '';
  const role = basePractice?.role || baseCf?.role || o.role || (isBlind ? 'Blind candidate' : 'Practice');
  const exposedByCur = basePractice?.role === 'Exposed B08 example' ? 1 : 0;
  const solves = (o.solves !== undefined && o.solves !== '' && o.solves !== null && Number.isFinite(Number(o.solves)))
    ? Math.round(Number(o.solves))
    : null;
  const access = String(o.access || (o.role === 'Premium' ? 'Premium' : 'Free'));
  const contestId = o.contest !== undefined && o.contest !== null ? String(o.contest) : '';
  const slot = String(o.slot || '');
  const finalSeries = String(basePractice?.series || o.series || '');
  const diff = computeDifficulty(o, {
    ratingNum,
    ratingLabel,
    stage,
    solves,
    slot,
    series: finalSeries,
    extraText: extraStmt?.content_text || ''
  });

  insProb.run(
    id,
    String(o.platform),
    String(o.code || id.split(':').slice(1).join(':')),
    String(o.title || id),
    String(o.url || ''),
    finalSeries,
    ratingNum,
    ratingLabel,
    diff.score,
    diff.tier,
    diff.label,
    tagsStr,
    String(o.source || ''),
    localPath,
    reviewPath,
    hasOffline,
    groupKey,
    solves,
    contestId,
    slot,
    String(o.date || ''),
    String(o.format || (extraStmt ? extraStmt.format : '')),
    access,
    isInteractive,
    isBaseline,
    isOriginalLadder,
    isBlind,
    exposedByCur,
    homeModule,
    stage,
    JSON.stringify(prereqs),
    JSON.stringify(extraPrereqs),
    objective,
    role,
    basePractice?.sourceCheck || baseCf?.sourceCheck || (o.isNew ? `Indexed from ${o.source} (${updates.read_at})` : 'Indexed from Astra 64,317 Library (2026-12-17)'),
    basePractice?.solutionReview || ''
  );
  totalInserted++;

  if (o.platform === 'Codeforces' && contestId && slot) {
    if (!cfTasksByContest.has(contestId)) cfTasksByContest.set(contestId, []);
    cfTasksByContest.get(contestId).push({ slot, id, url: String(o.url || '') });
  }
}
// Whole task lists: the snapshot had a task shared by two divisions in only one of them.
for (const [cid, tasks] of Object.entries(updates.cf_tasks)) {
  cfTasksByContest.set(cid, tasks.map(([slot, id, url]) => ({ slot, id, url })));
}

// 2b. Optionally merge Project Euler archive (data/project-euler.json + extra_statements)
let peInserted = 0;
let peOffline = 0;
if (existsSync(PROJECT_EULER_PATH)) {
  const peData = JSON.parse(readFileSync(PROJECT_EULER_PATH, 'utf8'));
  const peList = Array.isArray(peData.problems) ? peData.problems : [];
  for (const p of peList) {
    const id = String(p.id);
    if (problemIds.has(id)) continue;
    problemIds.add(id);
    const solves = Number.isFinite(Number(p.solves)) ? Math.round(Number(p.solves)) : null;
    const extraStmt = extraStatementsMap.get(id) || null;
    const hasOffline = extraStmt ? 1 : 0;
    if (extraStmt) {
      extraStmtCount++;
      peOffline++;
      offlineCount++;
      offlineProblemIds.add(id);
      insExtra.run(id, extraStmt.source, extraStmt.format, extraStmt.time_limit || '', extraStmt.memory_limit || '', extraStmt.content_text);
    }
    const diff = computeDifficulty({ platform: 'Project Euler', code: p.code }, {
      ratingNum: null,
      ratingLabel: '',
      stage: null,
      solves,
      slot: '',
      series: 'Project Euler Archive',
      extraText: extraStmt?.content_text || ''
    });
    const vol = Math.floor((Number(p.num || p.code) - 1) / 100) * 100 + 1;
    const series = `Project Euler (#${vol}–${vol + 99})`;
    const cleanPeTitle = String(p.title)
      .replace(/\\text\{([^}]*)\}/g, '$1')
      .replace(/\\times/g, '×')
      .replace(/\\cdot/g, '·')
      .replace(/\\le/g, '≤')
      .replace(/\\ge/g, '≥')
      .replace(/\\dots/g, '…')
      .replace(/\\bmod/g, 'mod')
      .replace(/\$/g, '')
      .replace(/\s+/g, ' ')
      .trim();
    insProb.run(
      id,
      'Project Euler',
      String(p.code),
      `PE ${p.code}: ${cleanPeTitle}`,
      String(p.url || `https://projecteuler.net/problem=${p.code}`),
      series,
      null,
      '',
      diff.score,
      diff.tier,
      diff.label,
      'math | number theory | project euler',
      'Project Euler (CC BY-NC-SA)',
      '',
      '',
      hasOffline,
      id,
      solves,
      '',
      '',
      String(p.published_date || ''),
      extraStmt ? extraStmt.format : 'Judge link',
      'Free',
      0,
      0,
      0,
      0,
      0,
      null,
      null,
      '[]',
      '[]',
      '',
      'Practice',
      'Indexed from projecteuler.net/minimal=problems (CC BY-NC-SA)',
      ''
    );
    totalInserted++;
    peInserted++;
  }
  if (peInserted > 0) {
    insCol.run(
      'Project Euler',
      peInserted,
      peOffline,
      0,
      'All published Project Euler problems from projecteuler.net/archives. Main problem statements are CC BY-NC-SA (non-commercial study, attribution required). Difficulty tiers are estimated from official solve counts.'
    );
    insProv.run(
      'Project Euler',
      'https://projecteuler.net/archives',
      `${peInserted} published problems (${peOffline} offline CC BY-NC-SA main statements via minimal=<id>; no bonus problems or solutions)`
    );
  }
}

// 2c. Problem set (data/problem-set.json). A statement that is not here is read from the source page when the problem is opened.
const problemSet = JSON.parse(readFileSync(PROBLEM_SET_PATH, 'utf8'));
let problemSetOffline = 0;
for (const p of problemSet.problems) {
  const diff = computeDifficulty({ platform: 'Problem set' }, { ratingLabel: p.level });
  const own = extraStatementsMap.get(p.id);
  if (own) {
    extraStmtCount++;
    offlineCount++;
    offlineProblemIds.add(p.id);
    insExtra.run(p.id, own.source, own.format, own.time_limit || '', own.memory_limit || '', own.content_text);
    problemSetOffline++;
  }
  insProb.run(p.id, 'Problem set', p.code, p.title, p.url, 'Problem set', null, '', diff.score, diff.tier, diff.label, p.topics.join(' | '), 'Problem set',
    '', '', own ? 1 : 0, p.id, null, '', '', p.date, own ? own.format : 'Judge link', 'Free', 0, 0, 0, 0, 0, null, null, '[]', '[]', '', 'Practice', `Indexed from ${problemSet.source}`, '');
  totalInserted++;
}
insCol.run('Problem set', problemSet.count, 0, 0, 'Practice problems with a function to write. Levels are estimated.');
insProv.run('Problem set', problemSet.source, `${problemSet.count} problems: titles, levels, topics and links`);

// 3. Build Real Archived Official Contests (Codeforces + AtCoder ABC/ARC/AGC/DP/ACL + LeetCode Weekly/Biweekly!)
const insContest = db.prepare(`
  INSERT OR IGNORE INTO archived_contests
  (key, platform, contest_id, title, division, start_date, duration_min, scoring_rule, url, task_count, offline_task_count)
  VALUES (?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?)
`);
const insContestTask = db.prepare(`
  INSERT OR IGNORE INTO archived_contest_tasks (contest_key, slot_order, slot, problem_id, task_url)
  VALUES (?, ?, ?, ?, ?)
`);

const contestsCsv = parseCsv(readFileSync(path.join(DEFAULT_LIBRARY_DIR, 'Data', 'Contests.csv'), 'utf8'))
  .concat(updates.contests.map(([Platform, ID, Contest, date, seconds, Link]) => (
    { Platform, ID, Contest, 'Start date UTC or year': date, 'Duration seconds': seconds, Link })));
const atcoderContestMeta = new Map();
let cfContestCount = 0;

for (const c of contestsCsv) {
  const plat = (c.Platform || '').trim();
  const cid = (c.ID || '').trim();
  const title = (c.Contest || '').trim();
  const date = (c['Start date UTC or year'] || '').trim();
  const durSec = Number(c['Duration seconds'] || 7200);
  const durMin = Math.max(30, Math.min(360, Math.round(durSec / 60)));
  const link = (c.Link || '').trim();

  if (plat === 'Codeforces') {
    const tasks = cfTasksByContest.get(cid);
    if (!tasks) continue;
    tasks.sort((a, b) => compareSlots(a.slot, b.slot));
    const key = `cf:${cid}`;
    let div = 'CF';
    if (/Div\.\s*4/i.test(title)) div = 'Div. 4';
    else if (/Div\.\s*3/i.test(title)) div = 'Div. 3';
    else if (/Div\.\s*1\s*\+\s*Div\.\s*2/i.test(title)) div = 'Div. 1+2';
    else if (/Div\.\s*1/i.test(title)) div = 'Div. 1';
    else if (/Div\.\s*2/i.test(title)) div = 'Div. 2';
    else if (/Educational/i.test(title)) div = 'Edu';
    const offCnt = tasks.filter((t) => offlineProblemIds.has(t.id)).length;
    insContest.run(key, 'Codeforces', cid, title, div, date, durMin, 'icpc_20m_penalty', link, tasks.length, offCnt);
    tasks.forEach((t, idx) => insContestTask.run(key, idx + 1, t.slot, t.id, t.url));
    cfContestCount++;
  } else if (plat === 'AtCoder') {
    atcoderContestMeta.set(cid, { title, date, durMin, link });
  }
}

// AtCoder contest slots (800+ ABC/ARC/AGC + Educational DP + Library Practice!)
const acSlotRows = parseCsv(readFileSync(path.join(DEFAULT_LIBRARY_DIR, 'Data', 'AtCoder contest slots.csv'), 'utf8'))
  .concat(updates.atcoder_slots.map(([Contest, Slot, Key, url]) => ({ Contest, Slot, Key, 'Contest task URL': url })));
const acTasksByContest = new Map();
for (const r of acSlotRows) {
  const cid = (r.Contest || '').trim();
  const slot = (r.Slot || '').trim();
  const pid = (r.Key || '').trim();
  const turl = (r['Contest task URL'] || '').trim();
  if (!cid || !pid || !problemIds.has(pid)) continue;
  if (!acTasksByContest.has(cid)) acTasksByContest.set(cid, []);
  acTasksByContest.get(cid).push({ slot, id: pid, url: turl });
}

let acContestCount = 0;
for (const [cid, tasks] of acTasksByContest.entries()) {
  // Keep numbered ABC, ARC, AGC, Educational DP, Library Practice, and contests present in Contests.csv
  const meta = atcoderContestMeta.get(cid);
  const isNumbered = /^(abc|arc|agc)\d{3}$/i.test(cid);
  if (!isNumbered && cid !== 'dp' && cid !== 'practice2' && !meta) continue;
  tasks.sort((a, b) => compareSlots(a.slot, b.slot));
  const key = `atcoder:${cid}`;
  let div = 'AtCoder';
  if (/^abc/i.test(cid)) div = 'ABC';
  else if (/^arc/i.test(cid)) div = 'ARC';
  else if (/^agc/i.test(cid)) div = 'AGC';
  else if (cid === 'dp') div = 'Educational DP';
  else if (cid === 'practice2') div = 'Library Practice';

  const title = meta?.title || `AtCoder ${cid.toUpperCase()}`;
  const durMin = meta?.durMin || (div === 'ABC' ? 100 : div === 'ARC' ? 120 : 150);
  const link = meta?.link || `https://atcoder.jp/contests/${cid}`;
  const offCnt = tasks.filter((t) => offlineProblemIds.has(t.id)).length;
  insContest.run(key, 'AtCoder', cid, title, div, meta?.date || '', durMin, 'atcoder_5m_penalty', link, tasks.length, offCnt);
  tasks.forEach((t, idx) => insContestTask.run(key, idx + 1, t.slot, t.id, t.url));
  acContestCount++;
}

// LeetCode Weekly & Biweekly contests
const lcContestRows = parseCsv(readFileSync(path.join(DEFAULT_LIBRARY_DIR, 'Data', 'LeetCode contests.csv'), 'utf8'))
  .concat(updates.leetcode_slots.map(([Contest, date, Slot, Number, URL, slug]) => ({ Contest, 'Date UTC': date, Slot, Number, URL, slug })));
const lcByContest = new Map();
for (const r of lcContestRows) {
  const cname = (r.Contest || '').trim();
  const num = (r.Number || '').trim();
  const pid = `LeetCode:${num}`;
  if (!cname || !problemIds.has(pid)) continue;
  if (!lcByContest.has(cname)) lcByContest.set(cname, { date: r['Date UTC'] || '', slug: r.slug, tasks: [] });
  lcByContest.get(cname).tasks.push({ slot: String(r.Slot || ''), id: pid, url: r.URL || '' });
}
let lcContestCount = 0;
for (const [cname, obj] of lcByContest.entries()) {
  if (obj.tasks.length < 2) continue;
  obj.tasks.sort((a, b) => compareSlots(a.slot, b.slot));
  const slug = obj.slug || cname.toLowerCase().replace(/[^a-z0-9]+/g, '-').replace(/^-|-$/g, '');
  const key = `lc:${slug}`;
  const div = cname.startsWith('Biweekly') ? 'Biweekly' : 'Weekly';
  const offCnt = obj.tasks.filter((t) => offlineProblemIds.has(t.id)).length;
  insContest.run(key, 'LeetCode', slug, `LeetCode ${cname}`, div, obj.date, 90, 'leetcode_5m_penalty', `https://leetcode.com/contest/${slug}/`, obj.tasks.length, offCnt);
  obj.tasks.forEach((t, idx) => insContestTask.run(key, idx + 1, `Q${t.slot}`, t.id, t.url));
  lcContestCount++;
}

// Contests of the other judges
let otherContestCount = 0;
for (const c of updates.other_contests) {
  const tasks = c.tasks.filter(([, pid]) => problemIds.has(pid));
  if (!tasks.length) continue;
  const offCnt = tasks.filter(([, pid]) => offlineProblemIds.has(pid)).length;
  insContest.run(c.key, c.platform, c.contest_id, c.title, c.division, c.date, c.minutes, c.rule, c.url, tasks.length, offCnt);
  tasks.forEach(([slot, pid, url], idx) => insContestTask.run(c.key, idx + 1, slot, pid, url));
  otherContestCount++;
}

// Also preserve the 3 named miniature fixtures from Review 01 for backward test compatibility!
const legacyMiniFixtures = [
  { key: 'cf_round_4_mini', plat: 'Codeforces', cid: '4', title: 'Codeforces Beta Round #4 (Mini Replay: A, C)', div: 'CF', date: '2010-03-11', dur: 60, rule: 'icpc_20m_penalty', url: 'https://codeforces.com/contest/4', ids: [['A', 'Codeforces:4/A'], ['C', 'Codeforces:4/C']] },
  { key: 'atcoder_dp_opening', plat: 'AtCoder', cid: 'dp', title: 'AtCoder Educational DP Contest (Opening Set: A–D)', div: 'Educational DP', date: '2019-01-06', dur: 100, rule: 'atcoder_5m_penalty', url: 'https://atcoder.jp/contests/dp', ids: [['A', 'AtCoder:dp_a'], ['B', 'AtCoder:dp_b'], ['C', 'AtCoder:dp_c'], ['D', 'AtCoder:dp_d']] },
  { key: 'atcoder_practice2_core', plat: 'AtCoder', cid: 'practice2', title: 'AtCoder Library Practice Contest (Core Set: A–C)', div: 'Library Practice', date: '2020-09-19', dur: 90, rule: 'atcoder_5m_penalty', url: 'https://atcoder.jp/contests/practice2', ids: [['A', 'AtCoder:practice2_a'], ['B', 'AtCoder:practice2_b'], ['C', 'AtCoder:practice2_c']] }
];
for (const f of legacyMiniFixtures) {
  const offCnt = f.ids.filter(([, pid]) => offlineProblemIds.has(pid)).length;
  insContest.run(f.key, f.plat, f.cid, f.title, f.div, f.date, f.dur, f.rule, f.url, f.ids.length, offCnt);
  f.ids.forEach(([slot, pid], idx) => insContestTask.run(f.key, idx + 1, slot, pid, ''));
}

// Recompute per-collection counts cleanly (Summit Library Papers/IOI + Extra Public Statements)
db.exec(`
  UPDATE collections
  SET judge_records = (SELECT COUNT(*) FROM problems WHERE problems.platform = collections.name),
    offline_readings = COALESCE((
    SELECT SUM(has_offline) FROM problems WHERE problems.platform = collections.name
  ), 0);
`);

// 4. Create indexes & spoiler-free FTS5 index (excludes tags/objective/review_path!)
db.exec(`
  CREATE INDEX idx_prob_platform_rating ON problems(platform, rating_num);
  CREATE INDEX idx_prob_offline ON problems(has_offline, platform, rating_num);
  CREATE INDEX idx_prob_diff_tier ON problems(difficulty_tier, has_offline, difficulty_score);
  CREATE INDEX idx_prob_baseline ON problems(is_baseline_604, platform);
  CREATE INDEX idx_prob_blind ON problems(is_blind_pool, platform, rating_num);
  CREATE INDEX idx_prob_home ON problems(home_module);
  CREATE INDEX idx_prob_stage ON problems(stage);
  CREATE INDEX idx_prob_group ON problems(group_key);
  CREATE INDEX idx_prob_local ON problems(local_path) WHERE local_path != '';
  CREATE INDEX idx_prob_review ON problems(review_path) WHERE review_path != '';
  CREATE INDEX idx_contest_plat_div ON archived_contests(platform, division, start_date DESC);
  CREATE INDEX idx_contest_offline ON archived_contests(offline_task_count, task_count, platform, start_date DESC);
  CREATE INDEX idx_contest_tasks_pid ON archived_contest_tasks(problem_id);

  CREATE VIRTUAL TABLE problems_fts USING fts5(
    id, code, title, series, platform,
    content='problems', content_rowid='rowid',
    tokenize='unicode61'
  );
  INSERT INTO problems_fts(problems_fts) VALUES ('rebuild');
`);

const offlineCompleteContests = db.prepare('SELECT COUNT(*) AS c FROM archived_contests WHERE offline_task_count = task_count AND task_count > 0').get().c;
const insMeta = db.prepare('INSERT INTO meta (key, value) VALUES (?, ?)');
insMeta.run('catalog_schema', 'summit.library.2026-12-17');
insMeta.run('built_at', new Date().toISOString());
insMeta.run('total_problems', String(totalInserted));
insMeta.run('offline_readings', String(offlineCount));
insMeta.run('library_local_readings', String(localLibraryCount));
insMeta.run('extra_public_statements', String(extraStmtCount));
insMeta.run('offline_complete_contests', String(offlineCompleteContests));
insMeta.run('editorial_refs', String(reviewCount));
insMeta.run('blind_pool_count', String(blindCount));
insMeta.run('cf_contests', String(cfContestCount));
insMeta.run('atcoder_contests', String(acContestCount));
insMeta.run('leetcode_contests', String(lcContestCount));
insMeta.run('other_contests', String(otherContestCount));
insMeta.run('alias_count', String(aliasToPrimary.size));

const totalCollections = db.prepare('SELECT COUNT(*) AS c FROM collections').get().c;
db.exec('COMMIT');
db.exec('ANALYZE;');
db.close();

const elapsed = ((performance.now() - t0) / 1000).toFixed(2);
console.log(`DONE in ${elapsed}s -> ${OUT_DB_PATH}`);
console.log(`  Problems: ${totalInserted} (${totalCollections} collections, ${offlineCount} offline [${localLibraryCount} Summit Library + ${extraStmtCount} extra public], ${reviewCount} editorial refs, ${blindCount} blind candidates)`);
if (peInserted > 0) console.log(`  Project Euler: ${peInserted} added (${peOffline} offline statements)`);
console.log(`  Problem set: ${problemSet.count} added (${problemSetOffline} offline statements)`);
console.log(`  Archived contests: ${cfContestCount} Codeforces + ${acContestCount} AtCoder + ${lcContestCount} LeetCode + ${otherContestCount} of other judges (+ 3 mini fixtures); ${offlineCompleteContests} 100%-offline contests`);
console.log(`  Aliases: ${aliasToPrimary.size} Codeforces alias links`);

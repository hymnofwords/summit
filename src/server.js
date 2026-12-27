import http from 'node:http';
import { Worker } from 'node:worker_threads';
import { readFileSync, existsSync } from 'node:fs';
import os from 'node:os';
import path from 'node:path';
import { fileURLToPath } from 'node:url';
import { loadCatalog, sanitizeProblemForView, isAllowlistedUrl } from './core/catalog.js';
import { SavedStatements } from './core/saved-statements.js';
import { LANGUAGES, Translator } from './core/translator.js';
import { formatStatementHtml, formatStatementText, statementLimits } from './core/statement-html.js';
import { loadLadder } from './core/ladder.js';
import { loadDsa } from './core/dsa.js';
import { loadQuant } from './core/quant.js';
import { lessonLinks, lessonsOfDay } from './core/day-lessons.js';
import { createDayPlanner } from './core/day-plan.js';
import { loadLearn, ARTICLE_ID_RE, SECTION_ID_RE, SHELF_ID_RE, CARD_ID_RE, BOOK_CODE_RE } from './core/learn.js';
import { BookManager, resolveSafeSubpath, servePdfWithRange } from './core/book-reader.js';
import { APP_VERSION, SummitStorage } from './core/storage.js';
import { SummitEngine, BEGINNER_FOURTEEN_SESSIONS } from './core/engine.js';
import {
  TEMPLATES as IDE_TEMPLATES,
  detectToolchains,
  extractSamplesFromHtml,
  extractSamplesFromText,
  judgeNote,
  listLearnPracticePacks,
  getLearnPracticeTests
} from './core/runner.js';
import {
  getLessonBundle,
  checkIntuitionPrediction,
  gradeReadinessCheck,
  unlockLessonHint,
  verifyLessonTrace,
  recordLabExercise,
  gradeMasteryExam,
  computeB08Trace,
  computeDelayedB08Trace,
  computeA01Trace,
  computeA02Trace,
  computeA03Trace,
  computeA04Trace
} from './core/lessons.js';

const __dirname = path.dirname(fileURLToPath(import.meta.url));
const PUBLIC_DIR = path.resolve(__dirname, '../public');

/* The editor's slow first questions (which compilers, which practice packs) are answered
   while the login screen is up, not when the first problem is opened. */
let ideWarmed = false;
function warmIde() {
  if (ideWarmed) return;
  ideWarmed = true;
  setTimeout(() => {
    detectToolchains();
    listLearnPracticePacks(path.resolve(__dirname, '..'));
  }, 1000).unref();
}

const MIME_TYPES = {
  '.html': 'text/html; charset=utf-8',
  '.css': 'text/css; charset=utf-8',
  '.js': 'application/javascript; charset=utf-8',
  '.txt': 'text/plain; charset=utf-8',
  '.json': 'application/json; charset=utf-8',
  '.svg': 'image/svg+xml',
  '.woff2': 'font/woff2',
  '.pdf': 'application/pdf',
  '.png': 'image/png',
  '.jpg': 'image/jpeg',
  '.jpeg': 'image/jpeg',
  '.gif': 'image/gif',
  '.mp4': 'video/mp4'
};

const DEFAULT_OFFLINE_LIBRARY_DIR = process.env.SUMMIT_LIBRARY_DIR
  || path.resolve(__dirname, '..', '..', 'Summit Library', 'Collection');
// Kept outside the project: scripts/build-site-statements.py writes them, on this computer only.
const STATEMENT_PDF_DIR = process.env.SUMMIT_PDF_DIR
  || path.join(process.env.LOCALAPPDATA || path.join(os.homedir(), 'AppData', 'Local'), 'Summit2', 'statement-pdfs');
const DEFAULT_BOOKS_DIR = process.env.SUMMIT_BOOKS_DIR
  || path.resolve(__dirname, '..', '..', 'Books');

function sendJson(res, status, data) {
  const body = JSON.stringify(data);
  res.writeHead(status, {
    'Content-Type': 'application/json; charset=utf-8',
    'Cache-Control': 'no-store',
    'X-Content-Type-Options': 'nosniff'
  });
  res.end(body);
}

function readJsonBody(req, maxBytes = 10 * 1024 * 1024) {
  return new Promise((resolve, reject) => {
    let size = 0;
    const chunks = [];
    req.on('data', (chunk) => {
      size += chunk.length;
      if (size > maxBytes) {
        reject(new Error(`Request payload exceeds ${(maxBytes / (1024 * 1024)).toFixed(0)} MiB limit.`));
        req.destroy();
        return;
      }
      chunks.push(chunk);
    });
    req.on('end', () => {
      const text = Buffer.concat(chunks).toString('utf8').trim();
      if (!text) return resolve({});
      try {
        resolve(JSON.parse(text));
      } catch (err) {
        reject(new Error(`Invalid JSON body: ${err.message}`));
      }
    });
    req.on('error', reject);
  });
}

function escapeHtml(text) {
  return String(text ?? '')
    .replaceAll('&', '&amp;')
    .replaceAll('<', '&lt;')
    .replaceAll('>', '&gt;')
    .replaceAll('"', '&quot;')
    .replaceAll("'", '&#39;');
}

function sanitizeLocalHtmlSnippet(rawHtml, anchor = '', { spoilerFree = true } = {}) {
  let snippet = '';
  if (anchor) {
    const escapedAnchor = anchor.replace(/[.*+?^${}()|[\]\\]/g, '\\$&');
    const re = new RegExp(`<article\\s+id="${escapedAnchor}"[^>]*>([\\s\\S]*?)<\\/article>`, 'i');
    const m = rawHtml.match(re);
    if (m) snippet = m[1];
  }
  if (!snippet) {
    const mMain = rawHtml.match(/<main[^>]*>([\s\S]*?)<\/main>/i);
    snippet = mMain ? mMain[1].slice(0, 30000) : rawHtml.slice(0, 30000);
  }

  snippet = snippet
    .replace(/<script[\s\S]*?<\/script>/gi, '')
    .replace(/<iframe[\s\S]*?<\/iframe>/gi, '')
    .replace(/\son[a-z]+\s*=\s*("[^"]*"|'[^']*'|[^\s>]+)/gi, '')
    .replace(/<p>\s*<a[^>]*href="#top"[^>]*>[\s\S]*?<\/a>\s*<\/p>/gi, '')
    .replace(/<a[^>]*href="\.\.\/Index\/[^"]*"[^>]*>[\s\S]*?<\/a>/gi, '');

  if (spoilerFree) {
    snippet = snippet.replace(/<details[\s\S]*?<\/details>/gi, '');
  }

  // Ensure external links inside statements open safely in a new tab without replacing the app
  snippet = snippet.replace(/<a\s+([^>]*href="https?:\/\/[^"]*"[^>]*)>/gi, '<a $1 target="_blank" rel="noopener noreferrer">');

  return formatStatementHtml(snippet);
}

/** Limits above the body. `body` is formatted HTML. */
function withLimits(record, body) {
  const pills = statementLimits(record).map(([label, value]) => `<span class="pill">${label}: ${escapeHtml(value)}</span>`);
  return (pills.length ? `<div class="row" style="margin-bottom:10px">${pills.join(' ')}</div>\n` : '') + body;
}

// Compilation and synchronous child processes stay off the HTTP event loop.
// A disconnect cancels queued cases. Let the current child exit and the runner clean up.
function serveIdeRun(res, operation, body, stream, pack, isLocked) {
  const stop = new Int32Array(new SharedArrayBuffer(4));
  if (res.destroyed) return;
  const job = new Worker(new URL('./core/ide-worker.js', import.meta.url), {
    workerData: { operation, body, stop, stream, pack }
  });
  res.once('close', () => Atomics.store(stop, 0, 1));
  if (stream) res.writeHead(200, { 'Content-Type': 'application/x-ndjson', 'Cache-Control': 'no-store' });
  return new Promise(resolve => {
    const finish = (data, code = 200) => {
      if (res.destroyed || res.writableEnded) return;
      if (stream) res.end(JSON.stringify(data) + '\n');
      else sendJson(res, code, data.result || data);
    };
    let final;
    job.on('message', message => {
      if (message.item) {
        if (!res.destroyed) res.write(JSON.stringify(message) + '\n');
      } else final = message;
    });
    job.once('error', error => { final = { error: error.message }; });
    job.once('exit', code => {
      if (pack && isLocked()) finish({ error: 'Learn grading is locked in Fair Mode.' }, 403);
      else finish(final || { error: 'Judge ended before returning a result.' },
        code || !final ? 500 : final.error ? 400 : 200);
      resolve();
    });
  });
}

/** Run an exam program on its tests in the judge worker. */
function runExamProgram(code, tests) {
  return new Promise((resolve, reject) => {
    const job = new Worker(new URL('./core/ide-worker.js', import.meta.url), {
      workerData: {
        operation: 'run-learn-pack',
        body: { lang: 'cpp', code, timeLimitMs: 3000 },
        stop: new Int32Array(new SharedArrayBuffer(4)),
        pack: { tests }
      }
    });
    let final;
    job.on('message', (message) => { final = message; });
    job.once('error', reject);
    job.once('exit', () => (final?.result ? resolve(final.result) : reject(new Error(final?.error || 'Judge ended before returning a result.'))));
  });
}

/** Submitted source runs on this computer: accept it only from this local, same-origin window. */
function isLocalJsonRequest(req, res) {
  const host = req.headers.host || '';
  if (!/^(?:localhost|127\.0\.0\.1|\[::1\])(?::\d+)?$/i.test(host)
      || (req.headers.origin && req.headers.origin !== `http://${host}`)
      || (req.headers['sec-fetch-site'] && !['same-origin', 'none'].includes(req.headers['sec-fetch-site']))) {
    sendJson(res, 403, { error: 'Run code from this local Summit window.' });
    return false;
  }
  if (!/^application\/json(?:\s*;|$)/i.test(req.headers['content-type'] || '')) {
    sendJson(res, 415, { error: 'IDE requests require JSON.' });
    return false;
  }
  return true;
}

const safeJsonList = (text) => { try { return JSON.parse(text || '[]'); } catch { return []; } };

/** The calendar part of the day tracker: no lesson content and no private notes. */
function daySummary(t) {
  return t && {
    startDate: t.startDate,
    todayDate: t.todayDate,
    calendarDay: t.calendarDay,
    nextUncompletedDay: t.nextUncompletedDay,
    totalDays: t.totalDays,
    weekNumber: t.weekNumber,
    phaseNumber: t.phaseNumber,
    phaseShort: t.phaseShort,
    completedDaysCount: t.completedDaysCount,
    isTodayCompleted: t.isTodayCompleted,
    missedDaysCount: t.missedDaysCount
  };
}

/** Reads an optional Ladder level from a request. Undefined when absent, null when it is not one. */
function readLevel(ladder, value) {
  if (value === undefined || value === null || value === '') return undefined;
  return ladder?.levels[Number(value)] ?? null;
}

export function createSummitApp({
  dataDir = null,
  catalogPath = undefined,
  catalogDbPath = undefined,
  libraryDir = DEFAULT_OFFLINE_LIBRARY_DIR,
  learnDbPath = undefined,
  booksDir = DEFAULT_BOOKS_DIR,
  quantDir = undefined,
  quantBooksDir = undefined,
  nowFn = () => new Date()
} = {}) {
  const catalog = loadCatalog(catalogPath, catalogDbPath);
  const ladder = loadLadder();
  const dsa = loadDsa();
  const quant = loadQuant({
    ...(quantDir ? { quantDir } : {}),
    ...(quantBooksDir !== undefined ? { quantBooksDir } : {})
  });
  const learn = loadLearn(learnDbPath);
  const bookManager = new BookManager(booksDir);
  const storage = new SummitStorage(dataDir);
  const savedStatements = new SavedStatements(storage.rootDir);
  // The same problem on two sites is stored once.
  const storedAs = (problem) => {
    const extra = problem.localPath ? null : catalog.getExtraStatement(problem.id);
    return (extra?.format === 'Same problem' && catalog.getProblem(extra.content_text)) || problem;
  };
  const statementPdf = (extra) => {
    const [, name, page] = (extra?.format === 'PDF' && extra.content_text.match(/^([\da-f]+\.pdf)#page=(\d+)$/)) || [];
    const file = name && path.join(STATEMENT_PDF_DIR, name);
    return file && existsSync(file) ? { file, page: Number(page) } : null;
  };
  const translator = new Translator(storage.rootDir);
  const engine = new SummitEngine(storage, catalog, { nowFn, learnTasks: (moduleId) => learn.moduleProblemIds(moduleId) });
  const offlineLibraryDir = libraryDir && existsSync(libraryDir) ? path.resolve(libraryDir) : null;

  const planDay = ladder ? createDayPlanner(ladder, catalog, learn) : null;
  const planDays = (days) => {
    const options = {
      solved: new Set(storage.db.prepare("SELECT DISTINCT problem_id FROM attempts WHERE verdict = 'AC'").all().map((r) => r.problem_id)),
      band: storage.getProfile().practice_band,
      includeDrafts: storage.getLearnSettings().showDrafts
    };
    return days.map((day) => planDay(day, options));
  };

  const applyLevel = (level, startDate) => {
    ladder.setLevel(storage, level.phase, { startDate, todayDate: engine.todayKey(), nowIso: engine.nowIso() });
    engine.applyManualPlacement({ startingStage: level.stage, practiceBand: level.band, reason: `Ladder level: ${level.name}` });
  };

  let judgeJob = null;
  const server = http.createServer(async (req, res) => {
    try {
      const url = new URL(req.url, 'http://127.0.0.1');
      const pathname = url.pathname;
      const method = req.method || 'GET';

      res.setHeader('Content-Security-Policy', "default-src 'self'; script-src 'self'; style-src 'self' 'unsafe-inline'; img-src 'self' data:; connect-src 'self'; frame-ancestors 'none'");
      res.setHeader('Referrer-Policy', 'no-referrer');
      res.setHeader('X-Frame-Options', 'DENY');

      const runningContest = engine.getRunningContest();
      const contestActive = Boolean(runningContest && runningContest.status === 'running');

      // A window opened under another account must not save into the active one.
      const windowAccount = req.headers['x-summit-account'];
      if (method !== 'GET' && windowAccount && !pathname.startsWith('/api/accounts')
        && windowAccount !== storage.accountRegistry.activeAccountId) {
        return sendJson(res, 409, { error: 'This window belongs to another account. Nothing was saved. Reload the window to continue.' });
      }

      // ==================== HEALTH & BOOTSTRAP ====================
      if (method === 'GET' && pathname === '/api/health') {
        return sendJson(res, 200, {
          ok: true,
          app: 'Summit 2.0',
          version: APP_VERSION,
          catalogSchema: catalog.schema,
          inventory: catalog.inventory,
          dataDir: storage.dataDir,
          contestActive
        });
      }

      if (method === 'GET' && pathname === '/api/bootstrap') {
        warmIde();
        const profile = storage.getProfile();
        const todayDate = engine.todayKey();
        const account = storage.getAccountState(todayDate, engine.nowIso());
        const dayTracker = ladder ? daySummary(ladder.getDayTracker(storage, { startDate: account.startDate, todayDate })) : null;
        const activeTimers = storage.db.prepare('SELECT * FROM active_timers').all();
        const reviews = engine.getReviewQueue();
        const needsOnboarding = !profile.setup_completed && !profile.setup_blocked && profile.placement_status === 'not_started';
        return sendJson(res, 200, {
          profile,
          account,
          dayTracker,
          setupHidden: Boolean(profile.setup_completed),
          needsOnboarding,
          inventory: catalog.inventory,
          collections: catalog.collections,
          hasFullLibrary: catalog.hasFullLibrary,
          offlineLibraryAvailable: Boolean(offlineLibraryDir),
          stages: catalog.stages,
          levels: ladder ? ladder.levels.map(({ phase, name, about, startDay, endDay }) => ({ phase, name, about, startDay, endDay })) : [],
          dayLessons: contestActive || !dayTracker ? null : lessonsOfDay(ladder, learn, dayTracker.calendarDay, { includeDrafts: storage.getLearnSettings().showDrafts }),
          version: APP_VERSION,
          contestActive,
          runningContestId: contestActive ? runningContest.id : null,
          runningContestRemainingSec: contestActive ? Math.max(0, Math.floor((new Date(runningContest.expires_at).getTime() - engine.nowFn().getTime()) / 1000)) : 0,
          activeTimers,
          dueReviewCount: reviews.dueCount,
          beginnerSessions: BEGINNER_FOURTEEN_SESSIONS,
          archiveFixtures: engine.listArchiveFixtures({ limit: 30 }),
          dataDir: storage.dataDir,
          statementLanguage: LANGUAGES.find((l) => l.code === storage.getMeta('statement_language')) || null
        });
      }

      // ==================== ACCOUNTS, SETUP COMPLETION & FULL RESET ====================
      if (method === 'GET' && pathname === '/api/accounts') {
        const todayDate = engine.todayKey();
        const account = storage.getAccountState(todayDate, engine.nowIso());
        const profile = storage.getProfile();
        const dayTracker = ladder ? ladder.getDayTracker(storage, { startDate: account.startDate, todayDate }) : null;
        const stats = {
          attempts: storage.db.prepare('SELECT COUNT(*) AS c FROM attempts').get().c,
          completedDays: storage.db.prepare(`SELECT COUNT(*) AS c FROM ladder_day_progress WHERE status = 'done'`).get().c,
          completedSnippets: storage.db.prepare('SELECT COUNT(*) AS c FROM ladder_snippets WHERE completed = 1').get().c,
          modulesTouched: storage.db.prepare(`SELECT COUNT(*) AS c FROM module_progress WHERE status != 'not_started'`).get().c,
          contests: storage.db.prepare('SELECT COUNT(*) AS c FROM contests').get().c
        };
        return sendJson(res, 200, { account, profile, dayTracker: contestActive ? daySummary(dayTracker) : dayTracker, stats, contestActive });
      }

      if (method === 'POST' && pathname === '/api/accounts') {
        if (contestActive) {
          return sendJson(res, 403, { error: 'Finish or freeze the active timed contest before creating or switching accounts.' });
        }
        const body = await readJsonBody(req);
        const level = readLevel(ladder, body.level);
        if (level === null) return sendJson(res, 400, { error: 'Choose one of the Ladder levels.' });
        const todayDate = engine.todayKey();
        const nowIso = engine.nowIso();
        const created = storage.createAccount(
          {
            username: body.username,
            password: body.password,
            language: body.language,
            experienceLevel: level?.experience ?? body.experienceLevel,
            timezone: body.timezone
          },
          {
            todayDate,
            nowIso,
            claimDefaultIfUninitialized: Boolean(body.claimDefault)
          }
        );
        if (level) applyLevel(level, created.startDate);
        const account = level ? storage.getAccountState(engine.todayKey(), nowIso) : created;
        const profile = storage.getProfile();
        const dayTracker = ladder ? ladder.getDayTracker(storage, { startDate: account.startDate, todayDate: engine.todayKey() }) : null;
        return sendJson(res, 201, { account, profile, dayTracker });
      }

      const switchAccMatch = pathname.match(/^\/api\/accounts\/([^/]+)\/switch$/);
      if (method === 'POST' && switchAccMatch) {
        if (contestActive) {
          return sendJson(res, 403, { error: 'Finish or freeze the active timed contest before switching accounts.' });
        }
        const targetId = decodeURIComponent(switchAccMatch[1]);
        const { password } = await readJsonBody(req);
        if (targetId !== storage.accountRegistry.activeAccountId && !storage.verifyPassword(targetId, password)) {
          return sendJson(res, 401, { error: 'This account has a password. Sign out and log in to it.' });
        }
        const nowIso = engine.nowIso();
        const account = storage.switchAccount(targetId, { todayDate: engine.todayKey(), nowIso });
        const profile = storage.getProfile();
        const dayTracker = ladder ? ladder.getDayTracker(storage, { startDate: account.startDate, todayDate: engine.todayKey() }) : null;
        return sendJson(res, 200, { account, profile, dayTracker });
      }

      if (method === 'POST' && pathname === '/api/accounts/login') {
        if (!isLocalJsonRequest(req, res)) return;
        const body = await readJsonBody(req);
        const { id, known } = storage.findLogin(body.username, body.password);
        if (!id) return sendJson(res, known ? 401 : 404, { error: known ? 'Wrong password.' : 'No account has that name.' });
        if (id !== storage.accountRegistry.activeAccountId) {
          if (contestActive) {
            return sendJson(res, 403, { error: 'Finish or freeze the active timed contest before switching accounts.' });
          }
          storage.switchAccount(id, { todayDate: engine.todayKey(), nowIso: engine.nowIso() });
        }
        return sendJson(res, 200, { accountId: id });
      }

      // Outside /api/accounts, so a window left on another account cannot change this one's password.
      if (method === 'POST' && pathname === '/api/password') {
        if (!isLocalJsonRequest(req, res)) return;
        const body = await readJsonBody(req);
        const id = storage.accountRegistry.activeAccountId;
        if (!storage.verifyPassword(id, body.current)) return sendJson(res, 401, { error: 'The current password is wrong.' });
        storage.setPassword(id, body.password);
        return sendJson(res, 200, { hasPassword: Boolean(body.password) });
      }

      if (method === 'POST' && pathname === '/api/setup/level') {
        if (contestActive) return sendJson(res, 403, { error: 'Finish or freeze the active timed contest before changing your level.' });
        const level = readLevel(ladder, (await readJsonBody(req)).level);
        if (!level) return sendJson(res, 400, { error: 'Choose one of the Ladder levels.' });
        const startDate = storage.ensureAccountStartDate(engine.todayKey(), engine.nowIso());
        applyLevel(level, startDate);
        storage.updateProfile({ experience_level: level.experience }, engine.nowIso());
        const dayTracker = ladder.getDayTracker(storage, { startDate, todayDate: engine.todayKey() });
        return sendJson(res, 200, { level: level.phase, profile: storage.getProfile(), dayTracker });
      }

      if (method === 'POST' && pathname === '/api/setup/complete') {
        const nowIso = engine.nowIso();
        const todayDate = engine.todayKey();
        storage.ensureAccountStartDate(todayDate, nowIso);
        storage.setMeta('account_created', '1', nowIso);
        const profile = storage.updateProfile({ setup_completed: true, setup_blocked: false }, nowIso);
        const account = storage.getAccountState(todayDate, nowIso);
        return sendJson(res, 200, { profile, account, setupHidden: true });
      }

      if (method === 'POST' && pathname === '/api/account/reset') {
        if (contestActive) {
          return sendJson(res, 403, { error: 'Finish or freeze the active timed contest before resetting progress.' });
        }
        const body = await readJsonBody(req);
        if (String(body.confirmation ?? '') !== 'RESET') {
          return sendJson(res, 400, { error: 'Confirmation required: type RESET exactly to reset all progress.' });
        }
        const todayDate = engine.todayKey();
        const nowIso = engine.nowIso();
        const result = storage.resetProgress({ todayDate, nowIso });
        const dayTracker = ladder ? ladder.getDayTracker(storage, { startDate: result.account.startDate, todayDate }) : null;
        return sendJson(res, 200, { ...result, dayTracker });
      }

      // ==================== DRAFTS (R01-11) ====================
      if (method === 'GET' && pathname === '/api/drafts') {
        if (contestActive) return sendJson(res, 200, { draft: null, fairModeLocked: true });
        const key = url.searchParams.get('key') || '';
        return sendJson(res, 200, { draft: storage.getDraft(key) });
      }
      if (method === 'POST' && pathname === '/api/drafts') {
        const body = await readJsonBody(req);
        return sendJson(res, 200, storage.saveDraft(body.key, body.payload, engine.nowIso()));
      }

      // ==================== PROFILE, SETUP & PLACEMENT ====================
      if (method === 'PATCH' && pathname === '/api/profile') {
        const body = await readJsonBody(req);
        const updated = storage.updateProfile(body, engine.nowIso());
        return sendJson(res, 200, { profile: updated });
      }

      if (method === 'POST' && pathname === '/api/setup/check') {
        const body = await readJsonBody(req);
        return sendJson(res, 200, engine.evaluateSetupCheck(body));
      }

      if (method === 'POST' && pathname === '/api/placement/manual') {
        const body = await readJsonBody(req);
        return sendJson(res, 200, engine.applyManualPlacement(body));
      }

      if (method === 'POST' && pathname === '/api/placement/start') {
        const body = await readJsonBody(req);
        return sendJson(res, 200, engine.startPlacement(body));
      }

      if (method === 'POST' && pathname.startsWith('/api/placement/') && pathname.endsWith('/round')) {
        const sessionId = pathname.split('/')[3];
        const body = await readJsonBody(req);
        return sendJson(res, 200, engine.submitPlacementRound(sessionId, body.outcomes || [], body.crossCheck || null));
      }

      // ==================== 0 -> 2600+ DAY-BY-DAY LADDER DASHBOARD ====================
      // The Ladder and Today hold study content, snippets and private notes, so they close during a timed round.
      if (contestActive && (pathname.startsWith('/api/ladder/') || pathname === '/api/today' || pathname === '/api/today/item')) {
        if (method === 'GET' && (pathname === '/api/ladder/overview' || pathname === '/api/today')) {
          return sendJson(res, 200, { fairModeLocked: true, contestActive: true });
        }
        return sendJson(res, 403, { error: 'The Ladder and Today are locked while a timed contest is running.', fairModeLocked: true });
      }

      if (method === 'GET' && pathname === '/api/ladder/overview') {
        if (!ladder) return sendJson(res, 404, { error: '0 to 2600 Ladder dataset is not built yet. Run npm run build-ladder.' });
        const todayDate = engine.todayKey();
        const startDate = storage.ensureAccountStartDate(todayDate, engine.nowIso());
        const overview = ladder.getOverview(storage, { startDate, todayDate });
        [overview.currentDayObj] = planDays([overview.currentDayObj]);
        return sendJson(res, 200, overview);
      }

      if (method === 'GET' && pathname === '/api/ladder/days') {
        if (!ladder) return sendJson(res, 404, { error: '0 to 2600 Ladder dataset is not built yet.' });
        const phase = url.searchParams.get('phase');
        const week = url.searchParams.get('week');
        const day = url.searchParams.get('day');
        const kind = url.searchParams.get('kind') || '';
        const q = url.searchParams.get('q') || '';
        const limit = Number(url.searchParams.get('limit') || 80);
        const found = ladder.queryDays(storage, { phase, week, day, kind, q, limit });
        return sendJson(res, 200, { ...found, days: planDays(found.days) });
      }

      const ladderDayMatch = pathname.match(/^\/api\/ladder\/days\/(\d+)$/);
      if (method === 'POST' && ladderDayMatch) {
        if (!ladder) return sendJson(res, 404, { error: '0 to 2600 Ladder dataset is not built yet.' });
        const body = await readJsonBody(req);
        const resObj = ladder.setDayProgress(storage, Number(ladderDayMatch[1]), {
          completed: body.completed !== false,
          note: body.note
        }, engine.nowIso());
        return sendJson(res, 200, resObj);
      }

      if (method === 'POST' && pathname === '/api/ladder/snippets') {
        if (!ladder) return sendJson(res, 404, { error: '0 to 2600 Ladder dataset is not built yet.' });
        const body = await readJsonBody(req);
        return sendJson(res, 200, ladder.toggleSnippet(storage, body.snippetKey, body.completed !== false, engine.nowIso()));
      }

      if (method === 'POST' && pathname === '/api/ladder/gates') {
        if (!ladder) return sendJson(res, 404, { error: '0 to 2600 Ladder dataset is not built yet.' });
        const body = await readJsonBody(req);
        return sendJson(res, 200, ladder.saveGate(storage, body.phase, {
          passed: body.passed !== false,
          ratingAtGate: body.ratingAtGate,
          note: body.note
        }, engine.nowIso()));
      }

      // ==================== TODAY (AUTO-TRACKED DAY 1 -> DAY 2 -> ... + ADAPTIVE QUEUE) ====================
      if (method === 'GET' && pathname === '/api/today') {
        const sessionMode = url.searchParams.get('mode') || null;
        const regenerate = url.searchParams.get('regenerate') === '1';
        const todayDate = engine.todayKey();
        const account = storage.getAccountState(todayDate, engine.nowIso());
        const dayTracker = ladder ? ladder.getDayTracker(storage, { startDate: account.startDate, todayDate }) : null;
        const plan = engine.getTodayPlan({ sessionMode, regenerate });
        if (dayTracker) [dayTracker.todayDay] = planDays([dayTracker.todayDay]);
        return sendJson(res, 200, { plan, dayTracker, account, beginnerSessions: BEGINNER_FOURTEEN_SESSIONS });
      }

      if (method === 'POST' && pathname === '/api/today/item') {
        const body = await readJsonBody(req);
        const plan = engine.updateTodayItem(body.itemId, body.action);
        return sendJson(res, 200, { plan });
      }

      // ==================== LEARN LIBRARY, BOOK READER & USER STATE (§11, §12, §13, §15, §16) ====================
      if (pathname === '/api/learn' || pathname.startsWith('/api/learn/')) {
        // Strict Fair Mode guard on EVERY Learn route (§11 & §16.1)
        if (contestActive) {
          if (method === 'GET' && pathname === '/api/learn/overview') {
            return sendJson(res, 200, { fairModeLocked: true, contestActive: true });
          }
          return sendJson(res, 403, { error: 'Learn is locked while a timed contest is running.', fairModeLocked: true });
        }

        // Quant Trading: separate namespace, works without learn.db, locked by Fair Mode guard above
        if (pathname === '/api/learn/quant' || pathname.startsWith('/api/learn/quant/')) {
          if (method === 'GET' && (pathname === '/api/learn/quant' || pathname === '/api/learn/quant/overview')) {
            return sendJson(res, 200, quant.overview(storage, { today: engine.todayKey() }));
          }
          if (method === 'GET' && pathname === '/api/learn/quant/progress') {
            return sendJson(res, 200, quant.progress(storage, { today: engine.todayKey() }));
          }
          if (method === 'GET' && pathname.startsWith('/api/learn/quant/topic/')) {
            const topic = quant.getTopic(storage, pathname.slice('/api/learn/quant/topic/'.length), { today: engine.todayKey() });
            if (!topic) return sendJson(res, 404, { error: 'Unknown Quant topic ID.' });
            return sendJson(res, 200, topic);
          }
          if (method === 'GET' && pathname.startsWith('/api/learn/quant/fixture/')) {
            const fx = quant.getFixture(pathname.slice('/api/learn/quant/fixture/'.length));
            if (!fx) return sendJson(res, 404, { error: 'Unknown Quant fixture ID.' });
            return sendJson(res, 200, fx);
          }
          if (method === 'GET' && pathname.startsWith('/api/learn/quant/source/')) {
            const code = decodeURIComponent(pathname.slice('/api/learn/quant/source/'.length)).toUpperCase();
            const info = quant.resolveSourceAvailability(code);
            if (!info) return sendJson(res, 404, { error: 'Unknown Quant source ID.' });
            return sendJson(res, 200, info);
          }
          if (method === 'GET' && pathname.startsWith('/api/learn/quant/book/')) {
            const code = decodeURIComponent(pathname.slice('/api/learn/quant/book/'.length)).toUpperCase();
            const found = quant.getPrivateBookFile(code);
            if (!found) return sendJson(res, 404, { error: 'Local Quant book copy is not present on this machine.', code });
            if (found.kind === 'pdf') {
              servePdfWithRange(req, res, found.fullPath);
              return;
            }
            if (found.kind === 'epub' || found.kind === 'html') {
              const ch = quant.readBookChapter(code);
              if (!ch?.ok) return sendJson(res, 404, { error: 'Requested chapter could not be extracted from local book.', code });
              res.writeHead(200, {
                'Content-Type': 'text/html; charset=utf-8',
                'Content-Security-Policy': "default-src 'none'; style-src 'unsafe-inline'; img-src data:",
                'X-Content-Type-Options': 'nosniff',
                'Cache-Control': 'no-store'
              });
              res.end(ch.html);
              return;
            }
            return sendJson(res, 200, { code: found.bookCode, kind: found.kind, availableLocally: true, note: 'Open this local reference in your reader.' });
          }
          if (method === 'POST' && pathname === '/api/learn/quant/reading') {
            const body = await readJsonBody(req, 1024 * 1024);
            const result = quant.markReading(storage, {
              topicId: body.topicId,
              sectionKey: body.sectionKey,
              readMarked: Boolean(body.readMarked)
            });
            if (result.error) return sendJson(res, result.status || 400, { error: result.error });
            return sendJson(res, 200, result);
          }
          if (method === 'POST' && pathname === '/api/learn/quant/attempt') {
            const body = await readJsonBody(req, 1024 * 1024);
            const result = quant.submitAttempt(storage, {
              topicId: body.topicId,
              taskId: body.taskId,
              submitted: body.submitted,
              taskVersion: body.taskVersion,
              idempotencyKey: body.idempotencyKey || req.headers['idempotency-key'] || null,
              today: engine.todayKey()
            });
            if (result.error) return sendJson(res, result.status || 400, { error: result.error, code: result.code, problems: result.problems });
            return sendJson(res, 200, result);
          }
          const quantActions = new Map([['self-check', quant.selfCheck], ['hint', quant.nextHint], ['review/postpone', quant.postponeReview]]);
          const quantAction = method === 'POST' && quantActions.get(pathname.slice('/api/learn/quant/'.length));
          if (quantAction) {
            const body = await readJsonBody(req, 1024 * 1024);
            const result = quantAction(storage, { ...body, today: engine.todayKey() });
            if (result.error) return sendJson(res, result.status || 400, { error: result.error, code: result.code });
            return sendJson(res, 200, result);
          }
          if (method === 'POST' && pathname === '/api/learn/quant/reveal') {
            const body = await readJsonBody(req, 1024 * 1024);
            const result = quant.revealAnswer(storage, {
              topicId: body.topicId,
              taskId: body.taskId,
              reason: body.reason
            });
            if (result.error) return sendJson(res, result.status || 400, { error: result.error, code: result.code });
            return sendJson(res, 200, result);
          }
          if (method === 'POST' && pathname === '/api/learn/quant/project-review') {
            const body = await readJsonBody(req, 1024 * 1024);
            const result = quant.submitProjectReview(storage, { ...body, today: engine.todayKey() });
            if (result.error) return sendJson(res, result.status || 400, { error: result.error, code: result.code, problems: result.problems });
            return sendJson(res, 200, result);
          }
          return sendJson(res, 404, { error: `Quant route ${method} ${pathname} not found.` });
        }

        // DSA Map: works without learn.db
        if (method === 'GET' && pathname === '/api/learn/dsa') {
          return sendJson(res, 200, { tiers: dsa.map(storage) });
        }
        if (method === 'GET' && pathname.startsWith('/api/learn/dsa/')) {
          const topic = dsa.topic(storage, pathname.slice('/api/learn/dsa/'.length));
          if (!topic) return sendJson(res, 404, { error: 'This topic is not in the Data Structures and Algorithms Map.' });
          return sendJson(res, 200, { topic, tiers: dsa.map(storage) });
        }
        if (method === 'POST' && ['/api/learn/dsa/open', '/api/learn/dsa/random', '/api/learn/dsa/lesson'].includes(pathname)) {
          const body = await readJsonBody(req, 1024 * 1024);
          const pick = pathname.endsWith('/random') ? dsa.random(storage, Number(body.tier)) : dsa.problem(String(body.slug || ''));
          const prob = pick && catalog.getProblem(`Problem set:${pick.slug}`);
          if (!prob) return sendJson(res, 404, { error: 'This problem is not in the Data Structures and Algorithms Map.' });
          // A random problem hides its topic. A topic page names the technique, and a lesson holds the solution.
          const level = { open: 'hint_1', lesson: 'editorial' }[pathname.split('/').pop()];
          if (level) {
            for (const sid of catalog.getGroupMemberIds(catalog.resolveGroupKey(prob.id))) engine.markExposed(sid, 'dsa_map', pick.slug, level);
          }
          return sendJson(res, 200, { problemId: prob.id, ...(level === 'editorial' && { html: pick.lesson, topic: pick.topic, topicTitle: pick.topicTitle }) });
        }

        const settings = storage.getLearnSettings();
        const includeDrafts = settings.showDrafts;
        const getUserLevel = () => {
          if (!ladder) return 0;
          const todayDate = engine.todayKey();
          const startDate = storage.ensureAccountStartDate(todayDate, engine.nowIso());
          return ladder.getOverview(storage, { startDate, todayDate }).currentPhase ?? 0;
        };
        const resolveMaxLevel = (paramVal) => {
          if (paramVal !== null && paramVal !== undefined && paramVal !== '') {
            return paramVal === 'all' ? null : Number(paramVal);
          }
          if (settings.maxLevelMode === 'all') return null;
          if (settings.maxLevelMode === 'mine') return getUserLevel();
          return Number(settings.maxLevelMode);
        };

        if (method === 'GET' && pathname === '/api/learn/overview') {
          const ov = learn.overview({ includeDrafts });
          const userLevel = getUserLevel();
          const allBooks = learn.listBooks();
          const booksFoundCount = allBooks.filter((b) => bookManager.checkBookAvailability(b).available).length;
          const booksTotalCount = allBooks.length;
          if (!ov.available) {
            return sendJson(res, 200, {
              ...ov,
              userLevel,
              settings,
              booksFoundCount,
              booksTotalCount,
              contestActive: false
            });
          }
          const readSet = storage.getLearnReadSectionSet();
          const levels = ov.levels.map((lv) => {
            const secRows = learn.db.prepare(`
              SELECT s.id FROM sections s JOIN articles a ON a.id = s.article_id
              WHERE s.level = ? ${includeDrafts ? '' : `AND a.status != 'draft'`}
            `).all(lv.level);
            const done = secRows.filter((r) => readSet.has(r.id)).length;
            return { ...lv, done };
          });
          const continueList = storage.getLearnContinueReading(6).map((item) => {
            const sec = learn.getSection(item.sectionId, { includeDrafts: true });
            return {
              ...item,
              title: sec?.section?.title || item.sectionId,
              articleId: sec?.article?.id || item.sectionId.split('.')[0],
              articleTitle: sec?.article?.title || '',
              level: sec?.section?.level ?? 0
            };
          });
          const effectiveMaxLevel = resolveMaxLevel(null);
          return sendJson(res, 200, {
            ...ov,
            levels,
            continue: continueList,
            userLevel,
            effectiveMaxLevel,
            settings,
            booksFoundCount,
            booksTotalCount,
            checklistTotals: learn.getAllChecklistTotals(),
            checklistTicked: storage.getAllLearnChecklistCounts(),
            contestActive: false
          });
        }

        if (method === 'GET' && pathname === '/api/learn/articles') {
          const level = url.searchParams.get('level');
          const maxLevelParam = url.searchParams.get('maxLevel');
          const maxLevel = (level !== null && level !== '') ? null : resolveMaxLevel(maxLevelParam);
          const domain = url.searchParams.get('domain') || '';
          const status = url.searchParams.get('status') || '';
          const list = learn.listArticles({ level, maxLevel, domain, status, includeDrafts });
          const readSet = storage.getLearnReadSectionSet();
          const enriched = list.map((a) => {
            const readCount = a.sectionIds.filter((sid) => readSet.has(sid)).length;
            const readPct = a.sectionCount ? Math.round((readCount / a.sectionCount) * 100) : 0;
            return { ...a, readCount, readPct };
          });
          return sendJson(res, 200, { articles: enriched, effectiveMaxLevel: maxLevel });
        }

        const learnArtMatch = pathname.match(/^\/api\/learn\/articles\/([^/]+)$/);
        if (method === 'GET' && learnArtMatch) {
          const rawId = decodeURIComponent(learnArtMatch[1]).toUpperCase();
          const bareId = rawId.replace(/\.FRAME$/, '');
          if (!ARTICLE_ID_RE.test(bareId)) {
            return sendJson(res, 400, { error: `Invalid article ID "${rawId}".` });
          }
          const maxLevel = resolveMaxLevel(url.searchParams.get('maxLevel'));
          const data = learn.getArticle(bareId, { maxLevel, includeDrafts });
          if (!data) return sendJson(res, 404, { error: `Article "${bareId}" not found.` });
          const readMap = storage.getLearnReadSectionSet();
          const sections = data.sections.map((s) => {
            const read = readMap.has(s.id);
            const readVer = readMap.get(s.id);
            return {
              ...s,
              read,
              updatedSinceRead: Boolean(read && readVer && data.article.version > readVer)
            };
          });
          const bookStatusMap = {};
          for (const src of data.sources) {
            if (bookStatusMap[src.book]) continue;
            const b = learn.book(src.book);
            bookStatusMap[src.book] = b ? bookManager.checkBookAvailability(b).available : false;
          }
          return sendJson(res, 200, {
            ...data,
            sections,
            bookAvailability: bookStatusMap,
            practice: learn.practiceFor(data.article.id).map(({ order, id }) => ({ order, prob: catalog.getProblem(id) })).filter(({ prob }) => prob).map(({ order, prob }) => {
              const { id, title, difficultyLabel } = sanitizeProblemForView(prob, { spoilerFree: true, contestActive: false, hideBlindTitle: false });
              return { order, id, title, difficultyLabel };
            }),
            collapseAboveLevel: Boolean(settings.collapseAboveLevel),
            userLevel: getUserLevel()
          });
        }

        const learnSecMatch = pathname.match(/^\/api\/learn\/sections\/([^/]+)$/);
        if (method === 'GET' && learnSecMatch) {
          const rawId = decodeURIComponent(learnSecMatch[1]).toUpperCase();
          if (!SECTION_ID_RE.test(rawId)) {
            return sendJson(res, 400, { error: `Invalid section ID "${rawId}".` });
          }
          const data = learn.getSection(rawId, { includeDrafts });
          if (!data) return sendJson(res, 404, { error: `Section "${rawId}" not found.` });
          const userState = storage.getLearnSectionState(data.section.id);
          return sendJson(res, 200, { ...data, state: userState });
        }

        if (method === 'GET' && pathname === '/api/learn/search') {
          const q = url.searchParams.get('q') || '';
          const maxLevel = resolveMaxLevel(url.searchParams.get('maxLevel'));
          const beyondParam = url.searchParams.get('beyond');
          const includeBeyond = beyondParam !== null ? beyondParam === '1' : settings.includeBeyond;
          const limit = Number(url.searchParams.get('limit') || 20);
          const result = learn.search(q, { maxLevel, includeBeyond, includeDrafts, limit });
          return sendJson(res, 200, result);
        }

        const learnIdxMatch = pathname.match(/^\/api\/learn\/index\/([^/]+)$/);
        if (method === 'GET' && learnIdxMatch) {
          const kind = decodeURIComponent(learnIdxMatch[1]).toLowerCase();
          const validKinds = new Set(['constraints', 'symptoms', 'stuck', 'cf-tags', 'cses', 'acl', 'checklist']);
          if (!validKinds.has(kind)) {
            return sendJson(res, 400, { error: `Invalid index kind "${kind}".` });
          }
          const level = url.searchParams.get('level');
          const page = learn.indexPage(kind, { level });
          if (!page) return sendJson(res, 404, { error: 'Learn content has not been built yet.' });
          if (kind === 'checklist') {
            const tickedMap = storage.getLearnChecklistState(page.level);
            page.items = page.items.map((it) => ({ ...it, ticked: Boolean(tickedMap.get(it.targetId)) }));
          }
          return sendJson(res, 200, page);
        }

        const learnShelfMatch = pathname.match(/^\/api\/learn\/shelves\/([^/]+)$/);
        if (method === 'GET' && learnShelfMatch) {
          const sid = decodeURIComponent(learnShelfMatch[1]).toUpperCase();
          if (!SHELF_ID_RE.test(sid)) return sendJson(res, 400, { error: `Invalid shelf ID "${sid}".` });
          const shelf = learn.getShelf(sid);
          if (!shelf) return sendJson(res, 404, { error: `Shelf "${sid}" not found.` });
          return sendJson(res, 200, { shelf });
        }

        const learnCardMatch = pathname.match(/^\/api\/learn\/cards\/([^/]+)$/);
        if (method === 'GET' && learnCardMatch) {
          const cid = decodeURIComponent(learnCardMatch[1]).toUpperCase();
          if (!CARD_ID_RE.test(cid)) return sendJson(res, 400, { error: `Invalid card ID "${cid}".` });
          const cardData = learn.getCard(cid);
          if (!cardData) return sendJson(res, 404, { error: `Card "${cid}" not found.` });
          return sendJson(res, 200, cardData);
        }

        if (method === 'GET' && pathname === '/api/learn/ladder-links') {
          const fromDay = Number(url.searchParams.get('fromDay') || 1);
          const toDay = Number(url.searchParams.get('toDay') || fromDay);
          if (!Number.isInteger(fromDay) || !Number.isInteger(toDay) || fromDay < 1 || toDay < fromDay) {
            return sendJson(res, 400, { error: 'Invalid fromDay/toDay range.' });
          }
          return sendJson(res, 200, lessonLinks(ladder, learn, fromDay, toDay, { includeDrafts }));
        }

        if (method === 'GET' && pathname === '/api/learn/module-links') {
          const modId = (url.searchParams.get('module') || '').toUpperCase();
          if (!/^[A-G]\d{2}$/.test(modId)) return sendJson(res, 400, { error: `Invalid module ID "${modId}".` });
          return sendJson(res, 200, { moduleId: modId, targets: learn.moduleLinks(modId, { includeDrafts }) });
        }

        if (method === 'GET' && pathname === '/api/learn/books') {
          const list = learn.listBooks().map((b) => {
            const avail = bookManager.checkBookAvailability(b);
            return {
              code: b.code,
              title: b.title,
              kind: b.kind,
              pageCount: b.pageCount,
              pageOffset: b.pageOffset,
              bytes: b.bytes,
              licence: b.licence,
              reuse: b.reuse,
              available: avail.available,
              sizeMismatch: Boolean(avail.sizeMismatch),
              reason: avail.reason
            };
          });
          return sendJson(res, 200, {
            books: list,
            booksDir: bookManager.booksDir,
            foundCount: list.filter((x) => x.available).length,
            totalCount: list.length
          });
        }

        const bookSubMatch = pathname.match(/^\/api\/learn\/book\/([^/]+)(?:\/(toc|chapter|asset))?$/);
        if (method === 'GET' && bookSubMatch) {
          const code = decodeURIComponent(bookSubMatch[1]).toUpperCase();
          const sub = bookSubMatch[2] || '';
          if (!BOOK_CODE_RE.test(code)) {
            return sendJson(res, 400, { error: `Invalid book code "${code}".` });
          }
          const bookRow = learn.book(code);
          if (!bookRow) return sendJson(res, 404, { error: `Unknown book code "${code}".` });
          const avail = bookManager.checkBookAvailability(bookRow);
          if (!avail.available || !avail.filePath) {
            return sendJson(res, 404, { error: avail.reason || `Book "${code}" file is not available.` });
          }

          if (!sub) {
            if (bookRow.kind !== 'pdf') return sendJson(res, 400, { error: `Book "${code}" is an EPUB; use /toc and /chapter.` });
            storage.recordLearnEvent({ kind: 'book_open', targetId: code, detail: 'pdf' }, engine.nowIso());
            return servePdfWithRange(req, res, avail.filePath);
          }

          if (bookRow.kind !== 'epub') {
            return sendJson(res, 400, { error: `Book "${code}" is not an EPUB.` });
          }
          const epub = bookManager.getEpub(bookRow);
          if (!epub) return sendJson(res, 404, { error: `Unable to open EPUB "${code}".` });

          if (sub === 'toc') {
            return sendJson(res, 200, { code: bookRow.code, title: bookRow.title, chapters: epub.getToc() });
          }
          if (sub === 'chapter') {
            const href = url.searchParams.get('href') || '';
            const chap = epub.getChapter(href);
            if (!chap) return sendJson(res, 404, { error: `Chapter "${href}" not found in "${code}".` });
            storage.recordLearnEvent({ kind: 'book_open', targetId: code, detail: chap.href }, engine.nowIso());
            return sendJson(res, 200, chap);
          }
          if (sub === 'asset') {
            const href = url.searchParams.get('href') || '';
            const asset = epub.getAsset(href);
            if (!asset) return sendJson(res, 404, { error: `Asset "${href}" not found in "${code}".` });
            res.writeHead(200, {
              'Content-Type': asset.contentType,
              'Cache-Control': 'private, max-age=3600',
              'X-Content-Type-Options': 'nosniff'
            });
            return res.end(asset.buffer);
          }
        }

        if (method === 'GET' && pathname === '/api/learn/code') {
          const relPath = url.searchParams.get('path') || '';
          const cf = learn.getCodeFile(relPath);
          if (!cf) return sendJson(res, 404, { error: `Code file "${relPath}" not found.` });
          res.writeHead(200, {
            'Content-Type': 'text/plain; charset=utf-8',
            'Cache-Control': 'no-store',
            'X-Content-Type-Options': 'nosniff'
          });
          return res.end(cf.source);
        }

        // User state routes (§11 & §13)
        if (method === 'GET' && pathname === '/api/learn/state') {
          const sectionId = (url.searchParams.get('sectionId') || '').toUpperCase();
          if (!SECTION_ID_RE.test(sectionId)) return sendJson(res, 400, { error: `Invalid sectionId "${sectionId}".` });
          return sendJson(res, 200, storage.getLearnSectionState(sectionId));
        }

        if (method === 'POST' && pathname === '/api/learn/state/reading') {
          const body = await readJsonBody(req, 1024 * 1024);
          const sectionId = String(body.sectionId || '').toUpperCase();
          if (!SECTION_ID_RE.test(sectionId)) return sendJson(res, 400, { error: `Invalid sectionId "${sectionId}".` });
          const sec = learn.getSection(sectionId, { includeDrafts: true });
          const stateObj = storage.saveLearnReading({
            sectionId,
            scrollPct: body.scrollPct,
            read: body.read,
            contentVersion: sec?.article?.version ?? null
          }, engine.nowIso());
          return sendJson(res, 200, stateObj);
        }

        if (method === 'POST' && pathname === '/api/learn/state/bookmark') {
          const body = await readJsonBody(req, 1024 * 1024);
          const sectionId = String(body.sectionId || '').toUpperCase();
          if (!SECTION_ID_RE.test(sectionId)) return sendJson(res, 400, { error: `Invalid sectionId "${sectionId}".` });
          return sendJson(res, 200, storage.toggleLearnBookmark({ sectionId, label: body.label || '' }, engine.nowIso()));
        }

        if (method === 'GET' && pathname === '/api/learn/bookmarks') {
          const list = storage.listLearnBookmarks().map((bm) => {
            const sec = learn.getSection(bm.sectionId, { includeDrafts: true });
            return {
              ...bm,
              title: sec?.section?.title || bm.sectionId,
              articleId: sec?.article?.id || bm.sectionId.split('.')[0],
              articleTitle: sec?.article?.title || '',
              level: sec?.section?.level ?? 0
            };
          });
          return sendJson(res, 200, { bookmarks: list });
        }

        if (method === 'GET' && pathname === '/api/learn/notes') {
          const list = storage.listLearnNotes().map((nt) => {
            const sec = learn.getSection(nt.sectionId, { includeDrafts: true });
            return {
              ...nt,
              title: sec?.section?.title || nt.sectionId,
              articleId: sec?.article?.id || nt.sectionId.split('.')[0],
              articleTitle: sec?.article?.title || '',
              level: sec?.section?.level ?? 0
            };
          });
          return sendJson(res, 200, { notes: list });
        }

        if (method === 'POST' && pathname === '/api/learn/state/note') {
          const body = await readJsonBody(req, 1024 * 1024);
          const sectionId = String(body.sectionId || '').toUpperCase();
          if (!SECTION_ID_RE.test(sectionId)) return sendJson(res, 400, { error: `Invalid sectionId "${sectionId}".` });
          return sendJson(res, 200, storage.saveLearnNote({ sectionId, body: body.body || '' }, engine.nowIso()));
        }

        if (method === 'POST' && pathname === '/api/learn/state/quiz') {
          const body = await readJsonBody(req, 1024 * 1024);
          const sectionId = String(body.sectionId || '').toUpperCase();
          if (!SECTION_ID_RE.test(sectionId)) return sendJson(res, 400, { error: `Invalid sectionId "${sectionId}".` });
          return sendJson(res, 200, storage.saveLearnQuiz({
            sectionId,
            questionKey: body.questionKey ?? body.questionNo,
            questionNo: body.questionNo,
            result: body.result
          }, engine.nowIso()));
        }

        if (method === 'POST' && pathname === '/api/learn/state/checklist') {
          const body = await readJsonBody(req, 1024 * 1024);
          return sendJson(res, 200, storage.saveLearnChecklist({
            level: body.level,
            targetId: body.targetId,
            ticked: Boolean(body.ticked)
          }, engine.nowIso()));
        }

        if (method === 'PATCH' && pathname === '/api/learn/settings') {
          const body = await readJsonBody(req, 1024 * 1024);
          return sendJson(res, 200, { settings: storage.updateLearnSettings(body) });
        }

        // Recorded disclosure flow 1: Practice "Suggest concepts for this problem" (§15.3)
        if (method === 'POST' && pathname === '/api/learn/stuck/suggest') {
          const body = await readJsonBody(req, 1024 * 1024);
          if (body.confirm !== true) {
            return sendJson(res, 400, { error: 'Explicit confirmation (confirm: true) is required before disclosing problem concepts.' });
          }
          const problem = catalog.getProblem(body.problemId);
          if (!problem) return sendJson(res, 404, { error: `Unknown problem "${body.problemId}".` });

          const targets = learn.problemTargets(problem, { includeDrafts });
          const targetIds = targets.map((t) => t.id);
          const groupKey = catalog.resolveGroupKey(problem.id);
          const siblings = catalog.getGroupMemberIds(groupKey);
          for (const sid of siblings) {
            engine.markExposed(sid, 'learn_suggest', targetIds.join(','), 'hint_1');
          }
          storage.recordLearnEvent({
            kind: 'stuck_suggest',
            problemId: problem.id,
            targetId: targetIds.join(','),
            detail: `Recorded hint_1 for ${siblings.length} group member(s)`
          }, engine.nowIso());

          return sendJson(res, 200, {
            problemId: problem.id,
            targets,
            assistanceRecorded: 'hint_1'
          });
        }

        // A problem opened from an article's practice ladder: the article already named the technique (§15.4)
        if (method === 'POST' && pathname === '/api/learn/practice/open') {
          const body = await readJsonBody(req, 1024 * 1024);
          const artId = String(body.articleId || '').toUpperCase();
          if (!ARTICLE_ID_RE.test(artId)) return sendJson(res, 400, { error: `Invalid articleId "${artId}".` });
          const prob = learn.practiceFor(artId).some((p) => p.id === body.problemId) && catalog.getProblem(body.problemId);
          if (!prob) return sendJson(res, 404, { error: 'This problem is not in the practice ladder of the article.' });
          for (const sid of catalog.getGroupMemberIds(catalog.resolveGroupKey(prob.id))) {
            engine.markExposed(sid, 'learn_practice_ladder', artId, 'hint_1');
          }
          return sendJson(res, 200, { problemId: prob.id, assistanceRecorded: 'hint_1' });
        }

        return sendJson(res, 404, { error: `Learn route ${method} ${pathname} not found.` });
      }

      // ==================== MODULES & 12-PART LESSONS (R01-02, R01-04, R01-05, R01-10) ====================
      if (method === 'GET' && pathname === '/api/modules') {
        const progRows = new Map(storage.db.prepare('SELECT * FROM module_progress').all().map((r) => [r.module_id, r]));
        const authoredSet = new Set(['A01', 'A02', 'A03', 'A04', 'B08']);
        const learnReady = !contestActive && learn.maybeReload();
        const learnSettings = learnReady ? storage.getLearnSettings() : null;
        const modules = catalog.modules.map((m) => ({
          id: m.id,
          stage: m.stage,
          title: m.title,
          prerequisites: m.prerequisites,
          practiceCount: (m.practiceIds || []).length,
          hasPracticalLab: Boolean(m.practicalLab),
          isAuthored: authoredSet.has(m.id),
          catalogStatus: m.status,
          progressStatus: progRows.get(m.id)?.status || 'not_started',
          examScore: progRows.get(m.id)?.exam_score ?? null,
          learnCount: learnReady ? learn.moduleLinks(m.id, { includeDrafts: learnSettings.showDrafts }).length : 0
        }));
        return sendJson(res, 200, { stages: catalog.stages, modules, contestActive });
      }

      const lessonMatch = pathname.match(/^\/api\/lessons\/([A-G]\d{2})$/);
      if (method === 'GET' && lessonMatch) {
        const moduleId = lessonMatch[1];
        const authorMode = !contestActive && url.searchParams.get('authorMode') === '1';
        const revealReference = !contestActive && url.searchParams.get('revealReference') === '1';
        const bundle = getLessonBundle(moduleId, catalog, storage, engine, {
          authorMode,
          revealReference,
          fairModeActive: contestActive
        });
        return sendJson(res, 200, bundle);
      }

      const predictMatch = pathname.match(/^\/api\/lessons\/([A-G]\d{2})\/predict$/);
      if (method === 'POST' && predictMatch) {
        if (contestActive) return sendJson(res, 403, { error: 'Lessons are locked while a timed contest is running.' });
        const body = await readJsonBody(req);
        return sendJson(res, 200, checkIntuitionPrediction(predictMatch[1], body.prediction));
      }

      const readinessMatch = pathname.match(/^\/api\/lessons\/([A-G]\d{2})\/readiness$/);
      if (method === 'POST' && readinessMatch) {
        if (contestActive) return sendJson(res, 403, { error: 'Lessons are locked while a timed contest is running.' });
        const body = await readJsonBody(req);
        return sendJson(res, 200, gradeReadinessCheck(readinessMatch[1], body.answers || {}, storage, engine.nowIso()));
      }

      const hintMatch = pathname.match(/^\/api\/lessons\/([A-G]\d{2})\/hint$/);
      if (method === 'POST' && hintMatch) {
        if (contestActive) {
          return sendJson(res, 403, { error: 'Hints and reference code are locked while a timed contest is running.' });
        }
        const body = await readJsonBody(req);
        return sendJson(res, 200, unlockLessonHint(hintMatch[1], body.level || 1, catalog, storage, engine.nowIso()));
      }

      const traceMatch = pathname.match(/^\/api\/lessons\/([A-G]\d{2})\/trace$/);
      if (method === 'POST' && traceMatch) {
        if (contestActive) return sendJson(res, 403, { error: 'Lesson visualizers are locked while a timed contest is running.' });
        const moduleId = traceMatch[1];
        const body = await readJsonBody(req);
        if (body.action === 'compute') {
          if (moduleId === 'B08') {
            if (body.delayed && Array.isArray(body.machines)) {
              return sendJson(res, 200, computeDelayedB08Trace(body.machines, body.target ?? 4));
            }
            return sendJson(res, 200, computeB08Trace(body.periods || [3, 5], body.target ?? 4));
          }
          if (moduleId === 'A01') return sendJson(res, 200, computeA01Trace(body.values || [3, -2, 9]));
          if (moduleId === 'A02') return sendJson(res, 200, computeA02Trace(body.n ?? 3));
          if (moduleId === 'A03') return sendJson(res, 200, computeA03Trace(body.values || [8, 3, 7, 10]));
          if (moduleId === 'A04') return sendJson(res, 200, computeA04Trace(body.sizes || [10, 20, 40, 100, 1000, 10000, 100000]));
        }
        return sendJson(res, 200, verifyLessonTrace(moduleId, body, storage, engine.nowIso()));
      }

      const labMatch = pathname.match(/^\/api\/lessons\/([A-G]\d{2})\/lab$/);
      if (method === 'POST' && labMatch) {
        if (contestActive) return sendJson(res, 403, { error: 'Lessons are locked while a timed contest is running.' });
        const body = await readJsonBody(req);
        return sendJson(res, 200, recordLabExercise(labMatch[1], body, storage, engine, engine.nowIso()));
      }

      const reserveMatch = pathname.match(/^\/api\/lessons\/([A-G]\d{2})\/reserve$/);
      if (method === 'POST' && reserveMatch) {
        if (contestActive) return sendJson(res, 403, { error: 'Task reservations are locked while a timed contest is running.' });
        const body = await readJsonBody(req);
        return sendJson(res, 200, { reserved: engine.reserveModuleTransferTasks(reserveMatch[1], body.count || 3) });
      }

      const examMatch = pathname.match(/^\/api\/lessons\/([A-G]\d{2})\/exam$/);
      if (method === 'POST' && examMatch) {
        if (contestActive) return sendJson(res, 403, { error: 'Lesson exams are locked while a timed contest is running.' });
        if (!isLocalJsonRequest(req, res)) return;
        const body = await readJsonBody(req);
        return sendJson(res, 200, await gradeMasteryExam(examMatch[1], body, storage, engine, engine.nowIso(), async (code, tests) => {
          if (judgeJob?.res.destroyed) await judgeJob.done;
          if (judgeJob) throw new Error('A local run is still finishing. Try again shortly.');
          const done = runExamProgram(code, tests).finally(() => { judgeJob = null; });
          judgeJob = { res, done: done.catch(() => {}) };
          return done;
        }));
      }

      // ==================== PROBLEM LIBRARY (64,317 TASKS · FAST SQL/FTS5 PAGINATION · SPOILER-SAFE) ====================
      if (method === 'GET' && pathname === '/api/problems') {
        const spoilerFree = contestActive || url.searchParams.get('spoilerFree') !== '0';
        const scope = url.searchParams.get('scope') || (catalog.hasFullLibrary ? 'offline' : 'baseline');
        const platform = url.searchParams.get('platform') || '';
        const stage = url.searchParams.get('stage') || '';
        const moduleId = url.searchParams.get('module') || '';
        const series = url.searchParams.get('series') || '';
        const statusFilter = url.searchParams.get('status') || '';
        const minRating = url.searchParams.get('minRating');
        const maxRating = url.searchParams.get('maxRating');
        const ratingLabel = url.searchParams.get('ratingLabel') || '';
        const difficulty = url.searchParams.get('difficulty') || '';
        const blindOnly = url.searchParams.get('blindOnly') === '1';
        const hasOffline = url.searchParams.get('hasOffline') === '1';
        const access = url.searchParams.get('access') || '';
        const q = (url.searchParams.get('q') || '').trim();
        const page = Math.max(1, Number(url.searchParams.get('page') || 1));
        const pageSize = Math.max(1, Math.min(200, Number(url.searchParams.get('pageSize') || 50)));

        // Build per-problem honest status map from user SQLite DB
        const attempts = storage.db.prepare('SELECT problem_id, verdict, is_independent, assistance_level FROM attempts').all();
        const imports = new Set(storage.db.prepare(`SELECT problem_id FROM judge_imports WHERE verdict = 'AC'`).all().map((r) => r.problem_id));
        const byPid = new Map();
        for (const a of attempts) {
          if (!byPid.has(a.problem_id)) byPid.set(a.problem_id, []);
          byPid.get(a.problem_id).push(a);
        }
        const getStatus = (pid) => {
          const list = byPid.get(pid) || [];
          if (list.some((a) => a.is_independent === 1 && a.verdict === 'AC')) return { status: 'independent', count: list.length };
          if (list.some((a) => a.verdict === 'AC')) return { status: 'assisted', count: list.length };
          if (imports.has(pid)) return { status: 'imported', count: list.length };
          if (list.length > 0) return { status: 'attempted', count: list.length };
          return { status: 'unknown', count: 0 };
        };

        // If filtering by user status ('independent'/'assisted'/'imported'/'attempted'), filter user IDs directly in O(|user_attempts|)!
        if (statusFilter && statusFilter !== 'unknown') {
          const candidateIds = new Set([...byPid.keys(), ...imports]);
          const matched = [];
          for (const pid of candidateIds) {
            const st = getStatus(pid);
            if (st.status !== statusFilter) continue;
            const p = catalog.getProblem(pid);
            if (!p) continue;
            if (scope === 'baseline' && !p.isBaseline604) continue;
            if (scope === 'offline' && !p.hasOffline) continue;
            if (scope === 'external' && p.hasOffline) continue;
            if (platform && p.platform !== platform) continue;
            if (!contestActive && stage && p.stage !== stage) continue;
            if (blindOnly && !p.isBlindPool) continue;
            if (difficulty && p.difficultyTier !== difficulty) continue;
            if (hasOffline && !p.hasOffline) continue;
            const view = sanitizeProblemForView(p, { spoilerFree, contestActive, hideBlindTitle: false });
            if (q && !`${view.id} ${view.title} ${view.platform}`.toLowerCase().includes(q.toLowerCase())) continue;
            matched.push({ ...view, status: st.status, attemptCount: st.count });
          }
          const start = (page - 1) * pageSize;
          return sendJson(res, 200, {
            total: matched.length,
            page,
            pageSize,
            contestActive,
            spoilerFree,
            problems: matched.slice(start, start + pageSize)
          });
        }

        const queried = catalog.queryProblems({
          scope, platform, stage, moduleId, series,
          minRating, maxRating, ratingLabel, difficulty, blindOnly, hasOffline, access,
          q, spoilerFree, contestActive, page, pageSize
        });

        const results = [];
        for (const p of queried.items) {
          const st = getStatus(p.id);
          if (statusFilter === 'unknown' && st.status !== 'unknown') continue;
          const view = sanitizeProblemForView(p, { spoilerFree, contestActive, hideBlindTitle: false });
          results.push({ ...view, status: st.status, attemptCount: st.count, statementSaved: !p.hasOffline && savedStatements.has(p.id) });
        }

        return sendJson(res, 200, {
          total: queried.total,
          corrected: queried.corrected,
          page,
          pageSize,
          contestActive,
          spoilerFree,
          problems: results
        });
      }

      if (method === 'GET' && pathname === '/api/library/collections') {
        return sendJson(res, 200, {
          collections: catalog.collections,
          provenance: catalog.provenance,
          inventory: catalog.inventory,
          offlineLibraryAvailable: Boolean(offlineLibraryDir)
        });
      }

      if (method === 'GET' && pathname.startsWith('/api/problems/detail')) {
        const problemId = url.searchParams.get('id') || '';
        const problem = catalog.getProblem(problemId);
        if (!problem) return sendJson(res, 404, { error: `Unknown problem "${problemId}".` });
        const spoilerFree = contestActive || url.searchParams.get('spoilerFree') !== '0';
        const attempts = contestActive
          ? []
          : storage.db.prepare('SELECT * FROM attempts WHERE problem_id = ? ORDER BY created_at DESC').all(problemId);
        const timer = engine.getTimer('problem', problemId);
        const knownAssistance = contestActive ? 'none' : engine.getKnownAssistanceForProblem(problemId);
        const draft = contestActive ? null : storage.getDraft(`practice:${problemId}`);
        const groupKey = catalog.resolveGroupKey(problem.id);
        const aliases = contestActive ? [] : catalog.getGroupMemberIds(groupKey).filter((x) => x !== problem.id);
        return sendJson(res, 200, {
          problem: sanitizeProblemForView(problem, { spoilerFree, contestActive }),
          aliases,
          attempts,
          timer,
          knownAssistance,
          draft,
          contestActive,
          hasLesson: !contestActive && problem.platform === 'Problem set' && Boolean(dsa.problem(problem.id.split(':')[1])),
          offlineLibraryAvailable: Boolean(offlineLibraryDir),
          urlAllowlisted: isAllowlistedUrl(problem.url, catalog)
        });
      }

      // ==================== STATEMENTS IN THE LEARNER'S LANGUAGE ====================
      if (method === 'GET' && pathname === '/api/translation') return sendJson(res, 200, translator.status());

      if (method === 'POST' && pathname === '/api/translation') {
        const language = String((await readJsonBody(req)).language || '');
        if (language) translator.install(language);
        storage.setMeta('statement_language', language, engine.nowIso());
        return sendJson(res, 200, translator.status());
      }

      if (method === 'POST' && pathname === '/api/translate') {
        const { html, problemId } = await readJsonBody(req);
        const title = catalog.getProblem(problemId)?.title.replace(/[<>&]/g, ' ') || '';
        return sendJson(res, 200, await translator.translate(storage.getMeta('statement_language') || '', String(html || ''), title));
      }

      if (method === 'GET' && pathname === '/api/problems/statement') {
        const problemId = url.searchParams.get('id') || '';
        const problem = catalog.getProblem(problemId);
        if (!problem) return sendJson(res, 404, { error: `Unknown problem "${problemId}".` });

        if (contestActive) {
          let activePids = [];
          try { activePids = JSON.parse(runningContest.problem_ids_json || '[]'); } catch {}
          if (!activePids.includes(problem.id)) {
            return sendJson(res, 403, { error: 'Only active contest task statements may be opened while Fair Mode is running.' });
          }
        }

        const spoilerFree = contestActive || url.searchParams.get('spoilerFree') !== '0';

        const stored = storedAs(problem);

        // 1. Prefer rich formatted local Summit Library file (Papers/*.html or IOI/*.pdf)
        if (offlineLibraryDir && stored.localPath && !stored.localPath.startsWith('Solutions/')) {
          const [relFile, anchor = ''] = stored.localPath.split('#');
          const safePath = resolveSafeSubpath(offlineLibraryDir, relFile);
          if (safePath && existsSync(safePath)) {
            if (relFile.toLowerCase().endsWith('.pdf')) {
              return sendJson(res, 200, {
                available: true,
                kind: 'pdf',
                problemId: problem.id,
                pdfUrl: `/library-file/${encodeURI(relFile)}`,
                format: problem.format || 'PDF'
              });
            }
            const rawHtml = readFileSync(safePath, 'utf8');
            const snippet = sanitizeLocalHtmlSnippet(rawHtml, anchor, { spoilerFree });
            return sendJson(res, 200, {
              available: true,
              kind: 'html',
              problemId: problem.id,
              format: problem.format || 'Offline study copy',
              spoilersStripped: spoilerFree,
              html: snippet
            });
          }
        }

        // 2. Fall back to unified catalog.db extra_statements (AtCoder, CodeChef, Kattis, SPOJ, USACO, CF, LC)
        const extra = catalog.getExtraStatement(stored.id);
        const pdf = statementPdf(extra);
        if (pdf) {
          return sendJson(res, 200, {
            available: true,
            kind: 'pdf',
            problemId: problem.id,
            pdfUrl: `/statement-pdf?id=${encodeURIComponent(problem.id)}`,
            page: pdf.page,
            format: 'PDF',
            source: extra.source
          });
        }
        if (extra?.content_text && extra.format !== 'PDF') {
          return sendJson(res, 200, {
            available: true,
            kind: 'html',
            problemId: problem.id,
            format: extra.format || 'Offline dataset statement',
            source: extra.source || '',
            spoilersStripped: true,
            html: withLimits(extra, extra.format === 'HTML' ? formatStatementHtml(extra.content_text) : formatStatementText(extra.content_text))
          });
        }

        // 3. A statement read from the judge's page earlier
        const saved = savedStatements.get(problem.id);
        if (saved) {
          return sendJson(res, 200, {
            available: true,
            problemId: problem.id,
            format: `Saved from ${problem.platform} on ${saved.savedAt.slice(0, 10)}`,
            spoilersStripped: true,
            ...(saved.pdf
              ? { kind: 'pdf', pdfUrl: `/saved-statement?id=${encodeURIComponent(problem.id)}` }
              : { kind: 'html', html: withLimits(saved, formatStatementHtml(saved.html)) })
          });
        }

        return sendJson(res, 200, {
          available: false,
          problemId: problem.id,
          reason: 'No offline statement is bundled for this record.'
        });
      }

      const taskLocked = (id) => contestActive && !safeJsonList(runningContest.problem_ids_json).includes(id);

      if (method === 'POST' && pathname === '/api/problems/saved-statement') {
        const body = await readJsonBody(req, 60 * 1024 * 1024);
        const problem = catalog.getProblem(body.problemId);
        if (!problem || problem.hasOffline) return sendJson(res, 400, { error: 'This problem does not need a saved statement.' });
        if (taskLocked(problem.id)) return sendJson(res, 403, { error: 'Only active contest task statements may be opened while Fair Mode is running.' });
        savedStatements.save(problem.id, body, engine.nowIso());
        return sendJson(res, 201, { saved: true });
      }

      if (method === 'GET' && pathname === '/statement-pdf') {
        const problem = catalog.getProblem(url.searchParams.get('id') || '');
        const pdf = problem && statementPdf(catalog.getExtraStatement(storedAs(problem).id));
        if (!pdf) return sendJson(res, 404, { error: 'No statement file.' });
        if (taskLocked(problem.id)) return sendJson(res, 403, { error: 'Only active contest task statements may be opened while Fair Mode is running.' });
        return servePdfWithRange(req, res, pdf.file);
      }

      if (method === 'GET' && pathname === '/saved-statement') {
        const saved = savedStatements.get(url.searchParams.get('id') || '');
        if (!saved?.pdfPath || !existsSync(saved.pdfPath)) return sendJson(res, 404, { error: 'No saved statement.' });
        if (taskLocked(url.searchParams.get('id'))) return sendJson(res, 403, { error: 'Only active contest task statements may be opened while Fair Mode is running.' });
        return servePdfWithRange(req, res, saved.pdfPath);
      }

      if (method === 'POST' && pathname === '/api/problems/editorial') {
        if (contestActive) {
          return sendJson(res, 403, { error: 'Archived editorials are locked while Fair Mode is active.' });
        }
        const body = await readJsonBody(req);
        const disclosed = engine.discloseProblemEditorial(body.problemId);
        let editorialHtml = null;
        if (offlineLibraryDir && disclosed.reviewPath && !disclosed.reviewPath.startsWith('http')) {
          const [relFile, anchor = ''] = disclosed.reviewPath.split('#');
          const safePath = resolveSafeSubpath(offlineLibraryDir, relFile);
          if (safePath && existsSync(safePath)) {
            const rawHtml = readFileSync(safePath, 'utf8');
            editorialHtml = sanitizeLocalHtmlSnippet(rawHtml, anchor, { spoilerFree: false });
          }
        }
        return sendJson(res, 200, {
          ...disclosed,
          editorialHtml
        });
      }

      // Safe read-only local offline library file server (Papers/*.html, IOI/*.pdf, gated Solutions/*.html)
      if (method === 'GET' && pathname.startsWith('/library-file/')) {
        if (!offlineLibraryDir) {
          return sendJson(res, 404, { error: 'Offline Summit Library directory is not configured on this machine.' });
        }
        const relPath = decodeURIComponent(pathname.slice('/library-file/'.length)).replace(/^\/+/, '');
        if (contestActive) {
          return sendJson(res, 403, { error: 'Local study papers and archived editorials are locked during Fair Mode.' });
        }
        // §21.2: Strict path.relative traversal guard
        const safePath = resolveSafeSubpath(offlineLibraryDir, relPath);
        if (!safePath) {
          return sendJson(res, 403, { error: 'Forbidden path outside Summit Library.' });
        }
        const ext = path.extname(safePath).toLowerCase();
        if (!['.html', '.pdf', '.png', '.jpg', '.jpeg', '.gif', '.svg', '.css'].includes(ext)) {
          return sendJson(res, 403, { error: 'Unsupported offline reading file type.' });
        }
        try {
          if (ext === '.pdf') {
            // §21.1: Allow same-origin PDF iframe embedding + HTTP Range requests
            return servePdfWithRange(req, res, safePath);
          }
          const content = readFileSync(safePath);
          res.writeHead(200, { 'Content-Type': MIME_TYPES[ext] || 'application/octet-stream' });
          return res.end(content);
        } catch {
          return sendJson(res, 404, { error: `Offline file "${relPath}" not found.` });
        }
      }

      // ==================== OFFLINE IDE / LOCAL CODE RUNNER ====================
      if (method === 'GET' && pathname === '/api/ide/status') {
        const rootDir = path.resolve(__dirname, '..');
        return sendJson(res, 200, {
          toolchains: detectToolchains(),
          templates: IDE_TEMPLATES,
          learnPacks: contestActive ? [] : listLearnPracticePacks(rootDir)
        });
      }

      if (method === 'GET' && pathname === '/api/ide/samples') {
        const id = url.searchParams.get('id') || '';
        const problem = catalog.getProblem(id);
        if (!problem) return sendJson(res, 404, { error: 'Problem not found.' });
        if (contestActive) {
          let activePids = [];
          try { activePids = JSON.parse(runningContest.problem_ids_json || '[]'); } catch {}
          if (!activePids.includes(problem.id)) {
            return sendJson(res, 403, { error: 'Only active contest task statements may be opened while Fair Mode is running.' });
          }
        }

        let samples = [];
        let statement = '';
        const stored = storedAs(problem);
        if (offlineLibraryDir && stored.localPath && !stored.localPath.startsWith('Solutions/') && !stored.localPath.startsWith('http') && !stored.localPath.toLowerCase().endsWith('.pdf')) {
          const [relFile, anchor = ''] = stored.localPath.split('#');
          const safePath = resolveSafeSubpath(offlineLibraryDir, relFile);
          if (safePath && existsSync(safePath)) {
            const rawHtml = readFileSync(safePath, 'utf8');
            const snippet = sanitizeLocalHtmlSnippet(rawHtml, anchor, { spoilerFree: true });
            // Never import samples from the next article on a shared archive page.
            if (!anchor || rawHtml.includes(`<article id="${anchor}"`)) {
              samples = extractSamplesFromHtml(snippet);
              statement = snippet;
            }
          }
        }
        if (samples.length === 0) {
          const extra = catalog.getExtraStatement(stored.id);
          if (extra?.content_text && extra.format !== 'PDF') {
            statement ||= extra.content_text;
            samples = extra.format === 'HTML' ? extractSamplesFromHtml(extra.content_text) : extractSamplesFromText(extra.content_text, { emptyOutput: problem.platform !== 'SPOJ' });
          } else {
            const saved = savedStatements.get(problem.id);
            statement ||= saved?.html || '';
            samples = extractSamplesFromHtml(statement);
          }
        }
        const note = problem.isInteractive ? 'interactive' : ['LeetCode', 'Problem set'].includes(problem.platform) ? 'function' : judgeNote(statement);
        return sendJson(res, 200, { problemId: problem.id, samples, note });
      }

      if (method === 'POST' && /^\/api\/ide\/(run|test|stress|run-learn-pack)$/.test(pathname)) {
        const operation = pathname.split('/').pop();
        const isPack = operation === 'run-learn-pack';
        const locked = () => engine.getRunningContest()?.status === 'running';
        if (isPack && contestActive) {
          return sendJson(res, 403, { error: 'Learn Practice graders are locked while Fair Mode is active.' });
        }
        if (!isLocalJsonRequest(req, res)) return;
        const body = await readJsonBody(req, 2 * 1024 * 1024);
        if (!body || typeof body !== 'object' || Array.isArray(body)) {
          return sendJson(res, 400, { error: 'Expected a JSON object.' });
        }
        if (isPack && locked()) return sendJson(res, 403, { error: 'Learn grading is locked in Fair Mode.' });
        // After Stop or a code edit the old program may need a moment to exit. Wait for it.
        if (judgeJob?.res.destroyed) await judgeJob.done;
        if (judgeJob) return sendJson(res, 409, { error: 'A local run is still finishing. Try again shortly.' });
        const pack = isPack ? getLearnPracticeTests(path.resolve(__dirname, '..'), body.articleId, body.taskId) : null;
        let finished;
        judgeJob = { res, done: new Promise(resolve => { finished = resolve; }) };
        try {
          const stream = operation === 'test' && req.headers.accept === 'application/x-ndjson';
          await serveIdeRun(res, operation, body, stream, pack, locked);
        } finally {
          judgeJob = null;
          finished();
        }
        return;
      }

      // ==================== ATTEMPTS & TIMERS ====================
      if (method === 'POST' && pathname === '/api/attempts') {
        const body = await readJsonBody(req);
        return sendJson(res, 201, engine.recordAttempt(body));
      }

      if (method === 'POST' && pathname === '/api/timers') {
        const body = await readJsonBody(req);
        const { action, scopeType = 'problem', scopeId, targetSec = 2700 } = body;
        if (action === 'start' || action === 'resume') return sendJson(res, 200, { timer: engine.startTimer(scopeType, scopeId, targetSec) });
        if (action === 'pause') return sendJson(res, 200, { timer: engine.pauseTimer(scopeType, scopeId) });
        if (action === 'stop') return sendJson(res, 200, { timer: engine.stopTimer(scopeType, scopeId) });
        return sendJson(res, 400, { error: 'Unknown timer action.' });
      }

      // ==================== REVIEWS & PROGRESS ====================
      if (method === 'GET' && pathname === '/api/reviews') {
        if (contestActive) {
          return sendJson(res, 200, { fairModeLocked: true, dueCount: 0, due: [], upcoming: [] });
        }
        const dateStr = url.searchParams.get('date') || engine.todayKey();
        const queue = engine.getReviewQueue(dateStr);
        if (learn.maybeReload()) {
          const lSettings = storage.getLearnSettings();
          const attachRevisit = (item) => {
            const prob = catalog.getProblem(item.problem_id);
            const revisitTargets = prob ? learn.tagTargets(prob.tags || [], { includeDrafts: lSettings.showDrafts }).slice(0, 4) : [];
            return { ...item, revisitTargets };
          };
          queue.due = queue.due.map(attachRevisit);
          queue.upcoming = queue.upcoming.map(attachRevisit);
        }
        return sendJson(res, 200, queue);
      }

      const reviewCompleteMatch = pathname.match(/^\/api\/reviews\/(\d+)\/complete$/);
      if (method === 'POST' && reviewCompleteMatch) {
        if (contestActive) return sendJson(res, 403, { error: 'Reviews are locked while a timed contest is running.' });
        const body = await readJsonBody(req);
        return sendJson(res, 200, engine.completeReview(Number(reviewCompleteMatch[1]), body));
      }

      if (method === 'GET' && pathname === '/api/progress') {
        const report = engine.getProgressReport();
        if (!contestActive && learn.maybeReload()) {
          const totals = learn.getAllChecklistTotals();
          const ticked = storage.getAllLearnChecklistCounts();
          report.learnChecklists = [];
          for (let lv = 0; lv <= 8; lv++) {
            const tot = Number(totals[String(lv)] || 0);
            const tk = Number(ticked[String(lv)] || 0);
            if (tot > 0 || tk > 0) {
              report.learnChecklists.push({ level: lv, ticked: tk, total: tot });
            }
          }
        }
        return sendJson(res, 200, report);
      }

      if (method === 'POST' && pathname === '/api/ratings') {
        const body = await readJsonBody(req);
        return sendJson(res, 201, engine.recordOfficialRating(body));
      }

      // ==================== CONTEST ROOM ====================
      if (method === 'GET' && pathname === '/api/contests/archives') {
        const platform = url.searchParams.get('platform') || '';
        const division = url.searchParams.get('division') || '';
        const q = url.searchParams.get('q') || '';
        const offlineOnly = url.searchParams.get('offlineOnly') !== '0';
        const limit = Number(url.searchParams.get('limit') || 40);
        const offset = Number(url.searchParams.get('offset') || 0);
        const resObj = catalog.hasFullLibrary
          ? catalog.queryArchivedContests({ platform, division, q, offlineOnly, limit, offset })
          : { total: engine.listArchiveFixtures().length, contests: engine.listArchiveFixtures() };
        return sendJson(res, 200, resObj);
      }

      if (method === 'GET' && pathname === '/api/contests') {
        return sendJson(res, 200, {
          contests: engine.listContests(),
          archiveFixtures: engine.listArchiveFixtures({ limit: 40, offlineOnly: true }),
          totalOfflineContests: catalog.inventory.offlineCompleteContestsCount || catalog.inventory.archivedContestsCount,
          totalArchivedContests: catalog.inventory.archivedContestsCount
        });
      }

      if (method === 'POST' && pathname === '/api/contests') {
        const body = await readJsonBody(req);
        return sendJson(res, 201, engine.createContest(body));
      }

      const contestActionMatch = pathname.match(/^\/api\/contests\/([^/]+)(?:\/(start|freeze|switch|postmortem))?$/);
      if (contestActionMatch) {
        const [, contestId, action] = contestActionMatch;
        if (method === 'GET' && !action) return sendJson(res, 200, engine.getContestState(contestId));
        const body = await readJsonBody(req);
        if (method === 'POST' && action === 'start') return sendJson(res, 200, engine.startContest(contestId));
        if (method === 'POST' && action === 'freeze') return sendJson(res, 200, engine.freezeContest(contestId));
        if (method === 'POST' && action === 'switch') return sendJson(res, 200, { switchLog: engine.logContestSwitch(contestId, body) });
        if (method === 'POST' && action === 'postmortem') return sendJson(res, 200, engine.saveContestPostmortem(contestId, body));
      }

      // ==================== IMPORTS, BACKUP, RESTORE & MIGRATION (R01-01, R01-05, R01-14, R01-19) ====================
      if (method === 'POST' && pathname === '/api/imports/judge') {
        const body = await readJsonBody(req, 64 * 1024 * 1024);
        return sendJson(res, 200, engine.importJudgeSubmissions(body.records || []));
      }

      if (method === 'POST' && pathname === '/api/imports/legacy/preview') {
        const body = await readJsonBody(req, 64 * 1024 * 1024);
        return sendJson(res, 200, storage.previewLegacyBrowserStorage(body.payload ?? body, catalog));
      }

      if (method === 'POST' && pathname === '/api/imports/legacy') {
        const body = await readJsonBody(req, 64 * 1024 * 1024);
        return sendJson(res, 200, storage.importLegacyBrowserStorage(body.payload ?? body, catalog, engine.nowIso()));
      }

      if (method === 'GET' && pathname === '/api/backup/export') {
        // R01-05: Block exporting saved notes/history while a timed contest is running!
        if (contestActive) {
          return sendJson(res, 403, { error: 'Backup and notebook exports are locked during Fair Mode so saved notes cannot leak.' });
        }
        return sendJson(res, 200, storage.exportBackup(engine.nowIso()));
      }

      if (method === 'GET' && pathname === '/api/backup/markdown') {
        if (contestActive) {
          return sendJson(res, 403, { error: 'Markdown notebook export is locked while a timed contest is running.' });
        }
        const md = storage.exportMarkdownNotes(catalog, engine.nowIso());
        res.writeHead(200, {
          'Content-Type': 'text/markdown; charset=utf-8',
          'Content-Disposition': 'attachment; filename="summit-notebook.md"'
        });
        return res.end(md);
      }

      // R01-19: Support backups > 10 MiB (up to 128 MiB)!
      if (method === 'POST' && pathname === '/api/backup/preview') {
        const body = await readJsonBody(req, 128 * 1024 * 1024);
        return sendJson(res, 200, storage.previewRestore(body.payload ?? body));
      }

      if (method === 'POST' && pathname === '/api/backup/restore') {
        if (contestActive) {
          return sendJson(res, 403, { error: 'Cannot restore a profile while a timed contest is running.' });
        }
        const body = await readJsonBody(req, 128 * 1024 * 1024);
        return sendJson(res, 200, storage.restoreBackup(body.payload ?? body, engine.nowIso()));
      }

      // ==================== STATIC BUNDLED ASSETS ====================
      if (method === 'GET' && !pathname.startsWith('/api/')) {
        const rel = pathname === '/' ? 'index.html' : pathname.replace(/^\/+/, '');
        const safePath = path.resolve(PUBLIC_DIR, rel);
        if (!safePath.startsWith(PUBLIC_DIR)) {
          return sendJson(res, 403, { error: 'Forbidden path.' });
        }
        try {
          const content = readFileSync(safePath);
          const ext = path.extname(safePath);
          const type = MIME_TYPES[ext] || 'application/octet-stream';
          // A video player asks for byte ranges; without them it cannot seek back to loop.
          const range = ext === '.mp4' && /^bytes=(\d+)-(\d*)$/.exec(req.headers.range || '');
          if (range) {
            const from = Number(range[1]);
            const to = Math.min(range[2] ? Number(range[2]) : content.length - 1, content.length - 1);
            if (from <= to) {
              res.writeHead(206, { 'Content-Type': type, 'Accept-Ranges': 'bytes', 'Content-Range': `bytes ${from}-${to}/${content.length}` });
              return res.end(content.subarray(from, to + 1));
            }
          }
          res.writeHead(200, { 'Content-Type': type });
          return res.end(content);
        } catch {
          const indexHtml = readFileSync(path.join(PUBLIC_DIR, 'index.html'));
          res.writeHead(200, { 'Content-Type': 'text/html; charset=utf-8' });
          return res.end(indexHtml);
        }
      }

      return sendJson(res, 404, { error: `Route ${method} ${pathname} not found.` });
    } catch (err) {
      return sendJson(res, 400, { error: err.message || 'Unexpected error.' });
    }
  });

  return { server, storage, catalog, engine, learn, bookManager, quant };
}

if (process.argv[1] && path.resolve(process.argv[1]) === fileURLToPath(import.meta.url)) {
  const port = Number(process.env.SUMMIT_PORT || 4780);
  const host = '127.0.0.1';
  const { server, storage, catalog, learn, bookManager } = createSummitApp();
  server.listen(port, host, () => {
    const addr = server.address();
    console.log(`SUMMIT_READY http://${host}:${addr.port}`);
    console.log(`Catalog verified: ${catalog.inventory.moduleCount} modules, ${catalog.inventory.totalProblems} problems, ${catalog.inventory.resourceCount} resources`);
    console.log(`SQLite user database: ${storage.dbPath}`);
  });
  process.on('SIGINT', () => {
    translator.close();
    learn.close();
    bookManager.close();
    storage.close();
    server.close(() => process.exit(0));
  });
}

/**
 * src/core/quant.js — Runtime read model & state boundary for Summit Quant Trading.
 *
 * - Reads curriculum.json, sources.public.json, and authored topics under learn/quant/topics/<ID>/
 * - Keeps private book paths strictly isolated via opt-in quantBooksDir (never leaks paths to client)
 * - Enforces manifest-only IDs, answer-before-reveal gating, idempotent attempt recording,
 *   per-account state isolation, and graceful degradation when private books are absent.
 */

import { existsSync, readFileSync, readdirSync, realpathSync } from 'node:fs';
import { createHash } from 'node:crypto';
import path from 'node:path';
import { fileURLToPath } from 'node:url';
import { parseFrontMatter, renderLearnMarkdown } from '../../scripts/lib/learn-markdown.js';
import { sanitizeSvg } from '../../scripts/lib/svg-sanitize.js';
import { quantCodeResolver } from '../../scripts/lib/quant-code.js';
import { listZipEntries, readZipEntry, sanitizeBookHtml } from '../../scripts/lib/epub-read.js';

const __dirname = path.dirname(fileURLToPath(import.meta.url));
export const DEFAULT_QUANT_DIR = path.resolve(__dirname, '../../learn/quant');
// Summit.exe sets SUMMIT_BOOKS_DIR. The quant books are in a folder of their own inside it.
export const DEFAULT_QUANT_BOOKS_DIR = process.env.SUMMIT_QUANT_BOOKS_DIR
  || (process.env.SUMMIT_BOOKS_DIR && path.join(process.env.SUMMIT_BOOKS_DIR, 'Quant'))
  || path.resolve(__dirname, '..', '..', '..', 'Quant Trading', 'Books');

export const QUANT_TOPIC_ID_RE = /^[A-T]\d{2}$/;
export const QUANT_SOURCE_CODE_RE = /^(BK\d{2}|BK\d{2}\.[A-Z0-9]+|R\d{2})$/;
export const QUANT_FIXTURE_ID_RE = /^[A-Za-z0-9_-]{2,48}$/;
export const QUANT_LESSON_KEY_RE = /^(QT-)?[A-T]\d{2}\.(FRAME|0[1-5]|LAB)$/;

function safeReadJson(filePath, fallback = null) {
  if (!existsSync(filePath)) return fallback;
  try { return JSON.parse(readFileSync(filePath, 'utf8')); } catch { return fallback; }
}

function sha256Short(text) {
  return createHash('sha256').update(String(text || '')).digest('hex').slice(0, 12);
}

function isContainedRealPath(baseDir, candidatePath) {
  try {
    const baseReal = realpathSync(baseDir);
    const candReal = realpathSync(candidatePath);
    const rel = path.relative(baseReal, candReal);
    return Boolean(rel) && !rel.startsWith('..') && !path.isAbsolute(rel);
  } catch {
    return false;
  }
}

function normalizeAnswerValue(val) {
  if (typeof val === 'number') return String(val);
  if (typeof val === 'boolean') return val ? 'true' : 'false';
  return String(val ?? '').trim().toLowerCase().replace(/\s+/g, ' ');
}

export const QUANT_EVALUATOR = 'quant-self-check-v2';
export const QUANT_LAB_EVALUATOR = 'quant-lab-v2';
export const REVIEW_STEPS = [1, 7, 30];
export const PROJECT_TOPICS = {
  A04: 'P0', B10: 'P1', C09: 'P1', E10: 'P2', G09: 'P3', H07: 'P4',
  I05: 'P5', I10: 'P5', J04: 'P6', J09: 'P6',
  T03: 'P7', T04: 'P8', T05: 'P9', T06: 'P10', T07: 'P11', T08: 'P12'
};
const PROJECT_VERDICTS = new Set(['approve_shadow', 'hold_underpowered', 'reject_negative']);
const RESPONSE_FIELD = { name: 'response', label: 'Your answer and reasoning', type: 'text' };
const MAX_RESPONSE = 20000;

/** Local calendar date, used when the caller does not supply the learner's own day. */
function localToday() {
  const d = new Date();
  return `${d.getFullYear()}-${String(d.getMonth() + 1).padStart(2, '0')}-${String(d.getDate()).padStart(2, '0')}`;
}

function addDays(dateKey, days) {
  const d = new Date(`${dateKey}T00:00:00Z`);
  d.setUTCDate(d.getUTCDate() + days);
  return d.toISOString().slice(0, 10);
}

function safeParse(text, fallback) {
  try { return JSON.parse(text); } catch { return fallback; }
}

/** null when nothing was typed, NaN when it is not a number. */
export function parseNumericAnswer(raw, unit = '') {
  if (typeof raw === 'number') return raw;
  let s = String(raw ?? '').trim().replace(/[\u2212\u2013]/g, '-').replace(/\s+/g, '');
  if (!s) return null;
  s = s.replace(/^([+-]?)[$€£₹]/, '$1');
  if (/^(%|per ?cent)/i.test(unit)) s = s.replace(/%$/, '');
  if (/^[+-]?\d{1,3}(,\d{3})+(\.\d+)?$/.test(s)) s = s.replaceAll(',', '');
  return /^[+-]?(\d+\.?\d*|\.\d+)(e[+-]?\d+)?$/i.test(s) ? Number(s) : NaN;
}

/** Every task ends with something written, so a task without its own text field gets one. */
export function taskFields(task) {
  const fields = task.fields || [];
  return fields.some((f) => f.type === 'text') ? fields : [...fields, RESPONSE_FIELD];
}

/** An empty or unreadable box is a form problem. It is reported and never saved as an attempt. */
function validateSubmission(fields, submitted, answerKey = null) {
  const problems = {};
  for (const f of fields) {
    const raw = submitted?.[f.name];
    if (f.type === 'number' || f.type === 'integer') {
      const n = parseNumericAnswer(raw, f.unit);
      if (n === null) problems[f.name] = 'Enter a number. If your answer is zero, type 0.';
      else if (!Number.isFinite(n)) problems[f.name] = 'Type the number only, without words or signs such as %.';
      else if (f.type === 'integer' && !Number.isInteger(n)) {
        const known = (answerKey?.fields?.[f.name]?.misconceptions || []).find((m) => Number.isFinite(Number(m.value)) && Math.abs(n - Number(m.value)) <= 1e-6);
        problems[f.name] = known ? `Enter a whole number. ${known.feedback}` : 'Enter a whole number.';
      }
    } else {
      const text = String(raw ?? '');
      if (!/[\p{L}\p{N}]/u.test(text)) problems[f.name] = f.type === 'choice' ? 'Choose one.' : 'Write your answer first.';
      else if (text.length > MAX_RESPONSE) problems[f.name] = `Keep this under ${MAX_RESPONSE} characters.`;
    }
  }
  return problems;
}

/** Checks numbers and choices only. Written reasoning is never graded by looking for words. */
function gradeCalculation(fields, answerKey, submitted) {
  const details = [];
  for (const f of fields) {
    if (f.type === 'text') continue;
    const exp = answerKey.fields?.[f.name];
    let correct = false;
    let feedback = null;
    if (f.type === 'choice') {
      const chosen = normalizeAnswerValue(submitted[f.name]);
      correct = chosen === normalizeAnswerValue(exp.value);
      if (!correct) feedback = (exp.misconceptions || []).find((m) => normalizeAnswerValue(m.value) === chosen)?.feedback || null;
    } else {
      const n = parseNumericAnswer(submitted[f.name], f.unit);
      const want = Number(exp.value);
      const tol = f.type === 'integer' ? 0 : Number(exp.tolerance ?? 1e-6);
      const near = (x) => Math.abs(n - x) <= tol + 1e-9;
      correct = near(want);
      if (!correct) {
        const known = (exp.misconceptions || []).find((m) => near(Number(m.value)));
        feedback = known?.feedback || (want !== 0 && near(-want) ? 'The size is right and the direction is wrong. Check the sign.' : null);
      }
    }
    details.push({ field: f.name, label: f.label, correct, hint: correct ? null : (feedback || f.hintOnWrong || null) });
  }
  return details;
}

/** A choice is stored by its value; the learner should see its words. */
function optionLabel(field, value) {
  const option = (field.options || []).find((o) => typeof o === 'object' && String(o.value) === String(value));
  return option ? option.label : value;
}

function describeSolution(task, key) {
  return {
    answer: key.answer || null,
    working: key.working || key.explanation || '',
    rubric: key.needs ? [key.needs] : (task.rubric || []),
    values: key.answer ? [] : (task.fields || [])
      .filter((f) => f.type !== 'text' && key.fields?.[f.name])
      .map((f) => ({ label: f.label, value: optionLabel(f, key.fields[f.name].value), unit: f.unit || null }))
  };
}

const FIRM_OFFLINE_EQUIVALENT = {
  R38: 'Offline substitute: work the six-state die quote table in A04.05 and the three-round market in the E10 lab before checking answers.',
  R39: 'Offline substitute: practise narrating your pricing assumptions aloud on E10 Rounds 3–4 and the A04 customer-seat flip.',
  R40: 'Offline substitute: complete the probability bounds and conditional-value drills in E01, E10, and T01 without web access.',
  R41: 'Offline substitute: run the inventory-skew and informed-flow quoting worksheet in E10 and Q04.',
  R42: 'Offline substitute: trace order messages, cancels, and late fills on the frozen 10-message tape in the T06 lab (desk_lab.py).',
  R43: 'Offline substitute: hand-match a price-time priority book in C02.03 and run the Greek hedging sheet in N01/N06/T05.',
  R45: 'Offline substitute: use the Black-Scholes and vol-twist Greek drills in N01, N06, and T05 (vol_book_lab.py).',
  R46: 'Offline substitute: rehearse explaining a changed assumption, a rejected idea, and a clean rerun from T01, T02, and T08.'
};

/** Opens the lesson's own page or section. The chapter start is only a fallback, and is labelled as one. */
function lessonLocator(text, unitLocator) {
  const s = String(text || '');
  const unitFrag = unitLocator?.fragment ? String(unitLocator.fragment).replace(/^#/, '') : null;
  const itemRaw = unitLocator?.item ? String(unitLocator.item) : null;
  const [itemFile, itemFrag] = itemRaw ? itemRaw.split('#', 2) : [null, null];
  const textFrag = /#([A-Za-z0-9_.:-]+)/.exec(s)?.[1] || null;
  const fragment = textFrag || itemFrag || unitFrag || null;
  const page = /PDF\s+(\d+)/i.exec(s);
  if (page) return { level: 'lesson', page: Number(page[1]), fragment: null, item: null, label: s };
  if (s) {
    const label = itemFile && !s.includes(itemFile.split('/').pop()) ? `${s} · ${itemFile.split('/').pop()}` : s;
    return { level: 'lesson', page: null, fragment, item: itemFile || null, label };
  }
  if (unitLocator?.page) return { level: 'chapter', page: unitLocator.page, fragment: null, item: null, label: `Chapter start, PDF ${unitLocator.page}` };
  if (unitLocator?.fragment) return { level: 'chapter', page: null, fragment: unitFrag, item: null, label: `Chapter start, HTML ${unitLocator.fragment}` };
  if (unitLocator?.item) return { level: 'chapter', page: null, fragment: itemFrag || null, item: itemFile, label: `Chapter start, EPUB ${unitLocator.unit || ''} (${itemRaw})` };
  return null;
}

function splitTargetId(raw) {
  const clean = String(raw || '').replace(/^QT-/i, '').toUpperCase();
  const m = /^([A-T]\d{2})(?:\.(0[1-5]))?$/.exec(clean);
  if (!m) return null;
  return { topicId: m[1], lessonTab: m[2] ? `${m[1]}.${m[2]}` : 'frame', fullId: m[2] ? `${m[1]}.${m[2]}` : m[1] };
}

export function splitLabTitle(raw) {
  const text = raw.replace(/\r\n/g, '\n');
  const m = /^#\s+(.+)\n/.exec(text);
  return m ? { title: m[1].replace(/^Lab\s*·\s*/, ''), body: text.slice(m[0].length) } : { title: null, body: text };
}

function escapeHtml(text) {
  return String(text ?? '').replaceAll('&', '&amp;').replaceAll('<', '&lt;').replaceAll('>', '&gt;').replaceAll('"', '&quot;');
}

/** Reveals carry the task version they belong to. Rows written before that belong to version 1. */
function revealVersion(row) {
  return Number(/^v(\d+):/.exec(row.reason || '')?.[1] || 1);
}

/** Turns one stored attempt into the state the learner sees. Attempts from the old keyword grader stay as history only. */
function readAttempt(row) {
  const current = row.evaluator === QUANT_EVALUATOR || row.evaluator === QUANT_LAB_EVALUATOR;
  if (!current) return { ...row, state: 'earlier_format', calc: [], selfCheck: null, reviewId: null };
  const d = safeParse(row.details_json, {});
  const calc = d.calc || [];
  const state = calc.some((c) => !c.correct) ? 'needs_correction'
    : !d.selfCheck ? 'awaiting_check'
      : d.selfCheck.verdict === 'covers' ? 'correct' : 'not_yet';
  return { ...row, state, calc, selfCheck: d.selfCheck || null, reviewId: d.reviewId || null, firstTry: Boolean(d.firstTry), reviewFirstTry: Boolean(d.reviewFirstTry) };
}

export function loadQuant({
  quantDir = DEFAULT_QUANT_DIR,
  quantBooksDir = DEFAULT_QUANT_BOOKS_DIR
} = {}) {
  const curriculum = safeReadJson(path.join(quantDir, 'curriculum.json'));
  const sourcesPublic = safeReadJson(path.join(quantDir, 'sources.public.json'));
  // The app itself never carries this list. Copied books bring their own.
  const sourcesPrivate = safeReadJson(path.join(quantDir, 'sources.private.json'))
    || (quantBooksDir ? safeReadJson(path.join(quantBooksDir, 'sources.private.json')) : null);
  const concepts = safeReadJson(path.join(quantDir, 'concepts.json'), { concepts: [] });

  const available = Boolean(curriculum && Array.isArray(curriculum.topics) && sourcesPublic);
  const topicMap = new Map((curriculum?.topics || []).map((t) => [t.id, t]));
  const unitMap = new Map((sourcesPublic?.units || []).map((u) => [u.code, u]));
  const bookMap = new Map((sourcesPublic?.books || []).map((b) => [b.code, b]));
  const firmMap = new Map((sourcesPublic?.firmResources || []).map((r) => [r.code, r]));

  const topicsDir = path.join(quantDir, 'topics');
  const authoredIds = new Set();
  if (existsSync(topicsDir)) {
    for (const ent of readdirSync(topicsDir, { withFileTypes: true })) {
      if (ent.isDirectory() && QUANT_TOPIC_ID_RE.test(ent.name) && existsSync(path.join(topicsDir, ent.name, 'topic.json'))) {
        authoredIds.add(ent.name);
      }
    }
  }

  const resolveSourceAvailability = (code) => {
    const unit = unitMap.get(code);
    const bookCode = unit ? unit.book : (bookMap.has(code) ? code : null);
    if (bookCode) {
      const book = bookMap.get(bookCode);
      const priv = sourcesPrivate?.books?.[bookCode];
      const fullPath = priv && quantBooksDir ? path.resolve(quantBooksDir, priv.relPath) : null;
      const present = Boolean(fullPath && existsSync(fullPath) && isContainedRealPath(quantBooksDir, fullPath));
      return {
        code,
        bookCode,
        title: unit ? `${book?.title || bookCode} — ${unit.title}` : (book?.title || bookCode),
        authorOrEdition: book?.authorOrEdition || '',
        shelf: book?.shelf || '',
        locator: unit?.locator || null,
        availableLocally: present,
        kind: priv?.kind || null
      };
    }
    const firm = firmMap.get(code);
    if (firm) {
      return {
        code,
        bookCode: code,
        title: firm.label,
        note: firm.note,
        availableLocally: false,
        kind: 'firm-resource'
      };
    }
    return null;
  };

  const getPrivateBookFile = (code) => {
    const unit = unitMap.get(code);
    const bookCode = unit ? unit.book : (bookMap.has(code) ? code : null);
    if (!bookCode) return null;
    const priv = sourcesPrivate?.books?.[bookCode];
    if (!priv || !quantBooksDir) return null;
    const fullPath = path.resolve(quantBooksDir, priv.relPath);
    if (!existsSync(fullPath) || !isContainedRealPath(quantBooksDir, fullPath)) return null;
    return { bookCode, fullPath, kind: priv.kind, unit: unit || null };
  };

  const readBookChapter = (code) => {
    const found = getPrivateBookFile(code);
    if (!found) return null;
    const bookTitle = bookMap.get(found.bookCode)?.title || found.bookCode;
    const unitTitle = found.unit?.title || '';
    const title = unitTitle ? `${bookTitle} — ${unitTitle}` : bookTitle;
    if (found.kind === 'html') {
      const raw = readFileSync(found.fullPath, 'utf8');
      const frag = found.unit?.locator?.fragment ? String(found.unit.locator.fragment).replace(/^#/, '') : null;
      let chunk = raw;
      if (raw.length > 2_000_000 && frag) {
        const re = new RegExp(`<[a-zA-Z0-9]+[^>]*\\bid=["']${frag.replace(/[.*+?^${}()|[\]\\]/g, '\\$&')}["'][^>]*>`, 'i');
        const m = re.exec(raw);
        if (m) {
          const start = m.index;
          const nextChapter = raw.slice(start + 1).search(/<(?:section|div)\b[^>]*\bid=["']c\d+(?:-sec-[^"']+)?["'][^>]*>/i);
          const cap = Math.min(raw.length - start, nextChapter > 500 ? nextChapter + 1 : 400_000);
          chunk = raw.slice(start, start + cap);
        }
      }
      return {
        ok: true,
        kind: 'html',
        fragment: frag,
        html: sanitizeBookHtml(chunk, { title, bookCode: found.bookCode, locatorLabel: frag ? `#${frag}` : unitTitle })
      };
    }
    if (found.kind === 'epub') {
      const itemRaw = found.unit?.locator?.item || '';
      let [itemPath, itemFrag] = itemRaw ? itemRaw.split('#', 2) : ['', ''];
      if (!itemPath) {
        const xhtmls = listZipEntries(found.fullPath).map((e) => e.name).filter((n) => /\.(?:xhtml|html)$/i.test(n) && !/toc|nav/i.test(n));
        itemPath = xhtmls[0] || '';
      }
      if (!itemPath) return { ok: false, reason: 'No readable chapter found in EPUB.' };
      const raw = readZipEntry(found.fullPath, itemPath);
      if (raw === null) return { ok: false, reason: 'Requested chapter entry was not found in EPUB.' };
      return {
        ok: true,
        kind: 'epub',
        fragment: itemFrag || null,
        item: itemPath.split('/').pop(),
        html: sanitizeBookHtml(raw, { title, bookCode: found.bookCode, locatorLabel: itemPath.split('/').pop() + (itemFrag ? `#${itemFrag}` : '') })
      };
    }
    return null;
  };

  const topicMeta = (id) => safeReadJson(path.join(topicsDir, id, 'topic.json'), {});
  const topicTasks = (id) => safeReadJson(path.join(topicsDir, id, 'assessment', 'tasks.json'), { version: 1, tasks: [] });
  const labKey = (id) => `QT-${id}.LAB`;

  const PROGRESS_QUERIES = {
    reading: 'SELECT topic_id, section_key, first_opened_at, last_opened_at, read_marked, content_version FROM quant_reading',
    attempts: 'SELECT id, topic_id, task_id, content_version, task_version, passed, score, attempt_at, hints_seen, revealed_before, submitted_json, details_json, evaluator FROM quant_attempts',
    reveals: 'SELECT topic_id, task_id, revealed_at, reason FROM quant_reveals',
    reviews: 'SELECT id, topic_id, task_id, due_date, interval_days, status, completed_at FROM quant_reviews',
    projectReviews: 'SELECT id, topic_id, project_code, content_version, run_reference, inputs_hash, author_name, reviewer_name, verdict, status, critical_errors, packet_json, reviewed_at FROM quant_project_reviews'
  };
  const PROGRESS_ORDER = { reading: '', attempts: ' ORDER BY id DESC', reveals: '', reviews: ' ORDER BY due_date ASC, id ASC', projectReviews: ' ORDER BY id DESC' };

  const loadProgress = (storage, topicId = null) => {
    const out = {};
    for (const [name, sql] of Object.entries(PROGRESS_QUERIES)) {
      const stmt = storage.db.prepare(sql + (topicId ? ' WHERE topic_id = ?' : '') + PROGRESS_ORDER[name]);
      out[name] = topicId ? stmt.all(topicId) : stmt.all();
    }
    out.attempts = out.attempts.map(readAttempt);
    return out;
  };

  const groupByTopic = (prog) => {
    const map = new Map();
    for (const name of Object.keys(PROGRESS_QUERIES)) {
      for (const row of prog[name]) {
        if (!map.has(row.topic_id)) map.set(row.topic_id, { reading: [], attempts: [], reveals: [], reviews: [], projectReviews: [] });
        map.get(row.topic_id)[name].push(row);
      }
    }
    return map;
  };
  const EMPTY_PROGRESS = { reading: [], attempts: [], reveals: [], reviews: [], projectReviews: [] };

  const getAncestors = (topicId) => {
    const anc = new Set();
    const stack = [...(topicMap.get(topicId)?.requires || [])];
    while (stack.length) {
      const cur = stack.pop();
      if (anc.has(cur)) continue;
      anc.add(cur);
      for (const req of (topicMap.get(cur)?.requires || [])) stack.push(req);
    }
    return anc;
  };

  /**
   * What the learner has shown for the current version of a topic.
   * Older attempts and read marks stay in history and are not counted here.
   */
  const topicEvidence = (id, prog) => {
    const meta = topicMeta(id);
    const tasksDoc = topicTasks(id);
    const contentVersion = meta.version || 1;
    const lessonKeys = new Set(['01', '02', '03', '04', '05'].map((n) => `QT-${id}.${n}`));
    const read = new Set(prog.reading
      .filter((r) => r.read_marked === 1 && r.content_version === contentVersion)
      .map((r) => (r.section_key.startsWith('QT-') ? r.section_key : `QT-${r.section_key}`)));
    const lessonsRead = [...lessonKeys].filter((k) => read.has(k)).length;

    const taskState = (taskId, taskVersion) => {
      const rows = prog.attempts.filter((a) => a.task_id === taskId && a.state !== 'earlier_format'
        && a.content_version === contentVersion && a.task_version === taskVersion);
      const right = rows.filter((a) => a.state === 'correct');
      return {
        state: right.length ? 'correct' : (rows[0]?.state || 'new'),
        unaided: right.some((a) => a.firstTry && a.hints_seen === 0 && a.revealed_before === 0),
        cleanDelayed: right.some((a) => a.reviewId && a.reviewFirstTry && a.hints_seen === 0),
        reviewed: right.some((a) => a.reviewId && a.hints_seen === 0),
        calcPassed: rows.some((a) => a.calc.length > 0 && a.calc.every((c) => c.correct)),
        latest: rows[0] || null
      };
    };
    const taskDefs = tasksDoc.tasks || [];
    const tasks = new Map(taskDefs.map((t) => [t.id, taskState(t.id, tasksDoc.version || 1)]));
    const lab = taskState(labKey(id), contentVersion);
    const states = [...tasks.values()];
    const correct = states.filter((t) => t.state === 'correct').length;
    const unaided = states.filter((t) => t.unaided).length;
    const cleanDelayedCount = states.filter((t) => t.cleanDelayed).length;
    const independentCount = states.filter((t) => t.unaided || t.cleanDelayed).length;
    const calcTaskDefs = taskDefs.filter((t) => (t.fields || []).some((f) => f.type !== 'text'));
    const calcPassed = calcTaskDefs.filter((t) => tasks.get(t.id)?.calcPassed).length;

    const missing = [];
    if (lessonsRead < 5) missing.push(`Read ${5 - lessonsRead} more lesson${lessonsRead === 4 ? '' : 's'}`);
    if (lab.state !== 'correct') missing.push('Finish the lab and compare your result');
    if (correct < states.length) missing.push(`Get ${states.length - correct} more question${states.length - correct === 1 ? '' : 's'} right`);
    if (independentCount < 1) missing.push('Get one question right on the first try with no hints, or pass a clean delayed review on a later day');
    if (!states.some((t) => t.reviewed)) missing.push('Pass a review on a later day');
    if (states.length < 2) missing.push('A second, different question has not been written for this topic yet');

    const selfStudyComplete = missing.length === 0;
    const projectCode = PROJECT_TOPICS[id] || null;
    const curProjectReviews = (prog.projectReviews || []).filter((r) => r.content_version === contentVersion);
    const latestProjectReview = curProjectReviews[0] || null;
    const projectVerified = Boolean(projectCode && latestProjectReview && latestProjectReview.status === 'verified' && Number(latestProjectReview.critical_errors) === 0);
    const projectStatus = !projectCode
      ? 'not_applicable'
      : projectVerified
        ? 'verified'
        : latestProjectReview?.status === 'open_critical'
          ? 'open_critical'
          : 'review_pending';

    if (projectCode && !projectVerified) {
      missing.push(
        latestProjectReview?.status === 'open_critical'
          ? 'Resolve critical error(s) in project review'
          : 'Independent project review pending (submit frozen run, reconciliation, and second-reviewer sign-off)'
      );
    }

    const started = lessonsRead > 0 || prog.attempts.length > 0 || prog.reading.length > 0;
    const stage = projectCode
      ? (selfStudyComplete && projectVerified ? 'project_verified'
        : selfStudyComplete ? 'self_study_complete'
          : independentCount > 0 ? 'unaided_pass'
            : started ? 'in_progress' : 'not_started')
      : (selfStudyComplete ? 'complete'
        : independentCount > 0 ? 'unaided_pass'
          : started ? 'in_progress' : 'not_started');

    const evidenceBreakdown = {
      reading: { done: lessonsRead, total: 5 },
      calculations: { passed: calcPassed, total: calcTaskDefs.length },
      selfCompared: { passed: correct + (lab.state === 'correct' ? 1 : 0), total: states.length + 1 },
      freshTransfer: { unaided, recovered: cleanDelayedCount, total: states.length },
      delayedRecall: { passed: states.some((t) => t.reviewed) },
      projectReview: {
        required: Boolean(projectCode),
        projectCode,
        status: projectStatus,
        verified: projectVerified,
        verdict: latestProjectReview?.verdict || null,
        criticalErrors: latestProjectReview ? Number(latestProjectReview.critical_errors) : 0
      }
    };

    return {
      meta, tasksDoc, contentVersion, lessonsRead, tasks, lab, correct, unaided,
      cleanDelayedCount, independentCount, selfStudyComplete,
      projectCode, projectStatus, projectVerified, evidenceBreakdown,
      missing, stage
    };
  };

  function overview(storage, { today = localToday() } = {}) {
    if (!available) {
      return { available: false, reason: 'Quant curriculum manifest has not been extracted yet.' };
    }
    const all = loadProgress(storage);
    const byTopic = groupByTopic(all);
    const due = all.reviews.filter((r) => r.status === 'pending' && r.due_date <= today && authoredIds.has(r.topic_id));
    const evidence = new Map([...authoredIds].map((id) => [id, topicEvidence(id, byTopic.get(id) || EMPTY_PROGRESS)]));

    const lastOpened = all.reading
      .filter((r) => authoredIds.has(r.topic_id))
      .sort((a, b) => String(b.last_opened_at).localeCompare(String(a.last_opened_at)))[0] || null;

    const authoredTopics = [...authoredIds].sort().map((id) => {
      const t = topicMap.get(id);
      const ev = evidence.get(id);
      return {
        id,
        appId: `QT-${id}`,
        title: t?.title || ev.meta.title || id,
        area: t?.area || id[0],
        wave: t?.wave || 1,
        version: ev.contentVersion,
        reviewStatus: ev.meta.reviewStatus || ev.meta.status || 'drafted',
        learnerStage: ev.stage,
        lessonsRead: ev.lessonsRead,
        totalLessons: 5,
        questionsCorrect: ev.correct,
        totalQuestions: ev.tasks.size,
        independentPass: ev.independentCount > 0,
        selfStudyComplete: ev.selfStudyComplete,
        projectCode: ev.projectCode,
        projectStatus: ev.projectStatus,
        projectVerified: ev.projectVerified,
        dueReviews: due.filter((rv) => rv.topic_id === id).length,
        requires: t?.requires || [],
        build: t?.build || '',
        exitCheck: t?.exitCheck || ''
      };
    });

    const areas = curriculum.areas.map((a) => ({
      code: a.code,
      title: a.title,
      outcome: a.outcome,
      plannedTopics: a.topicIds.length,
      authoredTopics: a.topicIds.filter((id) => authoredIds.has(id)).length,
      topics: a.topicIds.map((id) => {
        const t = topicMap.get(id);
        const ev = evidence.get(id);
        return {
          id,
          appId: `QT-${id}`,
          title: t.title,
          wave: t.wave,
          requires: t.requires,
          authored: Boolean(ev),
          learnerStage: ev?.stage || 'planned',
          lessonsRead: ev?.lessonsRead || 0,
          independentPass: Boolean(ev?.independentCount)
        };
      })
    }));

    return {
      available: true,
      schema: curriculum.schema,
      planBaseline: curriculum.planBaseline,
      counts: {
        areas: curriculum.areas.length,
        topics: curriculum.topics.length,
        lessons: curriculum.lessons.length,
        authoredTopics: authoredIds.size,
        books: sourcesPublic.books.length,
        sourceUnits: sourcesPublic.units.length,
        independentPasses: [...evidence.values()].filter((ev) => ev.independentCount > 0).length,
        completeTopics: [...evidence.values()].filter((ev) => ev.stage === 'complete' || ev.stage === 'project_verified').length,
        selfStudyCompleteTopics: [...evidence.values()].filter((ev) => ev.selfStudyComplete).length,
        dueReviews: due.length
      },
      dueReviews: due.map((r) => ({
        id: r.id,
        topicId: r.topic_id,
        taskId: r.task_id,
        dueDate: r.due_date,
        title: topicMap.get(r.topic_id)?.title || r.topic_id
      })),
      resume: lastOpened
        ? { topicId: lastOpened.topic_id, sectionKey: lastOpened.section_key, lastOpenedAt: lastOpened.last_opened_at }
        : authoredTopics[0]
          ? { topicId: authoredTopics[0].id, sectionKey: `QT-${authoredTopics[0].id}.FRAME`, lastOpenedAt: null }
          : null,
      authoredTopics,
      milestones: curriculum.milestones.map((m) => {
        const ids = m.topicIds || [];
        const isDone = (tid) => {
          const s = evidence.get(tid)?.stage;
          return s === 'complete' || s === 'project_verified';
        };
        const remainingIds = ids.filter((tid) => !isDone(tid));
        const nextEligibleId = remainingIds.find((tid) => (topicMap.get(tid)?.requires || []).every(isDone)) || remainingIds[0] || m.targetId;
        return {
          targetId: m.targetId,
          title: m.title,
          totalTopics: m.expectedCount,
          authoredTopics: ids.filter((tid) => authoredIds.has(tid)).length,
          topicIds: ids,
          completedCount: ids.length - remainingIds.length,
          remainingIds,
          nextEligibleId
        };
      }),
      areas,
      concepts: (concepts?.concepts || []).map((c) => {
        const ref = splitTargetId(c.owner);
        const ownerTopic = ref?.topicId || '';
        const ownerTab = ref?.lessonTab || 'frame';
        const ownerLesson = ref?.lessonTab !== 'frame' ? curriculum.lessons.find((l) => l.id === ref.lessonTab) : null;
        return {
          id: c.id,
          title: c.title || c.id.replaceAll('-', ' '),
          summary: c.summary || '',
          owner: c.owner,
          ownerTopic,
          ownerTab,
          ownerTitle: ownerLesson?.title || topicMap.get(ownerTopic)?.title || ownerTopic,
          aliases: c.aliases || [],
          consumers: c.consumers || []
        };
      }),
      conceptsCount: concepts?.concepts?.length || 0
    };
  }

  /** Turns plain parenthesised topic/lesson IDs like (N09) or (G07.04) into clickable links outside code/svg/a blocks. */
  function linkInlineQuantRefs(html, currentTopicId) {
    const tokens = String(html || '').split(/(<[^>]+>)/g);
    let pre = 0, code = 0, svg = 0, anchor = 0;
    const refRe = /\(([A-T]\d{2}(?:\.0[1-5])?)\)/g;
    return tokens.map((tok, i) => {
      if (i % 2 === 1) {
        const m = /^<(\/?)([a-zA-Z0-9:-]+)/.exec(tok);
        if (m) {
          const closing = m[1] === '/';
          const tag = m[2].toLowerCase();
          const selfClosing = tok.endsWith('/>');
          if (!selfClosing) {
            const d = closing ? -1 : 1;
            if (tag === 'pre') pre = Math.max(0, pre + d);
            else if (tag === 'code') code = Math.max(0, code + d);
            else if (tag === 'svg') svg = Math.max(0, svg + d);
            else if (tag === 'a') anchor = Math.max(0, anchor + d);
          }
        }
        return tok;
      }
      if (pre || code || svg || anchor) return tok;
      return tok.replace(refRe, (full, ref) => {
        const parsed = splitTargetId(ref);
        if (!parsed || !topicMap.has(parsed.topicId) || parsed.topicId === currentTopicId) return full;
        return `(<a class="quant-inline-link" href="#quant-${parsed.fullId}">${parsed.fullId}</a>)`;
      });
    }).join('');
  }

  /** Renders lesson or lab Markdown with the topic's own local figures. */
  function renderTopicMarkdown(id, body, { file, lineOffset = 0, sectionId }) {
    const dir = path.join(topicsDir, id);
    const rendered = renderLearnMarkdown(body, {
      file,
      lineOffset,
      sectionId,
      resolveLink: (tgt) => ({ exists: true, label: tgt, kind: 'quant', href: `#quant-${tgt}` }),
      resolveCode: quantCodeResolver(dir),
      resolveImage: (src, alt) => {
        const safePath = path.resolve(dir, src);
        const rel = path.relative(dir, safePath);
        if (!rel || rel.startsWith('..') || path.isAbsolute(rel) || !existsSync(safePath) || !src.endsWith('.svg')) {
          return { html: '' };
        }
        const cleaned = sanitizeSvg(readFileSync(safePath, 'utf8'), { idPrefix: `qt-${id}-${path.basename(src, '.svg')}`, titleText: alt || '' });
        return { html: `<figure class="quant-figure">${cleaned.svg}${alt ? `<figcaption>${escapeHtml(alt)}</figcaption>` : ''}</figure>` };
      }
    });
    return { ...rendered, html: linkInlineQuantRefs(rendered.html, id) };
  }

  function renderLabFile(id, name) {
    const fp = path.join(topicsDir, id, 'lab', name);
    if (!existsSync(fp)) return null;
    const { title, body } = splitLabTitle(readFileSync(fp, 'utf8'));
    return { title, html: renderTopicMarkdown(id, body, { file: `${id}/lab/${name}`, lineOffset: 1, sectionId: `QT-${id}.LAB` }).html };
  }

  /** Optional sheets beside the lessons: practice.md (graded problems), real.md (work with real data) and further.md (deeper study, web sources in further.json). None counts towards finishing the topic. */
  function renderExtra(id, name) {
    const fp = path.join(topicsDir, id, name);
    if (!existsSync(fp)) return null;
    const { title, body } = splitLabTitle(readFileSync(fp, 'utf8'));
    const part = { 'practice.md': 'PRACTICE', 'real.md': 'REAL', 'further.md': 'FURTHER' }[name];
    return {
      title,
      problems: (body.match(/^<details class="answer">/gm) || []).length,
      html: renderTopicMarkdown(id, body, { file: `${id}/${name}`, lineOffset: 1, sectionId: `QT-${id}.${part}` }).html
    };
  }

  function loadFurther(id) {
    const sheet = renderExtra(id, 'further.md');
    if (!sheet) return null;
    return { ...sheet, sources: safeReadJson(path.join(topicsDir, id, 'further.json'), { sources: [] }).sources };
  }

  /** What the learner sees before attempting the lab. Finished scripts and results are left out on purpose. */
  function loadLab(id, planTopic) {
    const config = safeReadJson(path.join(topicsDir, id, 'lab', 'lab.json'));
    const sheet = renderLabFile(id, 'prompt.md');
    return {
      kind: config?.defaults ? 'simulator' : config?.script ? 'script' : 'worksheet',
      title: sheet?.title || config?.title || planTopic.title,
      html: sheet?.html || `<p>${escapeHtml(config?.prompt || planTopic.build)}</p>`,
      simulator: config?.defaults ? config : null
    };
  }

  function loadLabSolution(id) {
    const labDir = path.join(topicsDir, id, 'lab');
    const config = safeReadJson(path.join(labDir, 'lab.json'));
    const script = config?.script ? path.basename(config.script) : null;
    const read = (name) => (existsSync(path.join(labDir, name)) ? readFileSync(path.join(labDir, name), 'utf8') : null);
    return {
      html: renderLabFile(id, 'solution.md')?.html || '',
      output: read('output.txt'),
      command: script ? `python learn/quant/topics/${id}/lab/${script}` : null,
      source: script ? read(script) : null
    };
  }

  function getTopic(storage, rawId, { today = localToday() } = {}) {
    const id = String(rawId || '').replace(/^QT-/i, '').toUpperCase();
    if (!QUANT_TOPIC_ID_RE.test(id)) return null;
    const planTopic = topicMap.get(id);
    if (!planTopic) return null;

    const prog = loadProgress(storage, id);

    if (!authoredIds.has(id)) {
      const lessonRows = planTopic.lessonIds.map((lid) => curriculum.lessons.find((l) => l.id === lid)).filter(Boolean);
      return {
        id,
        appId: `QT-${id}`,
        authored: false,
        title: planTopic.title,
        area: planTopic.area,
        wave: planTopic.wave,
        requires: planTopic.requires,
        build: planTopic.build,
        exitCheck: planTopic.exitCheck,
        supportingSources: planTopic.supportingSources.map((s) => ({
          ...s,
          source: resolveSourceAvailability(s.code)
        })),
        lessons: lessonRows.map((l) => ({
          id: l.id,
          appId: l.appId,
          order: l.order,
          title: l.title,
          firstSource: resolveSourceAvailability(l.firstSource),
          firstSourceLocator: l.firstSourceLocator
        })),
        progress: prog
      };
    }

    const dir = path.join(topicsDir, id);
    const meta = safeReadJson(path.join(dir, 'topic.json'), {});
    const allowedFmKeys = new Set(['id', 'title', 'level', 'hard', 'prereqs', 'cues', 'version', 'firstSource', 'locator', 'status']);

    const renderSectionFile = (fileName, sectionKey, planLesson) => {
      const fp = path.join(dir, fileName);
      if (!existsSync(fp)) return null;
      const raw = readFileSync(fp, 'utf8').replace(/\r\n/g, '\n');
      const { frontMatter: fm, body, bodyLineOffset } = parseFrontMatter(raw, {
        file: `${id}/${fileName}`,
        allowedKeys: allowedFmKeys,
        requiredKeys: ['id', 'title']
      });
      const rendered = renderTopicMarkdown(id, body, { file: `${id}/${fileName}`, lineOffset: bodyLineOffset, sectionId: fm.id });
      const readRow = prog.reading.find((r) => r.section_key === sectionKey);
      const firstSource = fm.firstSource || planLesson?.firstSource || null;
      const planLocator = planLesson && planLesson.firstSource === firstSource ? planLesson.firstSourceLocator : null;
      return {
        key: sectionKey,
        file: fileName,
        title: fm.title || planLesson?.title || 'Overview',
        firstSource: firstSource ? resolveSourceAvailability(firstSource) : null,
        openAt: firstSource ? lessonLocator(fm.locator || planLocator, unitMap.get(firstSource)?.locator) : null,
        version: fm.version || meta.version || 1,
        html: rendered.html,
        words: rendered.visibleWords || 0,
        readMarked: Boolean(readRow?.read_marked && readRow.content_version === (meta.version || 1)),
        lastOpenedAt: readRow?.last_opened_at || null
      };
    };

    const frame = renderSectionFile('frame.md', `QT-${id}.FRAME`, null);
    const lessons = ['01', '02', '03', '04', '05'].map((num, idx) => {
      const planLesson = curriculum.lessons.find((l) => l.id === `${id}.${num}`);
      const sec = renderSectionFile(`${num}.md`, `QT-${id}.${num}`, planLesson);
      return sec ? { ...sec, order: idx + 1, lessonId: `${id}.${num}` } : null;
    }).filter(Boolean);

    // Answers, rubrics and unread hints stay on the server until the learner has made an attempt.
    const ev = topicEvidence(id, prog);
    const exposed = new Set(prog.reveals.map((r) => `${r.task_id}@${revealVersion(r)}`));
    const describeLatest = (found, st) => (st.latest ? {
      ...attemptResponse(st.latest, found),
      submitted: safeParse(st.latest.submitted_json, {}),
      selfCheck: st.latest.selfCheck
    } : null);
    const tasks = (ev.tasksDoc.tasks || []).map((t, idx) => {
      const found = findTask(id, t.id);
      const st = ev.tasks.get(t.id);
      const review = dueReview(storage, id, t.id, today);
      const shown = hintsShown(storage, found, review);
      const showSolution = exposed.has(`${t.id}@${found.version}`) && !review;
      return {
        id: t.id,
        title: t.title || `Question ${idx + 1}`,
        prompt: t.prompt,
        version: found.version,
        contentVersion: ev.contentVersion,
        fields: taskFields(t).map((f) => {
          const key = found.key?.fields?.[f.name];
          return {
            name: f.name,
            label: f.label,
            type: f.type,
            placeholder: f.type === 'text' ? (f.placeholder || '') : '',
            options: f.options || null,
            unit: f.unit || null,
            tolerance: f.type === 'number' && key?.tolerance ? key.tolerance : null
          };
        }),
        hints: (t.hints || []).slice(0, shown),
        hintsTotal: (t.hints || []).length,
        state: st.state,
        unaided: st.unaided,
        earlierAttempts: prog.attempts.filter((a) => a.task_id === t.id).length,
        review: review ? { id: review.id, dueDate: review.due_date } : null,
        latest: review ? null : describeLatest(found, st),
        solution: showSolution ? describeSolution(t, found.key) : null
      };
    });

    const labFound = findTask(id, labKey(id));
    const lab = {
      ...loadLab(id, planTopic),
      taskId: labKey(id),
      version: ev.contentVersion,
      state: ev.lab.state,
      latest: describeLatest(labFound, ev.lab),
      solution: exposed.has(`${labKey(id)}@${ev.contentVersion}`) ? loadLabSolution(id) : null
    };
    const claims = safeReadJson(path.join(dir, 'evidence', 'claims.json'), { claims: [] });

    return {
      practice: renderExtra(id, 'practice.md'),
      realData: renderExtra(id, 'real.md'),
      further: loadFurther(id),
      id,
      appId: `QT-${id}`,
      authored: true,
      title: meta.title || planTopic.title,
      area: planTopic.area,
      wave: planTopic.wave,
      version: meta.version || 1,
      reviewStatus: meta.reviewStatus || meta.status || 'drafted',
      learnerStage: ev.stage,
      selfStudyComplete: ev.selfStudyComplete,
      projectCode: ev.projectCode,
      projectStatus: ev.projectStatus,
      projectVerified: ev.projectVerified,
      evidenceBreakdown: ev.evidenceBreakdown,
      stillNeeded: ev.missing,
      summary: meta.summary || meta.skill || '',
      requires: planTopic.requires,
      requiresTopics: planTopic.requires.map((r) => ({ id: r, title: topicMap.get(r)?.title || r })),
      ...(() => {
        const ancestors = getAncestors(id);
        const seen = new Set();
        const prereqLessons = [];
        const optionalExtensions = [];
        for (const c of (concepts?.concepts || [])) {
          const hit = (c.consumers || []).some((cons) => splitTargetId(cons)?.topicId === id);
          if (!hit) continue;
          const ref = splitTargetId(c.owner);
          if (!ref || ref.topicId === id || seen.has(ref.fullId)) continue;
          seen.add(ref.fullId);
          const ownerLesson = ref.lessonTab !== 'frame' ? curriculum.lessons.find((l) => l.id === ref.lessonTab) : null;
          const item = {
            conceptId: c.id,
            title: c.title || c.id.replaceAll('-', ' '),
            targetId: ref.fullId,
            topicId: ref.topicId,
            lessonTab: ref.lessonTab,
            lessonTitle: ownerLesson?.title || topicMap.get(ref.topicId)?.title || ref.topicId
          };
          if (ancestors.has(ref.topicId)) prereqLessons.push(item);
          else optionalExtensions.push(item);
        }
        return { prereqLessons, optionalExtensions };
      })(),
      firmResources: (sourcesPublic?.firmResources || [])
        .filter((r) => (r.destinations || []).includes(id))
        .map((r) => ({
          code: r.code,
          label: r.label,
          note: r.note,
          offlineSubstitute: FIRM_OFFLINE_EQUIVALENT[r.code] || 'Offline substitute: work the topic lab and worked questions locally without web access.'
        })),
      nextTopics: curriculum.topics.filter((t) => t.requires.includes(id)).map((t) => ({ id: t.id, title: t.title })),
      build: planTopic.build,
      exitCheck: planTopic.exitCheck,
      supportingSources: planTopic.supportingSources.map((s) => ({
        ...s,
        source: resolveSourceAvailability(s.code)
      })),
      frame,
      lessons,
      lab,
      tasks,
      evidence: {
        claimsCount: claims?.claims?.length || 0,
        sourcesChecked: claims?.sourcesChecked || [],
        assumptions: claims?.assumptions || [],
        remainingLimits: claims?.remainingLimits || []
      },
      progress: {
        reading: prog.reading,
        attempts: prog.attempts,
        reveals: prog.reveals,
        reviews: prog.reviews,
        projectReviews: prog.projectReviews
      }
    };
  }

  function getFixture(fixtureId) {
    if (!QUANT_FIXTURE_ID_RE.test(String(fixtureId || ''))) return null;
    const fixturesDir = path.join(quantDir, 'shared', 'fixtures');
    if (!existsSync(fixturesDir)) return null;
    const files = readdirSync(fixturesDir).filter((f) => f.endsWith('.json'));
    for (const f of files) {
      const doc = safeReadJson(path.join(fixturesDir, f));
      if (doc && (doc.id === fixtureId || f === `${fixtureId}.json`)) {
        return doc;
      }
    }
    return null;
  }

  function markReading(storage, { topicId, sectionKey, readMarked = false }) {
    const id = String(topicId || '').replace(/^QT-/i, '').toUpperCase();
    if (!QUANT_TOPIC_ID_RE.test(id) || !authoredIds.has(id)) {
      return { error: 'Unknown or unwritten Quant topic.', status: 404 };
    }
    const key = String(sectionKey || '').startsWith('QT-') ? String(sectionKey) : `QT-${sectionKey || ''}`;
    if (!QUANT_LESSON_KEY_RE.test(key) || !key.startsWith(`QT-${id}.`)) {
      return { error: 'Invalid section key.', status: 400 };
    }
    const version = topicMeta(id).version || 1;
    const now = new Date().toISOString();
    const existing = storage.db
      .prepare('SELECT first_opened_at, read_marked, read_marked_at, content_version FROM quant_reading WHERE topic_id = ? AND section_key = ?')
      .get(id, key);
    const mark = readMarked ? 1 : (existing?.read_marked || 0);
    const markAt = readMarked ? now : (existing?.read_marked_at || null);
    // Opening a page again must not turn a mark made on an older version into a current one.
    const markVersion = !readMarked && existing?.read_marked ? existing.content_version : version;

    storage.db.prepare(`
      INSERT INTO quant_reading (topic_id, section_key, first_opened_at, last_opened_at, read_marked, read_marked_at, content_version)
      VALUES (?, ?, ?, ?, ?, ?, ?)
      ON CONFLICT(topic_id, section_key) DO UPDATE SET
        last_opened_at = excluded.last_opened_at,
        read_marked = excluded.read_marked,
        read_marked_at = excluded.read_marked_at,
        content_version = excluded.content_version
    `).run(id, key, existing?.first_opened_at || now, now, mark, markAt, markVersion);

    return { ok: true, topicId: id, sectionKey: key, readMarked: mark === 1 && markVersion === version, contentVersion: version, updatedAt: now };
  }

  /** Finds a question or the lab, with its private key and the version an attempt belongs to. */
  function findTask(topicId, taskId) {
    const id = String(topicId || '').replace(/^QT-/i, '').toUpperCase();
    if (!QUANT_TOPIC_ID_RE.test(id) || !authoredIds.has(id)) {
      return { error: 'Unknown or unwritten Quant topic.', status: 404 };
    }
    const contentVersion = topicMeta(id).version || 1;
    if (taskId === labKey(id)) {
      return { id, taskId, isLab: true, task: { id: taskId, fields: [] }, key: null, version: contentVersion, contentVersion };
    }
    const tasksDoc = topicTasks(id);
    const task = (tasksDoc.tasks || []).find((t) => t.id === taskId);
    if (!task) return { error: `Unknown task "${taskId}".`, status: 404 };
    const key = safeReadJson(path.join(topicsDir, id, 'assessment', 'answers.json'))?.answers?.[taskId];
    if (!key) return { error: `Missing answer key for "${taskId}".`, status: 500 };
    return { id, taskId, isLab: false, task, key, version: tasksDoc.version || 1, contentVersion };
  }

  const solutionFor = (found) => (found.isLab ? loadLabSolution(found.id) : describeSolution(found.task, found.key));

  const isExposed = (storage, found) => {
    const row = storage.db.prepare('SELECT reason FROM quant_reveals WHERE topic_id = ? AND task_id = ?').get(found.id, found.taskId);
    return Boolean(row && revealVersion(row) === found.version);
  };

  const recordExposure = (storage, found, reason) => {
    if (isExposed(storage, found)) return;
    storage.db.prepare(`
      INSERT INTO quant_reveals (topic_id, task_id, revealed_at, reason) VALUES (?, ?, ?, ?)
      ON CONFLICT(topic_id, task_id) DO UPDATE SET revealed_at = excluded.revealed_at, reason = excluded.reason
    `).run(found.id, found.taskId, new Date().toISOString(), `v${found.version}:${String(reason).slice(0, 60)}`);
  };

  const dueReview = (storage, id, taskId, today) => storage.db
    .prepare("SELECT id, due_date, created_at FROM quant_reviews WHERE topic_id = ? AND task_id = ? AND status = 'pending' AND due_date <= ?")
    .get(id, taskId, today) || null;

  // A review starts clean, so hints opened before the review was created do not count against it.
  const hintsShown = (storage, found, review) => {
    const row = storage.db.prepare('SELECT reason, revealed_at FROM quant_reveals WHERE topic_id = ? AND task_id = ?').get(found.id, `${found.taskId}#hints`);
    if (review && row && (row.revealed_at < review.due_date || row.revealed_at <= (review.created_at || ''))) return 0;
    return row && revealVersion(row) === found.version ? Number(row.reason.split(':')[1]) || 0 : 0;
  };

  /** Shows the next hint and remembers it, so a reload cannot turn a helped answer into an unaided one. */
  const nextHint = function (storage, { topicId, taskId, today = localToday() }) {
    const found = findTask(topicId, taskId);
    if (found.error) return found;
    const hints = found.task.hints || [];
    const shown = Math.min(hints.length, hintsShown(storage, found, dueReview(storage, found.id, taskId, today)) + 1);
    const stampedAt = `${today}T${new Date().toISOString().slice(11)}`;
    storage.db.prepare(`
      INSERT INTO quant_reveals (topic_id, task_id, revealed_at, reason) VALUES (?, ?, ?, ?)
      ON CONFLICT(topic_id, task_id) DO UPDATE SET revealed_at = excluded.revealed_at, reason = excluded.reason
    `).run(found.id, `${taskId}#hints`, stampedAt, `v${found.version}:${shown}`);
    return { ok: true, taskId, hints: hints.slice(0, shown), total: hints.length };
  };

  /** Books the next review, preferring a question the learner has met least. */
  function scheduleReview(storage, id, { today, interval, notTask }) {
    if (storage.db.prepare("SELECT id FROM quant_reviews WHERE topic_id = ? AND status = 'pending'").get(id)) return;
    const seen = new Map(storage.db
      .prepare('SELECT task_id, MAX(id) AS last FROM quant_attempts WHERE topic_id = ? GROUP BY task_id').all(id)
      .map((r) => [r.task_id, r.last]));
    const ids = (topicTasks(id).tasks || []).map((t) => t.id);
    const others = ids.filter((t) => t !== notTask);
    const pick = (others.length ? others : ids).sort((a, b) => (seen.get(a) || 0) - (seen.get(b) || 0))[0];
    if (!pick) return;
    storage.db.prepare(`
      INSERT INTO quant_reviews (topic_id, task_id, due_date, interval_days, status, created_at) VALUES (?, ?, ?, ?, 'pending', ?)
    `).run(id, pick, addDays(today, interval), interval, new Date().toISOString());
  }

  /** Closes a review. A pass moves on to the next gap; a miss comes back tomorrow with a different question. */
  function settleReview(storage, reviewId, passed, { today, taskId }) {
    const row = storage.db.prepare("SELECT * FROM quant_reviews WHERE id = ? AND status = 'pending'").get(reviewId);
    if (!row) return;
    storage.db.prepare('UPDATE quant_reviews SET status = ?, completed_at = ? WHERE id = ?')
      .run(passed ? 'completed' : 'missed', new Date().toISOString(), reviewId);
    const interval = passed ? REVIEW_STEPS.find((d) => d > row.interval_days) : REVIEW_STEPS[0];
    if (interval) scheduleReview(storage, row.topic_id, { today, interval, notTask: taskId });
  }

  const attemptResponse = (row, found, extra = {}) => {
    const wrongs = row.calc.filter((c) => !c.correct).length;
    return {
      ok: true,
      attemptId: row.id,
      taskId: row.task_id,
      state: row.state,
      passed: row.state === 'correct',
      unaided: Boolean(row.firstTry) && row.hints_seen === 0 && row.revealed_before === 0,
      hintsSeen: row.hints_seen,
      revealedBefore: row.revealed_before === 1,
      isReview: Boolean(row.reviewId),
      score: row.score,
      correctCount: row.calc.length - wrongs,
      totalFields: row.calc.length,
      details: row.calc,
      attemptAt: row.attempt_at,
      solution: wrongs ? null : solutionFor(found),
      ...extra
    };
  };

  function submitAttempt(storage, { topicId, taskId, submitted, taskVersion, idempotencyKey = null, today = localToday() }) {
    const found = findTask(topicId, taskId);
    if (found.error) return found;
    if (taskVersion !== undefined && Number(taskVersion) !== Number(found.version)) {
      return { error: `Task version mismatch: submitted v${taskVersion}, current v${found.version}. Reload the topic.`, status: 409 };
    }

    // A retry of the same send returns the attempt already saved.
    const idem = typeof idempotencyKey === 'string' && idempotencyKey ? idempotencyKey : null;
    if (idem) {
      const prev = storage.db.prepare('SELECT * FROM quant_attempts WHERE idempotency_key = ?').get(idem);
      if (prev) {
        if (prev.topic_id !== found.id || prev.task_id !== taskId) return { error: 'This attempt ID belongs to another question.', status: 409 };
        return attemptResponse(readAttempt(prev), found, { idempotentReplay: true });
      }
    }

    const fields = taskFields(found.task);
    const answers = {};
    for (const f of fields) answers[f.name] = submitted?.[f.name] ?? '';
    const problems = validateSubmission(fields, answers, found.isLab ? null : found.key);
    if (Object.keys(problems).length) {
      return { error: 'Some answers are missing or unreadable. Nothing was saved.', code: 'INCOMPLETE', problems, status: 400 };
    }

    const calc = found.isLab ? [] : gradeCalculation(fields, found.key, answers);
    const right = calc.filter((c) => c.correct).length;
    const revealedBefore = isExposed(storage, found) ? 1 : 0;
    const priorAttempts = storage.db.prepare('SELECT details_json FROM quant_attempts WHERE topic_id = ? AND task_id = ? AND task_version = ? AND content_version = ? AND evaluator IN (?, ?)')
      .all(found.id, taskId, found.version, found.contentVersion, QUANT_EVALUATOR, QUANT_LAB_EVALUATOR);
    const firstTry = priorAttempts.length === 0;
    const review = dueReview(storage, found.id, taskId, today);
    const reviewFirstTry = review
      ? !priorAttempts.some((r) => safeParse(r.details_json, {}).reviewId === review.id)
      : false;
    const now = new Date().toISOString();

    const result = storage.db.prepare(`
      INSERT INTO quant_attempts (
        topic_id, task_id, content_version, task_version, passed, score,
        hints_seen, revealed_before, submitted_json, details_json,
        evidence_hash, evaluator, idempotency_key, attempt_at
      ) VALUES (?, ?, ?, ?, 0, ?, ?, ?, ?, ?, ?, ?, ?, ?)
    `).run(
      found.id, taskId, found.contentVersion, found.version,
      calc.length ? Math.round((right / calc.length) * 100) : 0,
      hintsShown(storage, found, review),
      revealedBefore,
      JSON.stringify(answers),
      JSON.stringify({ calc, firstTry, reviewId: review?.id || null, reviewFirstTry }),
      sha256Short(JSON.stringify({ id: found.id, taskId, v: found.version, answers })),
      found.isLab ? QUANT_LAB_EVALUATOR : QUANT_EVALUATOR,
      idem, now
    );

    const row = readAttempt(storage.db.prepare('SELECT * FROM quant_attempts WHERE id = ?').get(Number(result.lastInsertRowid)));
    if (row.state === 'needs_correction') {
      if (review) settleReview(storage, review.id, false, { today, taskId });
    } else {
      recordExposure(storage, found, 'after_attempt');
    }
    return attemptResponse(row, found, { idempotentReplay: false });
  }

  /** The learner compares their own reasoning with the worked answer. This is stored as a self-check, not as marking. */
  function selfCheck(storage, { attemptId, verdict, today = localToday() }) {
    if (!['covers', 'partly', 'missed'].includes(verdict)) return { error: 'Choose how your answer compares.', status: 400 };
    const raw = storage.db.prepare('SELECT * FROM quant_attempts WHERE id = ?').get(Number(attemptId) || 0);
    const row = raw && readAttempt(raw);
    if (!row || row.state === 'earlier_format') return { error: 'Unknown attempt.', status: 404 };
    const found = findTask(row.topic_id, row.task_id);
    if (found.error) return found;
    if (row.state === 'needs_correction') return { error: 'Correct the calculation first.', status: 409 };
    if (row.selfCheck) {
      if (row.selfCheck.verdict !== verdict) return { error: 'This attempt was already compared. Submit a new one to try again.', status: 409 };
      return attemptResponse(row, found, { idempotentReplay: true });
    }

    const details = { ...safeParse(raw.details_json, {}), selfCheck: { verdict, at: new Date().toISOString() } };
    storage.db.prepare('UPDATE quant_attempts SET details_json = ?, passed = ?, score = ? WHERE id = ?')
      .run(JSON.stringify(details), verdict === 'covers' ? 1 : 0, verdict === 'covers' ? 100 : row.score, row.id);
    if (row.reviewId) settleReview(storage, row.reviewId, verdict === 'covers' && row.hints_seen === 0, { today, taskId: row.task_id });
    else if (verdict === 'covers' && !found.isLab && !storage.db.prepare('SELECT id FROM quant_reviews WHERE topic_id = ?').get(found.id)) {
      scheduleReview(storage, found.id, { today, interval: REVIEW_STEPS[0], notTask: row.task_id });
    }
    return attemptResponse(readAttempt(storage.db.prepare('SELECT * FROM quant_attempts WHERE id = ?').get(row.id)), found, { idempotentReplay: false });
  }

  function postponeReview(storage, { reviewId, days, today = localToday() }) {
    if (![1, 3, 7].includes(Number(days))) return { error: 'Choose 1, 3 or 7 days.', status: 400 };
    const due = addDays(today, Number(days));
    const done = storage.db.prepare("UPDATE quant_reviews SET due_date = ? WHERE id = ? AND status = 'pending'").run(due, Number(reviewId) || 0);
    return done.changes ? { ok: true, reviewId: Number(reviewId), dueDate: due } : { error: 'Unknown review.', status: 404 };
  }

  function revealAnswer(storage, { topicId, taskId, reason = 'requested' }) {
    const found = findTask(topicId, taskId);
    if (found.error) return found;
    const tried = storage.db
      .prepare('SELECT id FROM quant_attempts WHERE topic_id = ? AND task_id = ? AND task_version = ? AND evaluator IN (?, ?)')
      .get(found.id, taskId, found.version, QUANT_EVALUATOR, QUANT_LAB_EVALUATOR);
    if (!tried) {
      return { error: 'Submit an attempt first before revealing the worked solution.', code: 'ATTEMPT_REQUIRED', status: 409 };
    }
    recordExposure(storage, found, reason || 'requested');
    return { ok: true, topicId: found.id, taskId, solution: solutionFor(found) };
  }

  function submitProjectReview(storage, payload = {}) {
    const id = String(payload.topicId || '').replace(/^QT-/i, '').toUpperCase();
    const projectCode = PROJECT_TOPICS[id];
    if (!projectCode || !authoredIds.has(id)) {
      return { error: 'Unknown or non-project Quant topic.', status: 404 };
    }
    const meta = topicMeta(id);
    const contentVersion = meta.version || 1;
    const tasksDoc = topicTasks(id);
    const problems = [];

    if (payload.contentVersion !== undefined && Number(payload.contentVersion) !== contentVersion) {
      problems.push('CONTENT_VERSION_MISMATCH');
    }
    const nonEmpty = (v) => typeof v === 'string' && v.trim().length > 0;
    const runReference = nonEmpty(payload.runReference) ? payload.runReference.trim() : '';
    const inputsHash = nonEmpty(payload.inputsHash) ? payload.inputsHash.trim() : '';
    const evidenceSummary = nonEmpty(payload.evidenceSummary) ? payload.evidenceSummary.trim() : '';
    const author = nonEmpty(payload.author) ? payload.author.trim() : '';
    const reviewer = nonEmpty(payload.reviewer) ? payload.reviewer.trim() : '';
    const verdict = String(payload.verdict || '').trim().toLowerCase();
    const criticalErrors = payload.criticalErrors;

    if (!runReference) problems.push('RUN_REFERENCE_MISSING');
    if (!inputsHash) problems.push('INPUTS_HASH_MISSING');
    if (!evidenceSummary) problems.push('EVIDENCE_SUMMARY_MISSING');
    if (!author || !reviewer) problems.push('REVIEW_MISSING');
    else if (author.toLowerCase() === reviewer.toLowerCase()) problems.push('REVIEWER_NOT_INDEPENDENT');
    if (payload.reconciliationMatched !== true) problems.push('RECONCILIATION_MISMATCH');
    if (payload.emptyFolderRerun !== true) problems.push('REPRODUCTION_NOT_SHOWN');
    if (payload.incidentLogPresent !== true) problems.push('INCIDENT_LOG_MISSING');
    if ((id === 'T08' || payload.requireDissent === true) && payload.dissentRecorded !== true) {
      problems.push('DISSENT_NOT_RECORDED');
    }
    if (!PROJECT_VERDICTS.has(verdict)) problems.push('INVALID_VERDICT');
    if (typeof criticalErrors !== 'number' || !Number.isInteger(criticalErrors) || criticalErrors < 0) {
      problems.push('CRITICAL_ERRORS_NOT_STATED');
    }

    // Check unseen task exposure on the account
    if (payload.unseenTasksClean === false) {
      problems.push('UNSEEN_TASK_REVEALED');
    } else {
      const prog = loadProgress(storage, id);
      const taskVer = tasksDoc.version || 1;
      for (const t of (tasksDoc.tasks || [])) {
        const attempts = prog.attempts.filter((a) => a.task_id === t.id && a.content_version === contentVersion && a.task_version === taskVer);
        const firstRevealed = attempts.some((a) => a.firstTry && a.revealed_before === 1);
        const hasCleanLater = attempts.some((a) => a.state === 'correct' && a.reviewId && a.reviewFirstTry && a.hints_seen === 0);
        if (firstRevealed && !hasCleanLater) {
          problems.push('UNSEEN_TASK_REVEALED');
          break;
        }
      }
    }

    if (problems.length) {
      return { error: 'Project review packet is incomplete or invalid.', code: 'INVALID_PROJECT_PACKET', problems: [...new Set(problems)], status: 400 };
    }

    const status = criticalErrors > 0 ? 'open_critical' : 'verified';
    const now = new Date().toISOString();
    const packetJson = JSON.stringify({
      evidenceSummary,
      reconciliationMatched: true,
      emptyFolderRerun: true,
      incidentLogPresent: true,
      dissentRecorded: Boolean(payload.dissentRecorded),
      notes: nonEmpty(payload.notes) ? payload.notes.trim() : ''
    });
    const info = storage.db.prepare(`
      INSERT INTO quant_project_reviews (
        topic_id, project_code, content_version, run_reference, inputs_hash,
        author_name, reviewer_name, verdict, status, critical_errors, packet_json, reviewed_at
      ) VALUES (?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?)
    `).run(id, projectCode, contentVersion, runReference, inputsHash, author, reviewer, verdict, status, criticalErrors, packetJson, now);

    return {
      ok: true,
      reviewId: Number(info.lastInsertRowid),
      topicId: id,
      projectCode,
      contentVersion,
      verdict,
      status,
      projectVerified: status === 'verified',
      criticalErrors,
      ...(status === 'open_critical' ? { reason: 'Critical error keeps the project open even with a high score.' } : {})
    };
  }

  function progress(storage, { today = localToday() } = {}) {
    const all = loadProgress(storage);
    const evidence = [...groupByTopic(all)].filter(([id]) => authoredIds.has(id)).map(([id, prog]) => topicEvidence(id, prog));
    return {
      reading: all.reading,
      attempts: all.attempts,
      reveals: all.reveals,
      reviews: all.reviews,
      projectReviews: all.projectReviews,
      counts: {
        lessonsRead: evidence.reduce((n, ev) => n + ev.lessonsRead, 0),
        attempts: all.attempts.length,
        independentPasses: evidence.reduce((n, ev) => n + (ev.independentCount > 0 ? 1 : 0), 0),
        projectVerified: evidence.filter((ev) => ev.projectVerified).length,
        reveals: all.reveals.filter((r) => !r.task_id.endsWith('#hints')).length,
        dueReviews: all.reviews.filter((r) => r.status === 'pending' && r.due_date <= today).length
      }
    };
  }

  return {
    available,
    quantDir,
    quantBooksDir,
    authoredIds,
    overview,
    getTopic,
    getFixture,
    resolveSourceAvailability,
    getPrivateBookFile,
    readBookChapter,
    markReading,
    submitAttempt,
    selfCheck,
    nextHint,
    postponeReview,
    revealAnswer,
    submitProjectReview,
    progress
  };
}

/**
 * scripts/build-quant.js — Offline compiler & graph validator for Summit Quant Trading.
 *
 * Extracts QUANT-PLAN.md into structured JSON under learn/quant/:
 *   - curriculum.json        (public: areas, topics, lessons, prereqs, waves, milestones)
 *   - sources.public.json    (public: 32 books, 8 firm resources, 546 source units — NO local paths/hashes)
 *   - sources.private.json   (untracked local only: relative paths & SHA-256 fingerprints)
 *
 * Usage:
 *   node scripts/build-quant.js --extract      Write JSON manifests from QUANT-PLAN.md and validate
 *   node scripts/build-quant.js --check        Validate manifests and authored topics (no writes)
 *   node scripts/build-quant.js --out <dir>    Write manifests to an alternate directory (for tests)
 *   node scripts/build-quant.js --no-private   Skip writing sources.private.json
 */

import { existsSync, readFileSync, readdirSync, writeFileSync, mkdirSync } from 'node:fs';
import path from 'node:path';
import { fileURLToPath } from 'node:url';
import { parseFrontMatter, renderLearnMarkdown } from './lib/learn-markdown.js';
import { sanitizeSvg } from './lib/svg-sanitize.js';
import { quantCodeResolver } from './lib/quant-code.js';

const ROOT = path.resolve(path.dirname(fileURLToPath(import.meta.url)), '..');
const DEFAULT_PLAN = path.join(ROOT, 'QUANT-PLAN.md');
const DEFAULT_QUANT_DIR = path.join(ROOT, 'learn', 'quant');

export const TOPIC_ID_RE = /^[A-T]\d{2}$/;
export const LESSON_ID_RE = /^[A-T]\d{2}\.\d{2}$/;
export const SOURCE_UNIT_RE = /^BK\d{2}\.[A-Z0-9]+$/;
export const BOOK_CODE_RE = /^BK\d{2}$/;
export const FIRM_RESOURCE_RE = /^R\d{2}$/;

function decodeEntities(s) {
  return String(s ?? '')
    .replaceAll('&#38;', '&')
    .replaceAll('&amp;', '&')
    .replaceAll('&#62;', '>')
    .replaceAll('&#60;', '<')
    .replaceAll('&#42;', '*')
    .replaceAll('&#95;', '_')
    .replaceAll('&quot;', '"');
}

function unescapeUrl(s) {
  try {
    return decodeURIComponent(s);
  } catch {
    return s;
  }
}

function isSafeRelPath(p) {
  if (!p || typeof p !== 'string') return false;
  if (p.includes('\0') || path.isAbsolute(p)) return false;
  if (/^[a-zA-Z]:/.test(p)) return false;
  const norm = path.posix.normalize(p.replaceAll('\\', '/'));
  return !norm.startsWith('..') && norm !== '.';
}

export function extractBlock(text, key) {
  const start = `<!-- BEGIN ${key} -->`;
  const stop = `<!-- END ${key} -->`;
  const a = text.indexOf(start);
  if (a === -1) return null;
  const b = text.indexOf(stop, a + start.length);
  if (b === -1) return null;
  if (text.indexOf(start, a + start.length) !== -1) {
    throw new Error(`Duplicate BEGIN marker for ${key}`);
  }
  return text.slice(a + start.length, b).trim();
}

function parseFirstSourceLink(cell) {
  const codeMatch = cell.match(/\[(BK\d{2}\.[A-Z0-9]+)\]\(#/);
  const code = codeMatch ? codeMatch[1] : null;
  // Extract optional human locator label such as "PDF 35", "HTML #c12", "EPUB 1"
  const locMatch = cell.match(/\[((?:PDF|HTML|EPUB)[^\]]+)\]\([^)]+\)/);
  let locator = locMatch ? locMatch[1].trim() : null;
  const fragMatch = cell.match(/·\s*`([^`]+)`/);
  if (fragMatch) {
    locator = locator ? `${locator} (${fragMatch[1]})` : fragMatch[1];
  }
  const shortBookMatch = cell.match(/\]\([^)]+\)\s*·\s*([^·|]+?)\s*·\s*\[/);
  const shortBook = shortBookMatch ? decodeEntities(shortBookMatch[1].trim()) : null;
  return { code, shortBook, locator };
}

function parseSupportingSources(line) {
  const out = [];
  const re = /\[(BK\d{2}\.[A-Z0-9]+)\]\(#[^)]+\)(?:\s*·\s*([^,]+))?/g;
  let m;
  while ((m = re.exec(line)) !== null) {
    out.push({
      code: m[1],
      note: m[2] ? decodeEntities(m[2].trim()) : ''
    });
  }
  return out;
}

export function parseQuantPlan(mdText) {
  const text = mdText.replace(/\r\n/g, '\n');

  // 1. Areas table
  const areasSection = text.split('## 10. Routes and prerequisite graph', 2)[1]
    ?.split('### Milestones and complete routes', 2)[0] || '';
  const areas = [];
  for (const line of areasSection.split('\n')) {
    const m = line.match(/^\|\s*\[([A-T])\s*·\s*([^\]]+)\]\(#area-[a-t]\)\s*\|\s*(\d+)\s*\|\s*(.+?)\s*\|$/);
    if (m) {
      areas.push({
        code: m[1],
        title: decodeEntities(m[2].trim()),
        plannedTopicCount: Number(m[3]),
        outcome: decodeEntities(m[4].trim()),
        topicIds: []
      });
    }
  }

  // 2. Waves map
  const wavesSection = text.split('### Authoring waves', 2)[1]
    ?.split('<a id="directory">', 2)[0] || '';
  const waveByTopic = new Map();
  const waves = [];
  for (const line of wavesSection.split('\n')) {
    const m = line.match(/^-\s*\*\*Wave\s+(\d+)\*\*\s*·\s*(.+)$/);
    if (!m) continue;
    const waveNum = Number(m[1]);
    const ids = [...m[2].matchAll(/\[([A-T]\d{2})\]\(#/g)].map((x) => x[1]);
    waves.push({ wave: waveNum, topicIds: ids });
    for (const id of ids) waveByTopic.set(id, waveNum);
  }

  // 3. Milestones
  const msSection = text.split('### Milestones and complete routes', 2)[1]
    ?.split('### Authoring waves', 2)[0] || '';
  const milestones = [];
  const msLines = msSection.split('\n');
  for (let i = 0; i < msLines.length; i++) {
    const m = msLines[i].trim().match(/^\*\*\[([A-T]\d{2})\]\(#[^)]+\)\s*·\s*([^·]+?)\s*·\s*(\d+)\s+topics?\*\*$/);
    if (!m) continue;
    milestones.push({
      targetId: m[1],
      title: decodeEntities(m[2].trim()),
      expectedCount: Number(m[3]),
      summaryLine: (msLines[i + 1] || '').trim()
    });
  }

  // 4. Topics (<!-- BEGIN A01 --> ... <!-- END A01 -->)
  const topicIds = [...text.matchAll(/<!-- BEGIN ([A-T]\d{2}) -->/g)].map((m) => m[1]);
  const topics = [];
  const lessons = [];
  for (const id of topicIds) {
    const block = extractBlock(text, id);
    if (!block) throw new Error(`Failed to extract topic block ${id}`);
    const titleMatch = block.match(/^###\s+([A-T]\d{2})\s*·\s*(.+)$/m);
    if (!titleMatch) throw new Error(`Missing heading in topic block ${id}`);
    const reqMatch = block.match(/^\*\*Requires\*\*\s*(.+)$/m);
    const requires = reqMatch
      ? [...reqMatch[1].matchAll(/\[([A-T]\d{2})\]\(#/g)].map((m) => m[1])
      : [];
    const alsoMatch = block.match(/^\*\*Also use\*\*\s*(.+)$/m);
    const supportingSources = alsoMatch ? parseSupportingSources(alsoMatch[1]) : [];

    const topicLessons = [];
    for (const line of block.split('\n')) {
      const lm = line.match(/^\|\s*([A-T]\d{2}\.\d{2})\s*\|\s*([^|]+?)\s*\|\s*([^|]+?)\s*\|$/);
      if (!lm) continue;
      const src = parseFirstSourceLink(lm[3]);
      const lesson = {
        id: lm[1],
        appId: `QT-${lm[1]}`,
        topicId: id,
        order: Number(lm[1].split('.')[1]),
        title: decodeEntities(lm[2].trim()),
        firstSource: src.code,
        firstSourceBook: src.shortBook,
        firstSourceLocator: src.locator
      };
      topicLessons.push(lesson);
      lessons.push(lesson);
    }

    const buildMatch = block.match(/^\*\*Build\.\*\*\s*(.+)$/m);
    const exitMatch = block.match(/^\*\*Exit check\.\*\*\s*(.+)$/m);
    const areaCode = id[0];
    const topic = {
      id,
      appId: `QT-${id}`,
      area: areaCode,
      title: decodeEntities(titleMatch[2].trim()),
      wave: waveByTopic.get(id) ?? null,
      requires,
      supportingSources,
      lessonIds: topicLessons.map((l) => l.id),
      build: buildMatch ? decodeEntities(buildMatch[1].trim()) : '',
      exitCheck: exitMatch ? decodeEntities(exitMatch[1].trim()) : ''
    };
    topics.push(topic);
    const areaObj = areas.find((a) => a.code === areaCode);
    if (areaObj) areaObj.topicIds.push(id);
  }

  // 5. Book register (32 active books)
  const regSection = text.split('## 13. Register of the 32 local books', 2)[1]
    ?.split('## 14. Source atlas', 2)[0] || '';
  const books = [];
  for (const line of regSection.split('\n')) {
    const m = line.match(/^\|\s*\[(BK\d{2})\]\(#[^)]+\)\s*\|\s*\[([^\]]+)\]\(([^)]+)\)\s*\|\s*([^|]+?)\s*\|\s*([^|]+?)\s*\|\s*(\d+)\s*\|$/);
    if (!m) continue;
    books.push({
      code: m[1],
      title: decodeEntities(m[2].trim()),
      authorOrEdition: decodeEntities(m[4].trim()),
      shelf: m[5].trim(),
      plannedUnits: Number(m[6]),
      _rawHref: m[3].trim()
    });
  }

  // 6. Firm resources (R38–R46)
  const firmSection = text.split('### Firm resources already in the active folder', 2)[1]
    ?.split('<a id="scope">', 2)[0] || '';
  const firmResources = [];
  const firmPrivate = {};
  for (const line of firmSection.split('\n')) {
    const m = line.match(/^-\s*\*\*\[(R\d{2})\s*·\s*([^\]]+)\]\(([^)]+)\)\*\*\s*—\s*(.+)$/);
    if (!m) continue;
    const code = m[1];
    const [destPart, ...noteParts] = m[4].split('·').map((s) => s.trim());
    const destinations = [...destPart.matchAll(/\b([A-T]\d{2})\b/g)].map((x) => x[1]);
    firmResources.push({
      code,
      label: decodeEntities(m[2].trim()),
      destinations,
      note: decodeEntities(noteParts.join(' · '))
    });
    const relHref = unescapeUrl(m[3].trim()).replace(/^\.\.\/Quant Trading\//, '');
    firmPrivate[code] = {
      relPath: relHref,
      kind: path.extname(relHref).slice(1).toLowerCase()
    };
  }

  // 7. Atlas private fingerprints + 546 source units
  const atlasSection = text.split('## 14. Source atlas', 2)[1]
    ?.split('## 15. Closing audit', 2)[0] || '';
  const booksPrivate = {};
  const bookChunkRe = /<a id="bk\d{2}"><\/a>\n### (BK\d{2})\s*·\s*[^\n]+([\s\S]*?)(?=<a id="bk\d{2}"><\/a>\n### BK\d{2}|$)/g;
  let bm;
  while ((bm = bookChunkRe.exec(atlasSection)) !== null) {
    const code = bm[1];
    const chunk = bm[2];
    const fileMatch = chunk.match(/^File `([^`]+)`/m);
    const shaMatch = chunk.match(/^SHA-256 `([0-9a-f]{64})`/m);
    if (fileMatch) {
      const rel = fileMatch[1].replace(/^\.\.\/Quant Trading\/Books\//, '');
      const ext = path.extname(rel).slice(1).toLowerCase();
      booksPrivate[code] = {
        relPath: rel,
        kind: ext,
        sha256: shaMatch ? shaMatch[1] : null
      };
    }
  }

  const unitIds = [...atlasSection.matchAll(/<!-- BEGIN (BK\d{2}\.[A-Z0-9]+) -->/g)].map((m) => m[1]);
  const units = [];
  for (const uid of unitIds) {
    const block = extractBlock(atlasSection, uid);
    if (!block) throw new Error(`Failed to extract unit block ${uid}`);
    const headMatch = block.match(/^####\s+(BK\d{2}\.[A-Z0-9]+)\s*·\s*(.+)$/m);
    if (!headMatch) throw new Error(`Missing heading in unit block ${uid}`);
    const bookCode = uid.split('.')[0];
    const arrowIdx = block.indexOf('→');
    const destLine = arrowIdx >= 0 ? block.slice(arrowIdx).split('\n', 1)[0] : '';
    const destinations = [...destLine.matchAll(/\[([A-T]\d{2})\]\(#/g)].map((m) => m[1]);
    const pdfStart = block.match(/^\[PDF (\d+)\]/m);
    const htmlStart = block.match(/^\[HTML (#[^\]]+)\]/m);
    const epubStart = block.match(/^\[EPUB ([^\]]+)\]/m);
    const epubItem = block.match(/·\s*`([^`]+\.(?:xhtml|html)(?:#[^`]*)?)`/);
    units.push({
      code: uid,
      book: bookCode,
      title: decodeEntities(headMatch[2].trim()),
      destinations,
      locator: pdfStart
        ? { type: 'pdf', page: Number(pdfStart[1]) }
        : htmlStart
          ? { type: 'html', fragment: htmlStart[1] }
          : epubStart
            ? { type: 'epub', unit: epubStart[1], item: epubItem ? epubItem[1] : null }
            : null
    });
  }

  // Strip _rawHref from public books
  const publicBooks = books.map(({ _rawHref, ...rest }) => rest);

  return {
    schema: 'summit.quant.curriculum.1',
    planBaseline: '2026-12-24',
    edition: 1,
    areas,
    topics,
    lessons,
    waves,
    milestones,
    sourcesPublic: {
      schema: 'summit.quant.sources.public.1',
      planBaseline: '2026-12-24',
      books: publicBooks,
      firmResources,
      units
    },
    sourcesPrivate: {
      schema: 'summit.quant.sources.private.1',
      note: 'Local private path mapping and SHA-256 fingerprints. Never commit or ship in public builds.',
      books: booksPrivate,
      firmResources: firmPrivate
    }
  };
}

export function computeTransitiveClosure(targetId, topicMap) {
  const visited = new Set();
  const ordered = [];
  function visit(id) {
    if (visited.has(id)) return;
    visited.add(id);
    const t = topicMap.get(id);
    if (!t) throw new Error(`Unknown prerequisite topic "${id}"`);
    for (const req of t.requires) visit(req);
    ordered.push(id);
  }
  visit(targetId);
  return ordered;
}

export function validateQuantData(data) {
  const errors = [];
  const { areas, topics, lessons, milestones, sourcesPublic } = data;

  if (areas.length !== 20) errors.push(`Expected 20 areas, got ${areas.length}`);
  if (topics.length !== 174) errors.push(`Expected 174 topics, got ${topics.length}`);
  if (lessons.length !== 870) errors.push(`Expected 870 lessons, got ${lessons.length}`);
  if (sourcesPublic.books.length !== 32) errors.push(`Expected 32 books, got ${sourcesPublic.books.length}`);
  if (sourcesPublic.firmResources.length !== 8) errors.push(`Expected 8 firm resources, got ${sourcesPublic.firmResources.length}`);
  if (sourcesPublic.units.length !== 546) errors.push(`Expected 546 source units, got ${sourcesPublic.units.length}`);

  const topicMap = new Map();
  for (const t of topics) {
    if (!TOPIC_ID_RE.test(t.id)) errors.push(`Malformed topic ID: ${t.id}`);
    if (topicMap.has(t.id)) errors.push(`Duplicate topic ID: ${t.id}`);
    topicMap.set(t.id, t);
  }

  const lessonIds = new Set();
  for (const l of lessons) {
    if (!LESSON_ID_RE.test(l.id)) errors.push(`Malformed lesson ID: ${l.id}`);
    if (lessonIds.has(l.id)) errors.push(`Duplicate lesson ID: ${l.id}`);
    lessonIds.add(l.id);
    if (!topicMap.has(l.topicId)) errors.push(`Lesson ${l.id} references unknown topic ${l.topicId}`);
  }

  const unitMap = new Map();
  for (const u of sourcesPublic.units) {
    if (!SOURCE_UNIT_RE.test(u.code)) errors.push(`Malformed source unit code: ${u.code}`);
    if (unitMap.has(u.code)) errors.push(`Duplicate source unit code: ${u.code}`);
    unitMap.set(u.code, u);
  }

  // Check prerequisites exist and DAG is acyclic (Kahn's algorithm)
  const indeg = new Map(topics.map((t) => [t.id, 0]));
  const adj = new Map(topics.map((t) => [t.id, []]));
  for (const t of topics) {
    for (const req of t.requires) {
      if (!topicMap.has(req)) {
        errors.push(`Topic ${t.id} requires unknown topic ${req}`);
      } else {
        adj.get(req).push(t.id);
        indeg.set(t.id, indeg.get(t.id) + 1);
      }
    }
  }
  const queue = [...indeg.entries()].filter(([, d]) => d === 0).map(([id]) => id);
  let visited = 0;
  while (queue.length > 0) {
    const cur = queue.shift();
    visited++;
    for (const nxt of adj.get(cur) || []) {
      const nd = indeg.get(nxt) - 1;
      indeg.set(nxt, nd);
      if (nd === 0) queue.push(nxt);
    }
  }
  if (visited !== topics.length) {
    errors.push(`Prerequisite graph has a cycle: visited ${visited} of ${topics.length} topics`);
  }

  // Every lesson firstSource and supportingSource must exist
  const referencedUnits = new Set();
  for (const l of lessons) {
    if (!l.firstSource || !unitMap.has(l.firstSource)) {
      errors.push(`Lesson ${l.id} has unknown firstSource: ${l.firstSource}`);
    } else {
      referencedUnits.add(l.firstSource);
    }
  }
  for (const t of topics) {
    for (const s of t.supportingSources) {
      if (!unitMap.has(s.code)) {
        errors.push(`Topic ${t.id} has unknown supporting source: ${s.code}`);
      } else {
        referencedUnits.add(s.code);
      }
    }
  }
  for (const u of sourcesPublic.units) {
    if (u.destinations.length === 0) {
      errors.push(`Source unit ${u.code} has no teaching destination`);
    }
    for (const d of u.destinations) {
      if (!topicMap.has(d)) errors.push(`Source unit ${u.code} points to unknown topic ${d}`);
      else referencedUnits.add(u.code);
    }
  }
  const unassigned = sourcesPublic.units.filter((u) => !referencedUnits.has(u.code));
  if (unassigned.length > 0) {
    errors.push(`${unassigned.length} unassigned source unit(s): ${unassigned.map((u) => u.code).join(', ')}`);
  }

  // Milestones closure checks
  const EXPECTED_MILESTONES = {
    A04: 4, B09: 13, G08: 29, T01: 24, K01: 58, T02: 43,
    T03: 70, T04: 102, T05: 106, T06: 107, T07: 95, T08: 170, S10: 41
  };
  if (errors.length === 0) {
    if (milestones.length !== 13) {
      errors.push(`Expected 13 milestones, got ${milestones.length}`);
    }
    const seenMs = new Set();
    for (const ms of milestones) {
      seenMs.add(ms.targetId);
      const closure = computeTransitiveClosure(ms.targetId, topicMap);
      ms.topicIds = closure;
      if (closure.length !== ms.expectedCount) {
        errors.push(`Milestone ${ms.targetId} expected ${ms.expectedCount} topics, closure has ${closure.length}`);
      }
      if (EXPECTED_MILESTONES[ms.targetId] !== undefined && ms.expectedCount !== EXPECTED_MILESTONES[ms.targetId]) {
        errors.push(`Milestone ${ms.targetId} expected count ${EXPECTED_MILESTONES[ms.targetId]}, got ${ms.expectedCount}`);
      }
    }
    for (const id of Object.keys(EXPECTED_MILESTONES)) {
      if (!seenMs.has(id)) errors.push(`Missing expected milestone ${id}`);
    }
  }

  // Verify T08 covers all 170 topics of the programme. S07–S10 are an optional C++ track outside it.
  if (errors.length === 0 && topicMap.has('T08')) {
    const full = computeTransitiveClosure('T08', topicMap);
    if (full.length !== 170) {
      errors.push(`T08 transitive closure expected 170 topics, got ${full.length}`);
    }
  }

  return errors;
}

const filled = (v) => typeof v === 'string' && v.trim().length > 0;

/** A question must be answerable and explainable in the app, or the build stops. */
export function validateTask(task, key) {
  const errors = [];
  if (!filled(task.prompt)) errors.push('has no prompt');
  if (!filled(key.explanation) && !(filled(key.answer) && filled(key.working))) {
    errors.push('needs an explanation, or an answer with its working');
  }
  if (!filled(key.needs) && !(task.rubric || []).length) errors.push('needs a rubric or "needs" line to compare against');
  const seen = new Set();
  for (const f of task.fields || []) {
    if (!filled(f.name) || !filled(f.label) || seen.has(f.name)) errors.push(`has a field without a unique name and label (${f.name})`);
    seen.add(f.name);
    if (f.type === 'text') continue;
    const exp = key.fields?.[f.name];
    if (f.type === 'choice') {
      const options = (f.options || []).map((o) => String(typeof o === 'object' ? o.value : o));
      if (!options.includes(String(exp?.value))) errors.push(`field ${f.name} has no matching option`);
    } else if (f.type === 'number' || f.type === 'integer') {
      if (!Number.isFinite(exp?.value) || (f.type === 'integer' && !Number.isInteger(exp.value))) errors.push(`field ${f.name} has no usable value in the key`);
      else {
        if ((String(f.placeholder || '').match(/-?\d+(\.\d+)?/g) || []).some((n) => Number(n) === exp.value)) errors.push(`field ${f.name} shows its answer in the placeholder`);
        const tol = f.type === 'integer' ? 0 : Number(exp.tolerance ?? 1e-6);
        for (const m of exp.misconceptions || []) {
          const mv = Number(m.value);
          if (Number.isFinite(mv) && Math.abs(mv - Number(exp.value)) <= tol + 1e-9) {
            errors.push(`field ${f.name} misconception ${m.value} overlaps accepted interval around ${exp.value} (+/- ${tol})`);
          }
        }
      }
    } else {
      errors.push(`field ${f.name} has unsupported type "${f.type}"`);
    }
  }
  return errors;
}

export function validateAuthoredTopic(topicDir, topicId, curriculumMap, unitMap) {
  const errors = [];
  if (!TOPIC_ID_RE.test(topicId)) {
    return [`Invalid topic ID "${topicId}"`];
  }
  const topicJsonPath = path.join(topicDir, 'topic.json');
  if (!existsSync(topicJsonPath)) {
    return [`${topicId}: missing topic.json`];
  }
  let meta;
  try {
    meta = JSON.parse(readFileSync(topicJsonPath, 'utf8'));
  } catch (err) {
    return [`${topicId}: invalid topic.json (${err.message})`];
  }

  if (meta.id !== topicId) errors.push(`${topicId}: topic.json id mismatch (${meta.id})`);
  if (meta.appId !== `QT-${topicId}`) errors.push(`${topicId}: topic.json appId must be QT-${topicId}`);
  if (!Number.isInteger(meta.version) || meta.version < 1) {
    errors.push(`${topicId}: topic.json version must be a positive integer`);
  }
  if (!curriculumMap.has(topicId)) {
    errors.push(`${topicId}: not present in curriculum.json`);
  }

  // Check frame.md + 01.md..05.md
  const requiredMd = ['frame.md', '01.md', '02.md', '03.md', '04.md', '05.md'];
  const allowedFmKeys = new Set(['id', 'title', 'level', 'hard', 'prereqs', 'cues', 'version', 'firstSource', 'locator', 'status']);
  for (const name of requiredMd) {
    const fp = path.join(topicDir, name);
    if (!existsSync(fp)) {
      errors.push(`${topicId}: missing ${name}`);
      continue;
    }
    const raw = readFileSync(fp, 'utf8').replace(/\r\n/g, '\n');
    try {
      const { frontMatter: fm, body, bodyLineOffset } = parseFrontMatter(raw, {
        file: `${topicId}/${name}`,
        allowedKeys: allowedFmKeys,
        requiredKeys: ['id', 'title']
      });
      if (name === 'frame.md') {
        if (fm.id !== `QT-${topicId}.FRAME` && fm.id !== `${topicId}.FRAME`) {
          errors.push(`${topicId}/${name}: expected id QT-${topicId}.FRAME, got ${fm.id}`);
        }
      } else {
        const num = name.slice(0, 2);
        if (fm.id !== `QT-${topicId}.${num}`) {
          errors.push(`${topicId}/${name}: expected id QT-${topicId}.${num}, got ${fm.id}`);
        }
        if (fm.firstSource && !unitMap.has(fm.firstSource)) {
          errors.push(`${topicId}/${name}: unknown firstSource ${fm.firstSource}`);
        }
      }
      // Render Markdown + math to catch broken equations or unsafe HTML
      renderLearnMarkdown(body, {
        file: `${topicId}/${name}`,
        lineOffset: bodyLineOffset,
        sectionId: fm.id,
        resolveLink: (t) => ({ exists: true, label: t, kind: 'quant', href: `#${t}` }),
        resolveCode: quantCodeResolver(topicDir),
        resolveImage: (src) => {
          if (!isSafeRelPath(src)) {
            throw new Error(`Unsafe image path: ${src}`);
          }
          const imgPath = path.join(topicDir, src);
          if (!existsSync(imgPath)) {
            throw new Error(`Missing image: ${src}`);
          }
          if (src.endsWith('.svg')) {
            const cleaned = sanitizeSvg(readFileSync(imgPath, 'utf8'), { idPrefix: `${topicId}-${path.basename(src, '.svg')}` });
            return { html: `<figure class="quant-figure">${cleaned.svg}</figure>` };
          }
          return { html: '' };
        }
      });
    } catch (err) {
      errors.push(`${topicId}/${name}: ${err.message}`);
    }
  }

  // Optional sheets: practice.md (every numbered problem needs an answer), real.md and further.md (its web sources live in further.json)
  if (existsSync(path.join(topicDir, 'further.md'))) {
    try {
      const { sources } = JSON.parse(readFileSync(path.join(topicDir, 'further.json'), 'utf8'));
      if (!sources?.length) throw new Error('no sources');
      for (const s of sources) {
        for (const field of ['title', 'url', 'locator', 'use', 'checkedAt']) if (!s[field]) throw new Error(`source "${s.title}" has no ${field}`);
        if (!s.url.startsWith('https://')) throw new Error(`source "${s.title}" needs an https address`);
      }
    } catch (err) {
      errors.push(`${topicId}/further.json: ${err.message}`);
    }
  }
  for (const name of ['practice.md', 'real.md', 'further.md']) {
    const fp = path.join(topicDir, name);
    if (!existsSync(fp)) continue;
    const raw = readFileSync(fp, 'utf8').replace(/\r\n/g, '\n');
    try {
      if (!/^# .+\n/.test(raw)) throw new Error('must start with a "# " title');
      const problems = (raw.match(/^\*\*\d+\.\*\*/gm) || []).length;
      const answers = (raw.match(/^<details class="answer">/gm) || []).length;
      if (problems !== answers) throw new Error(`${problems} problems but ${answers} answers`);
      renderLearnMarkdown(raw.slice(raw.indexOf('\n') + 1), {
        file: `${topicId}/${name}`,
        lineOffset: 1,
        sectionId: `QT-${topicId}.${path.basename(name, '.md').toUpperCase()}`,
        resolveLink: (t) => ({ exists: true, label: t, kind: 'quant', href: `#${t}` }),
        resolveCode: quantCodeResolver(topicDir),
        resolveImage: (src) => {
          if (!isSafeRelPath(src) || !existsSync(path.join(topicDir, src))) throw new Error(`Missing or unsafe image: ${src}`);
          return { html: '' };
        }
      });
    } catch (err) {
      errors.push(`${topicId}/${name}: ${err.message}`);
    }
  }

  // Check assessment task & answer version alignment
  const taskPath = path.join(topicDir, 'assessment', 'tasks.json');
  const keyPath = path.join(topicDir, 'assessment', 'answers.json');
  if (!existsSync(taskPath)) {
    errors.push(`${topicId}: missing assessment/tasks.json`);
  } else if (!existsSync(keyPath)) {
    errors.push(`${topicId}: missing assessment/answers.json`);
  } else {
    try {
      const tasks = JSON.parse(readFileSync(taskPath, 'utf8'));
      const answers = JSON.parse(readFileSync(keyPath, 'utf8'));
      if (tasks.version !== answers.version) {
        errors.push(`${topicId}: stale answer version (tasks v${tasks.version} vs answers v${answers.version})`);
      }
      if (tasks.contentVersion !== meta.version) {
        errors.push(`${topicId}: tasks.contentVersion (${tasks.contentVersion}) does not match topic.json version (${meta.version})`);
      }
      if (!(tasks.tasks || []).length) errors.push(`${topicId}: no assessment tasks`);
      for (const task of tasks.tasks || []) {
        const key = answers.answers?.[task.id];
        if (!key) errors.push(`${topicId}: missing answer record for task ${task.id}`);
        else errors.push(...validateTask(task, key).map((e) => `${topicId}: ${task.id} ${e}`));
      }
    } catch (err) {
      errors.push(`${topicId}: invalid assessment JSON (${err.message})`);
    }
  }

  // Check figures SVG sanitization
  const figDir = path.join(topicDir, 'figures');
  if (existsSync(figDir)) {
    for (const f of readdirSync(figDir)) {
      if (!isSafeRelPath(f)) errors.push(`${topicId}: unsafe figure filename ${f}`);
      if (f.endsWith('.svg')) {
        const svg = readFileSync(path.join(figDir, f), 'utf8');
        if (/<script\b|on\w+\s*=/i.test(svg)) {
          errors.push(`${topicId}/figures/${f}: contains disallowed script or event handler`);
        }
        if (/&(?!(?:#\d+|#x[\da-f]+|[a-z][\w]*);)/i.test(svg)) {
          errors.push(`${topicId}/figures/${f}: has an unescaped "&"`);
        }
      }
    }
  }

  // Check lab & evidence directories exist
  const labDir = path.join(topicDir, 'lab');
  if (!existsSync(labDir)) {
    errors.push(`${topicId}: missing lab/ directory`);
  } else {
    const sheets = ['prompt.md', 'solution.md'].filter((n) => existsSync(path.join(labDir, n)));
    if (sheets.length === 1 || (sheets.length === 0 && !existsSync(path.join(labDir, 'lab.json')))) {
      errors.push(`${topicId}: lab needs both prompt.md and solution.md, or a lab.json`);
    }
    for (const name of sheets) {
      const raw = readFileSync(path.join(labDir, name), 'utf8').replace(/\r\n/g, '\n');
      try {
        if (!/^# .+\n/.test(raw)) throw new Error('must start with a "# " title');
        renderLearnMarkdown(raw.slice(raw.indexOf('\n') + 1), {
          file: `${topicId}/lab/${name}`,
          lineOffset: 1,
          sectionId: `QT-${topicId}.LAB`,
          resolveLink: (t) => ({ exists: true, label: t, kind: 'quant', href: `#${t}` }),
          resolveCode: quantCodeResolver(topicDir),
          resolveImage: (src) => {
            if (!isSafeRelPath(src) || !existsSync(path.join(topicDir, src))) throw new Error(`Missing or unsafe image: ${src}`);
            return { html: '' };
          }
        });
      } catch (err) {
        errors.push(`${topicId}/lab/${name}: ${err.message}`);
      }
    }
  }
  const claimsPath = path.join(topicDir, 'evidence', 'claims.json');
  if (!existsSync(claimsPath)) {
    errors.push(`${topicId}: missing evidence/claims.json`);
  } else {
    try {
      const claimsDoc = JSON.parse(readFileSync(claimsPath, 'utf8'));
      const haveUnits = new Set((claimsDoc.claims || []).map((c) => c.sourceCode).filter(Boolean));
      const curTopic = curriculumMap.get(topicId);
      if (curTopic) {
        for (const s of curTopic.supportingSources || []) {
          if (s.code && !haveUnits.has(s.code)) {
            errors.push(`${topicId}: evidence/claims.json missing planned supporting unit ${s.code}`);
          }
        }
      }
    } catch (err) {
      errors.push(`${topicId}: malformed evidence/claims.json (${err.message})`);
    }
  }

  return errors;
}

function main() {
  const args = process.argv.slice(2);
  const checkOnly = args.includes('--check');
  const extract = args.includes('--extract') || !checkOnly;
  const noPrivate = args.includes('--no-private');
  const outIdx = args.indexOf('--out');
  const outDir = outIdx >= 0 && args[outIdx + 1] ? path.resolve(args[outIdx + 1]) : DEFAULT_QUANT_DIR;
  const planIdx = args.indexOf('--plan');
  const planPath = planIdx >= 0 && args[planIdx + 1] ? path.resolve(args[planIdx + 1]) : DEFAULT_PLAN;

  if (!existsSync(planPath)) {
    console.error(`Missing plan file: ${planPath}`);
    process.exit(1);
  }

  let parsed;
  if (checkOnly && existsSync(path.join(outDir, 'curriculum.json')) && existsSync(path.join(outDir, 'sources.public.json'))) {
    const cur = JSON.parse(readFileSync(path.join(outDir, 'curriculum.json'), 'utf8'));
    const sp = JSON.parse(readFileSync(path.join(outDir, 'sources.public.json'), 'utf8'));
    parsed = {
      areas: cur.areas,
      topics: cur.topics,
      lessons: cur.lessons,
      waves: cur.waves,
      milestones: cur.milestones,
      sourcesPublic: sp
    };
  } else {
    const mdText = readFileSync(planPath, 'utf8');
    parsed = parseQuantPlan(mdText);
  }

  const errors = validateQuantData(parsed);

  // Validate authored topics if present
  const topicsDir = path.join(outDir, 'topics');
  const curMap = new Map(parsed.topics.map((t) => [t.id, t]));
  const unitMap = new Map(parsed.sourcesPublic.units.map((u) => [u.code, u]));
  const authoredIds = [];
  if (existsSync(topicsDir)) {
    for (const entry of readdirSync(topicsDir, { withFileTypes: true })) {
      if (!entry.isDirectory()) continue;
      authoredIds.push(entry.name);
      errors.push(...validateAuthoredTopic(path.join(topicsDir, entry.name), entry.name, curMap, unitMap));
    }
  }

  if (errors.length > 0) {
    console.error(`Quant build FAILED (${errors.length} error${errors.length === 1 ? '' : 's'}):`);
    for (const e of errors.slice(0, 40)) console.error('  -', e);
    process.exit(1);
  }

  if (extract && !checkOnly) {
    mkdirSync(outDir, { recursive: true });
    const curriculumOut = {
      schema: parsed.schema,
      planBaseline: parsed.planBaseline,
      edition: parsed.edition,
      counts: {
        areas: parsed.areas.length,
        topics: parsed.topics.length,
        lessons: parsed.lessons.length,
        waves: parsed.waves.length,
        milestones: parsed.milestones.length,
        authoredTopics: authoredIds.length
      },
      areas: parsed.areas,
      topics: parsed.topics,
      lessons: parsed.lessons,
      waves: parsed.waves,
      milestones: parsed.milestones
    };
    writeFileSync(path.join(outDir, 'curriculum.json'), JSON.stringify(curriculumOut, null, 2) + '\n', 'utf8');
    writeFileSync(path.join(outDir, 'sources.public.json'), JSON.stringify(parsed.sourcesPublic, null, 2) + '\n', 'utf8');
    if (!noPrivate && parsed.sourcesPrivate) {
      writeFileSync(path.join(outDir, 'sources.private.json'), JSON.stringify(parsed.sourcesPrivate, null, 2) + '\n', 'utf8');
    }
  }

  console.log(
    `Quant ${checkOnly ? 'check' : 'extract'} PASS · ${parsed.areas.length} areas · ` +
    `${parsed.topics.length} topics · ${parsed.lessons.length} lessons · ` +
    `${parsed.sourcesPublic.books.length} books · ${parsed.sourcesPublic.firmResources.length} firm resources · ` +
    `${parsed.sourcesPublic.units.length} source units · ${authoredIds.length} authored topic(s)`
  );
}

const isCli = process.argv[1] && path.resolve(process.argv[1]) === fileURLToPath(import.meta.url);
if (isCli) main();

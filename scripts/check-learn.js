// scripts/check-learn.js — Learn authoring tool: the automatic quality gates of LEARN-PLAN §17.13.
//
// Usage:  node scripts/check-learn.js [LNG-10 …]      (no IDs = every article under learn/articles)
//
// Gates checked here: 2 (word and element floors, §17.7), 3 (level tags), 6 (includes resolve and
// stress results PASS and are fresh), 10 (banned words; average sentence length under 20).
// Gate 14 is `npm run build-learn`. The rest are ticked by hand in learn/work/<ID>/review.md.
//
// Each section's kind comes from the table in learn/work/<ID>/outline.md:
//   | File | Kind | Level | …      Kind is one of core, hard, variant, method (a core section with no code floor).
// Element conventions the counter relies on:
//   picture  = a "> [!picture]" callout that contains a mapping table, plus the words "Where the picture breaks"
//   example  = a heading containing "example" (any case), or a {{trace: …}} include
//   problem  = a heading containing "Example problem E"
//   diagram  = an image ![…](img/….svg) or a {{frames: …}} include
//   mistake  = a "> [!watch]" callout
//   check    = a <details class="answer"> fold
//   why      = a "> [!why]" callout or a heading that starts with "Why"
//   pause    = a "> [!pause]" callout (hard sections need at least two: the staircase)
//   code     = a {{code: …}} include
import { createHash } from 'node:crypto';
import { existsSync, readFileSync, readdirSync } from 'node:fs';
import path from 'node:path';
import { fileURLToPath } from 'node:url';

const ROOT = path.resolve(path.dirname(fileURLToPath(import.meta.url)), '..');
const LEARN = path.join(ROOT, 'learn');
const SPATIAL = new Set(['DS', 'GR', 'TR', 'GEO', 'STR']);
const BANNED = /\b(obviously|clearly|trivially|simply|of course|it is easy to see|as is well known)\b/gi;

// Word floors: the user's rule of 22 December 2026 is about 2,000 words a section, flexible, no padding.
function floors(kind, level) {
  if (kind === 'variant') return { words: 800, example: 1, check: 2, code: 0 };
  const hardish = kind === 'hard' || level >= 6;
  const base = hardish
    ? { words: 1800, picture: 2, example: 3, mistake: 7, check: 7, pause: 2, why: 1, code: 2 }
    : { words: 1800, picture: 1, example: 2, mistake: 5, check: 5, why: 1, code: 2 };
  if (level >= 3 && level <= 5 && !hardish) base.problem = 1;
  if (kind === 'method') base.code = 0;
  return base;
}

// Visible prose only: no front matter, code, tables, display maths or include lines.
function prose(md) {
  return md
    .replace(/^---\n[\s\S]*?\n---\n/, '')
    .replace(/```[\s\S]*?```/g, ' ')
    .replace(/\$\$[\s\S]*?\$\$/g, ' ')
    .split('\n')
    .filter((l) => !/^\s*(>\s*)*\|/.test(l) && !/^\s*\{\{/.test(l))
    .join('\n')
    .replace(/<\/?[a-zA-Z][^>\n]*>/g, ' ')
    .replace(/\[\[(?:[^\]|]*\|)?([^\]]*)\]\]/g, '$1')
    .replace(/!\[[^\]]*\]\([^)]*\)/g, ' ')
    .replace(/\$[^$\n]+\$/g, 'X')
    .replace(/^\s*>\s?\[![a-z]+\]/gm, ' ')
    .replace(/^\s*>\s?/gm, '')
    .replace(/[*_~`#]/g, '');
}

const words = (text) => (text.match(/[\p{L}\p{N}][\p{L}\p{N}'’.-]*/gu) || []).length;

function sentences(text) {
  const body = text.split('\n').filter((l) => l.trim() && !/^\s*(\d+\.|-)\s/.test(l)).join(' ');
  return body.split(/(?<=[.!?])\s+(?=[A-Z"“(])/).map((s) => words(s)).filter((n) => n > 0);
}

function count(md) {
  const c = {};
  c.picture = (md.match(/^> \[!picture\][\s\S]*?(?=^(?!>)|(?![\s\S]))/gm) || []).filter((b) => /^>\s*\|/m.test(b)).length;
  c.breaks = /where the picture breaks/i.test(md);
  c.example = (md.match(/^#{3,4} .*example/gim) || []).length + (md.match(/\{\{trace:/g) || []).length;
  c.problem = (md.match(/^#{3,4} .*Example problem E\d/gm) || []).length;
  c.diagram = (md.match(/!\[[^\]]*\]\(img\//g) || []).length + (md.match(/\{\{frames:/g) || []).length;
  c.mistake = (md.match(/^> \[!watch\]/gm) || []).length;
  c.check = (md.match(/<details class="answer">/g) || []).length;
  c.why = (md.match(/^> \[!why\]/gm) || []).length + (md.match(/^#{3,4} Why/gm) || []).length;
  c.pause = (md.match(/^> \[!pause\]/gm) || []).length;
  c.code = (md.match(/\{\{code:/g) || []).length;
  return c;
}

function outlineKinds(id) {
  const p = path.join(LEARN, 'work', id, 'outline.md');
  const kinds = new Map();
  if (!existsSync(p)) return kinds;
  for (const line of readFileSync(p, 'utf8').split('\n')) {
    const m = line.match(/^\|\s*(\d{2}-[\w-]+\.md)\s*\|\s*(core|hard|variant|method)\s*\|/);
    if (m) kinds.set(m[1], m[2]);
  }
  return kinds;
}

function checkStress(id, problems) {
  const p = path.join(LEARN, 'code', id, 'stress.txt');
  if (!existsSync(p)) return problems.push(`gate 6: learn/code/${id}/stress.txt missing`);
  const text = readFileSync(p, 'utf8');
  if (!/^result: PASS$/m.test(text)) problems.push(`gate 6: stress result for ${id} is not PASS`);
  const files = (text.match(/^files: (.*)$/m) || [, ''])[1].split(/\s+/).filter(Boolean);
  for (const tok of files) {
    const [name, hash] = tok.split('=sha256:');
    const f = path.join(LEARN, 'code', id, name);
    if (!existsSync(f)) problems.push(`gate 6: ${name} listed in stress.txt is missing`);
    else if (createHash('sha256').update(readFileSync(f)).digest('hex') !== hash) problems.push(`gate 6: ${id}/${name} changed after the stress run (re-run scripts/stress.js)`);
  }
}

function checkArticle(dir) {
  const meta = JSON.parse(readFileSync(path.join(dir, 'article.json'), 'utf8'));
  const id = meta.id;
  const kinds = outlineKinds(id);
  const problems = [], notes = [];
  let total = 0;
  const rows = [];
  const files = readdirSync(dir).filter((f) => /^\d{2}-.*\.md$/.test(f)).sort();
  for (const f of files) {
    const md = readFileSync(path.join(dir, f), 'utf8').replace(/\r\n/g, '\n');
    const level = Number((md.match(/^level: L(\d)$/m) || [])[1]);
    if (!(level >= 0 && level <= 8)) problems.push(`gate 3: ${f} has no valid level tag`);
    const kind = kinds.get(f) || (/^hard: true$/m.test(md) ? 'hard' : 'core');
    if (!kinds.has(f)) notes.push(`${f}: kind not in outline.md, assumed ${kind}`);
    const text = prose(md);
    const w = words(text);
    total += w;
    const need = floors(kind, level);
    if (SPATIAL.has(id.split('-')[0]) && kind !== 'variant') need.diagram = 1;
    const have = count(md);
    const short = [];
    // No word quota for the cryptography topics (user, 24 December).
    if (/^(CRY|SYM|HSH|PUB|KEY|ADV|SEC)-/.test(id)) need.words = 0;
    if (w < need.words) short.push(`words ${w}/${need.words}`);
    for (const [k, v] of Object.entries(need)) if (k !== 'words' && (have[k] || 0) < v) short.push(`${k} ${have[k] || 0}/${v}`);
    if (need.picture && !have.breaks) short.push('no "Where the picture breaks"');
    for (const s of short) problems.push(`gate 2: ${f}: ${s}`);
    const banned = [...text.matchAll(BANNED)].map((m) => m[0].toLowerCase());
    if (banned.length) problems.push(`gate 10: ${f}: banned words: ${[...new Set(banned)].join(', ')}`);
    const justs = (text.match(/\bjust\b/gi) || []).length;
    if (justs) notes.push(`${f}: "just" appears ${justs}x; confirm none hides real work`);
    const sl = sentences(text);
    const avg = sl.length ? sl.reduce((a, b) => a + b, 0) / sl.length : 0;
    if (avg >= 20) problems.push(`gate 10: ${f}: average sentence length ${avg.toFixed(1)} (must be under 20)`);
    rows.push(`  ${f.padEnd(34)} ${kind.padEnd(8)} L${level}  ${String(w).padStart(6)} words  avg sentence ${avg.toFixed(1)}  ${short.length ? 'SHORT' : 'ok'}`);
  }
  const frame = path.join(dir, 'article.md');
  if (existsSync(frame)) {
    const t = prose(readFileSync(frame, 'utf8').replace(/\r\n/g, '\n'));
    const fw = words(t);
    total += fw;
    rows.push(`  ${'article.md (frame)'.padEnd(34)} frame    --  ${String(fw).padStart(6)} words`);
    // The cryptography topics have no word quota (user, 24 December).
    if (fw < (/^(CRY|SYM|HSH|PUB|KEY|ADV|SEC)-/.test(id) ? 100 : 1200)) problems.push(`gate 2: article.md frame has only ${fw} words`);
    const banned = [...t.matchAll(BANNED)].map((m) => m[0].toLowerCase());
    if (banned.length) problems.push(`gate 10: article.md: banned words: ${[...new Set(banned)].join(', ')}`);
  }
  if (existsSync(path.join(LEARN, 'code', id))) checkStress(id, problems);
  return { id, total, rows, problems, notes };
}

const wanted = new Set(process.argv.slice(2));
const artRoot = path.join(LEARN, 'articles');
let failed = 0;
for (const domain of existsSync(artRoot) ? readdirSync(artRoot) : []) {
  for (const a of readdirSync(path.join(artRoot, domain))) {
    const dir = path.join(artRoot, domain, a);
    if (!existsSync(path.join(dir, 'article.json'))) continue;
    if (wanted.size && ![...wanted].some((w) => a.startsWith(`${w}-`))) continue;
    const r = checkArticle(dir);
    console.log(`${r.id}: ${r.total} words`);
    r.rows.forEach((l) => console.log(l));
    r.notes.forEach((n) => console.log(`  note: ${n}`));
    r.problems.forEach((p) => console.log(`  FAIL ${p}`));
    console.log(r.problems.length ? `  ${r.problems.length} gate failure(s)` : '  automatic gates: PASS');
    if (r.problems.length) failed++;
  }
}
process.exit(failed ? 1 : 0);

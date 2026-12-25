import { DatabaseSync } from 'node:sqlite';
import { readFileSync, writeFileSync, existsSync, mkdirSync } from 'node:fs';
import path from 'node:path';
import { fileURLToPath } from 'node:url';

const __dirname = path.dirname(fileURLToPath(import.meta.url));
const ROOT = path.resolve(__dirname, '..');
const PLAN_MD_PATH = process.env.SUMMIT_LADDER_MD
  || path.resolve(ROOT, '..', 'Zero to 2600 Competitive Programming Plan.md');
const CATALOG_DB_PATH = path.join(ROOT, 'data', 'catalog.db');
const OUT_JSON_PATH = path.join(ROOT, 'data', 'ladder-2600.json');

const PHASE_META = [
  { phase: 0, short: 'Set-up', rank: 'Launchpad', rankClass: 'rank-gray', targetRating: 0, targetLabel: 'Setup', gateDay: null },
  { phase: 1, short: 'C++ from zero', rank: 'Newbie Base', rankClass: 'rank-gray', targetRating: 800, targetLabel: '800', gateDay: 84 },
  { phase: 2, short: 'Newbie → Pupil', rank: 'Pupil', rankClass: 'rank-green', targetRating: 1200, targetLabel: '1200', gateDay: 196 },
  { phase: 3, short: 'Pupil → Specialist', rank: 'Specialist', rankClass: 'rank-cyan', targetRating: 1400, targetLabel: '1400', gateDay: 350 },
  { phase: 4, short: 'Specialist → Expert', rank: 'Expert', rankClass: 'rank-blue', targetRating: 1600, targetLabel: '1600', gateDay: 560 },
  { phase: 5, short: 'Expert → CM', rank: 'Candidate Master', rankClass: 'rank-violet', targetRating: 1900, targetLabel: '1900', gateDay: 854 },
  { phase: 6, short: 'CM → Master', rank: 'Master', rankClass: 'rank-orange', targetRating: 2100, targetLabel: '2100', gateDay: 1190 },
  { phase: 7, short: 'Master → GM', rank: 'Grandmaster', rankClass: 'rank-red', targetRating: 2400, targetLabel: '2400', gateDay: 1554 },
  { phase: 8, short: 'GM → IGM', rank: 'Intl. Grandmaster', rankClass: 'rank-igm', targetRating: 2600, targetLabel: '2600+', gateDay: 1918 }
];

function normTitle(s) {
  return String(s || '')
    .toLowerCase()
    .replace(/['’`]/g, '')
    .replace(/[^a-z0-9]+/g, ' ')
    .trim();
}

function loadCatalogLookup() {
  const cfByCompact = new Map();
  const csesByTitle = new Map();
  const atcoderByCode = new Map();
  const byId = new Map();

  if (!existsSync(CATALOG_DB_PATH)) {
    return { cfByCompact, csesByTitle, atcoderByCode, byId };
  }
  const db = new DatabaseSync(CATALOG_DB_PATH, { readOnly: true });
  const rows = db.prepare(
    "SELECT id, platform, code, title, has_offline, rating_label FROM problems WHERE platform IN ('Codeforces', 'CSES', 'AtCoder')"
  ).all();
  db.close();

  for (const r of rows) {
    const info = {
      id: r.id,
      platform: r.platform,
      code: r.code,
      title: r.title,
      hasOffline: Boolean(r.has_offline),
      ratingLabel: r.rating_label || ''
    };
    byId.set(r.id, info);
    if (r.platform === 'Codeforces') {
      const compact = r.code.replace('/', '').toUpperCase();
      if (!cfByCompact.has(compact) || info.hasOffline) {
        cfByCompact.set(compact, info);
      }
    } else if (r.platform === 'CSES') {
      csesByTitle.set(normTitle(r.title), info);
    } else if (r.platform === 'AtCoder') {
      atcoderByCode.set(r.code.toLowerCase(), info);
    }
  }
  return { cfByCompact, csesByTitle, atcoderByCode, byId };
}

function extractMatchedProblems(practiceText, lookup) {
  if (!practiceText) return [];
  const found = [];
  const seen = new Set();
  const add = (info, label) => {
    if (!info || seen.has(info.id)) return;
    seen.add(info.id);
    found.push({
      id: info.id,
      platform: info.platform,
      label: label || `${info.platform} ${info.code}`,
      title: info.title,
      hasOffline: info.hasOffline,
      ratingLabel: info.ratingLabel
    });
  };

  // 1. Codeforces: "CF 4A", "CF 1353A", "Codeforces 4A", "CF 1800C1", "4A Watermelon"
  const cfRe = /\b(?:CF|Codeforces)\s+(\d{1,4})\s*\/?\s*([A-Z]\d?)\b/gi;
  let m;
  while ((m = cfRe.exec(practiceText)) !== null) {
    const compact = `${m[1]}${m[2].toUpperCase()}`;
    const info = lookup.cfByCompact.get(compact);
    if (info) add(info, `CF ${compact}`);
  }

  // 2. AtCoder EDPC: "EDPC A", "EDPC A–D", "EDPC A, B, C", "AtCoder DP A"
  const edpcRangeRe = /\b(?:EDPC|AtCoder\s+DP)\s+([A-Z])\s*[–\-]\s*([A-Z])\b/g;
  while ((m = edpcRangeRe.exec(practiceText)) !== null) {
    const a = m[1].charCodeAt(0);
    const b = m[2].charCodeAt(0);
    if (b >= a && b - a <= 10) {
      for (let c = a; c <= b; c++) {
        const letter = String.fromCharCode(c).toLowerCase();
        const info = lookup.atcoderByCode.get(`dp_${letter}`);
        if (info) add(info, `EDPC ${letter.toUpperCase()}`);
      }
    }
  }
  const edpcSingleRe = /\b(?:EDPC|AtCoder\s+DP)\s+([A-Z])\b/g;
  while ((m = edpcSingleRe.exec(practiceText)) !== null) {
    const letter = m[1].toLowerCase();
    const info = lookup.atcoderByCode.get(`dp_${letter}`);
    if (info) add(info, `EDPC ${letter.toUpperCase()}`);
  }

  // 3. AtCoder ABC / ARC / AGC / practice2: "AtCoder ABC086 A", "ABC350 C", "ARC120 A", "ACL A"
  const acContestRe = /\b(ABC|ARC|AGC)\s*(\d{3})\s+([A-H]\d?)\b/gi;
  while ((m = acContestRe.exec(practiceText)) !== null) {
    const code = `${m[1].toLowerCase()}${m[2]}_${m[3].toLowerCase()}`;
    const info = lookup.atcoderByCode.get(code);
    if (info) add(info, `${m[1].toUpperCase()}${m[2]} ${m[3].toUpperCase()}`);
  }
  const aclRe = /\b(?:ACL|AtCoder Library Practice Contest)\s+([A-L])\b/gi;
  while ((m = aclRe.exec(practiceText)) !== null) {
    const code = `practice2_${m[1].toLowerCase()}`;
    const info = lookup.atcoderByCode.get(code);
    if (info) add(info, `ACL ${m[1].toUpperCase()}`);
  }

  // 4. CSES named problems: split by "·" or ";" or "," segments starting with "CSES"
  const segments = practiceText.split(/\s*[·;]\s*/);
  for (const seg of segments) {
    const csesMatch = seg.match(/\bCSES\s+(.+)/i);
    if (!csesMatch) continue;
    let tail = csesMatch[1]
      .replace(/\(.*?\)/g, '')
      .replace(/\s+and\s+/gi, ' , ')
      .trim();
    // Try full tail first, then comma-separated pieces
    const candidates = [tail, ...tail.split(/\s*,\s*/)];
    for (const cand of candidates) {
      const clean = normTitle(cand);
      if (clean.length < 3) continue;
      if (lookup.csesByTitle.has(clean)) {
        const info = lookup.csesByTitle.get(clean);
        add(info, `CSES: ${info.title}`);
        continue;
      }
      // Prefix/word-trim fallback (e.g., "CSES Weird Algorithm. Work out...")
      const words = clean.split(' ');
      for (let len = Math.min(words.length, 6); len >= 2; len--) {
        const prefix = words.slice(0, len).join(' ');
        if (lookup.csesByTitle.has(prefix)) {
          const info = lookup.csesByTitle.get(prefix);
          add(info, `CSES: ${info.title}`);
          break;
        }
      }
    }
  }

  return found;
}

console.log('Parsing Zero to 2600+ Competitive Programming Plan...');
const raw = readFileSync(PLAN_MD_PATH, 'utf8');
const lines = raw.split(/\r?\n/);
const lookup = loadCatalogLookup();

const phases = [];
const weeks = [];
const days = [];
const blocks = [];
const snippets = [];
const resources = [];

let curPhase = null;
let curWeek = null;
let curDay = null;
let section = 'intro';

for (let i = 0; i < lines.length; i++) {
  const line = lines[i];

  if (line.startsWith('## Part 7')) { section = 'plan'; continue; }
  if (line.startsWith('## Appendix A')) { section = 'appendixA'; continue; }
  if (line.startsWith('## Appendix B')) { section = 'appendixB'; continue; }
  if (line.startsWith('## Appendix C')) { section = 'appendixC'; continue; }
  if (line.startsWith('## Appendix D')) { section = 'appendixD'; continue; }
  if (line.startsWith('## Appendix E')) { section = 'appendixE'; continue; }

  if (section === 'plan') {
    const pm = line.match(/^## Phase (\d+)\s+—\s+(.+)$/);
    if (pm) {
      const pNum = Number(pm[1]);
      const base = PHASE_META[pNum] || { phase: pNum, short: pm[2], rank: `Phase ${pNum}`, rankClass: 'rank-blue', targetRating: 0, targetLabel: '—', gateDay: null };
      // Next non-empty line is metadata: "Days 8–84 · Weeks 2–12 · 11 weeks · Study days: about 1.5–2 h · Time box per problem: 20–30 min"
      let metaLine = '';
      let gateText = '';
      for (let k = i + 1; k < Math.min(lines.length, i + 10); k++) {
        if (lines[k].startsWith('Days ')) metaLine = lines[k].trim();
        if (lines[k].startsWith('**Gate at the end of this phase:**')) {
          gateText = lines[k].replace('**Gate at the end of this phase:**', '').trim();
        }
        if (lines[k].startsWith('### Week ')) break;
      }
      const dRange = metaLine.match(/Days\s+(\d+)[–-](\d+)/);
      const wRange = metaLine.match(/Weeks?\s+(\d+)(?:[–-](\d+))?/);
      const studyH = metaLine.match(/Study days:\s*([^·]+)/);
      const timeBox = metaLine.match(/Time box per problem:\s*(.+)$/);

      curPhase = {
        ...base,
        title: pm[2].trim(),
        startDay: dRange ? Number(dRange[1]) : 1,
        endDay: dRange ? Number(dRange[2]) : 7,
        startWeek: wRange ? Number(wRange[1]) : 1,
        endWeek: wRange ? Number(wRange[2] || wRange[1]) : 1,
        studyHours: studyH ? studyH[1].trim() : '',
        timeBox: timeBox ? timeBox[1].trim() : '—',
        gateText: gateText || (pNum === 0 ? 'Compiler installed, accounts ready, template compiling cleanly, and daily schedule fixed.' : '')
      };
      phases.push(curPhase);
      curDay = null;
      continue;
    }

    const wm = line.match(/^### Week (\d+)\s+·\s+Days\s+(\d+)[–-](\d+)\s+·\s+(.+)$/);
    if (wm) {
      const wTitle = wm[4].trim();
      let wKind = 'study';
      if (/gate week/i.test(wTitle)) wKind = 'gate';
      else if (/checkpoint week/i.test(wTitle)) wKind = 'checkpoint';
      curWeek = {
        week: Number(wm[1]),
        phase: curPhase ? curPhase.phase : 0,
        startDay: Number(wm[2]),
        endDay: Number(wm[3]),
        title: wTitle,
        kind: wKind
      };
      weeks.push(curWeek);
      curDay = null;
      continue;
    }

    // Day line examples:
    // - [ ] **Day 1 · Mon** — Set up and learn how to practice (1 of 5)
    // - [ ] **Day 6 · Sat — Contest day** (about 3 h)
    // - [ ] **Day 7 · Sun — Review day**
    // - [ ] **Day 78 · Mon — Checkpoint**
    // - [ ] **Day 82 · Fri — Rest day**
    // - [ ] **Day 84 · Sun — Phase 1 Gate check**
    const dm = line.match(/^- \[ \]\s+\*\*Day (\d+)\s+·\s+(Mon|Tue|Wed|Thu|Fri|Sat|Sun)(?:\s+—\s+([^*]+))?\*\*(?:\s+—\s+)?(.*)$/);
    if (dm) {
      const dayNum = Number(dm[1]);
      const dow = dm[2];
      const insideTitle = (dm[3] || '').trim();
      const outsideTitle = (dm[4] || '').trim();
      const fullTitle = [insideTitle, outsideTitle].filter(Boolean).join(' ').trim();

      let kind = 'study';
      if (/gate/i.test(fullTitle)) kind = 'gate';
      else if (/rest day/i.test(fullTitle)) kind = 'rest';
      else if (/checkpoint/i.test(fullTitle)) kind = 'checkpoint';
      else if (/contest/i.test(fullTitle)) kind = 'contest';
      else if (/review day/i.test(fullTitle)) kind = 'review';

      let blockName = fullTitle;
      let blockStep = '';
      const stepMatch = fullTitle.match(/^(.+?)\s*\((\d+\s+of\s+\d+)\)$/);
      if (stepMatch) {
        blockName = stepMatch[1].trim();
        blockStep = stepMatch[2].trim();
      }

      curDay = {
        day: dayNum,
        dow,
        phase: curPhase ? curPhase.phase : 0,
        week: curWeek ? curWeek.week : 1,
        kind,
        title: fullTitle,
        blockName,
        blockStep,
        learn: '',
        practice: '',
        reviews: [],
        notes: [],
        matchedProblems: []
      };
      days.push(curDay);
      continue;
    }

    if (curDay && /^\s+-\s+/.test(line)) {
      const bullet = line.replace(/^\s+-\s+/, '').trim();
      if (bullet.startsWith('Learn:')) {
        curDay.learn = bullet.slice('Learn:'.length).trim();
      } else if (bullet.startsWith('Practice:')) {
        curDay.practice = bullet.slice('Practice:'.length).trim();
        curDay.matchedProblems = extractMatchedProblems(curDay.practice, lookup);
      } else if (bullet.startsWith('Review:')) {
        const revBody = bullet.slice('Review:'.length).trim();
        const rm = revBody.match(/^([^—]+)—\s*(.+?)(?:\s*\(review\s+(\d+\/\d+)\))?$/i);
        curDay.reviews.push({
          block: rm ? rm[1].trim() : '',
          step: rm && rm[3] ? rm[3] : '',
          text: rm ? rm[2].trim() : revBody
        });
      } else {
        curDay.notes.push(bullet);
        // Also extract any named problems mentioned in notes (e.g. Gate day or Contest day)
        const noteMatched = extractMatchedProblems(bullet, lookup);
        for (const mp of noteMatched) {
          if (!curDay.matchedProblems.some((x) => x.id === mp.id)) {
            curDay.matchedProblems.push(mp);
          }
        }
      }
    }
  } else if (section === 'appendixA') {
    const bm = line.match(/^\|\s*(\d+)\s*\|\s*([^|]+)\|\s*(\d+)\s*\|\s*(\d+)[–-](\d+)\s*\((\d+)\)\s*\|\s*([^|]+)\|$/);
    if (bm) {
      const revRaw = bm[7].trim();
      const revDays = revRaw === '—' ? [] : revRaw.split(',').map((s) => Number(s.trim())).filter((n) => Number.isFinite(n) && n > 0);
      blocks.push({
        id: Number(bm[1]),
        name: bm[2].trim(),
        phase: Number(bm[3]),
        startDay: Number(bm[4]),
        endDay: Number(bm[5]),
        studyDays: Number(bm[6]),
        reviewDays: revDays
      });
    }
  } else if (section === 'appendixC') {
    const sm = line.match(/^\*\*([^:]+):\*\*\s*(.+)$/);
    if (sm) {
      const phaseLabel = sm[1].trim();
      const items = sm[2].split('·').map((s) => s.trim()).filter(Boolean);
      items.forEach((rawItem, idx) => {
        const starred = rawItem.includes('★');
        const name = rawItem.replace(/★/g, '').trim();
        snippets.push({
          key: `${phaseLabel.toLowerCase().replace(/[^a-z0-9]+/g, '_')}_${idx + 1}`,
          phaseLabel,
          name,
          starred
        });
      });
    }
  } else if (section === 'appendixD') {
    const rm = line.match(/^-\s+(.+)$/);
    if (rm) {
      resources.push(rm[1].trim());
    }
  }
}

const totalReviews = days.reduce((acc, d) => acc + d.reviews.length, 0);
const daysWithMatched = days.filter((d) => d.matchedProblems.length > 0).length;
const totalMatchedRefs = days.reduce((acc, d) => acc + d.matchedProblems.length, 0);
const offlineMatchedRefs = days.reduce((acc, d) => acc + d.matchedProblems.filter((p) => p.hasOffline).length, 0);

const payload = {
  schema: 'summit.ladder.2600.1',
  title: 'Zero to 2600+: The Day-by-Day Competitive Programming Plan',
  generatedAt: new Date().toISOString(),
  stats: {
    totalDays: days.length,
    totalWeeks: weeks.length,
    totalPhases: phases.length,
    totalBlocks: blocks.length,
    totalReviews,
    totalSnippets: snippets.length,
    starredSnippets: snippets.filter((s) => s.starred).length,
    daysWithMatchedProblems: daysWithMatched,
    totalMatchedRefs,
    offlineMatchedRefs
  },
  revisionCadence: [
    { step: 1, timing: '3 days later', action: 'Quick recall: write the key idea and code skeleton from memory (10 minutes).' },
    { step: 2, timing: '10 days later', action: 'Re-solve one problem from the block without notes.' },
    { step: 3, timing: '1 month later', action: 'Re-write the template from memory, then solve one new problem on the topic.' },
    { step: 4, timing: '3 months later', action: 'Solve one new problem on the topic at your current rating.' },
    { step: 5, timing: '6 months later', action: 'Solve one new problem on the topic, about 100 above your rating.' },
    { step: 6, timing: '1 year later', action: 'Solve one hard new problem on the topic and update your notes page.' }
  ],
  stuckLadder: [
    'Re-read the statement slowly. Check the limits.',
    'Work 3 or 4 small examples by hand.',
    'Write down a brute-force solution, even a slow one.',
    'Ask: which topic could this be? What does the limit on n allow?',
    'After the time box: read ONLY the first hint (or the tags).',
    'Try again for 15–20 more minutes.',
    'Then read the editorial. Close it, and write the solution from memory.',
    'Add a line to your Lessons log.'
  ],
  solvingRules: [
    'Think before you look — spend the full phase time box before reading any hint.',
    'Practice 100–300 above your current rating; shift targets with your real level.',
    'Mix topic practice with random "tags hidden" problems to train recognition.',
    'Prove your idea (even one sentence) or stress-test against brute force before coding.',
    'Never copy-paste templates you cannot explain or write from memory.',
    'Upsolve at least the first missed problem after every contest.',
    'Judge yourself over 5 contests and skill growth, never a single rating swing.'
  ],
  phases,
  weeks,
  blocks,
  snippets,
  resources,
  days
};

mkdirSync(path.dirname(OUT_JSON_PATH), { recursive: true });
// The plan file writes "practise". The app uses one spelling: practice.
writeFileSync(OUT_JSON_PATH, JSON.stringify(payload).replace(/([Pp])ractis(?=e[sd]?\b|ing\b)/g, '$1ractic'), 'utf8');

console.log(`DONE -> ${OUT_JSON_PATH} (${(Buffer.byteLength(JSON.stringify(payload)) / 1024).toFixed(1)} KB)`);
console.log(`  Phases: ${phases.length} | Weeks: ${weeks.length} | Days: ${days.length}`);
console.log(`  Topic blocks: ${blocks.length} | Scheduled reviews: ${totalReviews} | Snippets: ${snippets.length} (${payload.stats.starredSnippets} ★)`);
console.log(`  Problem auto-links: ${totalMatchedRefs} references across ${daysWithMatched} days (${offlineMatchedRefs} available OFFLINE in Summit 2.0!)`);

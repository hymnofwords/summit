/**
 * Turns the text of a Ladder day into things to open: lessons, real problems, reviews and rooms.
 *
 * The plan says "2 problems tagged “graphs”, rated 1400–1600". Here that becomes two library problems.
 * They are fixed per day, and days that ask for the same kind of problem take turns through the pool,
 * so nothing repeats until the pool is used up. Blind-pool problems are never shown.
 */
import { blockTopic, lessonLinks } from './day-lessons.js';

const PROBLEM_SET = /(\d+) (?:new )?(?:problems?|random)(?:: Codeforces)?(?: with estimated)?(?: tagged “([^”]+)”,)? (?:rated|difficulty) (?:(\d+)(?:–(\d+))?|at your level)/;
const CONTEST_NAMES = [[/Div\. \d/, 'Codeforces'], [/\bABC\b|Beginner Contest/, 'AtCoder', 'abc'], [/\bARC\b/, 'AtCoder', 'arc'], [/\bAGC\b/, 'AtCoder', 'agc']];
const ROOM_OF_KIND = { contest: 'contests', gate: 'contests', review: 'progress', checkpoint: 'progress' };

/** The archive search that finds the first contest type a text names. */
function contestSearch(text) {
  const found = CONTEST_NAMES
    .map(([pattern, platform, q]) => ({ at: text.search(pattern), platform, q: q || text.match(pattern)?.[0] }))
    .filter((x) => x.at >= 0)
    .sort((a, b) => a.at - b.at)[0];
  return found ? { platform: found.platform, q: found.q } : null;
}

/** Where a practice line leads when it names no problem. */
function roomFor(text) {
  if (/^CF EDU/.test(text)) return { url: 'https://codeforces.com/edu/courses' };
  if (/^Virtual contest|^Speed round|past ARC|past AGC/.test(text)) return { view: 'contests', contest: contestSearch(text) };
  if (/^Typing drill/.test(text)) return { view: 'snippets' };
  if (/Lessons log|^Re-solve|^Redo|^Go back/.test(text)) return { view: 'progress' };
  return { view: 'practice' };
}

/** Finds a whole name, so "Coin Combinations I" is not found in "Coin Combinations II". */
function names(text, name) {
  const at = text.indexOf(name);
  return at >= 0 && !/\w/.test(text[at + name.length] || '');
}

function shuffleValue(text) {
  let h = 2166136261;
  for (let i = 0; i < text.length; i++) h = Math.imul(h ^ text.charCodeAt(i), 16777619);
  return h >>> 0;
}

export function createDayPlanner(ladder, catalog, learn) {
  const db = catalog.catalogDb;
  const pools = new Map();
  const cses = db?.prepare("SELECT id FROM problems WHERE platform = 'CSES' AND contest_id = '' AND title = ? COLLATE NOCASE");
  const problemRow = db?.prepare('SELECT id, platform, code, title, rating_label, has_offline FROM problems WHERE id = ?');

  const poolOf = ({ platform, tag, min, max }) => {
    const key = [platform, tag, min, max].join('|');
    if (!pools.has(key)) {
      const rows = db ? db.prepare(`
        SELECT id FROM problems
        WHERE platform = ? AND has_offline = 1 AND is_blind_pool = 0 AND rating_num BETWEEN ? AND ?
          -- Statements added later would shift the problems of every day.
          AND id NOT IN (SELECT problem_id FROM extra_statements WHERE source LIKE 'Read from %' OR format = 'Same problem')
          AND (? = '' OR ' | ' || tags || ' | ' LIKE '% | ' || ? || ' | %')
      `).all(platform, min, max, tag, tag) : [];
      pools.set(key, rows.map((r) => r.id).sort((a, b) => shuffleValue(key + a) - shuffleValue(key + b) || (a < b ? -1 : 1)));
    }
    return pools.get(key);
  };

  // Read every day once, in order, so each problem set knows how many problems earlier days took from its pool.
  const taken = new Map();
  const partsByDay = new Map();
  for (const day of ladder.daysByNum.values()) {
    partsByDay.set(day.day, day.practice.split(' · ').filter(Boolean).map((text) => {
      const named = day.matchedProblems.filter((p) => names(text, p.title) || names(text, p.label.replace(':', ''))).map((p) => p.id);
      if (!named.length && text.startsWith('CSES ')) {
        const id = cses?.get(text.slice(5).replace(/ \(.*\)$/, ''))?.id;
        if (id) named.push(id);
      }
      const m = named.length ? null : text.match(PROBLEM_SET);
      if (!m) return { text, named };
      const set = { platform: /AtCoder/.test(text) ? 'AtCoder' : 'Codeforces', tag: m[2] || '', count: Number(m[1]), min: Number(m[3]) || null, max: Number(m[4] || m[3]) || null };
      const key = [set.platform, set.tag, set.min, set.max].join('|');
      const offset = taken.get(key) || 0;
      taken.set(key, offset + set.count);
      return { text, named, set, offset };
    }));
  }

  const pick = ({ set, offset }, used, band) => {
    const pool = poolOf(set.min ? set : { ...set, min: band, max: band + 200 });
    const ids = [];
    for (let i = 0; i < pool.length && ids.length < set.count; i++) {
      const id = pool[(offset + i) % pool.length];
      if (!used.has(id)) ids.push(id);
    }
    return ids;
  };

  /** solved: Set of accepted problem ids. band: the learner's rating band. */
  return function planDay(day, { solved = new Set(), band = 800, includeDrafts = false } = {}) {
    const used = new Set(day.matchedProblems.map((p) => p.id));
    const practiceParts = partsByDay.get(day.day).map((part) => {
      const ids = part.set ? pick(part, used, band) : part.named;
      ids.forEach((id) => used.add(id));
      const problems = ids.map((id) => problemRow?.get(id)).filter(Boolean).map((p) => ({
        id: p.id, label: `${p.platform === 'Codeforces' ? 'CF' : p.platform} ${p.platform === 'CSES' ? '' : `${p.code} `}${p.title}`,
        rating: p.rating_label, hasOffline: Boolean(p.has_offline), solved: solved.has(p.id)
      }));
      return { text: part.text, problems, go: problems.length ? null : roomFor(part.text) };
    });
    const lessons = learn.maybeReload() ? lessonLinks(ladder, learn, day.day, day.day, { includeDrafts })[day.day] || [] : [];
    const view = ROOM_OF_KIND[day.kind];
    return {
      ...day,
      lessons,
      topicArticle: lessons[0]?.articleId || blockTopic(day.blockName),
      practiceParts,
      reviews: day.reviews.map((r) => ({ ...r, articleId: blockTopic(r.block) })),
      go: view ? { view, contest: view === 'contests' ? contestSearch(day.notes.join(' ')) : null } : null
    };
  };
}

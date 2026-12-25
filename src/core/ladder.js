import { readFileSync, existsSync } from 'node:fs';
import path from 'node:path';
import { fileURLToPath } from 'node:url';

const __dirname = path.dirname(fileURLToPath(import.meta.url));
export const DEFAULT_LADDER_PATH = path.resolve(__dirname, '../../data/ladder-2600.json');

// Placement for each phase: its name for a learner, where they stand now, and the stage and rating band to practice at.
const LEVELS = [
  ['Absolute beginner', 'Never programmed before', 'A', 800, 'beginner'],
  ['C++ from zero', 'Can run a program, new to C++', 'A', 800, 'beginner'],
  ['Newbie to Pupil', 'Rated up to 1200', 'B', 900, 'beginner'],
  ['Pupil to Specialist', 'Rated 1200 to 1400', 'C', 1200, 'intermediate'],
  ['Specialist to Expert', 'Rated 1400 to 1600', 'C', 1400, 'intermediate'],
  ['Expert to Candidate Master', 'Rated 1600 to 1900', 'D', 1600, 'experienced'],
  ['Candidate Master to Master', 'Rated 1900 to 2100', 'E', 1900, 'experienced'],
  ['Master to Grandmaster', 'Rated 2100 to 2400', 'F', 2100, 'experienced'],
  ['Grandmaster to 2600+', 'Rated 2400 and above', 'G', 2400, 'experienced']
];

export function loadLadder(ladderPath = DEFAULT_LADDER_PATH) {
  if (!existsSync(ladderPath)) {
    return null;
  }
  const raw = JSON.parse(readFileSync(ladderPath, 'utf8'));
  const daysByNum = new Map(raw.days.map((d) => [d.day, d]));
  const phasesByNum = new Map(raw.phases.map((p) => [p.phase, p]));
  const weeksByNum = new Map(raw.weeks.map((w) => [w.week, w]));

  const daysByWeek = new Map();
  const daysByPhase = new Map();
  for (const d of raw.days) {
    if (!daysByWeek.has(d.week)) daysByWeek.set(d.week, []);
    daysByWeek.get(d.week).push(d);
    if (!daysByPhase.has(d.phase)) daysByPhase.set(d.phase, []);
    daysByPhase.get(d.phase).push(d);
  }

  const getProgressMaps = (storage) => {
    const dayRows = storage.db.prepare('SELECT day, status, completed_at, note FROM ladder_day_progress').all();
    const dayMap = new Map(dayRows.map((r) => [Number(r.day), r]));
    const snipRows = storage.db.prepare('SELECT snippet_key, completed, updated_at FROM ladder_snippets').all();
    const snipMap = new Map(snipRows.map((r) => [r.snippet_key, Boolean(r.completed)]));
    const gateRows = storage.db.prepare('SELECT phase, status, rating_at_gate, note, updated_at FROM ladder_gates').all();
    const gateMap = new Map(gateRows.map((r) => [Number(r.phase), r]));
    return { dayMap, snipMap, gateMap };
  };

  const hydrateDay = (d, dayMap) => {
    const prog = dayMap.get(d.day);
    return {
      ...d,
      completed: prog?.status === 'done',
      completedAt: prog?.completed_at || null,
      userNote: prog?.note || ''
    };
  };

  const computeCurrentDay = (dayMap, firstDay) => {
    for (let day = firstDay; day <= raw.days.length; day++) {
      if (dayMap.get(day)?.status !== 'done') return day;
    }
    return raw.days.length;
  };

  const levels = LEVELS.map(([name, about, stage, band, experience], phase) => ({
    phase, name, about, stage, band, experience,
    startDay: phasesByNum.get(phase).startDay, endDay: phasesByNum.get(phase).endDay
  }));

  const computeCalendarDay = (anchor, startDate, todayDate) => {
    if (anchor) return Math.min(raw.days.length, anchor.day - 1 + computeCalendarDay(null, anchor.date, todayDate));
    if (!startDate || !todayDate) return 1;
    const [y1, m1, d1] = String(startDate).split('-').map(Number);
    const [y2, m2, d2] = String(todayDate).split('-').map(Number);
    if (!y1 || !m1 || !d1 || !y2 || !m2 || !d2) return 1;
    const diff = Math.floor((Date.UTC(y2, m2 - 1, d2) - Date.UTC(y1, m1 - 1, d1)) / 86400000);
    return Math.max(1, Math.min(raw.days.length, diff + 1));
  };

  return {
    data: raw,
    daysByNum,
    phasesByNum,
    weeksByNum,
    levels,

    /** Moves the account to a level. It continues at the first open day there; choosing the same level again changes nothing. */
    setLevel(storage, phase, { startDate, todayDate, nowIso }) {
      const level = levels[phase];
      const anchor = storage.getDayAnchor();
      const today = daysByNum.get(computeCalendarDay(anchor, startDate, todayDate));
      if (today.phase === level.phase) return level;
      const { dayMap } = getProgressMaps(storage);
      const open = daysByPhase.get(level.phase).find((d) => dayMap.get(d.day)?.status !== 'done');
      storage.setDayAnchor({ day: open?.day ?? level.startDay, date: todayDate }, nowIso);
      return level;
    },

    getDayTracker(storage, { startDate, todayDate } = {}) {
      const { dayMap } = getProgressMaps(storage);
      let completedDaysCount = 0;
      for (const r of dayMap.values()) {
        if (r.status === 'done') completedDaysCount++;
      }
      const anchor = storage.getDayAnchor();
      const firstDay = anchor?.day ?? 1;
      const calendarDay = computeCalendarDay(anchor, startDate, todayDate);
      const nextUncompletedDay = computeCurrentDay(dayMap, firstDay);
      const todayDayObj = hydrateDay(daysByNum.get(calendarDay), dayMap);
      const tomorrowDayObj = calendarDay < raw.days.length
        ? hydrateDay(daysByNum.get(calendarDay + 1), dayMap)
        : null;
      const phaseObj = phasesByNum.get(todayDayObj.phase) || raw.phases[0];
      const missedDays = [];
      for (let d = firstDay; d < calendarDay; d++) {
        if (dayMap.get(d)?.status !== 'done') {
          const dayRec = daysByNum.get(d);
          if (dayRec) {
            missedDays.push({
              day: dayRec.day,
              dow: dayRec.dow,
              kind: dayRec.kind,
              phase: dayRec.phase,
              week: dayRec.week,
              title: dayRec.blockName || dayRec.title
            });
          }
        }
      }
      return {
        startDate: startDate || todayDate || null,
        todayDate: todayDate || null,
        calendarDay,
        nextUncompletedDay,
        totalDays: raw.days.length,
        weekNumber: todayDayObj.week,
        phaseNumber: todayDayObj.phase,
        phaseTitle: phaseObj?.title || '',
        phaseShort: phaseObj?.short || '',
        phaseRank: phaseObj?.rank || '',
        completedDaysCount,
        isTodayCompleted: Boolean(todayDayObj.completed),
        missedDaysCount: missedDays.length,
        missedDays: missedDays.slice(-14),
        todayDay: todayDayObj,
        tomorrowDay: tomorrowDayObj
      };
    },

    getOverview(storage, { startDate = null, todayDate = null } = {}) {
      const { dayMap, snipMap, gateMap } = getProgressMaps(storage);
      let completedCount = 0;
      for (const r of dayMap.values()) {
        if (r.status === 'done') completedCount++;
      }

      const anchor = storage.getDayAnchor();
      const calendarDay = computeCalendarDay(anchor, startDate, todayDate);
      const currentDayNum = computeCurrentDay(dayMap, anchor?.day ?? 1);
      const currentDayObj = hydrateDay(daysByNum.get(currentDayNum), dayMap);
      const calendarDayObj = hydrateDay(daysByNum.get(calendarDay), dayMap);
      const currentPhaseNum = currentDayObj.phase;
      const currentWeekNum = currentDayObj.week;

      const phases = raw.phases.map((p) => {
        const pDays = daysByPhase.get(p.phase) || [];
        const pDone = pDays.filter((d) => dayMap.get(d.day)?.status === 'done').length;
        const gateRow = gateMap.get(p.phase);
        return {
          ...p,
          totalDays: pDays.length,
          completedDays: pDone,
          percent: pDays.length ? Math.round((pDone / pDays.length) * 1000) / 10 : 0,
          isCurrent: p.phase === currentPhaseNum,
          gatePassed: gateRow?.status === 'passed',
          gateRating: gateRow?.rating_at_gate ?? null,
          gateNote: gateRow?.note || ''
        };
      });

      const weeks = raw.weeks.map((w) => {
        const wDays = daysByWeek.get(w.week) || [];
        const wDone = wDays.filter((d) => dayMap.get(d.day)?.status === 'done').length;
        return {
          ...w,
          totalDays: wDays.length,
          completedDays: wDone,
          isCurrent: w.week === currentWeekNum
        };
      });

      const snippets = raw.snippets.map((s) => ({
        ...s,
        completed: Boolean(snipMap.get(s.key))
      }));

      const nextGatePhase = phases.find((p) => p.gateDay && p.gateDay >= currentDayNum && !p.gatePassed) || phases[phases.length - 1];

      return {
        title: raw.title,
        stats: {
          ...raw.stats,
          completedDays: completedCount,
          percentComplete: raw.days.length ? Math.round((completedCount / raw.days.length) * 1000) / 10 : 0,
          completedSnippets: snippets.filter((s) => s.completed).length,
          passedGates: phases.filter((p) => p.gatePassed).length
        },
        currentDay: currentDayNum,
        currentPhase: currentPhaseNum,
        currentWeek: currentWeekNum,
        currentDayObj,
        calendarDay,
        calendarDayObj,
        startDate: startDate || todayDate || null,
        todayDate: todayDate || null,
        nextGate: nextGatePhase ? {
          phase: nextGatePhase.phase,
          rank: nextGatePhase.rank,
          targetLabel: nextGatePhase.targetLabel,
          gateDay: nextGatePhase.gateDay,
          daysAway: Math.max(0, (nextGatePhase.gateDay || 0) - currentDayNum),
          gateText: nextGatePhase.gateText
        } : null,
        phases,
        weeks,
        blocks: raw.blocks,
        snippets,
        revisionCadence: raw.revisionCadence,
        stuckLadder: raw.stuckLadder,
        solvingRules: raw.solvingRules,
        resources: raw.resources
      };
    },

    queryDays(storage, { phase = null, week = null, day = null, kind = '', q = '', limit = 80 } = {}) {
      const { dayMap } = getProgressMaps(storage);

      if (day !== null && day !== '' && Number.isFinite(Number(day))) {
        const d = daysByNum.get(Number(day));
        return {
          total: d ? 1 : 0,
          days: d ? [hydrateDay(d, dayMap)] : []
        };
      }

      const cleanQ = String(q || '').trim().toLowerCase();
      let list;
      if (week !== null && week !== '' && Number.isFinite(Number(week))) {
        list = daysByWeek.get(Number(week)) || [];
      } else if (phase !== null && phase !== '' && Number.isFinite(Number(phase))) {
        list = daysByPhase.get(Number(phase)) || [];
      } else {
        list = raw.days;
      }

      if (kind) {
        list = list.filter((d) => d.kind === kind);
      }

      if (cleanQ) {
        // Direct "day 414" or "414" shortcut
        const numMatch = cleanQ.match(/^(?:day\s*)?(\d{1,4})$/);
        if (numMatch && daysByNum.has(Number(numMatch[1]))) {
          const exact = daysByNum.get(Number(numMatch[1]));
          return { total: 1, days: [hydrateDay(exact, dayMap)] };
        }
        list = list.filter((d) => {
          const hay = [
            `day ${d.day}`,
            d.title,
            d.blockName,
            d.learn,
            d.practice,
            ...d.reviews.map((r) => `${r.block} ${r.text}`),
            ...d.notes,
            ...d.matchedProblems.map((p) => `${p.id} ${p.label} ${p.title}`)
          ].join(' ').toLowerCase();
          return hay.includes(cleanQ);
        });
      }

      const maxItems = Math.max(1, Math.min(200, Number(limit || 80)));
      return {
        total: list.length,
        days: list.slice(0, maxItems).map((d) => hydrateDay(d, dayMap))
      };
    },

    setDayProgress(storage, dayNum, { completed = true, note = undefined }, nowIso) {
      const num = Number(dayNum);
      if (!daysByNum.has(num)) throw new Error(`Invalid ladder day "${dayNum}". Must be between 1 and ${raw.days.length}.`);
      const existing = storage.db.prepare('SELECT day, status, completed_at, note FROM ladder_day_progress WHERE day = ?').get(num);
      const finalNote = note !== undefined ? String(note) : (existing?.note || '');
      const status = completed ? 'done' : 'pending';
      storage.db.prepare(
        `INSERT INTO ladder_day_progress (day, status, completed_at, note)
         VALUES (?, ?, ?, ?)
         ON CONFLICT(day) DO UPDATE SET status = excluded.status, completed_at = excluded.completed_at, note = excluded.note`
      ).run(num, status, completed ? nowIso : '', finalNote);

      const { dayMap } = getProgressMaps(storage);
      const currentDay = computeCurrentDay(dayMap, storage.getDayAnchor()?.day ?? 1);
      return {
        day: hydrateDay(daysByNum.get(num), dayMap),
        currentDay
      };
    },

    toggleSnippet(storage, snippetKey, completed, nowIso) {
      const exists = raw.snippets.some((s) => s.key === snippetKey);
      if (!exists) throw new Error(`Unknown snippet key "${snippetKey}".`);
      storage.db.prepare(
        `INSERT INTO ladder_snippets (snippet_key, completed, updated_at)
         VALUES (?, ?, ?)
         ON CONFLICT(snippet_key) DO UPDATE SET completed = excluded.completed, updated_at = excluded.updated_at`
      ).run(snippetKey, completed ? 1 : 0, nowIso);
      return { snippetKey, completed: Boolean(completed) };
    },

    saveGate(storage, phaseNum, { passed = true, ratingAtGate = null, note = '' }, nowIso) {
      const p = Number(phaseNum);
      if (!phasesByNum.has(p)) throw new Error(`Unknown phase "${phaseNum}".`);
      storage.db.prepare(
        `INSERT INTO ladder_gates (phase, status, rating_at_gate, note, updated_at)
         VALUES (?, ?, ?, ?, ?)
         ON CONFLICT(phase) DO UPDATE SET status = excluded.status, rating_at_gate = excluded.rating_at_gate, note = excluded.note, updated_at = excluded.updated_at`
      ).run(p, passed ? 'passed' : 'pending', ratingAtGate !== null && ratingAtGate !== '' ? Number(ratingAtGate) : null, String(note || ''), nowIso);
      return { phase: p, passed: Boolean(passed), ratingAtGate, note };
    }
  };
}

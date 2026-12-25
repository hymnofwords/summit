import crypto from 'node:crypto';
import { ratingToStage, stageToDefaultBand, sanitizeProblemForView } from './catalog.js';
import { safeJsonParse } from './storage.js';
import { AUTHORED_MODULES } from './lessons.js';

export const ASSISTED_REVIEW_DAYS = [1, 3, 7, 14, 30];
export const SOLO_REVIEW_DAYS = [7, 30];
const RETENTION_DELAY_MS = 7 * 86400000;

export const ASSISTANCE_RANK = {
  none: 0,
  hint_1: 1,
  hint_2: 2,
  hint_3: 3,
  editorial: 4,
  code: 5
};

export const SESSION_BUDGETS = {
  short: { total: 30, recall: 5, study: 0, independent: 20, debrief: 5, schedule: 0 },
  standard: { total: 90, recall: 10, study: 15, independent: 45, debrief: 15, schedule: 5 },
  deep: { total: 150, recall: 15, study: 30, independent: 75, debrief: 20, schedule: 10 }
};

export const STAGE_UPPER_BAND = {
  A: 800, B: 1100, C: 1400, D: 1700, E: 1900, F: 2200, G: 2500
};

/**
 * Curated genuine single-contest archived replay fixtures present in the 604-problem catalog (R01-12).
 * Never mixes tasks from unrelated contests!
 */
export const ARCHIVED_CONTEST_FIXTURES = [
  {
    key: 'cf_round_4_mini',
    title: 'Codeforces Beta Round #4 (Mini Replay: A, C)',
    platform: 'Codeforces',
    durationMin: 60,
    scoringRule: 'icpc_20m_penalty',
    problemIds: ['Codeforces:4/A', 'Codeforces:4/C'],
    note: 'Same official contest (CF Contest 4), original task order A then C.'
  },
  {
    key: 'atcoder_dp_opening',
    title: 'AtCoder Educational DP Contest (Opening Set: A–D)',
    platform: 'AtCoder',
    durationMin: 100,
    scoringRule: 'atcoder_5m_penalty',
    problemIds: ['AtCoder:dp_a', 'AtCoder:dp_b', 'AtCoder:dp_c', 'AtCoder:dp_d'],
    note: 'Official Educational DP tasks A–D in contest order with AtCoder 5-minute wrong-submission penalty.'
  },
  {
    key: 'atcoder_practice2_core',
    title: 'AtCoder Library Practice Contest (Core Set: A–C)',
    platform: 'AtCoder',
    durationMin: 90,
    scoringRule: 'atcoder_5m_penalty',
    problemIds: ['AtCoder:practice2_a', 'AtCoder:practice2_b', 'AtCoder:practice2_c'],
    note: 'Official Library Practice tasks A–C in contest order with AtCoder 5-minute wrong-submission penalty.'
  }
];

export const BEGINNER_FOURTEEN_SESSIONS = [
  { session: 1, moduleId: 'A01', title: 'Setup & C++20 sum program', taskIds: [], prompt: 'Complete setup and placement. Compile a sum in C++20. Test empty, negative and large totals.', evidence: 'Reproducible compile command, working input and three expected outputs.' },
  { session: 2, moduleId: 'A02', title: 'Loop trace & Weird Algorithm', taskIds: ['CSES:1068'], prompt: 'Trace a loop, then attempt Weird Algorithm. Test n = 1 separately.', evidence: 'A state trace, one accepted program or a precise blocker.' },
  { session: 3, moduleId: 'A03', title: 'Missing Number & overflow check', taskIds: ['CSES:1083'], prompt: 'Compare two methods for Missing Number. Check the largest intermediate value.', evidence: 'One proof, time and space costs and an overflow test.' },
  { session: 4, moduleId: 'A03', title: 'Repetitions & last-run edge case', taskIds: ['CSES:1069'], prompt: 'Solve Repetitions. Debug a version that misses the last run.', evidence: 'Minimal counterexample and corrected invariant.' },
  { session: 5, moduleId: 'A03', title: 'Increasing Array greedy lower bound', taskIds: ['CSES:1094'], prompt: 'Work through Increasing Array. Explain why every increment is necessary.', evidence: 'Greedy lower bound and one unseen adjacent exercise.' },
  { session: 6, moduleId: 'A04', title: 'Unseen ABC A-B timed pair (40m cap)', taskIds: [], prompt: 'Attempt an unseen ABC A-B pair under a 40-minute cap. Hide all hints.', evidence: 'Time to idea and time to acceptance for each.' },
  { session: 7, moduleId: 'A04', title: 'Weekly recall & error repair', taskIds: [], prompt: 'Rebuild the hardest solution from memory. Review mistakes and plan repairs.', evidence: 'Short weekly report with one specific behavior to change.' },
  { session: 8, moduleId: 'A05', title: 'Parity & invariants (Coin Piles)', taskIds: ['CSES:1754'], prompt: 'Study parity and invariants with Coin Piles or an easier substitute.', evidence: 'Necessary conditions plus a proof of sufficiency.' },
  { session: 9, moduleId: 'A06', title: 'Frequencies & Palindrome Reorder', taskIds: ['CSES:1755'], prompt: 'Count frequencies and construct a Palindrome Reorder solution.', evidence: 'Valid-output checker for multiple possible answers.' },
  { session: 10, moduleId: 'A08', title: 'Permutations & Creating Strings', taskIds: ['CSES:1622'], prompt: 'Enumerate small strings and permutations, then attempt Creating Strings.', evidence: 'Proof that duplicates are controlled.' },
  { session: 11, moduleId: 'A09', title: 'Brute-force oracle & stress test', taskIds: [], prompt: 'Build a tiny brute-force solver and compare an optimized solution to it.', evidence: 'Saved seed and reduced failing case, or tested range.' },
  { session: 12, moduleId: 'B01', title: 'Two unseen CF tasks at calibrated band', taskIds: [], prompt: 'Attempt two unseen CF tasks at the calibrated band without tags.', evidence: 'One written hypothesis before each implementation.' },
  { session: 13, moduleId: 'B03', title: 'Short blind mock (3 unseen tasks)', taskIds: [], prompt: 'Run a short blind mock with three unseen tasks. Record why each switch was made.', evidence: 'Timeline and first missed solvable task.' },
  { session: 14, moduleId: 'B08', title: 'Upsolve miss, redo assisted & reassess', taskIds: [], prompt: 'Upsolve the first miss, redo an earlier assisted task and reassess placement.', evidence: 'Before-and-after comparison and next seven sessions.' }
];

export const WEEKLY_CADENCE_TEMPLATE = [
  { dayOffset: 0, track: 'Technique Study', focus: 'Authored lesson or earliest missing prerequisite + guided implementation.' },
  { dayOffset: 1, track: 'CSES Coverage', focus: 'Tackle an unsolved task from a neglected CSES section.' },
  { dayOffset: 2, track: 'Technique Study', focus: 'Independent transfer problems without hints.' },
  { dayOffset: 3, track: 'AtCoder Pacing', focus: 'ABC/ARC/DP/Library Practice precision drill.' },
  { dayOffset: 4, track: 'Mixed Codeforces', focus: 'Blind mixed CF tasks at calibrated band (2 fluency / 6 band / 2 stretch).' },
  { dayOffset: 5, track: 'Timed Contest Round', focus: 'Archived replay or custom blind drill with postmortem.' },
  { dayOffset: 6, track: 'Recovery & Review', focus: 'Spaced reconstructions, upsolve first reachable miss, and weekly audit.' }
];

/**
 * R01-07: Format a Date into YYYY-MM-DD in the learner's configured local timezone!
 */
export function toLocalDateKey(dateObj, timeZone = 'UTC') {
  try {
    return new Intl.DateTimeFormat('en-CA', {
      timeZone: timeZone || 'UTC',
      year: 'numeric',
      month: '2-digit',
      day: '2-digit'
    }).format(dateObj);
  } catch {
    return dateObj.toISOString().slice(0, 10);
  }
}

export function addCalendarDays(dateKey, days) {
  const [y, m, d] = dateKey.split('-').map(Number);
  const utc = new Date(Date.UTC(y, m - 1, d + days));
  return utc.toISOString().slice(0, 10);
}

export function diffCalendarDays(dateKeyA, dateKeyB) {
  const [y1, m1, d1] = dateKeyA.split('-').map(Number);
  const [y2, m2, d2] = dateKeyB.split('-').map(Number);
  const msA = Date.UTC(y1, m1 - 1, d1);
  const msB = Date.UTC(y2, m2 - 1, d2);
  return Math.floor((msB - msA) / 86400000);
}

export function median(numbers) {
  if (!numbers || numbers.length === 0) return null;
  const sorted = [...numbers].sort((a, b) => a - b);
  const mid = Math.floor(sorted.length / 2);
  return sorted.length % 2 === 1 ? sorted[mid] : (sorted[mid - 1] + sorted[mid]) / 2;
}

export function humanizeModuleStatus(status) {
  const map = {
    not_started: 'Not started',
    learning: 'In progress',
    applied: 'Applied',
    retained: 'Retained',
    due_for_repair: 'Needs repair'
  };
  return map[status] || status;
}

export class SummitEngine {
  constructor(storage, catalog, { nowFn = () => new Date(), learnTasks = () => [] } = {}) {
    this.storage = storage;
    this.catalog = catalog;
    this.nowFn = nowFn;
    this.learnTasks = learnTasks;
  }

  nowIso() {
    return this.nowFn().toISOString();
  }

  todayKey() {
    const tz = this.storage.getProfile().timezone || 'UTC';
    return toLocalDateKey(this.nowFn(), tz);
  }

  // ==================== RUNNING CONTEST GUARD (R01-05) ====================

  getRunningContest() {
    const row = this.storage.db.prepare(`SELECT * FROM contests WHERE status = 'running' LIMIT 1`).get();
    if (!row) return null;
    return this.checkContestClock(row);
  }

  isContestActive() {
    const c = this.getRunningContest();
    return Boolean(c && c.status === 'running');
  }

  // ==================== EXPOSURE, ASSISTANCE & RESERVATIONS (R01-03, R01-04, R01-08) ====================

  getExposedProblemIds({ excludeReservationOwner = null } = {}) {
    const exposed = new Set();
    for (const p of this.catalog.problems) {
      if (p.exposedByCurriculum) exposed.add(p.id);
    }
    for (const row of this.storage.db.prepare('SELECT problem_id FROM problem_exposure').all()) {
      exposed.add(row.problem_id);
    }
    for (const row of this.storage.db.prepare('SELECT DISTINCT problem_id FROM attempts').all()) {
      exposed.add(row.problem_id);
    }
    for (const row of this.storage.db.prepare('SELECT DISTINCT problem_id FROM judge_imports').all()) {
      exposed.add(row.problem_id);
    }
    for (const row of this.storage.db.prepare(`SELECT problem_id, owner_id FROM reservations WHERE status = 'active'`).all()) {
      if (!excludeReservationOwner || row.owner_id !== excludeReservationOwner) {
        exposed.add(row.problem_id);
      }
    }
    return exposed;
  }

  getExposedGroupKeys(exposedIds) {
    const groups = new Set();
    for (const id of exposedIds) {
      groups.add(this.catalog.resolveGroupKey(id));
    }
    return groups;
  }

  getKnownAssistanceForProblem(problemId) {
    const groupKey = this.catalog.resolveGroupKey(problemId);
    const siblings = this.catalog.getGroupMemberIds(groupKey);
    const ph = siblings.map(() => '?').join(', ');
    const expRows = this.storage.db.prepare(`SELECT highest_assistance FROM problem_exposure WHERE problem_id IN (${ph})`).all(...siblings);
    let highest = 'none';
    for (const r of expRows) {
      if ((ASSISTANCE_RANK[r.highest_assistance] || 0) > (ASSISTANCE_RANK[highest] || 0)) highest = r.highest_assistance;
    }
    const prior = this.storage.db.prepare(`SELECT assistance_level FROM attempts WHERE problem_id IN (${ph})`).all(...siblings);
    for (const a of prior) {
      if ((ASSISTANCE_RANK[a.assistance_level] || 0) > (ASSISTANCE_RANK[highest] || 0)) {
        highest = a.assistance_level;
      }
    }
    return highest;
  }

  /**
   * Spoiler-gated editorial disclosure: marks problem + alias siblings as 'editorial' assisted BEFORE returning path!
   */
  discloseProblemEditorial(problemId) {
    if (this.isContestActive()) {
      throw new Error('Editorials are locked while Fair Mode is active.');
    }
    const problem = this.catalog.getProblem(problemId);
    if (!problem) throw new Error(`Unknown problem "${problemId}".`);
    const groupKey = this.catalog.resolveGroupKey(problem.id);
    for (const sid of this.catalog.getGroupMemberIds(groupKey)) {
      this.markExposed(sid, 'editorial_opened', `Editorial opened for ${problem.id}`, 'editorial');
    }
    return {
      problemId: problem.id,
      reviewPath: problem.reviewPath || null,
      assistanceRecorded: 'editorial'
    };
  }

  markExposed(problemId, reason, detail = '', assistance = 'none') {
    const now = this.nowIso();
    const existing = this.storage.db.prepare('SELECT highest_assistance FROM problem_exposure WHERE problem_id = ?').get(problemId);
    const merged = (ASSISTANCE_RANK[assistance] || 0) >= (ASSISTANCE_RANK[existing?.highest_assistance] || 0)
      ? assistance
      : existing.highest_assistance;
    this.storage.db.prepare(
      `INSERT INTO problem_exposure (problem_id, exposed_reason, exposed_at, source_detail, highest_assistance)
       VALUES (?, ?, ?, ?, ?)
       ON CONFLICT(problem_id) DO UPDATE SET highest_assistance = ?`
    ).run(problemId, reason, now, detail, merged, merged);
  }

  reserveProblem(problemId, reservationType, ownerId, moduleId = null) {
    const now = this.nowIso();
    this.storage.db.prepare(
      `INSERT OR REPLACE INTO reservations (problem_id, reservation_type, owner_id, module_id, reserved_at, status)
       VALUES (?, ?, ?, ?, ?, 'active')`
    ).run(problemId, reservationType, String(ownerId), moduleId, now);
    this.reconcileTodayPlan({ affectedProblemId: problemId, reason: `Reserved for ${reservationType}` });
  }

  // ==================== SETUP & PLACEMENT (§02, R01-09) ====================

  evaluateSetupCheck({ sum10, sumEmpty, sumOverflow, redirectOk, indexingZeroBased, overflow32Detected }) {
    const now = this.nowIso();
    const checks = {
      sum10: String(sum10 ?? '').trim() === '10',
      sumEmpty: String(sumEmpty ?? '').trim() === '0',
      sumOverflow: String(sumOverflow ?? '').trim() === '4000000000',
      redirectOk: Boolean(redirectOk),
      indexingZeroBased: Boolean(indexingZeroBased),
      overflow32Detected: Boolean(overflow32Detected)
    };
    const passed = Object.values(checks).every(Boolean);

    if (passed) {
      this.storage.updateProfile({
        setup_completed: true,
        setup_blocked: false
      }, now);
    } else {
      this.storage.updateProfile({
        setup_completed: false,
        setup_blocked: true,
        starting_stage: 'A',
        practice_band: 800,
        placement_status: 'deferred_to_a01',
        placement_confidence: 'unknown',
        placement_evidence: { setupBlocked: true, checks, nextAction: 'Enter A01 compiler walkthrough' }
      }, now);
    }
    this.reconcileTodayPlan({ forceRebuild: true });
    return { passed, checks, routedTo: passed ? 'placement' : 'A01' };
  }

  applyManualPlacement({ startingStage, practiceBand, reason = 'Manual override without accounts' }) {
    const now = this.nowIso();
    const stage = ['A', 'B', 'C', 'D', 'E', 'F', 'G'].includes(startingStage) ? startingStage : 'A';
    const band = practiceBand ? Math.max(800, Math.min(2600, Math.round(practiceBand / 100) * 100)) : stageToDefaultBand(stage);
    const missingPrereqs = this.computeMissingPrerequisitesForStage(stage);
    const profile = this.storage.updateProfile({
      starting_stage: stage,
      stage_override: stage,
      practice_band: band,
      setup_completed: true,
      setup_blocked: false,
      placement_status: 'manual_override',
      placement_confidence: 'self_selected',
      placement_evidence: { mode: 'manual_override', reason, missingPrereqs, setAt: now, officialRatingUnaffected: true }
    }, now);
    return { profile, missingPrereqs, plan: this.getTodayPlan({ regenerate: true }) };
  }

  computeMissingPrerequisitesForStage(stage) {
    const prog = new Map(this.storage.db.prepare('SELECT module_id, status FROM module_progress').all().map((r) => [r.module_id, r.status]));
    const stageMods = this.catalog.modules.filter((m) => m.stage === stage);
    const missing = [];
    const seen = new Set();
    for (const m of stageMods) {
      for (const preId of m.prerequisites) {
        if (seen.has(preId)) continue;
        const st = prog.get(preId) || 'not_started';
        if (st !== 'applied' && st !== 'retained') {
          const preMod = this.catalog.modulesById.get(preId);
          if (preMod && preMod.stage < stage) {
            seen.add(preId);
            missing.push({ moduleId: preId, title: preMod.title, stage: preMod.stage, requiredBy: m.id });
          }
        }
      }
    }
    return missing.slice(0, 8);
  }

  startPlacement({ currentRating = null } = {}) {
    const now = this.nowIso();
    const profile = this.storage.getProfile();
    let startBand = 800;
    if (currentRating && Number(currentRating) > 0) {
      startBand = Math.max(800, Math.min(2400, Math.round(Number(currentRating) / 100) * 100));
    } else if (profile.experience_level === 'experienced') {
      startBand = Math.max(800, Math.min(2400, profile.practice_band || 1200));
    }

    const id = `plc_${crypto.randomBytes(6).toString('hex')}`;
    const pair = this.drawUnseenCfProblems(startBand, 2, id);
    const timeBudgetMin = startBand < 1400 ? 30 : 45;

    this.storage.db.prepare(
      `INSERT INTO placement_sessions
       (id, status, current_band, round_index, max_rounds, history_json, active_pair_json, created_at, updated_at)
       VALUES (?, 'in_progress', ?, 1, 3, '[]', ?, ?, ?)`
    ).run(id, startBand, JSON.stringify(pair.map((p) => p.id)), now, now);

    this.storage.updateProfile({ placement_status: 'in_progress' }, now);

    return {
      id,
      status: 'in_progress',
      roundIndex: 1,
      maxRounds: 3,
      currentBand: startBand,
      timeBudgetMinPerProblem: timeBudgetMin,
      activePair: pair.map((p) => sanitizeProblemForView(p, { spoilerFree: true, hideBlindTitle: true })),
      history: [],
      exhaustedPool: pair.length < 2
    };
  }

  drawUnseenCfProblems(targetBand, count, ownerId) {
    const exposed = this.getExposedProblemIds();
    const exposedGroups = this.getExposedGroupKeys(exposed);
    const picked = this.catalog.drawCfCandidates({
      targetBand,
      count,
      excludeIds: exposed,
      excludeGroupKeys: exposedGroups,
      blindFirst: true
    });
    for (const c of picked) {
      this.reserveProblem(c.id, 'placement', ownerId);
    }
    return picked;
  }

  /**
   * R01-09:
   * - Validates submitted outcomes strictly against the session's reserved activePair!
   * - Skipped previously seen tasks are replaced at the SAME band WITHOUT penalty and WITHOUT consuming a round!
   * - 2/2 independent with reasoning -> +200; 0/2 -> -200 (or floor stop at 800); 1/2 -> HOLD band and continue up to 3 pairs!
   * - Includes ABC & CSES cross-check prompt + full prerequisite repair list + Today plan reconciliation!
   */
  submitPlacementRound(sessionId, outcomes, crossCheck = null) {
    const now = this.nowIso();
    const row = this.storage.db.prepare('SELECT * FROM placement_sessions WHERE id = ?').get(sessionId);
    if (!row) throw new Error(`Placement session "${sessionId}" not found.`);
    if (row.status !== 'in_progress') throw new Error('Placement session is already finished.');

    const activeIds = safeJsonParse(row.active_pair_json, []);
    if (!Array.isArray(outcomes) || outcomes.length === 0) {
      throw new Error('Placement outcomes must reference the active reserved problem pair.');
    }
    for (const o of outcomes) {
      if (!activeIds.includes(o.problemId)) {
        throw new Error(`Problem "${o.problemId}" is not in the reserved placement pair [${activeIds.join(', ')}].`);
      }
    }

    const history = safeJsonParse(row.history_json, []);
    const skipped = outcomes.filter((o) => o.skippedSeen);

    // Replace any skipped previously seen tasks WITHOUT penalty and WITHOUT consuming this round!
    if (skipped.length > 0) {
      for (const s of skipped) {
        this.markExposed(s.problemId, 'prior_seen_placement', 'Skipped as previously seen during placement');
      }
      const keptIds = activeIds.filter((id) => !skipped.some((s) => s.problemId === id));
      const replacements = this.drawUnseenCfProblems(row.current_band, skipped.length, sessionId);
      const newPairIds = [...keptIds, ...replacements.map((p) => p.id)];

      history.push({
        round: row.round_index,
        band: row.current_band,
        type: 'replacement_no_penalty',
        skippedIds: skipped.map((s) => s.problemId),
        replacementIds: replacements.map((p) => p.id),
        recordedAt: now
      });

      this.storage.db.prepare(
        `UPDATE placement_sessions SET history_json = ?, active_pair_json = ?, updated_at = ? WHERE id = ?`
      ).run(JSON.stringify(history), JSON.stringify(newPairIds), now, sessionId);

      const pairObjs = newPairIds.map((id) => sanitizeProblemForView(this.catalog.getProblem(id), { spoilerFree: true, hideBlindTitle: true }));
      return {
        id: sessionId,
        status: 'in_progress',
        roundIndex: row.round_index,
        maxRounds: row.max_rounds,
        currentBand: row.current_band,
        replacedSkipped: true,
        reason: `Replaced ${skipped.length} previously seen task(s) at CF ${row.current_band} without penalty or consuming a round.`,
        timeBudgetMinPerProblem: row.current_band < 1400 ? 30 : 45,
        activePair: pairObjs,
        history
      };
    }

    // Evaluate genuine completed pair
    const validSuccesses = outcomes.filter((o) => o.independentAc && o.reasoningVerified).length;
    history.push({
      round: row.round_index,
      band: row.current_band,
      type: 'probe',
      outcomes,
      independentSuccesses: validSuccesses,
      recordedAt: now
    });

    let nextBand = row.current_band;
    let stop = false;
    let stepReason = '';

    if (validSuccesses >= 2) {
      nextBand = Math.min(2400, row.current_band + 200);
      stepReason = `2/2 independent solves with reasoning -> probing up +200 to CF ${nextBand}.`;
    } else if (validSuccesses === 0) {
      if (row.current_band <= 800) {
        stop = true;
        stepReason = '0/2 at the 800 floor -> finishing placement at Stage A.';
      } else {
        nextBand = Math.max(800, row.current_band - 200);
        stepReason = `0/2 independent solves -> probing down -200 to CF ${nextBand}.`;
      }
    } else {
      // 1/2 HOLDS the band (continues probing up to max_rounds=3!)
      nextBand = row.current_band;
      stepReason = `1/2 independent solves -> holding probe at CF ${nextBand}.`;
    }

    if (row.round_index >= row.max_rounds) {
      stop = true;
    }

    // Attempt to draw next pair if not stopping
    let nextPair = [];
    if (!stop) {
      nextPair = this.drawUnseenCfProblems(nextBand, 2, sessionId);
      if (nextPair.length < 2) {
        stop = true;
        stepReason += ' Unseen candidate pool depleted — completing provisional placement with available evidence.';
      }
    }

    if (stop) {
      const probeRounds = history.filter((h) => h.type === 'probe');
      const winningBands = probeRounds.filter((h) => h.independentSuccesses >= 1).map((h) => h.band);
      const provisionalBand = winningBands.length > 0 ? Math.max(...winningBands) : 800;
      const provisionalStage = winningBands.length > 0 ? ratingToStage(provisionalBand) : 'A';
      const confidence = probeRounds.length >= 3 ? 'provisional_calibrated' : probeRounds.length >= 2 ? 'provisional_moderate' : 'provisional_initial';
      const missingPrereqs = this.computeMissingPrerequisitesForStage(provisionalStage);
      const crossCheckData = crossCheck || {
        abcCheckStatus: 'pending',
        csesProbeStatus: 'pending',
        recommendedCsesProbe: provisionalStage === 'A' ? 'CSES:1068' : provisionalStage === 'B' ? 'CSES:1620' : 'CSES:1633'
      };

      this.storage.db.prepare(
        `UPDATE placement_sessions
         SET status = 'completed', history_json = ?, active_pair_json = '[]',
             provisional_stage = ?, provisional_band = ?, confidence = ?,
             missing_prereqs_json = ?, cross_check_json = ?, updated_at = ?
         WHERE id = ?`
      ).run(JSON.stringify(history), provisionalStage, provisionalBand, confidence, JSON.stringify(missingPrereqs), JSON.stringify(crossCheckData), now, sessionId);

      this.storage.updateProfile({
        starting_stage: provisionalStage,
        stage_override: null,
        practice_band: provisionalBand,
        setup_completed: true,
        placement_status: 'completed',
        placement_confidence: confidence,
        placement_evidence: {
          sessionId,
          rounds: history,
          provisionalBand,
          provisionalStage,
          missingPrereqs,
          crossCheck: crossCheckData,
          note: 'Provisional placement only — never translates into an official rating. Recalibrate after 10 fresh timed attempts.'
        }
      }, now);

      // Reconcile Today plan immediately so placed learners NEVER see stale A01 / 4A recommendations!
      const updatedPlan = this.getTodayPlan({ regenerate: true });

      return {
        id: sessionId,
        status: 'completed',
        provisionalBand,
        provisionalStage,
        confidence,
        missingPrereqs,
        crossCheck: crossCheckData,
        reason: stepReason,
        history,
        officialRatingUnchanged: true,
        todayPlan: updatedPlan
      };
    }

    const nextRound = row.round_index + 1;
    this.storage.db.prepare(
      `UPDATE placement_sessions
       SET current_band = ?, round_index = ?, history_json = ?, active_pair_json = ?, updated_at = ?
       WHERE id = ?`
    ).run(nextBand, nextRound, JSON.stringify(history), JSON.stringify(nextPair.map((p) => p.id)), now, sessionId);

    return {
      id: sessionId,
      status: 'in_progress',
      roundIndex: nextRound,
      maxRounds: row.max_rounds,
      currentBand: nextBand,
      reason: stepReason,
      timeBudgetMinPerProblem: nextBand < 1400 ? 30 : 45,
      activePair: nextPair.map((p) => sanitizeProblemForView(p, { spoilerFree: true, hideBlindTitle: true })),
      history
    };
  }

  // ==================== ATTEMPTS, HONESTY, BAND ADAPTATION & ATOMIC COMMIT (R01-03, R01-04, R01-06, R01-11) ====================

  recordAttempt(input) {
    const now = this.nowIso();
    const todayLocal = this.todayKey();
    const problem = this.catalog.getProblem(input.problemId);
    if (!problem) {
      throw new Error(`Unknown canonical problem ID "${input.problemId}".`);
    }

    // R01-04: Require explicit valid verdict (never silently coerce empty/missing verdict!)
    const validVerdicts = new Set(['AC', 'WA', 'TLE', 'MLE', 'RE', 'CE', 'Timeout']);
    if (!validVerdicts.has(input.verdict)) {
      throw new Error(`Explicit verdict is required (${Array.from(validVerdicts).join(', ')}).`);
    }
    const verdict = input.verdict;

    const validAssistance = new Set(['none', 'hint_1', 'hint_2', 'hint_3', 'editorial', 'code']);
    const requestedAssistance = validAssistance.has(input.assistanceLevel) ? input.assistanceLevel : 'none';
    const verificationSource = ['manual', 'imported_judge', 'local_check'].includes(input.verificationSource)
      ? input.verificationSource
      : 'manual';

    // R01-04: Carry forward highest known assistance disclosed by the app (e.g. from lesson reference code)!
    const knownAssistance = this.getKnownAssistanceForProblem(problem.id);
    const effectiveAssistance = (ASSISTANCE_RANK[knownAssistance] || 0) > (ASSISTANCE_RANK[requestedAssistance] || 0)
      ? knownAssistance
      : requestedAssistance;

    // Contest lifecycle enforcement (R01-12):
    let contestId = input.contestId || null;
    let isUpsolve = input.isUpsolve ? 1 : 0;
    if (contestId) {
      const contest = this.storage.db.prepare('SELECT * FROM contests WHERE id = ?').get(contestId);
      if (!contest) throw new Error(`Contest "${contestId}" not found.`);
      const checked = this.checkContestClock(contest);
      if (checked.status === 'setup') {
        throw new Error('Cannot log contest or upsolve attempts before the contest clock starts.');
      }
      if (checked.status !== 'running') {
        isUpsolve = 1;
      } else if (isUpsolve === 1) {
        throw new Error('Upsolving is only available after the contest freezes.');
      }
    }

    // Prior exposure check across canonical problem AND all Codeforces aliases sharing group_key!
    const groupKey = this.catalog.resolveGroupKey(problem.id);
    const groupSiblings = this.catalog.getGroupMemberIds(groupKey);
    const phSibs = groupSiblings.map(() => '?').join(', ');
    const priorAttempt = this.storage.db.prepare(`SELECT id FROM attempts WHERE problem_id IN (${phSibs}) LIMIT 1`).get(...groupSiblings);
    const priorImport = this.storage.db.prepare(`SELECT id FROM judge_imports WHERE problem_id IN (${phSibs}) LIMIT 1`).get(...groupSiblings);
    const priorExposure = this.storage.db.prepare(`SELECT exposed_reason, highest_assistance FROM problem_exposure WHERE problem_id IN (${phSibs}) LIMIT 1`).get(...groupSiblings);
    const activeReservation = this.storage.db.prepare(`SELECT reservation_type, module_id FROM reservations WHERE problem_id = ? AND status = 'active'`).get(problem.id);

    const disqualifyingExposure =
      Boolean(priorAttempt) ||
      Boolean(priorImport) ||
      problem.exposedByCurriculum ||
      Boolean(priorExposure && !['reserved_assessment', 'reserved_contest'].includes(priorExposure.exposed_reason)) ||
      (ASSISTANCE_RANK[knownAssistance] || 0) > 0;

    const isFresh = disqualifyingExposure ? 0 : 1;

    // R01-11: Use authoritative persisted timer when available (excluding paused time)!
    const activeTimer = this.getTimer('problem', problem.id);
    const durationSec = activeTimer
      ? activeTimer.elapsedSec
      : Math.max(0, Math.round(Number(input.durationSec || 0)));

    // R01-06: Determine whether this attempt was genuinely timed (0s untimed clicks NEVER qualify as timed!)
    const actuallyTimed = (input.isTimed !== false) && (durationSec > 0 || verdict === 'Timeout');
    const isTimed = actuallyTimed ? 1 : 0;

    // R01-03: Server-derived delayed transfer eligibility (checkbox ONLY requests evaluation; NEVER certifies it!)
    const targetSkillModuleId = input.skillModuleId || activeReservation?.module_id || problem.home || null;
    let isDelayedTransfer = 0;
    let delayedTransferReason = '';
    if (input.isDelayedTransfer) {
      const eligibility = this.evaluateDelayedTransferEligibility(problem, targetSkillModuleId, isFresh, effectiveAssistance, verdict, isUpsolve, verificationSource, now);
      if (eligibility.qualified) {
        isDelayedTransfer = 1;
        delayedTransferReason = eligibility.reason;
      } else {
        isDelayedTransfer = 0;
        delayedTransferReason = eligibility.reason;
      }
    }

    // Strict independence (R01-03, R01-04):
    // ONLY fresh, unassisted, non-imported, non-upsolve AC counts as independent!
    const isIndependent =
      verdict === 'AC' &&
      effectiveAssistance === 'none' &&
      verificationSource !== 'imported_judge' &&
      isUpsolve === 0 &&
      isFresh === 1
        ? 1
        : 0;

    // R01-06: Save intended band, actual difficulty, preset time box, task role, and explicit band eligibility!
    const profile = this.storage.getProfile();
    const intendedBand = Number(input.intendedBand || profile.practice_band || 800);
    const actualDifficulty = problem.rating || null;
    const presetTimeBoxSec = Number(input.presetTimeBoxSec || (intendedBand < 1400 ? 1800 : 2700));
    const taskRole = problem.role || 'Practice';

    let bandEligible = 0;
    let bandEligibilityReason = '';
    if (problem.platform !== 'Codeforces') {
      bandEligibilityReason = 'Non-Codeforces task (tracked in platform coverage, not CF band)';
    } else if (verificationSource === 'imported_judge') {
      bandEligibilityReason = 'Imported prior acceptance (coverage only)';
    } else if (isUpsolve === 1) {
      bandEligibilityReason = 'Post-contest upsolve (excluded from rolling band)';
    } else if (isFresh === 0) {
      bandEligibilityReason = 'Previously seen/repeated task (zero fresh first-attempt evidence)';
    } else if (!actuallyTimed) {
      bandEligibilityReason = 'Untimed or zero-second submission (practice only; timed attempt required for band)';
    } else if (!actualDifficulty || Math.abs(actualDifficulty - intendedBand) > 100) {
      bandEligibilityReason = `Out-of-band difficulty CF ${actualDifficulty ?? 'unrated'} vs active band CF ${intendedBand} (must be within +/-100)`;
    } else {
      bandEligible = 1;
      bandEligibilityReason = `Qualifying fresh timed CF attempt at ${actualDifficulty} for active band ${intendedBand}`;
    }

    const startedAt = input.startedAt || new Date(this.nowFn().getTime() - durationSec * 1000).toISOString();

    // R01-11: Atomic commit of attempt + exposure + review + timer stop + draft clear!
    let attemptId;
    let scheduledReview = null;

    this.storage.db.exec('BEGIN IMMEDIATE');
    try {
      const insertRes = this.storage.db.prepare(
        `INSERT INTO attempts (
          problem_id, platform, started_at, finished_at, duration_sec,
          time_to_idea_sec, time_to_code_sec, verdict, assistance_level,
          verification_source, is_fresh, is_timed, is_independent,
          is_delayed_transfer, contest_id, is_upsolve, confidence,
          failed_hypothesis, proof_summary, error_cause, correction,
          code_snippet, notes, external_submission_id, band_at_attempt, created_at,
          intended_band, actual_difficulty, preset_time_box_sec, task_role,
          band_eligible, band_eligibility_reason, skill_module_id
        ) VALUES (?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?)`
      ).run(
        problem.id,
        problem.platform,
        startedAt,
        now,
        durationSec,
        input.timeToIdeaSec ?? null,
        input.timeToCodeSec ?? null,
        verdict,
        effectiveAssistance,
        verificationSource,
        isFresh,
        isTimed,
        isIndependent,
        isDelayedTransfer,
        contestId,
        isUpsolve,
        input.confidence ?? null,
        input.failedHypothesis || '',
        input.proofSummary || '',
        input.errorCause || '',
        input.correction || '',
        input.codeSnippet || '',
        input.notes || '',
        input.externalSubmissionId || null,
        actualDifficulty || intendedBand,
        now,
        intendedBand,
        actualDifficulty,
        presetTimeBoxSec,
        taskRole,
        bandEligible,
        bandEligibilityReason,
        targetSkillModuleId
      );

      attemptId = Number(insertRes.lastInsertRowid);

      // Mark exposed and retain highest assistance
      const expReason = effectiveAssistance !== 'none' ? 'hint_opened' : 'prior_attempt';
      this.storage.db.prepare(
        `INSERT INTO problem_exposure (problem_id, exposed_reason, exposed_at, source_detail, highest_assistance)
         VALUES (?, ?, ?, ?, ?)
         ON CONFLICT(problem_id) DO UPDATE SET highest_assistance = ?`
      ).run(problem.id, expReason, now, `Attempt #${attemptId}`, effectiveAssistance, effectiveAssistance);

      // Mark any active reservation consumed
      this.storage.db.prepare(`UPDATE reservations SET status = 'consumed' WHERE problem_id = ? AND status = 'active'`).run(problem.id);

      // R01-07: Schedule spaced review anchored to ORIGINAL local study date (`anchor_date = todayLocal`)!
      if (verificationSource !== 'imported_judge') {
        const assistedOrFailed = verdict !== 'AC' || effectiveAssistance !== 'none' || isIndependent === 0;
        const scheduleType = assistedOrFailed ? 'assisted' : 'solo';
        const firstDays = assistedOrFailed ? ASSISTED_REVIEW_DAYS[0] : SOLO_REVIEW_DAYS[0];
        const dueDate = addCalendarDays(todayLocal, firstDays);

        const existingPending = this.storage.db.prepare(
          `SELECT id, schedule_type, due_date, interval_days FROM reviews WHERE problem_id = ? AND status = 'pending' ORDER BY due_date ASC LIMIT 1`
        ).get(problem.id);

        if (existingPending && existingPending.due_date <= dueDate && isFresh === 0) {
          scheduledReview = {
            id: existingPending.id,
            scheduleType: existingPending.schedule_type,
            intervalDays: existingPending.interval_days,
            dueDate: existingPending.due_date,
            preservedExisting: true
          };
        } else {
          this.storage.db.prepare(`UPDATE reviews SET status = 'retired' WHERE problem_id = ? AND status = 'pending'`).run(problem.id);
          const revRes = this.storage.db.prepare(
            `INSERT INTO reviews (
              problem_id, module_id, source_attempt_id, schedule_type,
              interval_index, interval_days, due_date, anchor_date, status,
              reconstruct_prompt, failed_hypothesis, corrected_invariant, created_at
            ) VALUES (?, ?, ?, ?, 0, ?, ?, ?, 'pending', ?, ?, ?, ?)`
          ).run(
            problem.id,
            targetSkillModuleId,
            attemptId,
            scheduleType,
            firstDays,
            dueDate,
            todayLocal,
            `Reconstruct the core invariant and solution for ${problem.id} from a blank file.`,
            input.failedHypothesis || '',
            input.proofSummary || input.correction || '',
            now
          );
          scheduledReview = {
            id: Number(revRes.lastInsertRowid),
            scheduleType,
            intervalDays: firstDays,
            dueDate,
            anchorDate: todayLocal
          };
        }
      }

      // Stop active problem timer & clear saved draft atomically
      this.storage.db.prepare('DELETE FROM active_timers WHERE id = ?').run(`problem:${problem.id}`);
      this.storage.db.prepare('DELETE FROM drafts WHERE key = ?').run(`practice:${problem.id}`);

      this.storage.logAudit('attempt', attemptId, 'record', {
        problemId: problem.id,
        verdict,
        assistanceLevel: effectiveAssistance,
        isFresh: Boolean(isFresh),
        isTimed: Boolean(isTimed),
        isIndependent: Boolean(isIndependent),
        isDelayedTransfer: Boolean(isDelayedTransfer),
        bandEligible: Boolean(bandEligible),
        isUpsolve: Boolean(isUpsolve)
      }, now);

      this.storage.db.exec('COMMIT');
    } catch (err) {
      this.storage.db.exec('ROLLBACK');
      throw err;
    }

    const bandEvaluation = this.evaluateRollingCfBand();
    if (targetSkillModuleId) this.recomputeModuleGate(targetSkillModuleId);
    this.reconcileTodayPlan({ affectedProblemId: problem.id, reason: `Attempt logged (${verdict})` });

    return {
      attempt: this.storage.db.prepare('SELECT * FROM attempts WHERE id = ?').get(attemptId),
      scheduledReview,
      bandEvaluation,
      delayedTransferReason
    };
  }

  /**
   * R02-04: Tasks that can prove a module: its own practice list plus the practice lists of the
   * Learn topics that teach it. Modules without such a topic fall back to their Codeforces tag.
   */
  moduleTaskFilter(moduleId) {
    const mod = this.catalog.modulesById.get(moduleId);
    const learnIds = this.learnTasks(moduleId);
    const groups = new Set([...(mod.practiceIds || []), ...learnIds].map((id) => this.catalog.resolveGroupKey(id)));
    return (problemId) => {
      if (groups.has(this.catalog.resolveGroupKey(problemId))) return true;
      if (learnIds.length > 0 || !mod.cfDiscoveryTag) return false;
      return (this.catalog.getProblem(problemId)?.tags || []).includes(mod.cfDiscoveryTag);
    };
  }

  /** Counted solves and labs of a module, and the moment when all requirements of "Applied" first held. */
  moduleEvidence(moduleId) {
    const mod = this.catalog.modulesById.get(moduleId);
    const progress = this.storage.db.prepare('SELECT * FROM module_progress WHERE module_id = ?').get(moduleId);
    const isModuleTask = this.moduleTaskFilter(moduleId);
    const mappedIds = mod.practiceIds || [];
    const inMapped = mappedIds.length > 0 ? `OR problem_id IN (${mappedIds.map(() => '?').join(', ')})` : '';
    const rows = this.storage.db.prepare(
      `SELECT problem_id, is_delayed_transfer, created_at FROM attempts
       WHERE (skill_module_id = ? ${inMapped})
         AND is_independent = 1 AND verdict = 'AC' AND assistance_level = 'none' AND is_upsolve = 0 AND verification_source != 'imported_judge'
       ORDER BY created_at ASC`
    ).all(moduleId, ...mappedIds).filter((r) => isModuleTask(r.problem_id));

    const solved = new Map();
    const delayed = new Map();
    for (const r of rows) {
      const target = r.is_delayed_transfer === 1 ? delayed : solved;
      const key = this.catalog.resolveGroupKey(r.problem_id);
      if (!target.has(key)) target.set(key, r.created_at);
    }

    const labs = safeJsonParse(progress?.lab_completions_json || '[]', []);
    const doneLabs = labs.filter((l) => !l.isDelayedDemo);
    const hasLabRoute = Boolean(mod.practicalLab || AUTHORED_MODULES[moduleId]?.labRequirements);
    const examPassed = Boolean(progress?.exam_passed);
    const work = [...solved.values(), ...(hasLabRoute ? doneLabs.map((l) => l.completedAt) : [])].sort();
    const passedAt = safeJsonParse(progress?.exam_rubric_json || '{}', {}).passedAt || progress?.first_qualifying_at || null;
    const appliedAt = examPassed && work.length >= 2 ? [work[1], passedAt || work[1]].sort().at(-1) : null;
    const longAfter = (iso) => Boolean(appliedAt) && Date.parse(iso) - Date.parse(appliedAt) >= RETENTION_DELAY_MS;
    const retentionCount = [...delayed].filter(([key, at]) => !solved.has(key) && longAfter(at)).length
      + labs.filter((l) => l.isDelayedDemo && l.delayedQualified && longAfter(l.completedAt)).length;
    return { progress, solvedCount: solved.size, labCount: doneLabs.length, examPassed, appliedAt, retentionCount };
  }

  /** Retention needs seven full days (to the second) after the module became Applied. */
  checkRetentionDelay(moduleId, nowIso) {
    const { appliedAt } = this.moduleEvidence(moduleId);
    if (!appliedAt) {
      return { ok: false, reason: `${moduleId} is not Applied yet. Pass its exam and finish two independent tasks first.` };
    }
    const left = Date.parse(appliedAt) + RETENTION_DELAY_MS - Date.parse(nowIso);
    if (left > 0) {
      const hours = Math.ceil(left / 3600000);
      return { ok: false, reason: `${moduleId} became Applied less than 7 full days ago. Come back in ${hours >= 48 ? `${Math.ceil(hours / 24)} days` : `${hours} hour(s)`}.` };
    }
    return { ok: true };
  }

  /**
   * Server-side delayed transfer certification: an unseen, unassisted, relevant task
   * at least seven full days after the module became Applied.
   */
  evaluateDelayedTransferEligibility(problem, moduleId, isFresh, assistanceLevel, verdict, isUpsolve, verificationSource, nowIso) {
    if (!moduleId || !this.catalog.modulesById.has(moduleId)) {
      return { qualified: false, reason: 'No target skill module linked to this delayed transfer.' };
    }
    if (verdict !== 'AC' || assistanceLevel !== 'none' || isUpsolve === 1 || verificationSource === 'imported_judge') {
      return { qualified: false, reason: 'Delayed transfer requires an unassisted, non-upsolve, non-imported AC.' };
    }
    if (isFresh !== 1) {
      return { qualified: false, reason: 'Problem was already exposed, attempted, or part of exposed lesson examples — delayed transfer requires a genuinely unseen task.' };
    }

    if (!this.moduleTaskFilter(moduleId)(problem.id)) {
      return { qualified: false, reason: `${problem.id} does not practice the skill of ${moduleId}, so it cannot prove retention.` };
    }
    const wait = this.checkRetentionDelay(moduleId, nowIso);
    if (!wait.ok) return { qualified: false, reason: wait.reason };
    return { qualified: true, reason: `Unseen ${moduleId} task solved at least 7 full days after the module became Applied.` };
  }

  /**
   * R01-06: Rolling 10-attempt CF band adaptation.
   * Counts ONLY fresh, genuinely timed, in-band (+/-100) CF attempts since last calibration!
   */
  evaluateRollingCfBand() {
    const now = this.nowIso();
    const profile = this.storage.getProfile();
    const lastChange = this.storage.db.prepare('SELECT created_at FROM band_history ORDER BY id DESC LIMIT 1').get();
    const sinceIso = lastChange?.created_at || '1970-01-01T00:00:00.000Z';

    const qualifying = this.storage.db.prepare(
      `SELECT * FROM attempts
       WHERE platform = 'Codeforces'
         AND band_eligible = 1
         AND created_at > ?
       ORDER BY created_at ASC`
    ).all(sinceIso);

    const sampleSize = qualifying.length;
    const independentCount = qualifying.filter((a) => a.is_independent === 1).length;
    const uniqueAccepted = new Set(qualifying.filter((a) => a.verdict === 'AC').map((a) => a.problem_id)).size;

    if (sampleSize < 10) {
      return {
        decision: 'insufficient_evidence',
        sampleSize,
        independentCount,
        uniqueAccepted,
        currentBand: profile.practice_band,
        explanation: `${sampleSize}/10 qualifying fresh timed in-band CF attempts since last calibration. Untimed or out-of-band solves do not adjust the band.`
      };
    }

    const block = qualifying.slice(0, 10);
    const blockIndep = block.filter((a) => a.is_independent === 1).length;
    const blockUniqueAc = new Set(block.filter((a) => a.verdict === 'AC').map((a) => a.problem_id)).size;
    const oldBand = profile.practice_band;
    let newBand = oldBand;
    let decision = 'hold';
    let reason = `${blockIndep}/10 independent qualifying CF solves (${blockUniqueAc} unique AC) — holding practice band at ${oldBand}.`;

    if (blockIndep >= 8) {
      newBand = Math.min(2600, oldBand + 100);
      decision = 'raise';
      reason = `${blockIndep}/10 independent qualifying CF solves (>= 8) — raising practice band from ${oldBand} to ${newBand}.`;
    } else if (blockIndep <= 4) {
      newBand = Math.max(800, oldBand - 100);
      decision = 'lower_and_repair';
      reason = `${blockIndep}/10 independent qualifying CF solves (<= 4) — lowering practice band from ${oldBand} to ${newBand} and scheduling repair.`;
    }

    // Record exact timestamp of the 10th attempt (or now) so subsequent blocks start cleanly after it!
    const boundaryTs = block[9].created_at > now ? block[9].created_at : now;
    this.storage.db.prepare(
      `INSERT INTO band_history (old_band, new_band, reason, sample_size, independent_count, created_at)
       VALUES (?, ?, ?, 10, ?, ?)`
    ).run(oldBand, newBand, reason, blockIndep, boundaryTs);

    if (newBand !== oldBand) {
      this.storage.updateProfile({ practice_band: newBand }, now);
    }

    return {
      decision,
      sampleSize: 10,
      independentCount: blockIndep,
      uniqueAccepted: blockUniqueAc,
      oldBand,
      newBand,
      currentBand: newBand,
      explanation: reason
    };
  }

  importJudgeSubmissions(records) {
    const now = this.nowIso();
    let inserted = 0;
    let duplicatesSkipped = 0;
    let unknownSkipped = 0;

    for (const r of records) {
      const problem = this.catalog.getProblem(r.problemId);
      if (!problem) {
        unknownSkipped++;
        continue;
      }
      const extId = String(r.externalSubmissionId || `${problem.id}:${r.submittedAt || now}`);
      const res = this.storage.db.prepare(
        `INSERT OR IGNORE INTO judge_imports
         (platform, problem_id, external_submission_id, verdict, submitted_at, imported_at, raw_json)
         VALUES (?, ?, ?, ?, ?, ?, ?)`
      ).run(problem.platform, problem.id, extId, r.verdict || 'AC', r.submittedAt || now, now, JSON.stringify(r));
      if (res.changes > 0) {
        inserted++;
        this.markExposed(problem.id, 'imported', `Judge import ${extId}`, 'none');
        this.reconcileTodayPlan({ affectedProblemId: problem.id, reason: 'Imported prior solve' });
      } else {
        duplicatesSkipped++;
      }
    }

    this.storage.logAudit('judge_import', 'batch', 'import', { inserted, duplicatesSkipped, unknownSkipped }, now);
    return { inserted, duplicatesSkipped, unknownSkipped };
  }

  // ==================== OFFICIAL RATINGS VALIDATION & CHRONOLOGY (R01-15) ====================

  recordOfficialRating({ platform, contestId, contestName, division, ratedAt, rating, rank = null, totalRanked = null, firstMissedTask = '', notes = '', isRated = true }) {
    if (!['Codeforces', 'AtCoder'].includes(platform)) {
      throw new Error('Official rating platform must be Codeforces or AtCoder.');
    }
    const validDivs = platform === 'Codeforces' ? ['CF'] : ['ABC', 'ARC', 'AGC'];
    if (!validDivs.includes(division)) {
      throw new Error(`Invalid division "${division}" for ${platform}. Allowed: ${validDivs.join(', ')}.`);
    }
    if (!ratedAt || !/^\d{4}-\d{2}-\d{2}/.test(String(ratedAt))) {
      throw new Error('A valid contest date (YYYY-MM-DD) is required for official rating chronology.');
    }
    const numRating = Number(rating);
    if (!Number.isFinite(numRating) || numRating < 0 || numRating > 4500) {
      throw new Error('Official rating must be a number between 0 and 4500.');
    }
    let cleanRank = null;
    let cleanTotal = null;
    let percentile = null;
    if (rank !== null && rank !== '' && rank !== undefined) {
      cleanRank = Number(rank);
      cleanTotal = Number(totalRanked);
      if (!Number.isInteger(cleanRank) || cleanRank < 1) {
        throw new Error('Contest rank must be a positive integer.');
      }
      if (!Number.isInteger(cleanTotal) || cleanTotal < cleanRank) {
        throw new Error('Total ranked participants must be an integer >= rank.');
      }
      percentile = Number(((cleanRank / cleanTotal) * 100).toFixed(2));
    }

    this.storage.db.prepare(
      `INSERT INTO official_ratings (platform, contest_id, contest_name, division, rated_at, rating, rank, total_ranked, percentile, first_missed_task, notes, provenance, is_rated)
       VALUES (?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, 'manual', ?)
       ON CONFLICT(platform, contest_id) DO UPDATE SET
         contest_name = excluded.contest_name,
         division = excluded.division,
         rated_at = excluded.rated_at,
         rating = excluded.rating,
         rank = excluded.rank,
         total_ranked = excluded.total_ranked,
         percentile = excluded.percentile,
         first_missed_task = excluded.first_missed_task,
         notes = excluded.notes,
         is_rated = excluded.is_rated`
    ).run(platform, String(contestId).trim(), contestName || contestId, division, String(ratedAt), numRating, cleanRank, cleanTotal, percentile, firstMissedTask, notes, isRated ? 1 : 0);

    return { saved: true, platform, contestId, division, ratedAt, rating: numRating, percentile, provenance: 'manual' };
  }

  // ==================== SPACED REVIEWS ANCHORED TO ORIGINAL LOCAL DATE (R01-07) ====================

  getReviewQueue(dateStr = this.todayKey()) {
    const allPending = this.storage.db.prepare(
      `SELECT * FROM reviews WHERE status = 'pending' ORDER BY due_date ASC, id ASC`
    ).all();

    const due = allPending.filter((r) => r.due_date <= dateStr);
    const upcoming = allPending.filter((r) => r.due_date > dateStr);

    // Overload & long-break coalescing (§06.1, §17, R01-07):
    const maxOverdueDays = due.length > 0 ? Math.max(...due.map((r) => diffCalendarDays(r.due_date, dateStr))) : 0;
    const longBreak = maxOverdueDays >= 14;
    const overloaded = due.length > 6 || longBreak;

    let consolidated = due;
    if (overloaded) {
      const seenSkills = new Set();
      consolidated = [];
      for (const r of due) {
        const key = r.module_id || r.problem_id;
        if (!seenSkills.has(key)) {
          seenSkills.add(key);
          consolidated.push(r);
        }
      }
      if (longBreak) consolidated = consolidated.slice(0, 1); // Return-after-break cap: 1 retrieval first session!
    }

    return {
      date: dateStr,
      dueCount: due.length,
      overloaded,
      longBreak,
      pauseNewLessons: overloaded,
      due: consolidated,
      allDue: due,
      upcoming: upcoming.slice(0, 20)
    };
  }

  completeReview(reviewId, { succeeded, reconstructedFromMemory = true, notes = '', failedHypothesis = '', correctedInvariant = '' }) {
    const now = this.nowIso();
    const todayLocal = this.todayKey();
    const row = this.storage.db.prepare('SELECT * FROM reviews WHERE id = ?').get(reviewId);
    if (!row) throw new Error(`Review #${reviewId} not found.`);
    if (row.status !== 'pending') throw new Error(`Review #${reviewId} is already ${row.status}.`);

    const schedule = row.schedule_type === 'solo' ? SOLO_REVIEW_DAYS : ASSISTED_REVIEW_DAYS;

    if (!succeeded || !reconstructedFromMemory) {
      // Miss starts a NEW recovery sequence anchored to todayLocal, restarting at Day +1!
      this.storage.db.prepare(
        `UPDATE reviews SET status = 'missed', completed_at = ?, failed_hypothesis = ?, corrected_invariant = ? WHERE id = ?`
      ).run(now, failedHypothesis || row.failed_hypothesis, correctedInvariant || row.corrected_invariant, reviewId);

      const nextDue = addCalendarDays(todayLocal, ASSISTED_REVIEW_DAYS[0]);
      const res = this.storage.db.prepare(
        `INSERT INTO reviews (
          problem_id, module_id, source_attempt_id, schedule_type,
          interval_index, interval_days, due_date, anchor_date, status,
          reconstruct_prompt, failed_hypothesis, corrected_invariant, created_at
        ) VALUES (?, ?, ?, 'assisted', 0, ?, ?, ?, 'pending', ?, ?, ?, ?)`
      ).run(
        row.problem_id, row.module_id, row.source_attempt_id,
        ASSISTED_REVIEW_DAYS[0], nextDue, todayLocal,
        row.reconstruct_prompt, failedHypothesis || row.failed_hypothesis,
        correctedInvariant || row.corrected_invariant, now
      );

      this.storage.logAudit('review', reviewId, 'missed_restart_day1', { nextReviewId: Number(res.lastInsertRowid), nextDue, anchorDate: todayLocal }, now);
      return { outcome: 'missed', restartedAtDay: 1, nextDueDate: nextDue, anchorDate: todayLocal, nextReviewId: Number(res.lastInsertRowid) };
    }

    // Succeeded! Anchor next offset to the ORIGINAL study date (`row.anchor_date`) per R01-07!
    this.storage.db.prepare(
      `UPDATE reviews SET status = 'completed', completed_at = ?, corrected_invariant = ? WHERE id = ?`
    ).run(now, correctedInvariant || row.corrected_invariant || notes, reviewId);

    const anchorDate = row.anchor_date || addCalendarDays(row.due_date, -row.interval_days);

    // Find next schedule offset that lands strictly after todayLocal (coalesces skipped intermediate offsets after a 60-day break!)
    let nextIdx = row.interval_index + 1;
    while (nextIdx < schedule.length && addCalendarDays(anchorDate, schedule[nextIdx]) <= todayLocal) {
      nextIdx++;
    }

    if (nextIdx >= schedule.length) {
      this.storage.logAudit('review', reviewId, 'retired', { problemId: row.problem_id, anchorDate }, now);
      return { outcome: 'retired', nextDueDate: null, anchorDate };
    }

    const nextOffsetDays = schedule[nextIdx];
    const nextDue = addCalendarDays(anchorDate, nextOffsetDays);
    const res = this.storage.db.prepare(
      `INSERT INTO reviews (
        problem_id, module_id, source_attempt_id, schedule_type,
        interval_index, interval_days, due_date, anchor_date, status,
        reconstruct_prompt, failed_hypothesis, corrected_invariant, created_at
      ) VALUES (?, ?, ?, ?, ?, ?, ?, ?, 'pending', ?, ?, ?, ?)`
    ).run(
      row.problem_id, row.module_id, row.source_attempt_id,
      row.schedule_type, nextIdx, nextOffsetDays, nextDue, anchorDate,
      row.reconstruct_prompt, row.failed_hypothesis,
      correctedInvariant || row.corrected_invariant, now
    );

    this.storage.logAudit('review', reviewId, 'completed_advance', { nextOffsetDays, nextDue, anchorDate }, now);
    return { outcome: 'advanced', nextIntervalDays: nextOffsetDays, nextDueDate: nextDue, anchorDate, nextReviewId: Number(res.lastInsertRowid) };
  }

  // ==================== TODAY PLAN, RECONCILIATION & WEEKLY CADENCE (R01-08, R01-18) ====================

  getTodayPlan({ sessionMode = null, dateStr = this.todayKey(), regenerate = false } = {}) {
    const profile = this.storage.getProfile();
    const mode = SESSION_BUDGETS[sessionMode] ? sessionMode : (SESSION_BUDGETS[profile.session_mode] ? profile.session_mode : 'standard');
    const budget = SESSION_BUDGETS[mode];

    if (!regenerate) {
      const existing = this.storage.db.prepare('SELECT * FROM daily_plans WHERE plan_date = ? AND session_mode = ?').get(dateStr, mode);
      if (existing) {
        return {
          planDate: existing.plan_date,
          sessionMode: existing.session_mode,
          budgetMinutes: existing.budget_minutes,
          budgetBreakdown: budget,
          status: existing.status,
          rationale: existing.rationale,
          items: safeJsonParse(existing.items_json, []),
          weeklyPlan: this.buildFirstWeekPreview(dateStr, profile, budget.total)
        };
      }
    }

    const items = [];
    let minutesLeft = budget.total;
    const rationaleParts = [];

    if (profile.setup_blocked) {
      items.push({
        id: `item_${crypto.randomBytes(4).toString('hex')}`,
        kind: 'lesson',
        status: 'pending',
        moduleId: 'A01',
        title: 'A01 · Setup and first programs (Compiler Walkthrough)',
        eligibilityLabel: 'Setup walkthrough',
        estimatedMinutes: Math.min(minutesLeft, 30),
        reason: 'Setup check was blocked; complete the C++20 compiler walkthrough before timed placement.',
        evidenceTarget: 'Compile and run Sum.cpp on 3 test cases using file redirection.'
      });
      minutesLeft = Math.max(0, minutesLeft - 30);
      rationaleParts.push('Setup blocked -> routed to A01 walkthrough.');
    }

    const reviewQueue = this.getReviewQueue(dateStr);
    if (reviewQueue.due.length > 0 && minutesLeft > 0) {
      const recallCap = Math.min(minutesLeft, Math.max(budget.recall, reviewQueue.overloaded ? 45 : 20));
      let used = 0;
      for (const r of reviewQueue.due) {
        if (used + 10 > recallCap && used > 0) break;
        items.push({
          id: `item_${crypto.randomBytes(4).toString('hex')}`,
          kind: 'review',
          status: 'pending',
          reviewId: r.id,
          problemId: r.problem_id,
          moduleId: r.module_id,
          title: `Reconstruct ${r.problem_id} (Day +${r.interval_days} review)`,
          eligibilityLabel: 'Spaced recall',
          estimatedMinutes: 10,
          reason: reviewQueue.longBreak
            ? 'Returning after a 14+ day break — capped at one calm retrieval first.'
            : reviewQueue.overloaded
              ? 'Overdue review backlog exceeds 2 sessions — consolidated by skill; new lessons paused.'
              : `Oldest due spaced reconstruction (due ${r.due_date}).`,
          evidenceTarget: 'Reconstruct the key invariant and edge cases from memory before revealing notes.'
        });
        used += 10;
      }
      minutesLeft -= used;
      rationaleParts.push(`${reviewQueue.due.length} due review(s) prioritized first.`);
    }

    // First missed solvable contest task within 48h
    const recentContests = this.storage.db.prepare(
      `SELECT * FROM contests WHERE status IN ('frozen', 'postmortem_done') ORDER BY frozen_at DESC LIMIT 3`
    ).all();
    for (const c of recentContests) {
      if (minutesLeft < 20) break;
      const pm = safeJsonParse(c.postmortem_json, {});
      if (pm.firstReachableMiss) {
        const upsolved = this.storage.db.prepare(
          `SELECT id FROM attempts WHERE problem_id = ? AND is_upsolve = 1 AND verdict = 'AC' LIMIT 1`
        ).get(pm.firstReachableMiss);
        if (!upsolved) {
          items.push({
            id: `item_${crypto.randomBytes(4).toString('hex')}`,
            kind: 'upsolve',
            status: 'pending',
            contestId: c.id,
            problemId: pm.firstReachableMiss,
            title: `Upsolve ${pm.firstReachableMiss} from ${c.title}`,
            eligibilityLabel: 'Contest upsolve',
            estimatedMinutes: Math.min(minutesLeft, 35),
            reason: 'First missed solvable task from your recent timed round (48-hour upsolve priority).',
            evidenceTarget: 'Solve independently or reconstruct the key observation and schedule a blind redo.'
          });
          minutesLeft -= Math.min(minutesLeft, 35);
          rationaleParts.push(`Prioritized contest miss ${pm.firstReachableMiss}.`);
          break;
        }
      }
    }

    // Next lesson or guided study route (paused on review overload!)
    if (!reviewQueue.pauseNewLessons && minutesLeft >= 15) {
      const nextMod = this.selectNextModule(profile);
      if (nextMod) {
        const studyMins = Math.min(minutesLeft, Math.max(15, budget.study || 20));
        items.push({
          id: `item_${crypto.randomBytes(4).toString('hex')}`,
          kind: 'lesson',
          status: 'pending',
          moduleId: nextMod.module.id,
          title: `${nextMod.module.id} · ${nextMod.module.title}`,
          eligibilityLabel: nextMod.isAuthored ? 'Authored lesson' : 'Guided study route (spec)',
          estimatedMinutes: studyMins,
          reason: nextMod.reason,
          evidenceTarget: nextMod.module.lesson['Mastery exam']
        });
        minutesLeft -= studyMins;
        rationaleParts.push(`Selected module ${nextMod.module.id}: ${nextMod.reason}`);
      }
    }

    // Fresh practice task with HONEST eligibility label (R01-08: NEVER calls Guided/Retry a "Fresh blind attempt"!)
    if (minutesLeft >= 15) {
      const freshPick = this.selectFreshTask({ targetBand: profile.practice_band });
      if (freshPick.problem) {
        items.push({
          id: `item_${crypto.randomBytes(4).toString('hex')}`,
          kind: 'practice',
          status: 'pending',
          problemId: freshPick.problem.id,
          title: `${freshPick.eligibilityLabel} · ${freshPick.problem.platform} ${freshPick.problem.externalId}`,
          eligibilityLabel: freshPick.eligibilityLabel,
          estimatedMinutes: Math.min(minutesLeft, Math.max(20, budget.independent)),
          reason: freshPick.reason,
          evidenceTarget: freshPick.recycledRetry
            ? 'Explicitly labeled retry for fluency only (not counted as fresh evidence).'
            : 'Start timer, solve unaided without tags, and log hypothesis, timing, and invariant.',
          widened: freshPick.widened,
          recycledRetry: freshPick.recycledRetry
        });
      }
    }

    const rationale = rationaleParts.join(' ') || `Calibrated ${mode} session (${budget.total} min) for Stage ${profile.stage_override || profile.starting_stage}, CF ${profile.practice_band} band.`;
    const now = this.nowIso();
    this.storage.db.prepare(
      `INSERT INTO daily_plans (plan_date, session_mode, budget_minutes, items_json, rationale, status, created_at, updated_at)
       VALUES (?, ?, ?, ?, ?, 'active', ?, ?)
       ON CONFLICT(plan_date) DO UPDATE SET
         session_mode = excluded.session_mode,
         budget_minutes = excluded.budget_minutes,
         items_json = excluded.items_json,
         rationale = excluded.rationale,
         updated_at = excluded.updated_at`
    ).run(dateStr, mode, budget.total, JSON.stringify(items), rationale, now, now);

    return {
      planDate: dateStr,
      sessionMode: mode,
      budgetMinutes: budget.total,
      budgetBreakdown: budget,
      status: 'active',
      rationale,
      items,
      weeklyPlan: this.buildFirstWeekPreview(dateStr, profile, budget.total)
    };
  }

  /**
   * R01-08: Reconcile ONLY affected items in Today's plan after attempts, imports, reservations, or placement!
   */
  reconcileTodayPlan({ affectedProblemId = null, reason = '', forceRebuild = false } = {}) {
    const dateStr = this.todayKey();
    const profile = this.storage.getProfile();
    const mode = SESSION_BUDGETS[profile.session_mode] ? profile.session_mode : 'standard';

    if (forceRebuild) {
      return this.getTodayPlan({ sessionMode: mode, dateStr, regenerate: true });
    }

    const existing = this.storage.db.prepare('SELECT * FROM daily_plans WHERE plan_date = ? AND session_mode = ?').get(dateStr, mode);
    if (!existing) return null;

    const items = safeJsonParse(existing.items_json, []);
    let changed = false;

    for (let i = 0; i < items.length; i++) {
      const item = items[i];
      if (!affectedProblemId || item.problemId !== affectedProblemId) continue;

      const attempted = this.storage.db.prepare('SELECT verdict FROM attempts WHERE problem_id = ? ORDER BY id DESC LIMIT 1').get(affectedProblemId);
      const reservedElsewhere = this.storage.db.prepare(`SELECT reservation_type FROM reservations WHERE problem_id = ? AND status = 'active'`).get(affectedProblemId);

      if (attempted && item.kind === 'practice') {
        item.status = 'completed';
        item.eligibilityLabel = `Completed (${attempted.verdict})`;
        item.title = `Completed (${attempted.verdict}) · ${affectedProblemId}`;
        changed = true;
      } else if (reservedElsewhere || this.storage.db.prepare('SELECT id FROM judge_imports WHERE problem_id = ? LIMIT 1').get(affectedProblemId)) {
        // Replace with another genuinely fresh candidate without disturbing other items!
        const replacement = this.selectFreshTask({ targetBand: profile.practice_band });
        if (replacement.problem && replacement.problem.id !== affectedProblemId) {
          items[i] = {
            ...item,
            problemId: replacement.problem.id,
            title: `${replacement.eligibilityLabel} · ${replacement.problem.platform} ${replacement.problem.externalId}`,
            eligibilityLabel: replacement.eligibilityLabel,
            reason: `Replaced ${affectedProblemId} (${reason || 'no longer unseen'}). ${replacement.reason}`,
            widened: replacement.widened,
            recycledRetry: replacement.recycledRetry
          };
          changed = true;
        }
      }
    }

    if (changed) {
      this.storage.db.prepare('UPDATE daily_plans SET items_json = ?, updated_at = ? WHERE plan_date = ?').run(
        JSON.stringify(items), this.nowIso(), dateStr
      );
    }
    return items;
  }

  updateTodayItem(itemId, action) {
    const dateStr = this.todayKey();
    const profile = this.storage.getProfile();
    const mode = SESSION_BUDGETS[profile.session_mode] ? profile.session_mode : 'standard';
    const existing = this.storage.db.prepare('SELECT * FROM daily_plans WHERE plan_date = ? AND session_mode = ?').get(dateStr, mode);
    if (!existing) throw new Error('No active Today plan found.');
    const items = safeJsonParse(existing.items_json, []);
    const idx = items.findIndex((x) => x.id === itemId);
    if (idx === -1) throw new Error(`Plan item "${itemId}" not found.`);

    if (action === 'defer') {
      items[idx].status = 'deferred';
    } else if (action === 'complete') {
      items[idx].status = 'completed';
    } else if (action === 'replace' && items[idx].kind === 'practice') {
      const exclude = items[idx].problemId;
      const replacement = this.selectFreshTask({ targetBand: profile.practice_band, excludeIds: new Set([exclude]) });
      if (replacement.problem) {
        items[idx] = {
          ...items[idx],
          status: 'pending',
          problemId: replacement.problem.id,
          title: `${replacement.eligibilityLabel} · ${replacement.problem.platform} ${replacement.problem.externalId}`,
          eligibilityLabel: replacement.eligibilityLabel,
          reason: `Replaced by learner request. ${replacement.reason}`,
          widened: replacement.widened,
          recycledRetry: replacement.recycledRetry
        };
      }
    }

    this.storage.db.prepare('UPDATE daily_plans SET items_json = ?, updated_at = ? WHERE plan_date = ?').run(
      JSON.stringify(items), this.nowIso(), dateStr
    );
    return this.getTodayPlan({ sessionMode: mode, dateStr });
  }

  buildFirstWeekPreview(startDateKey, profile, dailyMinutes) {
    const csesNeglected = this.findNextNeglectedCsesTask();
    return WEEKLY_CADENCE_TEMPLATE.map((slot) => ({
      date: addCalendarDays(startDateKey, slot.dayOffset),
      track: slot.track,
      budgetMinutes: dailyMinutes,
      focus: slot.track === 'CSES Coverage' && csesNeglected
        ? `CSES ${csesNeglected.section}: try ${csesNeglected.problemId}`
        : slot.focus
    }));
  }

  findNextNeglectedCsesTask() {
    const exposed = this.getExposedProblemIds();
    for (const [secName, ids] of Object.entries(this.catalog.csesSections)) {
      const next = ids.find((id) => !exposed.has(id));
      if (next) return { section: secName, problemId: next };
    }
    return null;
  }

  /**
   * R01-09: Checks ALL earlier-stage prerequisites (never skips earlier stages) and removes hardcoded B08 fallback!
   */
  selectNextModule(profile) {
    const activeStage = profile.stage_override || profile.starting_stage || 'A';
    const progressRows = new Map(this.storage.db.prepare('SELECT * FROM module_progress').all().map((r) => [r.module_id, r]));

    const repair = this.catalog.modules.find((m) => progressRows.get(m.id)?.status === 'due_for_repair');
    if (repair) {
      return { module: repair, isAuthored: Boolean(AUTHORED_MODULES[repair.id]), reason: 'Scheduled repair after an incomplete exam or missed review.' };
    }

    const stageModules = this.catalog.modules.filter((m) => m.stage === activeStage);
    for (const mod of stageModules) {
      const st = progressRows.get(mod.id)?.status || 'not_started';
      if (st === 'applied' || st === 'retained') continue;
      // Check ALL prerequisites across ALL stages if this is Stage A or if a direct authored prereq is missing
      for (const preId of mod.prerequisites) {
        const preSt = progressRows.get(preId)?.status || 'not_started';
        if (preSt !== 'applied' && preSt !== 'retained') {
          const preMod = this.catalog.modulesById.get(preId);
          // For placed advanced learners (manual/calibrated Stage > A), only block on same-stage prereqs unless repair flagged
          const shouldRequire = activeStage === 'A' || preMod.stage === activeStage;
          if (preMod && shouldRequire) {
            return {
              module: preMod,
              isAuthored: Boolean(AUTHORED_MODULES[preMod.id]),
              reason: `Earliest unmet prerequisite (${preId}) required before ${mod.id}.`
            };
          }
        }
      }
      return {
        module: mod,
        isAuthored: Boolean(AUTHORED_MODULES[mod.id]),
        reason: AUTHORED_MODULES[mod.id]
          ? `Next authored module in Stage ${activeStage} (${humanizeModuleStatus(st)}).`
          : `Next Stage ${activeStage} guided study route (specification + curated sources).`
      };
    }

    // Next unapplied module in any subsequent stage (never hardcoded to B08!)
    const nextAny = this.catalog.modules.find((m) => {
      const st = progressRows.get(m.id)?.status || 'not_started';
      return m.stage > activeStage && st !== 'applied' && st !== 'retained';
    });
    if (nextAny) {
      return {
        module: nextAny,
        isAuthored: Boolean(AUTHORED_MODULES[nextAny.id]),
        reason: `Stage ${activeStage} modules complete — advancing to ${nextAny.id}.`
      };
    }
    return null;
  }

  /**
   * R01-06 & R01-08: True 2 fluency (-100) / 6 band (0) / 2 stretch (+100) selector using actual task difficulties,
   * preferring true Blind/Independent candidates over Guided ones and deriving honest labels!
   */
  selectFreshTask({ targetBand = 800, preferDifferentPlatform = true, excludeIds = new Set() } = {}) {
    const exposed = this.getExposedProblemIds();
    for (const id of excludeIds) exposed.add(id);

    const lastChange = this.storage.db.prepare('SELECT created_at FROM band_history ORDER BY id DESC LIMIT 1').get();
    const sinceIso = lastChange?.created_at || '1970-01-01T00:00:00.000Z';
    const blockAttempts = this.storage.db.prepare(
      `SELECT problem_id, platform, actual_difficulty FROM attempts WHERE is_fresh = 1 AND created_at > ? ORDER BY id DESC`
    ).all(sinceIso);

    const lastPlatform = blockAttempts[0]?.platform || null;
    const blockPos = blockAttempts.length % 10;
    const blockSlice = blockAttempts.slice(0, blockPos);
    const fluencyCount = blockSlice.filter((a) => a.actual_difficulty && a.actual_difficulty < targetBand).length;
    const stretchCount = blockSlice.filter((a) => a.actual_difficulty && a.actual_difficulty > targetBand).length;

    let desiredOffset = 0;
    let bucketLabel = 'at-band';
    if (fluencyCount < 2 && targetBand > 800 && (blockPos === 1 || blockPos === 6)) {
      desiredOffset = -100;
      bucketLabel = 'fluency (-100)';
    } else if (stretchCount < 2 && targetBand < 2600 && (blockPos === 4 || blockPos === 8)) {
      desiredOffset = 100;
      bucketLabel = 'stretch (+100)';
    }

    const desiredBand = Math.max(800, Math.min(2600, targetBand + desiredOffset));
    const exposedGroups = this.getExposedGroupKeys(exposed);

    // Draw from the 7,966-task blind CF pool (or fallback 604) first when Codeforces is preferred/available!
    if (!preferDifferentPlatform || lastPlatform !== 'Codeforces') {
      const cfPicks = this.catalog.drawCfCandidates({
        targetBand: desiredBand,
        count: 1,
        excludeIds: exposed,
        excludeGroupKeys: exposedGroups,
        blindFirst: true
      });
      if (cfPicks.length > 0) {
        const pick = cfPicks[0];
        const widened = pick.rating !== desiredBand;
        const eligibilityLabel = pick.isBlindPool
          ? 'Fresh blind attempt'
          : pick.role === 'Guided'
            ? 'Guided practice candidate'
            : 'Fresh independent attempt';
        return {
          problem: pick,
          widened,
          recycledRetry: false,
          eligibilityLabel,
          reason: widened
            ? `Pool at CF ${desiredBand} (${bucketLabel}) depleted; widened to CF ${pick.rating}.`
            : `${eligibilityLabel} (${bucketLabel}) at CF ${pick.rating} with tags hidden.`
        };
      }
    }

    const unseen = this.catalog.problems.filter((p) => !exposed.has(p.id) && !exposedGroups.has(p.groupKey));
    const targetStage = ratingToStage(targetBand);
    const crossPlatform = unseen.filter((p) => p.stage === targetStage && (!preferDifferentPlatform || p.platform !== lastPlatform));
    if (crossPlatform.length > 0) {
      return {
        problem: crossPlatform[0],
        widened: false,
        recycledRetry: false,
        eligibilityLabel: 'Fresh unseen task',
        reason: `Fresh unseen ${crossPlatform[0].platform} task in Stage ${targetStage} (platform rotated).`
      };
    }

    // Fallback to full 7,966 CF pool even if lastPlatform was Codeforces
    const cfAny = this.catalog.drawCfCandidates({
      targetBand: desiredBand,
      count: 1,
      excludeIds: exposed,
      excludeGroupKeys: exposedGroups,
      blindFirst: true
    });
    if (cfAny.length > 0) {
      const pick = cfAny[0];
      return {
        problem: pick,
        widened: pick.rating !== desiredBand,
        recycledRetry: false,
        eligibilityLabel: pick.isBlindPool ? 'Fresh blind attempt' : 'Fresh independent attempt',
        reason: `Fresh unseen blind candidate at CF ${pick.rating} with tags hidden.`
      };
    }

    if (unseen.length > 0) {
      return {
        problem: unseen[0],
        widened: true,
        recycledRetry: false,
        eligibilityLabel: 'Fresh unseen task (widened)',
        reason: `Target band pool exhausted; widened to next unseen task ${unseen[0].id}.`
      };
    }

    return {
      problem: this.catalog.problems[0],
      widened: true,
      recycledRetry: true,
      eligibilityLabel: 'Explicit Retry (Pool Exhausted)',
      reason: 'All available unseen tasks have prior exposure — explicitly labeled RETRY (not counted as fresh evidence).'
    };
  }

  // ==================== MODULE POOL SUFFICIENCY & HONEST GATES (R01-03) ====================

  getModulePoolSufficiency(moduleId) {
    const mod = this.catalog.modulesById.get(moduleId);
    if (!mod) return null;
    const authored = AUTHORED_MODULES[moduleId] || null;
    const exposed = this.getExposedProblemIds();

    const mapped = (mod.practiceIds || []).map((id) => this.catalog.problemsById.get(id)).filter(Boolean);
    const guidedExposed = mapped.filter((p) => p.exposedByCurriculum || exposed.has(p.id));
    const freshMapped = mapped.filter((p) => !p.exposedByCurriculum && !exposed.has(p.id));
    const hasLabRoute = Boolean(mod.practicalLab || authored?.labRequirements);

    // Check reserved external unseen candidates for this skill
    const reservedForSkill = this.storage.db.prepare(
      `SELECT problem_id FROM reservations WHERE module_id = ? AND status = 'active'`
    ).all(moduleId).map((r) => r.problem_id);

    const independentAvailable = freshMapped.length + reservedForSkill.length;
    const shortage = (!hasLabRoute && independentAvailable < 3)
      ? `Mapped fresh pool has ${freshMapped.length} unseen task(s) (${guidedExposed.length} guided/exposed). Reserve fresh unseen tasks from the catalog for 2 independent solves + 1 delayed 7-day transfer.`
      : null;

    return {
      moduleId,
      hasLabRoute,
      mappedTotal: mapped.length,
      guidedOrExposedCount: guidedExposed.length,
      freshMappedCount: freshMapped.length,
      reservedForSkill,
      sufficientMappedPool: hasLabRoute || independentAvailable >= 3,
      shortage
    };
  }

  /**
   * Reserve unseen tasks that practice the module's own skill. May return fewer than asked:
   * an unrelated task of the right rating is never used as a stand-in.
   */
  reserveModuleTransferTasks(moduleId, count = 3) {
    const mod = this.catalog.modulesById.get(moduleId);
    if (!mod) throw new Error(`Unknown module "${moduleId}".`);
    const exposed = this.getExposedProblemIds();
    const seenGroups = this.getExposedGroupKeys(exposed);
    const learnIds = this.learnTasks(moduleId);
    const pool = learnIds.length > 0
      ? learnIds.map((id) => this.catalog.getProblem(id)).filter((p) => p && !p.isInteractive)
      : this.catalog.drawCfCandidates({
        targetBand: stageToDefaultBand(mod.stage),
        count: 400,
        excludeIds: exposed,
        excludeGroupKeys: seenGroups,
        blindFirst: true
      }).filter((p) => (p.tags || []).includes(mod.cfDiscoveryTag));

    const picked = [];
    for (const p of pool) {
      if (picked.length >= count) break;
      const key = this.catalog.resolveGroupKey(p.id);
      if (exposed.has(p.id) || seenGroups.has(key)) continue;
      seenGroups.add(key);
      picked.push(p);
      this.reserveProblem(p.id, 'module_assessment', `mod:${moduleId}`, moduleId);
    }
    return picked.map((p) => sanitizeProblemForView(p, { spoilerFree: true, hideBlindTitle: true }));
  }

  recomputeModuleGate(moduleId) {
    if (!this.catalog.modulesById.has(moduleId)) return null;
    const { progress: existing, solvedCount, labCount, examPassed, appliedAt, retentionCount } = this.moduleEvidence(moduleId);

    let status = existing?.status || 'not_started';
    if (existing) {
      if (appliedAt && retentionCount >= 1) {
        status = 'retained';
      } else if (appliedAt) {
        status = 'applied';
      } else if (existing.exam_score !== null && !examPassed) {
        status = 'due_for_repair';
      } else if (existing.reading_step > 1 || existing.readiness_passed || existing.trace_verified || existing.code_submitted || examPassed || solvedCount > 0 || labCount > 0) {
        status = 'learning';
      } else {
        status = 'not_started';
      }
      this.storage.db.prepare('UPDATE module_progress SET status = ?, updated_at = ? WHERE module_id = ?').run(status, this.nowIso(), moduleId);
    }

    return {
      moduleId,
      status,
      statusLabel: humanizeModuleStatus(status),
      freshIndepCount: solvedCount,
      distinctLabsCount: labCount,
      delayedTransferCount: retentionCount,
      examPassed
    };
  }

  recomputeAllModuleGates() {
    const rows = this.storage.db.prepare('SELECT module_id FROM module_progress').all();
    return rows.map((r) => this.recomputeModuleGate(r.module_id));
  }

  // ==================== CONTEST ROOM (R01-05, R01-12) ====================

  listArchiveFixtures(filters = {}) {
    if (this.catalog.hasFullLibrary) {
      const res = this.catalog.queryArchivedContests(filters);
      return res.contests;
    }
    return ARCHIVED_CONTEST_FIXTURES.map((f) => ({
      key: f.key,
      title: f.title,
      platform: f.platform,
      durationMin: f.durationMin,
      scoringRule: f.scoringRule,
      taskCount: f.problemIds.length,
      note: f.note
    }));
  }

  createContest({ title, kind = 'custom_drill', archiveKey = null, durationMin = 90, problemIds = null, autoSelectCount = 3, band = null }) {
    const now = this.nowIso();
    if (!['archived_replay', 'custom_drill'].includes(kind)) {
      throw new Error('Contest kind must be "archived_replay" or "custom_drill".');
    }

    const id = `cnt_${crypto.randomBytes(6).toString('hex')}`;
    let chosenIds = [];
    let finalTitle = title;
    let finalDuration = Math.max(10, Number(durationMin || 90));
    let scoringRule = 'icpc_20m_penalty';

    if (kind === 'archived_replay') {
      // Lookup across all 9,339+ real archived official contests in catalog.db (plus 3 mini fixtures)!
      const fixture = (archiveKey && this.catalog.getArchivedContest(archiveKey))
        || ARCHIVED_CONTEST_FIXTURES.find((f) => f.key === archiveKey);
      if (!fixture) {
        throw new Error(
          `Archived Official Replay requires selecting a verified single-contest archive (e.g. cf:2067, atcoder:abc350, lc:weekly-contest-532, or cf_round_4_mini). Use Custom Local Drill for mixed sets.`
        );
      }
      chosenIds = [...fixture.problemIds];
      finalTitle = title || fixture.title;
      finalDuration = fixture.durationMin;
      scoringRule = fixture.scoringRule;
    } else {
      const profile = this.storage.getProfile();
      const targetBand = band || profile.practice_band || 1000;
      if (Array.isArray(problemIds) && problemIds.length > 0) {
        for (const pid of problemIds) {
          if (!this.catalog.hasProblem(pid)) throw new Error(`Unknown problem "${pid}" in drill setup.`);
          chosenIds.push(pid);
        }
      } else {
        const exposed = this.getExposedProblemIds();
        const exposedGroups = this.getExposedGroupKeys(exposed);
        const count = Math.max(1, Math.min(8, Number(autoSelectCount || 3)));
        const picked = this.catalog.drawCfCandidates({
          targetBand,
          count,
          excludeIds: exposed,
          excludeGroupKeys: exposedGroups,
          blindFirst: true
        });
        chosenIds = picked.map((p) => p.id);
        if (chosenIds.length === 0) throw new Error('No unseen problems available for custom drill creation.');
      }
      finalTitle = title || `Custom Local Drill · CF ${targetBand}`;
    }

    for (const pid of chosenIds) {
      this.reserveProblem(pid, 'contest', id);
    }

    this.storage.db.prepare(
      `INSERT INTO contests (id, title, kind, archive_key, scoring_rule, duration_min, problem_ids_json, status, created_at)
       VALUES (?, ?, ?, ?, ?, ?, ?, 'setup', ?)`
    ).run(id, finalTitle, kind, archiveKey || null, scoringRule, finalDuration, JSON.stringify(chosenIds), now);

    return this.getContestState(id);
  }

  startContest(contestId) {
    const nowDate = this.nowFn();
    const now = nowDate.toISOString();
    const row = this.storage.db.prepare('SELECT * FROM contests WHERE id = ?').get(contestId);
    if (!row) throw new Error(`Contest "${contestId}" not found.`);
    if (row.status !== 'setup') return this.getContestState(contestId);

    const expiresAt = new Date(nowDate.getTime() + row.duration_min * 60 * 1000).toISOString();
    this.storage.db.prepare(
      `UPDATE contests SET status = 'running', started_at = ?, expires_at = ?, last_monotonic_check_at = ? WHERE id = ?`
    ).run(now, expiresAt, now, contestId);

    this.storage.logAudit('contest', contestId, 'start', { startedAt: now, expiresAt }, now);
    return this.getContestState(contestId);
  }

  checkContestClock(row) {
    if (!row || row.status !== 'running') return row;
    const nowIso = this.nowIso();

    if (row.last_monotonic_check_at && nowIso < row.last_monotonic_check_at) {
      const note = `Local clock moved backward from ${row.last_monotonic_check_at} to ${nowIso}; contest requires timing review.`;
      this.storage.db.prepare(`UPDATE contests SET clock_anomaly = 1, clock_anomaly_note = ? WHERE id = ?`).run(note, row.id);
      row.clock_anomaly = 1;
      row.clock_anomaly_note = note;
    } else {
      this.storage.db.prepare(`UPDATE contests SET last_monotonic_check_at = ? WHERE id = ?`).run(nowIso, row.id);
      row.last_monotonic_check_at = nowIso;
    }

    if (row.expires_at && nowIso >= row.expires_at) {
      return this.freezeContestInternal(row, row.expires_at);
    }
    return row;
  }

  freezeContestInternal(row, frozenAtIso = this.nowIso()) {
    if (row.status === 'frozen' || row.status === 'postmortem_done') return row;
    const problemIds = safeJsonParse(row.problem_ids_json, []);
    const attempts = this.storage.db.prepare(
      `SELECT * FROM attempts WHERE contest_id = ? AND is_upsolve = 0 AND created_at <= ? ORDER BY created_at ASC`
    ).all(row.id, row.expires_at || frozenAtIso);

    const penaltyPerWrong = (row.scoring_rule === 'atcoder_5m_penalty' || row.scoring_rule === 'leetcode_5m_penalty') ? 5 : 20;
    const startMs = row.started_at ? new Date(row.started_at).getTime() : new Date(frozenAtIso).getTime();

    const tasks = problemIds.map((pid, idx) => {
      const taskAttempts = attempts.filter((a) => a.problem_id === pid);
      const firstAc = taskAttempts.find((a) => a.verdict === 'AC');
      const wrongBeforeAc = firstAc
        ? taskAttempts.filter((a) => a.id < firstAc.id && a.verdict !== 'AC').length
        : taskAttempts.filter((a) => a.verdict !== 'AC').length;
      const solveMin = firstAc ? Math.max(0, Math.round((new Date(firstAc.created_at).getTime() - startMs) / 60000)) : null;
      return {
        slot: String.fromCharCode(65 + idx),
        problemId: pid,
        solved: Boolean(firstAc),
        solveMinutes: solveMin,
        wrongSubmissions: wrongBeforeAc,
        penaltyMinutes: firstAc ? solveMin + wrongBeforeAc * penaltyPerWrong : 0
      };
    });

    const solvedCount = tasks.filter((t) => t.solved).length;
    const totalPenalty = tasks.reduce((acc, t) => acc + t.penaltyMinutes, 0);
    const frozenBoard = {
      frozenAt: frozenAtIso,
      kind: row.kind,
      scoreboardLabel: row.kind === 'archived_replay'
        ? 'Frozen Archived Replay Snapshot'
        : 'Frozen Custom Local Drill Result (Practice Scoring)',
      scoringRule: row.scoring_rule,
      penaltyPerWrongMin: penaltyPerWrong,
      solvedCount,
      totalTasks: tasks.length,
      totalPenalty,
      tasks
    };

    this.storage.db.prepare(
      `UPDATE contests SET status = 'frozen', frozen_at = ?, frozen_scoreboard_json = ? WHERE id = ?`
    ).run(frozenAtIso, JSON.stringify(frozenBoard), row.id);

    this.storage.logAudit('contest', row.id, 'freeze', { solvedCount, totalPenalty, frozenAt: frozenAtIso }, frozenAtIso);
    return this.storage.db.prepare('SELECT * FROM contests WHERE id = ?').get(row.id);
  }

  freezeContest(contestId) {
    const row = this.storage.db.prepare('SELECT * FROM contests WHERE id = ?').get(contestId);
    if (!row) throw new Error(`Contest "${contestId}" not found.`);
    this.freezeContestInternal(row, this.nowIso());
    return this.getContestState(contestId);
  }

  logContestSwitch(contestId, { fromSlot, toSlot, minutesWithoutInference = 10, reason = '' }) {
    const now = this.nowIso();
    const row = this.storage.db.prepare('SELECT * FROM contests WHERE id = ?').get(contestId);
    if (!row) throw new Error(`Contest "${contestId}" not found.`);
    const switches = safeJsonParse(row.switch_log_json, []);
    switches.push({ fromSlot, toSlot, minutesWithoutInference, reason, timestamp: now });
    this.storage.db.prepare('UPDATE contests SET switch_log_json = ? WHERE id = ?').run(JSON.stringify(switches), contestId);
    return switches;
  }

  saveContestPostmortem(contestId, { firstReachableMiss = '', missedRankings = [], keyTakeaway = '', scheduleBlindRedo = true }) {
    const now = this.nowIso();
    const todayLocal = this.todayKey();
    const row = this.storage.db.prepare('SELECT * FROM contests WHERE id = ?').get(contestId);
    if (!row) throw new Error(`Contest "${contestId}" not found.`);
    if (row.status === 'running') this.freezeContestInternal(row, now);

    const postmortem = { firstReachableMiss, missedRankings, keyTakeaway, savedAt: now };
    this.storage.db.prepare(`UPDATE contests SET status = 'postmortem_done', postmortem_json = ? WHERE id = ?`).run(JSON.stringify(postmortem), contestId);

    if (scheduleBlindRedo && firstReachableMiss && this.catalog.hasProblem(firstReachableMiss)) {
      const prob = this.catalog.getProblem(firstReachableMiss);
      const dueDate = addCalendarDays(todayLocal, 2);
      this.storage.db.prepare(
        `INSERT INTO reviews (problem_id, module_id, schedule_type, interval_index, interval_days, due_date, anchor_date, status, reconstruct_prompt, created_at)
         VALUES (?, ?, 'assisted', 0, 2, ?, ?, 'pending', ?, ?)`
      ).run(prob.id, prob.home || null, dueDate, todayLocal, `Upsolve & blind redo first reachable miss (${prob.id}) from ${row.title}.`, now);
    }

    return this.getContestState(contestId);
  }

  getContestState(contestId) {
    let row = this.storage.db.prepare('SELECT * FROM contests WHERE id = ?').get(contestId);
    if (!row) throw new Error(`Contest "${contestId}" not found.`);
    row = this.checkContestClock(row);

    const problemIds = safeJsonParse(row.problem_ids_json, []);
    const isSetup = row.status === 'setup';
    const isRunning = row.status === 'running';
    const remainingSec = isRunning && row.expires_at
      ? Math.max(0, Math.floor((new Date(row.expires_at).getTime() - this.nowFn().getTime()) / 1000))
      : 0;

    // R01-12: Conceal tasks completely during setup (no titles, no URLs, no log buttons before Start)!
    const tasks = problemIds.map((pid, idx) => {
      const slot = String.fromCharCode(65 + idx);
      if (isSetup) {
        return {
          slot,
          concealed: true,
          problem: { id: null, title: `Concealed Task ${slot} (starts when clock begins)`, url: null, spoilersHidden: true },
          contestAttempts: [],
          upsolveAttempts: []
        };
      }
      const prob = this.catalog.getProblem(pid);
      const sanitized = sanitizeProblemForView(prob, { spoilerFree: isRunning, contestActive: isRunning });
      const liveAttempts = this.storage.db.prepare(
        `SELECT id, verdict, created_at, is_upsolve FROM attempts WHERE contest_id = ? AND problem_id = ? ORDER BY created_at ASC`
      ).all(row.id, pid);
      return {
        slot,
        concealed: false,
        problem: sanitized,
        contestAttempts: liveAttempts.filter((a) => a.is_upsolve === 0),
        upsolveAttempts: liveAttempts.filter((a) => a.is_upsolve === 1)
      };
    });

    return {
      id: row.id,
      title: row.title,
      kind: row.kind,
      archiveKey: row.archive_key,
      scoringRule: row.scoring_rule,
      kindLabel: row.kind === 'archived_replay' ? 'Archived Official Replay' : 'Custom Local Drill',
      durationMin: row.duration_min,
      status: row.status,
      fairModeActive: isRunning,
      startedAt: row.started_at,
      expiresAt: row.expires_at,
      frozenAt: row.frozen_at,
      remainingSec,
      clockAnomaly: Boolean(row.clock_anomaly),
      clockAnomalyNote: row.clock_anomaly_note,
      frozenScoreboard: safeJsonParse(row.frozen_scoreboard_json, null),
      switchLog: safeJsonParse(row.switch_log_json, []),
      postmortem: safeJsonParse(row.postmortem_json, null),
      tasks
    };
  }

  listContests() {
    const rows = this.storage.db.prepare('SELECT id FROM contests ORDER BY created_at DESC').all();
    return rows.map((r) => this.getContestState(r.id));
  }

  // ==================== IDEMPOTENT PERSISTENT TIMERS (R01-11) ====================

  startTimer(scopeType, scopeId, targetSec = 2700) {
    const now = this.nowIso();
    const id = `${scopeType}:${scopeId}`;
    const existing = this.storage.db.prepare('SELECT * FROM active_timers WHERE id = ?').get(id);

    // R01-11: Strictly IDEMPOTENT! If already running, NEVER reset started_at or accumulated_sec!
    if (existing && existing.status === 'running') {
      return this.getTimer(scopeType, scopeId);
    }

    if (existing && existing.status === 'paused') {
      // Resume from paused accumulated_sec (paused interval excluded!)
      this.storage.db.prepare(
        `UPDATE active_timers SET started_at = ?, paused_at = NULL, status = 'running', updated_at = ? WHERE id = ?`
      ).run(now, now, id);
      return this.getTimer(scopeType, scopeId);
    }

    this.storage.db.prepare(
      `INSERT INTO active_timers (id, scope_type, scope_id, started_at, paused_at, accumulated_sec, target_sec, status, updated_at)
       VALUES (?, ?, ?, ?, NULL, 0, ?, 'running', ?)`
    ).run(id, scopeType, scopeId, now, targetSec, now);
    return this.getTimer(scopeType, scopeId);
  }

  pauseTimer(scopeType, scopeId) {
    const nowDate = this.nowFn();
    const now = nowDate.toISOString();
    const id = `${scopeType}:${scopeId}`;
    const row = this.storage.db.prepare('SELECT * FROM active_timers WHERE id = ?').get(id);
    if (!row || row.status !== 'running') return this.getTimer(scopeType, scopeId);
    const delta = Math.max(0, Math.floor((nowDate.getTime() - new Date(row.started_at).getTime()) / 1000));
    this.storage.db.prepare(
      `UPDATE active_timers SET status = 'paused', paused_at = ?, accumulated_sec = ?, updated_at = ? WHERE id = ?`
    ).run(now, row.accumulated_sec + delta, now, id);
    return this.getTimer(scopeType, scopeId);
  }

  getTimer(scopeType, scopeId) {
    const id = `${scopeType}:${scopeId}`;
    const row = this.storage.db.prepare('SELECT * FROM active_timers WHERE id = ?').get(id);
    if (!row) return null;
    let elapsedSec = row.accumulated_sec;
    if (row.status === 'running') {
      elapsedSec += Math.max(0, Math.floor((this.nowFn().getTime() - new Date(row.started_at).getTime()) / 1000));
    }
    return { ...row, elapsedSec };
  }

  stopTimer(scopeType, scopeId) {
    const timer = this.getTimer(scopeType, scopeId);
    const id = `${scopeType}:${scopeId}`;
    this.storage.db.prepare('DELETE FROM active_timers WHERE id = ?').run(id);
    return timer;
  }

  // ==================== SCORECARDS & TRUE §03 STAGE GATES (R01-13, R01-15) ====================

  getProgressReport() {
    const profile = this.storage.getProfile();
    const attempts = this.storage.db.prepare('SELECT * FROM attempts ORDER BY created_at ASC').all();
    const imports = this.storage.db.prepare('SELECT * FROM judge_imports').all();
    // R01-15: Strictly chronological order by rated_at!
    const ratings = this.storage.db.prepare('SELECT * FROM official_ratings ORDER BY rated_at ASC, id ASC').all();
    const modProg = new Map(this.storage.db.prepare('SELECT * FROM module_progress').all().map((r) => [r.module_id, r]));
    const completedPostmortems = this.storage.db.prepare(`SELECT id, title, frozen_at FROM contests WHERE status = 'postmortem_done'`).all();

    const problemStatus = new Map();
    const attemptsByProblem = new Map();
    for (const a of attempts) {
      if (!attemptsByProblem.has(a.problem_id)) attemptsByProblem.set(a.problem_id, []);
      attemptsByProblem.get(a.problem_id).push(a);
    }
    const importedAcSet = new Set(imports.filter((i) => i.verdict === 'AC').map((i) => i.problem_id));

    for (const p of this.catalog.problems) {
      const list = attemptsByProblem.get(p.id) || [];
      let category = 'unknown';
      if (list.some((a) => a.is_independent === 1 && a.verdict === 'AC')) category = 'independent';
      else if (list.some((a) => a.verdict === 'AC')) category = 'assisted';
      else if (importedAcSet.has(p.id)) category = 'imported';
      else if (list.length > 0) category = 'attempted';
      problemStatus.set(p.id, category);
    }

    // Track 1: Codeforces 2200+
    const cfRatings = ratings.filter((r) => r.platform === 'Codeforces' && r.is_rated !== 0);
    const cfCurrent = cfRatings.length > 0 ? cfRatings[cfRatings.length - 1].rating : null;
    const cfPeak = cfRatings.length > 0 ? Math.max(...cfRatings.map((r) => r.rating)) : null;
    const cfLast5Median = median(cfRatings.slice(-5).map((r) => r.rating));

    // Track 2: CSES 400 across 18 sections
    const csesSummary = {
      baselineTotal: this.catalog.inventory.csesCount,
      independent: 0, assisted: 0, imported: 0, attempted: 0, unknown: 0,
      sections: []
    };
    for (const [secName, ids] of Object.entries(this.catalog.csesSections)) {
      const counts = { section: secName, total: ids.length, independent: 0, assisted: 0, imported: 0, attempted: 0, unknown: 0, missingIds: [], assistedIds: [] };
      for (const id of ids) {
        const st = problemStatus.get(id) || 'unknown';
        counts[st]++;
        csesSummary[st]++;
        if (st === 'unknown' || st === 'attempted') counts.missingIds.push(id);
        if (st === 'assisted') counts.assistedIds.push(id);
      }
      csesSummary.sections.push(counts);
    }

    // Track 3: AtCoder Algorithm (R01-15: strict chronological order, valid percentile sample size shown separately!)
    const acRatings = ratings.filter((r) => r.platform === 'AtCoder');
    const acRatedOnly = acRatings.filter((r) => r.is_rated !== 0);
    const acByDiv = { ABC: [], ARC: [], AGC: [] };
    for (const r of acRatings) {
      if (acByDiv[r.division]) acByDiv[r.division].push(r);
    }
    const atcoderSummary = {
      target: profile.atcoder_target,
      currentOfficial: acRatedOnly.length > 0 ? acRatedOnly[acRatedOnly.length - 1].rating : null,
      peakOfficial: acRatedOnly.length > 0 ? Math.max(...acRatedOnly.map((r) => r.rating)) : null,
      sampleSize: acRatedOnly.length,
      divisions: Object.fromEntries(
        Object.entries(acByDiv).map(([div, list]) => {
          const withPct = list.filter((x) => x.percentile !== null && x.percentile !== undefined);
          const last10Pcts = withPct.slice(-10).map((x) => x.percentile);
          return [div, {
            totalRounds: list.length,
            percentileSampleSize: last10Pcts.length,
            medianTopPercentLast10: median(last10Pcts),
            meetsTop5: last10Pcts.length >= 10 && median(last10Pcts) <= 5.0
          }];
        })
      ),
      seriesCoverage: Object.fromEntries(
        Object.entries(this.catalog.atcoderSeries).map(([series, ids]) => {
          const c = { total: ids.length, independent: 0, assisted: 0, imported: 0, unknown: 0 };
          for (const id of ids) {
            const st = problemStatus.get(id) || 'unknown';
            if (c[st] !== undefined) c[st]++;
            else c.unknown++;
          }
          return [series, c];
        })
      )
    };

    // Rolling 10-attempt qualifying fresh CF evidence
    const lastBandChange = this.storage.db.prepare('SELECT created_at FROM band_history ORDER BY id DESC LIMIT 1').get();
    const sinceIso = lastBandChange?.created_at || '1970-01-01T00:00:00.000Z';
    const rollingFreshCf = attempts.filter((a) => a.platform === 'Codeforces' && a.band_eligible === 1 && a.created_at > sinceIso);

    // R01-13: True §03 Stage Gates!
    const stageLetters = ['A', 'B', 'C', 'D', 'E', 'F', 'G'];
    const stageGates = this.catalog.stages.map((s, stageIdx) => {
      const upperBand = STAGE_UPPER_BAND[s.id];
      const stageMods = this.catalog.modules.filter((m) => m.stage === s.id);

      // 1. Fresh mixed sample near stage's upper band (within +/-200 of upperBand or stage-mapped problems)
      const stageFreshAttempts = attempts.filter((a) => {
        if (a.is_fresh !== 1 || a.is_timed !== 1 || a.is_upsolve === 1 || a.verification_source === 'imported_judge') return false;
        const p = this.catalog.getProblem(a.problem_id);
        const matchesBand = a.actual_difficulty && Math.abs(a.actual_difficulty - upperBand) <= 200;
        const matchesStage = p?.stage === s.id || (a.skill_module_id && a.skill_module_id[0] === s.id);
        return matchesBand || matchesStage;
      });
      const sample10 = stageFreshAttempts.slice(-10);
      const indepInSample = sample10.filter((a) => a.is_independent === 1);
      const distinctSkills = new Set(indepInSample.map((a) => {
        const p = this.catalog.getProblem(a.problem_id);
        return a.skill_module_id || p?.home || p?.series || a.problem_id;
      }));

      // 2. Stage demonstration: at least one core module exam passed in this stage
      const stageDemosPassed = stageMods.filter((m) => modProg.get(m.id)?.exam_passed === 1).length;

      // 3. Delayed 7+ day retention for critical prerequisites of NEXT stage!
      const nextStageLetter = stageLetters[stageIdx + 1];
      const criticalPrereqs = new Set();
      if (nextStageLetter) {
        for (const nm of this.catalog.modules.filter((m) => m.stage === nextStageLetter)) {
          for (const pre of nm.prerequisites) {
            if (pre[0] === s.id) criticalPrereqs.add(pre);
          }
        }
      }
      const retainedCritical = Array.from(criticalPrereqs).filter((id) => modProg.get(id)?.status === 'retained');
      const missingCritical = Array.from(criticalPrereqs).filter((id) => modProg.get(id)?.status !== 'retained');

      const checks = {
        mixedSample10: sample10.length >= 10,
        sevenIndependent: indepInSample.length >= 7,
        fourDistinctSkills: distinctSkills.size >= 4,
        stageDemonstration: stageDemosPassed >= 1,
        twoReviewedRounds: completedPostmortems.length >= 2,
        delayedCriticalPrereqs: criticalPrereqs.size === 0 || missingCritical.length === 0
      };

      const unmetChecks = [];
      if (!checks.mixedSample10 || !checks.sevenIndependent) {
        unmetChecks.push(`Upper-band mixed set: ${indepInSample.length}/7 independent solves (sample ${sample10.length}/10)`);
      }
      if (!checks.fourDistinctSkills) {
        unmetChecks.push(`Skill breadth: ${distinctSkills.size}/4 distinct skills demonstrated`);
      }
      if (!checks.stageDemonstration) {
        unmetChecks.push('Stage demonstration exam not yet completed');
      }
      if (!checks.twoReviewedRounds) {
        unmetChecks.push(`Reviewed timed rounds: ${completedPostmortems.length}/2 completed`);
      }
      if (!checks.delayedCriticalPrereqs) {
        unmetChecks.push(`Delayed 7-day retention needed for next-stage prerequisites: ${missingCritical.slice(0, 4).join(', ')}`);
      }

      // Identify top 2 repair targets when gate fails
      const repairTargets = missingCritical.slice(0, 2);
      if (repairTargets.length < 2) {
        for (const m of stageMods) {
          if (repairTargets.length >= 2) break;
          const st = modProg.get(m.id)?.status || 'not_started';
          if (st !== 'retained' && !repairTargets.includes(m.id)) repairTargets.push(m.id);
        }
      }

      return {
        stage: s.id,
        name: s.name,
        practiceBand: s.practiceBand,
        upperBand,
        totalModules: stageMods.length,
        appliedModules: stageMods.filter((m) => ['applied', 'retained'].includes(modProg.get(m.id)?.status)).length,
        retainedModules: stageMods.filter((m) => modProg.get(m.id)?.status === 'retained').length,
        sampleCount: sample10.length,
        independentInSample: indepInSample.length,
        distinctSkillsCount: distinctSkills.size,
        reviewedRoundsCount: completedPostmortems.length,
        criticalPrereqsTotal: criticalPrereqs.size,
        criticalPrereqsRetained: retainedCritical.length,
        checks,
        gatePassed: unmetChecks.length === 0,
        unmetChecks,
        repairTargets
      };
    });

    return {
      generatedAt: this.nowIso(),
      profile: {
        displayName: profile.display_name,
        startingStage: profile.stage_override || profile.starting_stage,
        practiceBand: profile.practice_band,
        placementConfidence: profile.placement_confidence
      },
      codeforces: {
        goal: 2200,
        currentOfficial: cfCurrent,
        peakOfficial: cfPeak,
        medianLast5Official: cfLast5Median,
        sampleSize: cfRatings.length,
        practiceBandSeparate: profile.practice_band,
        rolling10Fresh: {
          count: rollingFreshCf.length,
          independent: rollingFreshCf.filter((a) => a.is_independent === 1).length,
          uniqueAccepted: new Set(rollingFreshCf.filter((a) => a.verdict === 'AC').map((a) => a.problem_id)).size
        },
        history: cfRatings
      },
      cses: csesSummary,
      atcoder: atcoderSummary,
      transfer: {
        totalAttempts: attempts.length,
        freshIndependentSolves: attempts.filter((a) => a.is_independent === 1).length,
        assistedSolves: attempts.filter((a) => a.verdict === 'AC' && a.is_independent === 0 && a.verification_source !== 'imported_judge').length,
        importedCoverageOnly: importedAcSet.size,
        delayedTransfers: attempts.filter((a) => a.is_delayed_transfer === 1 && a.is_independent === 1).length,
        errorCauses: countBy(attempts.filter((a) => a.error_cause).map((a) => a.error_cause))
      },
      durability: {
        dbSchemaVersion: 3,
        lastBackupAt: this.storage.getMeta('last_backup_at', 'Never'),
        lastRestoreAt: this.storage.getMeta('last_restore_at', 'Never')
      },
      stageGates,
      bandHistory: this.storage.db.prepare('SELECT * FROM band_history ORDER BY id DESC LIMIT 10').all()
    };
  }
}

function countBy(arr) {
  const out = {};
  for (const x of arr) out[x] = (out[x] || 0) + 1;
  return out;
}

import {
  renderLearn,
  renderLearnArticle,
  renderLearnIndex,
  renderLearnShelf,
  openBookDrawer,
  closeBookDrawer,
  openPracticeStuckDrawer,
  closePracticeStuckDrawer,
  bindLearnLinks,
  cleanupLearnView
} from './learn-ui.js';
import { mountOfflineIde } from './ide-ui.js';

const state = {
  view: 'ladder',
  bootstrap: null,
  ladder: { tab: 'days', phase: null, week: null, q: '', kind: '', blockPhase: 'all', blockQ: '' },
  learnArticleId: null,
  learnSectionId: null,
  learnQuery: '',
  learnLevelFilter: 'all',
  learnDomainFilter: '',
  learnIndexKind: 'constraints',
  learnIndexLevel: 0,
  learnShelfId: null,
  learnCardId: null,
  learnSettings: null,
  learnReturnTo: null,
  activeLessonId: 'B08',
  activeLessonTitle: '',
  lessonAuthorMode: false,
  lessonPredictionUnlocked: {}, // moduleId -> boolean
  lessonOpenExplore: {},        // moduleId -> boolean
  lessonInputs: {},             // moduleId -> exact edited inputs sent on trace verify
  activeProblemId: 'CSES:1620',
  activeProblemTitle: '',
  activeContestId: null,
  pathStageFilter: 'ready',     // 'ready' | 'all' | 'A'..'G'
  libraryFilters: { scope: 'offline', platform: '', stage: '', status: '', difficulty: '', minRating: '', maxRating: '', blindOnly: false, q: '', spoilerFree: true, page: 1 },
  archiveFilters: { platform: '', division: '', q: '', includeExternal: false },
  activeContestStatementId: null,
  traceStep: 0,
  traceData: null,
  placementSession: null,
  previewedRestorePayload: null,
  previewedLegacyPayload: null,
  skipOnboarding: false,
  lastSeenDate: '',
  tickInterval: null,
  bannerClockInterval: null,
  dayRolloverInterval: null,
  toastTimer: null
};

const ASSISTANCE_RANK = { none: 0, hint_1: 1, hint_2: 2, hint_3: 3, editorial: 4, code: 5 };

function esc(value) {
  return String(value ?? '')
    .replaceAll('&', '&amp;')
    .replaceAll('<', '&lt;')
    .replaceAll('>', '&gt;')
    .replaceAll('"', '&quot;')
    .replaceAll("'", '&#39;');
}

function fmtSec(totalSec) {
  const s = Math.max(0, Math.floor(Number(totalSec || 0)));
  const h = Math.floor(s / 3600);
  const m = Math.floor((s % 3600) / 60);
  const r = s % 60;
  return h > 0
    ? `${String(h).padStart(2, '0')}:${String(m).padStart(2, '0')}:${String(r).padStart(2, '0')}`
    : `${String(m).padStart(2, '0')}:${String(r).padStart(2, '0')}`;
}

// R01-20: Single unobtrusive confirmation at a time (never stacks over the page!)
function toast(msg, kind = 'info') {
  const region = document.getElementById('toast-region');
  if (state.toastTimer) clearTimeout(state.toastTimer);
  region.innerHTML = `<div class="toast ${esc(kind)}">${esc(msg)}</div>`;
  state.toastTimer = setTimeout(() => { region.innerHTML = ''; }, 4200);
}

async function api(url, options = {}) {
  const res = await fetch(url, {
    headers: { 'Content-Type': 'application/json', ...(options.headers || {}) },
    ...options
  });
  const data = await res.json().catch(() => ({}));
  if (!res.ok) {
    throw new Error(data.error || `Request failed (${res.status})`);
  }
  return data;
}

function applyAppearance(profile) {
  const scale = Math.max(90, Math.min(140, Number(profile.text_scale || 100))) / 100;
  document.documentElement.style.setProperty('--scale', String(scale));
  document.documentElement.classList.toggle('reduced-motion', Boolean(profile.reduced_motion));
}

function statusPill(status) {
  const map = {
    retained: ['pill-ok', '★ Retained'],
    applied: ['pill-ok', '✓ Applied'],
    learning: ['pill-info', '◐ In progress'],
    due_for_repair: ['pill-danger', '⚠ Needs repair'],
    not_started: ['', '○ Not started'],
    independent: ['pill-ok', '✓ Independent solve'],
    assisted: ['pill-warn', '◑ Assisted solve'],
    imported: ['pill-info', '↓ Imported coverage'],
    attempted: ['pill-danger', '× Attempted'],
    unknown: ['', '○ Unseen']
  };
  const [cls, label] = map[status] || ['', status];
  return `<span class="pill ${cls}">${esc(label)}</span>`;
}

function difficultyPill(p) {
  const tier = String(p?.difficultyTier || 'Medium').toLowerCase();
  const label = p?.difficultyLabel || p?.ratingLabel || 'Medium';
  const cls = ['easy', 'medium', 'hard', 'expert', 'master', 'grandmaster'].includes(tier) ? `diff-${tier}` : '';
  return `<span class="diff-pill ${cls}">${esc(label)}</span>`;
}

function humanizePlacementStatus(s) {
  const map = {
    not_started: 'Not set yet',
    in_progress: 'In progress',
    completed: 'Calibrated',
    manual_override: 'Stage chosen manually',
    deferred_to_a01: 'Started at A01 walkthrough'
  };
  return map[s] || s;
}

function closeMobileNav() {
  const sb = document.getElementById('sidebar-panel');
  const btn = document.getElementById('btn-toggle-nav');
  if (sb) sb.classList.remove('open');
  if (btn) btn.setAttribute('aria-expanded', 'false');
}

async function refreshBootstrap() {
  const data = await api('/api/bootstrap');
  state.bootstrap = data;
  applyAppearance(data.profile);

  // R01-05: Active Fair Mode banner & live clock + hide lesson shortcuts during contest!
  const contestBanner = document.getElementById('contest-lock-banner');
  contestBanner.classList.toggle('hidden', !data.contestActive);
  document.getElementById('sidebar-quick-panel').classList.toggle('hidden', Boolean(data.contestActive));
  if (state.bannerClockInterval) {
    clearInterval(state.bannerClockInterval);
    state.bannerClockInterval = null;
  }
  if (data.contestActive) {
    state.libraryFilters.spoilerFree = true;
    state.lessonAuthorMode = false;
    closeBookDrawer();
    closePracticeStuckDrawer();
    let rem = data.runningContestRemainingSec || 0;
    const clockEl = document.getElementById('banner-clock');
    if (clockEl) clockEl.textContent = fmtSec(rem);
    state.bannerClockInterval = setInterval(() => {
      rem = Math.max(0, rem - 1);
      if (clockEl) clockEl.textContent = fmtSec(rem);
    }, 1000);
  }

  const resumeBanner = document.getElementById('resume-banner');
  if (data.activeTimers && data.activeTimers.length > 0 && !data.contestActive) {
    const t = data.activeTimers[0];
    document.getElementById('resume-banner-text').textContent =
      `Active timer on ${t.scope_id} (${t.status}) — saved locally across restarts.`;
    document.getElementById('resume-banner-btn').onclick = () => {
      state.activeProblemId = t.scope_id;
      navigate('practice');
    };
    resumeBanner.classList.remove('hidden');
  } else {
    resumeBanner.classList.add('hidden');
  }

  const badge = document.getElementById('nav-review-badge');
  badge.textContent = String(data.dueReviewCount || 0);
  badge.classList.toggle('hidden', !data.dueReviewCount || data.contestActive);

  // Hide Setup & Level from the sidebar once completed; reappears after RESET or on a fresh account
  const setupBtn = document.getElementById('nav-setup-btn');
  if (setupBtn) {
    setupBtn.classList.toggle('hidden', Boolean(data.setupHidden));
  }

  // Show live Day N badge on Today nav button (auto-advances Day 1 -> Day 2 -> ...)
  const dayBadge = document.getElementById('nav-day-badge');
  const calDay = data.dayTracker?.calendarDay || 1;
  if (dayBadge) {
    dayBadge.textContent = `D${calDay}`;
    dayBadge.classList.toggle('hidden', Boolean(data.contestActive));
  }
  if (data.dayTracker?.todayDate) {
    state.lastSeenDate = data.dayTracker.todayDate;
  }

  const p = data.profile;
  const acc = data.account || { username: p.display_name, accountCreated: true };
  const initial = (acc.username || p.display_name || 'L').trim().charAt(0).toUpperCase() || 'L';
  const footEl = document.getElementById('sidebar-profile-meta');
  if (footEl) {
    footEl.innerHTML = `
      <div class="account-avatar-sm" aria-hidden="true">${esc(initial)}</div>
      <div style="min-width:0;flex:1">
        <div style="color:var(--champagne);font-weight:700;font-size:0.86rem;white-space:nowrap;overflow:hidden;text-overflow:ellipsis">${esc(acc.username || p.display_name)}</div>
        <div style="font-size:0.74rem;color:var(--text-muted);white-space:nowrap;overflow:hidden;text-overflow:ellipsis">Day ${esc(calDay)} · Stage ${esc(p.stage_override || p.starting_stage)} · CF ${esc(p.practice_band)}</div>
      </div>
      <span style="font-size:0.95rem;color:var(--amber-bright);font-weight:700" aria-hidden="true">›</span>
    `;
    footEl.classList.toggle('active', state.view === 'account');
  }
}

function isLearnViewName(view) {
  return view === 'learn' || view === 'learn-article' || view === 'learn-index' || view === 'learn-shelf';
}

function setActiveNav(view) {
  const isLearn = isLearnViewName(view);
  document.querySelectorAll('.nav-btn').forEach((btn) => {
    btn.classList.toggle(
      'active',
      btn.dataset.view === view || (view === 'lesson' && btn.dataset.view === 'path') || (isLearn && btn.dataset.view === 'learn')
    );
  });
  const footEl = document.getElementById('sidebar-profile-meta');
  if (footEl) footEl.classList.toggle('active', view === 'account');
}

function getLearnCtx() {
  return { api, esc, toast, state, navigate };
}

async function navigate(view, opts = {}) {
  const editor = document.querySelector('#ide-mount-slot');
  if (editor?.closeEditor && !await editor.closeEditor()) return;
  const prevView = state.view;
  closeMobileNav();
  cleanupLearnView();
  if (state.tickInterval) {
    clearInterval(state.tickInterval);
    state.tickInterval = null;
  }
  if (opts.returnTo !== undefined) {
    state.learnReturnTo = opts.returnTo;
  } else if (!isLearnViewName(prevView) && isLearnViewName(view) && !opts.fromSidebarNav) {
    if (prevView === 'practice' && state.activeProblemId) {
      state.learnReturnTo = {
        view: 'practice',
        problemId: state.activeProblemId,
        label: state.activeProblemTitle || state.activeProblemId
      };
    } else if (prevView === 'ladder') {
      state.learnReturnTo = { view: 'ladder', label: '0 → 2600+ Ladder' };
    } else if (prevView === 'today') {
      state.learnReturnTo = { view: 'today', label: 'Today' };
    } else if (prevView === 'lesson' && state.activeLessonId) {
      state.learnReturnTo = {
        view: 'lesson',
        lessonId: state.activeLessonId,
        label: state.activeLessonTitle || `Lesson ${state.activeLessonId}`
      };
    } else if (prevView === 'progress') {
      state.learnReturnTo = { view: 'progress', label: 'Progress & Reviews' };
    }
  } else if (!isLearnViewName(view)) {
    state.learnReturnTo = null;
  }
  state.view = view;
  if (opts.lessonId) state.activeLessonId = opts.lessonId;
  if (opts.problemId) state.activeProblemId = opts.problemId;
  if (opts.contestId) state.activeContestId = opts.contestId;
  if (opts.learnQuery !== undefined) state.learnQuery = opts.learnQuery;
  if (opts.learnArticleId !== undefined) state.learnArticleId = opts.learnArticleId;
  if (opts.learnSectionId !== undefined) state.learnSectionId = opts.learnSectionId;
  if (opts.learnIndexKind !== undefined) state.learnIndexKind = opts.learnIndexKind;
  if (opts.learnIndexLevel !== undefined && opts.learnIndexLevel !== null) state.learnIndexLevel = opts.learnIndexLevel;
  if (opts.learnShelfId !== undefined) state.learnShelfId = opts.learnShelfId;
  if (opts.learnCardId !== undefined) state.learnCardId = opts.learnCardId;

  setActiveNav(view);
  await refreshBootstrap();

  const root = document.getElementById('view-root');
  root.innerHTML = '<div class="fx-skeleton" role="status" aria-label="Loading"><div class="sk sk-hero"></div><div class="sk-row"><div class="sk"></div><div class="sk"></div><div class="sk"></div><div class="sk"></div></div><div class="sk sk-block"></div></div>';
  try {
    if (view === 'ladder') await renderLadder(root);
    else if (view === 'today') await renderToday(root);
    else if (view === 'setup') await renderSetup(root);
    else if (view === 'account') await renderAccount(root);
    else if (view === 'path') await renderPath(root);
    else if (view === 'lesson') await renderLesson(root, state.activeLessonId);
    else if (view === 'learn') await renderLearn(root, getLearnCtx());
    else if (view === 'learn-article') await renderLearnArticle(root, state.learnArticleId, state.learnSectionId, getLearnCtx());
    else if (view === 'learn-index') await renderLearnIndex(root, state.learnIndexKind, state.learnIndexLevel, getLearnCtx());
    else if (view === 'learn-shelf') await renderLearnShelf(root, state.learnShelfId, state.learnCardId, getLearnCtx());
    else if (view === 'library') await renderLibrary(root);
    else if (view === 'practice') await renderPractice(root, state.activeProblemId);
    else if (view === 'contests') await renderContests(root);
    else if (view === 'progress') await renderProgress(root);
    else if (view === 'settings') await renderSettings(root);
  } catch (err) {
    root.innerHTML = `<div class="alert alert-danger"><strong>Action could not be completed:</strong> ${esc(err.message)}</div>`;
  }
  const eventKey = view === 'lesson'
    ? state.activeLessonId
    : view === 'practice'
      ? state.activeProblemId
      : view === 'contests'
        ? state.activeContestId
        : (view === 'learn-article' ? (state.learnSectionId || state.learnArticleId || '') : '');
  document.dispatchEvent(new CustomEvent('summit:view', {
    detail: { view, key: eventKey }
  }));
}

// ==================== 0. ZERO TO 2600+ DAY-BY-DAY LADDER DASHBOARD ====================
function ladderKindBadge(kind) {
  const map = {
    study: ['pill-info', 'Study'],
    contest: ['pill-ok', 'Contest'],
    review: ['pill', 'Review'],
    checkpoint: ['pill-warn', 'Checkpoint'],
    gate: ['pill-ok', '★ Gate Check'],
    rest: ['pill-ok', 'Rest Day']
  };
  const [cls, label] = map[kind] || ['', kind];
  return `<span class="pill ${cls}">${esc(label)}</span>`;
}

function renderLadderRungCard(d, currentDayNum, calendarDayNum = null, learnDayLinks = []) {
  const isCurrent = d.day === currentDayNum;
  const isCalendarToday = calendarDayNum !== null && d.day === calendarDayNum;
  const offlineProbs = (d.matchedProblems || []).filter((p) => p.hasOffline);
  const extProbs = (d.matchedProblems || []).filter((p) => !p.hasOffline);
  const learnChipsHtml = learnDayLinks.length > 0
    ? `<div class="row" style="margin-top:6px;gap:6px">${learnDayLinks.map((lk) => lk.comingSoon
        ? `<span class="learn-chip disabled" aria-disabled="true">◫ ${esc(lk.title)} (coming soon)</span>`
        : `<a class="learn-chip" href="#" data-open-section="${esc(lk.id)}" data-article-id="${esc(lk.articleId || lk.id.split('.')[0])}">◫ Open in Learn: ${esc(lk.title)}</a>`
      ).join('')}</div>`
    : '';
  return `
    <div class="ladder-rung kind-${esc(d.kind)} ${d.completed ? 'done' : ''} ${isCurrent || isCalendarToday ? 'current' : ''}" data-rung-day="${d.day}">
      <div class="row-between">
        <div class="row" style="gap:10px;align-items:flex-start;flex:1;min-width:0">
          <button type="button" class="ladder-check ${d.completed ? 'checked' : ''}" data-toggle-day="${d.day}" data-next-done="${d.completed ? '0' : '1'}" aria-label="${d.completed ? `Mark Day ${d.day} incomplete` : `Complete Day ${d.day}`}">
            ${d.completed ? '✓' : ''}
          </button>
          <div style="min-width:0">
            <div class="row" style="gap:6px">
              <strong style="font-size:1.02rem;color:var(--champagne);letter-spacing:-0.015em">Day ${d.day}</strong>
              <span class="pill">${esc(d.dow)}</span>
              ${ladderKindBadge(d.kind)}
              ${isCalendarToday ? '<span class="pill pill-ok">◎ Today</span>' : ''}
              ${isCurrent ? '<span class="pill pill-warn">▸ Active Rung</span>' : ''}
              ${d.blockStep ? `<span class="pill">${esc(d.blockStep)}</span>` : ''}
            </div>
            <div style="font-weight:700;margin-top:5px;color:var(--text)">${esc(d.blockName || d.title)}</div>
          </div>
        </div>
        <span class="small muted">P${d.phase} · W${d.week}</span>
      </div>

      <div class="rung-detail-grid">
        ${d.learn ? `
          <div class="rung-row">
            <span class="rung-tag">Learn</span>
            <div>
              <div>${esc(d.learn)}</div>
              ${learnChipsHtml}
            </div>
          </div>` : ''}
        ${d.practice ? `
          <div class="rung-row">
            <span class="rung-tag tag-practice">Practice</span>
            <div>
              <div>${esc(d.practice)}</div>
              ${offlineProbs.length > 0 ? `
                <div class="row" style="margin-top:8px;gap:6px">
                  ${offlineProbs.map((p) => `<button type="button" class="prob-chip" data-open-problem="${esc(p.id)}" title="Open offline statement in Practice & Notebook">● ${esc(p.label)}${p.ratingLabel ? ` · ${esc(p.ratingLabel)}` : ''}</button>`).join('')}
                </div>` : ''}
              ${extProbs.length > 0 ? `
                <div class="row" style="margin-top:5px;gap:6px">
                  ${extProbs.map((p) => `<button type="button" class="prob-chip external" data-open-problem="${esc(p.id)}" title="Open notebook (external judge link)">↗ ${esc(p.label)}</button>`).join('')}
                </div>` : ''}
            </div>
          </div>` : ''}
        ${(d.notes || []).map((n) => `
          <div class="rung-row">
            <span class="rung-tag tag-note">${d.kind === 'gate' ? 'Gate' : d.kind === 'contest' ? 'Contest' : d.kind === 'rest' ? 'Rest' : 'Task'}</span>
            <div>${esc(n)}</div>
          </div>`).join('')}
        ${(d.reviews || []).map((r) => `
          <div class="rung-row">
            <span class="rung-tag tag-review">Review ${r.step ? esc(r.step) : ''}</span>
            <div>${r.block ? `<strong>${esc(r.block)}</strong> — ` : ''}${esc(r.text)}</div>
          </div>`).join('')}
      </div>
    </div>
  `;
}

async function renderLadder(root) {
  const ov = await api('/api/ladder/overview');
  const L = state.ladder;

  // Initialize selected phase & week from active rung (Day 1 -> Phase 0, Week 1 on first launch!)
  if (L.phase === null || !ov.phases.some((p) => p.phase === L.phase)) {
    L.phase = ov.currentPhase;
  }
  const phaseWeeks = ov.weeks.filter((w) => w.phase === L.phase);
  if (L.week === null || !phaseWeeks.some((w) => w.week === L.week)) {
    L.week = (L.phase === ov.currentPhase && phaseWeeks.some((w) => w.week === ov.currentWeek))
      ? ov.currentWeek
      : (phaseWeeks[0]?.week || 1);
  }

  const selPhase = ov.phases.find((p) => p.phase === L.phase) || ov.phases[0];
  const selWeek = phaseWeeks.find((w) => w.week === L.week) || phaseWeeks[0];

  // Fetch days for selected week OR global search
  let daysPayload = { total: 0, days: [] };
  let ladderLearnMap = {};
  if (L.tab === 'days') {
    const qs = new URLSearchParams();
    if (L.q.trim()) {
      qs.set('q', L.q.trim());
      if (L.kind) qs.set('kind', L.kind);
      qs.set('limit', '60');
    } else if (L.kind) {
      qs.set('phase', String(L.phase));
      qs.set('kind', L.kind);
      qs.set('limit', '80');
    } else {
      qs.set('week', String(selWeek.week));
    }
    daysPayload = await api(`/api/ladder/days?${qs}`);
    if (!ov.contestActive && daysPayload.days.length > 0 && !L.q.trim() && !L.kind) {
      const fromD = daysPayload.days[0].day;
      const toD = daysPayload.days[daysPayload.days.length - 1].day;
      try {
        ladderLearnMap = await api(`/api/learn/ladder-links?fromDay=${fromD}&toDay=${toD}`);
      } catch { ladderLearnMap = {}; }
    }
  }

  const curDay = ov.currentDayObj;
  const curPhaseObj = ov.phases.find((p) => p.phase === ov.currentPhase) || ov.phases[0];
  const curOfflineProbs = (curDay?.matchedProblems || []).filter((p) => p.hasOffline);
  const selPhaseBlocks = ov.blocks.filter((b) => b.phase === selPhase.phase);

  root.innerHTML = `
    <!-- HERO RATING SUMMIT LADDER -->
    <div class="ladder-hero" data-current-day="${ov.currentDay}" data-total-days="${ov.stats.totalDays}" data-phase-starts="${ov.phases.map((p) => p.startDay).join(',')}">
      <div class="row-between">
        <div>
          <div class="eyebrow">ZERO TO 2600+ IGM · 1,918-DAY COMPETITIVE PROGRAMMING LADDER</div>
          <h1 style="margin:6px 0 4px">Your 0 → 2600+ Ascent Ladder</h1>
          <p class="small" style="margin:0;color:var(--text-muted);max-width:74ch">
            Today is <strong>Day ${ov.calendarDay || 1}</strong> (account started ${esc(ov.startDate || '')}) — automatically advances each calendar day.
            Every topic block carries 6 automatic spaced reviews (${ov.stats.totalReviews} total), checkpoint weeks, and phase gates.
          </p>
        </div>
        <div class="row">
          <div style="width:128px"><input id="ld-jump-day" type="number" min="1" max="${ov.stats.totalDays}" placeholder="Jump Day #" aria-label="Jump to day number"></div>
          <button type="button" class="btn btn-sm btn-accent" id="btn-ld-jump">Jump</button>
          <button type="button" class="btn btn-sm" id="btn-ld-goto-current">Go to Day ${ov.currentDay}</button>
        </div>
      </div>

      <!-- 9-STEP RATING SUMMIT BAR -->
      <div class="summit-track" aria-label="Phase rating milestones">
        ${ov.phases.map((p) => {
          const shortRank = ['Setup', 'Base', 'Pupil', 'Spec.', 'Expert', 'CM', 'Master', 'GM', 'IGM'][p.phase] || p.rank;
          return `
          <button type="button" class="summit-step ${esc(p.rankClass)} ${p.phase === L.phase ? 'active' : ''}" data-ld-phase="${p.phase}" title="Phase ${p.phase}: ${esc(p.title)}">
            <div class="summit-step-num">P${p.phase} · ${esc(shortRank)}</div>
            <div class="summit-step-rating">${esc(p.targetLabel)}</div>
            <div class="small muted" style="font-size:0.71rem;white-space:nowrap">D${p.startDay}–${p.endDay} · ${p.percent}%</div>
            <div class="summit-step-bar"><div class="summit-step-fill" style="width:${p.percent}%"></div></div>
          </button>`;
        }).join('')}
      </div>
    </div>

    <!-- FULL-WIDTH COMMAND BAND: ACTIVE RUNG SPOTLIGHT + 2x2 LIVE TELEMETRY -->
    <div class="ladder-command-band">
      ${curDay ? `
        <div class="spotlight-rung">
          <div class="row-between">
            <div>
              <div class="row" style="gap:6px">
                <span class="pill pill-ok">▶ UP NEXT · DAY ${curDay.day} (${esc(curDay.dow)})</span>
                <span class="pill pill-info">Phase ${curDay.phase}: ${esc(curPhaseObj.short)}</span>
                <span class="pill">Week ${curDay.week}</span>
                ${curDay.blockStep ? `<span class="pill">${esc(curDay.blockStep)}</span>` : ''}
              </div>
              <h2 style="margin:8px 0 4px;font-size:1.3rem">${esc(curDay.blockName || curDay.title)}</h2>
            </div>
            <div class="row">
              <button type="button" class="btn btn-accent" id="btn-complete-current" data-day="${curDay.day}">
                ✓ Complete Day ${curDay.day}${curDay.day < ov.stats.totalDays ? ` &amp; Climb to Day ${curDay.day + 1} →` : ''}
              </button>
            </div>
          </div>
          <div class="rung-detail-grid">
            ${curDay.learn ? `<div class="rung-row"><span class="rung-tag">Learn</span><div>${esc(curDay.learn)}</div></div>` : ''}
            ${curDay.practice ? `
              <div class="rung-row">
                <span class="rung-tag tag-practice">Practice</span>
                <div>
                  <div>${esc(curDay.practice)}</div>
                  ${curOfflineProbs.length ? `
                    <div class="row" style="margin-top:8px;gap:6px">
                      ${curOfflineProbs.map((p) => `<button type="button" class="prob-chip" data-open-problem="${esc(p.id)}">● Open Offline · ${esc(p.label)}</button>`).join('')}
                    </div>` : ''}
                </div>
              </div>` : ''}
            ${(curDay.notes || []).map((n) => `<div class="rung-row"><span class="rung-tag tag-note">Action</span><div>${esc(n)}</div></div>`).join('')}
            ${(curDay.reviews || []).map((r) => `<div class="rung-row"><span class="rung-tag tag-review">Review ${r.step ? esc(r.step) : ''}</span><div>${r.block ? `<strong>${esc(r.block)}</strong> — ` : ''}${esc(r.text)}</div></div>`).join('')}
          </div>
        </div>` : '<div></div>'}

      <div class="ladder-kpi-grid">
        <div class="kpi">
          <div class="kpi-label">Today's Day Tracker</div>
          <div class="kpi-val">Day ${ov.calendarDay || 1} <span class="small muted">/ ${ov.stats.totalDays.toLocaleString()}</span></div>
          <div class="kpi-sub">Active rung: Day ${ov.currentDay} · P${ov.currentPhase} W${ov.currentWeek}</div>
        </div>
        <div class="kpi">
          <div class="kpi-label">Days Completed</div>
          <div class="kpi-val">${ov.stats.completedDays.toLocaleString()} <span class="small muted">(${ov.stats.percentComplete}%)</span></div>
          <div class="bar-track" style="margin-top:7px"><div class="bar-seg-indep" style="width:${Math.max(ov.stats.completedDays > 0 ? 2 : 0, ov.stats.percentComplete)}%"></div></div>
        </div>
        <div class="kpi">
          <div class="kpi-label">Next Phase Gate</div>
          <div class="kpi-val">${ov.nextGate ? `Day ${ov.nextGate.gateDay}` : 'IGM Complete'}</div>
          <div class="kpi-sub">${ov.nextGate ? `Phase ${ov.nextGate.phase} (${esc(ov.nextGate.targetLabel)}) · ${ov.nextGate.daysAway}d away` : 'All 8 gates cleared'}</div>
        </div>
        <div class="kpi">
          <div class="kpi-label">C++ Snippet Library</div>
          <div class="kpi-val">${ov.stats.completedSnippets} <span class="small muted">/ ${ov.stats.totalSnippets}</span></div>
          <div class="kpi-sub">${ov.stats.starredSnippets} ★ write-from-memory templates</div>
        </div>
      </div>
    </div>

    <!-- SUB-NAVIGATION TABS -->
    <div class="ladder-tabs" role="tablist">
      <button type="button" class="btn btn-sm ${L.tab === 'days' ? 'btn-accent' : ''}" data-ld-tab="days">Daily Ladder (1,918 Days)</button>
      <button type="button" class="btn btn-sm ${L.tab === 'blocks' ? 'btn-accent' : ''}" data-ld-tab="blocks">Topic Blocks &amp; Reviews (${ov.stats.totalBlocks})</button>
      <button type="button" class="btn btn-sm ${L.tab === 'snippets' ? 'btn-accent' : ''}" data-ld-tab="snippets">C++ Snippet Library (${ov.stats.completedSnippets}/${ov.stats.totalSnippets})</button>
      <button type="button" class="btn btn-sm ${L.tab === 'rules' ? 'btn-accent' : ''}" data-ld-tab="rules">Rules, Gates &amp; External Resources</button>
    </div>

    ${L.tab === 'days' ? `
      <div class="ladder-layout">
        <!-- LEFT: 9-PHASE CLIMBING RAIL -->
        <div class="phase-rail" aria-label="Phases 0 to 8">
          ${ov.phases.map((p) => `
            <button type="button" class="phase-card ${esc(p.rankClass)} ${p.phase === L.phase ? 'selected' : ''}" data-ld-phase="${p.phase}">
              <div class="phase-card-head">
                <span class="phase-rank-badge">Phase ${p.phase} · ${esc(p.rank)}</span>
                <span class="pill ${p.gatePassed ? 'pill-ok' : ''}">${p.gatePassed ? '✓ Gate' : esc(p.targetLabel)}</span>
              </div>
              <strong style="font-size:0.93rem">${esc(p.short)}</strong>
              <div class="small muted">Days ${p.startDay}–${p.endDay} · W${p.startWeek}–${p.endWeek}${p.timeBox && p.timeBox !== '—' ? ` · ${esc(p.timeBox)} box` : ''}</div>
              <div class="row-between small" style="margin-top:2px">
                <span class="muted">${p.completedDays}/${p.totalDays} days</span>
                <strong>${p.percent}%</strong>
              </div>
              <div class="summit-step-bar"><div class="summit-step-fill" style="width:${p.percent}%"></div></div>
            </button>
          `).join('')}
        </div>

        <!-- CENTER: SELECTED PHASE + WEEK STRIP + 7-DAY RUNGS -->
        <div style="min-width:0">
          <div class="card" style="margin-bottom:0">
            <div class="row-between">
              <div>
                <div class="eyebrow">PHASE ${selPhase.phase} · DAYS ${selPhase.startDay}–${selPhase.endDay} · WEEKS ${selPhase.startWeek}–${selPhase.endWeek}</div>
                <h2 style="margin:4px 0 2px">${esc(selPhase.title)}</h2>
                <p class="small muted" style="margin:0">Study days: ${esc(selPhase.studyHours || '1.5–3 h')} · Problem time box: <strong>${esc(selPhase.timeBox)}</strong> · ${selPhase.completedDays}/${selPhase.totalDays} days done</p>
              </div>
              <div class="row">
                <button type="button" class="btn btn-sm" id="btn-prev-week" ${selWeek.week <= 1 ? 'disabled' : ''}>← Week ${Math.max(1, selWeek.week - 1)}</button>
                <button type="button" class="btn btn-sm" id="btn-next-week" ${selWeek.week >= ov.stats.totalWeeks ? 'disabled' : ''}>Week ${Math.min(ov.stats.totalWeeks, selWeek.week + 1)} →</button>
              </div>
            </div>

            <!-- SEARCH & FILTER ACROSS ALL 1,918 DAYS -->
            <div class="row" style="margin-top:12px;gap:8px">
              <input id="ld-search" type="text" style="flex:1 1 220px;width:auto" value="${esc(L.q)}" placeholder="Search days (e.g. DP, CSES, Day 414)...">
              <select id="ld-kind" style="width:auto;min-width:146px">
                <option value="">All day types</option>
                <option value="study" ${L.kind === 'study' ? 'selected' : ''}>Study days</option>
                <option value="contest" ${L.kind === 'contest' ? 'selected' : ''}>Contest days</option>
                <option value="review" ${L.kind === 'review' ? 'selected' : ''}>Review days</option>
                <option value="checkpoint" ${L.kind === 'checkpoint' ? 'selected' : ''}>Checkpoint days</option>
                <option value="gate" ${L.kind === 'gate' ? 'selected' : ''}>Gate days</option>
                <option value="rest" ${L.kind === 'rest' ? 'selected' : ''}>Rest days</option>
              </select>
              <button type="button" class="btn btn-sm btn-accent" id="btn-ld-filter">Go</button>
              ${(L.q || L.kind) ? `<button type="button" class="btn btn-sm" id="btn-ld-clear">Clear</button>` : ''}
            </div>

            <!-- WEEK PILL SELECTOR FOR THIS PHASE -->
            ${!L.q ? `
              <div class="week-strip" aria-label="Weeks in Phase ${selPhase.phase}">
                ${phaseWeeks.map((w) => `
                  <button type="button" class="week-pill ${w.kind} ${w.completedDays === w.totalDays ? 'done' : ''} ${w.week === selWeek.week && !L.kind ? 'active' : ''}" data-ld-week="${w.week}" title="Week ${w.week} (Days ${w.startDay}–${w.endDay}): ${esc(w.title)}">
                    W${w.week}${w.kind === 'gate' ? ' ★' : w.kind === 'checkpoint' ? ' ◆' : ''} <span style="opacity:0.75">${w.completedDays}/${w.totalDays}</span>
                  </button>
                `).join('')}
              </div>` : ''}

            <div class="row-between" style="margin:6px 0 12px">
              <div class="small">
                ${L.q
                  ? `Search results for <strong>"${esc(L.q)}"</strong>: showing ${daysPayload.days.length} of <strong>${daysPayload.total}</strong> matching day(s) across all 1,918 days.`
                  : L.kind
                    ? `Filtered <strong>${esc(L.kind)}</strong> days in Phase ${selPhase.phase}: showing ${daysPayload.days.length} of ${daysPayload.total}.`
                    : `<strong>Week ${selWeek.week} · Days ${selWeek.startDay}–${selWeek.endDay}</strong> — ${esc(selWeek.title)} ${selWeek.kind === 'gate' ? '<span class="pill pill-ok">Gate Week</span>' : selWeek.kind === 'checkpoint' ? '<span class="pill pill-warn">Checkpoint Week</span>' : ''}`}
              </div>
              ${!L.q && !L.kind ? `<button type="button" class="btn btn-sm" id="btn-complete-week">Tick Entire Week ${selWeek.week}</button>` : ''}
            </div>

            <!-- VERTICAL LADDER RUNGS -->
            <div class="ladder-spine">
              ${daysPayload.days.length === 0
                ? '<div class="alert alert-info small">No days matched that filter.</div>'
                : daysPayload.days.map((d) => renderLadderRungCard(d, ov.currentDay, ov.calendarDay || 1, ladderLearnMap[String(d.day)] || [])).join('')}
            </div>
          </div>
        </div>

        <!-- RIGHT: STICKY PHASE GATE, PHASE TOPIC BLOCKS & STUCK LADDER -->
        <aside class="ladder-side-panel" aria-label="Phase gate and study context">
          <div class="card card-muted">
            <div class="eyebrow">PHASE ${selPhase.phase} GATE CHECK${selPhase.gateDay ? ` · DAY ${selPhase.gateDay}` : ''}</div>
            <h3 style="margin:4px 0 6px">${selPhase.gatePassed ? '✓ Gate Cleared' : `Clear Phase ${selPhase.phase} (${esc(selPhase.targetLabel)})`}</h3>
            <p class="small muted" style="margin:0 0 12px">${esc(selPhase.gateText)}</p>
            <form id="form-phase-gate" class="row" style="gap:8px">
              <input id="gate-rating" type="number" min="0" max="4000" style="flex:1;min-width:96px" value="${esc(selPhase.gateRating ?? '')}" placeholder="CF Rating">
              <button type="submit" class="btn btn-sm ${selPhase.gatePassed ? 'btn-warning' : 'btn-accent'}">
                ${selPhase.gatePassed ? 'Reopen Gate' : 'Mark Passed'}
              </button>
            </form>
          </div>

          <div class="card">
            <div class="row-between" style="margin-bottom:8px">
              <h3 style="margin:0">Phase ${selPhase.phase} Blocks (${selPhaseBlocks.length})</h3>
              <button type="button" class="btn btn-sm" data-ld-tab="blocks">All 155</button>
            </div>
            <div class="ladder-block-list">
              ${selPhaseBlocks.map((b) => `
                <button type="button" class="ladder-block-row" data-jump-day="${b.startDay}" title="Jump to Day ${b.startDay}">
                  <span style="overflow:hidden;text-overflow:ellipsis;white-space:nowrap">${esc(b.name)}</span>
                  <span class="pill" style="font-size:0.68rem">D${b.startDay}–${b.endDay}</span>
                </button>
              `).join('')}
            </div>
          </div>

          <div class="card card-muted">
            <h3 style="margin:0 0 8px">When Stuck (8-Step Protocol)</h3>
            <ol style="margin:0;padding-left:18px;font-size:0.8rem;color:var(--text-soft);display:flex;flex-direction:column;gap:5px">
              ${ov.stuckLadder.map((step) => `<li>${esc(step)}</li>`).join('')}
            </ol>
          </div>
        </aside>
      </div>`
    : L.tab === 'blocks' ? renderLadderBlocksTab(ov, L)
    : L.tab === 'snippets' ? renderLadderSnippetsTab(ov)
    : renderLadderRulesTab(ov)}
  `;

  // Bind phase switching
  root.querySelectorAll('[data-ld-phase]').forEach((b) => {
    b.onclick = () => {
      L.phase = Number(b.dataset.ldPhase);
      L.week = null;
      L.q = '';
      L.kind = '';
      L.tab = 'days';
      renderLadder(root);
    };
  });

  // Bind sub-tabs
  root.querySelectorAll('[data-ld-tab]').forEach((b) => {
    b.onclick = () => { L.tab = b.dataset.ldTab; renderLadder(root); };
  });

  // Jump to Day N & Go to Current Day
  const jumpToDay = (num) => {
    const target = Math.max(1, Math.min(ov.stats.totalDays, Number(num)));
    const w = ov.weeks.find((wk) => target >= wk.startDay && target <= wk.endDay);
    if (w) {
      L.phase = w.phase;
      L.week = w.week;
      L.q = '';
      L.kind = '';
      L.tab = 'days';
      renderLadder(root);
    }
  };
  root.querySelector('#btn-ld-jump').onclick = () => {
    const val = Number(root.querySelector('#ld-jump-day').value);
    if (!val || val < 1 || val > ov.stats.totalDays) return toast(`Enter a day number from 1 to ${ov.stats.totalDays}.`, 'warn');
    jumpToDay(val);
  };
  root.querySelector('#ld-jump-day').onkeydown = (e) => { if (e.key === 'Enter') root.querySelector('#btn-ld-jump').click(); };
  root.querySelector('#btn-ld-goto-current').onclick = () => jumpToDay(ov.currentDay);

  // Spotlight Complete Current Day button
  const compCur = root.querySelector('#btn-complete-current');
  if (compCur) {
    compCur.onclick = async () => {
      const dNum = Number(compCur.dataset.day);
      const res = await api(`/api/ladder/days/${dNum}`, { method: 'POST', body: JSON.stringify({ completed: true }) });
      toast(`Day ${dNum} complete! Active rung is now Day ${res.currentDay}.`);
      const nextWeek = ov.weeks.find((wk) => res.currentDay >= wk.startDay && res.currentDay <= wk.endDay);
      if (nextWeek) { L.phase = nextWeek.phase; L.week = nextWeek.week; }
      renderLadder(root);
    };
  }

  // Toggle any day rung checkbox
  root.querySelectorAll('[data-toggle-day]').forEach((btn) => {
    btn.onclick = async () => {
      const dNum = Number(btn.dataset.toggleDay);
      const nextDone = btn.dataset.nextDone === '1';
      await api(`/api/ladder/days/${dNum}`, { method: 'POST', body: JSON.stringify({ completed: nextDone }) });
      toast(nextDone ? `Day ${dNum} ticked off!` : `Day ${dNum} marked pending.`);
      renderLadder(root);
    };
  });

  // Week pills & Prev/Next week
  root.querySelectorAll('[data-ld-week]').forEach((b) => {
    b.onclick = () => { L.week = Number(b.dataset.ldWeek); L.kind = ''; renderLadder(root); };
  });
  const prevW = root.querySelector('#btn-prev-week');
  if (prevW) prevW.onclick = () => {
    const target = Math.max(1, selWeek.week - 1);
    const wk = ov.weeks.find((w) => w.week === target);
    if (wk) { L.phase = wk.phase; L.week = wk.week; L.q = ''; L.kind = ''; renderLadder(root); }
  };
  const nextW = root.querySelector('#btn-next-week');
  if (nextW) nextW.onclick = () => {
    const target = Math.min(ov.stats.totalWeeks, selWeek.week + 1);
    const wk = ov.weeks.find((w) => w.week === target);
    if (wk) { L.phase = wk.phase; L.week = wk.week; L.q = ''; L.kind = ''; renderLadder(root); }
  };

  // Tick entire week shortcut
  const tickWeekBtn = root.querySelector('#btn-complete-week');
  if (tickWeekBtn) {
    tickWeekBtn.onclick = async () => {
      for (const d of daysPayload.days) {
        if (!d.completed) {
          await api(`/api/ladder/days/${d.day}`, { method: 'POST', body: JSON.stringify({ completed: true }) });
        }
      }
      toast(`Week ${selWeek.week} (Days ${selWeek.startDay}–${selWeek.endDay}) ticked off!`);
      renderLadder(root);
    };
  }

  // Search & filter inside Daily Ladder
  const applyDaySearch = () => {
    L.q = root.querySelector('#ld-search')?.value || '';
    L.kind = root.querySelector('#ld-kind')?.value || '';
    renderLadder(root);
  };
  const filterBtn = root.querySelector('#btn-ld-filter');
  if (filterBtn) filterBtn.onclick = applyDaySearch;
  const searchEl = root.querySelector('#ld-search');
  if (searchEl) searchEl.onkeydown = (e) => { if (e.key === 'Enter') applyDaySearch(); };
  const clearBtn = root.querySelector('#btn-ld-clear');
  if (clearBtn) clearBtn.onclick = () => { L.q = ''; L.kind = ''; renderLadder(root); };

  // Gate pass/reopen form
  const gateForm = root.querySelector('#form-phase-gate');
  if (gateForm) {
    gateForm.onsubmit = async (e) => {
      e.preventDefault();
      const ratingVal = root.querySelector('#gate-rating').value;
      await api('/api/ladder/gates', {
        method: 'POST',
        body: JSON.stringify({ phase: selPhase.phase, passed: !selPhase.gatePassed, ratingAtGate: ratingVal ? Number(ratingVal) : null })
      });
      toast(selPhase.gatePassed ? `Phase ${selPhase.phase} gate reopened.` : `Phase ${selPhase.phase} gate marked passed!`);
      renderLadder(root);
    };
  }

  // Blocks tab filters & jump chips
  const blkPhase = root.querySelector('#blk-phase-filter');
  if (blkPhase) blkPhase.onchange = () => { L.blockPhase = blkPhase.value; renderLadder(root); };
  const blkQ = root.querySelector('#blk-q-filter');
  if (blkQ) blkQ.onkeydown = (e) => { if (e.key === 'Enter') { L.blockQ = blkQ.value; renderLadder(root); } };
  const blkGo = root.querySelector('#btn-blk-go');
  if (blkGo) blkGo.onclick = () => { L.blockQ = root.querySelector('#blk-q-filter')?.value || ''; renderLadder(root); };
  root.querySelectorAll('[data-jump-day]').forEach((b) => {
    b.onclick = () => jumpToDay(Number(b.dataset.jumpDay));
  });

  // Snippet checklist toggles
  root.querySelectorAll('[data-toggle-snippet]').forEach((b) => {
    b.onclick = async () => {
      const key = b.dataset.toggleSnippet;
      const next = b.dataset.nextDone === '1';
      await api('/api/ladder/snippets', { method: 'POST', body: JSON.stringify({ snippetKey: key, completed: next }) });
      renderLadder(root);
    };
  });

  bindCommonLinks(root);
}

function renderLadderBlocksTab(ov, L) {
  const q = (L.blockQ || '').trim().toLowerCase();
  const filtered = ov.blocks.filter((b) => {
    if (L.blockPhase !== 'all' && String(b.phase) !== String(L.blockPhase)) return false;
    if (q && !b.name.toLowerCase().includes(q)) return false;
    return true;
  });
  return `
    <div class="card">
      <div class="row-between">
        <div>
          <h2>155 Topic Blocks &amp; 6-Step Spaced Review Schedule</h2>
          <p class="small muted" style="margin:0">Click any study range or review day chip to jump straight to that rung in the daily ladder.</p>
        </div>
        <div class="row">
          <select id="blk-phase-filter" style="width:170px">
            <option value="all" ${L.blockPhase === 'all' ? 'selected' : ''}>All 9 Phases</option>
            ${ov.phases.map((p) => `<option value="${p.phase}" ${String(L.blockPhase) === String(p.phase) ? 'selected' : ''}>Phase ${p.phase} · ${esc(p.short)}</option>`).join('')}
          </select>
          <input id="blk-q-filter" type="text" style="width:200px" value="${esc(L.blockQ || '')}" placeholder="Filter block name...">
          <button type="button" class="btn btn-sm btn-accent" id="btn-blk-go">Filter</button>
        </div>
      </div>
      <div class="table-wrap" style="margin-top:12px">
        <table>
          <thead><tr><th>#</th><th>Topic Block</th><th>Phase</th><th>Study Days</th><th>6 Scheduled Review Days</th></tr></thead>
          <tbody>
            ${filtered.map((b) => `
              <tr>
                <td class="muted">${b.id}</td>
                <td><strong>${esc(b.name)}</strong></td>
                <td><span class="pill">P${b.phase}</span></td>
                <td><button type="button" class="btn btn-sm" data-jump-day="${b.startDay}">Days ${b.startDay}–${b.endDay} (${b.studyDays}d)</button></td>
                <td>
                  <div class="row" style="gap:5px">
                    ${b.reviewDays.length === 0
                      ? '<span class="muted small">Sweep / Mixed practice block</span>'
                      : b.reviewDays.map((rd, idx) => `<button type="button" class="week-pill" data-jump-day="${rd}" title="Review ${idx + 1}/6 on Day ${rd}">R${idx + 1}: D${rd}</button>`).join('')}
                  </div>
                </td>
              </tr>
            `).join('')}
          </tbody>
        </table>
      </div>
    </div>
  `;
}

function renderLadderSnippetsTab(ov) {
  const byGroup = new Map();
  for (const s of ov.snippets) {
    if (!byGroup.has(s.phaseLabel)) byGroup.set(s.phaseLabel, []);
    byGroup.get(s.phaseLabel).push(s);
  }
  return `
    <div class="card">
      <h2>C++ Snippet Library Checklist (${ov.stats.completedSnippets} / ${ov.stats.totalSnippets} Ready)</h2>
      <p class="small muted">Write each template yourself, test it on a CSES problem, and keep it in one local folder. Starred (<strong>★</strong>) snippets should be writable from memory.</p>
      <div class="stack" style="margin-top:12px">
        ${Array.from(byGroup.entries()).map(([group, items]) => {
          const done = items.filter((i) => i.completed).length;
          return `
            <div class="card card-muted" style="margin:0">
              <div class="row-between" style="margin-bottom:10px">
                <h3>${esc(group)}</h3>
                <span class="pill ${done === items.length ? 'pill-ok' : ''}">${done} / ${items.length}</span>
              </div>
              <div class="snippet-grid">
                ${items.map((s) => `
                  <button type="button" class="snippet-item ${s.completed ? 'done' : ''}" data-toggle-snippet="${esc(s.key)}" data-next-done="${s.completed ? '0' : '1'}">
                    <span class="ladder-check ${s.completed ? 'checked' : ''}" style="width:19px;height:19px;min-width:19px;font-size:0.75rem">${s.completed ? '✓' : ''}</span>
                    <span>${esc(s.name)}</span>
                    ${s.starred ? '<span class="snippet-star" title="Must be able to write from memory">★</span>' : ''}
                  </button>
                `).join('')}
              </div>
            </div>`;
        }).join('')}
      </div>
    </div>
  `;
}

function renderLadderRulesTab(ov) {
  return `
    <div class="grid grid-2">
      <div class="card">
        <h2>The 6-Step Automatic Revision System</h2>
        <div class="table-wrap">
          <table>
            <thead><tr><th>Review</th><th>When</th><th>What You Do</th></tr></thead>
            <tbody>
              ${ov.revisionCadence.map((r) => `
                <tr><td><strong>${r.step} / 6</strong></td><td><span class="pill pill-info">${esc(r.timing)}</span></td><td class="small">${esc(r.action)}</td></tr>
              `).join('')}
            </tbody>
          </table>
        </div>
      </div>

      <div class="card">
        <h2>When You're Stuck: Climb This 8-Step Ladder</h2>
        <ol class="stack" style="margin:8px 0 0;padding-left:20px;font-size:0.9rem">
          ${ov.stuckLadder.map((step) => `<li>${esc(step)}</li>`).join('')}
        </ol>
      </div>
    </div>

    <div class="card">
      <h2>Core Solving Rules &amp; Phase Gates</h2>
      <ul class="stack" style="margin:8px 0 14px;padding-left:20px;font-size:0.9rem">
        ${ov.solvingRules.map((r) => `<li>${esc(r)}</li>`).join('')}
      </ul>
      <div class="table-wrap">
        <table>
          <thead><tr><th>Phase</th><th>Target</th><th>Gate Day</th><th>Gate Requirement</th><th>Status</th></tr></thead>
          <tbody>
            ${ov.phases.filter((p) => p.gateDay).map((p) => `
              <tr>
                <td><strong>Phase ${p.phase}</strong> · ${esc(p.short)}</td>
                <td><span class="pill">${esc(p.targetLabel)}</span></td>
                <td><button type="button" class="btn btn-sm" data-jump-day="${p.gateDay}">Day ${p.gateDay}</button></td>
                <td class="small">${esc(p.gateText)}</td>
                <td>${p.gatePassed ? '<span class="pill pill-ok">✓ Passed</span>' : '<span class="pill">Pending</span>'}</td>
              </tr>
            `).join('')}
          </tbody>
        </table>
      </div>
    </div>

    <details class="card" open>
      <summary style="cursor:pointer;font-weight:700">External Resources &amp; Reading List (Separate Section · Appendix D)</summary>
      <ul class="stack" style="margin:10px 0 0;padding-left:20px;font-size:0.88rem">
        ${ov.resources.map((r) => `<li>${esc(r)}</li>`).join('')}
      </ul>
    </details>
  `;
}

// ==================== 1. TODAY (AUTO-TRACKED DAY 1 -> DAY 2 -> ... + ADAPTIVE QUEUE) ====================
async function renderToday(root) {
  const p = state.bootstrap.profile;
  const { plan, dayTracker, todayLearnLinks = [], account, beginnerSessions } = await api(`/api/today?mode=${encodeURIComponent(p.session_mode || 'standard')}`);
  const primaryItem = plan.items.find((i) => i.status === 'pending') || plan.items[0] || null;
  const td = dayTracker?.todayDay || null;
  const tdOfflineProbs = (td?.matchedProblems || []).filter((pr) => pr.hasOffline);
  const tdExtProbs = (td?.matchedProblems || []).filter((pr) => !pr.hasOffline);
  const calDay = dayTracker?.calendarDay || 1;
  const totalDays = dayTracker?.totalDays || 1918;

  root.innerHTML = `
    <div class="page-header">
      <div class="row-between">
        <div>
          <div class="eyebrow">TODAY · DAY ${esc(calDay)} OF ${esc(totalDays)} · ${esc(dayTracker?.todayDate || plan.planDate)} · STAGE ${esc(p.stage_override || p.starting_stage)} · CF ${esc(p.practice_band)}</div>
          <h1>Today — Day ${esc(calDay)}</h1>
          <p>Account <strong>${esc(account?.username || p.display_name)}</strong> started ${esc(dayTracker?.startDate || plan.planDate)}. Advances automatically every calendar day (Day ${calDay}${calDay < totalDays ? ` → Day ${calDay + 1} tomorrow` : ''}).</p>
        </div>
        <div class="row">
          ${!p.setup_completed ? `<button type="button" class="btn btn-sm btn-accent" data-go="setup">Complete Setup &amp; Level →</button>` : ''}
          <button type="button" class="btn btn-sm" id="btn-today-open-ladder">Open Day ${esc(calDay)} in Ladder →</button>
        </div>
      </div>
    </div>

    ${td ? `
      <div class="today-day-hero">
        <div class="row-between" style="align-items:flex-start;gap:12px">
          <div style="min-width:0;flex:1">
            <div class="row" style="gap:6px">
              <span class="today-day-pill">◎ DAY ${td.day} · ${esc(td.dow)}</span>
              ${ladderKindBadge(td.kind)}
              <span class="pill pill-info">Phase ${td.phase} · Week ${td.week}</span>
              ${td.blockStep ? `<span class="pill">${esc(td.blockStep)}</span>` : ''}
              ${td.completed ? '<span class="pill pill-ok">✓ Completed</span>' : ''}
            </div>
            <h2 style="margin:10px 0 4px;font-size:1.34rem">${esc(td.blockName || td.title)}</h2>
            <p class="small muted" style="margin:0">${esc(dayTracker.phaseTitle || '')} · ${dayTracker.completedDaysCount.toLocaleString()} / ${totalDays.toLocaleString()} ladder days completed</p>
          </div>
          <div class="row">
            <button type="button" class="btn ${td.completed ? '' : 'btn-accent'}" id="btn-today-toggle-day" data-day="${td.day}" data-next-done="${td.completed ? '0' : '1'}">
              ${td.completed ? `↺ Mark Day ${td.day} Pending` : `✓ Complete Day ${td.day}`}
            </button>
          </div>
        </div>

        <div class="rung-detail-grid" style="margin-top:14px">
          ${td.learn ? `<div class="rung-row"><span class="rung-tag">Learn</span><div><div>${esc(td.learn)}</div>${todayLearnLinks.length ? `<div class="row" style="margin-top:6px;gap:6px">${todayLearnLinks.map((lk) => lk.comingSoon ? `<span class="learn-chip disabled">◫ ${esc(lk.title)} (coming soon)</span>` : `<a class="learn-chip" href="#" data-open-section="${esc(lk.id)}" data-article-id="${esc(lk.articleId || lk.id.split('.')[0])}">◫ Read today: ${esc(lk.title)}</a>`).join('')}</div>` : ''}</div></div>` : ''}
          ${td.practice ? `
            <div class="rung-row">
              <span class="rung-tag tag-practice">Practice</span>
              <div>
                <div>${esc(td.practice)}</div>
                ${tdOfflineProbs.length ? `
                  <div class="row" style="margin-top:8px;gap:6px">
                    ${tdOfflineProbs.map((pr) => `<button type="button" class="prob-chip" data-open-problem="${esc(pr.id)}">● Open Offline · ${esc(pr.label)}${pr.ratingLabel ? ` · ${esc(pr.ratingLabel)}` : ''}</button>`).join('')}
                  </div>` : ''}
                ${tdExtProbs.length ? `
                  <div class="row" style="margin-top:5px;gap:6px">
                    ${tdExtProbs.map((pr) => `<button type="button" class="prob-chip external" data-open-problem="${esc(pr.id)}">↗ ${esc(pr.label)}</button>`).join('')}
                  </div>` : ''}
              </div>
            </div>` : ''}
          ${(td.notes || []).map((n) => `<div class="rung-row"><span class="rung-tag tag-note">${td.kind === 'gate' ? 'Gate' : td.kind === 'contest' ? 'Contest' : td.kind === 'rest' ? 'Rest' : 'Task'}</span><div>${esc(n)}</div></div>`).join('')}
          ${(td.reviews || []).map((r) => `<div class="rung-row"><span class="rung-tag tag-review">Review ${r.step ? esc(r.step) : ''}</span><div>${r.block ? `<strong>${esc(r.block)}</strong> — ` : ''}${esc(r.text)}</div></div>`).join('')}
        </div>

        ${td.completed && dayTracker?.tomorrowDay ? `
          <div class="alert alert-ok small" style="margin-top:14px;margin-bottom:0">
            <strong>Day ${td.day} complete!</strong> Tomorrow automatically moves to <strong>Day ${dayTracker.tomorrowDay.day} (${esc(dayTracker.tomorrowDay.dow)})</strong>: ${esc(dayTracker.tomorrowDay.blockName || dayTracker.tomorrowDay.title)}.
          </div>` : ''}
      </div>` : ''}

    ${dayTracker && dayTracker.missedDaysCount > 0 ? `
      <details class="card card-muted" style="margin-bottom:16px">
        <summary style="cursor:pointer;font-weight:700">Catch-up: ${dayTracker.missedDaysCount} earlier day(s) still open before Day ${calDay}</summary>
        <div class="stack" style="margin-top:10px">
          ${dayTracker.missedDays.map((m) => `
            <div class="row-between" style="padding:8px 10px;border-radius:10px;border:1px solid var(--border);background:rgba(8,12,19,0.72)">
              <div class="row" style="gap:8px">
                <strong>Day ${m.day}</strong>
                <span class="pill">${esc(m.dow)}</span>
                ${ladderKindBadge(m.kind)}
                <span class="small">${esc(m.title)}</span>
              </div>
              <button type="button" class="btn btn-sm btn-accent" data-today-tick-missed="${m.day}">✓ Mark Done</button>
            </div>
          `).join('')}
        </div>
      </details>` : ''}

    ${primaryItem ? `
      <div class="card hero-card">
        <div class="row-between">
          <div>
            <span class="pill pill-ok">Adaptive Coach Action · ~${esc(primaryItem.estimatedMinutes)} min</span>
            <span class="pill pill-info" style="margin-left:6px">${esc(primaryItem.eligibilityLabel || primaryItem.kind)}</span>
            <h2 style="margin:8px 0 4px">${esc(primaryItem.title)}</h2>
            <p class="small" style="margin:0 0 4px"><strong>Why now:</strong> ${esc(primaryItem.reason)}</p>
            <p class="small muted" style="margin:0"><strong>Goal for this step:</strong> ${esc(primaryItem.evidenceTarget)}</p>
          </div>
          <div class="row">
            ${primaryItem.moduleId && primaryItem.kind === 'lesson' ? `<button type="button" class="btn btn-accent" data-open-lesson="${esc(primaryItem.moduleId)}">Open Lesson →</button>` : ''}
            ${primaryItem.problemId && (primaryItem.kind === 'practice' || primaryItem.kind === 'upsolve') ? `<button type="button" class="btn btn-accent" data-open-problem="${esc(primaryItem.problemId)}">Start Practice →</button>` : ''}
            ${primaryItem.kind === 'review' ? `<button type="button" class="btn btn-accent" data-go="progress">Open Review →</button>` : ''}
          </div>
        </div>
      </div>` : ''}

    <div class="today-workspace">
      <div class="card">
        <div class="row-between">
          <div>
            <h2>Today's Queue (${esc(plan.budgetMinutes)} min · ${esc(plan.sessionMode)})</h2>
            <p class="muted small" style="margin:0">${esc(plan.rationale)}</p>
          </div>
          <div class="row">
            <button type="button" class="btn btn-sm ${plan.sessionMode === 'short' ? 'btn-accent' : ''}" data-mode="short">Short (30m)</button>
            <button type="button" class="btn btn-sm ${plan.sessionMode === 'standard' ? 'btn-accent' : ''}" data-mode="standard">Standard (90m)</button>
            <button type="button" class="btn btn-sm ${plan.sessionMode === 'deep' ? 'btn-accent' : ''}" data-mode="deep">Deep (150m)</button>
            <button type="button" class="btn btn-sm" id="btn-regen-plan">Refresh Queue</button>
          </div>
        </div>

        <div class="stack" style="margin-top:12px">
          ${plan.items.length === 0 ? '<p class="muted small">No items queued yet.</p>' : plan.items.map((item, idx) => `
            <div class="card card-muted" style="margin:0">
              <div class="row-between">
                <div>
                  <span class="pill ${item.status === 'completed' ? 'pill-ok' : item.status === 'deferred' ? 'pill-warn' : 'pill-info'}">${idx + 1}. ${esc(item.eligibilityLabel || item.kind)}</span>
                  <strong style="margin-left:8px">${esc(item.title)}</strong>
                  <span class="muted small" style="margin-left:8px">~${esc(item.estimatedMinutes)} min · ${esc(item.status)}</span>
                </div>
                <div class="row">
                  ${item.moduleId && item.kind === 'lesson' ? `<button type="button" class="btn btn-sm btn-accent" data-open-lesson="${esc(item.moduleId)}">Open</button>` : ''}
                  ${item.problemId && (item.kind === 'practice' || item.kind === 'upsolve') ? `<button type="button" class="btn btn-sm btn-accent" data-open-problem="${esc(item.problemId)}">Open</button>` : ''}
                  ${item.kind === 'review' ? `<button type="button" class="btn btn-sm btn-accent" data-go="progress">Review</button>` : ''}
                  ${item.kind === 'practice' && item.status !== 'completed' ? `<button type="button" class="btn btn-sm" data-item-action="replace" data-item-id="${esc(item.id)}">Replace</button>` : ''}
                  ${item.status === 'pending' ? `<button type="button" class="btn btn-sm" data-item-action="defer" data-item-id="${esc(item.id)}">Defer</button>` : ''}
                </div>
              </div>
              <p class="small" style="margin:6px 0 2px">${esc(item.reason)}</p>
            </div>
          `).join('')}
        </div>
      </div>

      <!-- R01-18: Three-goal Weekly Cadence -->
      <div class="card">
        <h2>Weekly Cadence</h2>
        <p class="small muted">Balances technique study, CSES section gaps, AtCoder pacing, mixed Codeforces work, timed rounds, and review.</p>
        <div class="table-wrap"><table>
          <thead><tr><th>Date</th><th>Track</th><th>Budget</th><th>Focus</th></tr></thead>
          <tbody>
            ${(plan.weeklyPlan || []).map((w) => `
              <tr><td><code>${esc(w.date)}</code></td><td><strong>${esc(w.track)}</strong></td><td>${w.budgetMinutes}m</td><td class="small">${esc(w.focus)}</td></tr>
            `).join('')}
          </tbody>
        </table></div>
      </div>
    </div>

    <details class="card">
      <summary style="cursor:pointer;font-weight:700">14-Session Beginner Roadmap (Expand to jump to any session)</summary>
      <div class="table-wrap" style="margin-top:10px">
        <table>
          <thead><tr><th>#</th><th>Module</th><th>Session Task</th><th>Target Evidence</th><th>Action</th></tr></thead>
          <tbody>
            ${beginnerSessions.map((s) => `
              <tr>
                <td><strong>${s.session}</strong></td>
                <td><span class="pill">${esc(s.moduleId)}</span></td>
                <td><strong>${esc(s.title)}</strong><div class="muted small">${esc(s.prompt)}</div></td>
                <td class="small">${esc(s.evidence)}</td>
                <td>
                  <button type="button" class="btn btn-sm" data-open-lesson="${esc(s.moduleId)}">Lesson</button>
                  ${s.taskIds[0] ? `<button type="button" class="btn btn-sm" data-open-problem="${esc(s.taskIds[0])}">Task</button>` : ''}
                </td>
              </tr>
            `).join('')}
          </tbody>
        </table>
      </div>
    </details>
  `;

  const openLadderBtn = root.querySelector('#btn-today-open-ladder');
  if (openLadderBtn && td) {
    openLadderBtn.onclick = () => {
      state.ladder.phase = td.phase;
      state.ladder.week = td.week;
      state.ladder.tab = 'days';
      state.ladder.q = '';
      state.ladder.kind = '';
      navigate('ladder');
    };
  }
  const toggleTodayBtn = root.querySelector('#btn-today-toggle-day');
  if (toggleTodayBtn) {
    toggleTodayBtn.onclick = async () => {
      const dNum = Number(toggleTodayBtn.dataset.day);
      const nextDone = toggleTodayBtn.dataset.nextDone === '1';
      await api(`/api/ladder/days/${dNum}`, { method: 'POST', body: JSON.stringify({ completed: nextDone }) });
      toast(nextDone ? `Day ${dNum} completed!` : `Day ${dNum} marked pending.`);
      navigate('today');
    };
  }
  root.querySelectorAll('[data-today-tick-missed]').forEach((b) => {
    b.onclick = async () => {
      const dNum = Number(b.dataset.todayTickMissed);
      await api(`/api/ladder/days/${dNum}`, { method: 'POST', body: JSON.stringify({ completed: true }) });
      toast(`Day ${dNum} caught up!`);
      navigate('today');
    };
  });

  root.querySelectorAll('[data-mode]').forEach((b) => {
    b.onclick = async () => {
      await api('/api/profile', { method: 'PATCH', body: JSON.stringify({ session_mode: b.dataset.mode }) });
      await api(`/api/today?mode=${encodeURIComponent(b.dataset.mode)}&regenerate=1`);
      navigate('today');
    };
  });
  root.querySelector('#btn-regen-plan').onclick = async () => {
    await api(`/api/today?mode=${encodeURIComponent(plan.sessionMode)}&regenerate=1`);
    toast('Today queue refreshed.');
    navigate('today');
  };
  root.querySelectorAll('[data-item-action]').forEach((b) => {
    b.onclick = async () => {
      await api('/api/today/item', { method: 'POST', body: JSON.stringify({ itemId: b.dataset.itemId, action: b.dataset.itemAction }) });
      toast(`Item ${b.dataset.itemAction}d.`);
      navigate('today');
    };
  });
  bindCommonLinks(root);
}

// ==================== 2. SETUP & LEVEL (HIDES FROM SIDEBAR ONCE COMPLETED) ====================
async function renderSetup(root) {
  const p = state.bootstrap.profile;
  const acc = state.bootstrap.account || { username: p.display_name, accountCreated: false, startDate: '' };
  const isReturning = Boolean(p.setup_completed);

  root.innerHTML = `
    <div class="page-header">
      <div class="row-between">
        <div>
          <div class="eyebrow">${isReturning ? 'RECONFIGURE SETUP & LEVEL' : 'ACCOUNT SETUP & LEVEL CALIBRATION'}</div>
          <h1>${acc.accountCreated ? `Setup & Level — ${esc(acc.username)}` : 'Create Your Account & Choose Your Level'}</h1>
          <p>${isReturning
            ? 'Updating your starting stage, band, or preferences keeps all existing progress intact. Once saved, Setup & Level stays hidden from the sidebar.'
            : 'All your progress, Day 1 → Day 2 tracking, attempts, and ladder climbs live inside your local account. Once you finish Setup & Level, this page hides automatically from the sidebar.'}</p>
        </div>
        <div class="row">
          ${isReturning ? '<button type="button" class="btn btn-sm" data-go="account">← Back to Account</button>' : ''}
          <button type="button" class="btn btn-accent" id="btn-finish-setup">${isReturning ? 'Done — Return to Today →' : 'Finish Setup & Start Day 1 →'}</button>
        </div>
      </div>
    </div>

    ${!acc.accountCreated ? `
      <div class="card hero-card" style="margin-bottom:16px">
        <div class="eyebrow">STEP 1 · CREATE LOCAL ACCOUNT</div>
        <h2 style="margin:6px 0 4px">Name your Summit 2.0 account</h2>
        <p class="small muted" style="margin:0 0 12px">Your Day 1 tracker starts today and advances automatically each calendar day. You can create or switch accounts anytime from the Account tab.</p>
        <form id="form-create-first-account" class="row" style="gap:10px;align-items:flex-end">
          <div style="flex:1 1 220px"><label for="fa-name">Account Name</label><input id="fa-name" type="text" placeholder="Enter your name or handle" value="${p.display_name !== 'Learner' ? esc(p.display_name) : ''}" required></div>
          <div style="width:160px"><label for="fa-lang">Language</label><input id="fa-lang" type="text" value="${esc(p.language)}"></div>
          <div style="width:200px"><label for="fa-exp">Experience</label>
            <select id="fa-exp">
              <option value="beginner" ${p.experience_level === 'beginner' ? 'selected' : ''}>Beginner / Unrated</option>
              <option value="intermediate" ${p.experience_level === 'intermediate' ? 'selected' : ''}>Intermediate (900–1600)</option>
              <option value="experienced" ${p.experience_level === 'experienced' ? 'selected' : ''}>Experienced (1600+)</option>
            </select>
          </div>
          <button type="submit" class="btn btn-accent">Create Account</button>
        </form>
      </div>` : ''}

    <div class="grid grid-2">
      <div class="card">
        <h2>1. Account Preferences</h2>
        <form id="form-prefs" class="stack">
          <div class="grid grid-2">
            <div><label for="pf-name">Account Name</label><input id="pf-name" type="text" value="${esc(p.display_name)}"></div>
            <div><label for="pf-exp">Experience</label>
              <select id="pf-exp">
                <option value="beginner" ${p.experience_level === 'beginner' ? 'selected' : ''}>Beginner / Unrated</option>
                <option value="intermediate" ${p.experience_level === 'intermediate' ? 'selected' : ''}>Intermediate (900–1600)</option>
                <option value="experienced" ${p.experience_level === 'experienced' ? 'selected' : ''}>Experienced (1600+)</option>
              </select>
            </div>
          </div>
          <div class="grid grid-3">
            <div><label for="pf-lang">Language</label><input id="pf-lang" type="text" value="${esc(p.language)}"></div>
            <div><label for="pf-ed">Editor</label><input id="pf-ed" type="text" value="${esc(p.editor)}"></div>
            <div><label for="pf-tz">Local Timezone</label><input id="pf-tz" type="text" value="${esc(p.timezone)}" placeholder="e.g. Asia/Calcutta"></div>
          </div>
          <div class="grid grid-3">
            <div><label for="pf-min">Weekday min</label><input id="pf-min" type="number" min="15" max="360" value="${esc(p.weekday_minutes)}"></div>
            <div><label for="pf-ac-target">AtCoder goal</label><input id="pf-ac-target" type="number" min="400" max="3600" step="100" value="${esc(p.atcoder_target)}"></div>
            <div><label for="pf-cf">CF handle (opt)</label><input id="pf-cf" type="text" value="${esc(p.cf_handle)}" placeholder="Optional"></div>
          </div>
          <button type="submit" class="btn btn-accent">Save Preferences</button>
        </form>
      </div>

      <div class="card">
        <h2>2. Choose Starting Stage &amp; Level</h2>
        <p class="muted small">Pick your stage and practice band directly to complete setup immediately. Placement status: <strong>${esc(humanizePlacementStatus(p.placement_status))}</strong>.</p>
        <form id="form-manual-place" class="stack">
          <div class="grid grid-2">
            <div>
              <label for="mp-stage">Starting Stage</label>
              <select id="mp-stage">
                ${state.bootstrap.stages.map((s) => `<option value="${s.id}" ${(p.stage_override || p.starting_stage) === s.id ? 'selected' : ''}>Stage ${s.id} · ${esc(s.name)} (${esc(s.practiceBand)})</option>`).join('')}
              </select>
            </div>
            <div>
              <label for="mp-band">Initial Practice Band (CF)</label>
              <input id="mp-band" type="number" min="800" max="2600" step="100" value="${esc(p.practice_band)}">
            </div>
          </div>
          <button type="submit" class="btn btn-accent">Apply Starting Stage &amp; Complete Setup</button>
        </form>
      </div>
    </div>

    <div class="card">
      <h2>3. Ten-Minute C++20 Setup Check</h2>
      <p class="small">Compile a C++20 sum program locally, redirect an input file (<code>Sum.exe &lt; input.txt</code> in cmd.exe, or <code>Get-Content input.txt | .\\Sum.exe</code> in PowerShell), and check your three outputs.</p>
      <form id="form-setup-check" class="stack">
        <div class="grid grid-3">
          <div><label for="sc-1">Output for [3, -2, 9]</label><input id="sc-1" type="text" placeholder="Enter output"></div>
          <div><label for="sc-2">Output for empty (n = 0)</label><input id="sc-2" type="text" placeholder="Enter output"></div>
          <div><label for="sc-3">Output for [2000000000, 2000000000]</label><input id="sc-3" type="text" placeholder="Enter output"></div>
        </div>
        <div class="row">
          <label class="row" style="margin:0"><input id="sc-redir" type="checkbox" style="width:auto"> Redirected input from a file</label>
          <label class="row" style="margin:0"><input id="sc-idx" type="checkbox" style="width:auto"> Confirmed 0-based indexing</label>
          <label class="row" style="margin:0"><input id="sc-ovf" type="checkbox" style="width:auto"> Identified 32-bit signed overflow risk</label>
        </div>
        <div class="row">
          <button type="submit" class="btn btn-accent">Verify Setup Check</button>
          <button type="button" class="btn btn-warning" id="btn-setup-blocked">Blocked on Compiler -> Open A01 Walkthrough</button>
        </div>
      </form>
      <div id="setup-check-result"></div>
    </div>

    <div class="card">
      <h2>4. Adaptive Blind Level Probe (Tags Hidden)</h2>
      <p class="small muted">Probes up to 3 pairs of unseen CF tasks. Skipping a previously seen task replaces it at the same band with zero penalty. 2/2 moves +200, 0/2 moves -200, 1/2 holds.</p>
      <div class="row">
        <div style="width:220px"><label for="pl-start-rating">Starting estimate (optional)</label><input id="pl-start-rating" type="number" min="800" max="2400" step="100" placeholder="800 (unrated)"></div>
        <button type="button" class="btn btn-accent" id="btn-start-placement" style="margin-top:20px">Start Level Probe</button>
      </div>
      <div id="placement-area" style="margin-top:14px"></div>
    </div>
  `;

  const firstAccForm = root.querySelector('#form-create-first-account');
  if (firstAccForm) {
    firstAccForm.onsubmit = async (e) => {
      e.preventDefault();
      try {
        await api('/api/accounts', {
          method: 'POST',
          body: JSON.stringify({
            username: root.querySelector('#fa-name').value.trim(),
            language: root.querySelector('#fa-lang').value.trim() || 'C++20',
            experienceLevel: root.querySelector('#fa-exp').value,
            claimDefault: true
          })
        });
        toast('Account created! Now choose your starting stage or complete Setup & Level.');
        navigate('setup');
      } catch (err) { toast(err.message, 'error'); }
    };
  }

  root.querySelector('#btn-finish-setup').onclick = async () => {
    const nameInput = root.querySelector('#fa-name')?.value?.trim() || root.querySelector('#pf-name')?.value?.trim();
    if (!acc.accountCreated && nameInput) {
      await api('/api/accounts', {
        method: 'POST',
        body: JSON.stringify({
          username: nameInput,
          language: root.querySelector('#fa-lang')?.value?.trim() || p.language,
          experienceLevel: root.querySelector('#fa-exp')?.value || p.experience_level,
          claimDefault: true
        })
      });
    }
    await api('/api/setup/complete', { method: 'POST', body: '{}' });
    toast('Setup & Level complete! Reopen it anytime from Account.');
    navigate('today');
  };

  root.querySelector('#form-prefs').onsubmit = async (e) => {
    e.preventDefault();
    await api('/api/profile', {
      method: 'PATCH',
      body: JSON.stringify({
        display_name: root.querySelector('#pf-name').value.trim() || 'Learner',
        experience_level: root.querySelector('#pf-exp').value,
        language: root.querySelector('#pf-lang').value.trim() || 'C++20',
        editor: root.querySelector('#pf-ed').value.trim() || 'External Editor',
        timezone: root.querySelector('#pf-tz').value.trim() || 'UTC',
        weekday_minutes: Number(root.querySelector('#pf-min').value || 90),
        atcoder_target: Number(root.querySelector('#pf-ac-target').value || 2400),
        cf_handle: root.querySelector('#pf-cf').value.trim()
      })
    });
    toast('Preferences saved.');
    await refreshBootstrap();
  };

  root.querySelector('#form-manual-place').onsubmit = async (e) => {
    e.preventDefault();
    const res = await api('/api/placement/manual', {
      method: 'POST',
      body: JSON.stringify({
        startingStage: root.querySelector('#mp-stage').value,
        practiceBand: Number(root.querySelector('#mp-band').value)
      })
    });
    await api('/api/setup/complete', { method: 'POST', body: '{}' });
    toast(`Starting stage set to Stage ${res.profile.starting_stage} (CF ${res.profile.practice_band}). Setup & Level is now hidden under Account.`);
    navigate('today');
  };

  root.querySelector('#form-setup-check').onsubmit = async (e) => {
    e.preventDefault();
    const res = await api('/api/setup/check', {
      method: 'POST',
      body: JSON.stringify({
        sum10: root.querySelector('#sc-1').value,
        sumEmpty: root.querySelector('#sc-2').value,
        sumOverflow: root.querySelector('#sc-3').value,
        redirectOk: root.querySelector('#sc-redir').checked,
        indexingZeroBased: root.querySelector('#sc-idx').checked,
        overflow32Detected: root.querySelector('#sc-ovf').checked
      })
    });
    const box = root.querySelector('#setup-check-result');
    if (res.passed) {
      await api('/api/setup/complete', { method: 'POST', body: '{}' });
      box.innerHTML = `<div class="alert alert-ok"><strong>Setup check passed!</strong> Setup &amp; Level is complete and hidden from the sidebar. <button type="button" class="btn btn-sm btn-accent" data-go="today" style="margin-left:8px">Go to Today →</button></div>`;
      bindCommonLinks(box);
    } else {
      box.innerHTML = `<div class="alert alert-warn"><strong>Setup check incomplete.</strong> Routed to <strong>A01</strong> compiler walkthrough; timed placement deferred. <button type="button" class="btn btn-sm btn-accent" data-open-lesson="A01" style="margin-left:8px">Open A01</button></div>`;
      bindCommonLinks(box);
    }
    await refreshBootstrap();
  };

  root.querySelector('#btn-setup-blocked').onclick = async () => {
    await api('/api/setup/check', { method: 'POST', body: JSON.stringify({ sum10: '', redirectOk: false }) });
    toast('Routed to A01 compiler walkthrough.', 'warn');
    navigate('lesson', { lessonId: 'A01' });
  };

  root.querySelector('#btn-start-placement').onclick = async () => {
    const ratingVal = root.querySelector('#pl-start-rating').value;
    state.placementSession = await api('/api/placement/start', {
      method: 'POST',
      body: JSON.stringify({ currentRating: ratingVal ? Number(ratingVal) : null })
    });
    renderPlacementArea(root.querySelector('#placement-area'));
  };

  if (state.placementSession) renderPlacementArea(root.querySelector('#placement-area'));
  bindCommonLinks(root);
}

// ==================== ACCOUNT MANAGEMENT & TWO-STEP RESET MODAL ====================
function closeModal() {
  const modal = document.getElementById('modal-root');
  if (!modal) return;
  modal.classList.add('hidden');
  modal.innerHTML = '';
}

function openResetProgressModal(username) {
  const modal = document.getElementById('modal-root');
  if (!modal) return;

  const renderStep1 = () => {
    modal.innerHTML = `
      <div class="modal-dialog" role="document">
        <div class="eyebrow" style="color:var(--danger-text)">CONFIRM PROGRESS RESET</div>
        <h2 id="modal-title">Are you really sure about this?</h2>
        <p class="small" style="color:var(--text-soft);margin:8px 0 14px">
          Resetting <strong>${esc(username)}</strong> will clear all ladder days, attempts, reviews, contests, lessons, and level calibration, and restart your tracker at <strong>Day 1</strong> so you can choose Setup &amp; Level again.
        </p>
        <div class="row" style="justify-content:flex-end;gap:10px;margin-top:18px">
          <button type="button" class="btn" id="modal-reset-no">No</button>
          <button type="button" class="btn btn-danger" id="modal-reset-yes">Yes</button>
        </div>
      </div>
    `;
    modal.classList.remove('hidden');
    modal.querySelector('#modal-reset-no').onclick = closeModal;
    modal.querySelector('#modal-reset-yes').onclick = renderStep2;
    modal.querySelector('#modal-reset-no').focus();
  };

  const renderStep2 = () => {
    modal.innerHTML = `
      <div class="modal-dialog" role="document">
        <div class="eyebrow" style="color:var(--danger-text)">FINAL CONFIRMATION · STEP 2 OF 2</div>
        <h2 id="modal-title">Type RESET to confirm</h2>
        <p class="small" style="color:var(--text-soft);margin:8px 0 6px">
          Type <code>RESET</code> in the box below to wipe all progress for <strong>${esc(username)}</strong> and choose Setup &amp; Level again.
        </p>
        <input id="modal-reset-input" class="modal-reset-input" type="text" autocomplete="off" spellcheck="false" placeholder="Type RESET" aria-label="Type RESET to confirm progress reset">
        <div id="modal-reset-hint" class="small muted" style="margin-top:6px">Must match <code>RESET</code> exactly.</div>
        <div class="row" style="justify-content:flex-end;gap:10px;margin-top:18px">
          <button type="button" class="btn" id="modal-reset-cancel">Cancel</button>
          <button type="button" class="btn btn-danger" id="modal-reset-submit" disabled>Reset Progress</button>
        </div>
      </div>
    `;
    const input = modal.querySelector('#modal-reset-input');
    const submitBtn = modal.querySelector('#modal-reset-submit');
    const hint = modal.querySelector('#modal-reset-hint');

    const updateState = () => {
      const ok = input.value === 'RESET';
      submitBtn.disabled = !ok;
      hint.innerHTML = ok
        ? '<span style="color:var(--danger-text)">Confirmed. Click <strong>Reset Progress</strong> to wipe progress and reopen Setup &amp; Level.</span>'
        : 'Must match <code>RESET</code> exactly (all caps).';
    };
    input.oninput = updateState;
    input.onkeydown = (e) => {
      if (e.key === 'Enter' && input.value === 'RESET') submitBtn.click();
    };
    modal.querySelector('#modal-reset-cancel').onclick = closeModal;
    submitBtn.onclick = async () => {
      if (input.value !== 'RESET') return;
      submitBtn.disabled = true;
      submitBtn.textContent = 'Resetting…';
      try {
        await api('/api/account/reset', {
          method: 'POST',
          body: JSON.stringify({ confirmation: 'RESET' })
        });
        closeModal();
        state.ladder = { tab: 'days', phase: null, week: null, q: '', kind: '', blockPhase: 'all', blockQ: '' };
        state.placementSession = null;
        state.skipOnboarding = false;
        toast('All progress has been reset to Day 1. Choose your Setup & Level again.');
        navigate('setup');
      } catch (err) {
        toast(err.message, 'error');
        submitBtn.disabled = false;
        submitBtn.textContent = 'Reset Progress';
      }
    };
    input.focus();
  };

  modal.onclick = (e) => {
    if (e.target === modal) closeModal();
  };
  renderStep1();
}

async function renderAccount(root) {
  const data = await api('/api/accounts');
  const { account, profile: p, dayTracker, stats, contestActive } = data;
  const calDay = dayTracker?.calendarDay || 1;
  const initial = (account.username || p.display_name || 'L').trim().charAt(0).toUpperCase() || 'L';

  root.innerHTML = `
    <div class="page-header">
      <div class="eyebrow">LOCAL ACCOUNT · DAY ${esc(calDay)} TRACKING &amp; PROGRESS CONTROLS</div>
      <h1>Account</h1>
      <p>All your ladder days, Today tracking, lessons, attempts, and level calibration are saved inside your local account.</p>
    </div>

    ${contestActive ? '<div class="alert alert-warn small"><strong>Fair Mode Active:</strong> Switching accounts or resetting progress is locked while your timed contest is running.</div>' : ''}

    <div class="card hero-card">
      <div class="row-between" style="gap:16px">
        <div class="row" style="gap:14px">
          <div class="account-avatar-lg" aria-hidden="true">${esc(initial)}</div>
          <div>
            <div class="row" style="gap:8px">
              <h2 style="margin:0;font-size:1.35rem">${esc(account.username)}</h2>
              <span class="pill pill-ok">Active Account</span>
              <span class="pill pill-info">Day ${esc(calDay)}</span>
            </div>
            <div class="small muted" style="margin-top:4px">
              Started ${esc(account.startDate)} · Stage ${esc(p.stage_override || p.starting_stage)} · Practice Band CF ${esc(p.practice_band)} · ${esc(p.language)}
            </div>
          </div>
        </div>
        <div class="row">
          <button type="button" class="btn btn-accent" id="btn-rechoose-setup">Choose setup &amp; level again</button>
          <button type="button" class="btn btn-danger" id="btn-open-reset-modal" ${contestActive ? 'disabled' : ''}>Reset Progress</button>
        </div>
      </div>

      <div class="grid grid-4" style="margin-top:16px">
        <div class="kpi"><div class="kpi-label">Current Day</div><div class="kpi-val">Day ${esc(calDay)}</div><div class="kpi-sub">Auto-advances daily</div></div>
        <div class="kpi"><div class="kpi-label">Ladder Days Done</div><div class="kpi-val">${esc(stats.completedDays)}</div><div class="kpi-sub">of ${esc(dayTracker?.totalDays || 1918)} days</div></div>
        <div class="kpi"><div class="kpi-label">Attempts Logged</div><div class="kpi-val">${esc(stats.attempts)}</div><div class="kpi-sub">${esc(stats.contests)} timed contest(s)</div></div>
        <div class="kpi"><div class="kpi-label">Setup &amp; Level</div><div class="kpi-val">${p.setup_completed ? 'Complete' : 'Pending'}</div><div class="kpi-sub">${p.setup_completed ? 'Hidden from sidebar' : 'Visible in sidebar'}</div></div>
      </div>
    </div>

    <div class="grid grid-2" style="margin-bottom:16px">
      <div class="account-action-card">
        <div>
          <div class="eyebrow">LEVEL &amp; PREFERENCES</div>
          <h3 style="margin:6px 0 4px">Choose setup &amp; level again</h3>
          <p class="small muted" style="margin:0">
            Reopen Setup &amp; Level anytime to change your starting stage, CF practice band, compiler check, or run a fresh blind level probe — without losing any saved progress.
          </p>
        </div>
        <div class="row">
          <button type="button" class="btn btn-accent" id="btn-rechoose-setup-card">Choose setup &amp; level again →</button>
        </div>
      </div>

      <div class="account-action-card danger-zone">
        <div>
          <div class="eyebrow" style="color:var(--danger-text)">DANGER ZONE</div>
          <h3 style="margin:6px 0 4px">Reset entire progress</h3>
          <p class="small muted" style="margin:0">
            Wipes all ladder completions, attempts, reviews, contests, and lessons for <strong>${esc(account.username)}</strong>, resets back to Day 1, and lets you choose Setup &amp; Level from scratch. Requires two-step confirmation + typing <code>RESET</code>.
          </p>
        </div>
        <div class="row">
          <button type="button" class="btn btn-danger" id="btn-open-reset-modal-card" ${contestActive ? 'disabled' : ''}>Reset Progress</button>
        </div>
      </div>
    </div>

    <div class="account-workspace">
      <div class="card">
        <h2>Saved Accounts on This Device (${account.accounts.length})</h2>
        <p class="small muted">Each account has its own isolated SQLite database, Day 1 → Day N calendar tracker, ladder progress, and notebook.</p>
        <div class="stack" style="margin-top:12px">
          ${account.accounts.map((a) => `
            <div class="account-list-item ${a.isActive ? 'active' : ''}">
              <div class="row" style="gap:10px;min-width:0">
                <div class="account-avatar-sm" aria-hidden="true">${esc((a.username || 'L').charAt(0).toUpperCase())}</div>
                <div style="min-width:0">
                  <div><strong>${esc(a.username)}</strong> ${a.isActive ? '<span class="pill pill-ok" style="margin-left:6px">Active</span>' : ''}</div>
                  <div class="small muted">Started ${esc(a.startDate || (a.createdAt || '').slice(0, 10))}</div>
                </div>
              </div>
              <div>
                ${a.isActive
                  ? '<span class="small muted">Signed in</span>'
                  : `<button type="button" class="btn btn-sm btn-accent" data-switch-account="${esc(a.id)}" ${contestActive ? 'disabled' : ''}>Switch</button>`}
              </div>
            </div>
          `).join('')}
        </div>

        <form id="form-rename-account" class="row" style="margin-top:14px;gap:8px;align-items:flex-end">
          <div style="flex:1"><label for="acc-rename-input">Rename Active Account</label><input id="acc-rename-input" type="text" value="${esc(account.username)}" required></div>
          <button type="submit" class="btn btn-sm">Save Name</button>
        </form>
      </div>

      <div class="card">
        <h2>Create New Account</h2>
        <p class="small muted">Start a fresh local account beginning at Day 1 with its own Setup &amp; Level calibration.</p>
        <form id="form-new-account" class="stack" style="margin-top:10px">
          <div><label for="new-acc-name">Account Name</label><input id="new-acc-name" type="text" placeholder="e.g. Clay, Alt Practice..." required></div>
          <div><label for="new-acc-lang">Language</label><input id="new-acc-lang" type="text" value="${esc(p.language)}"></div>
          <div><label for="new-acc-exp">Experience Level</label>
            <select id="new-acc-exp">
              <option value="beginner">Beginner / Unrated</option>
              <option value="intermediate">Intermediate (900–1600)</option>
              <option value="experienced">Experienced (1600+)</option>
            </select>
          </div>
          <button type="submit" class="btn btn-accent" ${contestActive ? 'disabled' : ''}>Create Account &amp; Start Setup</button>
        </form>
      </div>
    </div>
  `;

  const goSetup = () => navigate('setup');
  root.querySelector('#btn-rechoose-setup').onclick = goSetup;
  root.querySelector('#btn-rechoose-setup-card').onclick = goSetup;

  const openReset = () => openResetProgressModal(account.username);
  const r1 = root.querySelector('#btn-open-reset-modal');
  const r2 = root.querySelector('#btn-open-reset-modal-card');
  if (r1) r1.onclick = openReset;
  if (r2) r2.onclick = openReset;

  root.querySelectorAll('[data-switch-account]').forEach((b) => {
    b.onclick = async () => {
      try {
        const res = await api(`/api/accounts/${encodeURIComponent(b.dataset.switchAccount)}/switch`, { method: 'POST', body: '{}' });
        state.ladder = { tab: 'days', phase: null, week: null, q: '', kind: '', blockPhase: 'all', blockQ: '' };
        state.placementSession = null;
        toast(`Switched to account "${res.account.username}".`);
        navigate(res.profile.setup_completed ? 'today' : 'setup');
      } catch (err) { toast(err.message, 'error'); }
    };
  });

  root.querySelector('#form-rename-account').onsubmit = async (e) => {
    e.preventDefault();
    const nextName = root.querySelector('#acc-rename-input').value.trim();
    if (!nextName) return;
    await api('/api/profile', { method: 'PATCH', body: JSON.stringify({ display_name: nextName }) });
    toast(`Account renamed to "${nextName}".`);
    navigate('account');
  };

  root.querySelector('#form-new-account').onsubmit = async (e) => {
    e.preventDefault();
    try {
      const res = await api('/api/accounts', {
        method: 'POST',
        body: JSON.stringify({
          username: root.querySelector('#new-acc-name').value.trim(),
          language: root.querySelector('#new-acc-lang').value.trim() || 'C++20',
          experienceLevel: root.querySelector('#new-acc-exp').value
        })
      });
      state.ladder = { tab: 'days', phase: null, week: null, q: '', kind: '', blockPhase: 'all', blockQ: '' };
      state.placementSession = null;
      toast(`Account "${res.account.username}" created! Complete Setup & Level to begin Day 1.`);
      navigate('setup');
    } catch (err) { toast(err.message, 'error'); }
  };
}

function renderPlacementArea(container) {
  const s = state.placementSession;
  if (!s) return;
  if (s.status === 'completed') {
    const missing = (s.missingPrereqs || []).map((m) => `${m.moduleId} (${m.title})`).join(', ');
    container.innerHTML = `
      <div class="alert alert-ok">
        <strong>Provisional Placement Complete:</strong> Stage <strong>${esc(s.provisionalStage)}</strong> · Practice Band <strong>CF ${esc(s.provisionalBand)}</strong>.
        <div class="small" style="margin-top:4px">${esc(s.reason || '')} Official ratings remain unchanged. Setup &amp; Level is now complete and hidden under Account.</div>
        ${missing ? `<div class="small" style="margin-top:4px"><strong>Unverified earlier prerequisites to review:</strong> ${esc(missing)}</div>` : ''}
        <div class="row" style="margin-top:10px"><button type="button" class="btn btn-sm btn-accent" data-go="today">Continue to Today →</button></div>
      </div>`;
    bindCommonLinks(container);
    return;
  }
  container.innerHTML = `
    <div class="card card-muted">
      <h3>Round ${s.roundIndex} of ${s.maxRounds} · Probe Band CF ${s.currentBand} (${s.timeBudgetMinPerProblem}m per task, tags hidden)</h3>
      ${s.reason ? `<p class="small muted">${esc(s.reason)}</p>` : ''}
      <form id="form-pl-round" class="stack">
        ${s.activePair.map((prob, i) => `
          <div class="card" style="margin:0">
            <div class="row-between">
              <div><strong>Task ${i + 1}: ${esc(prob.title)}</strong> <span class="pill">Tags hidden</span> ${prob.hasOfflineReading ? '<span class="pill pill-ok">Offline statement</span>' : ''}</div>
              <button type="button" class="btn btn-sm btn-accent" data-pl-read="${esc(prob.id)}" data-pl-slot="${i}">Read Offline Statement</button>
            </div>
            <div id="pl-stmt-${i}" class="hidden" style="margin-top:10px"></div>
            <div class="row" style="margin-top:8px">
              <label class="row" style="margin:0"><input type="checkbox" name="ac_${i}" style="width:auto"> Independent solve (AC)</label>
              <label class="row" style="margin:0"><input type="checkbox" name="reason_${i}" style="width:auto"> Proof / invariant explained</label>
              <label class="row" style="margin:0"><input type="checkbox" name="seen_${i}" style="width:auto"> Already seen before (replace without penalty)</label>
            </div>
          </div>
        `).join('')}
        <button type="submit" class="btn btn-accent">Submit Round ${s.roundIndex}</button>
      </form>
      <details style="margin-top:12px">
        <summary class="small muted" style="cursor:pointer;font-weight:600">External Judge Links (Optional Online Submission)</summary>
        <div class="row" style="margin-top:8px">
          ${s.activePair.map((prob, i) => `<a class="btn btn-sm" href="${esc(prob.url)}" target="_blank" rel="noopener noreferrer">Task ${i + 1}: ${esc(prob.platform)} ${esc(prob.externalId)} Judge ↗</a>`).join('')}
        </div>
      </details>
    </div>
  `;
  container.querySelectorAll('[data-pl-read]').forEach((btn) => {
    btn.onclick = async () => {
      const slot = container.querySelector(`#pl-stmt-${btn.dataset.plSlot}`);
      if (!slot.classList.contains('hidden')) {
        slot.classList.add('hidden');
        btn.textContent = 'Read Offline Statement';
        return;
      }
      slot.classList.remove('hidden');
      slot.innerHTML = '<p class="small muted">Loading offline statement…</p>';
      btn.textContent = 'Hide Statement';
      try {
        const stmt = await api(`/api/problems/statement?id=${encodeURIComponent(btn.dataset.plRead)}&spoilerFree=1`);
        slot.innerHTML = stmt.available && stmt.kind === 'html'
          ? `<div class="statement-body">${stmt.html}</div>`
          : `<div class="alert alert-info small">${esc(stmt.reason || 'Offline statement unavailable.')}</div>`;
      } catch (err) {
        slot.innerHTML = `<div class="alert alert-danger small">${esc(err.message)}</div>`;
      }
    };
  });
  container.querySelector('#form-pl-round').onsubmit = async (e) => {
    e.preventDefault();
    const outcomes = s.activePair.map((prob, i) => ({
      problemId: prob.id,
      independentAc: e.target.querySelector(`[name="ac_${i}"]`).checked,
      reasoningVerified: e.target.querySelector(`[name="reason_${i}"]`).checked,
      skippedSeen: e.target.querySelector(`[name="seen_${i}"]`).checked
    }));
    state.placementSession = await api(`/api/placement/${encodeURIComponent(s.id)}/round`, {
      method: 'POST',
      body: JSON.stringify({ outcomes })
    });
    renderPlacementArea(container);
    await refreshBootstrap();
  };
}

// ==================== 3. PATH (COMPACT STAGE TABS & READY FILTER — R01-17) ====================
async function renderPath(root) {
  const { stages, modules, contestActive } = await api('/api/modules');
  const filter = state.pathStageFilter;
  const visibleModules = filter === 'ready'
    ? modules.filter((m) => m.isAuthored)
    : filter === 'all'
      ? modules
      : modules.filter((m) => m.stage === filter);

  root.innerHTML = `
    <div class="page-header">
      <div class="eyebrow">CURRICULUM PATH · 96 MODULES ACROSS STAGES A–G</div>
      <h1>Skill Path &amp; Lessons</h1>
      <p>Filter to ready interactive lessons or browse any stage's syllabus and prerequisite graph.</p>
    </div>

    ${contestActive ? '<div class="alert alert-warn small"><strong>Fair Mode Active:</strong> Opening lessons is locked while your timed round is running.</div>' : ''}

    <div class="row" style="margin-bottom:14px">
      <button type="button" class="btn btn-sm ${filter === 'ready' ? 'btn-accent' : ''}" data-stage-tab="ready">Ready Lessons (5)</button>
      ${stages.map((s) => `<button type="button" class="btn btn-sm ${filter === s.id ? 'btn-accent' : ''}" data-stage-tab="${s.id}">Stage ${s.id}</button>`).join('')}
      <button type="button" class="btn btn-sm ${filter === 'all' ? 'btn-accent' : ''}" data-stage-tab="all">All 96 Modules</button>
    </div>

    <div class="card">
      <div class="grid-auto-cards">
        ${visibleModules.map((m) => `
          <div class="module-tile ${m.isAuthored ? 'authored' : ''}">
            <div class="row-between">
              <strong>${esc(m.id)} · ${esc(m.title)}</strong>
              ${m.id === 'B08' ? '<span class="pill pill-ok">Worked Pilot ★</span>' : m.isAuthored ? '<span class="pill pill-ok">Ready</span>' : '<span class="pill">Syllabus spec</span>'}
            </div>
            <div class="muted small">Requires: ${m.prerequisites.length ? m.prerequisites.join(', ') : 'Start here'}${m.learnCount ? ` · <span class="pill" style="padding:1px 6px;font-size:0.7rem">◫ Learn (${m.learnCount})</span>` : ''}</div>
            <div class="row-between" style="margin-top:auto;padding-top:6px">
              ${statusPill(m.progressStatus)}
              <button type="button" class="btn btn-sm ${m.isAuthored ? 'btn-accent' : ''}" data-open-lesson="${esc(m.id)}" ${contestActive ? 'disabled' : ''}>Open</button>
            </div>
          </div>
        `).join('')}
      </div>
    </div>
  `;

  root.querySelectorAll('[data-stage-tab]').forEach((b) => {
    b.onclick = () => { state.pathStageFilter = b.dataset.stageTab; renderPath(root); };
  });
  bindCommonLinks(root);
}

// ==================== 4. 12-PART LESSON VIEW (R01-02, R01-03, R01-05, R01-10, R01-16, R01-20) ====================
async function renderLesson(root, moduleId) {
  const data = await api(`/api/lessons/${encodeURIComponent(moduleId)}?authorMode=${state.lessonAuthorMode ? '1' : '0'}`);
  state.activeLessonTitle = data.module ? `${data.module.id} · ${data.module.title}` : moduleId;

  // R01-05: Clean Fair Mode locked view (never exposes previously unlocked hints, code, or proof!)
  if (data.fairModeLocked) {
    root.innerHTML = `
      <div class="page-header">
        <div class="eyebrow">FAIR MODE LOCKED</div>
        <h1>${esc(data.module.id)} · ${esc(data.module.title)}</h1>
        <p>${esc(data.message)}</p>
      </div>
      <div class="card">
        <button type="button" class="btn btn-accent" data-go="contests">Return to Active Contest Room →</button>
      </div>
    `;
    bindCommonLinks(root);
    return;
  }

  const { module: mod, resources, practiceTasks, poolSufficiency, authored, progress } = data;
  let lessonLearnRefs = [];
  try {
    const ml = await api(`/api/learn/module-links?module=${encodeURIComponent(moduleId)}`);
    lessonLearnRefs = ml.targets || [];
  } catch { lessonLearnRefs = []; }
  state.traceData = authored?.defaultTrace || null;
  state.traceStep = 0;
  if (authored) {
    state.lessonInputs[moduleId] = structuredClone(authored.intuition.defaultInput);
  }

  const unlockedProof = Boolean(state.lessonPredictionUnlocked[moduleId] || state.lessonOpenExplore[moduleId] || state.lessonAuthorMode);

  root.innerHTML = `
    <div class="page-header">
      <div class="row-between">
        <div>
          <div class="eyebrow">STAGE ${esc(mod.stage)} · ${mod.isAuthored ? 'INTERACTIVE LESSON' : 'SYLLABUS SPECIFICATION (CONTENT PENDING)'}</div>
          <h1>${esc(mod.id)} · ${esc(mod.title)}</h1>
          <p>Prerequisites: ${mod.prerequisites.length ? mod.prerequisites.map((p) => `<button type="button" class="btn btn-sm" style="padding:2px 7px;margin-right:4px" data-open-lesson="${esc(p)}">${esc(p)}</button>`).join('') : 'None — start here'}</p>
        </div>
        <div class="row">
          <span id="lesson-header-status">${statusPill(progress.status)}</span>
          <button type="button" class="btn btn-sm ${state.lessonAuthorMode ? 'btn-warning' : ''}" id="btn-toggle-author">
            ${state.lessonAuthorMode ? 'Author Mode: ON' : 'Learner Mode'}
          </button>
          <button type="button" class="btn btn-sm" data-go="path">← Back to Path</button>
        </div>
      </div>
    </div>

    ${lessonLearnRefs.length ? `
      <div class="card card-muted lesson-learn-refs">
        <div class="eyebrow" style="margin-bottom:6px">STUDY REFERENCES IN LEARN</div>
        <div class="row" style="gap:8px;flex-wrap:wrap">
          ${lessonLearnRefs.map((t) => `<a class="learn-chip" href="#" data-learn-target="${esc(t.id)}">◫ ${esc(t.id)} · ${esc(t.title)}${t.level !== null ? ` (L${t.level})` : ''}</a>`).join('')}
        </div>
      </div>` : ''}

    ${authored ? `
      <div class="section-nav" aria-label="Lesson section navigation">
        <a class="btn btn-sm" href="#sec-ready">1. Readiness</a>
        <a class="btn btn-sm" href="#sec-predict">2. Predict</a>
        <a class="btn btn-sm" href="#sec-trace">3. Trace</a>
        <a class="btn btn-sm" href="#sec-code">4. Code &amp; Errors</a>
        <a class="btn btn-sm" href="#sec-practice">5. Practice &amp; Labs</a>
        <a class="btn btn-sm" href="#sec-exam">6. Mastery Exam</a>
      </div>` : ''}

    ${authored ? `
      <details class="card card-muted" style="padding:10px 14px">
        <summary style="cursor:pointer;font-weight:600" class="small">Local test &amp; verification notes</summary>
        <p class="small muted" style="margin:6px 0 0">${esc(authored.verificationNote)}</p>
      </details>`
      : `<div class="alert alert-warn small"><strong>Syllabus specification only:</strong> Full interactive lesson content has not been authored yet. Use the study resources and blueprint below to self-study.</div>`}

    <details class="card">
      <summary style="cursor:pointer;font-weight:700">External Study References (${resources.length} primary &amp; alternative links)</summary>
      <div class="row" style="margin-top:10px">
        ${resources.map((r, i) => `<a class="btn btn-sm" href="${esc(r.url)}" target="_blank" rel="noopener noreferrer">${i + 1}. ${esc(r.title)} <span class="pill" style="margin-left:4px">${esc(r.provenanceTag)}</span> ↗</a>`).join('')}
      </div>
    </details>

    ${authored ? renderAuthoredTwelveParts(mod, authored, practiceTasks, poolSufficiency, progress, unlockedProof) : renderBlueprintTwelveParts(mod, practiceTasks)}
  `;

  root.querySelector('#btn-toggle-author').onclick = () => {
    state.lessonAuthorMode = !state.lessonAuthorMode;
    renderLesson(root, moduleId);
  };
  bindCommonLinks(root);
  if (authored) bindAuthoredLessonInteractions(root, moduleId, authored, unlockedProof);
}

function renderBlueprintTwelveParts(mod, practiceTasks) {
  const entries = Object.entries(mod.lessonBlueprint);
  return `
    <div class="grid grid-2">
      ${entries.map(([label, text], idx) => `
        <div class="part-card">
          <div class="part-num">${String(idx + 1).padStart(2, '0')} · ${esc(label)}</div>
          <p class="small" style="margin:4px 0 0">${esc(text)}</p>
        </div>
      `).join('')}
    </div>
    ${practiceTasks.length ? `
      <div class="card">
        <h3>Mapped Practice Pool (${practiceTasks.length} tasks)</h3>
        <div class="table-wrap"><table>
          <thead><tr><th>ID</th><th>Title</th><th>Series</th><th>Objective</th><th>Action</th></tr></thead>
          <tbody>
            ${practiceTasks.map((t) => `
              <tr>
                <td><code>${esc(t.id)}</code></td>
                <td>${esc(t.title)}</td>
                <td>${esc(t.series)}</td>
                <td class="small muted">${t.spoilersHidden ? 'Hidden in Learner Mode' : esc(t.objective)}</td>
                <td><button type="button" class="btn btn-sm btn-accent" data-open-problem="${esc(t.id)}">Practice</button></td>
              </tr>
            `).join('')}
          </tbody>
        </table></div>
      </div>` : ''}
  `;
}

function renderAuthoredTwelveParts(mod, a, practiceTasks, poolSufficiency, progress, unlockedProof) {
  return `
    <!-- 01 Readiness -->
    <div class="part-card" id="sec-ready">
      <div class="row-between">
        <div class="part-num">1 · Readiness Check</div>
        <span id="badge-readiness">${progress.readiness_passed ? '<span class="pill pill-ok">✓ Passed</span>' : '<span class="pill">Check required</span>'}</span>
      </div>
      <form id="form-readiness" class="stack" style="margin-top:8px">
        ${a.readinessQuestions.map((q, idx) => `
          <div>
            <label for="rq_${esc(q.id)}">${idx + 1}. ${esc(q.prompt)}</label>
            ${q.type === 'choice'
              ? `<select id="rq_${esc(q.id)}" name="${esc(q.id)}">
                  <option value="">— Select answer —</option>
                  ${q.options.map((o) => `<option value="${esc(o)}" ${progress.readiness_answers?.[q.id] === o ? 'selected' : ''}>${esc(o)}</option>`).join('')}
                </select>`
              : `<input id="rq_${esc(q.id)}" name="${esc(q.id)}" type="text" value="${esc(progress.readiness_answers?.[q.id] || '')}" placeholder="Enter your answer">`}
            ${q.expected ? `<div class="small muted">Author key: <code>${esc(q.expected)}</code></div>` : ''}
          </div>
        `).join('')}
        <div class="row"><button type="submit" class="btn btn-accent btn-sm">Check Readiness</button></div>
      </form>
      <div id="readiness-feedback"></div>
    </div>

    <!-- 02 Prediction Gate (R01-16) -->
    <div class="part-card" id="sec-predict">
      <div class="row-between">
        <div class="part-num">2 · Predict First, Then Derive</div>
        <button type="button" class="btn btn-sm" id="btn-open-explore">${state.lessonOpenExplore[mod.id] ? 'Open Exploration: ON' : 'Open Exploration Mode'}</button>
      </div>
      <p>${esc(a.intuition.prompt)}</p>
      <form id="form-predict" class="row" style="margin-top:8px">
        <div style="flex:1;min-width:200px"><label for="pred-val">${esc(a.intuition.predictionPrompt)}</label><input id="pred-val" type="text" placeholder="Your prediction before seeing proof"></div>
        <button type="submit" class="btn btn-accent btn-sm" style="margin-top:20px">Check Prediction &amp; Unlock Proof</button>
      </form>
      <div id="predict-feedback"></div>

      ${unlockedProof ? `
        <div class="grid grid-2" style="margin-top:12px">
          <div class="card card-muted" style="margin:0">
            <h3>Formal Model &amp; Setup</h3>
            <p class="small">${esc(a.theory)}</p>
          </div>
          <div class="card card-muted" style="margin:0">
            <h3>Proof &amp; Complexity</h3>
            <p class="small">${esc(a.proof)}</p>
          </div>
        </div>`
      : `<div class="alert alert-info small" style="margin-top:10px">Proof, theory, and future trace rows stay hidden until you submit a prediction above (or switch on Open Exploration Mode).</div>`}
    </div>

    <!-- 03 Interactive Trace Visualizer (R01-10) -->
    <div class="part-card" id="sec-trace" tabindex="0" aria-label="Interactive trace visualizer. Left and Right arrow keys step through rows.">
      <div class="row-between">
        <div class="part-num">3 · Interactive Trace Visualizer (Keyboard: ← / → / R)</div>
        <span id="badge-trace">${progress.trace_verified ? '<span class="pill pill-ok">✓ Demonstration checked</span>' : '<span class="pill">Explore &amp; check</span>'}</span>
      </div>
      <div id="trace-controls" class="row" style="margin:8px 0"></div>
      <div id="trace-visual" class="trace-stage"></div>
      <div class="table-wrap" id="trace-table-wrap"></div>
      <div class="row" style="margin-top:8px">
        <button type="button" class="btn btn-sm" id="btn-trace-prev">← Back</button>
        <button type="button" class="btn btn-sm btn-accent" id="btn-trace-next">Step Forward →</button>
        <button type="button" class="btn btn-sm" id="btn-trace-reset">Reset</button>
        <button type="button" class="btn btn-sm btn-accent" id="btn-trace-verify">Verify Edited Trace Steps</button>
      </div>
      <div id="trace-verify-msg"></div>
    </div>

    <!-- 04 Implementation & Errors -->
    <div class="part-card" id="sec-code">
      <div class="part-num">4 · C++20 Implementation &amp; Common Counterexamples</div>
      <p class="small">${esc(a.implementation.prompt)}</p>
      <div class="small muted">Compile command: <code>${esc(a.implementation.compileCommand)}</code></div>
      <div class="grid grid-2" style="margin-top:8px">
        <div><label>Sample stdin</label><pre>${esc(a.implementation.sampleInput)}</pre></div>
        <div><label>Expected stdout</label><pre>${esc(a.implementation.sampleOutput)}</pre></div>
      </div>
      <details style="margin:8px 0">
        <summary style="cursor:pointer;font-weight:600">Optional C++20 Scaffold</summary>
        <pre>${esc(a.implementation.scaffold)}</pre>
      </details>
      <div id="ref-code-area">
        ${a.implementation.referenceRevealed
          ? `<h4>Reference C++20 Code (Disclosed — linked practice tasks marked assisted)</h4><pre>${esc(a.implementation.referenceCode)}</pre>
             <details><summary style="cursor:pointer;font-weight:600">Local Differential Test Harness</summary><pre>${esc(a.implementation.harnessCode)}</pre></details>`
          : `<div class="alert alert-warn small"><strong>Reference code is hidden.</strong> Write your solution from a blank file first. Revealing the code marks this module's mapped practice tasks as assisted.
               <div style="margin-top:8px"><button type="button" class="btn btn-sm btn-warning" id="btn-reveal-ref">Reveal Reference Code (Marks Assisted)</button></div>
             </div>`}
      </div>

      <h3 style="margin-top:14px">Common Errors &amp; Minimal Counterexamples</h3>
      <div class="grid grid-2">
        ${a.commonErrors.map((e) => `
          <div class="card card-muted" style="margin:0">
            <strong>${esc(e.title)}</strong>
            <div class="small" style="margin:4px 0"><strong>Failing case:</strong> <code>${esc(e.badCase)}</code></div>
            <div class="small muted">${esc(e.diagnosis)}</div>
            <div class="small" style="margin-top:4px"><strong>Fix:</strong> ${esc(e.fix)}</div>
          </div>
        `).join('')}
      </div>

      <h3 style="margin-top:14px">Progressive Hints (${a.hintsUnlockedCount} / ${a.totalHints} unlocked)</h3>
      <div class="stack" style="margin:8px 0">
        ${a.unlockedHints.length === 0 ? '<p class="muted small">No hints unlocked yet.</p>'
          : a.unlockedHints.map((h) => `<div class="alert alert-info small" style="margin:0">${esc(h)}</div>`).join('')}
      </div>
      <div class="row">
        ${[1, 2, 3, 4].map((lvl) => `<button type="button" class="btn btn-sm ${lvl <= a.hintsUnlockedCount ? '' : 'btn-warning'}" data-unlock-hint="${lvl}" ${lvl <= a.hintsUnlockedCount ? 'disabled' : ''}>Unlock Hint ${lvl}</button>`).join('')}
      </div>

      <div class="card card-muted" style="margin-top:12px">
        <strong>Harder Variation:</strong> <span class="small">${esc(a.variation)}</span>
        ${mod.id === 'B08' ? `
          <div class="row" style="margin-top:8px">
            <div style="flex:1"><label for="b08-del-in">Machines (delay:period)</label><input id="b08-del-in" type="text" value="2:3, 0:5"></div>
            <div style="width:110px"><label for="b08-del-t">Target</label><input id="b08-del-t" type="number" value="4" min="0"></div>
            <button type="button" class="btn btn-sm btn-accent" id="btn-b08-delayed" style="margin-top:20px">Compute Delayed Bound</button>
          </div>
          <div id="b08-delayed-out" class="small" style="margin-top:6px"></div>` : ''}
      </div>
    </div>

    <!-- 05 Practice, Pool Sufficiency & Practical Labs (R01-03) -->
    <div class="part-card" id="sec-practice">
      <div class="part-num">5 · Practice Pool, Reservations &amp; Practical Labs</div>
      ${poolSufficiency?.shortage ? `
        <div class="alert alert-warn small">
          <strong>Pool Sufficiency Notice:</strong> ${esc(poolSufficiency.shortage)}
          <div style="margin-top:8px"><button type="button" class="btn btn-sm btn-accent" id="btn-reserve-skill">Reserve 3 Unseen Tasks for ${esc(mod.id)}</button></div>
        </div>` : ''}
      ${poolSufficiency?.reservedForSkill?.length ? `
        <div class="alert alert-info small">
          <strong>Reserved unseen tasks for ${esc(mod.id)}:</strong>
          ${poolSufficiency.reservedForSkill.map((id) => `<button type="button" class="btn btn-sm" style="margin-left:6px" data-open-problem="${esc(id)}">${esc(id)}</button>`).join('')}
        </div>` : ''}

      ${practiceTasks.length ? `
        <div class="table-wrap"><table>
          <thead><tr><th>ID</th><th>Title</th><th>Role</th><th>Eligibility</th><th>Action</th></tr></thead>
          <tbody>
            ${practiceTasks.map((t) => `
              <tr>
                <td><code>${esc(t.id)}</code></td>
                <td>${esc(t.title)}</td>
                <td><span class="pill ${t.exposedByCurriculum ? 'pill-warn' : ''}">${esc(t.role)}</span></td>
                <td class="small">${t.exposedByCurriculum ? 'Guided / exposed example (not unseen transfer)' : 'Mapped candidate'}</td>
                <td><button type="button" class="btn btn-sm btn-accent" data-open-problem="${esc(t.id)}">Open Practice</button></td>
              </tr>
            `).join('')}
          </tbody>
        </table></div>` : ''}

      ${a.labRequirements ? `
        <h3 style="margin-top:12px">Practical Lab Exercises (2 distinct + 1 delayed demo >= 7 days later)</h3>
        <div class="stack">
          ${a.labRequirements.exercises.map((ex) => {
            const done = (progress.lab_completions || []).find((c) => c.exerciseId === ex.id);
            return `
              <div class="card card-muted" style="margin:0">
                <div class="row-between">
                  <strong>${esc(ex.id)} · ${esc(ex.title)}</strong>
                  ${done ? '<span class="pill pill-ok">✓ Recorded</span>' : `<span class="pill">${ex.isDelayedDemo ? '7+ day delayed demo' : 'Lab exercise'}</span>`}
                </div>
                <p class="small muted" style="margin:4px 0 8px">${esc(ex.prompt)}</p>
                <form class="form-lab stack" data-lab-id="${esc(ex.id)}">
                  <div class="grid grid-2">
                    <input type="text" name="codeEvidence" placeholder="Paste compile command / key code snippet (>=15 chars)" required>
                    <input type="text" name="testSummary" placeholder="Local test outputs observed (>=8 chars)" required>
                  </div>
                  <div><button type="submit" class="btn btn-sm btn-accent">Log Lab Evidence</button></div>
                </form>
              </div>`;
          }).join('')}
        </div>` : ''}
    </div>

    <!-- 06 Mastery Exam (R01-02: Unrated defaults + Required Evidence + Alternate Variant on Author Mode!) -->
    <div class="part-card" id="sec-exam">
      <div class="row-between">
        <div class="part-num">6 · Mastery Exam (Requires Evidence + >= 8/10 Rubric)</div>
        <span id="badge-exam">${progress.exam_passed ? `<span class="pill pill-ok">✓ Passed (${progress.exam_score}/10)</span>` : progress.exam_score !== null ? `<span class="pill pill-danger">Needs repair (${progress.exam_score}/10)</span>` : '<span class="pill">Not attempted</span>'}</span>
      </div>
      ${a.exam.primaryRetiredByAuthorMode ? `<div class="alert alert-warn small"><strong>Primary exam retired as practice</strong> because Author Mode was opened. Complete the Alternate Fresh Exam below for mastery credit.</div>` : ''}
      <p class="small"><strong>${a.exam.variant === 'alternate' ? 'Alternate Fresh Exam:' : 'Exam Prompt:'}</strong> ${esc(a.exam.prompt)}</p>
      ${a.exam.expectedAnswer ? `<div class="alert alert-warn small"><strong>Author Key:</strong> <code>${esc(a.exam.expectedAnswer)}</code></div>` : ''}
      ${a.exam.primaryKeyRetiredNote ? `<div class="alert alert-info small">${esc(a.exam.primaryKeyRetiredNote)}</div>` : ''}

      <form id="form-exam" class="stack">
        <div><label for="ex-ans">Computed answer (verified server-side)</label><input id="ex-ans" type="text" placeholder="Enter exact answer"></div>
        <div class="grid grid-2">
          <div><label for="ex-proof">Written invariant &amp; proof (required)</label><textarea id="ex-proof" placeholder="State why the invariant holds and why the algorithm terminates..."></textarea></div>
          <div><label for="ex-comp">Time &amp; auxiliary space complexity (required)</label><textarea id="ex-comp" placeholder="State O(...) time and space in input parameters..."></textarea></div>
        </div>
        <div class="grid grid-2">
          <div><label for="ex-ce">Overflow or failure counterexample (required)</label><textarea id="ex-ce" placeholder="Give a minimal failing input for a wrong approach and the repair..."></textarea></div>
          <div><label for="ex-code">Local implementation / test run evidence (required)</label><textarea id="ex-code" placeholder="Paste your key function or compile + test outputs..."></textarea></div>
        </div>
        ${a.exam.requireFields.includes('delayedStartText') ? `
          <div><label for="ex-delay">B08 Delayed-start adaptation (required)</label><textarea id="ex-delay" placeholder="Write the delayed-start contribution formula, feasible upper bound, and monotonicity argument..."></textarea></div>` : ''}
        <div class="grid grid-5">
          ${['model', 'proof', 'complexity', 'implementation', 'debugging'].map((dim) => `
            <div>
              <label for="rub_${dim}">${dim[0].toUpperCase() + dim.slice(1)} (0–2)</label>
              <select id="rub_${dim}">
                <option value="">— Rate —</option>
                <option value="2">2 · Full</option>
                <option value="1">1 · Partial</option>
                <option value="0">0 · Missing</option>
              </select>
            </div>
          `).join('')}
        </div>
        <div><button type="submit" class="btn btn-accent">Submit Mastery Exam</button></div>
      </form>
      <div id="exam-feedback"></div>
    </div>
  `;
}

function bindAuthoredLessonInteractions(root, moduleId, authored, unlockedProof) {
  // Restore persisted exam draft (R01-11)
  api(`/api/drafts?key=${encodeURIComponent(`exam:${moduleId}`)}`).then(({ draft }) => {
    if (!draft?.payload) return;
    const map = { '#ex-ans': 'answer', '#ex-proof': 'proofText', '#ex-comp': 'complexityText', '#ex-ce': 'counterexampleText', '#ex-code': 'codeEvidence', '#ex-delay': 'delayedStartText' };
    for (const [sel, k] of Object.entries(map)) {
      const el = root.querySelector(sel);
      if (el && draft.payload[k]) el.value = draft.payload[k];
    }
  }).catch(() => {});

  const saveExamDraft = () => {
    const payload = {
      answer: root.querySelector('#ex-ans')?.value || '',
      proofText: root.querySelector('#ex-proof')?.value || '',
      complexityText: root.querySelector('#ex-comp')?.value || '',
      counterexampleText: root.querySelector('#ex-ce')?.value || '',
      codeEvidence: root.querySelector('#ex-code')?.value || '',
      delayedStartText: root.querySelector('#ex-delay')?.value || ''
    };
    api('/api/drafts', { method: 'POST', body: JSON.stringify({ key: `exam:${moduleId}`, payload }) }).catch(() => {});
  };
  root.querySelectorAll('#form-exam input, #form-exam textarea').forEach((el) => {
    el.addEventListener('change', saveExamDraft);
  });

  // 1. Readiness submit (R01-20: immediately syncs badge!)
  root.querySelector('#form-readiness').onsubmit = async (e) => {
    e.preventDefault();
    try {
      const answers = {};
      for (const q of authored.readinessQuestions) answers[q.id] = e.target.querySelector(`[name="${q.id}"]`).value;
      const res = await api(`/api/lessons/${encodeURIComponent(moduleId)}/readiness`, { method: 'POST', body: JSON.stringify({ answers }) });
      const fb = root.querySelector('#readiness-feedback');
      if (res.passed) {
        root.querySelector('#badge-readiness').innerHTML = '<span class="pill pill-ok">✓ Passed</span>';
        fb.innerHTML = `<div class="alert alert-ok small"><strong>Readiness passed!</strong> Proceed to Predict &amp; Trace.</div>`;
      } else {
        fb.innerHTML = `<div class="alert alert-danger small"><strong>Review needed:</strong><ul>${res.results.filter((r) => !r.correct).map((r) => `<li>${esc(r.repairHint)} <button type="button" class="btn btn-sm" data-open-lesson="${esc(r.repairModule)}">Repair in ${esc(r.repairModule)}</button></li>`).join('')}</ul></div>`;
        bindCommonLinks(fb);
      }
    } catch (err) { toast(err.message, 'error'); }
  };

  // 2. Prediction Gate & Open Exploration toggle (R01-16)
  root.querySelector('#btn-open-explore').onclick = () => {
    state.lessonOpenExplore[moduleId] = !state.lessonOpenExplore[moduleId];
    renderLesson(root, moduleId);
  };
  root.querySelector('#form-predict').onsubmit = async (e) => {
    e.preventDefault();
    try {
      const val = root.querySelector('#pred-val').value;
      const res = await api(`/api/lessons/${encodeURIComponent(moduleId)}/predict`, { method: 'POST', body: JSON.stringify({ prediction: val }) });
      state.lessonPredictionUnlocked[moduleId] = true;
      toast(res.feedback, res.correct ? 'info' : 'warn');
      renderLesson(root, moduleId);
    } catch (err) { toast(err.message, 'error'); }
  };

  // 3. Interactive Trace Visualizer (R01-10: sends edited inputs + exact displayed rows!)
  renderTraceControls(root, moduleId);
  renderTraceView(root, moduleId, unlockedProof);

  const stepPrev = () => { if (state.traceStep > 0) { state.traceStep--; renderTraceView(root, moduleId, unlockedProof); } };
  const stepNext = () => {
    const maxStep = (state.traceData?.rows?.length || 1) - 1;
    if (state.traceStep < maxStep) { state.traceStep++; renderTraceView(root, moduleId, unlockedProof); }
  };
  const stepReset = () => { state.traceStep = 0; renderTraceView(root, moduleId, unlockedProof); };

  root.querySelector('#btn-trace-prev').onclick = stepPrev;
  root.querySelector('#btn-trace-next').onclick = stepNext;
  root.querySelector('#btn-trace-reset').onclick = stepReset;
  root.querySelector('#sec-trace').onkeydown = (e) => {
    if (['INPUT', 'TEXTAREA', 'SELECT'].includes(e.target.tagName)) return;
    if (e.key === 'ArrowRight') { e.preventDefault(); stepNext(); }
    else if (e.key === 'ArrowLeft') { e.preventDefault(); stepPrev(); }
    else if (e.key.toLowerCase() === 'r') { e.preventDefault(); stepReset(); }
  };

  root.querySelector('#btn-trace-verify').onclick = async () => {
    try {
      const res = await api(`/api/lessons/${encodeURIComponent(moduleId)}/trace`, {
        method: 'POST',
        body: JSON.stringify({
          inputs: state.lessonInputs[moduleId],
          rows: state.traceData.rows
        })
      });
      const msg = root.querySelector('#trace-verify-msg');
      if (res.verified) {
        root.querySelector('#badge-trace').innerHTML = '<span class="pill pill-ok">✓ Demonstration checked</span>';
        msg.innerHTML = `<div class="alert alert-ok small"><strong>Trace steps verified!</strong> Result = ${esc(res.answer)} (${esc(res.rowCount)} step(s) checked independently on server).</div>`;
      } else {
        msg.innerHTML = `<div class="alert alert-danger small"><strong>Verification failed:</strong> ${esc(res.error)}</div>`;
      }
    } catch (err) { toast(err.message, 'error'); }
  };

  // 4. Reveal Reference & Hints (R01-11: save exam draft BEFORE re-render!)
  const revealBtn = root.querySelector('#btn-reveal-ref');
  if (revealBtn) {
    revealBtn.onclick = async () => {
      try {
        saveExamDraft();
        await api(`/api/lessons/${encodeURIComponent(moduleId)}/hint`, { method: 'POST', body: JSON.stringify({ level: 4 }) });
        toast('Reference code disclosed; mapped tasks marked assisted.', 'warn');
        renderLesson(root, moduleId);
      } catch (err) { toast(err.message, 'error'); }
    };
  }
  root.querySelectorAll('[data-unlock-hint]').forEach((btn) => {
    btn.onclick = async () => {
      try {
        saveExamDraft();
        const lvl = Number(btn.dataset.unlockHint);
        await api(`/api/lessons/${encodeURIComponent(moduleId)}/hint`, { method: 'POST', body: JSON.stringify({ level: lvl }) });
        toast(`Hint ${lvl} unlocked.`);
        renderLesson(root, moduleId);
      } catch (err) { toast(err.message, 'error'); }
    };
  });

  // B08 delayed-start checker
  const delayedBtn = root.querySelector('#btn-b08-delayed');
  if (delayedBtn) {
    delayedBtn.onclick = async () => {
      try {
        const raw = root.querySelector('#b08-del-in').value.split(',').map((s) => s.trim()).filter(Boolean);
        const machines = raw.map((pair) => {
          const [d, p] = pair.split(':').map((x) => Number(x.trim()));
          return { delay: d || 0, period: p || 1 };
        });
        const target = Number(root.querySelector('#b08-del-t').value || 0);
        const res = await api('/api/lessons/B08/trace', { method: 'POST', body: JSON.stringify({ action: 'compute', delayed: true, machines, target }) });
        root.querySelector('#b08-delayed-out').innerHTML = `<strong>Earliest feasible time:</strong> ${esc(res.answer)} (${res.rows.length} steps).`;
      } catch (err) { toast(err.message, 'error'); }
    };
  }

  // 5. Reserve unseen tasks & Lab exercises (R01-03)
  const reserveBtn = root.querySelector('#btn-reserve-skill');
  if (reserveBtn) {
    reserveBtn.onclick = async () => {
      try {
        const res = await api(`/api/lessons/${encodeURIComponent(moduleId)}/reserve`, { method: 'POST', body: JSON.stringify({ count: 3 }) });
        toast(`Reserved ${res.reserved.length} unseen task(s) for ${moduleId}.`);
        renderLesson(root, moduleId);
      } catch (err) { toast(err.message, 'error'); }
    };
  }
  root.querySelectorAll('.form-lab').forEach((form) => {
    form.onsubmit = async (e) => {
      e.preventDefault();
      try {
        const res = await api(`/api/lessons/${encodeURIComponent(moduleId)}/lab`, {
          method: 'POST',
          body: JSON.stringify({
            exerciseId: form.dataset.labId,
            codeEvidence: form.querySelector('[name="codeEvidence"]').value,
            testSummary: form.querySelector('[name="testSummary"]').value
          })
        });
        if (!res.recorded) {
          toast(res.error, 'warn');
        } else {
          toast(`Lab ${res.exerciseId} recorded (${res.gate.statusLabel}).`);
          renderLesson(root, moduleId);
        }
      } catch (err) { toast(err.message, 'error'); }
    };
  });

  // 6. Mastery Exam submit (R01-02 + R01-20 instant header & badge sync!)
  root.querySelector('#form-exam').onsubmit = async (e) => {
    e.preventDefault();
    try {
      const res = await api(`/api/lessons/${encodeURIComponent(moduleId)}/exam`, {
        method: 'POST',
        body: JSON.stringify({
          answer: root.querySelector('#ex-ans').value,
          proofText: root.querySelector('#ex-proof').value,
          complexityText: root.querySelector('#ex-comp').value,
          counterexampleText: root.querySelector('#ex-ce').value,
          codeEvidence: root.querySelector('#ex-code').value,
          delayedStartText: root.querySelector('#ex-delay')?.value || '',
          rubric: {
            model: root.querySelector('#rub_model').value,
            proof: root.querySelector('#rub_proof').value,
            complexity: root.querySelector('#rub_complexity').value,
            implementation: root.querySelector('#rub_implementation').value,
            debugging: root.querySelector('#rub_debugging').value
          }
        })
      });
      const fb = root.querySelector('#exam-feedback');
      fb.innerHTML = `<div class="alert ${res.passed ? 'alert-ok' : 'alert-warn'} small"><strong>${res.passed ? `Passed (${res.totalScore}/${res.maxScore})` : res.totalScore === null ? 'Incomplete Evidence' : `Needs Repair (${res.totalScore}/${res.maxScore})`}:</strong> ${esc(res.feedback)}</div>`;
      // Immediately sync badges with zero stale state!
      if (res.gate) {
        root.querySelector('#lesson-header-status').innerHTML = statusPill(res.gate.status);
      }
      if (res.passed) {
        root.querySelector('#badge-exam').innerHTML = `<span class="pill pill-ok">✓ Passed (${res.totalScore}/10)</span>`;
      } else if (res.totalScore !== null) {
        root.querySelector('#badge-exam').innerHTML = `<span class="pill pill-danger">Needs repair (${res.totalScore}/10)</span>`;
      }
    } catch (err) { toast(err.message, 'error'); }
  };
}

function renderTraceControls(root, moduleId) {
  const box = root.querySelector('#trace-controls');
  const unlocked = Boolean(state.lessonPredictionUnlocked[moduleId] || state.lessonOpenExplore[moduleId] || state.lessonAuthorMode);

  if (moduleId === 'B08') {
    box.innerHTML = `
      <div style="width:170px"><label for="tr-periods">Machine periods</label><input id="tr-periods" type="text" value="3, 5"></div>
      <div style="width:110px"><label for="tr-target">Target</label><input id="tr-target" type="number" min="0" value="4"></div>
      <button type="button" class="btn btn-sm" id="btn-tr-apply" style="margin-top:20px">Update Input</button>
      <div style="flex:1;min-width:190px"><label for="tr-slider">Probe time t = <span id="tr-slider-val">6</span></label><input id="tr-slider" type="range" min="0" max="12" value="6" style="width:100%"></div>
    `;
    box.querySelector('#btn-tr-apply').onclick = async () => {
      const periods = box.querySelector('#tr-periods').value.split(',').map((x) => Number(x.trim())).filter((n) => n > 0);
      const target = Number(box.querySelector('#tr-target').value || 0);
      if (periods.length === 0) return toast('Enter positive comma-separated periods.', 'error');
      state.lessonInputs[moduleId] = { periods, target };
      state.traceData = await api('/api/lessons/B08/trace', { method: 'POST', body: JSON.stringify({ action: 'compute', periods, target }) });
      state.traceStep = 0;
      const maxT = Math.min(1000, Math.max(12, Number(state.traceData.answer) * 2));
      box.querySelector('#tr-slider').max = String(maxT);
      renderTraceView(root, moduleId, unlocked);
    };
    box.querySelector('#tr-slider').oninput = (e) => {
      const t = Number(e.target.value);
      box.querySelector('#tr-slider-val').textContent = String(t);
      const periods = state.traceData.periods.map(Number);
      const counts = periods.map((p) => Math.floor(t / p));
      const sum = counts.reduce((a, b) => a + b, 0);
      const target = Number(state.traceData.target);
      const el = root.querySelector('#slider-live-readout');
      if (el) el.textContent = `At t = ${t}: per-machine counts [${counts.join(' + ')}] = ${sum} (${sum >= target ? 'Feasible' : `Below ${target}`})`;
    };
  } else if (moduleId === 'A01' || moduleId === 'A03') {
    const def = moduleId === 'A01' ? '3, -2, 9' : '8, 3, 7, 10';
    box.innerHTML = `
      <div style="width:240px"><label for="tr-arr">Input sequence</label><input id="tr-arr" type="text" value="${def}"></div>
      <button type="button" class="btn btn-sm" id="btn-tr-apply" style="margin-top:20px">Update Sequence</button>
    `;
    box.querySelector('#btn-tr-apply').onclick = async () => {
      const values = box.querySelector('#tr-arr').value.split(',').map((x) => Number(x.trim())).filter((n) => !Number.isNaN(n));
      state.lessonInputs[moduleId] = { values };
      state.traceData = await api(`/api/lessons/${moduleId}/trace`, { method: 'POST', body: JSON.stringify({ action: 'compute', values }) });
      state.traceStep = 0;
      renderTraceView(root, moduleId, unlocked);
    };
  } else if (moduleId === 'A02') {
    box.innerHTML = `
      <div style="width:140px"><label for="tr-n">Start n</label><input id="tr-n" type="number" min="1" max="1000000" value="3"></div>
      <button type="button" class="btn btn-sm" id="btn-tr-apply" style="margin-top:20px">Trace n</button>
    `;
    box.querySelector('#btn-tr-apply').onclick = async () => {
      const n = Number(box.querySelector('#tr-n').value || 3);
      state.lessonInputs[moduleId] = { n };
      state.traceData = await api('/api/lessons/A02/trace', { method: 'POST', body: JSON.stringify({ action: 'compute', n }) });
      state.traceStep = 0;
      renderTraceView(root, moduleId, unlocked);
    };
  } else if (moduleId === 'A04') {
    box.innerHTML = `
      <div style="width:300px"><label for="tr-sizes">Input sizes n (comma separated)</label><input id="tr-sizes" type="text" value="10, 20, 40, 100, 1000, 10000, 100000"></div>
      <button type="button" class="btn btn-sm" id="btn-tr-apply" style="margin-top:20px">Update Sizes</button>
    `;
    box.querySelector('#btn-tr-apply').onclick = async () => {
      const sizes = box.querySelector('#tr-sizes').value.split(',').map((x) => Number(x.trim())).filter((n) => n > 0);
      if (sizes.length === 0) return toast('Enter positive sizes.', 'error');
      state.lessonInputs[moduleId] = { sizes };
      state.traceData = await api('/api/lessons/A04/trace', { method: 'POST', body: JSON.stringify({ action: 'compute', sizes }) });
      state.traceStep = 0;
      renderTraceView(root, moduleId, unlocked);
    };
  }
}

function renderTraceView(root, moduleId, unlockedAll = false) {
  const visual = root.querySelector('#trace-visual');
  const wrap = root.querySelector('#trace-table-wrap');
  const data = state.traceData;
  if (!data || !data.rows || data.rows.length === 0) {
    visual.innerHTML = `<p class="small">Result = <strong>${esc(data?.answer ?? '0')}</strong> (zero target returns 0 immediately).</p>`;
    wrap.innerHTML = '';
    return;
  }
  const idx = Math.max(0, Math.min(state.traceStep, data.rows.length - 1));
  const row = data.rows[idx];
  // R01-16: Hide future rows until stepped OR unlocked via prediction / Open Exploration Mode!
  const visibleRows = unlockedAll ? data.rows : data.rows.slice(0, idx + 1);

  if (moduleId === 'B08') {
    visual.innerHTML = `
      <div class="row-between">
        <div><strong>Step ${row.step} of ${data.rows.length}</strong> · Bounds before: <code>${esc(row.boundsBefore)}</code> → Probe <code>mid = ${esc(row.probe)}</code></div>
        <span class="pill ${row.feasible ? 'pill-ok' : 'pill-warn'}">${row.feasible ? '✓ Feasible -> hi = mid' : `× ${esc(row.decision)} -> lo = mid`}</span>
      </div>
      <div class="small" style="margin-top:6px">Counts at t = ${esc(row.probe)}: <strong>${esc(row.countsText)}</strong> = <strong>${esc(row.total)}</strong> (target ${esc(data.target)}) → Bounds after: <code>${esc(row.boundsAfter)}</code></div>
      <div id="slider-live-readout" class="small muted" style="margin-top:4px">${unlockedAll ? `Minimal feasible answer: ${esc(data.answer)}.` : 'Step forward to reveal remaining rows, or submit your prediction above.'}</div>
    `;
    wrap.innerHTML = `<table>
      <thead><tr><th>Step</th><th>Bounds before</th><th>Probe</th><th>Counts</th><th>Decision</th><th>Bounds after</th></tr></thead>
      <tbody>${visibleRows.map((r, i) => `<tr class="${i === idx ? 'active-row' : ''}"><td>${r.step}</td><td><code>${esc(r.boundsBefore)}</code></td><td>${esc(r.probe)}</td><td>${esc(r.countsText)}</td><td>${esc(r.decision)}</td><td><code>${esc(r.boundsAfter)}</code></td></tr>`).join('')}</tbody>
    </table>`;
  } else if (moduleId === 'A01') {
    visual.innerHTML = `<strong>Step ${row.step}:</strong> Read <code>${esc(row.readValue)}</code> · Accumulator ${esc(row.accumulatorBefore)} → <strong>${esc(row.accumulatorAfter)}</strong> · <em>${esc(row.invariant)}</em>`;
    wrap.innerHTML = `<table><thead><tr><th>Step</th><th>Cursor</th><th>Read</th><th>Acc Before</th><th>Acc After</th><th>Invariant</th></tr></thead><tbody>
      ${visibleRows.map((r, i) => `<tr class="${i === idx ? 'active-row' : ''}"><td>${r.step}</td><td>${r.cursor}</td><td>${esc(r.readValue)}</td><td>${esc(r.accumulatorBefore)}</td><td>${esc(r.accumulatorAfter)}</td><td>${esc(r.invariant)}</td></tr>`).join('')}
    </tbody></table>`;
  } else if (moduleId === 'A02') {
    visual.innerHTML = `<strong>Step ${row.step}:</strong> Current <code>n = ${esc(row.current)}</code> · Branch: <strong>${esc(row.branch)}</strong> · Next: <code>${esc(row.next)}</code>`;
    wrap.innerHTML = `<table><thead><tr><th>Step</th><th>Current n</th><th>Branch</th><th>Next</th><th>Emitted</th></tr></thead><tbody>
      ${visibleRows.slice(0, 40).map((r, i) => `<tr class="${i === idx ? 'active-row' : ''}"><td>${r.step}</td><td>${esc(r.current)}</td><td>${esc(r.branch)}</td><td>${esc(r.next)}</td><td>${esc(r.emitted)}</td></tr>`).join('')}
    </tbody></table>`;
  } else if (moduleId === 'A03') {
    visual.innerHTML = `<strong>Step ${row.step} (i=${row.index}):</strong> Original <code>${esc(row.original)}</code> → Adjusted <strong>${esc(row.adjusted)}</strong> (+${esc(row.delta)}) · Total cost: <strong>${esc(row.totalCost)}</strong>`;
    wrap.innerHTML = `<table><thead><tr><th>Step</th><th>Original</th><th>Running Max Before</th><th>Adjusted</th><th>Cost +</th><th>Total Cost</th></tr></thead><tbody>
      ${visibleRows.map((r, i) => `<tr class="${i === idx ? 'active-row' : ''}"><td>${r.step}</td><td>${esc(r.original)}</td><td>${esc(r.runningMaxBefore)}</td><td>${esc(r.adjusted)}</td><td>${esc(r.delta)}</td><td>${esc(r.totalCost)}</td></tr>`).join('')}
    </tbody></table>`;
  } else if (moduleId === 'A04') {
    visual.innerHTML = `<strong>n = ${row.n}:</strong> Linear = ${row.linearOps} · O(n log n) ≈ ${row.nlognOps} · Exact pairs n(n-1)/2 = <strong>${row.quadraticOps}</strong> (${esc(row.verdictHint)})`;
    wrap.innerHTML = `<table><thead><tr><th>n</th><th>Linear O(n)</th><th>O(n log n) est.</th><th>Exact pairs n(n-1)/2</th><th>Rough 1s Heuristic</th></tr></thead><tbody>
      ${visibleRows.map((r, i) => `<tr class="${i === idx ? 'active-row' : ''}"><td>${r.n}</td><td>${r.linearOps}</td><td>${r.nlognOps}</td><td>${r.quadraticOps}</td><td>${esc(r.verdictHint)}</td></tr>`).join('')}
    </tbody></table>`;
  }
}

// ==================== 5. PROBLEM LIBRARY (OFFLINE LIBRARY + SEPARATE EXTERNAL LINKS SECTION) ====================
async function renderLibrary(root) {
  const f = state.libraryFilters;
  const inv = state.bootstrap.inventory;
  const cols = state.bootstrap.collections || [];
  const isExternalSection = f.scope === 'external';
  const offlineCount = inv.offlineReadingsCount || inv.totalProblems;
  const externalCount = inv.externalOnlyCount ?? Math.max(0, (inv.fullLibraryProblems || 0) - offlineCount);

  const visibleCols = f.scope === 'offline'
    ? cols.filter((c) => Number(c.offline_readings) > 0)
    : f.scope === 'external'
      ? cols.filter((c) => Number(c.judge_records) - Number(c.offline_readings) > 0)
      : cols;

  const qs = new URLSearchParams({
    scope: f.scope,
    platform: f.platform,
    stage: f.stage,
    status: f.status,
    difficulty: f.difficulty || '',
    minRating: f.minRating,
    maxRating: f.maxRating,
    blindOnly: f.blindOnly ? '1' : '0',
    q: f.q,
    spoilerFree: f.spoilerFree ? '1' : '0',
    page: String(f.page || 1),
    pageSize: '100'
  });
  const data = await api(`/api/problems?${qs}`);

  const pageSize = data.pageSize || 100;
  const totalPages = Math.max(1, Math.ceil(data.total / pageSize));
  const curPage = Math.max(1, Math.min(data.page || 1, totalPages));
  const startIdx = (curPage - 1) * pageSize;
  const pageItems = data.problems;

  root.innerHTML = `
    <div class="page-header">
      <div class="eyebrow">${isExternalSection ? 'EXTERNAL LINKS SECTION · ONLINE JUDGE RECORDS' : `OFFLINE PROBLEM LIBRARY · ${Number(offlineCount).toLocaleString()} FULL STATEMENTS READY IN-APP`}</div>
      <h1>${isExternalSection ? 'External Judge Links Library' : 'Offline Problem Library'}</h1>
      <p>${isExternalSection
        ? `These ${Number(externalCount).toLocaleString()} records link out to official online judges (including DMOJ, oj.uz, LeetCode Premium, and remaining archive items without downloaded offline statements).`
        : `${Number(offlineCount).toLocaleString()} full offline statements across ${cols.filter((c) => Number(c.offline_readings) > 0).length || 11} platforms — click any task to read and practice directly inside Summit 2.0.`}</p>
    </div>

    <div class="row" style="margin-bottom:12px">
      <button type="button" class="btn btn-sm ${f.scope === 'offline' ? 'btn-accent' : ''}" data-lib-scope="offline">Offline Library (${Number(offlineCount).toLocaleString()})</button>
      <button type="button" class="btn btn-sm ${f.scope === 'baseline' ? 'btn-accent' : ''}" data-lib-scope="baseline">Curriculum Baseline (${inv.baselineProblems || 604})</button>
      <button type="button" class="btn btn-sm ${f.scope === 'external' ? 'btn-warning' : ''}" data-lib-scope="external">External Links Only (${Number(externalCount).toLocaleString()})</button>
    </div>

    ${isExternalSection ? `<div class="alert alert-info small"><strong>Separate External Links Section:</strong> Problems listed here do not have offline statements bundled yet. Click <strong>Judge ↗</strong> to read on the official judge or <strong>Log Attempt</strong> to record your notebook &amp; timer locally.</div>` : ''}

    <div class="card">
      <div class="grid grid-5">
        <div><label for="lib-q">Search (title, code)</label><input id="lib-q" type="text" value="${esc(f.q)}" placeholder="Title or code..."></div>
        <div><label for="lib-plat">Collection / Platform</label>
          <select id="lib-plat">
            <option value="">All ${visibleCols.length || 11} platforms</option>
            ${visibleCols.length > 0
              ? visibleCols.map((c) => {
                  const cnt = f.scope === 'offline'
                    ? Number(c.offline_readings)
                    : f.scope === 'external'
                      ? Math.max(0, Number(c.judge_records) - Number(c.offline_readings))
                      : Number(c.judge_records);
                  return `<option value="${esc(c.name)}" ${f.platform === c.name ? 'selected' : ''}>${esc(c.name)} (${cnt.toLocaleString()})</option>`;
                }).join('')
              : ['CSES', 'AtCoder', 'Codeforces'].map((name) => `<option value="${name}" ${f.platform === name ? 'selected' : ''}>${name}</option>`).join('')}
          </select>
        </div>
        <div><label for="lib-diff">Difficulty</label>
          <select id="lib-diff">
            <option value="">Any difficulty</option>
            ${['Easy', 'Medium', 'Hard', 'Expert', 'Master', 'Grandmaster'].map((t) => `<option value="${t}" ${f.difficulty === t ? 'selected' : ''}>${t}</option>`).join('')}
          </select>
        </div>
        <div><label for="lib-status">Honest Status</label>
          <select id="lib-status">
            <option value="">Any status</option>
            <option value="unknown" ${f.status === 'unknown' ? 'selected' : ''}>Unseen</option>
            <option value="independent" ${f.status === 'independent' ? 'selected' : ''}>Independent solve</option>
            <option value="assisted" ${f.status === 'assisted' ? 'selected' : ''}>Assisted solve</option>
            <option value="imported" ${f.status === 'imported' ? 'selected' : ''}>Imported coverage</option>
            <option value="attempted" ${f.status === 'attempted' ? 'selected' : ''}>Attempted (Non-AC)</option>
          </select>
        </div>
        <div class="grid grid-2" style="gap:6px">
          <div><label for="lib-min">Min rating</label><input id="lib-min" type="number" value="${esc(f.minRating)}" placeholder="800"></div>
          <div><label for="lib-max">Max rating</label><input id="lib-max" type="number" value="${esc(f.maxRating)}" placeholder="2600"></div>
        </div>
      </div>

      <div class="row-between" style="margin-top:10px">
        <div class="row">
          <label class="row small" style="margin:0"><input id="lib-blind" type="checkbox" style="width:auto" ${f.blindOnly ? 'checked' : ''}> Blind pool only</label>
        </div>
        <div class="row">
          <button type="button" class="btn btn-sm ${data.spoilerFree ? 'btn-accent' : 'btn-warning'}" id="btn-lib-spoiler" ${data.contestActive ? 'disabled' : ''}>
            ${data.spoilerFree ? 'Spoiler-Free: ON' : 'Spoilers Visible'}
          </button>
          <button type="button" class="btn btn-sm btn-accent" id="btn-lib-apply">Search &amp; Filter</button>
        </div>
      </div>

      <div style="margin:12px 0 4px">
        <p class="small muted" style="margin:0">Showing ${data.total === 0 ? 0 : (startIdx + 1).toLocaleString()}–${(startIdx + pageItems.length).toLocaleString()} of <strong>${Number(data.total).toLocaleString()}</strong> matching tasks (Page ${curPage.toLocaleString()} of ${totalPages.toLocaleString()}).</p>
      </div>
      <div class="table-wrap">
        <table>
          <thead><tr><th>Title</th><th>Series / Platform</th><th>Difficulty</th><th>Status</th>${data.spoilerFree ? '' : '<th>Tags / Module / Objective</th>'}<th>Action</th></tr></thead>
          <tbody>
            ${pageItems.map((p) => `
              <tr>
                <td>
                  <button type="button" class="title-link" data-open-problem="${esc(p.id)}">${esc(p.title)}</button>
                  ${p.access === 'Premium' ? ' <span class="pill pill-warn">Premium</span>' : ''}
                </td>
                <td class="small muted">${esc(p.series || p.platform)}</td>
                <td>${difficultyPill(p)}</td>
                <td>${statusPill(p.status)}</td>
                ${data.spoilerFree ? '' : `<td class="small muted">${p.home ? `<strong>${esc(p.home)}</strong> · ` : ''}${esc(p.objective || (p.tags || []).join(', ') || p.role)}</td>`}
                <td class="row">
                  <button type="button" class="btn btn-sm btn-accent" style="white-space:nowrap" data-open-problem="${esc(p.id)}">${p.hasOfflineReading ? 'Read &amp; Practice' : 'Open Notebook'}</button>
                  ${(!p.hasOfflineReading || isExternalSection) ? `<a class="btn btn-sm" style="white-space:nowrap" href="${esc(p.url)}" target="_blank" rel="noopener noreferrer">Judge ↗</a>` : ''}
                </td>
              </tr>
            `).join('')}
          </tbody>
        </table>
      </div>
      <div class="row-between" style="margin-top:14px">
        <p class="small muted" style="margin:0">Page <strong>${curPage.toLocaleString()}</strong> of ${totalPages.toLocaleString()} · ${pageItems.length} shown</p>
        <div class="row">
          <button type="button" class="btn btn-sm" id="btn-lib-prev" ${curPage <= 1 ? 'disabled' : ''}>← Prev</button>
          <button type="button" class="btn btn-sm btn-accent" id="btn-lib-next" ${curPage >= totalPages ? 'disabled' : ''}>Next →</button>
        </div>
      </div>
    </div>

    ${cols.length > 0 ? `
      <details class="card">
        <summary style="cursor:pointer;font-weight:700">${cols.length} Collections Coverage Breakdown (${Number(offlineCount).toLocaleString()} Offline · ${Number(externalCount).toLocaleString()} External Links)</summary>
        <div class="table-wrap" style="margin-top:10px">
          <table>
            <thead><tr><th>Collection</th><th>Offline Statements</th><th>External Links Only</th><th>Total Indexed</th><th>Editorial Refs</th></tr></thead>
            <tbody>
              ${cols.map((c) => {
                const off = Number(c.offline_readings || 0);
                const tot = Number(c.judge_records || 0);
                const ext = Math.max(0, tot - off);
                return `
                  <tr>
                    <td><strong>${esc(c.name)}</strong></td>
                    <td><strong>${off.toLocaleString()}</strong></td>
                    <td class="muted">${ext.toLocaleString()}</td>
                    <td class="muted">${tot.toLocaleString()}</td>
                    <td>${Number(c.solution_refs || 0).toLocaleString()}</td>
                  </tr>`;
              }).join('')}
            </tbody>
          </table>
        </div>
      </details>` : ''}
  `;

  const applyFilters = () => {
    f.q = root.querySelector('#lib-q').value;
    f.platform = root.querySelector('#lib-plat').value;
    f.difficulty = root.querySelector('#lib-diff').value;
    f.status = root.querySelector('#lib-status').value;
    f.minRating = root.querySelector('#lib-min').value;
    f.maxRating = root.querySelector('#lib-max').value;
    f.blindOnly = root.querySelector('#lib-blind').checked;
    f.page = 1;
    renderLibrary(root);
  };
  root.querySelectorAll('[data-lib-scope]').forEach((b) => {
    b.onclick = () => {
      const qEl = root.querySelector('#lib-q');
      if (qEl) f.q = qEl.value;
      f.scope = b.dataset.libScope;
      f.platform = '';
      f.page = 1;
      renderLibrary(root);
    };
  });
  root.querySelector('#btn-lib-apply').onclick = applyFilters;
  root.querySelector('#lib-q').onkeydown = (e) => { if (e.key === 'Enter') applyFilters(); };
  root.querySelector('#btn-lib-spoiler').onclick = () => { f.spoilerFree = !f.spoilerFree; renderLibrary(root); };
  root.querySelector('#btn-lib-prev').onclick = () => { if (f.page > 1) { f.page--; window.scrollTo({ top: 0, behavior: 'smooth' }); renderLibrary(root); } };
  root.querySelector('#btn-lib-next').onclick = () => { if (f.page < totalPages) { f.page++; window.scrollTo({ top: 0, behavior: 'smooth' }); renderLibrary(root); } };
  bindCommonLinks(root);
}

// ==================== 6. PRACTICE & NOTEBOOK (IN-APP OFFLINE READER + GATED EDITORIALS + DRAFTS) ====================
async function renderPractice(root, problemId) {
  const [data, stmt] = await Promise.all([
    api(`/api/problems/detail?id=${encodeURIComponent(problemId)}&spoilerFree=1`),
    api(`/api/problems/statement?id=${encodeURIComponent(problemId)}&spoilerFree=1`).catch(() => ({ available: false }))
  ]);
  const { problem: prob, aliases = [], attempts, timer, knownAssistance, draft, contestActive, offlineLibraryAvailable } = data;
  state.activeProblemTitle = prob.title || prob.id;
  let elapsed = timer?.elapsedSec || 0;
  const saved = draft?.payload || {};
  const minAssistRank = ASSISTANCE_RANK[knownAssistance] || 0;
  const defaultAssist = minAssistRank > 0 ? knownAssistance : (saved.assistanceLevel || '');

  root.innerHTML = `
    <div class="page-header">
      <div class="row-between">
        <div>
          <div class="eyebrow">PRACTICE &amp; NOTEBOOK · ${esc(prob.platform)}${prob.access === 'Premium' ? ' · PREMIUM' : ''}</div>
          <h1>${esc(prob.id)} · ${esc(prob.title)}</h1>
          <p>Read the offline problem statement below, code locally in your editor, and log your honest attempt.${aliases.length ? ` Mirrored alias: ${esc(aliases.join(', '))}.` : ''}</p>
        </div>
        <div class="row">
          ${prob.hasEditorial && !contestActive ? `<button type="button" class="btn btn-warning" id="btn-open-editorial">Unlock Editorial (Marks Assisted)</button>` : ''}
          <button type="button" class="btn" data-go="library">← Library</button>
        </div>
      </div>
    </div>
    <div class="practice-workspace">
      <div class="practice-statement-col">
        <div id="editorial-reveal-slot"></div>
        ${stmt?.available && stmt.kind === 'html' ? `
          <details class="card" open>
            <summary style="cursor:pointer;font-weight:700;margin-bottom:8px">Offline Problem Statement (${esc(stmt.format)} · Spoilers &amp; Hints Stripped)</summary>
            <div class="statement-body">${stmt.html}</div>
          </details>`
        : stmt?.available && stmt.kind === 'pdf' ? `
          <div class="card">
            <div class="row-between" style="margin-bottom:8px">
              <h3>Offline IOI Task PDF</h3>
              <a class="btn btn-sm btn-accent" href="${esc(stmt.pdfUrl)}" target="_blank" rel="noopener noreferrer">Open Full PDF ↗</a>
            </div>
            <iframe src="${esc(stmt.pdfUrl)}" title="Offline IOI Problem PDF" style="width:100%;height:70vh;border:1px solid var(--border);border-radius:10px;background:#fff"></iframe>
          </div>`
        : `<div class="alert alert-info small"><strong>External Link Record:</strong> ${esc(stmt?.reason || 'No offline statement is bundled for this record.')} See the <strong>External Links</strong> section on the right to open the official judge page.</div>`}
      </div>

      <div class="practice-work-col">
        <div id="ide-mount-slot"></div>
        ${minAssistRank > 0 ? `<div class="alert alert-warn small"><strong>Prior disclosure recorded (${esc(knownAssistance)}):</strong> Because hints or reference code for this task's lesson were already revealed, this attempt is automatically marked assisted (coverage + Day 1 review) and cannot count as an independent fresh solve.</div>` : ''}

        <div class="card">
          <div class="row-between">
            <div>
              <h2 style="margin-bottom:2px">Persistent Attempt Timer</h2>
              <p class="small muted" style="margin:0">Status: <strong>${esc(timer?.status || 'Not started')}</strong> · Paused time excluded.</p>
            </div>
            <div class="clock-readout" id="practice-clock" style="font-size:1.75rem">${fmtSec(elapsed)}</div>
          </div>
          <div class="row" style="margin-top:10px">
            <button type="button" class="btn btn-sm btn-accent" id="btn-t-start">${timer?.status === 'running' ? 'Running' : timer?.status === 'paused' ? 'Resume' : 'Start Timer'}</button>
            <button type="button" class="btn btn-sm" id="btn-t-pause" ${timer?.status !== 'running' ? 'disabled' : ''}>Pause</button>
            <button type="button" class="btn btn-sm btn-danger" id="btn-t-reset-ask" ${!timer ? 'disabled' : ''}>Reset…</button>
            ${!contestActive ? `<button type="button" class="btn btn-sm" id="btn-practice-stuck">Stuck? → Learn</button>` : ''}
          </div>
        </div>

        <div class="card">
          <h2>Log Honest Attempt</h2>
          <form id="form-attempt" class="stack">
            <div class="grid grid-2">
              <div><label for="at-verdict">Verdict (required)</label>
                <select id="at-verdict" required>
                  <option value="">— Select verdict —</option>
                  ${['AC', 'WA', 'TLE', 'MLE', 'RE', 'CE', 'Timeout'].map((v) => `<option value="${v}" ${saved.verdict === v ? 'selected' : ''}>${v}</option>`).join('')}
                </select>
              </div>
              <div><label for="at-cause">Error Cause</label>
                <select id="at-cause">
                  <option value="">None / Clean</option>
                  ${['math_model', 'missed_observation', 'wrong_answer', 'time_limit', 'runtime_error', 'contest_strategy'].map((c) => `<option value="${c}" ${saved.errorCause === c ? 'selected' : ''}>${c.replaceAll('_', ' ')}</option>`).join('')}
                </select>
              </div>
            </div>
            <div><label for="at-assist">Highest Assistance Used (required)</label>
              <select id="at-assist" required>
                <option value="">— Select assistance —</option>
                ${[
                  ['none', 'None (Solo / Unaided)'],
                  ['hint_1', 'Hint 1 (Question)'],
                  ['hint_2', 'Hint 2 (Structural clue)'],
                  ['hint_3', 'Hint 3 (Proof)'],
                  ['editorial', 'Full Editorial'],
                  ['code', 'Reference Code']
                ].map(([val, label]) => `<option value="${val}" ${defaultAssist === val ? 'selected' : ''} ${ASSISTANCE_RANK[val] < minAssistRank ? 'disabled' : ''}>${label}</option>`).join('')}
              </select>
            </div>
            <div class="grid grid-2">
              <div><label for="at-idea">Minutes to idea</label><input id="at-idea" type="number" min="0" value="${esc(saved.timeToIdeaMin || '')}" placeholder="Optional"></div>
              <div><label for="at-code">Minutes to code</label><input id="at-code" type="number" min="0" value="${esc(saved.timeToCodeMin || '')}" placeholder="Optional"></div>
            </div>
            <div><label for="at-hyp">Best failed hypothesis (saved automatically)</label><input id="at-hyp" type="text" value="${esc(saved.failedHypothesis || '')}" placeholder="What wrong rule or invariant did you test first?"></div>
            <div><label for="at-proof">Proof / Invariant &amp; Correction</label><textarea id="at-proof" placeholder="State the invariant, complexity, and what fixed your attempt...">${esc(saved.proofSummary || '')}</textarea></div>
            <div><label for="at-notes">Notebook &amp; Local Code Notes (plain text)</label><textarea id="at-notes" placeholder="Optional notes or code snippet...">${esc(saved.notes || '')}</textarea></div>
            <label class="row" style="margin:0"><input id="at-delayed" type="checkbox" style="width:auto" ${saved.isDelayedTransfer ? 'checked' : ''}> Request 7+ day delayed transfer check (verified server-side against timestamps &amp; exposure)</label>
            <button type="submit" class="btn btn-accent">Save Attempt &amp; Schedule Review</button>
          </form>
        </div>

        <div class="card">
          <h2>Attempt History (${attempts.length})</h2>
          ${contestActive ? '<div class="alert alert-warn small">Prior notes are hidden while Fair Mode is active.</div>'
            : attempts.length === 0 ? '<p class="muted small">No attempts recorded for this task yet.</p>'
            : `<div class="stack">${attempts.map((a) => `
                <div class="card card-muted" style="margin:0">
                  <div class="row-between">
                    <div>
                      <strong>${esc(a.verdict)}</strong>
                      <span class="pill ${a.is_independent ? 'pill-ok' : 'pill-warn'}">${a.is_independent ? '✓ Fresh Independent' : `Assisted: ${esc(a.assistance_level)}`}</span>
                      <span class="pill">${a.is_fresh ? 'Fresh' : 'Prior exposure / repeat'}</span>
                      ${a.is_delayed_transfer ? '<span class="pill pill-ok">★ Verified 7d Transfer</span>' : ''}
                      ${a.is_upsolve ? '<span class="pill pill-info">Upsolve</span>' : ''}
                    </div>
                    <span class="muted small">${esc(a.created_at)} · ${fmtSec(a.duration_sec)}</span>
                  </div>
                  ${a.band_eligibility_reason ? `<div class="small muted" style="margin-top:4px">${esc(a.band_eligibility_reason)}</div>` : ''}
                  ${a.failed_hypothesis ? `<div class="small" style="margin-top:4px"><strong>Failed hypothesis:</strong> ${esc(a.failed_hypothesis)}</div>` : ''}
                  ${a.proof_summary ? `<div class="small" style="margin-top:4px"><strong>Proof:</strong> ${esc(a.proof_summary)}</div>` : ''}
                  ${a.notes ? `<pre>${esc(a.notes)}</pre>` : ''}
                </div>
              `).join('')}</div>`}
        </div>

        <details class="card" ${!stmt?.available ? 'open' : ''}>
          <summary style="cursor:pointer;font-weight:700">External Links &amp; Raw Files (Separate Section)</summary>
          <p class="small muted" style="margin:8px 0">Use these links only when you want to submit your solution on the official judge or inspect the raw archive file.</p>
          <div class="row">
            <a class="btn btn-sm" href="${esc(prob.url)}" target="_blank" rel="noopener noreferrer">Open Official Judge ↗</a>
            ${offlineLibraryAvailable && prob.localPath && !contestActive ? `<a class="btn btn-sm" href="/library-file/${encodeURI(prob.localPath)}" target="_blank" rel="noopener noreferrer">Raw Offline Archive File ↗</a>` : ''}
          </div>
        </details>
      </div>
    </div>
  `;

  // R01-11: Persist draft cleanly across timer clicks, navigation, and restarts!
  const collectDraft = () => ({
    verdict: root.querySelector('#at-verdict')?.value || '',
    assistanceLevel: root.querySelector('#at-assist')?.value || '',
    errorCause: root.querySelector('#at-cause')?.value || '',
    timeToIdeaMin: root.querySelector('#at-idea')?.value || '',
    timeToCodeMin: root.querySelector('#at-code')?.value || '',
    failedHypothesis: root.querySelector('#at-hyp')?.value || '',
    proofSummary: root.querySelector('#at-proof')?.value || '',
    notes: root.querySelector('#at-notes')?.value || '',
    isDelayedTransfer: Boolean(root.querySelector('#at-delayed')?.checked)
  });
  const saveDraftNow = () => api('/api/drafts', { method: 'POST', body: JSON.stringify({ key: `practice:${problemId}`, payload: collectDraft() }) }).catch(() => {});
  root.querySelectorAll('#form-attempt input, #form-attempt select, #form-attempt textarea').forEach((el) => {
    el.addEventListener('change', saveDraftNow);
  });

  if (timer && timer.status === 'running') {
    state.tickInterval = setInterval(() => {
      elapsed++;
      const el = root.querySelector('#practice-clock');
      if (el) el.textContent = fmtSec(elapsed);
    }, 1000);
  }

  const stuckBtn = root.querySelector('#btn-practice-stuck');
  if (stuckBtn) {
    stuckBtn.onclick = () => openPracticeStuckDrawer(prob.id, getLearnCtx(), prob.title);
  }

  mountOfflineIde(root.querySelector('#ide-mount-slot'), {
    problemId,
    api,
    toast,
    contestActive
  });

  // Spoiler-gated editorial reveal (logs 'editorial' assistance across problem & aliases BEFORE displaying!)
  const edBtn = root.querySelector('#btn-open-editorial');
  if (edBtn) {
    edBtn.onclick = async () => {
      await saveDraftNow();
      try {
        const res = await api('/api/problems/editorial', { method: 'POST', body: JSON.stringify({ problemId }) });
        const slot = root.querySelector('#editorial-reveal-slot');
        const link = res.reviewPath?.startsWith('https://') ? res.reviewPath : `/library-file/${encodeURI(res.reviewPath || '')}`;
        if (res.editorialHtml) {
          slot.innerHTML = `
            <details class="card" open>
              <summary style="cursor:pointer;font-weight:700;margin-bottom:8px">Disclosed Offline Editorial (Assistance Logged)</summary>
              <div class="statement-body">${res.editorialHtml}</div>
            </details>`;
        } else {
          slot.innerHTML = `<div class="alert alert-warn small"><strong>Editorial Disclosed (Assistance Logged):</strong> <a class="btn btn-sm btn-warning" style="margin-left:8px" href="${esc(link)}" target="_blank" rel="noopener noreferrer">Open External Editorial ↗</a></div>`;
        }
        toast('Editorial unlocked — assistance recorded as Editorial.', 'warn');
        // Lock assistance select up to editorial immediately
        const sel = root.querySelector('#at-assist');
        if (sel) {
          sel.value = 'editorial';
          Array.from(sel.options).forEach((o) => {
            if (o.value && (ASSISTANCE_RANK[o.value] || 0) < ASSISTANCE_RANK.editorial) o.disabled = true;
          });
        }
      } catch (err) { toast(err.message, 'error'); }
    };
  }

  // Update timer cleanly WITHOUT losing unsaved draft text!
  root.querySelector('#btn-t-start').onclick = async () => {
    await saveDraftNow();
    await api('/api/timers', { method: 'POST', body: JSON.stringify({ action: 'start', scopeType: 'problem', scopeId: problemId }) });
    navigate('practice', { problemId });
  };
  root.querySelector('#btn-t-pause').onclick = async () => {
    await saveDraftNow();
    await api('/api/timers', { method: 'POST', body: JSON.stringify({ action: 'pause', scopeType: 'problem', scopeId: problemId }) });
    navigate('practice', { problemId });
  };
  let resetArmed = false;
  root.querySelector('#btn-t-reset-ask').onclick = async (e) => {
    if (!resetArmed) {
      resetArmed = true;
      e.target.textContent = 'Confirm Reset Timer';
      return;
    }
    await saveDraftNow();
    await api('/api/timers', { method: 'POST', body: JSON.stringify({ action: 'stop', scopeType: 'problem', scopeId: problemId }) });
    navigate('practice', { problemId });
  };

  root.querySelector('#form-attempt').onsubmit = async (e) => {
    e.preventDefault();
    const d = collectDraft();
    if (!d.verdict || !d.assistanceLevel) {
      return toast('Select both Verdict and Highest Assistance explicitly.', 'warn');
    }
    try {
      const res = await api('/api/attempts', {
        method: 'POST',
        body: JSON.stringify({
          problemId,
          verdict: d.verdict,
          assistanceLevel: d.assistanceLevel,
          errorCause: d.errorCause,
          durationSec: elapsed,
          timeToIdeaSec: d.timeToIdeaMin ? Number(d.timeToIdeaMin) * 60 : null,
          timeToCodeSec: d.timeToCodeMin ? Number(d.timeToCodeMin) * 60 : null,
          failedHypothesis: d.failedHypothesis,
          proofSummary: d.proofSummary,
          notes: d.notes,
          isDelayedTransfer: d.isDelayedTransfer
        })
      });
      const rev = res.scheduledReview ? ` Review due ${res.scheduledReview.dueDate}.` : '';
      const dtNote = res.delayedTransferReason ? ` (${res.delayedTransferReason})` : '';
      toast(`Attempt saved (${res.attempt.verdict}).${rev}${dtNote}`);
      navigate('practice', { problemId });
    } catch (err) { toast(err.message, 'error'); }
  };
  bindCommonLinks(root);
}

// ==================== 7. CONTEST ROOM (6,555 100%-OFFLINE ARCHIVED CONTESTS + SEPARATE EXTERNAL ARCHIVES) ====================
async function renderContests(root) {
  const { contests, archiveFixtures, totalOfflineContests = 0, totalArchivedContests = 0 } = await api('/api/contests');
  const active = contests.find((c) => c.id === state.activeContestId) || contests[0] || null;
  if (active) state.activeContestId = active.id;

  root.innerHTML = `
    <div class="page-header">
      <div class="eyebrow">CONTEST ROOM · ${Number(totalOfflineContests).toLocaleString()} COMPLETE OFFLINE CONTESTS + CUSTOM DRILLS</div>
      <h1>Archived Official Replays &amp; Custom Timed Drills</h1>
      <p>Replay ${Number(totalOfflineContests).toLocaleString()} official Codeforces, AtCoder (ABC/ARC/AGC), and LeetCode contests completely offline in exact slot order, or spin up a blind drill. Tasks stay concealed until Start.</p>
    </div>

    <div class="grid grid-2">
      <div class="card">
        <h2>Create New Timed Round</h2>
        <form id="form-new-contest" class="stack">
          <div><label for="cn-kind">Round Mode</label>
            <select id="cn-kind">
              <option value="custom_drill">Custom Local Drill (Offline Blind Tasks)</option>
              <option value="archived_replay">Archived Official Replay (${Number(totalOfflineContests).toLocaleString()} 100%-offline contests)</option>
            </select>
          </div>
          <div id="cn-archive-wrap" class="hidden stack">
            <div class="grid grid-3">
              <div><label for="cn-ar-plat">Platform</label>
                <select id="cn-ar-plat">
                  <option value="">All</option>
                  <option value="Codeforces">Codeforces</option>
                  <option value="AtCoder">AtCoder</option>
                  <option value="LeetCode">LeetCode</option>
                </select>
              </div>
              <div><label for="cn-ar-q">Search contest</label><input id="cn-ar-q" type="text" placeholder="e.g. abc350, 1004, Weekly"></div>
              <div style="display:flex;align-items:flex-end"><button type="button" class="btn btn-sm" id="btn-ar-search" style="width:100%">Find Contests</button></div>
            </div>
            <label class="row small" style="margin:0"><input id="cn-ar-ext" type="checkbox" style="width:auto"> Include contests with external-link-only tasks (${Number(totalArchivedContests).toLocaleString()} total)</label>
            <div>
              <label for="cn-archive">Select Official Single-Contest Archive</label>
              <select id="cn-archive">
                ${archiveFixtures.map((f) => `<option value="${esc(f.key)}">[${esc(f.platform)} ${esc(f.division || '')}] ${esc(f.title)} (${f.durationMin}m, ${f.taskCount} tasks${f.allOffline ? ' · Offline' : ''})</option>`).join('')}
              </select>
            </div>
          </div>
          <div id="cn-drill-wrap" class="grid grid-2">
            <div><label for="cn-dur">Duration (min)</label><input id="cn-dur" type="number" min="15" max="300" value="90"></div>
            <div><label for="cn-cnt">Unseen Tasks</label><input id="cn-cnt" type="number" min="1" max="6" value="3"></div>
          </div>
          <div><label for="cn-title">Custom Title (optional)</label><input id="cn-title" type="text" placeholder="Leave blank for official contest / automatic title"></div>
          <button type="submit" class="btn btn-accent">Reserve Tasks &amp; Create Round</button>
        </form>
      </div>

      <div class="card">
        <h2>Saved Rounds (${contests.length})</h2>
        ${contests.length === 0 ? '<p class="muted small">No rounds created yet.</p>' : `<div class="stack">
          ${contests.map((c) => `
            <div class="row-between card card-muted" style="margin:0;padding:10px 12px">
              <div>
                <strong>${esc(c.title)}</strong>
                <div class="small muted">${esc(c.kindLabel)} · ${c.durationMin}m · ${esc(c.status)}</div>
              </div>
              <button type="button" class="btn btn-sm ${active?.id === c.id ? 'btn-accent' : ''}" data-select-contest="${esc(c.id)}">Open</button>
            </div>
          `).join('')}
        </div>`}
      </div>
    </div>

    ${active ? renderContestDetail(active) : ''}
  `;

  const kindSel = root.querySelector('#cn-kind');
  const syncKind = () => {
    const isArch = kindSel.value === 'archived_replay';
    root.querySelector('#cn-archive-wrap').classList.toggle('hidden', !isArch);
    root.querySelector('#cn-drill-wrap').classList.toggle('hidden', isArch);
  };
  kindSel.onchange = syncKind;
  syncKind();

  const searchArchives = async () => {
    const plat = root.querySelector('#cn-ar-plat').value;
    const q = root.querySelector('#cn-ar-q').value;
    const includeExt = root.querySelector('#cn-ar-ext').checked;
    const res = await api(`/api/contests/archives?platform=${encodeURIComponent(plat)}&q=${encodeURIComponent(q)}&offlineOnly=${includeExt ? '0' : '1'}&limit=50`);
    const sel = root.querySelector('#cn-archive');
    sel.innerHTML = res.contests.length === 0
      ? '<option value="">No matching archived contests found</option>'
      : res.contests.map((f) => `<option value="${esc(f.key)}">[${esc(f.platform)} ${esc(f.division || '')}] ${esc(f.title)} (${f.durationMin}m, ${f.taskCount} tasks${f.allOffline ? ' · Offline' : ' · External'})</option>`).join('');
    toast(`Found ${Number(res.total).toLocaleString()} matching archived contest(s).`);
  };
  root.querySelector('#btn-ar-search').onclick = searchArchives;
  root.querySelector('#cn-ar-plat').onchange = searchArchives;
  root.querySelector('#cn-ar-ext').onchange = searchArchives;

  root.querySelector('#form-new-contest').onsubmit = async (e) => {
    e.preventDefault();
    try {
      const kind = kindSel.value;
      const created = await api('/api/contests', {
        method: 'POST',
        body: JSON.stringify({
          title: root.querySelector('#cn-title').value.trim(),
          kind,
          archiveKey: kind === 'archived_replay' ? root.querySelector('#cn-archive').value : null,
          durationMin: Number(root.querySelector('#cn-dur').value || 90),
          autoSelectCount: Number(root.querySelector('#cn-cnt').value || 3)
        })
      });
      state.activeContestId = created.id;
      toast(`Created "${created.title}". Tasks concealed until clock starts.`);
      navigate('contests');
    } catch (err) { toast(err.message, 'error'); }
  };

  root.querySelectorAll('[data-select-contest]').forEach((b) => {
    b.onclick = () => { state.activeContestId = b.dataset.selectContest; navigate('contests'); };
  });

  if (active) bindContestInteractions(root, active);
}

function renderContestDetail(c) {
  return `
    <div class="card">
      <div class="row-between">
        <div>
          <span class="pill pill-info">${esc(c.kindLabel)}</span>
          <h2 style="margin:6px 0 0">${esc(c.title)}</h2>
          <div class="small muted">Status: <strong>${esc(c.status)}</strong>${c.frozenAt ? ` · Frozen at ${esc(c.frozenAt)}` : ''}</div>
        </div>
        <div class="row">
          ${c.status === 'running' ? `<div class="clock-readout" id="contest-countdown">${fmtSec(c.remainingSec)}</div>` : ''}
          ${c.status === 'setup' ? `<button type="button" class="btn btn-accent" id="btn-cnt-start">Start Fair-Mode Clock</button>` : ''}
          ${c.status === 'running' ? `<button type="button" class="btn btn-warning" id="btn-cnt-freeze">Finish &amp; Freeze Result</button>` : ''}
        </div>
      </div>

      ${c.clockAnomaly ? `<div class="alert alert-danger small"><strong>Clock Anomaly Detected:</strong> ${esc(c.clockAnomalyNote)}</div>` : ''}
      ${c.status === 'setup' ? `<div class="alert alert-info small">Tasks and judge links stay concealed until you click <strong>Start Fair-Mode Clock</strong>.</div>` : ''}

      <div class="table-wrap" style="margin-top:12px">
        <table>
          <thead><tr><th>Slot</th><th>Problem</th><th>Round Attempts</th><th>Upsolving (Post-Freeze)</th><th>Action</th></tr></thead>
          <tbody>
            ${c.tasks.map((t) => `
              <tr>
                <td><strong>${esc(t.slot)}</strong></td>
                <td>
                  <strong>${esc(t.problem.title)}</strong>
                  ${!t.concealed && t.problem.hasOfflineReading ? ' <span class="pill pill-ok">Offline</span>' : ''}
                </td>
                <td class="small">${t.contestAttempts.map((a) => `<span class="pill ${a.verdict === 'AC' ? 'pill-ok' : 'pill-danger'}">${esc(a.verdict)}</span>`).join(' ') || '—'}</td>
                <td class="small">${t.upsolveAttempts.map((a) => `<span class="pill pill-info">${esc(a.verdict)}</span>`).join(' ') || '—'}</td>
                <td class="row">
                  ${c.status === 'setup' ? '<span class="muted small">Start clock first</span>'
                    : `<button type="button" class="btn btn-sm" data-cnt-read="${esc(t.problem.id)}" data-cnt-slot="${esc(t.slot)}">Read Statement</button>
                       <button type="button" class="btn btn-sm btn-accent" data-cnt-verdict="AC" data-pid="${esc(t.problem.id)}">${c.status === 'running' ? 'Log AC' : 'Log Upsolve AC'}</button>
                       <button type="button" class="btn btn-sm" data-cnt-verdict="WA" data-pid="${esc(t.problem.id)}">Log WA</button>`}
                </td>
              </tr>
            `).join('')}
          </tbody>
        </table>
      </div>

      <div id="contest-statement-panel" class="hidden" style="margin-top:12px"></div>

      ${c.status !== 'setup' ? `
        <details style="margin-top:12px">
          <summary class="small muted" style="cursor:pointer;font-weight:600">External Judge Links (Optional Online Submission)</summary>
          <div class="row" style="margin-top:8px">
            ${c.tasks.filter((t) => !t.concealed && t.problem.url).map((t) => `<a class="btn btn-sm" href="${esc(t.problem.url)}" target="_blank" rel="noopener noreferrer">Slot ${esc(t.slot)}: ${esc(t.problem.id)} Judge ↗</a>`).join('')}
          </div>
        </details>` : ''}

      ${c.status === 'running' ? `
        <div class="card card-muted" style="margin-top:12px">
          <h3>10-Minute Switch Rule Logger</h3>
          <div class="row">
            <input id="sw-from" type="text" placeholder="From (e.g. A)" style="width:120px">
            <input id="sw-to" type="text" placeholder="To (e.g. B)" style="width:120px">
            <input id="sw-reason" type="text" placeholder="Reason (e.g. 10m with no new inference)" style="flex:1">
            <button type="button" class="btn btn-sm" id="btn-log-switch">Log Switch</button>
          </div>
        </div>` : ''}

      ${c.frozenScoreboard && c.frozenScoreboard.tasks ? `
        <div class="alert alert-info small" style="margin-top:12px">
          <strong>${esc(c.frozenScoreboard.scoreboardLabel || 'Frozen Result')}:</strong>
          ${c.frozenScoreboard.solvedCount} / ${c.frozenScoreboard.totalTasks} solved · Total penalty: ${c.frozenScoreboard.totalPenalty} min (${c.frozenScoreboard.penaltyPerWrongMin || 20}m per wrong try).
          Late upsolve submissions never change this snapshot.
        </div>` : ''}

      ${(c.status === 'frozen' || c.status === 'postmortem_done') ? `
        <div class="card card-muted" style="margin-top:12px">
          <h3>Postmortem &amp; 48-Hour Blind Redo</h3>
          <form id="form-postmortem" class="stack">
            <div>
              <label for="pm-miss">First Reachable Missed Task</label>
              <select id="pm-miss">
                <option value="">— None / All solved —</option>
                ${c.tasks.filter((t) => !t.concealed).map((t) => `<option value="${esc(t.problem.id)}" ${c.postmortem?.firstReachableMiss === t.problem.id ? 'selected' : ''}>Slot ${esc(t.slot)} · ${esc(t.problem.id)}</option>`).join('')}
              </select>
            </div>
            <div><label for="pm-takeaway">Key observation / habit to change</label><textarea id="pm-takeaway">${esc(c.postmortem?.keyTakeaway || '')}</textarea></div>
            <button type="submit" class="btn btn-accent btn-sm">Save Postmortem &amp; Schedule 48h Redo</button>
          </form>
        </div>` : ''}
    </div>
  `;
}

function bindContestInteractions(root, c) {
  if (c.status === 'running') {
    let rem = c.remainingSec;
    state.tickInterval = setInterval(async () => {
      rem = Math.max(0, rem - 1);
      const el = root.querySelector('#contest-countdown');
      if (el) el.textContent = fmtSec(rem);
      if (rem === 0) { clearInterval(state.tickInterval); await navigate('contests'); }
    }, 1000);
  }
  const startBtn = root.querySelector('#btn-cnt-start');
  if (startBtn) startBtn.onclick = async () => {
    await api(`/api/contests/${encodeURIComponent(c.id)}/start`, { method: 'POST', body: '{}' });
    toast('Round started in Fair Mode.', 'warn');
    navigate('contests');
  };
  const freezeBtn = root.querySelector('#btn-cnt-freeze');
  if (freezeBtn) freezeBtn.onclick = async () => {
    await api(`/api/contests/${encodeURIComponent(c.id)}/freeze`, { method: 'POST', body: '{}' });
    toast('Result frozen! Subsequent solves are logged as Upsolving.');
    navigate('contests');
  };
  root.querySelectorAll('[data-cnt-read]').forEach((btn) => {
    btn.onclick = async () => {
      const panel = root.querySelector('#contest-statement-panel');
      if (!panel) return;
      panel.classList.remove('hidden');
      panel.innerHTML = `<div class="card card-muted" style="margin:0"><p class="small muted">Loading offline statement for Slot ${esc(btn.dataset.cntSlot)}…</p></div>`;
      try {
        const stmt = await api(`/api/problems/statement?id=${encodeURIComponent(btn.dataset.cntRead)}&spoilerFree=1`);
        if (stmt.available && stmt.kind === 'html') {
          panel.innerHTML = `
            <div class="card card-muted" style="margin:0">
              <div class="row-between" style="margin-bottom:8px">
                <strong>Slot ${esc(btn.dataset.cntSlot)} · Offline Statement (Spoilers Stripped)</strong>
                <button type="button" class="btn btn-sm" id="btn-close-cnt-stmt">Close</button>
              </div>
              <div class="statement-body">${stmt.html}</div>
            </div>`;
        } else {
          panel.innerHTML = `
            <div class="alert alert-info small">
              <strong>Slot ${esc(btn.dataset.cntSlot)}:</strong> ${esc(stmt.reason || 'Offline statement unavailable — use the External Judge Links section below.')}
            </div>`;
        }
        const closeBtn = panel.querySelector('#btn-close-cnt-stmt');
        if (closeBtn) closeBtn.onclick = () => panel.classList.add('hidden');
      } catch (err) {
        panel.innerHTML = `<div class="alert alert-danger small">${esc(err.message)}</div>`;
      }
    };
  });
  root.querySelectorAll('[data-cnt-verdict]').forEach((btn) => {
    btn.onclick = async () => {
      try {
        const res = await api('/api/attempts', {
          method: 'POST',
          body: JSON.stringify({
            problemId: btn.dataset.pid,
            verdict: btn.dataset.cntVerdict,
            contestId: c.id,
            isUpsolve: c.status !== 'running',
            assistanceLevel: 'none',
            durationSec: 60
          })
        });
        toast(`${res.attempt.is_upsolve ? 'Upsolve' : 'Round'} ${res.attempt.verdict} logged on ${btn.dataset.pid}.`);
        navigate('contests');
      } catch (err) { toast(err.message, 'error'); }
    };
  });
  const swBtn = root.querySelector('#btn-log-switch');
  if (swBtn) swBtn.onclick = async () => {
    await api(`/api/contests/${encodeURIComponent(c.id)}/switch`, {
      method: 'POST',
      body: JSON.stringify({ fromSlot: root.querySelector('#sw-from').value, toSlot: root.querySelector('#sw-to').value, reason: root.querySelector('#sw-reason').value })
    });
    toast('Switch decision logged.');
    navigate('contests');
  };
  const pmForm = root.querySelector('#form-postmortem');
  if (pmForm) pmForm.onsubmit = async (e) => {
    e.preventDefault();
    await api(`/api/contests/${encodeURIComponent(c.id)}/postmortem`, {
      method: 'POST',
      body: JSON.stringify({ firstReachableMiss: root.querySelector('#pm-miss').value, keyTakeaway: root.querySelector('#pm-takeaway').value, scheduleBlindRedo: true })
    });
    toast('Postmortem saved and 48h blind redo scheduled.');
    navigate('contests');
  };
}

// ==================== 8. REVIEW & PROGRESS (R01-07, R01-13, R01-15) ====================
async function renderProgress(root) {
  const [report, reviews] = await Promise.all([api('/api/progress'), api('/api/reviews')]);
  const todayDefault = new Date().toISOString().slice(0, 10);

  root.innerHTML = `
    <div class="page-header">
      <div class="eyebrow">SPACED REVIEWS &amp; THREE INDEPENDENT OUTCOME TRACKS</div>
      <h1>Review Queue &amp; Progress Scorecards</h1>
      <p>Codeforces 2200+, CSES 400 completion, and AtCoder performance are tracked independently.</p>
    </div>

    <div class="card">
      <div class="row-between">
        <h2>Spaced Reconstruction Queue (${reviews.dueCount || 0} due today)</h2>
        ${reviews.overloaded ? '<span class="pill pill-danger">Overload Guard: Consolidated by skill</span>' : ''}
      </div>
      ${reviews.fairModeLocked ? '<div class="alert alert-warn small">Reviews and saved invariants are locked while a timed round is active.</div>'
        : reviews.due.length === 0 ? `<p class="muted small">No reconstructions due today. Upcoming scheduled reviews: ${(reviews.upcoming || []).length}.</p>`
        : `<div class="stack">${reviews.due.map((r) => `
            <div class="card card-muted" style="margin:0">
              <div class="row-between">
                <div><strong>${esc(r.problem_id)}</strong> <span class="pill">${esc(r.schedule_type)} · Day +${r.interval_days}</span> <span class="muted small">Due ${esc(r.due_date)} (anchored ${esc(r.anchor_date || r.due_date)})</span></div>
              </div>
              <p class="small" style="margin:6px 0">${esc(r.reconstruct_prompt)}</p>
              <details style="margin-bottom:8px">
                <summary style="cursor:pointer;font-weight:600">Reconstruct from memory first, then reveal saved notes</summary>
                <div class="small" style="margin-top:6px">
                  <div><strong>Prior failed hypothesis:</strong> ${esc(r.failed_hypothesis || 'None saved')}</div>
                  <div><strong>Corrected invariant:</strong> ${esc(r.corrected_invariant || 'None saved')}</div>
                </div>
              </details>
              <div class="row">
                <button type="button" class="btn btn-sm btn-accent" data-rev-ok="${r.id}">Reconstructed Cleanly (Advance)</button>
                <button type="button" class="btn btn-sm btn-danger" data-rev-miss="${r.id}">Missed (Restart Day 1)</button>
                ${(r.revisitTargets || []).map((t) => `<a class="learn-chip" href="#" data-learn-target="${esc(t.id)}">◫ Revisit: ${esc(t.title)}</a>`).join('')}
              </div>
            </div>
          `).join('')}</div>`}
    </div>

    <div class="grid grid-3">
      <div class="card">
        <h3>Track 1 · Codeforces 2200+</h3>
        <div class="kpi-val">${report.codeforces.currentOfficial ?? 'Unknown'}</div>
        <div class="small muted">Official current · Peak: ${report.codeforces.peakOfficial ?? 'Unknown'} · Last-5 median: ${report.codeforces.medianLast5Official ?? 'Unknown'}</div>
        <hr style="border:0;border-top:1px solid var(--border);margin:10px 0">
        <div class="small"><strong>Practice band (separate):</strong> CF ${report.codeforces.practiceBandSeparate}</div>
        <div class="small"><strong>Qualifying rolling 10 timed CF:</strong> ${report.codeforces.rolling10Fresh.count}/10 (${report.codeforces.rolling10Fresh.independent} independent, ${report.codeforces.rolling10Fresh.uniqueAccepted} unique AC)</div>
      </div>

      <div class="card">
        <h3>Track 2 · CSES 400 Completion</h3>
        <div class="kpi-val">${report.cses.independent} / ${report.cses.baselineTotal}</div>
        <div class="small muted">Independent · Assisted: ${report.cses.assisted} · Imported: ${report.cses.imported} · Unseen: ${report.cses.unknown}</div>
        <div class="bar-track" style="margin:10px 0">
          <div class="bar-seg-indep" style="width:${(report.cses.independent / report.cses.baselineTotal) * 100}%"></div>
          <div class="bar-seg-assist" style="width:${(report.cses.assisted / report.cses.baselineTotal) * 100}%"></div>
          <div class="bar-seg-import" style="width:${(report.cses.imported / report.cses.baselineTotal) * 100}%"></div>
        </div>
        <div class="small muted">Baseline snapshot: 400 IDs across 18 official sections.</div>
      </div>

      <div class="card">
        <h3>Track 3 · AtCoder Performance</h3>
        <div class="kpi-val">${report.atcoder.currentOfficial ?? 'Unknown'}</div>
        <div class="small muted">Goal: ${report.atcoder.target} · Peak: ${report.atcoder.peakOfficial ?? 'Unknown'} · Rated rounds: ${report.atcoder.sampleSize}</div>
        <hr style="border:0;border-top:1px solid var(--border);margin:10px 0">
        <div class="small">ABC median top %: ${report.atcoder.divisions.ABC.medianTopPercentLast10 ?? 'Unknown'} (ranked n=${report.atcoder.divisions.ABC.percentileSampleSize}/${report.atcoder.divisions.ABC.totalRounds})</div>
        <div class="small">ARC median top %: ${report.atcoder.divisions.ARC.medianTopPercentLast10 ?? 'Unknown'} (ranked n=${report.atcoder.divisions.ARC.percentileSampleSize}/${report.atcoder.divisions.ARC.totalRounds})</div>
        <div class="small">AGC median top %: ${report.atcoder.divisions.AGC.medianTopPercentLast10 ?? 'Unknown'} (ranked n=${report.atcoder.divisions.AGC.percentileSampleSize}/${report.atcoder.divisions.AGC.totalRounds})</div>
      </div>
    </div>

    <!-- R01-15: Compatible platform/division + required contest date! -->
    <div class="card">
      <h2>Log Official Rated Contest Result (Manual Provenance)</h2>
      <form id="form-official-rating" class="grid grid-4">
        <div><label for="or-plat">Platform</label>
          <select id="or-plat"><option value="Codeforces">Codeforces</option><option value="AtCoder">AtCoder</option></select>
        </div>
        <div><label for="or-div">Division</label>
          <select id="or-div"><option value="CF">CF</option></select>
        </div>
        <div><label for="or-date">Contest Date (required)</label><input id="or-date" type="date" value="${todayDefault}" required></div>
        <div><label for="or-cid">Contest ID</label><input id="or-cid" type="text" placeholder="e.g. cf-950 or abc350" required></div>
        <div><label for="or-rating">Post-Contest Rating</label><input id="or-rating" type="number" min="0" max="4500" required placeholder="e.g. 1650"></div>
        <div><label for="or-rank">Rank (optional)</label><input id="or-rank" type="number" min="1" placeholder="e.g. 10"></div>
        <div><label for="or-tot">Total Ranked (if rank set)</label><input id="or-tot" type="number" min="1" placeholder="e.g. 1000"></div>
        <div style="display:flex;align-items:flex-end"><button type="submit" class="btn btn-accent" style="width:100%">Record Official Result</button></div>
      </form>
    </div>

    <div class="card">
      <h2>CSES 400 Coverage by Official Section</h2>
      <div class="table-wrap"><table>
        <thead><tr><th>Section</th><th>Total</th><th>Independent</th><th>Assisted</th><th>Imported</th><th>Unseen</th><th>Next Missing / Assisted</th></tr></thead>
        <tbody>
          ${report.cses.sections.map((s) => `
            <tr>
              <td><strong>${esc(s.section)}</strong></td>
              <td>${s.total}</td><td>${s.independent}</td><td>${s.assisted}</td><td>${s.imported}</td><td>${s.unknown}</td>
              <td class="row">
                ${s.missingIds[0] ? `<button type="button" class="btn btn-sm" data-open-problem="${esc(s.missingIds[0])}">${esc(s.missingIds[0])}</button>` : '<span class="pill pill-ok">Complete</span>'}
                ${s.assistedIds[0] ? `<button type="button" class="btn btn-sm btn-warning" data-open-problem="${esc(s.assistedIds[0])}">Redo ${esc(s.assistedIds[0])}</button>` : ''}
              </td>
            </tr>
          `).join('')}
        </tbody>
      </table></div>
    </div>

    ${(report.learnChecklists || []).length ? `
      <div class="card">
        <div class="row-between">
          <div>
            <h2>Learn Checklists</h2>
            <p class="small muted" style="margin:0">Self-reported readiness ticks from Learn — <strong>self-reported, not evidence</strong>.</p>
          </div>
          <button type="button" class="btn btn-sm" data-go="learn">Open Learn →</button>
        </div>
        <div class="row" style="margin-top:10px;gap:8px;flex-wrap:wrap">
          ${report.learnChecklists.map((c) => `
            <button type="button" class="btn btn-sm" data-open-index="checklist" data-level="${c.level}">
              L${c.level}: <strong>${c.ticked} / ${c.total}</strong>
            </button>
          `).join('')}
        </div>
      </div>` : ''}

    <!-- R01-13: True Stage Gate Evidence & Repair Targets -->
    <div class="card">
      <h2>Stage Promotion Gates (Upper-Band Sample, 4+ Skills, Rounds &amp; Delayed Retention)</h2>
      <div class="table-wrap"><table>
        <thead><tr><th>Stage</th><th>Mixed Set (7/10, 4+ skills)</th><th>Next-Stage Prereqs Retained</th><th>Exact Unmet Checks &amp; Repair Targets</th></tr></thead>
        <tbody>
          ${report.stageGates.map((g) => `
            <tr>
              <td><strong>Stage ${esc(g.stage)} · ${esc(g.name)}</strong><div class="small muted">Upper band ~CF ${g.upperBand}</div></td>
              <td class="small">${g.independentInSample}/${g.sampleCount} independent · ${g.distinctSkillsCount} skill(s)</td>
              <td class="small">${g.criticalPrereqsRetained}/${g.criticalPrereqsTotal} critical prereqs</td>
              <td class="small">
                ${g.gatePassed ? '<span class="pill pill-ok">✓ Gate Passed</span>'
                  : `${esc(g.unmetChecks.join(' · '))}${g.repairTargets?.length ? `<div class="muted" style="margin-top:4px">Top repairs: ${esc(g.repairTargets.join(', '))}</div>` : ''}`}
              </td>
            </tr>
          `).join('')}
        </tbody>
      </table></div>
    </div>
  `;

  // R01-15: Synchronize valid divisions when platform switches!
  const platSel = root.querySelector('#or-plat');
  const divSel = root.querySelector('#or-div');
  const syncDivisions = () => {
    const opts = platSel.value === 'Codeforces' ? ['CF'] : ['ABC', 'ARC', 'AGC'];
    divSel.innerHTML = opts.map((d) => `<option value="${d}">${d}</option>`).join('');
  };
  platSel.onchange = syncDivisions;
  syncDivisions();

  root.querySelectorAll('[data-rev-ok]').forEach((b) => {
    b.onclick = async () => {
      try {
        const res = await api(`/api/reviews/${b.dataset.revOk}/complete`, { method: 'POST', body: JSON.stringify({ succeeded: true }) });
        toast(res.outcome === 'retired' ? 'Review retired after Day 30!' : `Review advanced — next due ${res.nextDueDate} (Day +${res.nextIntervalDays}).`);
        navigate('progress');
      } catch (err) { toast(err.message, 'error'); }
    };
  });
  root.querySelectorAll('[data-rev-miss]').forEach((b) => {
    b.onclick = async () => {
      try {
        const res = await api(`/api/reviews/${b.dataset.revMiss}/complete`, { method: 'POST', body: JSON.stringify({ succeeded: false }) });
        toast(`Review missed — new recovery sequence starting Day 1 (due ${res.nextDueDate}).`, 'warn');
        navigate('progress');
      } catch (err) { toast(err.message, 'error'); }
    };
  });
  root.querySelector('#form-official-rating').onsubmit = async (e) => {
    e.preventDefault();
    try {
      await api('/api/ratings', {
        method: 'POST',
        body: JSON.stringify({
          platform: platSel.value,
          division: divSel.value,
          ratedAt: root.querySelector('#or-date').value,
          contestId: root.querySelector('#or-cid').value,
          rating: Number(root.querySelector('#or-rating').value),
          rank: root.querySelector('#or-rank').value ? Number(root.querySelector('#or-rank').value) : null,
          totalRanked: root.querySelector('#or-tot').value ? Number(root.querySelector('#or-tot').value) : null
        })
      });
      toast('Official rated contest recorded.');
      navigate('progress');
    } catch (err) { toast(err.message, 'error'); }
  };
  bindCommonLinks(root);
}

// ==================== 9. SETTINGS, IMPORTS & RECOVERY (R01-01, R01-05, R01-14) ====================
async function renderSettings(root) {
  const p = state.bootstrap.profile;
  const locked = Boolean(state.bootstrap.contestActive);
  state.previewedRestorePayload = null;
  state.previewedLegacyPayload = null;

  root.innerHTML = `
    <div class="page-header">
      <div class="eyebrow">DISPLAY, BACKUP &amp; MIGRATION</div>
      <h1>Settings &amp; Crash-Safe Recovery</h1>
      <p>Local SQLite database at <code>${esc(state.bootstrap.dataDir)}</code>. Restores validate every table and count before touching live records and save an automatic recovery copy first.</p>
    </div>

    <div class="grid grid-2">
      <div class="card">
        <h2>Display &amp; Accessibility</h2>
        <div class="stack">
          <div>
            <label for="set-scale">Text Scaling (${p.text_scale}%)</label>
            <input id="set-scale" type="range" min="90" max="140" step="5" value="${p.text_scale}">
          </div>
          <label class="row" style="margin:0"><input id="set-motion" type="checkbox" style="width:auto" ${p.reduced_motion ? 'checked' : ''}> Reduced motion</label>
          <button type="button" class="btn btn-accent" id="btn-save-a11y">Apply Display Settings</button>
        </div>
      </div>

      <div class="card">
        <h2>Export Backup &amp; Markdown Notebook</h2>
        <p class="small muted">Export a complete versioned JSON backup (<code>summit.backup.2</code>) or human-readable Markdown notes.</p>
        ${locked ? '<div class="alert alert-warn small">Exports are locked while Fair Mode is active.</div>' : `
          <div class="row">
            <button type="button" class="btn btn-accent" id="btn-export-json">Download JSON Backup</button>
            <a class="btn" href="/api/backup/markdown" download="summit-notebook.md">Download Markdown Notes</a>
          </div>`}
      </div>
    </div>

    <div class="card" id="settings-learn-card">
      <div class="row-between">
        <div>
          <h2>Learn &amp; Local Books</h2>
          <p class="small muted" style="margin:0" id="settings-learn-meta">Checking Learn database and local Books folder…</p>
        </div>
        <button type="button" class="btn btn-sm" id="btn-learn-books-recheck" ${locked ? 'disabled' : ''}>Re-check Books</button>
      </div>
      <div id="settings-learn-body" class="small muted" style="margin-top:10px"></div>
    </div>

    <div class="card">
      <h2>Safe Restore (Preview Exact Payload First + Auto-Snapshot)</h2>
      <p class="small muted">Paste a backup JSON and click <strong>Validate &amp; Preview</strong>. Apply Restore unlocks only for the exact validated payload.</p>
      <textarea id="restore-json" placeholder='{"schema": "summit.backup.2", ...}' ${locked ? 'disabled' : ''}></textarea>
      <div class="row" style="margin-top:8px">
        <button type="button" class="btn" id="btn-preview-restore" ${locked ? 'disabled' : ''}>Validate &amp; Preview Restore</button>
        <button type="button" class="btn btn-danger" id="btn-apply-restore" disabled>Apply Previewed Restore</button>
      </div>
      <div id="restore-output"></div>
    </div>

    <div class="grid grid-2">
      <div class="card">
        <h2>Judge Submission Import (Coverage Only)</h2>
        <p class="small muted">Paste a JSON array of records with <code>problemId</code>, <code>externalSubmissionId</code>, and <code>verdict</code>. Deduplicates automatically and never inflates fresh independent solves.</p>
        <textarea id="judge-import-json" placeholder='[{"problemId":"CSES:1068","externalSubmissionId":"12345","verdict":"AC"}]'></textarea>
        <button type="button" class="btn btn-accent btn-sm" id="btn-judge-import" style="margin-top:8px">Import Judge Records</button>
        <div id="judge-import-out"></div>
      </div>

      <div class="card">
        <h2>Migrate Legacy Prototype Export (Preview First)</h2>
        <p class="small muted">Supports Summit 1 browser-storage exports (<code>version: 1</code> with <code>log</code>) and simple solved lists. Preserves notes and due dates; imported solves count as coverage only.</p>
        <textarea id="legacy-import-json" placeholder='{"version":1,"log":{"s1068":{"solved":true,"notes":"..."}}}'></textarea>
        <div class="row" style="margin-top:8px">
          <button type="button" class="btn btn-sm" id="btn-legacy-preview">Preview Migration</button>
          <button type="button" class="btn btn-accent btn-sm" id="btn-legacy-import" disabled>Apply Previewed Migration</button>
        </div>
        <div id="legacy-import-out"></div>
      </div>
    </div>
  `;

  root.querySelector('#btn-save-a11y').onclick = async () => {
    await api('/api/profile', {
      method: 'PATCH',
      body: JSON.stringify({
        text_scale: Number(root.querySelector('#set-scale').value),
        reduced_motion: root.querySelector('#set-motion').checked
      })
    });
    await refreshBootstrap();
    toast('Display settings saved.');
  };

  // §15.5: Populate Settings -> Learn card (books folder, n of 25 found, learn.db status)
  const loadLearnSettingsCard = async () => {
    const metaEl = root.querySelector('#settings-learn-meta');
    const bodyEl = root.querySelector('#settings-learn-body');
    if (!metaEl || !bodyEl) return;
    if (locked) {
      metaEl.textContent = 'Learn status is locked while Fair Mode is active.';
      bodyEl.innerHTML = '';
      return;
    }
    try {
      const [ov, bks] = await Promise.all([api('/api/learn/overview'), api('/api/learn/books')]);
      metaEl.innerHTML = ov.available
        ? `learn.db built ${esc(ov.builtAt || '')} · <strong>${esc(ov.counts?.articles || 0)}</strong> articles, <strong>${esc(ov.counts?.sections || 0)}</strong> sections · <strong>${esc(bks.foundCount)} of ${esc(bks.totalCount)}</strong> books found.`
        : `Learn content is not built yet (<code>npm run build-learn</code>) · <strong>${esc(bks.foundCount)} of ${esc(bks.totalCount)}</strong> books found.`;
      bodyEl.innerHTML = `
        <div>Books folder: <code>${esc(bks.booksDir || 'Not configured')}</code></div>
        ${bks.totalCount > 0 && bks.foundCount < bks.totalCount
          ? `<div class="small" style="color:var(--amber-bright);margin-top:4px">Missing: ${bks.books.filter((b) => !b.available).map((b) => esc(b.code)).join(', ')}</div>`
          : ''}
      `;
    } catch (err) {
      metaEl.textContent = err.message;
    }
  };
  loadLearnSettingsCard();
  const recheckBtn = root.querySelector('#btn-learn-books-recheck');
  if (recheckBtn) recheckBtn.onclick = () => { loadLearnSettingsCard(); toast('Books folder re-checked.'); };

  const expBtn = root.querySelector('#btn-export-json');
  if (expBtn) expBtn.onclick = async () => {
    try {
      const backup = await api('/api/backup/export');
      const blob = new Blob([JSON.stringify(backup, null, 2)], { type: 'application/json' });
      const a = document.createElement('a');
      a.href = URL.createObjectURL(blob);
      a.download = `summit-backup-${new Date().toISOString().slice(0, 10)}.json`;
      a.click();
      toast('Versioned JSON backup downloaded.');
    } catch (err) { toast(err.message, 'error'); }
  };

  // R01-01: Invalidate preview lock whenever textarea edits!
  const restoreBox = root.querySelector('#restore-json');
  const applyBtn = root.querySelector('#btn-apply-restore');
  restoreBox.oninput = () => {
    state.previewedRestorePayload = null;
    applyBtn.disabled = true;
  };

  root.querySelector('#btn-preview-restore').onclick = async () => {
    const raw = restoreBox.value;
    const out = root.querySelector('#restore-output');
    try {
      const res = await api('/api/backup/preview', { method: 'POST', body: JSON.stringify({ payload: raw }) });
      if (!res.valid) {
        state.previewedRestorePayload = null;
        applyBtn.disabled = true;
        out.innerHTML = `<div class="alert alert-danger small"><strong>Validation Rejected:</strong> ${esc(res.error)} Live profile untouched.</div>`;
      } else {
        state.previewedRestorePayload = raw;
        applyBtn.disabled = false;
        out.innerHTML = `<div class="alert alert-info small"><strong>Valid Backup Preview:</strong> "${esc(res.incomingProfileName)}" (exported ${esc(res.exportedAt)}). Incoming attempts: ${res.incomingCounts.attempts} (current: ${res.currentCounts.attempts}), reviews: ${res.incomingCounts.reviews}, contests: ${res.incomingCounts.contests}.</div>`;
      }
    } catch (err) { out.innerHTML = `<div class="alert alert-danger small">${esc(err.message)}</div>`; }
  };

  applyBtn.onclick = async () => {
    if (!state.previewedRestorePayload) return;
    const out = root.querySelector('#restore-output');
    try {
      const res = await api('/api/backup/restore', { method: 'POST', body: JSON.stringify({ payload: state.previewedRestorePayload }) });
      state.previewedRestorePayload = null;
      applyBtn.disabled = true;
      out.innerHTML = `<div class="alert alert-ok small"><strong>Restore complete!</strong> Pre-restore recovery copy saved to <code>${esc(res.recoveryFile)}</code>.</div>`;
      await refreshBootstrap();
    } catch (err) { out.innerHTML = `<div class="alert alert-danger small"><strong>Restore Blocked:</strong> ${esc(err.message)}</div>`; }
  };

  root.querySelector('#btn-judge-import').onclick = async () => {
    try {
      const records = JSON.parse(root.querySelector('#judge-import-json').value);
      const res = await api('/api/imports/judge', { method: 'POST', body: JSON.stringify({ records }) });
      root.querySelector('#judge-import-out').innerHTML = `<div class="alert alert-ok small">Imported ${res.inserted} record(s), skipped ${res.duplicatesSkipped} duplicate(s), ${res.unknownSkipped} unknown.</div>`;
    } catch (err) { root.querySelector('#judge-import-out').innerHTML = `<div class="alert alert-danger small">${esc(err.message)}</div>`; }
  };

  // R01-14: Legacy migration preview & exact-payload apply!
  const legBox = root.querySelector('#legacy-import-json');
  const legApplyBtn = root.querySelector('#btn-legacy-import');
  legBox.oninput = () => { state.previewedLegacyPayload = null; legApplyBtn.disabled = true; };

  root.querySelector('#btn-legacy-preview').onclick = async () => {
    const out = root.querySelector('#legacy-import-out');
    const res = await api('/api/imports/legacy/preview', { method: 'POST', body: JSON.stringify({ payload: legBox.value }) });
    if (!res.valid) {
      state.previewedLegacyPayload = null;
      legApplyBtn.disabled = true;
      out.innerHTML = `<div class="alert alert-danger small"><strong>Unrecognized Format:</strong> ${esc(res.error)}</div>`;
    } else {
      state.previewedLegacyPayload = legBox.value;
      legApplyBtn.disabled = false;
      out.innerHTML = `<div class="alert alert-info small"><strong>Detected format: ${esc(res.format)}</strong> · Solves (coverage only): ${res.summary.solvesCount} · Notes: ${res.summary.notesCount} · Due reviews: ${res.summary.dueReviewsCount} · Unknown IDs: ${res.summary.unknownCount}${res.unsupportedFields.length ? ` · Unsupported fields preserved in raw archive: ${esc(res.unsupportedFields.join(', '))}` : ''}.</div>`;
    }
  };

  legApplyBtn.onclick = async () => {
    if (!state.previewedLegacyPayload) return;
    const out = root.querySelector('#legacy-import-out');
    try {
      const res = await api('/api/imports/legacy', { method: 'POST', body: JSON.stringify({ payload: state.previewedLegacyPayload }) });
      state.previewedLegacyPayload = null;
      legApplyBtn.disabled = true;
      out.innerHTML = `<div class="alert alert-ok small">Migrated (${esc(res.format)}): ${res.importedSolves} coverage solve(s), ${res.importedNotes} note(s), ${res.importedDueReviews} due review(s). Pre-migration snapshot &amp; original export archived safely.</div>`;
    } catch (err) { out.innerHTML = `<div class="alert alert-danger small">${esc(err.message)}</div>`; }
  };
}

function bindCommonLinks(root) {
  root.querySelectorAll('[data-open-lesson]').forEach((b) => {
    b.onclick = () => navigate('lesson', { lessonId: b.dataset.openLesson });
  });
  root.querySelectorAll('[data-open-problem]').forEach((b) => {
    b.onclick = () => navigate('practice', { problemId: b.dataset.openProblem });
  });
  root.querySelectorAll('[data-go]').forEach((b) => {
    b.onclick = () => navigate(b.dataset.go);
  });
  bindLearnLinks(root, getLearnCtx());
}

// ==================== GLOBAL INIT ====================
document.querySelectorAll('.nav-btn').forEach((btn) => {
  btn.onclick = () => navigate(btn.dataset.view, { fromSidebarNav: true });
});
document.querySelectorAll('.quick-link').forEach((btn) => {
  btn.onclick = () => navigate('lesson', { lessonId: btn.dataset.lesson });
});
document.getElementById('sidebar-profile-meta')?.addEventListener('click', () => navigate('account'));
document.getElementById('banner-open-contest').onclick = () => navigate('contests');
document.getElementById('btn-toggle-nav').onclick = (e) => {
  const sb = document.getElementById('sidebar-panel');
  const open = sb.classList.toggle('open');
  e.target.setAttribute('aria-expanded', String(open));
};
document.addEventListener('keydown', (e) => {
  if (e.key === 'Escape') {
    closeModal();
    closeBookDrawer();
    closePracticeStuckDrawer();
    return;
  }
  if (e.key === '/' && !e.ctrlKey && !e.metaKey && !e.altKey) {
    const tag = (document.activeElement?.tagName || '').toLowerCase();
    if (tag === 'input' || tag === 'textarea' || tag === 'select') return;
    const learnQ = document.getElementById('learn-q');
    if (learnQ && state.view === 'learn') {
      e.preventDefault();
      learnQ.focus();
    }
  }
});

// Automatically detect calendar day rollover (Day 1 -> Day 2 -> ...) if the tab stays open across midnight
async function checkCalendarDayRollover() {
  if (!state.lastSeenDate) return;
  try {
    const data = await api('/api/bootstrap');
    const latestDate = data.dayTracker?.todayDate || '';
    if (latestDate && latestDate !== state.lastSeenDate) {
      state.lastSeenDate = latestDate;
      toast(`Welcome to Day ${data.dayTracker.calendarDay}!`);
      if (state.view === 'today' || state.view === 'ladder' || state.view === 'account') {
        navigate(state.view);
      } else {
        refreshBootstrap();
      }
    }
  } catch { /* ignore transient offline/reload hiccups */ }
}
window.addEventListener('focus', checkCalendarDayRollover);
state.dayRolloverInterval = setInterval(checkCalendarDayRollover, 60000);

(async () => {
  try {
    await refreshBootstrap();
    const initialView = state.bootstrap?.setupHidden ? 'ladder' : 'setup';
    await navigate(initialView);
  } catch {
    await navigate('ladder');
  }
})();

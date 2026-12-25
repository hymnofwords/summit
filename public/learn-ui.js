/**
 * Learn library, Article Reader, Index/Shelf views, Book Drawer, and Practice Stuck Drawer
 * (LEARN-ARCHITECTURE §14, §15, & §22).
 *
 * Strictly zero inline style="..." attributes (G13) so DESIGN.md / styles.css owns all styling.
 */

import { renderCatalog, catalogDoor, dsaDoor, quantDoor, headerArt } from './learn-catalog.js';

let activeCleanupFns = [];
let bookDrawerPrevFocus = null;
let stuckDrawerPrevFocus = null;

export function cleanupLearnView() {
  for (const fn of activeCleanupFns) {
    try { fn(); } catch {}
  }
  activeCleanupFns = [];
}

function registerCleanup(fn) {
  activeCleanupFns.push(fn);
}

// ==================== RETURN BAR (G3) ====================

function renderReturnBarHtml(state, esc) {
  const ret = state?.learnReturnTo;
  if (!ret || !ret.view) return '';
  return `
    <div class="learn-return-bar" role="region" aria-label="Return to previous screen">
      <button type="button" class="btn btn-sm btn-accent" id="btn-learn-return">← Back to ${esc(ret.label || ret.view)}</button>
      <button type="button" class="btn btn-sm" id="btn-learn-return-dismiss" aria-label="Dismiss return bar">Dismiss</button>
    </div>
  `;
}

function bindReturnBar(root, ctx) {
  const { state, navigate } = ctx;
  const bar = root.querySelector('.learn-return-bar');
  if (!bar) return;
  const ret = state.learnReturnTo;
  const backBtn = bar.querySelector('#btn-learn-return');
  if (backBtn && ret) {
    backBtn.onclick = () => {
      const target = { ...ret };
      state.learnReturnTo = null;
      navigate(target.view, {
        problemId: target.problemId,
        lessonId: target.lessonId,
        returnTo: null
      });
    };
  }
  const dismissBtn = bar.querySelector('#btn-learn-return-dismiss');
  if (dismissBtn) {
    dismissBtn.onclick = () => {
      state.learnReturnTo = null;
      bar.remove();
    };
  }
}

// ==================== BOOK DRAWER (§14.4) ====================

export function closeBookDrawer() {
  const root = document.getElementById('learn-book-drawer-root');
  if (!root || root.classList.contains('hidden')) return;
  root.classList.add('hidden');
  root.innerHTML = '';
  if (bookDrawerPrevFocus && typeof bookDrawerPrevFocus.focus === 'function') {
    bookDrawerPrevFocus.focus();
  }
  bookDrawerPrevFocus = null;
}

export async function openBookDrawer({ book, page = null, chapter = null }, { api, esc, toast }) {
  const root = document.getElementById('learn-book-drawer-root');
  if (!root) return;
  bookDrawerPrevFocus = document.activeElement;
  const code = String(book || '').toUpperCase();

  let booksInfo;
  try {
    booksInfo = await api('/api/learn/books');
  } catch (err) {
    toast(err.message, 'error');
    return;
  }

  const entry = (booksInfo.books || []).find((b) => b.code === code);
  const pageNum = page ? Number(page) : 1;
  const printedStr = entry && entry.pageOffset && pageNum
    ? ` · printed p. ${Math.max(1, pageNum - entry.pageOffset)}`
    : '';
  const pdfUrl = `/api/learn/book/${encodeURIComponent(code)}${pageNum ? `#page=${pageNum}` : ''}`;

  root.innerHTML = `
    <div class="learn-book-drawer" data-book="${esc(code)}" role="dialog" aria-modal="true" aria-label="Book reader: ${esc(entry?.title || code)}">
      <div class="drawer-header">
        <div class="drawer-title-wrap">
          <div class="eyebrow">${esc(code)}${entry?.kind === 'pdf' ? ` · p. ${esc(pageNum)}${esc(printedStr)}` : ' · EPUB'}</div>
          <strong class="drawer-title">${esc(entry?.title || code)}</strong>
        </div>
        <div class="row learn-gap-sm">
          ${entry?.available && entry?.kind === 'pdf' ? '<button type="button" class="btn btn-sm" id="btn-book-new-window">Open in new window ↗</button>' : ''}
          <button type="button" class="btn btn-sm" id="btn-book-close">Close</button>
        </div>
      </div>
      <div class="drawer-body" id="learn-book-body">
        ${!entry || !entry.available
          ? `<div class="alert alert-warn"><strong>Book not found</strong> — check the Books folder (Settings → Learn).${entry?.reason ? `<div class="small muted learn-mt-xs">${esc(entry.reason)}</div>` : ''}</div>`
          : entry.kind === 'pdf'
            ? `<iframe id="learn-book-frame" title="${esc(entry.title)}" src="${esc(pdfUrl)}"></iframe>`
            : '<div id="learn-epub-shell"><p class="small muted">Loading EPUB chapters…</p></div>'}
      </div>
    </div>
  `;

  root.classList.remove('hidden');
  root.onclick = (e) => { if (e.target === root) closeBookDrawer(); };

  const closeBtn = root.querySelector('#btn-book-close');
  closeBtn.onclick = closeBookDrawer;
  const newWinBtn = root.querySelector('#btn-book-new-window');
  if (newWinBtn) newWinBtn.onclick = () => window.open(pdfUrl, '_blank', 'noopener');
  closeBtn.focus();

  const drawer = root.querySelector('.learn-book-drawer');
  drawer.onkeydown = (e) => {
    if (e.key !== 'Tab') return;
    const focusables = drawer.querySelectorAll('button, [href], input, select, textarea, iframe, [tabindex]:not([tabindex="-1"])');
    if (focusables.length === 0) return;
    const first = focusables[0];
    const last = focusables[focusables.length - 1];
    if (e.shiftKey && document.activeElement === first) { e.preventDefault(); last.focus(); }
    else if (!e.shiftKey && document.activeElement === last) { e.preventDefault(); first.focus(); }
  };

  if (entry?.available && entry.kind === 'epub') {
    await loadEpubReader(root.querySelector('#learn-epub-shell'), code, chapter, { api, esc, toast });
  }
}

async function loadEpubReader(shell, code, initialChapter, { api, esc, toast }) {
  try {
    const tocData = await api(`/api/learn/book/${encodeURIComponent(code)}/toc`);
    const chapters = tocData.chapters || [];
    if (chapters.length === 0) {
      shell.innerHTML = '<div class="alert alert-warn">No chapters found in this EPUB.</div>';
      return;
    }

    const loadChap = async (href, frag = null) => {
      const chap = await api(`/api/learn/book/${encodeURIComponent(code)}/chapter?href=${encodeURIComponent(href || chapters[0].href)}`);
      shell.innerHTML = `
        <div class="row-between learn-epub-bar">
          <select id="learn-epub-chapter" class="learn-epub-select" aria-label="EPUB chapter">
            ${chapters.map((c) => `<option value="${esc(c.href)}" ${c.href === chap.href ? 'selected' : ''}>${esc(c.title)}</option>`).join('')}
          </select>
          <div class="row learn-gap-sm">
            <button type="button" class="btn btn-sm" id="btn-epub-prev" ${!chap.prevHref ? 'disabled' : ''}>← Prev</button>
            <button type="button" class="btn btn-sm" id="btn-epub-next" ${!chap.nextHref ? 'disabled' : ''}>Next →</button>
          </div>
        </div>
        <div class="learn-epub">${chap.html}</div>
      `;
      shell.querySelector('#learn-epub-chapter').onchange = (e) => loadChap(e.target.value);
      const prev = shell.querySelector('#btn-epub-prev');
      const next = shell.querySelector('#btn-epub-next');
      if (prev && chap.prevHref) prev.onclick = () => loadChap(chap.prevHref);
      if (next && chap.nextHref) next.onclick = () => loadChap(chap.nextHref);
      shell.querySelectorAll('[data-epub-href]').forEach((a) => {
        a.onclick = (e) => {
          e.preventDefault();
          loadChap(a.dataset.epubHref, a.dataset.epubFrag);
        };
      });
      if (frag) shell.querySelector(`[id="${CSS.escape(frag)}"]`)?.scrollIntoView({ block: 'start' });
    };

    await loadChap(initialChapter || chapters[0].href);
  } catch (err) {
    toast(err.message, 'error');
    shell.innerHTML = `<div class="alert alert-danger">${esc(err.message)}</div>`;
  }
}

// ==================== PRACTICE "STUCK? -> LEARN" DRAWER (§15.3) ====================

export function closePracticeStuckDrawer() {
  const root = document.getElementById('practice-stuck-drawer-root');
  if (!root || root.classList.contains('hidden')) return;
  root.classList.add('hidden');
  root.innerHTML = '';
  if (stuckDrawerPrevFocus && typeof stuckDrawerPrevFocus.focus === 'function') {
    stuckDrawerPrevFocus.focus();
  }
  stuckDrawerPrevFocus = null;
}

/** Where a suggested concept comes from (the `basis` of /api/learn/stuck/suggest). */
const SUGGEST_BASIS = {
  known: 'Linked by hand',
  tags: 'From the problem\'s tags',
  editorial: 'Named in the editorial',
  statement: 'Worked out from the statement',
  title: 'Worked out from the title',
  twin: 'From a problem with the same title on another site',
  guess: 'Best guess from the title and level'
};

export function openPracticeStuckDrawer(problemId, ctx, problemTitle = '') {
  const { api, esc, toast, navigate } = ctx;
  const root = document.getElementById('practice-stuck-drawer-root');
  if (!root) return;
  stuckDrawerPrevFocus = document.activeElement;
  const returnTo = { view: 'practice', problemId, label: problemTitle || problemId };

  root.innerHTML = `
    <div class="practice-stuck-drawer" role="dialog" aria-modal="true" aria-label="Stuck? Search Learn">
      <div class="drawer-header">
        <div class="drawer-title-wrap">
          <div class="eyebrow">STUCK? → LEARN</div>
          <strong class="drawer-title">Find the missing idea</strong>
        </div>
        <button type="button" class="btn btn-sm" id="btn-stuck-close">Close</button>
      </div>
      <div class="drawer-body stack">
        <div class="card card-muted learn-card-flush">
          <div class="eyebrow">TIER 1 · GENERAL TOOLS (NOT RECORDED AS A HINT)</div>
          <p class="small muted learn-desc">Searching for an idea yourself uses none of the problem's hidden tags and keeps your attempt independent.</p>
          <div class="row learn-gap-sm learn-mb-sm">
            <button type="button" class="btn btn-sm" data-stuck-index="stuck">Stuck Method</button>
            <button type="button" class="btn btn-sm" data-stuck-index="constraints">Constraint Table</button>
            <button type="button" class="btn btn-sm" data-stuck-index="symptoms">Symptom Index</button>
          </div>
          <form id="form-stuck-search" class="row learn-gap-sm">
            <input id="stuck-q" type="search" class="learn-search-input" placeholder="Search Learn (e.g. monotone, binary search, DSU)...">
            <button type="submit" class="btn btn-sm btn-accent">Search</button>
          </form>
          <div id="stuck-search-results" class="learn-results"></div>
        </div>

        <div class="card learn-card-flush learn-tier2-card">
          <div class="eyebrow learn-eyebrow-warn">TIER 2 · PROBLEM-SPECIFIC (RECORDED AS HINT 1)</div>
          <p class="small muted learn-desc">
            <strong>Warning:</strong> Suggesting concepts uses this problem's hidden tags, editorial or statement and records <strong>Hint 1</strong> on this attempt (so it can no longer count as an unassisted independent solve).
          </p>
          <button type="button" class="btn btn-warning btn-sm" id="btn-practice-suggest">Suggest concepts for this problem (Hint 1)</button>
          <div id="stuck-suggest-confirm" class="hidden learn-confirm-box">
            <div class="alert alert-warn small learn-confirm-alert">
              This tells you which topics the problem likely needs and counts as <strong>Hint 1</strong> for this attempt. Continue?
            </div>
            <div class="row learn-gap-md">
              <button type="button" class="btn btn-sm" id="btn-suggest-cancel">Cancel</button>
              <button type="button" class="btn btn-sm btn-warning" id="btn-suggest-confirm">Yes, show concepts (record Hint 1)</button>
            </div>
          </div>
          <div id="stuck-suggest-results" class="stack learn-mt-sm"></div>
        </div>
      </div>
    </div>
  `;

  root.classList.remove('hidden');
  root.onclick = (e) => { if (e.target === root) closePracticeStuckDrawer(); };
  root.querySelector('#btn-stuck-close').onclick = closePracticeStuckDrawer;

  root.querySelectorAll('[data-stuck-index]').forEach((b) => {
    b.onclick = () => {
      closePracticeStuckDrawer();
      navigate('learn-index', { learnIndexKind: b.dataset.stuckIndex, returnTo });
    };
  });

  root.querySelector('#form-stuck-search').onsubmit = async (e) => {
    e.preventDefault();
    const q = root.querySelector('#stuck-q').value.trim();
    const out = root.querySelector('#stuck-search-results');
    if (!q) { out.innerHTML = ''; return; }
    try {
      const res = await api(`/api/learn/search?q=${encodeURIComponent(q)}&limit=8`);
      if (!res.results.length) {
        out.innerHTML = '<p class="small muted">No matching Learn sections yet.</p>';
        return;
      }
      out.innerHTML = res.results.map((r) => `
        <button type="button" class="learn-result-item" data-stuck-open="${esc(r.id)}" data-stuck-kind="${esc(r.kind)}" data-stuck-art="${esc(r.articleId || '')}">
          <div class="learn-result-copy">
            <strong>${esc(r.title)}</strong>
            <div class="small muted">${r.snippetHtml}</div>
          </div>
          <span class="pill">L${esc(r.level)}</span>
        </button>
      `).join('');
      out.querySelectorAll('[data-stuck-open]').forEach((btn) => {
        btn.onclick = () => {
          closePracticeStuckDrawer();
          if (btn.dataset.stuckKind === 'section') {
            navigate('learn-article', { learnArticleId: btn.dataset.stuckArt, learnSectionId: btn.dataset.stuckOpen, returnTo });
          } else {
            navigate('learn-article', { learnArticleId: btn.dataset.stuckOpen, learnSectionId: null, returnTo });
          }
        };
      });
    } catch (err) {
      out.innerHTML = `<div class="alert alert-danger small">${esc(err.message)}</div>`;
    }
  };

  const suggestBtn = root.querySelector('#btn-practice-suggest');
  const confirmBox = root.querySelector('#stuck-suggest-confirm');
  suggestBtn.onclick = () => confirmBox.classList.remove('hidden');
  root.querySelector('#btn-suggest-cancel').onclick = () => confirmBox.classList.add('hidden');
  root.querySelector('#btn-suggest-confirm').onclick = async () => {
    try {
      const res = await api('/api/learn/stuck/suggest', {
        method: 'POST',
        body: JSON.stringify({ problemId, confirm: true })
      });
      confirmBox.classList.add('hidden');
      const box = root.querySelector('#stuck-suggest-results');
      if (!res.targets.length) {
        box.innerHTML = '<div class="alert alert-info small">Recorded Hint 1, but the Learn library is not available.</div>';
      } else {
        box.innerHTML = `
          <div class="alert alert-warn small learn-card-flush">Recorded <strong>Hint 1</strong> for ${esc(problemId)}. Suggested Learn concepts:</div>
          ${res.targets.every((t) => t.basis === 'guess') ? '<p class="small muted learn-desc">The library has no tags or statement for this problem, so these are guesses and may be wrong. Trust your own reading first.</p>' : ''}
          ${res.targets.map((t) => `
            <button type="button" class="learn-result-item" data-sugg-id="${esc(t.id)}" data-sugg-art="${esc(t.articleId || t.id)}" data-sugg-kind="${esc(t.kind)}">
              <div class="learn-result-copy">
                <span><strong>${esc(t.id)}</strong> · ${esc(t.title)}</span>
                <div class="small muted">${esc(SUGGEST_BASIS[t.basis] || '')}</div>
              </div>
              ${t.level !== null ? `<span class="pill">L${esc(t.level)}</span>` : ''}
            </button>
          `).join('')}
        `;
        box.querySelectorAll('[data-sugg-id]').forEach((b) => {
          b.onclick = () => {
            closePracticeStuckDrawer();
            if (b.dataset.suggKind === 'section') {
              navigate('learn-article', { learnArticleId: b.dataset.suggArt, learnSectionId: b.dataset.suggId, returnTo });
            } else {
              navigate('learn-article', { learnArticleId: b.dataset.suggArt, learnSectionId: null, returnTo });
            }
          };
        });
      }
      toast('Concept suggestions disclosed (Hint 1 recorded).', 'warn');
    } catch (err) {
      toast(err.message, 'error');
    }
  };
}

// ==================== SHARED LINK BINDING ====================

export function bindLearnLinks(container, ctx, opts = {}) {
  const { navigate } = ctx;
  const { currentArticleId = null, onSameArticleSection = null } = opts;

  container.querySelectorAll('[data-open-article]').forEach((el) => {
    el.onclick = (e) => {
      e.preventDefault();
      const targetArt = el.dataset.openArticle;
      if (currentArticleId && targetArt === currentArticleId && onSameArticleSection) {
        onSameArticleSection(null);
        return;
      }
      navigate('learn-article', { learnArticleId: targetArt, learnSectionId: null });
    };
  });

  container.querySelectorAll('[data-open-section]').forEach((el) => {
    el.onclick = (e) => {
      e.preventDefault();
      const secId = el.dataset.openSection;
      const artId = el.dataset.articleId || secId.split('.')[0];
      if (currentArticleId && artId === currentArticleId && onSameArticleSection) {
        onSameArticleSection(secId);
        return;
      }
      navigate('learn-article', { learnArticleId: artId, learnSectionId: secId });
    };
  });

  container.querySelectorAll('[data-open-index]').forEach((el) => {
    el.onclick = (e) => {
      e.preventDefault();
      navigate('learn-index', {
        learnIndexKind: el.dataset.openIndex,
        learnIndexLevel: el.dataset.level !== undefined ? Number(el.dataset.level) : null
      });
    };
  });

  container.querySelectorAll('[data-open-shelf]').forEach((el) => {
    el.onclick = (e) => {
      e.preventDefault();
      navigate('learn-shelf', { learnShelfId: el.dataset.openShelf, learnCardId: el.dataset.openCard || null });
    };
  });

  container.querySelectorAll('a.learn-link[data-learn-target]').forEach((el) => {
    el.onclick = (e) => {
      e.preventDefault();
      const tgt = el.dataset.learnTarget;
      if (tgt.startsWith('IDX-')) {
        const rest = tgt.slice(4);
        if (/^L[0-8]$/.test(rest)) navigate('learn-index', { learnIndexKind: 'checklist', learnIndexLevel: Number(rest.slice(1)) });
        else navigate('learn-index', { learnIndexKind: rest });
      } else if (/^REF-\d{2}\.\d{3}$/.test(tgt)) {
        navigate('learn-shelf', { learnShelfId: tgt.split('.')[0], learnCardId: tgt });
      } else if (/^REF-\d{2}$/.test(tgt)) {
        navigate('learn-shelf', { learnShelfId: tgt });
      } else if (tgt.includes('.') && !tgt.endsWith('.frame')) {
        const artId = tgt.split('.')[0];
        if (currentArticleId && artId === currentArticleId && onSameArticleSection) {
          onSameArticleSection(tgt);
          return;
        }
        navigate('learn-article', { learnArticleId: artId, learnSectionId: tgt });
      } else {
        const artId = tgt.replace(/\.frame$/, '');
        if (currentArticleId && artId === currentArticleId && onSameArticleSection) {
          onSameArticleSection(null);
          return;
        }
        navigate('learn-article', { learnArticleId: artId, learnSectionId: null });
      }
    };
  });

  container.querySelectorAll('a.book-link[data-book]').forEach((el) => {
    el.onclick = (e) => {
      e.preventDefault();
      openBookDrawer({
        book: el.dataset.book,
        page: el.dataset.page || null,
        chapter: el.dataset.chapter || null
      }, ctx);
    };
  });
}

// ==================== 1. LEARN HOME (renderLearn, §14.2 & §22) ====================

export async function renderLearn(root, ctx) {
  cleanupLearnView();
  const { api, esc, state, navigate, toast } = ctx;
  state.learnHome = 'learn';
  const ov = await api('/api/learn/overview');

  if (ov.fairModeLocked) {
    root.innerHTML = `
      <div class="alert alert-warn learn-locked">
        <strong>Learn is locked during Fair Mode.</strong>
        <p class="small learn-desc">Study articles, indexes, and local books are unavailable while a timed contest is running.</p>
        <button type="button" class="btn btn-sm btn-accent" data-go="contests">Return to Contest Room →</button>
      </div>`;
    root.querySelector('[data-go]').onclick = () => navigate('contests');
    return;
  }

  state.learnSettings = ov.settings || { maxLevelMode: 'mine', includeBeyond: false, showDrafts: true, collapseAboveLevel: false };
  const returnBarHtml = renderReturnBarHtml(state, esc);

  if (!ov.available) {
    const booksBadge = ov.booksTotalCount ? ` · ${esc(ov.booksFoundCount ?? 0)} OF ${esc(ov.booksTotalCount)} LOCAL BOOKS` : '';
    root.innerHTML = `
      ${returnBarHtml}
      <div class="page-header learn-header">
        <div class="eyebrow">SUMMIT LEARN · OFFLINE CONCEPT LIBRARY${booksBadge}</div>
        <h1>Learn</h1>
      </div>
      <div class="alert alert-info learn-empty">
        <strong>${ov.newerSchema ? 'This Learn library needs a newer version of Summit' : 'The Learn library is not on this computer yet'}</strong>
        <p class="small muted learn-mt-xs">${ov.newerSchema ? 'Update Summit to read it.' : 'The Ladder and the Problem Library work without it.'} Your notes and reading progress are safe.</p>
        <button type="button" class="btn btn-sm btn-accent" id="btn-learn-empty-ladder">Open the Ladder</button>
        <div id="learn-empty-books" class="row learn-gap-sm learn-mt-sm"></div>
      </div>`;
    bindReturnBar(root, ctx);
    root.querySelector('#btn-learn-empty-ladder').onclick = () => navigate('ladder');
    const { books = [] } = await api('/api/learn/books').catch(() => ({}));
    const shelf = root.querySelector('#learn-empty-books');
    if (shelf) {
      shelf.innerHTML = books.filter((b) => b.available).map((b) => `<button type="button" class="btn btn-sm" data-empty-book="${esc(b.code)}">${esc(b.title)}</button>`).join('');
      shelf.querySelectorAll('[data-empty-book]').forEach((b) => { b.onclick = () => openBookDrawer({ book: b.dataset.emptyBook }, ctx); });
    }
    return;
  }

  const levelFilter = state.learnLevelFilter ?? 'all';
  const domainFilter = state.learnDomainFilter || '';
  const maxLv = ov.effectiveMaxLevel ?? null;
  const qs = new URLSearchParams();
  if (levelFilter !== 'all') qs.set('level', String(levelFilter));
  if (domainFilter) qs.set('domain', domainFilter);

  const allInScopeQs = new URLSearchParams();
  if (levelFilter !== 'all') allInScopeQs.set('level', String(levelFilter));

  const [{ articles }, scopeAllRes, bmData, noteData, whole] = await Promise.all([
    api(`/api/learn/articles?${qs}`),
    domainFilter ? api(`/api/learn/articles?${allInScopeQs}`) : Promise.resolve(null),
    api('/api/learn/bookmarks').catch(() => ({ bookmarks: [] })),
    api('/api/learn/notes').catch(() => ({ notes: [] })),
    api('/api/learn/articles?maxLevel=all')
  ]);
  const scopeArticles = scopeAllRes ? scopeAllRes.articles : articles;
  const domainCounts = new Map();
  for (const a of scopeArticles) {
    domainCounts.set(a.domain, (domainCounts.get(a.domain) || 0) + 1);
  }
  const visibleDomains = (ov.domains || [])
    .map((d) => ({ ...d, count: domainCounts.get(d.code) || 0 }))
    .filter((d) => d.count > 0 || d.code === domainFilter);
  const bookmarks = bmData.bookmarks || [];
  const notes = noteData.notes || [];
  const booksFound = ov.booksFoundCount ?? 0;
  const scopeLabel = levelFilter !== 'all'
    ? `L${levelFilter}`
    : (maxLv !== null ? `UP TO L${maxLv}` : 'ALL LEVELS');

  const mode = state.learnSettings.maxLevelMode;
  const prefsSummary = [
    mode === 'all' ? 'all levels' : `up to L${mode === 'mine' ? ov.userLevel : mode}`,
    state.learnSettings.includeBeyond ? 'beyond contests' : '',
    state.learnSettings.showDrafts ? '' : 'unfinished hidden'
  ].filter(Boolean).join(' · ');

  root.innerHTML = `
    ${returnBarHtml}
    <div class="page-header learn-header browse">
      <div class="row-between">
        <div>
          <div class="eyebrow">SUMMIT LEARN · ${esc(ov.counts?.articles || articles.length)} ARTICLES · ${esc(ov.counts?.sections || 0)} SECTIONS · ${esc(booksFound)} LOCAL BOOKS</div>
          <h1>Learn</h1>
        </div>
        <div class="learn-head-actions">
          <details class="learn-prefs" ${state.learnPrefsOpen ? 'open' : ''}>
            <summary class="btn btn-sm">Reading preferences · ${esc(prefsSummary)}</summary>
            <div class="learn-header-controls">
              <label class="small learn-toggle-inline">Reading level
                <select id="learn-maxlevel" class="learn-compact-select">
                  <option value="mine" ${state.learnSettings.maxLevelMode === 'mine' ? 'selected' : ''}>Up to my level (L${esc(ov.userLevel)})</option>
                  <option value="all" ${state.learnSettings.maxLevelMode === 'all' ? 'selected' : ''}>All levels (L0–L8)</option>
                  ${[0,1,2,3,4,5,6,7,8].map((lv) => `<option value="${lv}" ${String(state.learnSettings.maxLevelMode) === String(lv) ? 'selected' : ''}>Up to L${lv}</option>`).join('')}
                </select>
              </label>
              <label class="small learn-toggle-inline"><input id="learn-beyond" type="checkbox" class="learn-checkbox" ${state.learnSettings.includeBeyond ? 'checked' : ''}> Beyond contests</label>
              <label class="small learn-toggle-inline"><input id="learn-drafts" type="checkbox" class="learn-checkbox" ${state.learnSettings.showDrafts ? 'checked' : ''}> Show unfinished articles</label>
            </div>
          </details>
        </div>
      </div>
    </div>

    <div class="learn-doors">${dsaDoor()}${catalogDoor()}${quantDoor()}</div>

    <div class="card learn-search-wrap">
      <form id="form-learn-search" class="row learn-gap-md">
        <input id="learn-q" type="search" class="learn-search-input" value="${esc(state.learnQuery || '')}" aria-label="Search concepts, symptoms, IDs or books" placeholder="Search concepts, IDs or books…">
        <kbd class="learn-slash" title="Press / to search">/</kbd>
        <button type="submit" class="btn btn-accent btn-sm">Search</button>
        ${state.learnQuery ? '<button type="button" class="btn btn-sm" id="btn-learn-q-clear">Clear</button>' : ''}
      </form>
      <details class="learn-lookups" ${matchMedia('(min-width: 961px)').matches ? 'open' : ''}>
        <summary>Lookup tools</summary>
        <div class="learn-stuck-panel" aria-label="I'm stuck lookup tools">
          <button type="button" class="btn" data-open-index="stuck">◈ Stuck Method</button>
          <button type="button" class="btn" data-open-index="constraints">⊞ Constraint → Technique</button>
          <button type="button" class="btn" data-open-index="symptoms">✦ Symptom Index</button>
          <button type="button" class="btn" data-open-index="cf-tags">Codeforces Tags</button>
          <button type="button" class="btn" data-open-index="cses">CSES Sections</button>
          <button type="button" class="btn" data-open-index="acl">AtCoder Library</button>
          <span class="small muted learn-help">Also try DS-08.01 or CLRS:590</span>
        </div>
      </details>
      <div id="learn-results" class="learn-results" role="listbox" aria-label="Search results"></div>
    </div>

    ${(ov.continue || []).length > 0 ? `
      <div class="card card-muted learn-continue-card">
        <div class="eyebrow learn-eyebrow-mb">CONTINUE READING</div>
        <div class="learn-continue">
          ${ov.continue.map((c) => `
            <button type="button" class="btn btn-sm" data-open-section="${esc(c.sectionId)}" data-article-id="${esc(c.articleId)}">
              ${c.read ? '✓ ' : '▸ '}${esc(c.sectionId)} · ${esc(c.title)} <span class="muted">(${Math.round(c.scrollPct || 0)}%)</span>
            </button>
          `).join('')}
        </div>
      </div>` : ''}

    <section class="card cat" id="learn-catalog" aria-label="Competitive Programming subjects"></section>

    <div class="card">
      <div class="eyebrow learn-eyebrow-mb">BROWSE BY LEVEL &amp; DOMAIN · SHOWING ${articles.length} ARTICLE${articles.length === 1 ? '' : 'S'} (${esc(scopeLabel)})</div>
      <div class="learn-level-rail" role="tablist" aria-label="Levels L0 to L8">
        <button type="button" class="btn btn-sm ${levelFilter === 'all' ? 'btn-accent' : ''}" data-learn-level="all">${maxLv !== null ? `Up to L${esc(maxLv)}` : 'All Levels'}</button>
        ${(ov.levels || []).map((lv) => `
          <button type="button" class="btn btn-sm ${String(levelFilter) === String(lv.level) ? 'btn-accent' : ''} ${lv.level === ov.userLevel ? 'is-mine' : ''} ${maxLv !== null && lv.level > maxLv ? 'is-above-level' : ''}" data-learn-level="${lv.level}">
            L${lv.level} <span class="learn-level-meta">(${lv.articles}${lv.sections ? ` · ${lv.done}/${lv.sections}` : ''})</span>
          </button>
        `).join('')}
      </div>

      <div class="learn-domain-filter" aria-label="Filter by domain">
        <button type="button" class="btn btn-sm ${!domainFilter ? 'btn-accent' : ''}" data-learn-domain="">All Domains (${scopeArticles.length})</button>
        ${visibleDomains.map((d) => `
          <button type="button" class="btn btn-sm ${domainFilter === d.code ? 'btn-accent' : ''}" data-learn-domain="${esc(d.code)}">${esc(d.code)} · ${esc(d.name)} (${d.count})</button>
        `).join('')}
      </div>

      <div class="learn-grid">
        ${articles.length === 0
          ? '<p class="small muted">No articles match this filter yet.</p>'
          : articles.map((a) => `
            <button type="button" class="learn-card" data-open-article="${esc(a.id)}" data-level-min="${a.levelMin}" data-status="${esc(a.status)}">
              <div class="row-between">
                <span class="pill"><strong>${esc(a.id)}</strong> · L${a.levelMin}${a.levelMax !== a.levelMin ? `–L${a.levelMax}` : ''}</span>
                <div class="row learn-gap-xs">
                  ${a.status === 'draft' ? '<span class="pill learn-draft-badge">Unfinished</span>' : ''}
                  ${a.hard ? '<span class="pill pill-warn">Hard</span>' : ''}
                  <span class="small muted">${esc(a.minutes)}m</span>
                </div>
              </div>
              <strong class="learn-card-title">${esc(a.title)}</strong>
              <span class="small muted">${esc(a.summaryLine)}</span>
              <div class="row-between small muted">
                <span>${a.sectionCount} section(s)</span>
                <span>${a.readPct}% read</span>
              </div>
              <progress class="learn-card-progress" value="${a.readPct}" max="100" data-pct="${a.readPct}" aria-label="${a.readPct}% read"></progress>
            </button>
          `).join('')}
      </div>
    </div>

    <div class="grid grid-2 learn-home-panels">
      <div class="card learn-bookmarks">
        <h2 class="learn-panel-title">Bookmarks (${bookmarks.length})</h2>
        ${bookmarks.length === 0
          ? '<p class="small muted learn-mt-0">No bookmarked sections yet. Bookmark any section while reading to pin it here.</p>'
          : `<div class="stack learn-gap-sm">${bookmarks.map((bm) => `
              <button type="button" class="learn-result-item" data-open-section="${esc(bm.sectionId)}" data-article-id="${esc(bm.articleId)}">
                <div class="learn-result-copy">
                  <strong>${esc(bm.title || bm.label || bm.sectionId)}</strong>
                  <div class="small muted">${esc(bm.sectionId)}${bm.articleTitle ? ` · ${esc(bm.articleTitle)}` : ''}</div>
                </div>
                <span class="pill">L${esc(bm.level)}</span>
              </button>
            `).join('')}</div>`}
      </div>

      <div class="card learn-notes-list">
        <h2 class="learn-panel-title">Margin Notes (${notes.length})</h2>
        ${notes.length === 0
          ? '<p class="small muted learn-mt-0">No margin notes saved yet. Add a note to any section to build your personal notebook.</p>'
          : `<div class="stack learn-gap-sm">${notes.map((nt) => `
              <button type="button" class="learn-result-item" data-open-section="${esc(nt.sectionId)}" data-article-id="${esc(nt.articleId)}">
                <div class="learn-result-copy">
                  <strong>${esc(nt.title || nt.sectionId)}</strong> <span class="small muted">${esc(nt.sectionId)}</span>
                  <div class="small muted learn-note-excerpt">${esc(nt.body.slice(0, 140))}${nt.body.length > 140 ? '…' : ''}</div>
                </div>
                <span class="pill">L${esc(nt.level)}</span>
              </button>
            `).join('')}</div>`}
      </div>
    </div>

    <div class="grid grid-2 learn-home-panels">
      <div class="card">
        <h2 class="learn-panel-title">Reference Shelves</h2>
        <div class="learn-shelves">
          ${(ov.shelves || []).length === 0
            ? '<span class="small muted">No reference shelves compiled yet.</span>'
            : ov.shelves.map((s) => `
              <button type="button" class="btn btn-sm ${!s.contestPath ? 'is-beyond' : ''}" data-open-shelf="${esc(s.id)}">
                ${esc(s.id)} · ${esc(s.title)} (${s.cardCount})
              </button>
            `).join('')}
        </div>
      </div>

      <div class="card">
        <h2 class="learn-panel-title">Level Checklists (Self-Check)</h2>
        <p class="small muted learn-mt-0">Self-reported readiness ticks — never counted as evidence.</p>
        <div class="learn-checklists">
          ${[0,1,2,3,4,5,6,7,8].map((lv) => {
            const tot = Number(ov.checklistTotals?.[String(lv)] || 0);
            const tk = Number(ov.checklistTicked?.[String(lv)] || 0);
            return `<button type="button" class="btn btn-sm" data-open-index="checklist" data-level="${lv}">L${lv}${tot ? ` (${tk}/${tot})` : ''}</button>`;
          }).join('')}
        </div>
      </div>
    </div>

  `;

  root.querySelector('#btn-dsa-map').onclick = () => navigate('dsa');
  root.querySelector('#btn-computer-science').onclick = () => navigate('learn-catalog');
  root.querySelector('#btn-quant-trading').onclick = () => navigate('learn-quant');
  renderCatalog(root.querySelector('#learn-catalog'), { only: 'cp', articles: whole.articles, domains: ov.domains || [], userLevel: ov.userLevel, state, navigate, esc });
  root.querySelector('.learn-prefs').ontoggle = (e) => { state.learnPrefsOpen = e.target.open; };
  bindReturnBar(root, ctx);

  // Search handling (live + keyboard navigation + exact ID jump)
  const searchInput = root.querySelector('#learn-q');
  const resultsBox = root.querySelector('#learn-results');
  let focusedIdx = -1;

  const runSearch = async (jumpIfExact = false) => {
    const q = searchInput.value.trim();
    state.learnQuery = q;
    if (!q) { resultsBox.innerHTML = ''; focusedIdx = -1; return; }
    try {
      const res = await api(`/api/learn/search?q=${encodeURIComponent(q)}&beyond=${state.learnSettings.includeBeyond ? '1' : '0'}`);
      if (jumpIfExact && res.exactJump) {
        const ej = res.exactJump;
        if (ej.kind === 'book') return openBookDrawer({ book: ej.bookCode, page: ej.page, chapter: ej.chapter }, ctx);
        if (ej.kind === 'section') return navigate('learn-article', { learnArticleId: ej.articleId, learnSectionId: ej.id });
        if (ej.kind === 'article') return navigate('learn-article', { learnArticleId: ej.id, learnSectionId: null });
        if (ej.kind === 'card') return navigate('learn-shelf', { learnShelfId: ej.shelfId, learnCardId: ej.id });
      }
      if (!res.results.length) {
        resultsBox.innerHTML = `<p class="small muted">No results for "${esc(q)}" (${res.tookMs} ms).</p>`;
        return;
      }
      focusedIdx = -1;
      resultsBox.innerHTML = res.results.map((r, idx) => `
        <button type="button" class="learn-result-item" role="option" data-learn-result="${idx}" data-res-id="${esc(r.id)}" data-res-kind="${esc(r.kind)}" data-res-art="${esc(r.articleId || '')}" data-res-book="${esc(r.bookCode || '')}" data-res-page="${esc(r.page || '')}" data-res-chap="${esc(r.chapter || '')}">
          <div class="learn-result-copy">
            <div>
              <strong>${esc(r.title)}</strong>
              <span class="small muted">${esc(r.id)}</span>
              ${r.kind === 'article' ? '<span class="pill learn-kind-pill">Article</span>' : ''}
            </div>
            <div class="small muted learn-result-snippet">${r.snippetHtml}</div>
          </div>
          <span class="pill">L${esc(r.level)}</span>
        </button>
      `).join('');

      resultsBox.querySelectorAll('[data-learn-result]').forEach((btn) => {
        btn.onclick = () => {
          const kind = btn.dataset.resKind;
          if (kind === 'book') return openBookDrawer({ book: btn.dataset.resBook, page: btn.dataset.resPage || null, chapter: btn.dataset.resChap || null }, ctx);
          if (kind === 'section') return navigate('learn-article', { learnArticleId: btn.dataset.resArt, learnSectionId: btn.dataset.resId });
          if (kind === 'card') return navigate('learn-shelf', { learnShelfId: btn.dataset.resArt, learnCardId: btn.dataset.resId });
          return navigate('learn-article', { learnArticleId: btn.dataset.resId, learnSectionId: null });
        };
      });
    } catch (err) {
      toast(err.message, 'error');
    }
  };

  let debounce = null;
  searchInput.oninput = () => {
    clearTimeout(debounce);
    debounce = setTimeout(() => runSearch(false), 160);
  };
  searchInput.onkeydown = (e) => {
    const items = resultsBox.querySelectorAll('[data-learn-result]');
    if (!items.length) return;
    if (e.key === 'ArrowDown') {
      e.preventDefault();
      focusedIdx = (focusedIdx + 1) % items.length;
      items.forEach((el, i) => el.classList.toggle('is-focused', i === focusedIdx));
    } else if (e.key === 'ArrowUp') {
      e.preventDefault();
      focusedIdx = (focusedIdx - 1 + items.length) % items.length;
      items.forEach((el, i) => el.classList.toggle('is-focused', i === focusedIdx));
    } else if (e.key === 'Enter' && focusedIdx >= 0 && items[focusedIdx]) {
      e.preventDefault();
      items[focusedIdx].click();
    }
  };
  root.querySelector('#form-learn-search').onsubmit = (e) => { e.preventDefault(); runSearch(true); };
  const clr = root.querySelector('#btn-learn-q-clear');
  if (clr) clr.onclick = () => { state.learnQuery = ''; searchInput.value = ''; resultsBox.innerHTML = ''; };
  if (state.learnQuery) runSearch(false);

  // Filters & Settings
  root.querySelectorAll('[data-learn-level]').forEach((b) => {
    b.onclick = () => { state.learnLevelFilter = b.dataset.learnLevel; renderLearn(root, ctx); };
  });
  root.querySelectorAll('[data-learn-domain]').forEach((b) => {
    b.onclick = () => { state.learnDomainFilter = b.dataset.learnDomain; renderLearn(root, ctx); };
  });
  const saveSettings = async (patch) => {
    const res = await api('/api/learn/settings', { method: 'PATCH', body: JSON.stringify(patch) });
    state.learnSettings = res.settings;
    renderLearn(root, ctx);
  };
  root.querySelector('#learn-maxlevel').onchange = (e) => {
    state.learnLevelFilter = 'all';
    state.learnDomainFilter = '';
    saveSettings({ maxLevelMode: e.target.value });
  };
  root.querySelector('#learn-beyond').onchange = (e) => saveSettings({ includeBeyond: e.target.checked });
  root.querySelector('#learn-drafts').onchange = (e) => saveSettings({ showDrafts: e.target.checked });

  bindLearnLinks(root, ctx);
}

// ==================== 2. ARTICLE READER (renderLearnArticle, §14.3, §14.5 & §22) ====================

function enlargeFigure(fig, button) {
  const dialog = document.createElement('dialog');
  dialog.className = 'fx-figure-dialog';
  dialog.setAttribute('aria-label', fig.querySelector('figcaption')?.textContent.trim() || 'Diagram');
  const place = document.createComment('enlarged figure');
  fig.replaceWith(place);
  dialog.append(fig);
  document.body.append(dialog);
  button.textContent = 'Close';
  dialog.onclick = (e) => { if (e.target === dialog) dialog.close(); };
  dialog.onclose = () => {
    button.textContent = 'Enlarge';
    if (place.isConnected) place.replaceWith(fig);
    dialog.remove();
    if (fig.isConnected) button.focus({ preventScroll: true });
  };
  registerCleanup(() => dialog.open && dialog.close());
  dialog.showModal();
}

function computeSectionScrollPct(secEl) {
  const rect = secEl.getBoundingClientRect();
  const vh = window.innerHeight || 800;
  if (rect.height <= vh) {
    return rect.top <= vh * 0.5 && rect.bottom >= vh * 0.5 ? 100 : 0;
  }
  const readPast = Math.max(0, vh * 0.5 - rect.top);
  const maxTravel = Math.max(1, rect.height - vh * 0.5);
  return Math.min(100, Math.round((readPast / maxTravel) * 10000) / 100);
}

/** The catalog of the computer science subjects, opened with the Computer Science button. */
export async function renderLearnCatalog(root, ctx) {
  const { api, esc, state, navigate } = ctx;
  const ov = await api('/api/learn/overview');
  // Learn's home explains a locked or missing library.
  if (ov.fairModeLocked || !ov.available) return renderLearn(root, ctx);
  const { articles } = await api('/api/learn/articles?maxLevel=all');
  state.learnHome = 'learn-catalog';
  root.innerHTML = `
    ${renderReturnBarHtml(state, esc)}
    <button type="button" class="btn btn-sm learn-back-btn cat-back" id="btn-back-learn">← Learn</button>
    <section class="card cat" id="learn-catalog" aria-label="Computer Science subjects"></section>`;
  bindReturnBar(root, ctx);
  root.querySelector('#btn-back-learn').onclick = () => navigate('learn');
  renderCatalog(root.querySelector('#learn-catalog'), { only: 'cs', articles, domains: ov.domains || [], userLevel: ov.userLevel, state, navigate, esc });
}

/** One shelf and one contents list: which of them folds depends on the width the reader really has. */
export function foldReader(root) {
  const reader = root.querySelector('.learn-reader');
  const tocBox = root.querySelector('.learn-toc-toggle');
  const shelfBox = root.querySelector('.learn-side-toggle');
  let threeColumns = null;
  let oneColumn = null;
  new ResizeObserver(() => {
    const rem = parseFloat(getComputedStyle(document.documentElement).fontSize);
    const three = reader.clientWidth > 82 * rem; // same numbers as the container queries
    const one = reader.clientWidth <= 60 * rem;
    if (three !== threeColumns) { threeColumns = three; shelfBox.open = three; }
    if (one !== oneColumn) { oneColumn = one; tocBox.open = !one; }
  }).observe(reader);
}

export async function renderLearnArticle(root, articleId, sectionId, ctx) {
  cleanupLearnView();
  const { api, esc, toast, state, navigate } = ctx;
  const data = await api(`/api/learn/articles/${encodeURIComponent(articleId)}`);
  const {
    article: art,
    sections,
    prereqs,
    related,
    bookAvailability,
    practiceCount,
    practice = [],
    collapseAboveLevel = false,
    userLevel = 0
  } = data;

  const targetSectionId = sectionId || sections[0]?.id || null;
  let activeSectionId = targetSectionId;
  let collapseAbove = Boolean(collapseAboveLevel);
  const forcedOpenAbove = new Set(targetSectionId ? [targetSectionId] : []);
  const hasAboveLevelSections = sections.some((s) => s.aboveLevel);

  const tmpFrame = document.createElement('div');
  tmpFrame.innerHTML = art.frameHtml || '';
  const part60 = tmpFrame.querySelector('.learn-60s')?.outerHTML || '';
  const partUse = tmpFrame.querySelector('.learn-usewhen')?.outerHTML || '';
  const partStuck = tmpFrame.querySelector('.learn-stuck-questions')?.outerHTML || '';
  const partCheat = tmpFrame.querySelector('.learn-cheat-card')?.outerHTML || '';

  const renderStubHtml = (s) => `
    <div class="row-between learn-stub-row">
      <div class="row learn-gap-md">
        <span class="pill" data-level="L${s.level}">L${s.level}${s.hard ? ' · Hard' : ''}</span>
        <strong>${esc(s.title)}</strong>
      </div>
      <button type="button" class="btn btn-sm" data-show-anyway="${esc(s.id)}">This is an L${s.level} section. Show anyway</button>
    </div>
  `;

  root.innerHTML = `
    ${renderReturnBarHtml(state, esc)}
    <div class="page-header learn-header has-art">
      ${headerArt(art.domain)}
      <div class="row-between">
        <div>
          <div class="eyebrow">
            <button type="button" class="btn btn-sm learn-back-btn" id="btn-back-learn">← ${state.learnHome === 'learn-catalog' ? 'The Catalog' : 'Learn'}</button>
            ${esc(art.id)} · ${esc(art.domainName)} · L${art.levelMin}${art.levelMax !== art.levelMin ? `–L${art.levelMax}` : ''} · ${esc(art.minutes)} min
            ${art.status === 'draft' ? ' <span class="pill learn-draft-badge">Unfinished</span>' : ''}
          </div>
          <h1 class="learn-article-title">${esc(art.title)}</h1>
          <p class="learn-article-summary">${esc(art.summaryLine)}</p>
          ${prereqs.length ? `<div class="row learn-prereq-row"><span class="small muted">Prerequisites:</span>${prereqs.map((pr) => `<a class="learn-link small" href="#" data-learn-target="${esc(pr.id)}" data-level="L${pr.level ?? 0}">${esc(pr.id)} · ${esc(pr.title)}</a>`).join('')}</div>` : ''}
        </div>
        ${hasAboveLevelSections ? `
          <label class="small learn-toggle-inline learn-article-toggle">
            <input type="checkbox" id="learn-collapse-above" class="learn-checkbox" ${collapseAbove ? 'checked' : ''}>
            Collapse sections above my level (L${esc(userLevel)})
          </label>` : ''}
      </div>
    </div>

    <div class="learn-reader">
    <div class="learn-reader-layout">
      <!-- LEFT STICKY TOC: folds into a disclosure when the reader is too narrow for a rail -->
      <details class="learn-toc-toggle" open>
        <summary class="learn-toc-summary">Sections (${sections.length})</summary>
        <nav class="learn-toc" aria-label="Article sections">
          <div class="eyebrow learn-toc-heading">SECTIONS (${sections.length})</div>
          ${sections.map((s) => `
            <button type="button" class="learn-toc-item ${s.read ? 'is-read' : ''} ${s.id === targetSectionId ? 'is-current' : ''} ${s.aboveLevel ? 'is-above-level' : ''}" data-open-section="${esc(s.id)}" data-article-id="${esc(art.id)}" data-level="L${s.level}" data-hard="${s.hard ? '1' : '0'}">
              <span class="learn-toc-label">${esc(s.title)}</span>
              <span class="pill learn-toc-level" data-level="L${s.level}">L${s.level}</span>
            </button>
          `).join('')}
          <button type="button" class="learn-toc-shelf">Books &amp; practice ↓</button>
        </nav>
      </details>

      <!-- CENTER ARTICLE + LAZY SECTIONS -->
      <article class="learn-article" data-article-id="${esc(art.id)}">
        <div class="learn-frame">
          ${part60}
          ${sections.length ? `<div><button type="button" class="btn btn-sm" data-open-section="${esc(sections[0].id)}" data-article-id="${esc(art.id)}" data-level="L${sections[0].level}">Start the first section →</button></div>` : ''}
          ${partUse}
          <details class="learn-map">
            <summary>Map of this article</summary>
            <ol class="small">
              ${sections.map((s) => `<li><a href="#" data-open-section="${esc(s.id)}" data-article-id="${esc(art.id)}" data-level="L${s.level}">${esc(s.title)}</a> <span class="muted">(L${s.level} · ${s.minutes} min)</span></li>`).join('')}
            </ol>
          </details>
        </div>

        <div id="learn-sections-host" class="stack">
          ${sections.map((s) => {
            const isTarget = s.id === targetSectionId;
            const startAsStub = collapseAbove && s.aboveLevel && !isTarget;
            if (startAsStub) {
              return `
                <section class="learn-section is-stub" id="sec-${esc(s.id)}" data-section-id="${esc(s.id)}" data-level="L${s.level}" data-above-level="1" data-hard="${s.hard ? '1' : '0'}" data-lazy="stub">
                  ${renderStubHtml(s)}
                </section>`;
            }
            return `
              <section class="learn-section" id="sec-${esc(s.id)}" data-section-id="${esc(s.id)}" data-level="L${s.level}" data-above-level="${s.aboveLevel ? '1' : '0'}" data-hard="${s.hard ? '1' : '0'}" data-lazy="${isTarget ? 'eager' : 'pending'}">
                <p class="small muted">Loading ${esc(s.id)} · ${esc(s.title)}…</p>
              </section>`;
          }).join('')}
        </div>

        <div class="learn-frame">
          ${partStuck}
          ${partCheat}
          ${related.length ? `
            <div class="learn-related">
              <h3>Related articles</h3>
              <div class="row learn-gap-md learn-wrap">
                ${related.map((r) => `<button type="button" class="btn btn-sm" data-open-article="${esc(r.id)}" data-level="L${r.levelMin}">${esc(r.id)} · ${esc(r.title)} (L${r.levelMin})</button>`).join('')}
              </div>
            </div>` : ''}
        </div>
      </article>

      <!-- BOOKS AND PRACTICE: a third column when there is room, otherwise a disclosure above the article -->
      <details class="learn-side-toggle">
      <summary class="learn-toc-summary learn-side-summary">Books &amp; practice</summary>
      <aside class="learn-side" aria-label="Book shelf, practice, and external links">
        <div class="card learn-card-flush learn-bookshelf">
          <div class="eyebrow learn-eyebrow-mb">BOOK SHELF</div>
          ${art.bookshelfHtml || '<p class="small muted">No book references mapped yet.</p>'}
        </div>

        <div class="card learn-card-flush learn-practice">
          <div class="eyebrow learn-eyebrow-mb">PRACTICE LADDER (${practiceCount})</div>
          ${practiceCount === 0
            ? '<p class="small muted">No practice tasks linked yet.</p>'
            : `<div class="stack">${practice.map((pr) => `
                <button type="button" class="btn btn-sm learn-list-btn" data-practice-problem="${esc(pr.id)}">
                  <span>${pr.order}. ${esc(pr.title)}</span>
                  <span class="pill">${esc(pr.difficultyLabel)}</span>
                </button>`).join('')}</div>`}
        </div>

        ${art.externalHtml ? `
          <div class="card learn-card-flush learn-external">
            <div class="eyebrow learn-eyebrow-mb">EXTERNAL REFERENCES (ONLINE)</div>
            ${art.externalHtml}
          </div>` : ''}
      </aside>
      <button type="button" class="btn btn-sm learn-side-back" hidden>↑ Back to where you were reading</button>
      </details>
    </div>
    </div>
  `;

  bindReturnBar(root, ctx);
  root.querySelector('#btn-back-learn').onclick = () => navigate(state.learnHome || 'learn');

  // Mark missing book rows in Book shelf (§14.3)
  root.querySelectorAll('.bookshelf-row[data-book-code]').forEach((row) => {
    const code = row.dataset.bookCode;
    if (bookAvailability && bookAvailability[code] === false) {
      row.classList.add('is-missing');
    }
  });

  // The article names the technique, so a problem opened from here counts as guided practice.
  root.querySelectorAll('[data-practice-problem]').forEach((b) => {
    b.onclick = async () => {
      const problemId = b.dataset.practiceProblem;
      try {
        await api('/api/learn/practice/open', { method: 'POST', body: JSON.stringify({ articleId: art.id, problemId }) });
        navigate('practice', { problemId });
      } catch (err) { toast(err.message, 'error'); }
    };
  });

  // Active TOC helper (G1)
  const setCurrentToc = (sid) => {
    if (!sid) return;
    activeSectionId = sid;
    state.learnSectionId = sid;
    root.querySelectorAll('.learn-toc-item').forEach((btn) => {
      btn.classList.toggle('is-current', btn.dataset.openSection === sid);
    });
  };

  const shelfBox = root.querySelector('.learn-side-toggle');
  foldReader(root);

  const back = root.querySelector('.learn-side-back');
  let place = null;
  root.querySelector('.learn-toc-shelf').onclick = () => {
    const at = root.querySelector(`#sec-${CSS.escape(activeSectionId || '')}`) || root.querySelector('.learn-article');
    place = { at, top: at.getBoundingClientRect().top };
    // Opening pushes the article down. Without this the browser shifts the scroll to hold the article in place.
    document.documentElement.style.overflowAnchor = 'none';
    shelfBox.open = true;
    back.hidden = false;
    shelfBox.scrollIntoView({ block: 'start', behavior: 'instant' });
    setTimeout(() => { document.documentElement.style.overflowAnchor = ''; }, 400);
  };
  back.onclick = () => {
    back.hidden = true;
    shelfBox.open = false;
    scrollBy({ top: place.at.getBoundingClientRect().top - place.top, behavior: 'instant' });
  };

  // A section counts as opened after 5 s on screen: half of it, or half the window when it is taller than the window.
  const openedSections = new Set();
  const dwellTimers = new Map();
  let dwellObserver = null;
  if ('IntersectionObserver' in window) {
    dwellObserver = new IntersectionObserver((entries) => {
      for (const entry of entries) {
        const secEl = entry.target;
        const sid = secEl.dataset.sectionId;
        if (!sid || openedSections.has(sid) || secEl.classList.contains('is-stub')) continue;
        const windowHeight = entry.rootBounds?.height || window.innerHeight;
        const enough = entry.intersectionRect.height >= 0.5 * Math.min(entry.boundingClientRect.height, windowHeight);
        if (entry.isIntersecting && enough && !document.hidden) {
          if (!dwellTimers.has(sid)) {
            const timer = setTimeout(() => {
              dwellTimers.delete(sid);
              openedSections.add(sid);
              const pct = computeSectionScrollPct(secEl);
              api('/api/learn/state/reading', {
                method: 'POST',
                body: JSON.stringify({ sectionId: sid, scrollPct: pct })
              }).catch(() => {});
            }, 5000);
            dwellTimers.set(sid, timer);
          }
        } else if (dwellTimers.has(sid)) {
          clearTimeout(dwellTimers.get(sid));
          dwellTimers.delete(sid);
        }
      }
    }, { threshold: Array.from({ length: 201 }, (_, i) => i / 200) });
    // Time in a hidden window is not reading time.
    const onVisibility = () => {
      for (const t of dwellTimers.values()) clearTimeout(t);
      dwellTimers.clear();
      if (document.hidden) return;
      for (const sid of loadedSections) {
        const el = root.querySelector(`section.learn-section[data-section-id="${sid}"]`);
        if (el) { dwellObserver.unobserve(el); dwellObserver.observe(el); }
      }
    };
    document.addEventListener('visibilitychange', onVisibility);
    registerCleanup(() => {
      document.removeEventListener('visibilitychange', onVisibility);
      dwellObserver.disconnect();
      for (const t of dwellTimers.values()) clearTimeout(t);
      dwellTimers.clear();
    });
  }

  // The last section may be too short to reach the top, so a clicked entry stays marked until the reader scrolls.
  let tocHeld = false;
  const releaseToc = () => { tocHeld = false; };
  for (const type of ['wheel', 'touchmove', 'keydown', 'pointerdown']) {
    window.addEventListener(type, releaseToc, { passive: true });
    registerCleanup(() => window.removeEventListener(type, releaseToc));
  }

  // Scroll-spy IntersectionObserver on sections (G1)
  if ('IntersectionObserver' in window) {
    const visibleSpy = new Set();
    const spy = new IntersectionObserver((entries) => {
      for (const entry of entries) {
        const sid = entry.target.dataset.sectionId;
        if (!sid) continue;
        if (entry.isIntersecting) visibleSpy.add(sid);
        else visibleSpy.delete(sid);
      }
      if (visibleSpy.size > 0 && !tocHeld) {
        const ordered = sections.find((s) => visibleSpy.has(s.id));
        if (ordered) setCurrentToc(ordered.id);
      }
    }, { rootMargin: '-12% 0px -65% 0px', threshold: 0 });
    root.querySelectorAll('section.learn-section').forEach((el) => spy.observe(el));
    registerCleanup(() => spy.disconnect());
  }

  // In-article link handler (G1: never calls navigate() when target is in this article!)
  const loadedSections = new Set();
  const inArticleLinkOpts = {
    currentArticleId: art.id,
    onSameArticleSection: async (sid) => {
      if (!sid) {
        window.scrollTo({ top: 0, behavior: 'smooth' });
        return;
      }
      const secEl = root.querySelector(`section.learn-section[data-section-id="${sid}"]`);
      if (!secEl) return;
      forcedOpenAbove.add(sid);
      tocHeld = true;
      setCurrentToc(sid);
      if (!loadedSections.has(sid)) {
        await loadSectionInto(secEl, { scrollToIt: false, restoreScroll: false });
      } else if (secEl.classList.contains('is-stub')) {
        secEl.classList.remove('is-stub');
      }
      secEl.scrollIntoView({ behavior: 'smooth', block: 'start' });
    }
  };

  // Fill in one section (§14.5 + G5 + G6 + G16)
  const loadSectionInto = async (secEl, { scrollToIt = false, restoreScroll = false } = {}) => {
    const sid = secEl.dataset.sectionId;
    if (!sid || loadedSections.has(sid)) return;
    loadedSections.add(sid);
    secEl.classList.remove('is-stub');
    secEl.dataset.lazy = 'loaded';

    try {
      const sData = await api(`/api/learn/sections/${encodeURIComponent(sid)}`);
      const { section: s, prevId, prevTitle, nextId, nextTitle, state: st } = sData;
      const metaRow = sections.find((x) => x.id === s.id);
      if (st.firstOpenedAt || st.read) openedSections.add(s.id);

      secEl.innerHTML = `
        <div class="learn-section-stub-banner">
          ${renderStubHtml(metaRow || s)}
        </div>
        <div class="learn-section-inner">
          <header class="learn-section-head">
            <h2 class="learn-section-title">${esc(s.title)}</h2>
            <div class="row learn-gap-sm">
              <span class="pill" data-level="L${s.level}">L${s.level}</span>
              ${s.hard ? '<span class="pill pill-warn">Hard</span>' : ''}
              ${metaRow?.updatedSinceRead ? '<span class="pill pill-info">Updated since you read it</span>' : ''}
              <span class="small muted">${s.minutes} min</span>
            </div>
          </header>

          <div class="learn-section-tools">
            <button type="button" class="btn btn-sm ${st.read ? 'btn-accent' : ''}" data-mark-read="${esc(s.id)}">${st.read ? '✓ Read' : 'Mark as read'}</button>
            <button type="button" class="btn btn-sm ${st.bookmarked ? 'btn-accent' : ''}" data-bookmark="${esc(s.id)}">${st.bookmarked ? '★ Bookmarked' : '☆ Bookmark'}</button>
            <button type="button" class="btn btn-sm" data-copy-id="${esc(s.id)}">Copy ID (${esc(s.id)})</button>
            <button type="button" class="btn btn-sm" data-toggle-note="${esc(s.id)}">${st.note ? '✎ Edit note' : '+ Note'}</button>
          </div>

          <div class="learn-note-wrap ${st.note ? '' : 'hidden'}">
            <textarea class="learn-note" data-section-id="${esc(s.id)}" placeholder="Personal margin note (saved locally on blur)…">${esc(st.note || '')}</textarea>
          </div>

          <div class="learn-section-body">${s.html}</div>

          <div class="row-between learn-section-pager">
            <div>${prevId ? `<button type="button" class="btn btn-sm learn-prev" data-open-section="${esc(prevId)}" data-article-id="${esc(art.id)}">← ${esc(prevTitle || prevId)}</button>` : ''}</div>
            <div>${nextId ? `<button type="button" class="btn btn-sm learn-next btn-accent" data-open-section="${esc(nextId)}" data-article-id="${esc(art.id)}">${esc(nextTitle || nextId)} →</button>` : ''}</div>
          </div>
        </div>
      `;

      // Wire stub show-anyway if later collapsed via G2 toggle
      const stubBtn = secEl.querySelector('[data-show-anyway]');
      if (stubBtn) {
        stubBtn.onclick = () => {
          forcedOpenAbove.add(s.id);
          secEl.classList.remove('is-stub');
        };
      }

      // Attach [data-copy-code] buttons to every figure.code-block (§14.3)
      secEl.querySelectorAll('figure.code-block').forEach((fig) => {
        const cap = fig.querySelector('figcaption');
        if (!cap) return;
        const copyBtn = document.createElement('button');
        copyBtn.type = 'button';
        copyBtn.className = 'btn btn-sm';
        copyBtn.dataset.copyCode = fig.dataset.codePath || '';
        copyBtn.textContent = 'Copy C++';
        copyBtn.onclick = async () => {
          try {
            let text = fig.querySelector('code')?.textContent || '';
            if (fig.dataset.codePath && !fig.dataset.codeRegion) {
              const r = await fetch(`/api/learn/code?path=${encodeURIComponent(fig.dataset.codePath)}`);
              if (r.ok) text = await r.text();
            }
            await navigator.clipboard.writeText(text);
            toast('Code copied to clipboard.');
          } catch {
            toast('Could not access clipboard.', 'warn');
          }
        };
        cap.appendChild(copyBtn);
      });

      // Attach step-through frame controls to every figure.learn-frames (§14.3)
      secEl.querySelectorAll('figure.learn-frames').forEach((fig) => {
        const slides = Array.from(fig.querySelectorAll('.learn-frame-slide'));
        if (slides.length <= 1) return;
        let idx = 0;
        const ctrl = document.createElement('div');
        ctrl.className = 'learn-frames-controls';
        ctrl.innerHTML = `
          <button type="button" class="btn btn-sm" data-frame-prev>← Prev</button>
          <span class="frame-counter small muted">Frame 1 / ${slides.length}</span>
          <button type="button" class="btn btn-sm" data-frame-next>Next →</button>
        `;
        const show = (nextIdx) => {
          idx = Math.max(0, Math.min(slides.length - 1, nextIdx));
          slides.forEach((sl, i) => sl.classList.toggle('hidden', i !== idx));
          ctrl.querySelector('.frame-counter').textContent = `Frame ${idx + 1} / ${slides.length}`;
        };
        ctrl.querySelector('[data-frame-prev]').onclick = () => show(idx - 1);
        ctrl.querySelector('[data-frame-next]').onclick = () => show(idx + 1);
        fig.appendChild(ctrl);
      });

      // Diagrams can fill the window. The figure itself moves, so frame controls keep working there.
      secEl.querySelectorAll('figure.learn-figure, figure.learn-frames').forEach((fig) => {
        if (!fig.querySelector('svg')) return;
        const button = document.createElement('button');
        button.type = 'button';
        button.className = 'btn btn-sm fx-enlarge';
        button.textContent = 'Enlarge';
        button.onclick = () => (fig.closest('dialog') ? fig.closest('dialog').close() : enlargeFigure(fig, button));
        fig.prepend(button);
      });

      // Attach self-check Got-it / Missed buttons inside <details class="answer" data-q="..."> (G6)
      secEl.querySelectorAll('details.answer').forEach((det, qIdx) => {
        const qKey = det.dataset.q || `q_${qIdx + 1}`;
        if (!det.dataset.q) det.dataset.q = qKey;
        const existingQuiz = (st.quiz || []).find(
          (q) => String(q.questionKey || q.questionNo) === qKey || String(q.questionNo) === String(qIdx + 1)
        );
        const bar = document.createElement('div');
        bar.className = 'row learn-quiz-bar';
        bar.innerHTML = `
          <span class="small muted">Self-check:</span>
          <button type="button" class="btn btn-sm ${existingQuiz?.result === 'got-it' ? 'btn-accent' : ''}" data-quiz-res="got-it">✓ Got it</button>
          <button type="button" class="btn btn-sm ${existingQuiz?.result === 'missed' ? 'btn-warning' : ''}" data-quiz-res="missed">↺ Missed</button>
        `;
        bar.querySelectorAll('[data-quiz-res]').forEach((qb) => {
          qb.onclick = async () => {
            await api('/api/learn/state/quiz', {
              method: 'POST',
              body: JSON.stringify({ sectionId: s.id, questionKey: qKey, result: qb.dataset.quizRes })
            });
            bar.querySelectorAll('[data-quiz-res]').forEach((x) => x.classList.remove('btn-accent', 'btn-warning'));
            qb.classList.add(qb.dataset.quizRes === 'got-it' ? 'btn-accent' : 'btn-warning');
            toast('Self-check saved (not graded evidence).');
          };
        });
        det.appendChild(bar);
      });

      // Section tools bindings
      const readBtn = secEl.querySelector('[data-mark-read]');
      let isRead = Boolean(st.read);
      readBtn.onclick = async () => {
        isRead = !isRead;
        openedSections.add(s.id);
        await api('/api/learn/state/reading', { method: 'POST', body: JSON.stringify({ sectionId: s.id, read: isRead }) });
        readBtn.classList.toggle('btn-accent', isRead);
        readBtn.textContent = isRead ? '✓ Read' : 'Mark as read';
        root.querySelector(`.learn-toc-item[data-open-section="${s.id}"]`)?.classList.toggle('is-read', isRead);
      };

      const bmBtn = secEl.querySelector('[data-bookmark]');
      bmBtn.onclick = async () => {
        const res = await api('/api/learn/state/bookmark', { method: 'POST', body: JSON.stringify({ sectionId: s.id, label: s.title }) });
        bmBtn.classList.toggle('btn-accent', res.bookmarked);
        bmBtn.textContent = res.bookmarked ? '★ Bookmarked' : '☆ Bookmark';
        toast(res.bookmarked ? 'Bookmarked.' : 'Bookmark removed.');
      };

      secEl.querySelector('[data-copy-id]').onclick = async () => {
        try { await navigator.clipboard.writeText(s.id); toast(`Copied ${s.id}`); } catch { toast(s.id); }
      };

      const noteWrap = secEl.querySelector('.learn-note-wrap');
      const noteArea = secEl.querySelector('textarea.learn-note');
      let lastSavedNote = st.note || '';
      secEl.querySelector('[data-toggle-note]').onclick = () => {
        noteWrap.classList.toggle('hidden');
        if (!noteWrap.classList.contains('hidden')) noteArea.focus();
      };
      // Dirty check on blur (G16)
      noteArea.onblur = async () => {
        if (noteArea.value === lastSavedNote) return;
        try {
          await api('/api/learn/state/note', { method: 'POST', body: JSON.stringify({ sectionId: s.id, body: noteArea.value }) });
          lastSavedNote = noteArea.value;
          toast('Margin note saved.');
        } catch (err) { toast(err.message, 'error'); }
      };

      bindLearnLinks(secEl, ctx, inArticleLinkOpts);

      if (dwellObserver) dwellObserver.observe(secEl);

      // Restore saved scroll_pct when opening a section (G5)
      if (restoreScroll && st.scrollPct > 0 && st.scrollPct < 100) {
        requestAnimationFrame(() => {
          // Layout position: the entrance animation still moves the section at this moment.
          let secTop = 0;
          for (let el = secEl; el; el = el.offsetParent) secTop += el.offsetTop;
          const vh = window.innerHeight || 800;
          const travel = Math.max(0, secEl.offsetHeight - vh * 0.5);
          const targetY = Math.max(0, Math.round(secTop + travel * (st.scrollPct / 100) - vh * 0.5));
          window.scrollTo({ top: targetY, behavior: 'auto' });
        });
      } else if (scrollToIt) {
        secEl.scrollIntoView({ behavior: 'auto', block: 'start' });
      }
    } catch (err) {
      secEl.innerHTML = `<div class="alert alert-danger small">${esc(err.message)}</div>`;
    }
  };

  // Show-anyway buttons for initial above-level stubs
  root.querySelectorAll('[data-show-anyway]').forEach((btn) => {
    btn.onclick = () => {
      const sid = btn.dataset.showAnyway;
      forcedOpenAbove.add(sid);
      const secEl = root.querySelector(`section.learn-section[data-section-id="${sid}"]`);
      if (secEl) loadSectionInto(secEl);
    };
  });

  // Per-article "Collapse sections above my level" toggle (G2)
  const collapseToggle = root.querySelector('#learn-collapse-above');
  if (collapseToggle) {
    collapseToggle.onchange = async () => {
      collapseAbove = collapseToggle.checked;
      try {
        const res = await api('/api/learn/settings', {
          method: 'PATCH',
          body: JSON.stringify({ collapseAboveLevel: collapseAbove })
        });
        state.learnSettings = res.settings;
      } catch (err) {
        toast(err.message, 'error');
      }
      root.querySelectorAll('section.learn-section[data-above-level="1"]').forEach((secEl) => {
        const sid = secEl.dataset.sectionId;
        if (collapseAbove && !forcedOpenAbove.has(sid)) {
          secEl.classList.add('is-stub');
        } else {
          secEl.classList.remove('is-stub');
          if (!loadedSections.has(sid)) {
            secEl.dataset.lazy = 'pending';
            loadSectionInto(secEl);
          }
        }
      });
    };
  }

  // Every section is fetched as the article opens, so the scrollbar shows its whole length from the start.
  // A section counts as read only after time on screen, so fetching one records nothing.
  // The target comes last: the saved place is found once everything above it has its height.
  const targetEl = targetSectionId ? root.querySelector(`section.learn-section[data-section-id="${targetSectionId}"]`) : null;
  const rest = [...root.querySelectorAll('section.learn-section[data-lazy="pending"]')].filter((el) => el !== targetEl);
  await Promise.all(rest.map((el) => loadSectionInto(el)));
  if (targetEl) await loadSectionInto(targetEl, { scrollToIt: Boolean(sectionId), restoreScroll: true });

  // Per-section bounding-box scroll-percentage saving (max once every 5s + on view exit, G5)
  let lastSavedAt = 0;
  const saveActiveSectionScroll = () => {
    if (!activeSectionId || !openedSections.has(activeSectionId)) return;
    const secEl = root.querySelector(`section.learn-section[data-section-id="${activeSectionId}"]`);
    if (!secEl || secEl.classList.contains('is-stub')) return;
    const pct = computeSectionScrollPct(secEl);
    api('/api/learn/state/reading', {
      method: 'POST',
      body: JSON.stringify({ sectionId: activeSectionId, scrollPct: pct })
    }).catch(() => {});
  };
  const onScroll = () => {
    if (!tocHeld && window.scrollY + window.innerHeight >= document.documentElement.scrollHeight - 2) {
      setCurrentToc(sections[sections.length - 1]?.id);
    }
    const now = Date.now();
    if (now - lastSavedAt >= 5000) {
      lastSavedAt = now;
      saveActiveSectionScroll();
    }
  };
  window.addEventListener('scroll', onScroll, { passive: true });
  registerCleanup(() => {
    window.removeEventListener('scroll', onScroll);
    saveActiveSectionScroll();
  });

  bindLearnLinks(root, ctx, inArticleLinkOpts);
}

// ==================== 3. INDEX PAGES & CHECKLISTS (renderLearnIndex) ====================

export async function renderLearnIndex(root, kind, level, ctx) {
  cleanupLearnView();
  const { api, esc, state, navigate } = ctx;
  const qs = kind === 'checklist' ? `?level=${encodeURIComponent(level ?? 0)}` : '';
  const data = await api(`/api/learn/index/${encodeURIComponent(kind)}${qs}`);

  let bodyHtml = '';
  if (kind === 'constraints') {
    bodyHtml = `
      <div class="table-wrap"><table class="learn-table">
        <thead><tr><th>Constraint</th><th>Feasible Complexity</th><th>Candidate Techniques</th><th>Books</th></tr></thead>
        <tbody>
          ${(data.rows || []).map((r) => `
            <tr>
              <td class="learn-constraint-bound">${r.boundHtml || `<code>${esc(r.bound)}</code>`}</td>
              <td class="learn-constraint-complexity">${r.complexityHtml || `<strong>${esc(r.complexity)}</strong>`}</td>
              <td class="learn-constraint-targets">${r.targets.map((t) => `<a class="learn-link" href="#" data-learn-target="${esc(t.id)}">${esc(t.title)}</a>`).join('')}</td>
              <td class="small muted">${esc((r.sources || []).join(', '))}</td>
            </tr>
          `).join('')}
        </tbody>
      </table></div>`;
  } else if (kind === 'symptoms') {
    bodyHtml = `
      <div class="stack">
        ${(data.rows || []).map((r) => `
          <div class="card card-muted learn-card-flush">
            <strong>"${esc(r.phrase)}"</strong>
            <div class="row learn-gap-md learn-mt-xs learn-wrap">
              ${r.targets.map((t) => `<a class="learn-link" href="#" data-learn-target="${esc(t.id)}">${esc(t.id)} · ${esc(t.title)}</a>`).join('')}
            </div>
          </div>
        `).join('')}
      </div>`;
  } else if (kind === 'stuck') {
    bodyHtml = `<div class="card learn-section-body">${data.html}</div>`;
  } else if (kind === 'cf-tags' || kind === 'cses' || kind === 'acl') {
    bodyHtml = `
      <div class="grid grid-2">
        ${(data.groups || []).map((g) => `
          <div class="card card-muted learn-card-flush">
            <h3 class="learn-group-title">${esc(g.name)}</h3>
            <div class="row learn-gap-md learn-wrap">
              ${g.targets.map((t) => `<a class="learn-link small" href="#" data-learn-target="${esc(t.id)}">${esc(t.id)} · ${esc(t.title)}</a>`).join('')}
            </div>
          </div>
        `).join('')}
      </div>`;
  } else if (kind === 'checklist') {
    bodyHtml = `
      <div class="row learn-gap-sm learn-mb-md learn-wrap">
        ${[0,1,2,3,4,5,6,7,8].map((lv) => `<button type="button" class="btn btn-sm ${lv === data.level ? 'btn-accent' : ''}" data-open-index="checklist" data-level="${lv}">L${lv}</button>`).join('')}
      </div>
      <div class="card">
        <p class="small muted learn-mt-0">Self-reported readiness checklist for Level L${data.level}. Ticks are saved to your account and never count as mastery evidence.</p>
        ${(data.items || []).length === 0
          ? '<p class="small muted">No checklist entries compiled for this level yet.</p>'
          : `<div class="stack">${data.items.map((it) => `
              <label class="row-between learn-checklist-row">
                <span class="row learn-gap-md">
                  <input type="checkbox" class="learn-checkbox" data-chk-target="${esc(it.targetId)}" ${it.ticked ? 'checked' : ''}>
                  <span>${esc(it.text)}</span>
                </span>
                <a class="learn-link small" href="#" data-learn-target="${esc(it.targetId)}">${esc(it.targetId)}</a>
              </label>
            `).join('')}</div>`}
      </div>`;
  }

  root.innerHTML = `
    ${renderReturnBarHtml(state, esc)}
    <div class="page-header learn-header">
      <div class="eyebrow"><button type="button" class="btn btn-sm learn-back-btn" id="btn-idx-back">← Learn</button> INDEX</div>
      <h1>${esc(data.title)}</h1>
    </div>
    ${bodyHtml}
  `;

  bindReturnBar(root, ctx);
  root.querySelector('#btn-idx-back').onclick = () => navigate('learn');
  root.querySelectorAll('[data-chk-target]').forEach((cb) => {
    cb.onchange = async () => {
      await api('/api/learn/state/checklist', {
        method: 'POST',
        body: JSON.stringify({ level: data.level, targetId: cb.dataset.chkTarget, ticked: cb.checked })
      });
    };
  });
  bindLearnLinks(root, ctx);
}

// ==================== 4. REFERENCE SHELVES & CARDS (renderLearnShelf) ====================

export async function renderLearnShelf(root, shelfId, cardId, ctx) {
  cleanupLearnView();
  const { api, esc, state, navigate } = ctx;
  const { shelf } = await api(`/api/learn/shelves/${encodeURIComponent(shelfId)}`);
  const targetCardId = cardId || shelf.cards[0]?.id || null;
  const cardData = targetCardId ? await api(`/api/learn/cards/${encodeURIComponent(targetCardId)}`) : null;

  root.innerHTML = `
    ${renderReturnBarHtml(state, esc)}
    <div class="page-header learn-header">
      <div class="eyebrow"><button type="button" class="btn btn-sm learn-back-btn" id="btn-shelf-back">← Learn</button> ${esc(shelf.id)}${!shelf.contestPath ? ' · BEYOND CONTESTS' : ''}</div>
      <h1>${esc(shelf.title)}</h1>
    </div>
    <div class="learn-shelf-layout">
      <details class="card learn-card-flush learn-shelf-list" ${matchMedia('(min-width: 961px)').matches ? 'open' : ''}>
        <summary class="eyebrow learn-eyebrow-mb">CARDS (${shelf.cards.length})${cardData ? `<span class="learn-shelf-current">${esc(cardData.card.title)}</span>` : ''}</summary>
        <div class="stack">
          ${shelf.cards.map((c) => `
            <button type="button" class="btn btn-sm learn-list-btn ${c.id === targetCardId ? 'btn-accent' : ''}" data-open-shelf="${esc(shelf.id)}" data-open-card="${esc(c.id)}">
              <span>${esc(c.title)}</span>
              ${c.level !== null ? `<span class="pill">L${c.level}</span>` : ''}
            </button>
          `).join('')}
        </div>
      </details>
      <div class="card learn-card-flush">
        ${cardData ? `
          <div class="row-between learn-card-head">
            <h2 class="learn-panel-title">${esc(cardData.card.title)}</h2>
            ${cardData.card.bookCode ? `<a class="book-link btn btn-sm" href="#" data-book="${esc(cardData.card.bookCode)}" data-page="${esc(cardData.card.pageFrom || 1)}">Open ${esc(cardData.card.bookCode)} p. ${esc(cardData.card.pageFrom || 1)}</a>` : ''}
          </div>
          <div class="learn-section-body">${cardData.card.html}</div>
        ` : '<p class="small muted">Select a card on the left.</p>'}
      </div>
    </div>
  `;

  bindReturnBar(root, ctx);
  root.querySelector('#btn-shelf-back').onclick = () => navigate('learn');
  bindLearnLinks(root, ctx);
}

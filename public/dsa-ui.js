import { mountFigure } from './dsa-figures.js';

/* DSA Map: tiers of topics, and a page per topic with a primer and a ladder of problems. */

const ICONS = {
  hash: 'M5 9h14M5 15h14M10 4 8 20M16 4l-2 16',
  stack: 'm12 3 9 4.5-9 4.5-9-4.5zM3 12l9 4.5 9-4.5M3 16.5 12 21l9-4.5',
  pointer: 'M3 12h7M7 8l4 4-4 4M21 12h-7M17 8l-4 4 4 4',
  window: 'M3 6h18v12H3zM9 6v12M15 6v12',
  search: 'M10.5 4a6.5 6.5 0 1 0 0 13 6.5 6.5 0 0 0 0-13M15.5 15.5 21 21',
  list: 'M4 19V15M9 19v-7M14 19V9M19 19V5M3 21h18',
  math: 'M18 5H6l6 7-6 7h12',
  interval: 'M3 8v8M12 8v8M3 12h9M15 5v6M21 5v6M15 8h6',
  greedy: 'M13 2 4 14h7l-1 8 9-12h-7z',
  tree: 'M12 4v5M12 9 6 15M12 9l6 6M12 4h.01M6 18h.01M18 18h.01',
  layers: 'M12 4h.01M7 11h10M4 18h16M12 4v7',
  graph: 'M6 6h.01M18 6h.01M6 18h.01M18 18h.01M6 6h12v12H6zM6 6l12 12',
  grid: 'M4 4h7v7H4zM13 4h7v7h-7zM4 13h7v7H4zM13 13h7v7h-7z',
  heap: 'M12 3 8.5 9h7zM6 13l-3.5 6h7zM18 13l-3.5 6h7z',
  backtrack: 'M9 5 4 10l5 5M4 10h10a6 6 0 0 1 0 12h-3',
  segment: 'M3 16l4-5 4 3 4-9 6 8M3 21h18',
  bits: 'M5 5h4v6H5zM17 5v6M7 14v6M15 14h4v6h-4z',
  flow: 'M4 6h6v4H4zM14 14h6v4h-6zM7 10v6h7M12 14l2 2-2 2',
  trie: 'M12 3v4M12 7l-6 5M12 7l6 5M6 12v4M18 12l-3 5M18 12l3 5',
  dp: 'M4 4v16h16M8 16v-4M12 16V8M16 16v-6',
  mono: 'M4 6h16M4 11h12M4 16h8M4 21h4',
  knapsack: 'M6 9a6 6 0 0 1 12 0v11H6zM9 5V3h6v2M9 14h6v6H9z',
  automaton: 'M7 12a3 3 0 1 0-6 0 3 3 0 0 0 6 0M23 12a3 3 0 1 0-6 0 3 3 0 0 0 6 0M7 10c3-4 7-4 10 0M17 14c-3 4-7 4-10 0',
  gridpath: 'M4 4h16v16H4zM4 9h5v5h6v6',
  sequences: 'M4 7h16M4 17h16M7 7v10M12 7l5 10',
  ascent: 'M3 18l5-5 4 3 8-10M15 6h5v5',
  treedp: 'M10 3h4v4h-4zM3 16h4v4H3zM17 16h4v4h-4zM12 7v4M5 16v-5h14v5',
  union: 'M9 7H7a5 5 0 0 0 0 10h2M15 7h2a5 5 0 0 1 0 10h-2M8 12h8',
  bipartite: 'M6 5h.01M6 12h.01M6 19h.01M18 8h.01M18 16h.01M6 5l12 3M6 12l12-4M6 12l12 4M6 19l12-3',
  sweep: 'M12 3v18M4 7h12M9 12h11M3 17h11',
  compass: 'M12 3a9 9 0 1 0 0 18 9 9 0 0 0 0-18M15.5 8.5l-2 5-5 2 2-5z',
  'binary-trie': 'M12 3v5M12 8l-6 5M12 8l6 5M4.5 17h3v4h-3zM18 17v4',
  brackets: 'M8 4H5v16h3M16 4h3v16h-3M10 12h4',
  mask: 'M3 9h4v6H3zM10 9h4v6h-4zM17 9h4v6h-4zM5 12h.01M19 12h.01',
  digits: 'M5 7l3-2v14M14 5h3a2 2 0 0 1 2 2v10a2 2 0 0 1-2 2h-1a2 2 0 0 1-2-2V7z',
  segtree: 'M3 4h18v4H3zM3 11h8v4H3zM13 11h8v4h-8zM3 18h3v3H3zM8 18h3v3H8zM13 18h3v3h-3zM18 18h3v3h-3z',
  pattern: 'M4 6h16M8 12h8M8 18h8M8 12v6M16 12v6'
};
const icon = (name) => `<svg class="dsa-icon" viewBox="0 0 24 24" aria-hidden="true"><path d="${ICONS[name] || ICONS.graph}"/></svg>`;
const NUMERAL = ['', 'I', 'II', 'III', 'IV'];
const LEVELS = { bronze: 'Bronze', silver: 'Silver', gold: 'Gold', platinum: 'Platinum' };
const level = (name, n) => `<span class="pill dsa-level" data-level="${name}">${LEVELS[name]}${n ? ` ×${n}` : ''}</span>`;
const count = (n, word) => `${n} ${word}${n === 1 ? '' : 's'}`;

async function openProblem(ctx, how, body, from) {
  try {
    const { problemId } = await ctx.api(`/api/learn/dsa/${how}`, { method: 'POST', body: JSON.stringify(body) });
    ctx.navigate('practice', { problemId, dsaFrom: from });
  } catch (err) { ctx.toast(err.message, 'warn'); }
}

/** One trunk through the tier nodes, and a branch into every row of topics. Drawn from the layout, so it follows any window width. */
export function growBranches(tree) {
  const svg = tree.querySelector('.dsa-branches');
  const middle = (el) => el.offsetTop + el.offsetHeight / 2;
  let trunkX = 0;
  const draw = () => {
    if (!tree.isConnected) return;
    const nodes = [...tree.querySelectorAll('.dsa-node')];
    trunkX = nodes[0].offsetLeft + nodes[0].offsetWidth / 2;
    let branches = '';
    let buds = '';
    let end = 0;
    tree.querySelectorAll('.learn-grid').forEach((grid) => {
      let row = null;
      for (const card of grid.children) {
        const y = middle(card);
        const x = card.offsetLeft;
        if (card.offsetTop !== row?.offsetTop) {
          end = y;
          branches += `M${trunkX} ${y - 34}Q${trunkX} ${y} ${Math.min(trunkX + 34, x)} ${y}H${x}`;
        } else branches += `M${row.offsetLeft + row.offsetWidth} ${y}H${x}`;
        buds += `<circle cx="${x}" cy="${y}" r="4.5"/>`;
        row = card;
      }
    });
    const trunk = `M${trunkX} ${middle(nodes[0])}V${end - 34}`;
    const [w, h] = [tree.offsetWidth, tree.offsetHeight];
    svg.setAttribute('viewBox', `0 0 ${w} ${h}`);
    svg.innerHTML = `
      <defs><linearGradient id="dsa-sap" gradientUnits="userSpaceOnUse" x1="0" y1="0" x2="0" y2="${h}"><stop offset="0" stop-color="var(--amber-bright)"/><stop offset="0.45" stop-color="var(--amber)"/><stop offset="1" stop-color="var(--cerulean)"/></linearGradient></defs>
      <path class="dsa-glow" d="${trunk}"/><path class="dsa-branch" d="${branches}"/><path class="dsa-trunk" d="${trunk}"/>
      <path class="dsa-flow" pathLength="100" d="${trunk}"/><path class="dsa-lit"/><g class="dsa-buds">${buds}</g>`;
  };
  // The way from the tier node to a topic lights up.
  const light = (e) => {
    const card = e.target.closest?.('.dsa-card');
    const lit = svg.querySelector('.dsa-lit');
    if (!lit) return;
    lit.classList.toggle('on', Boolean(card));
    if (!card) return;
    const y = middle(card);
    const row = [...card.parentElement.children].filter((c) => c.offsetTop === card.offsetTop && c.offsetLeft <= card.offsetLeft);
    const steps = row.slice(1).map((c, i) => `M${row[i].offsetLeft + row[i].offsetWidth} ${y}H${c.offsetLeft}`).join('');
    const node = card.closest('.dsa-tier').querySelector('.dsa-node');
    lit.setAttribute('d', `M${trunkX} ${middle(node)}V${y - 34}Q${trunkX} ${y} ${Math.min(trunkX + 34, row[0].offsetLeft)} ${y}H${row[0].offsetLeft}${steps}`);
  };
  tree.addEventListener('pointerover', light);
  tree.addEventListener('pointerleave', light);
  tree.addEventListener('focusin', light);
  new ResizeObserver(draw).observe(tree);
}

export async function renderDsaMap(root, ctx) {
  const { api, esc, navigate } = ctx;
  const { tiers } = await api('/api/learn/dsa');
  root.innerHTML = `
    <div class="page-header learn-header browse">
      <div class="row-between">
        <div>
          <div class="eyebrow"><button type="button" class="btn btn-sm learn-back-btn" data-dsa-home>← Learn</button></div>
          <h1>Data Structures and Algorithms Map</h1>
        </div>
        <button type="button" class="btn" id="btn-dsa-all">All problems</button>
      </div>
    </div>
    <div class="card dsa-guide">
      <p>Stay with one topic until it feels familiar, and solve at least half of it before you go on.</p>
      <details>
      <summary>How to use the map</summary>
      <ol class="dsa-how">
        <li>While you are new, stay with one topic until it feels familiar. Jumping around makes every topic feel hard.</li>
        <li>Leave the <strong>Random</strong> buttons alone until Tier I · Fundamentals gives you no trouble. A random problem hides its topic, and that only helps once you know the topics.</li>
        <li>You need not solve everything before you go on, but solve at least <strong>half</strong> of each topic.</li>
        <li>After you solve a problem, open its <strong>lesson</strong> and compare. Often there is a shorter way or a trap you missed.</li>
        <li>This takes months, for some people years. Choose hours you can keep up: <strong>10 to 15 a week</strong> next to a job or school, <strong>30 to 40</strong> if you have an interview soon.</li>
        <li>An interview also tests how you explain things. Practice it: solve a problem while saying every thought out loud, to a friend or to a recording.</li>
        <li>Stuck on a word or an idea? Search for it in <button type="button" class="learn-link dsa-inline" data-dsa-home>Learn</button>, where every topic has a long article.</li>
      </ol>
      </details>
    </div>
    <div class="dsa-tree">
    <svg class="dsa-branches" aria-hidden="true"></svg>
    ${tiers.map((t) => {
      const total = t.topics.reduce((n, x) => n + x.total, 0);
      const solved = t.topics.reduce((n, x) => n + x.solved, 0);
      return `
      <section class="dsa-tier" aria-labelledby="dsa-tier-${t.tier}">
        <div class="dsa-tier-head">
          <span class="dsa-node" style="--done:${(solved / total) * 100}%" aria-hidden="true"><b>${NUMERAL[t.tier]}</b></span>
          <div class="dsa-tier-name"><h2 id="dsa-tier-${t.tier}">Tier ${NUMERAL[t.tier]} · ${esc(t.name)}</h2><span class="small muted">${count(t.topics.length, 'topic')} · ${solved} of ${total} problems solved</span></div>
          <button type="button" class="btn btn-sm" data-dsa-random="${t.tier}">Random problem</button>
        </div>
        <div class="learn-grid">
          ${t.topics.map((x) => `
            <button type="button" class="learn-card dsa-card" data-dsa-topic="${esc(x.slug)}">
              <div class="row-between"><span class="dsa-card-icon">${icon(x.icon)}</span><span class="pill">${count(x.total, 'problem')}</span></div>
              <strong class="learn-card-title">${esc(x.title)}</strong>
              <span class="small muted">${esc(x.line)}</span>
              <span class="small muted dsa-card-solved">${x.solved} of ${x.total} solved</span>
              <progress class="learn-card-progress" value="${x.solved}" max="${x.total}" aria-hidden="true"></progress>
            </button>`).join('')}
        </div>
      </section>`;
    }).join('')}
    </div>`;
  growBranches(root.querySelector('.dsa-tree'));
  root.querySelectorAll('[data-dsa-home]').forEach((b) => { b.onclick = () => navigate('learn'); });
  root.querySelector('#btn-dsa-all').onclick = () => ctx.openProblemSet();
  root.querySelectorAll('[data-dsa-topic]').forEach((b) => { b.onclick = () => navigate('dsa-topic', { dsaTopic: b.dataset.dsaTopic }); });
  root.querySelectorAll('[data-dsa-random]').forEach((b) => { b.onclick = () => openProblem(ctx, 'random', { tier: Number(b.dataset.dsaRandom) }, { title: 'Map' }); });
}

export async function renderDsaTopic(root, slug, ctx) {
  const { api, esc, navigate } = ctx;
  const { topic: t, tiers } = await api(`/api/learn/dsa/${encodeURIComponent(slug)}`);
  const levels = Object.keys(LEVELS).map((l) => [l, t.problems.filter((p) => p.level === l).length]).filter(([, n]) => n);
  const core = t.problems.filter((p) => p.core).length;
  const open = t.needs.filter((n) => n.solved < n.total);
  const needSolved = t.needs.reduce((n, x) => n + x.solved, 0);
  const needTotal = t.needs.reduce((n, x) => n + x.total, 0);
  let section = '';
  root.innerHTML = `
    <div class="page-header learn-header">
      <div class="eyebrow"><button type="button" class="btn btn-sm learn-back-btn" data-dsa-map>← Map</button> Tier ${NUMERAL[t.tier]} · ${esc(t.tierName)} · ${t.solved} of ${t.total} solved</div>
      <h1 class="learn-article-title">${esc(t.title)}</h1>
      <p class="learn-article-summary">${esc(t.line)}</p>
      <div class="row learn-prereq-row">${levels.map(([l, n]) => level(l, n)).join('')}${core ? `<span class="pill pill-info">Core ×${core}</span>` : ''}</div>
      ${open.length ? `<div class="row learn-prereq-row"><span class="small muted">Better after</span>${t.needs.map((n) => `<button type="button" class="learn-link small dsa-inline" data-dsa-topic="${esc(n.slug)}">${esc(n.title)}</button>`).join('')}<span class="small muted">(${needSolved} of ${needTotal} problems solved there)</span></div>` : ''}
    </div>
    <div class="learn-reader-layout dsa-topic">
      <details class="learn-toc-toggle" ${matchMedia('(max-width: 1180px)').matches ? '' : 'open'}>
        <summary class="learn-toc-summary">Topics</summary>
        <nav class="learn-toc" aria-label="Topics">
          ${tiers.map((tier) => `
            <div class="eyebrow dsa-side-tier">Tier ${NUMERAL[tier.tier]} · ${esc(tier.name)}</div>
            ${tier.topics.map((x) => `<button type="button" class="learn-toc-item dsa-side-link ${x.slug === t.slug ? 'is-current' : ''}" data-dsa-topic="${esc(x.slug)}" ${x.slug === t.slug ? 'aria-current="page"' : ''}>${icon(x.icon)}<span class="learn-toc-label">${esc(x.title)}</span><span class="pill learn-toc-level">${x.solved}/${x.total}</span></button>`).join('')}`).join('')}
        </nav>
      </details>
      <article class="learn-article dsa-main">
        <section class="learn-section">
          <h2 class="learn-section-title">Primer</h2>
          <div class="dsa-primer learn-section-body">${t.primer}</div>
        </section>
        <section class="learn-section">
          <h2 class="learn-section-title">Problems (${t.total})</h2>
          <ol class="dsa-problems">
            ${t.problems.map((p, i) => {
              const head = p.section && p.section !== section ? `<li class="eyebrow">${esc(p.section)}</li>` : '';
              section = p.section;
              return `${head}<li><button type="button" class="learn-result-item dsa-problem" data-dsa-problem="${esc(p.slug)}">
                <strong>${i + 1}. ${esc(p.title)}</strong><span class="row learn-gap-sm">${p.solved ? '<span class="pill pill-ok">✓ Solved</span>' : ''}${p.core ? '<span class="pill pill-info">Core</span>' : ''}${level(p.level)}</span></button></li>`;
            }).join('')}
          </ol>
        </section>
        <nav class="row-between" aria-label="Previous and next topic">
          ${t.previous ? `<button type="button" class="btn" data-dsa-topic="${esc(t.previous.slug)}">← ${esc(t.previous.title)}</button>` : '<span></span>'}
          ${t.next ? `<button type="button" class="btn" data-dsa-topic="${esc(t.next.slug)}">${esc(t.next.title)} →</button>` : ''}
        </nav>
      </article>
    </div>`;
  const from = { slug: t.slug, title: t.title };
  root.querySelector('[data-dsa-map]').onclick = () => navigate('dsa');
  root.querySelectorAll('[data-dsa-topic]').forEach((b) => { b.onclick = () => navigate('dsa-topic', { dsaTopic: b.dataset.dsaTopic }); });
  bindDsaProblems(root, ctx, from);
  root.querySelector('.learn-toc [aria-current]')?.scrollIntoView({ block: 'nearest' });
  const box = root.querySelector('.dsa-figure');
  if (box) mountFigure(box, t.slug);
}

export function bindDsaProblems(box, ctx, from) {
  box.querySelectorAll('[data-dsa-problem]').forEach((el) => {
    el.onclick = (e) => { e.preventDefault(); openProblem(ctx, 'open', { slug: el.dataset.dsaProblem }, from); };
  });
}

/** Lesson of one problem, on the practice page. */
export async function showDsaLesson(slot, slug, ctx, from) {
  const { html, topicTitle } = await ctx.api('/api/learn/dsa/lesson', { method: 'POST', body: JSON.stringify({ slug }) });
  slot.innerHTML = `<div class="card dsa-lesson"><div class="row-between"><div class="eyebrow">LESSON · ${ctx.esc(topicTitle)}</div><button type="button" class="btn btn-sm" data-close-lesson>Close</button></div><div class="learn-section-body">${html}</div></div>`;
  slot.querySelector('[data-close-lesson]').onclick = () => { slot.innerHTML = ''; };
  bindDsaProblems(slot, ctx, from);
  slot.parentElement.scrollTop = 0;
}

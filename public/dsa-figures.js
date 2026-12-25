/* Step figures for the DSA Map. Steps come from running the algorithm, not from typed-in states.
   A figure draws in CSS pixels at the width it has, and draws again when that width changes. */

const CELL = 62;
const GAP = 9;
const WIDEST = 720;
const WORDS = ['no', 'one', 'two', 'three', 'four', 'five', 'six', 'seven', 'eight', 'nine'];
const word = (n) => WORDS[n] || String(n);
const capital = (s) => s.replace(/^./, (c) => c.toUpperCase());
const reduced = () => document.documentElement.classList.contains('reduced-motion') || matchMedia('(prefers-reduced-motion: reduce)').matches;
const clamp = (v, lo, hi) => Math.min(hi, Math.max(lo, v));
const drawBox = (x, y, w, h) => `<rect x="${x}" y="${y}" width="${w}" height="${h}" rx="7"/>`;
const setPath = (el, d) => { el.setAttribute('d', d); el.style.d = `path("${d}")`; };
const move = (el, x, y) => { el.style.transform = `translate(${x}px, ${y}px)`; };
const reveal = (el, on) => el.classList.toggle('shown', Boolean(on));

/** Text follows the Settings text size, but never outgrows a narrow figure. */
function fonts(W) {
  const scale = parseFloat(getComputedStyle(document.documentElement).fontSize) / 15 || 1;
  const px = (base) => Math.round(Math.max(13, Math.min(base * scale, W / 16)));
  return { value: px(18), label: px(14) };
}

const svgOpen = (W, H, font, label) => `<svg viewBox="0 0 ${W} ${H}" style="max-width:${W}px;--fig-value:${font.value}px;--fig-label:${font.label}px" role="img" aria-label="${label}">`;

/** Cells that fit a width: their size and the step from one cell to the next. */
function cellRow(count, W, margin = 0) {
  const gap = W < 460 ? 4 : GAP;
  const size = Math.min(CELL, Math.floor((W - margin - 4 - (count - 1) * gap) / count));
  return { gap, size, unit: size + gap };
}

function twoPointers() {
  const a = [2, 3, 6, 9, 14, 17];
  const target = 15;
  const steps = [{ on: {}, ptr: { L: 0, R: a.length - 1 }, say: `The list is sorted and we want ${target}. L starts at the smallest value, R at the largest.` }];
  const gone = {};
  for (let l = 0, r = a.length - 1; l < r;) {
    const sum = a[l] + a[r];
    const at = { on: { ...gone, [l]: 'look', [r]: 'look' }, ptr: { L: l, R: r }, brace: [l, r], sum: `${a[l]} + ${a[r]} = ${sum}` };
    if (sum === target) {
      steps.push({ ...at, on: { ...gone, [l]: 'hit', [r]: 'hit' }, tone: 'good', side: 'found', say: `${a[l]} and ${a[r]} make ${target}. Done, without trying every pair.` });
      break;
    }
    const small = sum < target;
    steps.push({ ...at, tone: 'bad', side: small ? 'too small' : 'too big', say: small ? `Too small. ${a[l]} already has its largest partner, so ${a[l]} can never work.` : `Too big. ${a[r]} already has its smallest partner, so ${a[r]} can never work.` });
    gone[small ? l : r] = 'gone';
    if (small) l++; else r--;
    steps.push({ on: { ...gone }, ptr: { L: l, R: r }, say: small ? 'Move L one step to the right.' : 'Move R one step to the left.' });
  }
  return { title: `Which two numbers make ${target}?`, rows: [{ values: a }], steps, draw: cellsDraw };
}

function slidingWindow() {
  const a = [3, 1, 2, 4, 1, 1, 2, 5];
  const limit = 8;
  const steps = [{ on: {}, ptr: {}, best: 0, say: `Find the longest group of neighbours with a sum of at most ${limit}. The window is still empty.` }];
  let sum = 0;
  let best = 0;
  let l = 0;
  const inside = (r, state = 'look') => Object.fromEntries(Array.from({ length: r - l + 1 }, (_, i) => [l + i, state]));
  a.forEach((x, r) => {
    sum += x;
    const over = sum > limit;
    if (!over) best = Math.max(best, r - l + 1);
    steps.push({ on: inside(r), box: [l, r], ptr: { L: l, R: r }, best, sum: `sum = ${sum}`, side: over ? 'too much' : '', tone: over ? 'bad' : 'good', say: over ? `Take in ${x}. Now the sum is above ${limit}.` : `Take in ${x}. The sum is still fine.` });
    while (sum > limit) {
      const out = a[l];
      sum -= out;
      l++;
      steps.push({ on: inside(r), box: [l, r], ptr: { L: l, R: r }, best, sum: `sum = ${sum}`, side: sum > limit ? 'too much' : '', tone: sum > limit ? 'bad' : 'good', say: `Drop ${out} on the left.` });
    }
  });
  steps.push({ on: {}, ptr: {}, best, sum: `best = ${best}`, tone: 'good', say: `The longest window has ${best} numbers. Each number came in once and left at most once.` });
  return { title: `Longest window with a sum of at most ${limit}`, rows: [{ values: a }], steps, draw: cellsDraw, status: (s) => `best ${s.best}` };
}

function prefixSums() {
  const a = [4, 2, 7, 1, 3, 5];
  const p = [0];
  for (const x of a) p.push(p.at(-1) + x);
  const blank = (from) => Object.fromEntries(p.map((_, i) => [i, 'blank']).slice(from));
  const steps = [{ on: {}, on2: blank(0), say: 'Six numbers. We want the sum of any slice with one subtraction.' }, { on: {}, on2: { ...blank(1), 0: 'look' }, say: 'P starts with 0: the sum of no numbers at all.' }];
  a.forEach((x, i) => steps.push({ on: { [i]: 'look' }, on2: { ...blank(i + 2), [i]: 'look', [i + 1]: 'hit' }, link: [i, i + 1], sum: `${p[i]} + ${x} = ${p[i + 1]}`, say: `Add ${x} to the last total.` }));
  for (const [l, r] of [[1, 3], [2, 5]]) {
    const on = {};
    for (let i = l; i <= r; i++) on[i] = 'look';
    steps.push({ on, on2: { [l]: 'look', [r + 1]: 'hit' }, brace: [l, r], sum: `${p[r + 1]} − ${p[l]} = ${p[r + 1] - p[l]}`, tone: 'good', side: `positions ${l} to ${r}`, say: `P[${r + 1}] holds everything up to the slice's end, P[${l}] everything before it. The rest is the slice.` });
  }
  return { title: 'Any slice with one subtraction', rows: [{ values: a, label: 'nums' }, { values: p, label: 'P' }], steps, draw: cellsDraw };
}

function binarySearch() {
  const a = [4, 9, 15, 23, 31, 42, 58, 67, 80];
  const want = 67;
  const steps = [{ kind: 'start', on: {}, lo: 0, hi: a.length - 1, say: `All ${word(a.length)} positions are possible.` }];
  const gone = {};
  let looks = 0;
  for (let lo = 0, hi = a.length - 1; lo <= hi;) {
    const mid = (lo + hi) >> 1;
    looks++;
    const at = { on: { ...gone, [mid]: 'look' }, lo, mid, hi };
    if (a[mid] === want) {
      steps.push({ ...at, kind: 'found', on: { ...gone, [mid]: 'hit' }, cmp: `${a[mid]} = ${want}`, tone: 'good', say: `Found at index ${mid} after ${word(looks)} comparisons.` });
      break;
    }
    const small = a[mid] < want;
    const cmp = `${a[mid]} ${small ? '<' : '>'} ${want}`;
    const ask = `${cmp}. Which side could still contain ${want}?`;
    steps.push({ ...at, kind: 'look', cmp, small, tone: 'bad', ask, say: looks === 1 ? ask : `${cmp}. Only positions to the ${small ? 'right' : 'left'} of ${a[mid]} could work.` });
    const out = small ? a.slice(lo, mid + 1) : a.slice(mid, hi + 1);
    for (let i = small ? lo : mid; i <= (small ? mid : hi); i++) gone[i] = 'gone';
    const cut = small ? mid + 1 : mid;
    if (small) lo = mid + 1; else hi = mid - 1;
    const left = hi - lo + 1;
    const size = small ? 'small' : 'big';
    const say = out.length > 2
      ? `The ${word(out.length)} values ${small ? 'through' : 'from'} ${a[mid]} are too ${size}. ${capital(word(left))} remain.`
      : `${out.join(' and ')} ${out.length > 1 ? 'are' : 'is'} too ${size}. ${capital(word(left))} ${left === 1 ? 'candidate remains' : 'candidates remain'}.`;
    steps.push({ kind: 'drop', on: { ...gone }, lo, hi, cut, say });
  }
  return {
    title: `Find ${want} in a sorted list`,
    values: a,
    steps,
    draw: binaryDraw,
    status: (s) => (s.kind === 'found' ? 'found' : `${s.hi - s.lo + 1} left`),
    // "Try a step": choose the side to keep before the figure shows it.
    question: (s) => (s.kind !== 'look' ? null : {
      choices: [['left', s.lo, s.mid - 1], ['right', s.mid + 1, s.hi]]
        .filter(([, i, j]) => j >= i)
        .map(([side, i, j]) => ({ side, range: [i, j], label: i === j ? `Keep ${a[i]}` : `Keep ${a[i]}–${a[j]}` })),
      right: s.small ? 'right' : 'left',
      wrong: s.small ? `Even ${a[s.mid - 1]} is below ${want}.` : `Even ${a[s.mid + 1]} is above ${want}.`,
      boundary: s.small ? s.mid + 1 : s.mid
    })
  };
}

function binaryDraw({ title, values: a }, W) {
  const font = fonts(W);
  const n = a.length;
  const { gap, size, unit } = cellRow(n, W);
  const left = (W - n * unit + gap) / 2;
  const h = clamp(size, 34, 54);
  const top = font.label + 20;
  const br = top + h + 8;
  const labelY = br + 12 + font.label;
  const cmpY = labelY + font.value + 10;
  const x = (i) => left + i * unit;
  const mid = (i) => x(i) + size / 2;
  const bracket = (i, j) => `M${x(i)} ${br}V${br + 9}H${x(j) + size}V${br}`;
  const cutAt = (i) => `M${x(i) - gap / 2} ${top - 6}V${br + 9}`;
  const svg = `${svgOpen(W, cmpY + 8, font, title)}
    ${a.map((v, i) => `<g class="dsa-cell" data-cell="0-${i}">${drawBox(x(i), top, size, h)}<text x="${mid(i)}" y="${top + h / 2 + font.value * 0.36}">${v}</text></g>`).join('')}
    <rect class="dsa-ring" width="${size + 8}" height="${h + 8}" y="${top - 4}" rx="10"/>
    <path class="dsa-outside" data-side="left"/><path class="dsa-outside" data-side="right"/>
    <path class="dsa-range"/>
    <path class="dsa-preview"/>
    <path class="dsa-cut"/>
    <g class="dsa-check"><circle r="9"/><path d="M-4 0l3 3 5-6"/></g>
    <g class="dsa-ptr" data-ptr="lo"><text>lo</text></g>
    <g class="dsa-ptr" data-ptr="hi"><text>hi</text></g>
    <text class="dsa-mark dsa-inside" y="${labelY}">possible</text>
    <text class="dsa-mark dsa-out" y="${labelY}">outside</text>
    <g class="dsa-ptr" data-ptr="mid"><text y="${font.label}">mid</text><path d="M0 ${font.label + 5}V${top - 4}M-5 ${top - 9} 0 ${top - 4} 5 ${top - 9}"/></g>
    <text class="dsa-sum dsa-cmp" y="${cmpY}"></text>
  </svg>`;

  const paint = (box, s) => {
    const q = (sel) => box.querySelector(sel);
    a.forEach((_, i) => { q(`[data-cell="0-${i}"]`).dataset.state = s.on[i] || ''; });
    const probe = q('[data-ptr="mid"]');
    reveal(probe, s.mid !== undefined);
    if (s.mid !== undefined) move(probe, mid(s.mid), 0);
    const spread = s.lo === s.hi ? font.label : 0;
    for (const [name, i, dx] of [['lo', s.lo, -spread], ['hi', s.hi, spread]]) {
      const el = q(`[data-ptr="${name}"]`);
      reveal(el, true);
      move(el, mid(i) + dx, labelY);
    }
    setPath(q('.dsa-range'), bracket(s.lo, s.hi));
    reveal(q('.dsa-range'), true);
    let widest = null;
    for (const [side, i, j] of [['left', 0, s.lo - 1], ['right', s.hi + 1, n - 1]]) {
      const el = q(`.dsa-outside[data-side="${side}"]`);
      reveal(el, j >= i);
      if (j < i) continue;
      setPath(el, bracket(i, j));
      if (!widest || j - i > widest[1] - widest[0]) widest = [i, j];
    }
    const inside = q('.dsa-inside');
    reveal(inside, mid(s.hi) - mid(s.lo) > font.label * 9);
    inside.setAttribute('x', (mid(s.lo) + mid(s.hi)) / 2);
    const out = q('.dsa-out');
    const center = widest ? (x(widest[0]) + x(widest[1]) + size) / 2 : 0;
    reveal(out, widest && x(widest[1]) + size - x(widest[0]) > font.label * 6 && Math.min(Math.abs(center - mid(s.lo)), Math.abs(center - mid(s.hi))) > font.label * 3);
    out.setAttribute('x', center);
    const cut = q('.dsa-cut');
    reveal(cut, s.cut !== undefined);
    if (s.cut !== undefined) cut.setAttribute('d', cutAt(s.cut));
    const found = s.kind === 'found';
    reveal(q('.dsa-ring'), found);
    reveal(q('.dsa-check'), found);
    if (found) {
      q('.dsa-ring').setAttribute('x', x(s.mid) - 4);
      q('.dsa-check').setAttribute('transform', `translate(${x(s.mid) + size} ${top})`);
    }
    const sum = q('.dsa-sum');
    reveal(sum, s.cmp);
    if (s.cmp) {
      sum.textContent = s.cmp;
      sum.dataset.tone = s.tone || '';
      sum.setAttribute('x', clamp(mid(s.mid), 46, W - 46));
    }
    q('svg').setAttribute('aria-label', `${title}. Still possible: index ${s.lo} to ${s.hi}.${s.mid === undefined ? '' : ` Looking at index ${s.mid}, value ${a[s.mid]}.`}`);
    reveal(q('.dsa-preview'), false);
  };
  /** Outline the side a choice would keep. */
  const preview = (box, range) => {
    const el = box.querySelector('.dsa-preview');
    reveal(el, range);
    if (range) el.setAttribute('d', `M${x(range[0]) - 3} ${top - 3}H${x(range[1]) + size + 3}V${top + h + 3}H${x(range[0]) - 3}Z`);
  };
  const point = (box, boundary) => {
    const cut = box.querySelector('.dsa-cut');
    cut.setAttribute('d', cutAt(boundary));
    reveal(cut, true);
  };
  return { svg, paint, preview, point };
}

function cellsDraw({ title, rows, steps }, W) {
  const font = fonts(W);
  const pointers = [...new Set(steps.flatMap((s) => Object.keys(s.ptr || {})))];
  const longest = Math.max(...rows.map((r) => r.values.length));
  const margin = rows.length > 1 ? 44 : 0;
  const { gap, size, unit } = cellRow(longest, W, margin);
  const high = clamp(size, 34, 54);
  const left = (k) => (W - margin - rows[k].values.length * unit + gap) / 2 + margin;
  const x = (k, i) => left(k) + i * unit;
  const mid = (k, i) => x(k, i) + size / 2;
  // A pair's sum sits above the pair; a bracket over a slice needs a little room too.
  const pairs = rows.length === 1 && steps.some((s) => s.brace);
  const above = pairs ? font.value + 34 : 18;
  const top = (k) => above + k * (high + 30);
  const sumY = top(rows.length - 1) + high + (pointers.length ? 74 : 40);
  const svg = `${svgOpen(W, sumY + 14, font, title)}
    ${rows.map((row, k) => `${row.label ? `<text class="dsa-row-label" x="${x(k, 0) - 10}" y="${top(k) + high / 2 + font.label * 0.36}">${row.label}</text>` : ''}${row.values.map((v, i) => `
      <g class="dsa-cell" data-cell="${k}-${i}">${drawBox(x(k, i), top(k), size, high)}<text x="${mid(k, i)}" y="${top(k) + high / 2 + font.value * 0.36}">${v}</text></g>`).join('')}`).join('')}
    <rect class="dsa-window" rx="9" y="${top(0) - 8}" height="${high + 16}"/>
    <path class="dsa-brace"/><path class="dsa-link"/>
    ${pointers.map((name) => `<g class="dsa-ptr" data-ptr="${name}"><path d="M0 33V7M-6 14 0 7 6 14"/><text y="50">${name}</text></g>`).join('')}
    <text class="dsa-sum"></text>
  </svg>`;
  const paint = (box, s) => {
    const q = (sel) => box.querySelector(sel);
    rows.forEach((row, k) => row.values.forEach((_, i) => { q(`[data-cell="${k}-${i}"]`).dataset.state = (k ? s.on2 : s.on)?.[i] || ''; }));
    const win = q('.dsa-window');
    reveal(win, s.box);
    if (s.box) { win.style.x = `${x(0, s.box[0]) - 6}px`; win.style.width = `${(s.box[1] - s.box[0] + 1) * unit - gap + 12}px`; }
    for (const name of pointers) {
      const el = q(`[data-ptr="${name}"]`);
      const at = s.ptr?.[name];
      reveal(el, at !== undefined);
      if (at === undefined) continue;
      const here = pointers.filter((p) => s.ptr[p] === at);
      move(el, mid(0, at) + (here.indexOf(name) - (here.length - 1) / 2) * 26, top(0) + high + 4);
    }
    const brace = q('.dsa-brace');
    reveal(brace, s.brace);
    if (s.brace) {
      const [from, to] = pairs ? [mid(0, s.brace[0]), mid(0, s.brace[1])] : [x(0, s.brace[0]), x(0, s.brace[1]) + size];
      const stem = pairs ? `M${(from + to) / 2} ${top(0) - 16}v-6` : '';
      brace.setAttribute('d', `M${from} ${top(0) - 5}V${top(0) - 16 + (pairs ? 0 : 5)}H${to}V${top(0) - 5}${stem}`);
    }
    const link = q('.dsa-link');
    reveal(link, s.link);
    if (s.link) link.setAttribute('d', `M${mid(0, s.link[0])} ${top(0) + high + 3}L${mid(1, s.link[1])} ${top(1) - 3}`);
    const sum = q('.dsa-sum');
    const over = pairs && s.brace;
    sum.setAttribute('x', over ? clamp((mid(0, s.brace[0]) + mid(0, s.brace[1])) / 2, 90, W - 90) : W / 2);
    sum.setAttribute('y', over ? top(0) - 28 : sumY);
    sum.dataset.tone = s.tone || '';
    sum.innerHTML = `${s.sum || ''}${s.side ? `<tspan dx="10" class="dsa-side">${s.side}</tspan>` : ''}`;
  };
  return { svg, paint };
}

function lineSweep() {
  const bars = [[1, 5], [3, 8], [4, 6], [7, 10]];
  const events = bars.flatMap(([s, e], i) => [[s, 1, i], [e, -1, i]]).sort((a, b) => a[0] - b[0] || b[1] - a[1]);
  const steps = [{ at: 0, lit: [], count: 0, max: 0, say: 'Four intervals. Every start is a +1 and every end is a −1. The line will stop only there.' }];
  const lit = new Set();
  let max = 0;
  for (const [t, d, i] of events) {
    if (d > 0) lit.add(i); else lit.delete(i);
    const record = lit.size > max;
    max = Math.max(max, lit.size);
    steps.push({ at: t, lit: [...lit], count: lit.size, max, tone: record ? 'good' : '', say: `At ${t} an interval ${d > 0 ? 'starts: +1' : 'ends: −1'}.${record ? ' That is a new record.' : ''}` });
  }
  steps.push({ at: 11, lit: [], count: 0, max, tone: 'good', say: `Eight stops were enough. At most ${max} intervals overlap.` });
  return { title: 'Sweep a line over the intervals', bars, steps, draw: sweepDraw };
}

function sweepDraw({ bars }, W) {
  const font = fonts(W);
  const x = (t) => 20 + t * (W - 40) / 11;
  const svg = `${svgOpen(W, 236, font, 'A line sweeps over four intervals')}
    ${bars.map(([s, e], i) => `<g class="dsa-bar" data-bar="${i}">${drawBox(x(s), 18 + i * 36, x(e) - x(s), 24)}<text x="${(x(s) + x(e)) / 2}" y="${35 + i * 36}">${s} – ${e}</text></g>`).join('')}
    <path class="dsa-axis" d="M${x(0) - 8} 172H${x(11)}"/>
    ${Array.from({ length: 11 }, (_, t) => `<text class="dsa-tick" x="${x(t)}" y="194">${t}</text>`).join('')}
    <path class="dsa-sweep" d="M0 6V174"/>
    <text class="dsa-sum" x="${W / 2}" y="224"></text>
  </svg>`;
  const paint = (box, s) => {
    bars.forEach((_, i) => { box.querySelector(`[data-bar="${i}"]`).dataset.state = s.lit.includes(i) ? 'look' : ''; });
    box.querySelector('.dsa-sweep').style.transform = `translateX(${x(s.at)}px)`;
    const sum = box.querySelector('.dsa-sum');
    sum.dataset.tone = s.tone || '';
    sum.innerHTML = `open now = ${s.count}<tspan dx="20" class="dsa-side">most so far = ${s.max}</tspan>`;
  };
  return { svg, paint };
}

const INTERVAL_CASES = [['Partly shared', [1, 6], [4, 9]], ['One inside the other', [1, 9], [3, 6]], ['Touching in one point', [1, 5], [5, 9]], ['Apart', [1, 4], [6, 9]]];

function overlapFigure(W) {
  const font = fonts(W);
  const cols = W >= 520 ? 2 : 1;
  const wide = W / cols;
  const panel = ([name, a, b], k) => {
    const ox = (k % cols) * wide + 12;
    const oy = 12 + Math.floor(k / cols) * 122;
    const x = (t) => ox + t * (wide - 30) / 10;
    const start = Math.max(a[0], b[0]);
    const end = Math.min(a[1], b[1]);
    const hit = start <= end;
    const apart = start === end ? 2 : 0;
    return `<g class="dsa-case-panel" tabindex="0" role="img" aria-label="${name}: ${hit ? (start === end ? 'they meet in one point' : `shared from ${start} to ${end}`) : 'nothing shared'}">
      <text class="dsa-case" x="${ox + 4}" y="${oy + 14}">${name}</text>
      ${hit && start < end ? `<rect class="dsa-shared" x="${x(start)}" y="${oy + 24}" width="${x(end) - x(start)}" height="54"/>` : ''}
      ${drawBox(x(a[0]), oy + 28, x(a[1]) - x(a[0]), 18)}${drawBox(x(b[0]), oy + 56, x(b[1]) - x(b[0]), 18)}
      <path class="dsa-late" d="M${x(start) - apart} ${oy + 22}v58"/><path class="dsa-early" d="M${x(end) + apart} ${oy + 22}v58"/>
      ${start === end ? `<circle class="dsa-meet" cx="${x(start)}" cy="${oy + 51}" r="5"/>` : ''}
      <text class="dsa-verdict" data-tone="${hit ? 'good' : 'bad'}" x="${ox + 4}" y="${oy + 100}">${start} ${hit ? '≤' : '>'} ${end}: ${start === end ? 'they meet, if ends count' : hit ? 'they overlap' : 'a gap'}</text></g>`;
  };
  return `${svgOpen(W, Math.ceil(INTERVAL_CASES.length / cols) * 122, font, 'Four ways two intervals can lie')}${INTERVAL_CASES.map(panel).join('')}</svg>`;
}

const FIGURES = { 'two-pointers': twoPointers, 'sliding-window': slidingWindow, 'binary-search': binarySearch, 'prefix-sums': prefixSums, 'line-sweep': lineSweep };

/** Call `draw(width)` now and whenever the stage gets a new width. */
function fitted(stage, draw, done) {
  let width = 0;
  const ro = new ResizeObserver(() => {
    if (!stage.isConnected) { ro.disconnect(); done?.(); return; }
    const W = Math.min(WIDEST, Math.floor(stage.clientWidth));
    if (W > 120 && W !== width) { width = W; draw(W); }
  });
  ro.observe(stage);
  const first = Math.min(WIDEST, Math.floor(stage.clientWidth));
  if (first > 120) { width = first; draw(first); }
  return ro;
}

export function mountFigure(box, topic) {
  box.classList.add('learn-frames');
  if (topic === 'intervals') {
    box.innerHTML = `<div class="dsa-fig-title">Do two intervals overlap?</div><div class="dsa-stage"></div>
      <p class="dsa-say">Green line: the later start. Red line: the earlier end. Green first (or both together) means they overlap.</p>`;
    const stage = box.querySelector('.dsa-stage');
    fitted(stage, (W) => { stage.innerHTML = overlapFigure(W); });
    return;
  }
  const fig = FIGURES[topic]();
  const last = fig.steps.length - 1;
  // Every sentence takes its place in the same spot, so the controls never move.
  const sentences = fig.steps.flatMap((s) => [s.say, s.ask, fig.question?.(s)?.wrong]).filter(Boolean);
  box.innerHTML = `
    <div class="dsa-fig-head"><div class="dsa-fig-title">${fig.title}</div><span class="small muted" data-fig-count></span></div>
    <div class="dsa-stage"></div>
    <div class="dsa-say-stack"><p class="dsa-say" data-fig-say></p>${sentences.map((t) => `<p class="dsa-say dsa-say-size" aria-hidden="true">${t}</p>`).join('')}</div>
    ${fig.question ? '<div class="dsa-try"></div>' : ''}
    <div class="learn-frames-controls dsa-controls"><button type="button" class="btn btn-sm" data-fig="back">← Prev</button><button type="button" class="btn btn-sm" data-fig="play"></button><span class="small muted dsa-status"></span><button type="button" class="btn btn-sm" data-fig="next">Next →</button></div>`;
  const stage = box.querySelector('.dsa-stage');
  const say = box.querySelector('[data-fig-say]');
  const tryBox = box.querySelector('.dsa-try');
  let view = null;
  let at = 0;
  let timer = null;
  let inView = false;
  let paused = false;
  let trying = false;
  let wrong = '';
  let tryShown = '';

  const drawTry = () => {
    if (!tryBox) return;
    const q = trying ? fig.question(fig.steps[at]) : null;
    const key = q ? `ask-${at}` : 'idle';
    if (key === tryShown) return;
    const hadFocus = tryBox.contains(document.activeElement);
    tryShown = key;
    tryBox.innerHTML = q
      ? q.choices.map((c) => `<button type="button" class="btn btn-sm dsa-choice" data-keep="${c.side}">${c.label}</button>`).join('')
      : '<button type="button" class="btn btn-sm dsa-try-start" data-fig="try">Try a step</button>';
    if (hadFocus) tryBox.querySelector('button')?.focus({ preventScroll: true });
  };
  const draw = () => {
    const s = fig.steps[at];
    view?.paint(stage, s);
    if (view && wrong) view.point(stage, fig.question(s).boundary);
    say.textContent = wrong || (trying && s.ask) || s.say;
    const count = box.querySelector('[data-fig-count]');
    count.textContent = `${at + 1} / ${fig.steps.length}`;
    count.setAttribute('aria-label', `Frame ${at + 1} of ${fig.steps.length}`);
    box.querySelector('.dsa-status').textContent = fig.status?.(s) || '';
    box.querySelector('[data-fig="play"]').textContent = timer ? 'Pause' : 'Play';
    // Read each step aloud only when the learner moves by hand.
    say.setAttribute('aria-live', timer ? 'off' : 'polite');
    drawTry();
  };
  const stop = () => { clearInterval(timer); timer = null; };
  const covered = () => document.hidden || document.querySelector('.modal-backdrop:not(.hidden), .drawer-backdrop:not(.hidden), dialog[open]');
  const teardown = () => {
    stop();
    seen.disconnect();
    fit.disconnect();
    document.removeEventListener('summit:view', left);
  };
  const left = () => { if (!box.isConnected) teardown(); };
  const play = () => {
    if (at === last) at = 0;
    timer = setInterval(() => {
      if (!box.isConnected) return teardown();
      if (covered()) return undefined;
      if (!reduced()) at++;
      if (at === last || reduced()) stop();
      return draw();
    }, 2600);
  };

  const fit = fitted(stage, (W) => {
    view = fig.draw(fig, W);
    box.classList.add('dsa-still');
    stage.innerHTML = view.svg;
    draw();
    stage.getBoundingClientRect();
    requestAnimationFrame(() => box.classList.remove('dsa-still'));
  }, () => teardown());
  // Play only while the figure is on screen, and never against a learner who paused it.
  const seen = new IntersectionObserver(([entry]) => {
    if (!box.isConnected) return teardown();
    const now = entry.isIntersecting && (entry.intersectionRatio >= 0.5 || entry.intersectionRect.height >= innerHeight / 2);
    if (now === inView) return undefined;
    inView = now;
    if (!inView) stop();
    else if (!paused && !timer && at < last && !reduced()) play();
    return draw();
  }, { threshold: [0, 0.25, 0.5, 0.75, 1] });
  seen.observe(box);
  document.addEventListener('summit:view', left);

  const preview = (e) => {
    const side = e.target.closest?.('[data-keep]')?.dataset.keep;
    if (!view?.preview) return;
    const choice = side && e.type !== 'pointerout' && e.type !== 'focusout' && fig.question(fig.steps[at])?.choices.find((c) => c.side === side);
    view.preview(stage, choice ? choice.range : null);
  };
  for (const type of ['pointerover', 'pointerout', 'focusin', 'focusout']) box.addEventListener(type, preview);

  box.onclick = (e) => {
    const keep = e.target.closest('[data-keep]')?.dataset.keep;
    const what = e.target.closest('[data-fig]')?.dataset.fig;
    if (!keep && !what) return;
    const playing = Boolean(timer);
    stop();
    paused = true;
    wrong = '';
    if (keep) {
      const q = fig.question(fig.steps[at]);
      if (keep === q.right) at++;
      else wrong = q.wrong;
    }
    if (what === 'play') {
      paused = playing;
      trying = false;
      if (!playing) play();
    }
    if (what === 'back') at = Math.max(0, at - 1);
    if (what === 'next') at = Math.min(last, at + 1);
    if (what === 'try') {
      trying = true;
      const next = fig.steps.findIndex((s, i) => i >= at && s.kind === 'look');
      at = next >= 0 ? next : fig.steps.findIndex((s) => s.kind === 'look');
    }
    draw();
  };
  draw();
}

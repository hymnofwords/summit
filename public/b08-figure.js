/* The B08 time probe: a track for every machine and a mark for every finished item, on the axis of the search.
   It draws only what it is given, so a row that is not revealed yet never reaches the page. */

const TRACKS = 6;
const ROW = 28;
const reduced = () => document.documentElement.classList.contains('reduced-motion') || matchMedia('(prefers-reduced-motion: reduce)').matches;
// Counted with whole numbers, so a time past 2^53 still gives the exact count.
const finished = (t, period) => BigInt(t) / period;
const brief = (t) => (t < 1e7 ? String(t) : Number(t).toExponential(1).replace('.0', '').replace('+', ''));
const items = (n) => `${n} item${n === 1n ? '' : 's'}`;

export function createB08Figure(box) {
  box.innerHTML = `<div class="b08-head"><span class="b08-source"></span><span class="small muted b08-target"></span></div>
    <div class="b08-stage"></div>
    <details class="b08-more small" hidden><summary></summary><p></p></details>
    <p class="b08-total" id="slider-live-readout"></p>`;
  const stage = box.querySelector('.b08-stage');
  const q = (sel) => box.querySelector(sel);
  let view = null;
  let width = 0;
  let x = () => 0;

  const build = () => {
    const W = width;
    const { periods, tMax } = view;
    const shown = periods.slice(0, TRACKS);
    const left = W < 420 ? 62 : 82;
    const right = 34;
    x = (t) => left + (Math.min(t, tMax) / tMax) * (W - left - right);
    // At most one mark in every 10 px; a crowded track counts several items to a mark.
    const room = Math.max(1, Math.min(60, Math.floor((W - left - right) / 10)));
    const times = [];
    let grouped = 1;
    const rows = shown.map((p, i) => {
      const count = tMax / Number(p);
      const each = Math.max(1, Math.ceil(count / room));
      grouped = Math.max(grouped, each);
      const marks = [];
      for (let k = each; k <= count; k += each) marks.push(Number(p) * k);
      times.push(...marks);
      const y = 30 + i * ROW;
      return `<text class="b08-label" x="0" y="${y + 4}">Every ${p}</text><path class="b08-track" d="M${x(0)} ${y}H${x(tMax)}"/>
        ${marks.map((at) => `<circle class="b08-mark" data-at="${at}" cx="${x(at)}" cy="${y}" r="${each > 1 ? 3 : 5}"/>`).join('')}
        <text class="b08-count" data-row="${i}" x="${W}" y="${y + 5}"></text>`;
    }).join('');
    const axis = 30 + shown.length * ROW;
    const range = axis + 26;
    let last = -Infinity;
    const distinct = [...new Set(times)].sort((a, b) => a - b);
    const ticks = [0, ...(distinct.length <= 14 ? distinct : []), tMax]
      .filter((t, i, all) => all.indexOf(t) === i)
      .filter((t) => {
        const room = brief(t).length * 7 + 10;
        const keep = x(t) - last >= room && (t === tMax || x(tMax) - x(t) >= room);
        if (keep) last = x(t);
        return keep;
      });
    stage.innerHTML = `<svg width="${W}" height="${range + 24}" viewBox="0 0 ${W} ${range + 24}" role="img">
      ${rows}
      ${ticks.map((t) => `<text class="b08-tick" x="${x(t)}" y="${axis}">${brief(t)}</text>`).join('')}
      <text class="b08-label" x="0" y="${range + 4}">Range</text><path class="b08-track" d="M${x(0)} ${range}H${x(tMax)}"/>
      <path class="b08-before"/><path class="b08-after"/>
      <circle class="b08-open" cx="0" cy="${range}" r="4.5"/><circle class="b08-closed" cx="0" cy="${range}" r="4.5"/>
      <text class="b08-bounds" x="${W / 2}" y="${range + 20}"></text>
      <g class="b08-cursor"><path d="M0 14V${range + 6}"/><text y="10"></text></g>
    </svg>${grouped > 1 ? `<p class="small muted b08-scale">Where marks would crowd, one mark stands for several items (up to ${grouped}).</p>` : ''}`;
    view.rangeY = range;
  };

  const setRange = (bounds) => {
    const [lo, hi] = bounds.map(Number);
    const d = `M${x(lo)} ${view.rangeY}H${x(hi)}`;
    const after = q('.b08-after');
    after.setAttribute('d', d);
    after.style.d = `path("${d}")`;
    q('.b08-open').style.transform = `translateX(${x(lo)}px)`;
    q('.b08-closed').style.transform = `translateX(${x(hi)}px)`;
  };

  /** Marks, counts and totals at the cursor. */
  const probe = (t, source) => {
    view.t = t;
    view.source = source;
    const counts = view.periods.map((p) => finished(t, p));
    const total = counts.reduce((a, b) => a + b, 0n);
    q('.b08-source').innerHTML = `Probe time <strong>t = ${t}</strong> <span class="small muted">${source}</span>`;
    const svg = q('svg');
    if (!svg) return;
    const at = Number(t);
    box.querySelectorAll('.b08-mark').forEach((m) => m.classList.toggle('done', at >= Number(m.dataset.at)));
    box.querySelectorAll('.b08-count').forEach((el) => { el.textContent = String(counts[Number(el.dataset.row)]); });
    q('.b08-cursor').style.transform = `translateX(${x(at)}px)`;
    q('.b08-cursor text').textContent = brief(at);
    // The cursor's own number stands in for the axis number under it.
    box.querySelectorAll('.b08-tick').forEach((el) => el.classList.toggle('under', Math.abs(Number(el.getAttribute('x')) - x(at)) < 14));
    const feasible = total >= view.target;
    const sum = counts.length <= 8 ? `${counts.join(' + ')} = ${total}` : `${counts.length} machines together: ${total}`;
    q('.b08-total').innerHTML = `<strong>${sum}</strong> <span class="pill ${feasible ? 'pill-ok' : 'pill-warn'}">${feasible ? 'Feasible' : `Below ${view.target}`}</span>`;
    const more = q('.b08-more');
    more.hidden = counts.length <= TRACKS;
    if (!more.hidden) {
      more.querySelector('summary').textContent = `${counts.length - TRACKS} more machines, counted in the total`;
      more.querySelector('p').textContent = view.periods.slice(TRACKS).map((p, i) => `every ${p}: ${counts[TRACKS + i]}`).join(' · ');
    }
    svg.setAttribute('aria-label', `Probe time ${t}. ${view.periods.slice(0, TRACKS).map((p, i) => `Every ${p}: ${items(counts[i])}.`).join(' ')} Total ${total}, ${feasible ? 'feasible' : `below ${view.target}`}.`);
  };

  const paint = (glide) => {
    const svg = q('svg');
    const { before, after, bounds } = view;
    const move = glide && !reduced();
    stage.classList.toggle('b08-glide', move);
    q('.b08-bounds').textContent = bounds;
    const [lo, hi] = before.map(Number);
    q('.b08-before').setAttribute('d', `M${x(lo)} ${view.rangeY - 7}v14M${x(lo)} ${view.rangeY}H${x(hi)}M${x(hi)} ${view.rangeY - 7}v14`);
    if (move) {
      stage.classList.remove('b08-glide');
      setRange(before);
      svg.getBoundingClientRect();
      stage.classList.add('b08-glide');
    }
    setRange(after);
    probe(view.t, view.source);
  };

  const fit = new ResizeObserver(() => {
    if (!box.isConnected) { fit.disconnect(); return; }
    const next = Math.floor(stage.clientWidth);
    if (view && next > 120 && next !== width) { width = next; build(); paint(false); }
  });
  fit.observe(stage);

  return {
    /** One row of the trace: its probe, and the range it leaves behind. */
    show({ periods, tMax, target, t, source, before, after, bounds }) {
      const fresh = !view || view.periods.join() !== periods.join() || view.tMax !== tMax;
      const glide = !fresh;
      view = { ...view, periods: periods.map((p) => BigInt(p)), tMax, target: BigInt(target), t, source, before, after, bounds };
      const w = Math.floor(stage.clientWidth);
      if (fresh || !q('svg')) { width = w > 120 ? w : 640; build(); }
      paint(glide);
    },
    /** A time the learner picked; the trace itself does not move. */
    probe(t) {
      stage.classList.remove('b08-glide');
      probe(t, 'your probe, not a trace step');
    }
  };
}

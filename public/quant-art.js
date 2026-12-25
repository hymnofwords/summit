// The Quant section's catalog data: one drawing, one stage and one plain line per area.
// Colours and drawing classes are the ones the Learn catalog uses.

import { range, circle, rect, line, path, label, graph } from './learn-catalog.js';

/** The ladder's five stages, first rung first. `family` picks the colour. */
export const STAGES = [
  { name: 'First steps', family: 'base', areas: 'ABC' },
  { name: 'Mathematics', family: 'math', areas: 'DEF' },
  { name: 'Research', family: 'data', areas: 'GHIJ' },
  { name: 'Strategies and pricing', family: 'algo', areas: 'KLMNO' },
  { name: 'The trading desk', family: 'craft', areas: 'PQRST' }
];
export const stageOf = (area) => STAGES.find((s) => s.areas.includes(area)) || STAGES[0];

export const AREA_LINE = {
  A: 'What a trade is, and the small sums behind it. No finance or code needed.',
  B: 'Enough Python to read messy data and produce a report you can repeat.',
  C: 'Shares, bonds, futures and currencies, and how an order gets filled.',
  D: 'Slopes, areas, matrices and finding the best value, as models need them.',
  E: 'Put a number on a chance, and make a decision with it.',
  F: 'Tell real evidence from a lucky run.',
  G: 'Clean prices, honest cash records and two backtest engines that agree.',
  H: 'Test an idea so that it has a fair chance to fail.',
  I: 'Forecast a series, and beat the simplest guess before you trust it.',
  J: 'Decide how much to hold, and what happens when it goes wrong.',
  K: 'Momentum, pairs, premia and arbitrage: why each might pay.',
  L: 'Thirty futures rules, built and compared as one family.',
  M: 'Random paths, and the numerical methods that price them.',
  N: 'Payoffs, Greeks and what it means to trade volatility.',
  O: 'Swaps, curves, credit and other claims with their own rules.',
  P: 'Inside the order book: queues, impact and who knows more.',
  Q: 'Trade a large order well, and quote both sides without being run over.',
  R: 'Machine learning that still works after costs and time.',
  S: 'Systems that survive a crash, a retry and a bad data day.',
  T: 'Interviews, full desk projects and the final defence.'
};

// Fixed pseudo-random numbers, so a drawing looks the same every time.
const noise = (seed) => { let x = seed; return () => { x = (x * 16807) % 2147483647; return x / 2147483647; }; };
const curve = (fn, x0, x1, n = 48) => `M${range(n + 1).map((i) => { const x = x0 + ((x1 - x0) * i) / n; return `${x.toFixed(1)} ${fn(x).toFixed(1)}`; }).join('L')}`;
const walk = (seed, y0, step, drift = 0, x0 = 36, x1 = 286, n = 40) => {
  const next = noise(seed);
  let y = y0;
  return `M${range(n + 1).map((i) => { if (i) y += (next() - 0.5) * step + drift; return `${(x0 + ((x1 - x0) * i) / n).toFixed(1)} ${y.toFixed(1)}`; }).join('L')}`;
};
const axes = () => path('M36 20V148H290', 'wire');

const ART = {
  A: () => circle(74, 85, 34, 'panel') + circle(246, 85, 34, 'panel')
    + label(74, 90, '100', 'txt hi mid', 17) + range(2).map((i) => rect(229 + i * 18, 73, 15, 24, 'fill', 3)).join('')
    + path('M112 66C140 44 180 44 206 64', 'ink hi flow') + path('M196 53L208 66L192 68', 'ink hi')
    + path('M208 106C180 128 140 128 114 108', 'ink flow') + path('M124 119L112 106L128 104', 'ink'),
  B: () => rect(38, 24, 126, 122, 'panel', 9) + line(38, 44, 164, 44) + [50, 61, 72].map((x, i) => circle(x, 34, 3, i ? 'faint' : 'hi')).join('')
    + label(50, 66, 'for row in', 'txt', 12) + label(50, 86, '  trades:', 'txt soft', 12) + label(50, 106, 'cash -=', 'txt hi', 12) + rect(104, 96, 8, 13, 'fill blink', 1)
    + path('M172 85H192M184 78L193 85L184 92', 'ink hi')
    + range(4).map((r) => range(3).map((c) => rect(202 + c * 29, 34 + r * 27, 25, 21, r === 0 ? 'fill' : c === 2 ? 'soft-fill' : 'panel', 4)).join('')).join(''),
  C: () => [[70, 118, 58, 130], [104, 62, 50, 112], [88, 48, 40, 96], [74, 92, 50, 104], [58, 34, 26, 84], [64, 78, 40, 92], [40, 56, 28, 74]]
    .map(([open, close, hi, lo], i) => line(58 + i * 34, hi + 8, 58 + i * 34, lo + 14, 'ink soft') + rect(48 + i * 34, Math.min(open, close) + 10, 20, Math.abs(open - close) + 6, close < open ? 'fill' : 'outline', 3)).join('')
    + line(36, 152, 290, 152),
  D: () => { const g = (x) => 142 - ((x - 40) ** 2) / 520; return axes() + path(`${curve(g, 110, 210)}L210 148L110 148Z`, 'area') + path(curve(g, 40, 288), 'ink flow')
    + path(`M104 ${g(160) + 56 * 0.4615}L236 ${g(160) - 76 * 0.4615}`, 'ink hi') + circle(160, g(160), 5.5, 'hi') + label(222, 132, '∫', 'txt soft', 22); },
  E: () => graph([[48, 85], [138, 46], [138, 124], [232, 24], [232, 68], [232, 104], [232, 146]], [[0, 1], [0, 2], [1, 3], [1, 4], [2, 5], [2, 6]], [0, 1, 4])
    + label(84, 54, '⅔', 'txt hi mid', 15) + label(84, 124, '⅓', 'txt mid', 15) + [[24, '4/9'], [68, '2/9'], [104, '2/9'], [146, '1/9']].map(([y, t], i) => label(252, y + 5, t, i === 1 ? 'txt hi' : 'txt soft', 12)).join(''),
  F: () => { const next = noise(77); return axes() + range(34).map(() => { const x = 48 + next() * 230; return circle(x, 132 - (x - 48) * 0.36 + (next() - 0.5) * 50, 3.4, 'soft-fill'); }).join('')
    + path('M44 116L286 22L286 66L44 146Z', 'area') + path('M44 132L286 44', 'ink hi flow'); },
  G: () => rect(44, 24, 156, 122, 'panel', 8) + range(4).map((r) => line(44, 48 + r * 25, 200, 48 + r * 25, 'grid') + rect(56, 55 + r * 25, 46, 9, 'soft-fill', 3) + rect(118, 55 + r * 25, 30, 9, r === 2 ? 'hi' : 'fill', 3) + rect(160, 55 + r * 25, 28, 9, 'soft-fill', 3)).join('')
    + line(110, 24, 110, 146, 'grid') + line(154, 24, 154, 146, 'grid') + rect(56, 32, 46, 8, 'fill', 3) + rect(118, 32, 70, 8, 'fill', 3)
    + circle(246, 85, 32, 'panel') + path('M246 85V63M246 85L261 94', 'ink hi') + circle(246, 85, 3, 'hi'),
  H: () => range(5).map((i) => rect(40 + i * 24, 26 + i * 25, 106, 16, 'soft-fill', 5) + rect(151 + i * 24, 26 + i * 25, 34, 16, i === 4 ? 'hi' : 'fill', 5)).join('') + path('M40 156H288M280 151L289 156L280 161', 'wire'),
  I: () => axes() + path(walk(41, 104, 26, -0.6, 36, 186, 26), 'ink') + path('M186 77C214 62 250 48 286 26L286 118C250 104 214 92 186 77Z', 'area')
    + path('M186 77C214 70 250 72 286 68', 'ink hi flow') + line(186, 22, 186, 148, 'grid') + circle(186, 77, 5, 'hi'),
  J: () => axes() + path('M282 28C170 30 92 60 92 92C92 112 130 128 196 138', 'ink flow') + [[150, 92], [186, 78], [214, 98], [168, 112], [240, 72], [226, 118]].map(([x, y]) => circle(x, y, 4, 'soft-fill')).join('')
    + path('M36 112L206 22', 'ink hi') + circle(118, 68.6, 6, 'hi'),
  K: () => axes() + path(curve((x) => 74 + Math.sin(x / 21) * 21 - (x - 36) * 0.08, 40, 286), 'ink flow') + path(curve((x) => 92 - Math.sin(x / 21) * 15 - (x - 36) * 0.08, 40, 286), 'ink hi')
    + [69, 135, 201, 267].map((x) => line(x, 48, x, 118, 'grid')).join(''),
  L: () => range(4).map((i) => { const x = 40 + i * 62; return path(`M${x} ${128 - i * 22}C${x + 24} ${118 - i * 22} ${x + 44} ${120 - i * 22} ${x + 62} ${106 - i * 22}`, i % 2 ? 'ink hi' : 'ink') + (i ? circle(x, 128 - i * 22, 5.5, 'hi') : '') + rect(x + 4, 148, 54, 8, i % 2 ? 'fill' : 'soft-fill', 4); }).join('') + path('M36 20V140H290', 'wire'),
  M: () => axes() + [11, 23, 59, 83, 131, 197].map((s) => path(walk(s, 86, 19), 'wire')).join('') + path(walk(307, 86, 19, -0.5), 'ink hi flow') + circle(36, 86, 5, 'hi'),
  N: () => line(36, 116, 290, 116, 'wire') + path('M36 20V148', 'wire') + path('M40 134H164L284 26', 'ink') + path(curve((x) => 134 - 9 * Math.log(1 + Math.exp((x - 158) / 9)) * 0.9 - 9 * Math.exp(-(((x - 164) / 46) ** 2)), 40, 278), 'ink hi flow')
    + line(164, 24, 164, 146, 'grid') + label(164, 162, 'K', 'txt soft mid', 13),
  O: () => axes() + path('M42 122C92 74 164 54 286 46', 'ink hi flow') + range(7).map((i) => { const x = 66 + i * 33; const y = 122 - 78 * (1 - Math.exp(-(x - 42) / 78)); return line(x, 148, x, y + 12, 'ink soft') + path(`M${x - 5} ${y + 18}L${x} ${y + 11}L${x + 5} ${y + 18}`, 'ink soft'); }).join(''),
  P: () => range(6).map((i) => { const y = 24 + i * 21; const bid = [26, 48, 70, 88, 104, 74][i]; const ask = [102, 82, 92, 60, 40, 24][5 - i] ; return rect(154 - bid, y, bid, 15, i === 0 ? 'hi' : 'fill', 3) + rect(166, y, ask, 15, i === 0 ? 'outline' : 'soft-fill', 3); }).join('') + line(160, 16, 160, 154, 'wire'),
  Q: () => axes() + path('M42 34H78V62H114V84H150V102H186V117H222V129H258V138H286', 'ink flow') + path('M42 34C94 88 170 126 286 142', 'ink hi') + path('M42 34H78V62H114V84H150V102H186V117H222V129H258V138H286V148H42Z', 'area'),
  R: () => { const L = [[62, [40, 85, 130]], [134, [26, 65, 105, 144]], [206, [40, 85, 130]], [270, [85]]]; let out = ''; L.slice(0, -1).forEach(([x, ys], i) => ys.forEach((y, a) => L[i + 1][1].forEach((y2, b) => { out += line(x, y, L[i + 1][0], y2, a === 1 && b === 1 ? 'ink hi flow' : 'grid'); })));
    return out + line(206, 85, 270, 85, 'ink hi flow') + L.map(([x, ys]) => ys.map((y, k) => circle(x, y, 8.5, (k === 1 || ys.length === 1) ? 'node on' : 'node')).join('')).join(''); },
  S: () => [[34, 60], [134, 24], [134, 98], [234, 60]].map(([x, y], i) => rect(x, y, 56, 48, 'panel', 7) + range(3).map((r) => circle(x + 11, y + 12 + r * 12, 2.6, r === 0 ? 'hi' : 'faint') + line(x + 20, y + 12 + r * 12, x + 46, y + 12 + r * 12, i === 3 ? 'ink soft' : 'wire')).join('')).join('')
    + path('M90 76C110 76 114 48 134 48', 'ink hi flow') + path('M90 92C110 92 114 122 134 122', 'ink flow') + path('M190 48C212 48 214 76 234 76', 'ink hi flow') + path('M190 122C212 122 214 92 234 92', 'ink flow'),
  T: () => path('M30 150L104 70L132 98L190 26L292 150Z', 'area') + path('M30 150L104 70L132 98L190 26L292 150', 'ink') + path('M190 26V4M190 5L212 11L190 18', 'ink hi')
    + path('M62 150C96 132 92 116 124 112C158 108 146 78 172 70C186 64 184 44 190 30', 'ink hi flow') + circle(62, 150, 4.5, 'hi')
};

/**
 * The catalog's opening picture: all the steps as points on one rising line, with a bar per step for its topics.
 * The cards below it are the accessible way in, so the picture is hidden from screen readers.
 */
const CLIMB_Y = [172, 158, 144, 152, 132, 118, 126, 110, 94, 102, 84, 92, 74, 60, 70, 54, 62, 46, 38, 24];
const FLOOR = 236;
export function climbArt(areas, esc) {
  const at = areas.map((a, i) => [34 + i * (1132 / (areas.length - 1)), CLIMB_Y[i % CLIMB_Y.length]]);
  const half = 566 / (areas.length - 1);
  // A smooth curve through the points, one piece at a time, so each stage can have its own colour.
  const piece = (i) => {
    const [p0, p1, p2, p3] = [at[i - 1] || at[i], at[i], at[i + 1], at[i + 2] || at[i + 1]];
    const via = (p, a, b, sign) => `${(p[0] + (sign * (b[0] - a[0])) / 6).toFixed(1)} ${(p[1] + (sign * (b[1] - a[1])) / 6).toFixed(1)}`;
    return `C${via(p1, p0, p2, 1)} ${via(p2, p1, p3, -1)} ${p2[0].toFixed(1)} ${p2[1]}`;
  };
  const run = (from, to) => `M${at[from][0].toFixed(1)} ${at[from][1]}${range(to - from).map((k) => piece(from + k)).join('')}`;
  const last = areas.length - 1;
  const stages = STAGES.map((s, n) => {
    const mine = areas.map((a, i) => i).filter((i) => areas[i].stage === s);
    if (!mine.length) return '';
    const [from, to] = [mine[0], Math.min(mine[mine.length - 1] + 1, last)];
    const line = run(from, to);
    return `<g data-family="${s.family}">
      <defs><linearGradient id="quant-climb-${n}" gradientUnits="userSpaceOnUse" x1="0" y1="20" x2="0" y2="${FLOOR}"><stop offset="0" stop-color="currentColor" stop-opacity="0.34"/><stop offset="1" stop-color="currentColor" stop-opacity="0"/></linearGradient></defs>
      <path class="climb-area" d="${line}V${FLOOR}H${at[from][0].toFixed(1)}Z" fill="url(#quant-climb-${n})"/>
      <path class="climb-line" d="${line}"/>
      <text class="climb-stage" x="${((at[mine[0]][0] + at[mine[mine.length - 1]][0]) / 2).toFixed(1)}" y="261">${esc(s.name)}</text>
    </g>`;
  }).join('');
  const stops = areas.map((a, i) => {
    const [x, y] = at[i];
    const h = a.topics.length * 4;
    const read = h * (a.read / (a.topics.length * 5));
    return `<g class="climb-stop${a.done === a.topics.length ? ' is-done' : ''}" data-family="${a.stage.family}" data-quant-area="${esc(a.code)}">
      <rect class="climb-hit" x="${(x - half).toFixed(1)}" y="0" width="${(half * 2).toFixed(1)}" height="${FLOOR}"/>
      <line class="climb-guide" x1="${x.toFixed(1)}" y1="${y}" x2="${x.toFixed(1)}" y2="${FLOOR}"/>
      <rect class="climb-bar" x="${(x - 12).toFixed(1)}" y="${FLOOR - h}" width="24" height="${h}" rx="3"/>
      <rect class="climb-bar-read" x="${(x - 12).toFixed(1)}" y="${(FLOOR - read).toFixed(1)}" width="24" height="${read.toFixed(1)}" rx="3"/>
      <circle class="climb-dot" cx="${x.toFixed(1)}" cy="${y}" r="15"/>
      <text class="climb-letter" x="${x.toFixed(1)}" y="${y + 5}">${esc(a.code)}</text>
      <g class="climb-say"><text class="climb-say-name" x="24" y="36">${esc(a.title)}</text><text class="climb-say-line" x="24" y="60">${a.topics.length} topics · ${a.read} of ${a.topics.length * 5} lessons read</text></g>
    </g>`;
  }).join('');
  return `<svg class="quant-climb" viewBox="0 0 1200 270" aria-hidden="true" focusable="false">
    <g class="climb-ridge">${stages}<path class="climb-pulse" pathLength="100" d="${run(0, last)}"/></g>
    <text class="climb-rest" x="24" y="36">Every point is a step. The bar below it shows how many topics it has.</text>
    ${stops}</svg>`;
}

export const areaArt = (code, idPrefix) => `<svg class="cat-art" viewBox="0 0 320 170" preserveAspectRatio="xMidYMid meet" aria-hidden="true" focusable="false">
    <defs><radialGradient id="${idPrefix}-${code}" cx="50%" cy="50%" r="50%"><stop offset="0" stop-color="currentColor" stop-opacity="0.24"/><stop offset="1" stop-color="currentColor" stop-opacity="0"/></radialGradient></defs>
    <rect width="320" height="170" fill="url(#${idPrefix}-${code})"/>${ART[code]?.() || ''}</svg>`;

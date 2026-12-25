// Learn home: the subject catalog. One drawn card per domain; a card opens the list of its topics.
// All artwork is generated SVG, coloured by the card's own colour (currentColor) and champagne (.hi).

import { CS_SUBJECTS, CS_FAMILIES, CS_EXTRA } from './cs-curriculum.js';

const f = (n) => Math.round(n * 10) / 10;
export const range = (n) => Array.from({ length: n }, (_, i) => i);
export const circle = (x, y, r, cls = '') => `<circle cx="${f(x)}" cy="${f(y)}" r="${f(r)}"${cls ? ` class="${cls}"` : ''}/>`;
export const rect = (x, y, w, h, cls = '', r = 4) => `<rect x="${f(x)}" y="${f(y)}" width="${f(w)}" height="${f(h)}" rx="${r}"${cls ? ` class="${cls}"` : ''}/>`;
export const line = (x1, y1, x2, y2, cls = 'wire') => `<line x1="${f(x1)}" y1="${f(y1)}" x2="${f(x2)}" y2="${f(y2)}" class="${cls}"/>`;
export const path = (d, cls = 'ink') => `<path d="${d}" class="${cls}"/>`;
export const label = (x, y, text, cls = 'txt', size = 13) => `<text x="${f(x)}" y="${f(y)}" class="${cls}" font-size="${size}">${text}</text>`;
export const graph = (points, edges, lit = []) => edges.map(([a, b]) => line(...points[a], ...points[b],
  lit.includes(a) && lit.includes(b) && Math.abs(lit.indexOf(a) - lit.indexOf(b)) === 1 ? 'ink flow' : 'wire')).join('')
  + points.map(([x, y], i) => circle(x, y, lit.includes(i) ? 10 : 7.5, lit.includes(i) ? 'node on' : 'node')).join('');

const isPrime = (n) => n > 1 && range(Math.floor(Math.sqrt(n)) - 1).every((i) => n % (i + 2));

// Numbers wound in a square spiral from the middle; the primes light up.
function ulam() {
  let x = 0, y = 0, dx = 1, dy = 0, run = 1, left = 1, turns = 0, out = '';
  for (let n = 1; n <= 529; n++) {
    if (Math.abs(x) <= 19 && Math.abs(y) <= 10) {
      out += isPrime(n) ? circle(160 + x * 7.4, 85 + y * 7.4, 3.1, n < 50 ? 'hi' : 'fill') : circle(160 + x * 7.4, 85 + y * 7.4, 0.9, 'faint');
    }
    x += dx; y += dy;
    if (!--left) { [dx, dy] = [dy, -dx]; if (++turns % 2 === 0) run++; left = run; }
  }
  return out;
}

// Pascal's triangle: odd entries lit, which draws the Sierpinski pattern.
function pascal() {
  let out = '';
  for (let r = 0; r < 16; r++) {
    for (let k = 0; k <= r; k++) {
      const odd = (k & r) === k;
      out += circle(160 + (k - r / 2) * 11.4, 14 + r * 9.5, odd ? 3.8 : 1.5, odd ? (k === 0 || k === r ? 'hi' : 'fill') : 'faint');
    }
  }
  return out;
}

function hull() {
  const pts = [[58, 118], [82, 52], [104, 96], [128, 26], [142, 122], [156, 68], [172, 144], [188, 44], [206, 102], [226, 30], [238, 132], [262, 76], [118, 140], [196, 80], [92, 76]];
  const cross = (o, a, b) => (a[0] - o[0]) * (b[1] - o[1]) - (a[1] - o[1]) * (b[0] - o[0]);
  const half = (list) => list.reduce((h, p) => { while (h.length > 1 && cross(h.at(-2), h.at(-1), p) <= 0) h.pop(); h.push(p); return h; }, []);
  const sorted = [...pts].sort((a, b) => a[0] - b[0] || a[1] - b[1]);
  const ring = [...half(sorted).slice(0, -1), ...half([...sorted].reverse()).slice(0, -1)];
  return path(`M${ring.map((p) => p.join(' ')).join('L')}Z`, 'area')
    + path(`M${ring.map((p) => p.join(' ')).join('L')}Z`, 'ink flow')
    + pts.map((p) => circle(p[0], p[1], ring.includes(p) ? 4.6 : 3, ring.includes(p) ? 'hi' : 'fill')).join('');
}

const ART = {
  LNG: () => rect(52, 20, 216, 132, 'panel', 10) + line(52, 44, 268, 44)
    + [66, 78, 90].map((x, i) => circle(x, 32, 3.4, i ? 'faint' : 'hi')).join('')
    + label(68, 68, '#include &lt;bits/stdc++.h&gt;', 'txt soft', 12) + label(68, 88, 'int main() {', 'txt', 13)
    + label(84, 108, 'std::cout &lt;&lt; "hi";', 'txt hi', 13) + label(68, 128, '}', 'txt', 13)
    + rect(84, 116, 9, 16, 'fill blink', 1),
  CPX: () => path('M54 18V146H250', 'wire') + range(4).map((i) => line(54, 46 + i * 28, 250, 46 + i * 28, 'grid')).join('')
    + path('M54 146C90 124 150 114 250 108', 'ink soft') + path('M54 146L250 88', 'ink soft')
    + path('M54 146Q160 120 250 58', 'ink') + path('M54 146C140 144 196 116 226 20', 'ink hi flow')
    + label(234, 26, 'n²', 'txt hi', 13) + label(258, 62, 'n log n', 'txt', 12) + label(258, 92, 'n', 'txt soft', 12) + label(258, 112, 'log n', 'txt soft', 12),
  MTH: () => range(6).map((k) => range(2 * k + 1).map((i) => {
    const [cx, cy] = i <= k ? [k, i] : [2 * k - i, k];
    return rect(42 + cx * 21, 22 + cy * 21, 17, 17, k % 2 ? 'soft-fill' : 'fill', 4);
  }).join('')).join('') + label(196, 72, '1+3+5+…', 'txt', 17) + label(196, 104, '= n²', 'txt hi', 26),
  SRC: () => {
    const pts = [[160, 24], [92, 68], [228, 68], [56, 118], [128, 118], [192, 118], [264, 118]];
    return graph(pts, [[0, 1], [0, 2], [1, 3], [1, 4], [2, 5], [2, 6]], [0, 2, 5])
      + circle(192, 118, 19, 'ring') + line(206, 132, 224, 150, 'ink hi');
  },
  SRT: () => range(17).map((i) => rect(36 + i * 14.6, 148 - (18 + i * 7), 9.6, 18 + i * 7, i === 11 ? 'hi' : i < 11 ? 'fill' : 'soft-fill', 3)).join('')
    + path('M36 116Q150 112 268 14', 'ink flow') + line(28, 150, 292, 150),
  GRD: () => range(6).map((i) => range(6 - i).map((j) => `<ellipse cx="${62 + i * 39}" cy="${140 - j * 13}" rx="16" ry="6" class="coin${j === 5 - i ? ' top' : ''}"/>`).join('')).join('')
    + path('M68 46C130 34 200 74 262 112', 'ink hi flow') + path('M250 112L264 113L259 100', 'ink hi'),
  DS: () => {
    const rows = [[1], [2], [4], [8]];
    return rows.map(([n], r) => range(n).map((i) => {
      const w = 232 / n;
      return rect(44 + i * w + 2, 20 + r * 34, w - 4, 26, (r === 0 || (r === 1 && i === 0) || (r === 2 && i === 1) || (r === 3 && i === 2)) ? 'fill' : 'panel', 6);
    }).join('')).join('') + path('M160 33L102 67L131 101L117 135', 'ink hi flow');
  },
  BITS: () => [[1, 0, 1, 1, 0, 0, 1, 0], [0, 1, 1, 0, 1, 0, 1, 1], [1, 1, 0, 1, 1, 0, 0, 1]].map((bits, r) => bits.map((b, i) =>
    rect(44 + i * 30, 26 + r * 44, 24, 30, b ? (r === 2 ? 'hi' : 'fill') : 'panel', 6) + label(56 + i * 30, 46 + r * 44, b, b ? 'txt ondark mid' : 'txt soft mid', 14)).join('')).join('')
    + label(24, 91, '⊕', 'txt hi mid', 20) + line(44, 109, 278, 109, 'ink'),
  DP: () => range(5).map((r) => range(9).map((c) => `<rect x="${47 + c * 26}" y="${22 + r * 26}" width="22" height="22" rx="5" class="cell" fill-opacity="${f(0.08 + ((r + c) / 12) * 0.82)}"/>`).join('')).join('')
    + path('M58 33L84 59L110 59L136 85L162 85L188 111L214 111L240 137L266 137', 'ink hi flow')
    + circle(58, 33, 4.5, 'hi') + circle(266, 137, 6, 'hi'),
  GR: () => graph([[48, 92], [100, 38], [112, 132], [170, 82], [216, 30], [232, 134], [278, 80], [164, 144]],
    [[0, 1], [0, 2], [1, 3], [2, 3], [1, 4], [3, 4], [3, 5], [4, 6], [5, 6], [2, 7], [7, 5]], [0, 1, 3, 5, 6]),
  TR: () => {
    const pts = [[160, 22]];
    for (let i = 0; i < 7; i++) {
      const depth = Math.floor(Math.log2(i + 1));
      const gap = [70, 36, 18][depth];
      pts.push([pts[i][0] - gap, pts[i][1] + 42], [pts[i][0] + gap, pts[i][1] + 42]);
    }
    return graph(pts, range(7).flatMap((i) => [[i, 2 * i + 1], [i, 2 * i + 2]]), [0, 1, 4, 10]);
  },
  STR: () => 'ABABCABABD'.split('').map((c, i) => rect(30 + i * 26, 36, 23, 30, i >= 5 && i < 9 ? 'fill' : 'panel', 6) + label(41.5 + i * 26, 56, c, i >= 5 && i < 9 ? 'txt ondark mid' : 'txt mid', 14)).join('')
    + 'ABAB'.split('').map((c, i) => rect(160 + i * 26, 100, 23, 30, 'outline', 6) + label(171.5 + i * 26, 120, c, 'txt hi mid', 14)).join('')
    + range(4).map((i) => line(171.5 + i * 26, 68, 171.5 + i * 26, 98, 'ink soft')).join('')
    + path('M42 115H142', 'ink hi flow') + path('M133 108L144 115L133 122', 'ink hi'),
  NT: ulam,
  CMB: pascal,
  PRB: () => range(21).map((i) => {
    const h = 108 * Math.exp(-((i - 10) ** 2) / 22);
    return rect(44 + i * 11.1, 148 - h, 8, h, Math.abs(i - 10) < 4 ? 'fill' : 'soft-fill', 2);
  }).join('') + path(`M${range(61).map((s) => { const i = s / 3; return `${f(48 + i * 11.1)} ${f(144 - 112 * Math.exp(-((i - 10) ** 2) / 22))}`; }).join('L')}`, 'ink hi flow')
    + line(36, 150, 284, 150),
  GAM: () => [3, 5, 7].map((n, r) => range(n).map((i) => circle(160 + (i - (n - 1) / 2) * 30, 38 + r * 46, 11.5, r === 2 && i > 4 ? 'outline dashed' : r === 1 ? 'soft-fill' : 'fill')).join('')
    + line(52, 58 + r * 46, 268, 58 + r * 46, 'grid')).join('') + path('M232 108C264 108 274 122 266 140', 'ink hi flow') + path('M257 134L266 142L272 131', 'ink hi'),
  GEO: hull,
  ALG: () => {
    const P = (u, v) => [160 + u * 30 + v * 13, 85 - v * 21 + u * 5];
    return range(7).map((i) => line(...P(i - 3, -3), ...P(i - 3, 3), 'grid') + line(...P(-3, i - 3), ...P(3, i - 3), 'grid')).join('')
      + path(`M${P(0, 0).join(' ')}L${P(1, 0).join(' ')}L${P(1, 1).join(' ')}L${P(0, 1).join(' ')}Z`, 'area')
      + line(...P(0, 0), ...P(2, 0), 'ink') + circle(...P(2, 0), 4.5, 'fill') + line(...P(0, 0), ...P(0, 2), 'ink hi') + circle(...P(0, 2), 4.5, 'hi')
      + path('M38 40q-10 0 -10 10v70q0 10 10 10M80 40q10 0 10 10v70q0 10 -10 10', 'wire') + label(48, 76, '2 1', 'txt mid2', 15) + label(48, 108, '0 3', 'txt hi', 15);
  },
  ADH: () => {
    const walls = 'M60 24H260V146H60V46M60 68H104V24M104 68V102H82M126 46H194M194 46V90H150V68H126V124H82V146M172 90V124H216V68H238M216 46H260M238 102V146M150 124V146M216 24V46';
    return path(walls, 'wire') + path('M46 35H92V57H72V80H93V113H71V135H161V113H139V101H183V113H205V135H227V57H205V35H249', 'ink hi flow')
      + circle(46, 35, 5, 'fill') + circle(249, 35, 7, 'hi');
  },
  CON: () => circle(160, 94, 56, 'panel') + circle(160, 94, 46, 'grid') + path('M160 48A46 46 0 1 1 120.2 117', 'ink flow')
    + rect(151, 22, 18, 10, 'fill', 3) + line(160, 32, 160, 38, 'ink') + line(204, 52, 214, 42, 'ink')
    + range(12).map((i) => { const a = (i * Math.PI) / 6; return line(160 + Math.sin(a) * 36, 94 - Math.cos(a) * 36, 160 + Math.sin(a) * 41, 94 - Math.cos(a) * 41, 'wire'); }).join('')
    + line(160, 94, 160, 66, 'ink hi') + line(160, 94, 182, 106, 'ink hi') + circle(160, 94, 4.5, 'hi')
    + [['AC', 40, 62, 'fill'], ['WA', 40, 100, 'panel'], ['TLE', 246, 100, 'panel']].map(([t, x, y, c]) => rect(x, y, 36, 24, c, 7) + label(x + 18, y + 17, t, c === 'fill' ? 'txt ondark mid' : 'txt soft mid', 12)).join(''),
  RARE: () => {
    const pts = [[46, 112], [86, 54], [134, 82], [172, 30], [212, 96], [262, 52], [280, 128], [182, 138], [110, 140]];
    return pts.slice(1).map((p, i) => line(...pts[i], ...p, 'wire')).join('') + line(...pts[2], ...pts[7], 'wire')
      + pts.map(([x, y], i) => { const r = i % 3 === 0 ? 11 : 6; return path(`M${x} ${y - r}Q${x} ${y} ${x + r} ${y}Q${x} ${y} ${x} ${y + r}Q${x} ${y} ${x - r} ${y}Q${x} ${y} ${x} ${y - r}Z`, i % 3 === 0 ? 'hi twinkle' : 'fill twinkle'); }).join('')
      + range(46).map((i) => circle(24 + ((i * 97) % 272), 12 + ((i * 61) % 146), i % 4 ? 0.9 : 1.6, 'faint')).join('');
  },
  ARC: () => rect(108, 33, 104, 104, 'panel', 12) + rect(128, 53, 64, 64, 'area', 8) + rect(128, 53, 64, 64, 'outline', 8)
    + range(5).map((i) => { const p = 124 + i * 18; const q = 49 + i * 18; return line(p, 18, p, 33, 'ink soft') + line(p, 137, p, 152, 'ink soft') + line(93, q, 108, q, 'ink soft') + line(212, q, 227, q, 'ink soft'); }).join('')
    + range(3).map((r) => range(3).map((c) => rect(137 + c * 17, 62 + r * 17, 12, 12, (r + c) % 2 ? 'soft-fill' : (r === 1 && c === 1 ? 'hi' : 'fill'), 3)).join('')).join('')
    + path('M93 67H62V40H30', 'ink flow') + path('M93 103H56V134H30', 'wire') + path('M227 85H258V56H292', 'ink hi flow') + path('M227 121H250V140H292', 'wire')
    + [[30, 40], [30, 134], [292, 56], [292, 140]].map(([x, y]) => circle(x, y, 5, 'node')).join('')
    + label(30, 26, '0110', 'txt soft mid', 11) + label(292, 42, '1001', 'txt soft mid', 11),
  OS: () => {
    const slab = (y, cls) => path(`M160 ${y - 26}L258 ${y}L160 ${y + 26}L62 ${y}Z`, cls) + path(`M62 ${y}v10L160 ${y + 36}L258 ${y + 10}v-10`, 'wire');
    return slab(124, 'panel') + slab(88, 'panel') + path('M160 62L258 88L160 114L62 88Z', 'area') + slab(46, 'panel')
      + [[128, 44], [160, 36], [192, 46], [160, 54]].map(([x, y], i) => circle(x, y, 7, i === 1 ? 'hi' : 'fill')).join('')
      + label(160, 93, 'kernel', 'txt hi mid', 14) + label(160, 129, 'hardware', 'txt soft mid', 11)
      + line(128, 52, 140, 74, 'ink flow') + line(192, 54, 180, 74, 'ink flow');
  },
  NET: () => `<circle cx="160" cy="85" r="62" class="panel"/><ellipse cx="160" cy="85" rx="28" ry="62" class="grid"/><ellipse cx="160" cy="85" rx="50" ry="62" class="grid"/><ellipse cx="160" cy="85" rx="62" ry="24" class="grid"/><ellipse cx="160" cy="85" rx="62" ry="46" class="grid"/>`
    + line(98, 85, 222, 85, 'grid') + line(160, 23, 160, 147, 'grid')
    + path('M44 46Q112 4 160 40', 'ink flow') + path('M160 40Q226 20 280 70', 'ink hi flow') + path('M280 70Q262 150 186 128', 'ink flow') + path('M186 128Q96 164 44 122', 'ink soft')
    + path('M44 46Q22 84 44 122', 'wire')
    + [[44, 46], [44, 122], [280, 70]].map(([x, y]) => rect(x - 11, y - 9, 22, 18, 'panel', 4) + circle(x, y, 3.4, 'fill')).join('')
    + circle(160, 40, 7, 'hi') + circle(186, 128, 7, 'fill'),
  DIS: () => {
    const pts = range(6).map((i) => [160 + 96 * Math.cos((i * Math.PI) / 3 - Math.PI / 2), 86 + 60 * Math.sin((i * Math.PI) / 3 - Math.PI / 2)]);
    return pts.map((a, i) => pts.slice(i + 1).map((b) => line(a[0], a[1], b[0], b[1], 'grid')).join('')).join('')
      + pts.map((a, i) => line(pts[0][0], pts[0][1], a[0], a[1], i ? 'ink soft' : 'wire')).join('')
      + pts.map(([x, y], i) => rect(x - 19, y - 14, 38, 28, 'panel', 6) + line(x - 11, y - 4, x + 11, y - 4, i ? 'wire' : 'ink hi') + line(x - 11, y + 5, x + 2, y + 5, 'wire') + circle(x + 10, y + 5, 2.6, i ? 'fill' : 'hi')).join('')
      + path(`M${pts[0][0]} ${pts[0][1] + 14}L${pts[2][0] - 18} ${pts[2][1] - 6}`, 'ink hi flow') + path(`M${pts[0][0]} ${pts[0][1] + 14}L${pts[4][0] + 18} ${pts[4][1] - 6}`, 'ink hi flow')
      + label(207, 28, 'leader', 'txt hi', 11);
  },
  DB: () => {
    const drum = (y, lit) => path(`M64 ${y}v26c0 7 23 13 52 13s52-6 52-13v-26`, 'panel') + `<ellipse cx="116" cy="${y}" rx="52" ry="13" class="${lit ? 'area' : 'panel'}"/><ellipse cx="116" cy="${y}" rx="52" ry="13" class="outline"/>` + circle(78, y + 22, 3, lit ? 'hi' : 'fill');
    return drum(108, false) + drum(74, false) + drum(40, true)
      + rect(198, 34, 86, 102, 'panel', 8) + rect(198, 34, 86, 22, 'soft-fill', 8) + range(4).map((i) => line(198, 76 + i * 20, 284, 76 + i * 20, 'grid')).join('') + line(228, 56, 228, 136, 'grid')
      + range(4).map((i) => circle(213, 66 + i * 20, 3, i === 2 ? 'hi' : 'faint') + rect(236, 63 + i * 20, i % 2 ? 26 : 38, 6, i === 2 ? 'hi' : 'faint', 3)).join('')
      + path('M168 74C184 74 184 106 198 106', 'ink hi flow');
  },
  SE: () => path('M36 114H284', 'ink soft') + path('M82 114C104 114 104 62 128 62H202C226 62 226 114 248 114', 'ink flow') + path('M128 62C146 62 146 30 166 30H214', 'ink hi flow')
    + [[52, 114], [82, 114], [144, 114], [206, 114], [248, 114]].map(([x, y]) => circle(x, y, 8, 'node')).join('')
    + [[134, 62], [168, 62], [202, 62]].map(([x, y]) => circle(x, y, 8, 'node on')).join('') + circle(170, 30, 8, 'hi') + circle(214, 30, 8, 'hi') + circle(284, 114, 9, 'hi')
    + label(36, 142, 'main', 'txt soft', 12) + rect(256, 128, 44, 20, 'panel', 6) + label(278, 142, 'v1.0', 'txt hi mid', 11) + label(226, 35, 'fix', 'txt hi', 12),
  PL: () => label(98, 118, 'λ', 'txt hi mid', 104) + path('M44 36q-16 0 -16 16v20q0 12 -12 13q12 1 12 13v20q0 16 16 16', 'ink soft') + path('M276 36q16 0 16 16v20q0 12 12 13q-12 1 -12 13v20q0 16 -16 16', 'ink soft')
    + [['x : int', 44], ['f(g(x))', 76], ['∀a. a → a', 108]].map(([t, y], i) => rect(160, y - 18, 104, 26, i === 1 ? 'soft-fill' : 'panel', 8) + label(212, y, t, i === 1 ? 'txt hi mid' : 'txt mid', 12)).join(''),
  CMP: () => rect(20, 66, 62, 38, 'panel', 8) + label(51, 90, 'a+b*2', 'txt hi mid', 12) + path('M86 85h18', 'ink flow') + path('M99 79l7 6l-7 6', 'ink')
    + ['a', '+', 'b', '*', '2'].map((t, i) => rect(108, 24 + i * 25, 24, 21, i % 2 ? 'soft-fill' : 'panel', 5) + label(120, 39 + i * 25, t, 'txt mid', 12)).join('')
    + path('M136 85h18', 'ink flow') + path('M149 79l7 6l-7 6', 'ink')
    + line(190, 48, 170, 84, 'wire') + line(190, 48, 212, 84, 'ink soft') + line(212, 84, 196, 122, 'wire') + line(212, 84, 230, 122, 'wire')
    + [['+', 190, 48], ['a', 170, 84], ['*', 212, 84], ['b', 196, 122], ['2', 230, 122]].map(([t, x, y], i) => circle(x, y, 11, i === 2 ? 'node on' : 'node') + label(x, y + 4.5, t, i === 2 ? 'txt ondark mid' : 'txt mid', 12)).join('')
    + path('M244 85h14', 'ink flow') + path('M254 79l7 6l-7 6', 'ink')
    + rect(262, 40, 42, 90, 'panel', 8) + ['0110', '1011', '0001', '1100'].map((t, i) => label(283, 61 + i * 20, t, i === 1 ? 'txt hi mid' : 'txt soft mid', 11)).join(''),
  TOC: () => path('M24 92h32', 'ink') + path('M50 86l8 6l-8 6', 'ink') + path('M88 92H134', 'ink flow') + path('M127 86l8 6l-8 6', 'ink')
    + path('M168 92H214', 'ink hi flow') + path('M207 86l8 6l-8 6', 'ink hi') + path('M140 76C118 30 186 30 164 76', 'ink soft') + path('M160 68l4 9l7 -7', 'ink soft')
    + path('M232 112C200 156 112 156 80 112', 'wire') + path('M79 122l1 -10l10 2', 'wire')
    + [[73, 92], [152, 92], [234, 92]].map(([x, y], i) => circle(x, y, 17, i === 2 ? 'node on' : 'node') + (i === 2 ? circle(x, y, 23, 'ring') : '') + label(x, y + 5, `q${i}`, i === 2 ? 'txt ondark mid' : 'txt mid', 13)).join('')
    + label(111, 82, 'a', 'txt hi mid', 14) + label(191, 82, 'b', 'txt hi mid', 14) + label(152, 34, 'a', 'txt soft mid', 14) + label(156, 148, 'b', 'txt soft mid', 14),
  AI: () => {
    const layers = [[54, 3], [128, 5], [202, 5], [272, 2]];
    const at = (l, i) => [layers[l][0], 85 + (i - (layers[l][1] - 1) / 2) * 30];
    const lit = [1, 2, 1, 0];
    return range(3).map((l) => range(layers[l][1]).map((i) => range(layers[l + 1][1]).map((j) => line(...at(l, i), ...at(l + 1, j), lit[l] === i && lit[l + 1] === j ? 'ink hi flow' : 'grid')).join('')).join('')).join('')
      + layers.map(([, n], l) => range(n).map((i) => circle(...at(l, i), 9, lit[l] === i ? 'node on' : 'node')).join('')).join('');
  },
  GFX: () => path('M44 60L112 40L152 66L86 90Z', 'area') + path('M44 60V124L86 156L86 90Z', 'soft-fill') + path('M86 90L152 66V128L86 156Z', 'area')
    + path('M44 60L112 40L152 66L86 90ZM44 60V124L86 156L152 128V66M86 90V156', 'ink') + path('M44 124L112 100L152 128M112 40V100', 'wire')
    + circle(232, 86, 48, 'panel') + range(5).map((i) => circle(232 - i * 6, 86 - i * 6, 46 - i * 9, 'faint')).join('') + circle(212, 66, 7, 'hi')
    + path('M300 20L214 68', 'ink hi flow') + path('M222 57l-9 11l14 2', 'ink hi') + circle(300, 20, 5, 'hi') + `<ellipse cx="232" cy="148" rx="46" ry="7" class="faint"/>`,
  CRY: () => rect(40, 34, 140, 104, 'panel', 12) + path('M56 62h108M56 86h108M56 110h70', 'wire') + label(110, 58, 'ATTACK', 'txt soft mid', 15) + label(110, 82, 'DWWDFN', 'txt hi mid', 15) + label(96, 106, '+3', 'txt soft mid', 13)
    + circle(242, 86, 46, 'panel') + circle(242, 86, 30, 'area') + range(8).map((i) => line(242 + 34 * Math.cos(i * Math.PI / 4), 86 + 34 * Math.sin(i * Math.PI / 4), 242 + 46 * Math.cos(i * Math.PI / 4), 86 + 46 * Math.sin(i * Math.PI / 4), 'ink soft')).join('') + circle(242, 86, 8, 'node on'),
  SYM: () => range(4).map((i) => range(4).map((j) => rect(44 + j * 28, 30 + i * 28, 24, 24, (i + j) % 3 === 0 ? 'fill' : 'panel', 5)).join('')).join('')
    + path('M166 86h34', 'ink hi flow') + path('M192 79l9 7l-9 7', 'ink hi') + range(4).map((i) => range(4).map((j) => rect(214 + j * 22, 41 + i * 22, 18, 18, (i * 3 + j) % 4 === 1 ? 'fill' : 'area', 4)).join('')).join(''),
  HSH: () => range(3).map((i) => rect(30, 34 + i * 40, 66, 28, 'panel', 6) + line(96, 48 + i * 40, 150, 88, 'wire')).join('') + circle(172, 88, 30, 'area') + label(172, 94, '#', 'txt hi mid', 20)
    + path('M202 88h34', 'ink hi flow') + path('M228 81l9 7l-9 7', 'ink hi') + rect(244, 70, 58, 36, 'fill', 8) + label(273, 93, '9f3a', 'txt ondark mid', 13),
  PUB: () => circle(92, 64, 24, 'panel') + circle(92, 64, 9, 'node on') + path('M92 88V148M92 124h16M92 142h12', 'ink hi')
    + rect(196, 72, 80, 62, 'panel', 10) + path('M212 72V56a24 24 0 0 1 48 0v16', 'ink') + circle(236, 98, 8, 'node') + rect(232, 102, 8, 18, 'node', 3)
    + path('M126 64C160 36 190 40 206 52', 'ink soft flow') + path('M196 46l12 7l-13 4', 'ink soft'),
  KEY: () => rect(52, 30, 216, 112, 'panel', 14) + rect(68, 48, 62, 62, 'area', 8) + circle(99, 70, 12, 'node on') + path('M80 104c2-22 36-22 38 0', 'ink')
    + path('M146 56h102M146 76h86M146 96h102', 'wire') + label(68, 130, 'issuer: trusted root', 'txt soft', 11) + circle(244, 122, 14, 'fill') + path('M237 122l5 5l9-10', 'ink'),
  ADV: () => [[160, 34], [74, 132], [246, 132]].map(([x, y], i, p) => line(x, y, ...p[(i + 1) % 3], 'ink soft flow')).join('')
    + [[160, 34], [74, 132], [246, 132]].map(([x, y], i) => circle(x, y, 20, i === 0 ? 'node on' : 'node') + label(x, y + 5, 'ABC'[i], i === 0 ? 'txt ondark mid' : 'txt mid', 14)).join('')
    + rect(138, 82, 44, 34, 'fill', 7) + path('M148 82V74a12 12 0 0 1 24 0v8', 'ink') + label(160, 106, '?', 'txt ondark mid', 16),
  SEC: () => path('M160 14L232 40V88C232 122 202 144 160 158C118 144 88 122 88 88V40Z', 'panel') + path('M160 28L218 50V88C218 114 196 132 160 144C124 132 102 114 102 88V50Z', 'area')
    + rect(134, 80, 52, 40, 'fill', 8) + path('M144 80V68a16 16 0 0 1 32 0v12', 'ink') + circle(160, 96, 6, 'node') + rect(157.5, 98, 5, 12, 'node', 2)
    + path('M20 60H70M20 86H60M20 112H74', 'wire') + path('M250 60h50M260 86h40M246 112h54', 'ink soft')
    + label(30, 52, 'x9f2', 'txt soft', 11) + label(262, 52, '#a1c4', 'txt hi', 11) + label(28, 130, 'plain', 'txt soft', 11) + label(262, 130, 'cipher', 'txt soft', 11)
};

export const FAMILIES = [
  { id: 'base', name: 'Foundations' },
  { id: 'algo', name: 'Algorithms' },
  { id: 'data', name: 'Structures' },
  { id: 'math', name: 'Mathematics' },
  { id: 'craft', name: 'Problem solving' }
];

// Catalog order, family and one-line description of every domain.
const SUBJECTS = [
  ['LNG', 'base', 'C++ from the first compile to the standard library.'],
  ['CPX', 'base', 'Count the steps and know whether a method is fast enough.'],
  ['MTH', 'base', 'Sums, induction, invariants: how to know you are right.'],
  ['BITS', 'base', 'Sets as integers, masks and fast bit tricks.'],
  ['SRT', 'algo', 'Order data, pick the k-th, and use the order you get.'],
  ['SRC', 'algo', 'Binary search, backtracking and clever brute force.'],
  ['GRD', 'algo', 'Take the best step now, and prove it is safe.'],
  ['DP', 'algo', 'Solve each smaller problem once and build upward.'],
  ['DS', 'data', 'Heaps, segment trees and structures that answer fast.'],
  ['GR', 'data', 'Paths, components, flows and matchings.'],
  ['TR', 'data', 'Traversals, ancestors and decompositions of trees.'],
  ['STR', 'data', 'Matching, hashing, tries and suffix structures.'],
  ['NT', 'math', 'Primes, divisors and modular arithmetic.'],
  ['CMB', 'math', 'Count arrangements without listing them.'],
  ['PRB', 'math', 'Expected values and randomised methods.'],
  ['ALG', 'math', 'Matrices, bases and fast transforms.'],
  ['GEO', 'math', 'Points, lines, hulls and sweeps.'],
  ['GAM', 'math', 'Winning positions, Nim and Grundy values.'],
  ['ADH', 'craft', 'No named algorithm: observe, construct, simulate.'],
  ['CON', 'craft', 'Judges, practice and performing under a clock.'],
  ['RARE', 'craft', 'Uncommon tools for the hardest problems.']
];

function art(code, idPrefix) {
  const glow = `${idPrefix}-${code}`;
  return `<svg class="cat-art" viewBox="0 0 320 170" preserveAspectRatio="xMidYMid meet" aria-hidden="true" focusable="false">
    <defs><radialGradient id="${glow}" cx="50%" cy="50%" r="50%"><stop offset="0" stop-color="currentColor" stop-opacity="0.26"/><stop offset="1" stop-color="currentColor" stop-opacity="0"/></radialGradient></defs>
    <rect width="320" height="170" fill="url(#${glow})"/>
    ${ART[code]?.() || circle(160, 85, 44, 'panel')}
  </svg>`;
}

const TRACKS = [
  { id: 'cs', name: 'Computer Science', families: CS_FAMILIES, subjects: CS_SUBJECTS },
  { id: 'cp', name: 'Competitive Programming', families: FAMILIES, subjects: SUBJECTS }
];
const trackOf = (code) => TRACKS.find((t) => t.subjects.some((x) => x[0] === code)) || TRACKS[1];
const familyOf = (code) => trackOf(code).subjects.find((x) => x[0] === code)?.[1] || 'craft';

// The subject's drawing, for the header of an article.
export const headerArt = (code) => `<span class="cat-header-art" data-family="${familyOf(code)}">${art(code, 'cgh')}</span>`;

// The Learn home's two large buttons: the DSA map and the catalog.
export const dsaDoor = () => `<button type="button" class="cat-door" id="btn-dsa-map">
    <span class="cat-door-copy">
      <span class="cat-door-name">Data Structures &amp; Algorithms</span>
      <span class="cat-door-line">Open the DSA map →</span>
    </span>
    <span class="cat-door-art" aria-hidden="true"><span><svg class="cat-art" viewBox="0 0 320 170" focusable="false">${graph(
      [[160, 24], [90, 76], [230, 76], [50, 138], [130, 138], [190, 138], [270, 138]],
      [[0, 1], [0, 2], [1, 3], [1, 4], [2, 5], [2, 6]], [0, 2, 5])}</svg></span></span>
  </button>`;

export const catalogDoor = () => `<button type="button" class="cat-door" id="btn-computer-science">
    <span class="cat-door-copy">
      <span class="cat-door-name">Computer Science</span>
      <span class="cat-door-line">Open the catalog →</span>
    </span>
    <span class="cat-door-art" aria-hidden="true">${['ARC', 'AI', 'SEC'].map((code) => `<span data-family="${familyOf(code)}">${art(code, 'cgb')}</span>`).join('')}</span>
  </button>`;

export const quantDoor = () => `<button type="button" class="cat-door" id="btn-quant-trading">
    <span class="cat-door-copy">
      <span class="cat-door-name">Quant Trading</span>
      <span class="cat-door-line">Open the quant curriculum →</span>
    </span>
    <span class="cat-door-art" aria-hidden="true"><span><svg class="cat-art" viewBox="0 0 320 170" focusable="false">${
      path('M40 140H280M40 140V28', 'wire')
      + path('M48 122L94 98L132 108L182 64L224 74L272 34', 'ink hi flow')
      + [[94, 98], [132, 108], [182, 64], [224, 74], [272, 34]].map(([x, y]) => circle(x, y, 4.5, 'hi')).join('')
    }</svg></span></span>
  </button>`;

function group(articles) {
  const by = new Map();
  for (const a of articles) {
    const g = by.get(a.domain) || { topics: [], lo: 8, hi: 0, sections: 0, read: 0 };
    g.topics.push(a);
    g.lo = Math.min(g.lo, a.levelMin);
    g.hi = Math.max(g.hi, a.levelMax);
    g.sections += a.sectionCount;
    g.read += a.readCount;
    by.set(a.domain, g);
  }
  return by;
}

const span = (lo, hi) => (lo === hi ? `L${lo}` : `L${lo}–L${hi}`);
const none = { topics: [], lo: 8, hi: 0, sections: 0, read: 0 };
const many = (n, word) => `${n} ${word}${n === 1 ? '' : 's'}`;

// The catalog page shows the computer science track under its heading; the Learn home shows competitive programming.
export function renderCatalog(box, { only, articles, domains, userLevel, state, navigate, esc }) {
  const by = group(articles);
  const names = new Map(domains.map((d) => [d.code, d.name]));
  // Names of subjects that have no article yet.
  const fallback = { ARC: 'Computer Architecture', OS: 'Operating Systems', NET: 'Computer Networks', DIS: 'Distributed & Parallel Systems', DB: 'Databases', SE: 'Software Engineering', PL: 'Programming Languages', CMP: 'Compilers & Interpreters', TOC: 'Theory of Computation', AI: 'Artificial Intelligence', GFX: 'Computer Graphics', SEC: 'Cybersecurity', CRY: 'Foundations of Cryptography', SYM: 'Ciphers', HSH: 'Hashes, MACs & Randomness', PUB: 'Public-Key Cryptography', KEY: 'Keys, Identity & Secure Systems', ADV: 'Advanced Protocols' };
  const nameOf = (code) => names.get(code) || fallback[code] || code;
  const known = new Set(TRACKS.flatMap((t) => t.subjects.map((x) => x[0])));
  // A domain added to the library later still gets a card.
  const extra = [...by.keys()].filter((c) => !known.has(c)).map((c) => [c, 'craft', '']);
  // Planned topics that have no article yet.
  const planned = (code) => {
    const have = new Set((by.get(code)?.topics || []).map((t) => t.id));
    const rows = [...(CS_SUBJECTS.find((x) => x[0] === code)?.[3] || []), ...(CS_EXTRA.find((x) => x[0] === code)?.[1] || [])];
    return rows.filter((t) => !have.has(t.id));
  };
  const tracks = TRACKS.filter((t) => t.id === only).map((t) => ({
    ...t,
    cards: (t.id === 'cp' ? [...t.subjects, ...extra].filter(([code]) => by.has(code)) : t.subjects)
  }));
  const sum = (fn) => tracks[0].cards.reduce((n, [code]) => n + fn(code), 0);
  const picked = (state.learnCatalogFamily ||= {});

  const writtenTopics = sum((c) => by.get(c)?.topics.length || 0);
  const onTheWay = sum((c) => planned(c).length);

  const card = (track, [code, fam, blurb]) => {
    const g = by.get(code) || none;
    const pct = g.sections ? Math.round((g.read / g.sections) * 100) : 0;
    const left = planned(code).length;
    const total = g.topics.length + left;
    const count = track.id === 'cs' && left > 0
      ? `${g.topics.length} of ${total} written`
      : (g.topics.length ? `${many(g.topics.length, 'topic')} · ${span(g.lo, g.hi)}` : '0 topics');
    return `<button type="button" class="cat-card${g.topics.length ? '' : ' is-planned'}" data-subject="${esc(code)}" data-family="${fam}" ${picked[track.id] && picked[track.id] !== fam ? 'hidden' : ''}>
      <span class="cat-stage">${art(code, 'cg')}</span>
      <span class="cat-body">
        <span class="cat-kicker">${esc(track.families.find((x) => x.id === fam).name)}</span>
        <span class="cat-name">${esc(nameOf(code))}</span>
        <span class="cat-blurb">${esc(blurb)}</span>
        <span class="cat-foot"><span>${count}</span><span>${g.topics.length ? `${pct}% read` : 'coming'}</span></span>
        <progress class="cat-progress" value="${pct}" max="100" aria-label="${pct}% read"></progress>
      </span>
    </button>`;
  };

  box.innerHTML = `${only === 'cs' ? `
    <div class="cat-head">
      <div>
        <h1 class="cat-title">The Catalog</h1>
        <p class="cat-sub">${tracks[0].cards.length} subjects · ${many(writtenTopics, 'topic')}${onTheWay ? ` · ${onTheWay} on the way` : ''}</p>
      </div>
    </div>` : ''}
    ${tracks.map((t) => `
      <section class="cat-track" data-track="${t.id}">
        <div class="cat-track-head">
          <h2 class="cat-track-name">${t.name}</h2>
          <div class="cat-families" role="group" aria-label="Filter ${t.name} subjects">
            ${[{ id: '', name: 'All' }, ...t.families].map((fam) => `<button type="button" class="cat-chip" data-pick="${fam.id}" aria-pressed="${(picked[t.id] || '') === fam.id}">${fam.name}</button>`).join('')}
          </div>
        </div>
        <div class="cat-grid">${t.cards.map((c) => card(t, c)).join('')}</div>
      </section>`).join('')}`;

  box.querySelectorAll('.cat-track').forEach((sec) => {
    sec.querySelectorAll('.cat-chip').forEach((chip) => {
      chip.onclick = () => {
        picked[sec.dataset.track] = chip.dataset.pick;
        sec.querySelectorAll('.cat-chip').forEach((c) => c.setAttribute('aria-pressed', String(c === chip)));
        sec.querySelectorAll('.cat-card').forEach((c) => { c.hidden = Boolean(chip.dataset.pick) && c.dataset.family !== chip.dataset.pick; });
      };
    });
  });

  // One subject: its topics by level, whatever the reading-level setting hides elsewhere.
  const openSubject = (code, from) => {
    const track = trackOf(code);
    const [, fam, blurb] = tracks.find((t) => t.id === track.id).cards.find((x) => x[0] === code);
    const g = by.get(code) || none;
    const levels = [...new Set(g.topics.map((t) => t.levelMin))].sort((a, b) => a - b);
    const later = planned(code);
    const dialog = document.createElement('dialog');
    dialog.className = 'cat-dialog';
    dialog.dataset.family = fam;
    dialog.setAttribute('aria-labelledby', 'cat-dialog-title');
    dialog.innerHTML = `
      <div class="cat-banner">
        <div class="cat-banner-copy">
          <div class="cat-kicker">${esc(track.families.find((x) => x.id === fam).name)}</div>
          <h2 id="cat-dialog-title">${esc(nameOf(code))}</h2>
          <p>${esc(blurb)}</p>
          <p class="cat-banner-facts">${g.topics.length ? `${many(g.topics.length, 'topic')} · ${many(g.sections, 'section')} · ${span(g.lo, g.hi)} · ${g.read} read` : 'Not written yet'}${later.length ? ` · ${later.length} to come` : ''}</p>
        </div>
        <div class="cat-banner-art">${art(code, 'cgd')}</div>
        <button type="button" class="btn btn-sm cat-close">Close</button>
      </div>
      <div class="cat-list">
        ${levels.map((lv) => `
          <section class="cat-level">
            <h3>Level ${lv}${lv === userLevel ? ' <span class="cat-here">your level</span>' : ''}</h3>
            <div class="cat-topics">
              ${g.topics.filter((t) => t.levelMin === lv).map((t) => `
                <button type="button" class="cat-topic" data-topic="${esc(t.id)}">
                  <span class="cat-topic-top"><span class="cat-id">${esc(t.id)}</span><span>${t.hard ? 'Hard · ' : ''}${t.minutes}m${t.readPct ? ` · ${t.readPct}% read` : ''}</span></span>
                  <span class="cat-topic-name">${esc(t.title)}</span>
                  <span class="cat-topic-line">${esc(t.summaryLine)}</span>
                </button>`).join('')}
            </div>
          </section>`).join('')}
        ${later.length ? `
          <section class="cat-level">
            <h3>Still to be written</h3>
            <ul class="cat-later">${later.map((t) => `<li><span class="cat-id">${esc(t.id)}</span>${esc(t.title)}</li>`).join('')}</ul>
          </section>` : ''}
      </div>`;
    let closedByPop = false;
    let openedTopic = false;
    const onPop = () => {
      if (dialog.open && history.state?.summitDialog !== 'cat-dialog') {
        closedByPop = true;
        dialog.close();
      }
    };
    window.addEventListener('popstate', onPop);
    dialog.querySelector('.cat-close').onclick = () => dialog.close();
    dialog.onclick = (e) => { if (e.target === dialog) dialog.close(); };
    dialog.onclose = () => {
      window.removeEventListener('popstate', onPop);
      dialog.remove();
      from?.focus({ preventScroll: true });
      if (!closedByPop && !openedTopic && history.state?.summitDialog === 'cat-dialog') {
        history.back();
      }
    };
    dialog.querySelectorAll('[data-topic]').forEach((b) => {
      b.onclick = () => {
        openedTopic = true;
        dialog.close();
        navigate('learn-article', { learnArticleId: b.dataset.topic, learnSectionId: null, replaceHistory: true });
      };
    });
    document.body.append(dialog);
    history.pushState({ summitDialog: 'cat-dialog', subject: code, summitIdx: (history.state?.summitIdx ?? 0) + 1 }, '');
    dialog.showModal();
    dialog.scrollTop = 0;
  };
  box.querySelectorAll('[data-subject]').forEach((c) => { c.onclick = () => openSubject(c.dataset.subject, c); });
}

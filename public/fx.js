/* ==========================================================================
   SUMMIT 2.0 — MIDNIGHT AMBER MOTION ENGINE (fx.js)
   Zero-dependency, CSP-safe (script-src 'self'), 100% offline.
   · Ambient WebGL eclipse atmosphere (domain-warped aurora + star dust + cursor light)
   · 3D topographic summit point-cloud in the Ladder hero with the live ascent path
   · Pointer rim-glow + micro-tilt, button ripples, sliding nav/tab indicators
   · View entrance choreography, number count-ups, completion spark bursts
   Everything honours html.reduced-motion (Settings → Reduced motion).
   ========================================================================== */

const html = document.documentElement;
const reduced = () => html.classList.contains('reduced-motion') || matchMedia('(prefers-reduced-motion: reduce)').matches;
const clamp = (v, a, b) => Math.min(b, Math.max(a, v));
const lerp = (a, b, t) => a + (b - a) * t;

const pointer = { x: 0.5, y: 0.5, sx: 0.5, sy: 0.5, active: false };
addEventListener('pointermove', (e) => {
  pointer.x = e.clientX / innerWidth;
  pointer.y = 1 - e.clientY / innerHeight;
  pointer.active = true;
}, { passive: true });

/* --------------------------------------------------------------------------
   WebGL helpers
   -------------------------------------------------------------------------- */
function compile(gl, type, src) {
  const s = gl.createShader(type);
  gl.shaderSource(s, src);
  gl.compileShader(s);
  if (!gl.getShaderParameter(s, gl.COMPILE_STATUS)) {
    console.warn('[fx] shader:', gl.getShaderInfoLog(s));
    return null;
  }
  return s;
}
function program(gl, vs, fs) {
  const v = compile(gl, gl.VERTEX_SHADER, vs);
  const f = compile(gl, gl.FRAGMENT_SHADER, fs);
  if (!v || !f) return null;
  const p = gl.createProgram();
  gl.attachShader(p, v);
  gl.attachShader(p, f);
  gl.linkProgram(p);
  if (!gl.getProgramParameter(p, gl.LINK_STATUS)) {
    console.warn('[fx] link:', gl.getProgramInfoLog(p));
    return null;
  }
  return p;
}

/* --------------------------------------------------------------------------
   1. AMBIENT ECLIPSE ATMOSPHERE (full-screen fragment shader)
   -------------------------------------------------------------------------- */
const AMBIENT_FS = `
precision highp float;
uniform vec2 uRes;
uniform float uTime;
uniform vec2 uMouse;
uniform float uScroll;

float hash(vec2 p) { p = fract(p * vec2(123.34, 456.21)); p += dot(p, p + 45.32); return fract(p.x * p.y); }
float noise(vec2 p) {
  vec2 i = floor(p), f = fract(p);
  vec2 u = f * f * (3.0 - 2.0 * f);
  return mix(mix(hash(i), hash(i + vec2(1.0, 0.0)), u.x), mix(hash(i + vec2(0.0, 1.0)), hash(i + vec2(1.0, 1.0)), u.x), u.y);
}
float fbm(vec2 p) {
  float v = 0.0, a = 0.5;
  mat2 r = mat2(0.8, 0.6, -0.6, 0.8);
  for (int i = 0; i < 5; i++) { v += a * noise(p); p = r * p * 2.03 + 11.7; a *= 0.5; }
  return v;
}
float stars(vec2 p, float scale, float seed, float density) {
  vec2 g = p * scale;
  vec2 id = floor(g);
  vec2 f = fract(g) - 0.5;
  float h = hash(id + seed);
  if (h < density) return 0.0;
  vec2 off = vec2(hash(id + seed + 1.31), hash(id + seed + 7.17)) - 0.5;
  float d = length(f - off * 0.7);
  float tw = 0.55 + 0.45 * sin(uTime * (0.6 + h * 2.4) + h * 61.0);
  return smoothstep(0.11, 0.0, d) * tw * (h - density) / (1.0 - density);
}

void main() {
  vec2 uv = gl_FragCoord.xy / uRes;
  float asp = uRes.x / uRes.y;
  vec2 p = vec2(uv.x * asp, uv.y);
  float t = uTime * 0.028;

  // Domain-warped molten aurora
  vec2 q = vec2(fbm(p * 1.3 + vec2(0.0, t)), fbm(p * 1.3 + vec2(5.2, -t)));
  vec2 r = vec2(fbm(p * 1.6 + 3.0 * q + vec2(1.7, 9.2) + t * 0.7), fbm(p * 1.6 + 3.0 * q + vec2(8.3, 2.8) - t * 0.6));
  float f = fbm(p * 1.15 + 2.6 * r);

  vec3 col = vec3(0.0118, 0.0196, 0.0314);        // #030508 obsidian void
  vec3 navyC = vec3(0.106, 0.396, 0.600);         // #1b6599 midnight navy glow
  vec3 ambC  = vec3(0.886, 0.424, 0.094);         // molten amber
  vec3 champ = vec3(0.949, 0.875, 0.769);         // #f2dfc4 champagne

  // Breathing eclipse auras (match the original fixed gradients, now alive)
  vec2 cN = vec2(0.93 * asp + 0.06 * sin(t * 3.1), 0.95 + 0.05 * cos(t * 2.3));
  float dN = length((p - cN) * vec2(0.78, 1.0));
  float navy = smoothstep(1.12, 0.0, dN);
  vec2 cA = vec2(0.13 * asp + 0.06 * cos(t * 2.6), 0.03 + 0.05 * sin(t * 3.3));
  float dA = length((p - cA) * vec2(0.84, 1.0));
  float amb = smoothstep(1.0, 0.0, dA);

  col += navyC * navy * navy * (0.26 + 0.42 * f);
  col += ambC * amb * amb * (0.17 + 0.40 * f);
  // Thin luminous filaments drifting through the void
  float fil = pow(smoothstep(0.45, 0.95, f), 2.2);
  col += mix(navyC, ambC, clamp(uv.x * 0.35 + r.x * 0.7 - 0.15, 0.0, 1.0)) * fil * 0.11;

  // Warm cursor lantern
  vec2 m = vec2(uMouse.x * asp, uMouse.y);
  float dm = length(p - m);
  col += vec3(0.95, 0.60, 0.30) * exp(-dm * dm * 7.0) * 0.040;
  col += navyC * exp(-dm * dm * 1.6) * 0.022;

  // Parallax star dust (three depths)
  vec2 par = (uMouse - 0.5) * 0.02;
  float s = 0.0;
  s += stars(p + par * 0.4 + vec2(0.0, uScroll * 0.00004), 70.0, 1.0, 0.955) * 0.55;
  s += stars(p + par * 1.0 + vec2(0.0, uScroll * 0.00010), 38.0, 9.0, 0.965) * 0.75;
  s += stars(p + par * 1.8 + vec2(0.0, uScroll * 0.00018), 19.0, 23.0, 0.975) * 1.0;
  col += mix(champ, vec3(0.70, 0.84, 1.0), hash(floor(p * 40.0))) * s * 0.42;

  // Cinematic vignette
  vec2 vc = uv - 0.5;
  col *= 1.0 - 0.42 * dot(vc, vc) * 1.6;
  gl_FragColor = vec4(col, 1.0);
}`;

const QUAD_VS = `attribute vec2 aPos; void main() { gl_Position = vec4(aPos, 0.0, 1.0); }`;

function initAmbient() {
  const canvas = document.createElement('canvas');
  canvas.id = 'fx-ambient';
  canvas.setAttribute('aria-hidden', 'true');
  const gl = canvas.getContext('webgl', { antialias: false, alpha: false, powerPreference: 'low-power', preserveDrawingBuffer: false });
  if (!gl) return;
  const prog = program(gl, QUAD_VS, AMBIENT_FS);
  if (!prog) return;
  document.body.prepend(canvas);
  html.classList.add('fx-gl');

  const buf = gl.createBuffer();
  gl.bindBuffer(gl.ARRAY_BUFFER, buf);
  gl.bufferData(gl.ARRAY_BUFFER, new Float32Array([-1, -1, 1, -1, -1, 1, 1, 1]), gl.STATIC_DRAW);
  gl.useProgram(prog);
  const aPos = gl.getAttribLocation(prog, 'aPos');
  gl.enableVertexAttribArray(aPos);
  gl.vertexAttribPointer(aPos, 2, gl.FLOAT, false, 0, 0);
  const U = {
    res: gl.getUniformLocation(prog, 'uRes'),
    time: gl.getUniformLocation(prog, 'uTime'),
    mouse: gl.getUniformLocation(prog, 'uMouse'),
    scroll: gl.getUniformLocation(prog, 'uScroll')
  };

  const SCALE = 0.5; // soft field → half resolution is invisible & cheap
  const resize = () => {
    canvas.width = Math.max(2, Math.round(innerWidth * SCALE));
    canvas.height = Math.max(2, Math.round(innerHeight * SCALE));
    gl.viewport(0, 0, canvas.width, canvas.height);
    if (reduced()) draw(performance.now());
  };
  const t0 = performance.now() - 40000 * Math.random();
  let last = 0;
  let lost = false;
  const draw = (now) => {
    pointer.sx = lerp(pointer.sx, pointer.x, 0.045);
    pointer.sy = lerp(pointer.sy, pointer.y, 0.045);
    gl.uniform2f(U.res, canvas.width, canvas.height);
    gl.uniform1f(U.time, (now - t0) / 1000);
    gl.uniform2f(U.mouse, pointer.sx, pointer.sy);
    gl.uniform1f(U.scroll, scrollY);
    gl.drawArrays(gl.TRIANGLE_STRIP, 0, 4);
  };
  const loop = (now) => {
    requestAnimationFrame(loop);
    if (lost || document.hidden) return;
    if (reduced()) { if (!canvas.dataset.still) { draw(now); canvas.dataset.still = '1'; } return; }
    delete canvas.dataset.still;
    if (now - last < 33) return; // ~30 fps is plenty for a slow aurora
    last = now;
    draw(now);
  };
  canvas.addEventListener('webglcontextlost', (e) => { e.preventDefault(); lost = true; html.classList.remove('fx-gl'); });
  addEventListener('resize', resize);
  resize();
  requestAnimationFrame(loop);
}

/* --------------------------------------------------------------------------
   2. 3D TOPOGRAPHIC SUMMIT (Ladder hero) — point-cloud mountain + ascent path
   -------------------------------------------------------------------------- */
const SUMMIT_VS = `
attribute vec3 aPos;
attribute float aKind;   // 0 terrain · 1 path · 2 phase marker · 3 climber · 4 summit beacon
attribute float aT;      // terrain: edge fade · path/marker: ascent parameter 0..1
uniform mat4 uMVP;
uniform float uTime;
uniform float uProgress;
uniform float uPx;
uniform float uIntro;
varying vec4 vCol;
varying float vKind;

void main() {
  vec3 pos = aPos;
  float intro = clamp(uIntro, 0.0, 1.0);
  vec4 clip = uMVP * vec4(pos.x, pos.y * intro, pos.z, 1.0);
  gl_Position = clip;
  float depth = clamp(2.8 / clip.w, 0.4, 2.2);
  vKind = aKind;

  vec3 navy = vec3(0.106, 0.396, 0.600);
  vec3 cer  = vec3(0.310, 0.631, 0.839);
  vec3 amb  = vec3(0.918, 0.533, 0.204);
  vec3 ambB = vec3(0.969, 0.698, 0.404);
  vec3 champ= vec3(0.949, 0.875, 0.769);

  if (aKind < 0.5) {
    float h = clamp(pos.y, 0.0, 1.0);
    vec3 c = mix(navy * 0.75, cer, smoothstep(0.0, 0.32, h));
    c = mix(c, amb, smoothstep(0.30, 0.66, h));
    c = mix(c, champ, smoothstep(0.66, 0.98, h));
    // topographic contour lines
    float band = abs(fract(h * 13.0 - uTime * 0.04) - 0.5);
    float contour = smoothstep(0.40, 0.5, band);
    // scanning light sweeping up the slope
    float scan = exp(-pow((h - fract(uTime * 0.07) * 1.25 + 0.1) * 9.0, 2.0));
    float a = aT * (0.22 + 0.55 * contour + 0.35 * h) + scan * 0.35 * aT;
    vCol = vec4(c * (0.9 + scan * 0.8), a);
    gl_PointSize = (1.15 + h * 1.1 + contour * 0.9) * uPx * depth;
  } else if (aKind < 1.5) {
    float reached = step(aT, uProgress);
    float pulse = exp(-pow((aT - fract(uTime * 0.18) * max(uProgress, 0.02)) * 38.0, 2.0)) * reached;
    float dash = step(0.45, fract(aT * 140.0 - uTime * 0.6));
    vec3 c = mix(champ * 0.9, ambB, reached);
    float a = mix(0.42 * dash, 0.95, reached) + pulse;
    vCol = vec4(c + pulse * champ * 0.6, a);
    gl_PointSize = mix(2.0, 2.8, reached) * uPx * depth + pulse * 3.0 * uPx;
  } else if (aKind < 2.5) {
    float reached = step(aT, uProgress + 0.0005);
    float tw = 0.75 + 0.25 * sin(uTime * 2.2 + aT * 30.0);
    vCol = vec4(mix(champ * 0.8, ambB, reached), (0.55 + 0.45 * reached) * tw);
    gl_PointSize = (6.5 + reached * 2.5) * uPx * depth;
  } else if (aKind < 3.5) {
    float beat = 0.5 + 0.5 * sin(uTime * 3.2);
    vCol = vec4(mix(ambB, champ, beat * 0.5), 1.0);
    gl_PointSize = (15.0 + beat * 7.0) * uPx * depth;
  } else {
    float beat = 0.5 + 0.5 * sin(uTime * 1.4);
    vCol = vec4(champ, 0.55 + 0.35 * beat);
    gl_PointSize = (22.0 + beat * 10.0) * uPx * depth;
  }
}`;

const SUMMIT_FS = `
precision mediump float;
varying vec4 vCol;
varying float vKind;
void main() {
  vec2 c = gl_PointCoord - 0.5;
  float d = length(c) * 2.0;
  if (d > 1.0) discard;
  float a;
  if (vKind < 1.5) {
    a = smoothstep(1.0, 0.25, d);
  } else if (vKind < 2.5) {
    float ring = smoothstep(0.16, 0.0, abs(d - 0.72));
    a = ring + smoothstep(0.38, 0.0, d);
  } else if (vKind < 3.5) {
    float core = smoothstep(0.32, 0.0, d);
    float halo = pow(1.0 - d, 2.4) * 0.65;
    float ring = smoothstep(0.08, 0.0, abs(d - 0.62)) * 0.8;
    a = core + halo + ring;
  } else {
    a = pow(1.0 - d, 3.0) * 0.9 + smoothstep(0.18, 0.0, d);
  }
  gl_FragColor = vec4(vCol.rgb, vCol.a * a);
}`;

// Deterministic value-noise for the terrain (JS side)
function makeNoise(seed = 7) {
  const perm = new Uint8Array(512);
  let s = seed;
  const rnd = () => { s = (s * 16807) % 2147483647; return s / 2147483647; };
  const p = Array.from({ length: 256 }, (_, i) => i);
  for (let i = 255; i > 0; i--) { const j = Math.floor(rnd() * (i + 1)); [p[i], p[j]] = [p[j], p[i]]; }
  for (let i = 0; i < 512; i++) perm[i] = p[i & 255];
  const val = Float32Array.from({ length: 256 }, () => rnd() * 2 - 1);
  const fade = (t) => t * t * (3 - 2 * t);
  const n2 = (x, y) => {
    const xi = Math.floor(x), yi = Math.floor(y);
    const xf = x - xi, yf = y - yi;
    const a = val[perm[(xi & 255) + perm[yi & 255]]];
    const b = val[perm[((xi + 1) & 255) + perm[yi & 255]]];
    const c = val[perm[(xi & 255) + perm[(yi + 1) & 255]]];
    const d = val[perm[((xi + 1) & 255) + perm[(yi + 1) & 255]]];
    const u = fade(xf), v = fade(yf);
    return lerp(lerp(a, b, u), lerp(c, d, u), v);
  };
  return (x, y) => {
    let v = 0, amp = 0.5, f = 1;
    for (let i = 0; i < 5; i++) { v += amp * (1 - Math.abs(n2(x * f, y * f))); f *= 2.07; amp *= 0.5; }
    return v; // ridged, ~0..1
  };
}
const ridged = makeNoise(11);
function heightAt(x, z) {
  const r = Math.hypot(x, z);
  let h = 0.98 * Math.exp(-r * 2.35);                                   // main cone
  h += 0.30 * Math.exp(-((x - 0.62) ** 2 + (z + 0.30) ** 2) * 9);       // shoulder peak
  h += 0.22 * Math.exp(-((x + 0.48) ** 2 + (z - 0.52) ** 2) * 10);      // western spur
  h += 0.16 * Math.exp(-((x + 0.70) ** 2 + (z + 0.55) ** 2) * 12);
  h += 0.16 * (ridged(x * 2.6 + 3, z * 2.6 + 1) - 0.55) * (0.35 + h);  // ridges & couloirs
  return Math.max(0, h);
}

// Minimal mat4 (column-major)
function perspective(fovy, aspect, near, far) {
  const f = 1 / Math.tan(fovy / 2), nf = 1 / (near - far);
  return [f / aspect, 0, 0, 0, 0, f, 0, 0, 0, 0, (far + near) * nf, -1, 0, 0, 2 * far * near * nf, 0];
}
function lookAt(e, c, up) {
  let zx = e[0] - c[0], zy = e[1] - c[1], zz = e[2] - c[2];
  let l = Math.hypot(zx, zy, zz); zx /= l; zy /= l; zz /= l;
  let xx = up[1] * zz - up[2] * zy, xy = up[2] * zx - up[0] * zz, xz = up[0] * zy - up[1] * zx;
  l = Math.hypot(xx, xy, xz); xx /= l; xy /= l; xz /= l;
  const yx = zy * xz - zz * xy, yy = zz * xx - zx * xz, yz = zx * xy - zy * xx;
  return [xx, yx, zx, 0, xy, yy, zy, 0, xz, yz, zz, 0,
    -(xx * e[0] + xy * e[1] + xz * e[2]), -(yx * e[0] + yy * e[1] + yz * e[2]), -(zx * e[0] + zy * e[1] + zz * e[2]), 1];
}
function mul(a, b) {
  const o = new Array(16);
  for (let i = 0; i < 4; i++) for (let j = 0; j < 4; j++) {
    o[j * 4 + i] = a[i] * b[j * 4] + a[4 + i] * b[j * 4 + 1] + a[8 + i] * b[j * 4 + 2] + a[12 + i] * b[j * 4 + 3];
  }
  return o;
}

const summit = {
  canvas: null, gl: null, prog: null, count: 0, U: null,
  host: null, ro: null, visible: true,
  progress: 0, target: 0, intro: 0, introStart: 0,
  markers: []
};

function buildSummitGeometry(phaseFractions) {
  const pos = [], kind = [], tt = [];
  const N = 150, EXT = 1.3;
  for (let i = 0; i < N; i++) {
    for (let j = 0; j < N; j++) {
      const x = (i / (N - 1)) * 2 * EXT - EXT;
      const z = (j / (N - 1)) * 2 * EXT - EXT;
      const r = Math.hypot(x, z);
      if (r > EXT) continue;
      const h = heightAt(x, z);
      const fade = 1 - clamp((r - 0.72) / (EXT - 0.72), 0, 1);
      pos.push(x, h, z); kind.push(0); tt.push(fade * fade);
    }
  }
  // Spiral ascent path from base camp to the summit
  const pathPoint = (t) => {
    const ang = -2.1 + t * Math.PI * 2 * 2.15;
    const rad = 1.02 * Math.pow(1 - t, 0.95);
    const x = Math.cos(ang) * rad, z = Math.sin(ang) * rad;
    return [x, heightAt(x, z) + 0.022 + t * 0.01, z];
  };
  const P = 900;
  for (let k = 0; k <= P; k++) {
    const t = k / P;
    pos.push(...pathPoint(t)); kind.push(1); tt.push(t);
  }
  for (const f of phaseFractions) { pos.push(...pathPoint(f)); kind.push(2); tt.push(f); }
  const top = pathPoint(1);
  pos.push(top[0], top[1] + 0.06, top[2]); kind.push(4); tt.push(1);
  // climber slot (position updated per frame through a dedicated buffer region)
  pos.push(...pathPoint(0)); kind.push(3); tt.push(0);
  return { pos: new Float32Array(pos), kind: new Float32Array(kind), tt: new Float32Array(tt), pathPoint };
}

function initSummit() {
  const canvas = document.createElement('canvas');
  canvas.className = 'fx-summit';
  canvas.setAttribute('aria-hidden', 'true');
  const gl = canvas.getContext('webgl', { antialias: true, alpha: true, premultipliedAlpha: true, powerPreference: 'low-power' });
  if (!gl) return false;
  const prog = program(gl, SUMMIT_VS, SUMMIT_FS);
  if (!prog) return false;
  summit.canvas = canvas; summit.gl = gl; summit.prog = prog;
  summit.U = {
    mvp: gl.getUniformLocation(prog, 'uMVP'),
    time: gl.getUniformLocation(prog, 'uTime'),
    progress: gl.getUniformLocation(prog, 'uProgress'),
    px: gl.getUniformLocation(prog, 'uPx'),
    intro: gl.getUniformLocation(prog, 'uIntro')
  };
  summit.A = {
    pos: gl.getAttribLocation(prog, 'aPos'),
    kind: gl.getAttribLocation(prog, 'aKind'),
    t: gl.getAttribLocation(prog, 'aT')
  };
  summit.buffers = { pos: gl.createBuffer(), kind: gl.createBuffer(), t: gl.createBuffer() };
  canvas.addEventListener('webglcontextlost', (e) => { e.preventDefault(); summit.gl = null; canvas.remove(); });
  summit.ro = new ResizeObserver(() => sizeSummit());
  summit.io = new IntersectionObserver((entries) => { summit.visible = entries.some((en) => en.isIntersecting); });
  requestAnimationFrame(summitLoop);
  return true;
}

function uploadSummit(fracs) {
  const key = fracs.join(',');
  if (summit.geomKey === key) return;
  const gl = summit.gl;
  const g = buildSummitGeometry(fracs);
  summit.geomKey = key;
  summit.pathPoint = g.pathPoint;
  summit.count = g.kind.length;
  summit.climberIndex = g.kind.length - 1;
  summit.posData = g.pos;
  gl.bindBuffer(gl.ARRAY_BUFFER, summit.buffers.pos); gl.bufferData(gl.ARRAY_BUFFER, g.pos, gl.DYNAMIC_DRAW);
  gl.bindBuffer(gl.ARRAY_BUFFER, summit.buffers.kind); gl.bufferData(gl.ARRAY_BUFFER, g.kind, gl.STATIC_DRAW);
  gl.bindBuffer(gl.ARRAY_BUFFER, summit.buffers.t); gl.bufferData(gl.ARRAY_BUFFER, g.tt, gl.DYNAMIC_DRAW);
}

function sizeSummit() {
  const { canvas, gl } = summit;
  if (!canvas || !gl || !canvas.isConnected) return;
  const r = canvas.getBoundingClientRect();
  const dpr = Math.min(devicePixelRatio || 1, 1.75);
  canvas.width = Math.max(2, Math.round(r.width * dpr));
  canvas.height = Math.max(2, Math.round(r.height * dpr));
  summit.dpr = dpr;
  gl.viewport(0, 0, canvas.width, canvas.height);
  summit.still = false;
}

function mountSummit(hero) {
  if (!summit.gl && !summit.canvas && !initSummit()) return;
  if (!summit.gl) return;
  const total = Number(hero.dataset.totalDays) || 1;
  const cur = Number(hero.dataset.currentDay) || 1;
  const starts = String(hero.dataset.phaseStarts || '').split(',').map(Number).filter((n) => n > 0);
  const fracs = (starts.length ? starts : [1]).map((d) => clamp((d - 1) / Math.max(1, total - 1), 0, 1));
  uploadSummit(fracs);
  summit.target = clamp((cur - 1) / Math.max(1, total - 1), 0, 1);
  if (summit.host !== hero) {
    if (summit.host) { summit.ro.unobserve(summit.host); summit.io.unobserve(summit.host); }
    const first = !summit.host;
    summit.host = hero;
    hero.prepend(summit.canvas);
    summit.ro.observe(hero);
    summit.io.observe(hero);
    if (first) { summit.introStart = performance.now(); summit.progress = 0; }
  } else if (!hero.contains(summit.canvas)) {
    hero.prepend(summit.canvas);
  }
  sizeSummit();
}

function summitLoop(now) {
  requestAnimationFrame(summitLoop);
  const { gl, canvas } = summit;
  if (!gl || !canvas || !canvas.isConnected || !summit.visible || document.hidden) return;
  const still = reduced();
  if (still && summit.still) return;
  summit.still = still;

  const t = now / 1000;
  const introT = still ? 1 : clamp((now - summit.introStart) / 2200, 0, 1);
  const intro = 1 - Math.pow(1 - introT, 4);
  summit.progress = still ? summit.target : lerp(summit.progress, summit.target, introT < 1 ? 0.02 : 0.045);

  // Move the climber along the ascent path
  if (summit.pathPoint) {
    const p = summit.pathPoint(summit.progress);
    const off = summit.climberIndex * 3;
    summit.posData[off] = p[0]; summit.posData[off + 1] = p[1] + 0.03; summit.posData[off + 2] = p[2];
    gl.bindBuffer(gl.ARRAY_BUFFER, summit.buffers.pos);
    gl.bufferSubData(gl.ARRAY_BUFFER, off * 4, summit.posData.subarray(off, off + 3));
  }

  const aspect = canvas.width / canvas.height;
  const mx = (pointer.sx - 0.5), my = (pointer.sy - 0.5);
  const ang = (still ? 0.6 : t * 0.055 + 0.6) + mx * 0.45;
  const dist = 2.45;
  const eye = [Math.sin(ang) * dist, 1.0 + my * 0.3, Math.cos(ang) * dist];
  const proj = perspective(0.66, aspect, 0.1, 20);
  const view = lookAt(eye, [0.05, 0.47, 0], [0, 1, 0]);
  const mvp = mul(proj, view);

  gl.clearColor(0, 0, 0, 0);
  gl.clear(gl.COLOR_BUFFER_BIT);
  gl.enable(gl.BLEND);
  gl.blendFuncSeparate(gl.SRC_ALPHA, gl.ONE, gl.ONE, gl.ONE_MINUS_SRC_ALPHA);
  gl.useProgram(summit.prog);
  gl.uniformMatrix4fv(summit.U.mvp, false, new Float32Array(mvp));
  gl.uniform1f(summit.U.time, still ? 0 : t);
  gl.uniform1f(summit.U.progress, summit.progress);
  gl.uniform1f(summit.U.px, summit.dpr || 1);
  gl.uniform1f(summit.U.intro, intro);
  const bind = (buf, loc, size) => {
    gl.bindBuffer(gl.ARRAY_BUFFER, buf);
    gl.enableVertexAttribArray(loc);
    gl.vertexAttribPointer(loc, size, gl.FLOAT, false, 0, 0);
  };
  bind(summit.buffers.pos, summit.A.pos, 3);
  bind(summit.buffers.kind, summit.A.kind, 1);
  bind(summit.buffers.t, summit.A.t, 1);
  gl.drawArrays(gl.POINTS, 0, summit.count);
}

/* --------------------------------------------------------------------------
   3. SPARK BURST (completion celebrations) — 2D canvas overlay
   -------------------------------------------------------------------------- */
const burst = { canvas: null, ctx: null, parts: [], rings: [], running: false };
function initBurst() {
  const c = document.createElement('canvas');
  c.id = 'fx-burst';
  c.setAttribute('aria-hidden', 'true');
  document.body.appendChild(c);
  burst.canvas = c;
  burst.ctx = c.getContext('2d');
  const resize = () => {
    const dpr = Math.min(devicePixelRatio || 1, 2);
    c.width = innerWidth * dpr; c.height = innerHeight * dpr;
    burst.ctx.setTransform(dpr, 0, 0, dpr, 0, 0);
  };
  addEventListener('resize', resize);
  resize();
}
const SPARK_COLORS = ['#f2dfc4', '#f7b267', '#ea8834', '#ffd9a8', '#4fa1d6'];
function sparkBurst(x, y, power = 1) {
  if (reduced() || !burst.ctx) return;
  const n = Math.round(46 * power);
  for (let i = 0; i < n; i++) {
    const a = Math.random() * Math.PI * 2;
    const v = (2.2 + Math.random() * 5.2) * (0.7 + power * 0.3);
    burst.parts.push({
      x, y, vx: Math.cos(a) * v, vy: Math.sin(a) * v - 2.2,
      life: 1, decay: 0.012 + Math.random() * 0.018,
      size: 1 + Math.random() * 2.4,
      color: SPARK_COLORS[(Math.random() * (Math.random() < 0.85 ? 4 : 5)) | 0],
      trail: Math.random() < 0.5
    });
  }
  burst.rings.push({ x, y, r: 4, life: 1 });
  if (power > 1.2) burst.rings.push({ x, y, r: 2, life: 1.25 });
  if (!burst.running) { burst.running = true; requestAnimationFrame(burstLoop); }
}
function burstLoop() {
  const { ctx, canvas } = burst;
  ctx.clearRect(0, 0, canvas.width, canvas.height);
  ctx.globalCompositeOperation = 'lighter';
  for (const r of burst.rings) {
    r.r += 5.5 * r.life + 1.2; r.life -= 0.028;
    if (r.life <= 0) continue;
    ctx.beginPath();
    ctx.arc(r.x, r.y, r.r, 0, Math.PI * 2);
    ctx.strokeStyle = `rgba(247,178,103,${Math.min(1, r.life) * 0.55})`;
    ctx.lineWidth = 1.5 + r.life * 2;
    ctx.stroke();
  }
  for (const p of burst.parts) {
    p.vx *= 0.965; p.vy = p.vy * 0.965 + 0.16;
    const px = p.x, py = p.y;
    p.x += p.vx; p.y += p.vy; p.life -= p.decay;
    if (p.life <= 0) continue;
    ctx.globalAlpha = Math.max(0, p.life);
    if (p.trail) {
      ctx.strokeStyle = p.color; ctx.lineWidth = p.size * 0.8;
      ctx.beginPath(); ctx.moveTo(px - p.vx * 1.5, py - p.vy * 1.5); ctx.lineTo(p.x, p.y); ctx.stroke();
    } else {
      ctx.fillStyle = p.color;
      ctx.beginPath(); ctx.arc(p.x, p.y, p.size * p.life + 0.3, 0, Math.PI * 2); ctx.fill();
    }
  }
  ctx.globalAlpha = 1;
  burst.parts = burst.parts.filter((p) => p.life > 0);
  burst.rings = burst.rings.filter((r) => r.life > 0);
  if (burst.parts.length || burst.rings.length) requestAnimationFrame(burstLoop);
  else { burst.running = false; ctx.clearRect(0, 0, canvas.width, canvas.height); }
}

/* --------------------------------------------------------------------------
   4. POINTER RIM-GLOW, MICRO-TILT & BUTTON RIPPLES
   -------------------------------------------------------------------------- */
const GLOW_SEL = '.card, .kpi, .summit-step, .phase-card, .ladder-rung, .module-tile, .part-card, .snippet-item, .spotlight-rung, .hero-card, .trace-stage, .learn-card';
const TILT_SEL = '.kpi, .summit-step, .module-tile, .learn-card';
let glowRaf = 0, lastEvt = null, tilted = null;
function onPointerMove(e) {
  lastEvt = e;
  if (glowRaf) return;
  glowRaf = requestAnimationFrame(() => {
    glowRaf = 0;
    const ev = lastEvt;
    const target = ev.target instanceof Element ? ev.target : null;
    let el = target?.closest(GLOW_SEL);
    while (el) {
      const r = el.getBoundingClientRect();
      el.style.setProperty('--mx', `${ev.clientX - r.left}px`);
      el.style.setProperty('--my', `${ev.clientY - r.top}px`);
      el = el.parentElement?.closest(GLOW_SEL);
    }
    const t = target?.closest(TILT_SEL);
    if (tilted && tilted !== t) resetTilt(tilted);
    if (t && !reduced()) {
      const r = t.getBoundingClientRect();
      const nx = (ev.clientX - r.left) / r.width - 0.5;
      const ny = (ev.clientY - r.top) / r.height - 0.5;
      t.style.setProperty('--rx', `${(-ny * 5).toFixed(2)}deg`);
      t.style.setProperty('--ry', `${(nx * 6).toFixed(2)}deg`);
      tilted = t;
    }
  });
}
function resetTilt(el) { el.style.setProperty('--rx', '0deg'); el.style.setProperty('--ry', '0deg'); tilted = null; }
document.addEventListener('pointermove', onPointerMove, { passive: true });
document.addEventListener('pointerleave', () => { if (tilted) resetTilt(tilted); });

document.addEventListener('pointerdown', (e) => {
  const btn = e.target instanceof Element ? e.target.closest('.btn, .nav-btn, .prob-chip, .week-pill, .snippet-item, .summit-step, .phase-card') : null;
  if (!btn || btn.disabled || reduced()) return;
  const r = btn.getBoundingClientRect();
  const size = Math.max(r.width, r.height) * 2.2;
  const s = document.createElement('span');
  s.className = 'fx-ripple';
  s.style.width = s.style.height = `${size}px`;
  s.style.left = `${e.clientX - r.left - size / 2}px`;
  s.style.top = `${e.clientY - r.top - size / 2}px`;
  btn.appendChild(s);
  s.addEventListener('animationend', () => s.remove(), { once: true });
  setTimeout(() => s.remove(), 900);
}, { passive: true });

/* --------------------------------------------------------------------------
   5. SLIDING INDICATORS (sidebar nav + segmented ladder tabs)
   -------------------------------------------------------------------------- */
const nav = document.getElementById('primary-nav');
let navInd = null;
function placeNavIndicator(instant = false) {
  if (!nav) return;
  if (!navInd) {
    navInd = document.createElement('div');
    navInd.className = 'nav-indicator';
    navInd.setAttribute('aria-hidden', 'true');
    nav.prepend(navInd);
    nav.classList.add('has-indicator');
    instant = true;
  }
  const active = nav.querySelector('.nav-btn.active');
  if (!active || !active.offsetHeight) { navInd.style.opacity = '0'; return; }
  if (instant) navInd.style.transition = 'none';
  navInd.style.opacity = '1';
  navInd.style.height = `${active.offsetHeight}px`;
  navInd.style.transform = `translateY(${active.offsetTop}px)`;
  if (instant) { navInd.offsetHeight; navInd.style.transition = ''; }
}
if (nav) {
  new MutationObserver(() => placeNavIndicator()).observe(nav, { subtree: true, attributes: true, attributeFilter: ['class'] });
  addEventListener('resize', () => placeNavIndicator(true));
  // Text scaling (Settings) resizes the buttons without a class change or window resize.
  new ResizeObserver(() => placeNavIndicator(true)).observe(nav);
  document.getElementById('btn-toggle-nav')?.addEventListener('click', () => requestAnimationFrame(() => placeNavIndicator(true)));
}

const tabMemory = new Map(); // tablist signature -> last indicator rect
const tabSize = new WeakMap(); // tablist -> last observed size, to skip the initial observer callback
const tabRO = new ResizeObserver((entries) => entries.forEach((en) => {
  const tabs = en.target;
  const size = `${Math.round(en.contentRect.width)}x${Math.round(en.contentRect.height)}`;
  const prev = tabSize.get(tabs);
  tabSize.set(tabs, size);
  if (!prev || prev === size || !tabs.isConnected) return;
  const ind = tabs.querySelector(':scope > .tab-indicator');
  const active = tabs.querySelector('.btn.btn-accent');
  if (!ind || !active) return;
  ind.style.transition = 'none';
  ind.style.width = `${active.offsetWidth}px`; ind.style.height = `${active.offsetHeight}px`;
  ind.style.transform = `translate(${active.offsetLeft}px, ${active.offsetTop}px)`;
  ind.offsetWidth;
  ind.style.transition = '';
}));
function placeTabIndicators(scope) {
  scope.querySelectorAll('.ladder-tabs').forEach((tabs) => {
    if (tabs.querySelector(':scope > .tab-indicator')) return;
    const active = tabs.querySelector('.btn.btn-accent');
    if (!active) return;
    const ind = document.createElement('div');
    ind.className = 'tab-indicator';
    ind.setAttribute('aria-hidden', 'true');
    tabs.prepend(ind);
    tabs.classList.add('has-indicator');
    const sig = [...tabs.querySelectorAll('.btn')].length + ':' + (tabs.getAttribute('role') || '');
    const to = { x: active.offsetLeft, y: active.offsetTop, w: active.offsetWidth, h: active.offsetHeight };
    const from = tabMemory.get(sig);
    const apply = (r) => {
      ind.style.width = `${r.w}px`; ind.style.height = `${r.h}px`;
      ind.style.transform = `translate(${r.x}px, ${r.y}px)`;
    };
    if (from && !reduced() && (from.x !== to.x || from.y !== to.y)) {
      ind.style.transition = 'none';
      apply(from);
      ind.offsetWidth;
      ind.style.transition = '';
      requestAnimationFrame(() => apply(to));
    } else {
      apply(to);
    }
    tabMemory.set(sig, to);
    tabRO.observe(tabs);
  });
}

/* --------------------------------------------------------------------------
   6. VIEW CHOREOGRAPHY — staggered entrances, count-ups, scroll reset
   -------------------------------------------------------------------------- */
const root = document.getElementById('view-root');
const STAGGER_SEL = '.kpi, .summit-step, .phase-card, .ladder-rung, .module-tile, .part-card, .snippet-item, .week-pill';
let lastViewKey = null;
let enterTimer = 0;

function choreograph() {
  if (!root || reduced()) return;
  clearTimeout(enterTimer);
  root.classList.remove('fx-enter');
  void root.offsetWidth;
  [...root.children].forEach((el, i) => el.style.setProperty('--fx-i', String(Math.min(i, 10))));
  const groups = new Map();
  root.querySelectorAll(STAGGER_SEL).forEach((el) => {
    const parent = el.parentElement;
    const n = groups.get(parent) || 0;
    groups.set(parent, n + 1);
    el.style.setProperty('--fx-j', String(Math.min(n, 14)));
    el.classList.add('fx-stagger');
  });
  root.querySelectorAll('tbody').forEach((tb) => {
    [...tb.rows].slice(0, 36).forEach((tr, i) => { tr.style.setProperty('--fx-j', String(i)); tr.classList.add('fx-row'); });
  });
  root.classList.add('fx-enter');
  enterTimer = setTimeout(() => {
    root.classList.remove('fx-enter');
    root.querySelectorAll('.fx-stagger, .fx-row').forEach((el) => el.classList.remove('fx-stagger', 'fx-row'));
  }, 1800);
  countUp(root);
}

const NUM_RE = /\d{1,3}(?:,\d{3})+|\d+(?:\.\d+)?/g;
function countUp(scope) {
  const els = scope.querySelectorAll('.kpi-val, .summit-step-rating');
  const jobs = [];
  els.forEach((el) => {
    const walker = document.createTreeWalker(el, NodeFilter.SHOW_TEXT);
    let node;
    while ((node = walker.nextNode())) {
      const text = node.nodeValue;
      const nums = [...text.matchAll(NUM_RE)].map((m) => ({ str: m[0], val: Number(m[0].replaceAll(',', '')) }));
      if (!nums.some((n) => n.val >= 10)) continue;
      jobs.push({ node, text, nums });
    }
  });
  if (!jobs.length) return;
  const start = performance.now();
  const D = 1250;
  const fmt = (n, ref) => {
    const dec = (ref.split('.')[1] || '').length;
    const s = dec ? n.toFixed(dec) : String(Math.round(n));
    return ref.includes(',') ? Number(s).toLocaleString('en-US') : s;
  };
  const step = (now) => {
    const k = clamp((now - start) / D, 0, 1);
    const e = 1 - Math.pow(2, -10 * k);
    for (const j of jobs) {
      if (!j.node.isConnected) continue;
      let i = 0;
      j.node.nodeValue = k >= 1 ? j.text : j.text.replace(NUM_RE, () => {
        const n = j.nums[i++];
        return n && n.val >= 10 ? fmt(n.val * e, n.str) : (n ? n.str : '');
      });
    }
    if (k < 1) requestAnimationFrame(step);
  };
  requestAnimationFrame(step);
}

/* --------------------------------------------------------------------------
   7. PER-RENDER ENHANCEMENTS (runs on every DOM swap inside #view-root)
   -------------------------------------------------------------------------- */
const pending = { popDay: null, spotlight: false, until: 0 };

function enhance() {
  if (!root) return;
  const hero = root.querySelector('.ladder-hero');
  if (hero && hero.dataset.totalDays) mountSummit(hero);
  placeTabIndicators(root);
  addCopyButtons(root);
  root.querySelectorAll('.page-header').forEach((h) => {
    if (h.querySelector(':scope > .fx-orb')) return;
    const orb = document.createElement('div');
    orb.className = 'fx-orb';
    orb.setAttribute('aria-hidden', 'true');
    h.prepend(orb);
  });

  if (performance.now() < pending.until) {
    if (pending.popDay != null) {
      const chk = root.querySelector(`.ladder-check.checked[data-toggle-day="${pending.popDay}"]`);
      if (chk) {
        chk.classList.add('fx-pop');
        chk.closest('.ladder-rung')?.classList.add('fx-just-done');
        pending.popDay = null;
      }
    }
    if (pending.spotlight) {
      const sp = root.querySelector('.spotlight-rung');
      if (sp) { sp.classList.add('fx-spot-in'); pending.spotlight = false; }
    }
  }
}

function addCopyButtons(scope) {
  scope.querySelectorAll('.statement-body pre').forEach((pre) => {
    if (pre.dataset.fxCopy) return;
    pre.dataset.fxCopy = '1';
    const b = document.createElement('button');
    b.type = 'button';
    b.className = 'fx-copy';
    b.textContent = 'Copy';
    b.setAttribute('aria-label', 'Copy this block');
    b.onclick = async (e) => {
      e.stopPropagation();
      const text = [...pre.childNodes].filter((n) => n !== b).map((n) => n.textContent).join('');
      try {
        await navigator.clipboard.writeText(text);
        b.textContent = 'Copied ✓';
        b.classList.add('done');
      } catch {
        b.textContent = 'Copy failed';
      }
      setTimeout(() => { b.textContent = 'Copy'; b.classList.remove('done'); }, 1600);
    };
    pre.appendChild(b);
  });
}

if (root) {
  let mo = 0;
  new MutationObserver(() => {
    if (mo) return;
    mo = requestAnimationFrame(() => { mo = 0; enhance(); });
  }).observe(root, { childList: true, subtree: true });
}

// Completion celebrations: capture phase so we read the button before the view re-renders.
document.addEventListener('click', (e) => {
  const el = e.target instanceof Element ? e.target : null;
  if (!el) return;
  const center = (node) => { const r = node.getBoundingClientRect(); return [r.left + r.width / 2, r.top + r.height / 2]; };
  const tick = el.closest('[data-toggle-day]');
  if (tick && tick.dataset.nextDone === '1') {
    sparkBurst(...center(tick), 1);
    pending.popDay = tick.dataset.toggleDay;
    pending.until = performance.now() + 5000;
    return;
  }
  const cur = el.closest('#btn-complete-current');
  if (cur) {
    sparkBurst(...center(cur), 1.6);
    pending.spotlight = true;
    pending.until = performance.now() + 5000;
    return;
  }
  const week = el.closest('#btn-complete-week');
  if (week) { sparkBurst(...center(week), 1.4); return; }
  const snip = el.closest('[data-toggle-snippet]');
  if (snip && snip.dataset.nextDone === '1') { sparkBurst(...center(snip), 0.6); return; }
}, true);
document.addEventListener('submit', (e) => {
  if (e.target?.id === 'form-phase-gate') {
    const btn = e.target.querySelector('button[type="submit"]');
    if (btn && btn.classList.contains('btn-accent')) {
      const r = btn.getBoundingClientRect();
      sparkBurst(r.left + r.width / 2, r.top + r.height / 2, 2);
    }
  }
}, true);

// View change hook (dispatched by app.js navigate())
document.addEventListener('summit:view', (e) => {
  const key = `${e.detail?.view}|${e.detail?.key || ''}`;
  const changed = key !== lastViewKey;
  const first = lastViewKey === null;
  lastViewKey = key;
  enhance();
  if (changed) {
    if (!first && scrollY > 0) scrollTo({ top: 0, behavior: 'instant' });
    choreograph();
  }
});

/* --------------------------------------------------------------------------
   8. SCROLL PROGRESS HAIRLINE + TOAST LIFECYCLE + BOOT
   -------------------------------------------------------------------------- */
function initScrollLine() {
  const line = document.createElement('div');
  line.className = 'fx-scrollline';
  line.setAttribute('aria-hidden', 'true');
  document.body.appendChild(line);
  let raf = 0;
  const upd = () => {
    raf = 0;
    const max = document.documentElement.scrollHeight - innerHeight;
    line.style.transform = `scaleX(${max > 0 ? clamp(scrollY / max, 0, 1) : 0})`;
  };
  addEventListener('scroll', () => { if (!raf) raf = requestAnimationFrame(upd); }, { passive: true });
  addEventListener('resize', upd);
  upd();
}

initAmbient();
initBurst();
initScrollLine();
placeNavIndicator(true);
html.classList.add('fx-boot');
setTimeout(() => html.classList.remove('fx-boot'), 2200);

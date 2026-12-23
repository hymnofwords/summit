// scripts/stress.js — Learn authoring tool (LEARN-PLAN §17.8, LEARN-ARCHITECTURE §6.6).
//
// Runs every stress suite of one or more articles under the checking build and writes
// learn/code/<ID>/stress.txt. Also regenerates trace tables (<name>.trace.md) from their
// instrumented programs, so no trace table is ever typed by hand.
//
// Usage:  node scripts/stress.js LNG-10 [SRC-03 …]     (no IDs = every folder in learn/code)
//
// Each learn/code/<ID>/ folder holds a manifest, stress.json:
// {
//   "seed": 20261218,
//   "suites": [
//     { "name": "freq", "targets": ["freq.teach.cpp", "freq.contest.cpp"],
//       "brute": "freq.brute.cpp", "gen": "freq.gen.cpp", "edge": "freq.edge.txt",
//       "tests": 1000, "compare": "tokens" }          // or "float:1e-6"
//   ],
//   "traces": [ { "src": "vec.trace.cpp", "input": "vec.trace.in", "out": "vec.trace.md", "build": "release" } ],
//   "compileOnly": [ "vector-tour.teach.cpp" ],       // demos with no single right output: release + checking compile and one run
//   "buildOnly": [ "bug-loop.cpp" ],                   // buggy on purpose: must compile, never run
//   "diagnostics": [ { "src": "err.cpp", "flags": "release", "expect": "fail", "out": "err.diag.md" } ],
//                     // compiler messages shown in prose: compiled in the code folder (so messages name the
//                     // bare file), stderr written into an output block; "expect" is "fail" (must not
//                     // compile) or "ok" (must compile, e.g. to show warnings); "flags" is a build name
//                     // (release | checking | demo | plain) or an array of extra flags after -std=c++20
//                     // ("-std=default" in the array: compile with no -std flag at all)
//   "runs": [ { "src": "bug.cpp", "build": "release", "input": "bug.in", "out": "bug.release.run.md" } ]
//                     // what a (possibly failing) program really printed: stdout, stderr and exit code
// }
// Protocol: gen.exe <seed> prints one input; brute.exe and every target read stdin and print the answer.
// edge files hold several inputs separated by a line containing only "===".
import { execFileSync, spawnSync } from 'node:child_process';
import { createHash } from 'node:crypto';
import { existsSync, mkdirSync, readFileSync, readdirSync, writeFileSync } from 'node:fs';
import os from 'node:os';
import path from 'node:path';
import { fileURLToPath } from 'node:url';

const ROOT = path.resolve(path.dirname(fileURLToPath(import.meta.url)), '..');
const CODE = path.join(ROOT, 'learn', 'code');
const BUILD = path.join(os.tmpdir(), 'summit-learn-stress');
const GXX_DIR = process.env.SUMMIT_GXX_DIR || 'C:/msys64/ucrt64/bin';
const GXX = path.join(GXX_DIR, 'g++.exe');
const RELEASE = ['-std=c++20', '-O2', '-Wall', '-Wextra', '-Wshadow', '-Werror'];
const CHECKING = ['-std=c++20', '-O1', '-g', '-Wall', '-Wextra', '-Wshadow', '-Werror', '-D_GLIBCXX_DEBUG',
  '-D_GLIBCXX_DEBUG_PEDANTIC', '-fsanitize=undefined', '-fsanitize-undefined-trap-on-error'];
const DEMO = ['-std=c++20', '-O2', '-Wall', '-Wextra'];
const PLAIN = ['-std=c++20', '-O0'];
const ENV = { ...process.env, PATH: `${GXX_DIR};${process.env.PATH}` };

const sha = (file) => createHash('sha256').update(readFileSync(file)).digest('hex');

function compile(src, out, flags) {
  execFileSync(GXX, [...flags, src, '-o', out], { env: ENV, stdio: ['ignore', 'inherit', 'inherit'] });
  return out;
}

function run(exe, input, args = []) {
  const r = spawnSync(exe, args, { input, encoding: 'utf8', env: ENV, timeout: 20000, maxBuffer: 64 << 20 });
  if (r.error) throw new Error(`${path.basename(exe)}: ${r.error.message}`);
  if (r.status !== 0) throw new Error(`${path.basename(exe)} exited with ${r.status ?? r.signal}${r.stderr ? `: ${r.stderr.trim().slice(0, 300)}` : ''}`);
  return r.stdout;
}

function same(a, b, compare) {
  const ta = a.trim().split(/\s+/), tb = b.trim().split(/\s+/);
  if (ta.length !== tb.length) return false;
  if (compare && compare.startsWith('float:')) {
    const eps = Number(compare.slice(6));
    return ta.every((x, i) => x === tb[i] || Math.abs(Number(x) - Number(tb[i])) <= eps * Math.max(1, Math.abs(Number(tb[i]))));
  }
  return ta.every((x, i) => x === tb[i]);
}

function stressArticle(id) {
  const dir = path.join(CODE, id);
  const manifestPath = path.join(dir, 'stress.json');
  if (!existsSync(manifestPath)) throw new Error(`${id}: missing stress.json`);
  const m = JSON.parse(readFileSync(manifestPath, 'utf8'));
  const out = path.join(BUILD, id);
  mkdirSync(out, { recursive: true });
  const seed = m.seed ?? 20261218;
  const exe = (f, tag) => path.join(out, `${f.replace(/\.cpp$/, '')}.${tag}.exe`);
  const hashed = new Set();
  let tests = 0, edgeCases = 0;
  const lines = [];

  for (const s of m.suites || []) {
    for (const f of [...s.targets, s.brute, s.gen]) hashed.add(f);
    // Release build must compile warning-free; the checking build is what runs.
    for (const t of s.targets) compile(path.join(dir, t), exe(t, 'rel'), RELEASE);
    const targets = s.targets.map((t) => [t, compile(path.join(dir, t), exe(t, 'chk'), CHECKING)]);
    const brute = compile(path.join(dir, s.brute), exe(s.brute, 'chk'), CHECKING);
    const gen = compile(path.join(dir, s.gen), exe(s.gen, 'chk'), CHECKING);
    const check = (input, label) => {
      const want = run(brute, input);
      for (const [name, bin] of targets) {
        const got = run(bin, input);
        if (!same(got, want, s.compare)) {
          throw new Error(`${id}/${s.name}: ${name} differs from brute on ${label}\n--- input ---\n${input.slice(0, 600)}\n--- expected ---\n${want.slice(0, 300)}\n--- got ---\n${got.slice(0, 300)}`);
        }
      }
    };
    let edges = 0;
    if (s.edge) {
      hashed.add(s.edge);
      const cases = readFileSync(path.join(dir, s.edge), 'utf8').replace(/\r\n/g, '\n').split(/^===$/m).map((c) => c.replace(/^\n+/, '')).filter((c) => c.trim());
      cases.forEach((c, i) => check(c, `edge case ${i + 1}`));
      edges = cases.length;
    }
    const n = s.tests ?? 1000;
    for (let i = 0; i < n; i++) check(run(gen, '', [String(seed + i)]), `random test seed=${seed + i}`);
    tests += n; edgeCases += edges;
    lines.push(`suite ${s.name}: ${n} random + ${edges} edge, targets ${s.targets.join(', ')} vs ${s.brute}`);
    console.log(`  ${id}/${s.name}: PASS (${n} random, ${edges} edge)`);
  }

  for (const f of m.compileOnly || []) {
    hashed.add(f);
    compile(path.join(dir, f), exe(f, 'rel'), RELEASE);
    const bin = compile(path.join(dir, f), exe(f, 'chk'), CHECKING);
    const inFile = path.join(dir, f.replace(/\.cpp$/, '.in'));
    run(bin, existsSync(inFile) ? readFileSync(inFile, 'utf8') : '');
    if (existsSync(inFile)) hashed.add(path.basename(inFile));
    lines.push(`compile+run ${f}: release and checking builds clean`);
    console.log(`  ${id}/${f}: compiles clean, runs clean`);
  }

  // Deliberately buggy demo programs: they must compile (warnings allowed, since some exist to show
  // a warning) but are never run here. Their real output is captured by hand and labelled in the article.
  for (const f of m.buildOnly || []) {
    hashed.add(f);
    compile(path.join(dir, f), exe(f, 'demo'), DEMO);
    lines.push(`build-only ${f}: compiles (buggy on purpose, not run)`);
    console.log(`  ${id}/${f}: compiles (demo, not run)`);
  }

  for (const t of m.traces || []) {
    hashed.add(t.src);
    // "build": "release" for traces that show library behaviour the debug containers change (vector capacity);
    // "plain" (-O0, no checks) for traces that show what unchecked undefined behaviour did on this machine.
    const flags = t.build === 'release' ? RELEASE : t.build === 'plain' ? PLAIN : CHECKING;
    const bin = compile(path.join(dir, t.src), exe(t.src, t.build || 'chk'), flags);
    const input = t.input ? readFileSync(path.join(dir, t.input), 'utf8') : '';
    if (t.input) hashed.add(t.input);
    writeFileSync(path.join(dir, t.out), run(bin, input).replace(/\r\n/g, '\n'));
    lines.push(`trace ${t.out} regenerated from ${t.src}`);
    console.log(`  ${id}/${t.out}: regenerated`);
  }

  // Compiler messages for the toolchain articles. Temporary object names and the linker's long install
  // path change from machine to machine, so they are shortened to stable placeholders.
  const tidy = (text) => text.replace(/\r\n/g, '\n')
    .replace(/[A-Za-z]:[\\/][^\s:]*[\\/](cc\w+\.o)/g, 'ccXXXXXX.o')
    .replace(/[A-Za-z]:[\\/][^\s]*[\\/]bin[\\/]ld\.exe/g, '.../ld.exe')
    .replace(/[A-Za-z]:[\\/][^\s]*summit-learn-stress[\\/][^\s:]*[\\/]/g, '')
    .replace(/@ [0-9A-Fa-f]{8,16}\b/g, '@ (address)')
    .trimEnd();
  const block = (text) => '```output\n' + (text || '(nothing)') + '\n```\n';
  // An array of flags gets -std=c++20 in front unless it names a standard itself; "-std=default"
  // means no -std flag at all, to show what the compiler does when the flag is forgotten.
  const buildFlags = (f) => Array.isArray(f)
    ? (f.some((x) => x.startsWith('-std=')) ? f.filter((x) => x !== '-std=default') : ['-std=c++20', ...f])
    : f === 'checking' ? CHECKING : f === 'demo' ? DEMO : f === 'plain' ? PLAIN : RELEASE;
  for (const d of m.diagnostics || []) {
    hashed.add(d.src);
    const r = spawnSync(GXX, [...buildFlags(d.flags), d.src, '-o', exe(d.src, 'diag')],
      { cwd: dir, env: ENV, encoding: 'utf8' });
    const ok = r.status === 0;
    if ((d.expect || 'fail') === 'fail' ? ok : !ok) throw new Error(`${d.src}: expected compile ${d.expect || 'fail'}, got exit ${r.status}: ${(r.stderr || '').slice(0, 300)}`);
    writeFileSync(path.join(dir, d.out), block(tidy(r.stderr)));
    lines.push(`diagnostics ${d.out} regenerated from ${d.src} (compile ${ok ? 'ok' : 'failed'} as expected)`);
    console.log(`  ${id}/${d.out}: regenerated (compile ${ok ? 'ok' : 'failed'} as expected)`);
  }
  for (const u of m.runs || []) {
    hashed.add(u.src);
    const flags = u.flags ? buildFlags(u.flags) : buildFlags(u.build || 'release');
    const tag = `run-${(u.out || 'x').replace(/[^\w]/g, '')}`;
    // Demos may warn on purpose, so -Werror is dropped for them.
    const bin = compile(path.join(dir, u.src), exe(u.src, tag), flags.filter((f) => f !== '-Werror'));
    const input = u.input ? readFileSync(path.join(dir, u.input), 'utf8') : '';
    if (u.input) hashed.add(u.input);
    const r = spawnSync(bin, u.args || [], { input, encoding: 'utf8', env: ENV, timeout: 20000, maxBuffer: 64 << 20 });
    if (r.error) throw new Error(`${u.src}: ${r.error.message}`);
    const code = r.status === null ? String(r.signal) : r.status === 0 ? '0'
      : `${r.status >>> 0} (0x${(r.status >>> 0).toString(16).toUpperCase()})`;
    const shown = tidy([r.stdout, r.stderr].filter((x) => x && x.trim()).join(''));
    writeFileSync(path.join(dir, u.out), block(shown) + `\nExit code: ${code}\n`);
    lines.push(`run ${u.out} regenerated from ${u.src} (exit ${code})`);
    console.log(`  ${id}/${u.out}: regenerated (exit ${code})`);
  }

  const compiler = execFileSync(GXX, ['--version'], { env: ENV, encoding: 'utf8' }).split('\n')[0].trim();
  const files = [...hashed].sort().map((f) => `${f}=sha256:${sha(path.join(dir, f))}`).join(' ');
  const text = [
    'result: PASS',
    `tests: ${tests}`,
    `edgeCases: ${edgeCases}`,
    `seed: ${seed}`,
    `compiler: ${compiler}`,
    `flags: ${CHECKING.join(' ')}`,
    `release: ${RELEASE.join(' ')}`,
    `files: ${files}`,
    `testedAt: ${new Date().toISOString().replace(/\.\d+Z$/, 'Z')}`,
    ...lines.map((l) => `# ${l}`)
  ].join('\n') + '\n';
  writeFileSync(path.join(dir, 'stress.txt'), text);
}

const ids = process.argv.slice(2).length ? process.argv.slice(2) : readdirSync(CODE).filter((d) => existsSync(path.join(CODE, d, 'stress.json')));
let failed = 0;
for (const id of ids) {
  console.log(`${id}:`);
  try { stressArticle(id); } catch (err) {
    failed++;
    console.error(`  FAIL: ${err.message}`);
    const p = path.join(CODE, id, 'stress.txt');
    writeFileSync(p, `result: FAIL\ntestedAt: ${new Date().toISOString()}\n# ${String(err.message).split('\n')[0]}\n`);
  }
}
process.exit(failed ? 1 : 0);

import { spawnSync } from 'node:child_process';
import { existsSync, mkdirSync, mkdtempSync, readdirSync, readFileSync, rmSync, statSync, writeFileSync } from 'node:fs';
import os from 'node:os';
import path from 'node:path';

const MAX_CODE_BYTES = 256 * 1024;
const MAX_IO_BYTES = 512 * 1024;
const MAX_OUTPUT_BYTES = 128 * 1024;
// The largest local Learn fixture is over 7 MiB. Keep interactive limits separate.
const PACK_INPUT_BYTES = 16 * 1024 * 1024;
const PACK_OUTPUT_BYTES = 1024 * 1024;
const DEFAULT_COMPILE_TIMEOUT_MS = 25000;
const DEFAULT_RUN_TIMEOUT_MS = 3000;
const MAX_RUN_TIMEOUT_MS = 10000;
const MAX_BATCH_TESTS = 50;
const MAX_STRESS_ROUNDS = 200;

export const TEMPLATES = {
  cpp: `#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    // Solve here
    return 0;
}
`,
  c: `#include <stdio.h>
#include <stdlib.h>
#include <math.h>

int main(void) {
    // Solve here
    return 0;
}
`,
  java: `import java.io.*;
import java.util.*;

public class Main {
    public static void main(String[] args) throws IOException {
        BufferedReader in = new BufferedReader(new InputStreamReader(System.in));
        // Solve here
    }
}
`,
  javascript: `const fs = require('node:fs');
const input = fs.readFileSync(0, 'utf8').trim();
const tokens = input ? input.split(/\\s+/) : [];

// Solve here
`,
  python: `import sys

def main():
    data = sys.stdin.read().split()
    if not data:
        return
    # Solve here

if __name__ == "__main__":
    main()
`
};

// Cache by language so a judge worker probes only the selected toolchain.
const toolchains = new Map();

function probeCmd(cmd, args = ['--version']) {
  try {
    const r = spawnSync(cmd, args, { encoding: 'utf8', timeout: 4000, windowsHide: true });
    if (r.error || r.status !== 0) return null;
    const first = `${r.stdout || ''}\n${r.stderr || ''}`.split(/\r?\n/).find((l) => l.trim()) || '';
    return { cmd, version: first.trim() };
  } catch {
    return null;
  }
}

function findJava() {
  const homes = [process.env.JAVA_HOME, process.env.JDK_HOME, ''];
  if (process.platform === 'win32') {
    homes.push(path.join(process.env.ProgramFiles || 'C:\\Program Files', 'Android', 'Android Studio', 'jbr'));
  }
  for (const home of new Set(homes)) {
    if (home == null) continue;
    const tool = name => home ? path.join(home, 'bin', name + (process.platform === 'win32' ? '.exe' : '')) : name;
    const javac = probeCmd(tool('javac'), ['-version']);
    if (javac && probeCmd(tool('java'), ['-version'])) return { ...javac, runtime: tool('java') };
  }
  return null;
}

const probes = {
  cpp: () => probeCmd('g++'),
  c: () => probeCmd('gcc'),
  java: findJava,
  javascript: () => probeCmd(process.execPath),
  python: () => probeCmd('python') || probeCmd('python3')
};

function toolchain(lang) {
  if (!toolchains.has(lang)) {
    const found = probes[lang]();
    toolchains.set(lang, found ? { ...found, available: true } : { available: false, version: '' });
  }
  return toolchains.get(lang);
}

export function detectToolchains({ force = false } = {}) {
  if (force) toolchains.clear();
  return Object.fromEntries(Object.keys(probes).map(lang => [lang, toolchain(lang)]));
}

function capText(str, limit = MAX_OUTPUT_BYTES) {
  const s = String(str ?? '');
  if (Buffer.byteLength(s) <= limit) return { text: s, truncated: false };
  const prefix = Buffer.from(s).subarray(0, limit).toString('utf8').replace(/\uFFFD$/, '');
  return { text: prefix + '\n... [output truncated]', truncated: true };
}

// Messages name the file, not the temporary folder it was compiled in.
function hideDir(text, dir) {
  return text.replaceAll(dir + path.sep, '').replaceAll(`${dir.replaceAll('\\', '/')}/`, '');
}

function makeTempDir() {
  return mkdtempSync(path.join(os.tmpdir(), 'summit-ide-'));
}

function cleanupDir(dir) {
  try {
    rmSync(dir, { recursive: true, force: true, maxRetries: 5, retryDelay: 40 });
  } catch {}
}

function compileSource({ dir, lang, code, mode, stem = 'solution' }) {
  const tc = toolchain(lang);
  if (!tc.available) {
    const name = { cpp: 'g++', c: 'gcc', python: 'Python 3', java: 'Java JDK (javac and java)', javascript: 'Node.js' }[lang];
    return { ok: false, status: 'UNAVAILABLE', compilerOutput: `${name} was not found.` };
  }

  let srcPath, buildArgs, cmd = tc.cmd, args;
  if (lang === 'java') {
    // Separate classpaths prevent three Main classes from colliding in stress mode.
    const classes = path.join(dir, stem);
    mkdirSync(classes);
    const declaration = code.replace(/\/\*[\s\S]*?\*\/|\/\/[^\n]*|"(?:\\.|[^"\\])*"/g, ' ');
    const className = declaration.match(/\bpublic\s+(?:(?:final|abstract|strictfp)\s+)*class\s+([A-Za-z_$][\w$]*)\b/)?.[1]
      || (/\bclass\s+Main\b/.test(declaration) ? 'Main' : declaration.match(/\bclass\s+([A-Za-z_$][\w$]*)\b/)?.[1]) || 'Main';
    srcPath = path.join(classes, `${className}.java`);
    buildArgs = ['-encoding', 'UTF-8', '-proc:none', '-d', classes, srcPath];
    cmd = tc.runtime;
    args = ['-Xss64m', '-Dfile.encoding=UTF-8', '-cp', classes, className];
  } else if (lang === 'python' || lang === 'javascript') {
    srcPath = path.join(dir, `${stem}.${lang === 'python' ? 'py' : 'cjs'}`);
    buildArgs = lang === 'python' ? ['-m', 'py_compile', srcPath] : ['--check', srcPath];
    args = [srcPath];
  } else {
    srcPath = path.join(dir, `${stem}.${lang}`);
    cmd = path.join(dir, process.platform === 'win32' ? `${stem}.exe` : stem);
    const flags = mode === 'debug' ? ['-O1', '-g', '-Wshadow'] : ['-O2'];
    buildArgs = [lang === 'c' ? '-std=c17' : '-std=c++20', ...flags, '-Wall', '-Wextra', srcPath, '-o', cmd];
    if (lang === 'c') buildArgs.push('-lm');
    if (process.platform === 'win32') {
      // Judges give recursion the whole memory limit. The Windows default is only 2 MiB.
      buildArgs.push('-Wl,--stack,268435456');
      // Otherwise another program's libstdc++ on PATH (Git ships one) can be loaded and break input.
      buildArgs.push('-static');
    }
    args = [];
  }

  writeFileSync(srcPath, code, 'utf8');
  const build = spawnSync(tc.cmd, buildArgs, {
    cwd: dir, encoding: 'utf8', windowsHide: true,
    timeout: ['python', 'javascript'].includes(lang) ? 8000 : DEFAULT_COMPILE_TIMEOUT_MS,
    maxBuffer: 2 * 1024 * 1024
  });
  const compilerOutput = capText(hideDir(build.stderr || build.stdout || '', dir)).text;
  if (build.error || build.status !== 0) {
    const timedOut = build.error?.code === 'ETIMEDOUT';
    return {
      ok: false, status: timedOut ? 'TLE' : 'CE',
      compilerOutput: timedOut ? 'Compilation timed out.' : compilerOutput || build.error?.message || 'Compilation failed.'
    };
  }
  return { ok: true, cmd, args, compilerOutput };
}

// Windows reports a crash as a bare number. Say what it means.
const CRASHES = {
  0xC0000005: 'Segmentation fault: the program used memory outside an array or through a bad pointer.',
  0xC00000FD: 'Stack overflow: recursion is too deep or a local array is too large.',
  0xC0000094: 'Integer division by zero.',
  0xC0000374: 'Heap corruption: the program wrote outside an allocated block.',
  0xC0000409: 'The program aborted.'
};

function runExecutable({ dir, cmd, args = [], extraArgs = [], stdin = '', outputLimit = MAX_OUTPUT_BYTES, timeLimitMs = DEFAULT_RUN_TIMEOUT_MS }) {
  const limit = Math.round(Math.max(250, Math.min(MAX_RUN_TIMEOUT_MS, Number(timeLimitMs) || DEFAULT_RUN_TIMEOUT_MS)));
  const t0 = performance.now();
  const r = spawnSync(cmd, [...args, ...extraArgs], {
    cwd: dir,
    input: stdin,
    encoding: 'utf8',
    timeout: limit,
    maxBuffer: 4 * 1024 * 1024,
    windowsHide: true
  });
  const timeMs = Math.round(performance.now() - t0);
  const outCap = capText(r.stdout || '', outputLimit);
  const errCap = capText(hideDir(r.stderr || '', dir));

  if (r.error?.code === 'ENOBUFS') {
    return { status: 'OLE', stdout: outCap.text, stderr: errCap.text, exitCode: null, timeMs, truncated: true };
  }
  if (r.error && r.error.code === 'ETIMEDOUT') {
    return { status: 'TLE', stdout: outCap.text, stderr: errCap.text, exitCode: null, timeMs: limit, truncated: outCap.truncated || errCap.truncated };
  }
  // A program may answer without reading all of its input. The closed pipe is not a crash.
  const closedPipe = ['EOF', 'EPIPE', 'ECONNRESET'].includes(r.error?.code) && r.status !== null;
  if (r.error && !closedPipe) {
    return { status: 'RE', stdout: outCap.text, stderr: errCap.text || String(r.error.message || r.error), exitCode: null, timeMs, truncated: outCap.truncated || errCap.truncated };
  }
  if (r.status !== 0) {
    const stderr = [errCap.text.trimEnd(), CRASHES[r.status]].filter(Boolean).join('\n');
    return { status: 'RE', stdout: outCap.text, stderr, exitCode: r.status, timeMs, truncated: outCap.truncated || errCap.truncated };
  }
  // Never compare a partial answer, even if two programs share the same prefix.
  const truncated = outCap.truncated || errCap.truncated;
  return { status: truncated ? 'OLE' : 'OK', stdout: outCap.text, stderr: errCap.text, exitCode: 0, timeMs, truncated };
}

export function normalizeOutput(s) {
  return String(s ?? '')
    .replace(/\r\n/g, '\n')
    .replace(/\r/g, '\n')
    .trim()
    .replace(/[ \t]+/g, ' ')
    .replace(/ *\n */g, '\n');
}

// Keep integer tokens exact even above Number.MAX_SAFE_INTEGER.
function tokenMatches(a, b, tolerance, decimalsOnly) {
  if (a === b) return true;
  if (a == null || b == null) return false;
  if (decimalsOnly && ![a, b].every(v => /^-?\d+\.\d+$/.test(v))) return false;
  const numeric = /^[+-]?(?:\d+(?:\.\d*)?|\.\d+)(?:e[+-]?\d+)?$/i;
  if (!tolerance || !numeric.test(a) || !numeric.test(b) || !/[.e]/i.test(a + b)) return false;
  const x = Number(a), y = Number(b);
  return Number.isFinite(x) && Number.isFinite(y) && Math.abs(x - y) <= tolerance * Math.max(1, Math.abs(y));
}

export function firstDifference(got, expected, { floatTol = 1e-6, decimalsOnly = false } = {}) {
  const actual = normalizeOutput(got).split('\n');
  const target = normalizeOutput(expected).split('\n');
  for (let i = 0; i < Math.max(actual.length, target.length); i++) {
    if (actual[i] === target[i]) continue;
    const a = actual[i]?.split(' ') ?? [];
    const b = target[i]?.split(' ') ?? [];
    for (let j = 0; j < Math.max(a.length, b.length); j++) {
      if (!tokenMatches(a[j], b[j], floatTol, decimalsOnly)) {
        return { line: i + 1, token: j + 1, got: a[j] ?? null, expected: b[j] ?? null };
      }
    }
  }
  return null;
}

export function outputsMatch(got, expected, options) {
  return firstDifference(got, expected, options) === null;
}

function validateInputs({ lang, code, stdin = '' }) {
  if (typeof lang !== 'string' || !Object.hasOwn(probes, lang)) {
    throw new Error(`Unsupported language. Choose ${Object.keys(probes).join(', ')}.`);
  }
  if (typeof code !== 'string' || !code.trim()) {
    throw new Error('Code cannot be empty.');
  }
  if (Buffer.byteLength(code, 'utf8') > MAX_CODE_BYTES) {
    throw new Error('Source code exceeds 256 KB limit.');
  }
  if (Buffer.byteLength(String(stdin), 'utf8') > MAX_IO_BYTES) {
    throw new Error('Input exceeds 512 KB limit.');
  }
}

export function compileAndRun({ lang = 'cpp', code = '', stdin = '', mode = 'release', timeLimitMs = DEFAULT_RUN_TIMEOUT_MS }) {
  validateInputs({ lang, code, stdin });
  const dir = makeTempDir();
  try {
    const built = compileSource({ dir, lang, code, mode });
    if (!built.ok) {
      return {
        ok: false,
        status: built.status,
        lang,
        mode,
        compilerOutput: built.compilerOutput,
        stdout: '',
        stderr: '',
        timeMs: 0,
        exitCode: null,
        truncated: false
      };
    }
    const run = runExecutable({ dir, cmd: built.cmd, args: built.args, stdin: String(stdin), timeLimitMs });
    return {
      ok: run.status === 'OK',
      status: run.status,
      lang,
      mode,
      compilerOutput: built.compilerOutput,
      stdout: run.stdout,
      stderr: run.stderr,
      timeMs: run.timeMs,
      exitCode: run.exitCode,
      truncated: run.truncated
    };
  } finally {
    cleanupDir(dir);
  }
}

export function runBatchTests({ lang = 'cpp', code = '', tests = [], mode = 'release', timeLimitMs = DEFAULT_RUN_TIMEOUT_MS },
  { onResult, cancelled, comparison, learnPack = false, accepts } = {}) {
  validateInputs({ lang, code, stdin: '' });
  if (!Array.isArray(tests) || tests.length === 0) {
    throw new Error('Provide at least one test case.');
  }
  if (tests.some(t => !t || typeof t !== 'object' || Array.isArray(t))) {
    throw new Error('Each test must be a case with input and expected output.');
  }
  if (tests.length > MAX_BATCH_TESTS) throw new Error(`Select at most ${MAX_BATCH_TESTS} cases per run.`);
  const dir = makeTempDir();
  try {
    const built = compileSource({ dir, lang, code, mode });
    if (!built.ok) {
      return {
        compileOk: false,
        status: built.status,
        lang,
        mode,
        compilerOutput: built.compilerOutput,
        passed: 0,
        total: tests.length,
        results: []
      };
    }
    let passed = 0;
    const results = [];
    const inputLimit = learnPack ? PACK_INPUT_BYTES : MAX_IO_BYTES;
    const outputLimit = learnPack ? PACK_OUTPUT_BYTES : MAX_OUTPUT_BYTES;
    const record = result => {
      if (learnPack) {
        // Compare full values first, then bound only the diagnostics returned to the UI.
        if (result.diff) {
          for (const key of ['got', 'expected']) {
            if (result.diff[key] != null) result.diff[key] = capText(result.diff[key], 150).text;
          }
        }
        for (const key of ['input', 'expected', 'got', 'stderr']) {
          result[key] = capText(result[key], 8192).text;
        }
      }
      results.push(result);
      onResult?.(result);
    };
    for (let i = 0; i < tests.length; i++) {
      if (cancelled?.()) break;
      const t = tests[i];
      const inp = String(t.input ?? '');
      const exp = String(t.expected ?? '');
      if (Buffer.byteLength(inp, 'utf8') > inputLimit) {
        record({ index: i + 1, name: t.name || `Test ${i + 1}`, input: '', expected: exp, got: '', stderr: `Test input exceeds ${inputLimit / 1024} KiB limit.`, status: 'RE', timeMs: 0 });
        continue;
      }
      const run = runExecutable({ dir, cmd: built.cmd, args: built.args, stdin: inp, outputLimit, timeLimitMs });
      let status = run.status;
      let diff = null;
      if (status === 'OK' && t.check !== false) {
        // Tasks with several valid answers bring their own check.
        diff = accepts?.(inp, run.stdout, exp) ? null : firstDifference(run.stdout, exp, comparison);
        status = diff ? 'WA' : 'AC';
        if (!diff) passed++;
      }
      record({
        diff,
        index: i + 1,
        name: t.name || `Test ${i + 1}`,
        input: inp,
        expected: exp,
        got: run.stdout,
        stderr: run.stderr,
        status,
        timeMs: run.timeMs,
        exitCode: run.exitCode
      });
    }
    return {
      compileOk: true,
      status: results.length < tests.length ? 'STOPPED' : passed === tests.length ? 'AC' : 'PARTIAL',
      lang,
      mode,
      compilerOutput: built.compilerOutput,
      passed,
      total: tests.length,
      results
    };
  } finally {
    cleanupDir(dir);
  }
}

export function runStressTest({
  lang = 'cpp',
  solCode = '',
  bruteCode = '',
  genCode = '',
  rounds = 50,
  seed = 1,
  mode = 'release',
  timeLimitMs = 2000
}, { cancelled } = {}) {
  validateInputs({ lang, code: solCode });
  validateInputs({ lang, code: bruteCode });
  validateInputs({ lang, code: genCode });
  const maxRounds = Number(rounds);
  if (!Number.isInteger(maxRounds) || maxRounds < 1 || maxRounds > MAX_STRESS_ROUNDS) {
    throw new Error(`Choose a whole number of rounds from 1 to ${MAX_STRESS_ROUNDS}.`);
  }
  const baseSeed = Number.isFinite(Number(seed)) ? Math.floor(Number(seed)) : 1;
  const dir = makeTempDir();
  try {
    const sol = compileSource({ dir, lang, code: solCode, mode, stem: 'sol' });
    if (!sol.ok) return { ok: false, phase: 'compile_sol', status: sol.status, compilerOutput: sol.compilerOutput, roundsRun: 0 };
    const stopped = roundsRun => ({ ok: false, status: 'STOPPED', phase: 'stopped', roundsRun });
    if (cancelled?.()) return stopped(0);
    const brute = compileSource({ dir, lang, code: bruteCode, mode: 'release', stem: 'brute' });
    if (!brute.ok) return { ok: false, phase: 'compile_brute', status: brute.status, compilerOutput: brute.compilerOutput, roundsRun: 0 };
    if (cancelled?.()) return stopped(0);
    const gen = compileSource({ dir, lang, code: genCode, mode: 'release', stem: 'gen' });
    if (!gen.ok) return { ok: false, phase: 'compile_gen', status: gen.status, compilerOutput: gen.compilerOutput, roundsRun: 0 };

    const t0 = performance.now();
    for (let r = 1; r <= maxRounds; r++) {
      if (cancelled?.()) return stopped(r - 1);
      const gRun = runExecutable({ dir, cmd: gen.cmd, args: gen.args, extraArgs: [String(baseSeed + r - 1)], timeLimitMs });
      if (gRun.status !== 'OK') {
        return { ok: false, phase: 'gen', status: gRun.status, round: r, roundsRun: r, stderr: gRun.stderr, compilerOutput: sol.compilerOutput };
      }
      const input = gRun.stdout;
      if (cancelled?.()) return stopped(r - 1);
      const bRun = runExecutable({ dir, cmd: brute.cmd, args: brute.args, stdin: input, timeLimitMs });
      if (bRun.status !== 'OK') {
        return { ok: false, phase: 'brute', status: bRun.status, round: r, roundsRun: r, input, stderr: bRun.stderr, compilerOutput: sol.compilerOutput };
      }
      if (cancelled?.()) return stopped(r - 1);
      const sRun = runExecutable({ dir, cmd: sol.cmd, args: sol.args, stdin: input, timeLimitMs });
      if (sRun.status !== 'OK') {
        return { ok: false, phase: 'sol', status: sRun.status, round: r, roundsRun: r, input, expected: bRun.stdout, got: sRun.stdout, stderr: sRun.stderr, compilerOutput: sol.compilerOutput };
      }
      if (!outputsMatch(sRun.stdout, bRun.stdout)) {
        return { ok: false, phase: 'diff', status: 'WA', round: r, roundsRun: r, input, expected: bRun.stdout, got: sRun.stdout, compilerOutput: sol.compilerOutput };
      }
    }
    return {
      ok: true,
      phase: 'done',
      status: 'PASS',
      roundsRun: maxRounds,
      totalMs: Math.round(performance.now() - t0),
      compilerOutput: sol.compilerOutput
    };
  } finally {
    cleanupDir(dir);
  }
}

export { extractSamplesFromHtml, extractSamplesFromText, judgeNote } from './ide-samples.js';

/* Each pack's summary is kept until its tests.json changes: reading them all takes about a second. */
const packSummaries = new Map();

export function listLearnPracticePacks(rootDir) {
  const workDir = path.join(rootDir, 'learn', 'work');
  if (!existsSync(workDir)) return [];
  const packs = [];
  for (const entry of readdirSync(workDir, { withFileTypes: true })) {
    if (!entry.isDirectory() || entry.name.startsWith('_')) continue;
    const testsPath = path.join(workDir, entry.name, 'Practice', 'tests.json');
    const file = statSync(testsPath, { throwIfNoEntry: false });
    if (!file) continue;
    const stamp = `${file.mtimeMs}:${file.size}`;
    let known = packSummaries.get(testsPath);
    if (known?.stamp !== stamp) {
      known = { stamp, pack: null };
      try {
        const items = JSON.parse(readFileSync(testsPath, 'utf8'));
        if (Array.isArray(items) && items.length > 0) {
          known.pack = {
            articleId: entry.name,
            tasks: items.map((t) => ({
              id: String(t.id),
              title: String(t.title || `Task ${t.id}`),
              testCount: Array.isArray(t.tests) ? t.tests.length : 0
            }))
          };
        }
        packSummaries.set(testsPath, known);
      } catch {} // a half-written file is read again next time
    }
    if (known.pack) packs.push(known.pack);
  }
  packs.sort((a, b) => a.articleId.localeCompare(b.articleId));
  return packs;
}

export function getLearnPracticeTests(rootDir, articleId, taskId) {
  if (!/^[A-Z]{2,5}-\d{2}$/.test(String(articleId || ''))) {
    throw new Error('Invalid Learn article ID.');
  }
  const workRoot = path.resolve(rootDir, 'learn', 'work');
  const testsPath = path.resolve(workRoot, articleId, 'Practice', 'tests.json');
  if (!testsPath.startsWith(workRoot + path.sep) || !existsSync(testsPath)) {
    throw new Error(`No Practice tests found for ${articleId}.`);
  }
  const items = JSON.parse(readFileSync(testsPath, 'utf8'));
  const task = items.find((t) => String(t.id) === String(taskId).padStart(2, '0') || String(t.id) === String(taskId));
  if (!task || !Array.isArray(task.tests)) {
    throw new Error(`Task ${taskId} not found in ${articleId}.`);
  }
  // Mirror the bundled Practice/check.mjs rules, including fixed precision.
  const exact = ['LNG-02', 'LNG-07'].includes(articleId)
    || (articleId === 'LNG-03' && ['01', '03'].includes(String(task.id)));
  return {
    articleId,
    comparison: { floatTol: exact ? 0 : 1e-6, decimalsOnly: true },
    taskId: String(task.id),
    title: String(task.title || `Task ${task.id}`),
    tests: task.tests.map((t, i) => ({
      name: `Case ${i + 1}`,
      input: t.input ? String(t.input) + (t.noFinalLineEnd ? '' : '\n') : '',
      expected: String(t.expected ?? '')
    }))
  };
}

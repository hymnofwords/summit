/**
 * Compiles and runs the lab program (needs g++). Times are not checked, only results.
 * Run: node learn/quant/topics/S09/lab/check.mjs
 */

import assert from 'node:assert/strict';
import { execFileSync } from 'node:child_process';
import { mkdtempSync, rmSync } from 'node:fs';
import os from 'node:os';
import path from 'node:path';

const dir = mkdtempSync(path.join(os.tmpdir(), 'summit-s09-'));
try {
  const exe = path.join(dir, 'lab.exe');
  execFileSync('g++', ['-std=c++20', '-O2', '-Wall', '-Wextra', '-Werror', '-pthread', path.join(import.meta.dirname, 'threads.cpp'), '-o', exe], { stdio: 'inherit' });
  const out = execFileSync(exe, { encoding: 'utf8' });
  for (const line of ["PASS", "accepted 12, left 40", "20 identical", "= 1012500; read in the wrong order: 343084800"]) assert.ok(out.includes(line), `missing in the output: ${line}`);
} finally {
  rmSync(dir, { recursive: true, force: true });
}
console.log('S09 lab check PASS');

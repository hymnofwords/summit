/**
 * Compiles and runs the lab program (needs g++). Times are not checked, only results.
 * Run: node learn/quant/topics/S10/lab/check.mjs
 */

import assert from 'node:assert/strict';
import { execFileSync } from 'node:child_process';
import { mkdtempSync, rmSync } from 'node:fs';
import os from 'node:os';
import path from 'node:path';

const dir = mkdtempSync(path.join(os.tmpdir(), 'summit-s10-'));
try {
  const exe = path.join(dir, 'lab.exe');
  execFileSync('g++', ['-std=c++20', '-O2', '-Wall', '-Wextra', '-Werror', '-pthread', path.join(import.meta.dirname, 'book.cpp'), '-o', exe], { stdio: 'inherit' });
  const out = execFileSync(exe, { encoding: 'utf8' });
  for (const line of ["PASS", "compared 1000000 messages in 200 runs: no difference"]) assert.ok(out.includes(line), `missing in the output: ${line}`);
} finally {
  rmSync(dir, { recursive: true, force: true });
}
console.log('S10 lab check PASS');

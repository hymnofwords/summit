/**
 * Compiles and runs the lab program (needs g++). Times are not checked, only results.
 * Run: node learn/quant/topics/S08/lab/check.mjs
 */

import assert from 'node:assert/strict';
import { execFileSync } from 'node:child_process';
import { mkdtempSync, rmSync } from 'node:fs';
import os from 'node:os';
import path from 'node:path';

const dir = mkdtempSync(path.join(os.tmpdir(), 'summit-s08-'));
try {
  const exe = path.join(dir, 'lab.exe');
  execFileSync('g++', ['-std=c++20', '-O2', '-Wall', '-Wextra', '-Werror', '-pthread', path.join(import.meta.dirname, 'fast.cpp'), '-o', exe], { stdio: 'inherit' });
  const out = execFileSync(exe, { encoding: 'utf8' });
  for (const line of ["PASS", "copies 1, moves 1", "moved 21 times"]) assert.ok(out.includes(line), `missing in the output: ${line}`);
} finally {
  rmSync(dir, { recursive: true, force: true });
}
console.log('S08 lab check PASS');

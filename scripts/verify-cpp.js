import { execFileSync } from 'node:child_process';
import { mkdirSync, rmSync } from 'node:fs';
import path from 'node:path';
import { fileURLToPath } from 'node:url';

const root = path.resolve(path.dirname(fileURLToPath(import.meta.url)), '..');
const buildDir = path.join(root, '.cpp-build');
mkdirSync(buildDir, { recursive: true });

const targets = [
  { name: 'A01_CheckSum', src: 'cpp/A01/CheckSum.cpp', ref: 'cpp/A01/Sum.cpp', sampleIn: '3\n3 -2 9\n', sampleOut: '10' },
  { name: 'A02_CheckWeird', src: 'cpp/A02/CheckWeirdAlgorithm.cpp', ref: 'cpp/A02/WeirdAlgorithm.cpp', sampleIn: '3\n', sampleOut: '3 10 5 16 8 4 2 1' },
  { name: 'A03_CheckInc', src: 'cpp/A03/CheckIncreasingArray.cpp', ref: 'cpp/A03/IncreasingArray.cpp', sampleIn: '4\n8 3 7 10\n', sampleOut: '6' },
  { name: 'A04_CheckComp', src: 'cpp/A04/CheckComplexityLab.cpp', ref: 'cpp/A04/ComplexityLab.cpp', sampleIn: '4\n4 2 2 9\n', sampleOut: 'DUPLICATE' },
  { name: 'B08_CheckFactory', src: 'cpp/B08/CheckFactory.cpp', ref: 'cpp/B08/Factory.cpp', sampleIn: '3 7\n3 2 5\n', sampleOut: '8' }
];

try {
  for (const t of targets) {
    const checkBin = path.join(buildDir, `${t.name}.exe`);
    const refBin = path.join(buildDir, `${t.name}_ref.exe`);
    execFileSync('g++', ['-std=c++20', '-O2', '-Wall', '-Wextra', '-Werror', path.join(root, t.src), '-o', checkBin], { stdio: 'inherit' });
    const out = execFileSync(checkBin, [], { encoding: 'utf8' }).trim();
    console.log(`[${t.name}] ${out}`);

    execFileSync('g++', ['-std=c++20', '-O2', '-Wall', '-Wextra', '-Werror', path.join(root, t.ref), '-o', refBin], { stdio: 'inherit' });
    const sample = execFileSync(refBin, [], { input: t.sampleIn, encoding: 'utf8' }).trim();
    if (!sample.startsWith(t.sampleOut)) {
      throw new Error(`Sample mismatch for ${t.ref}: expected "${t.sampleOut}", got "${sample}"`);
    }
    console.log(`[${t.name}_ref] sample verified -> "${sample}"`);
  }
  console.log('ALL 5 C++20 reference implementations and differential test harnesses PASSED.');
} finally {
  rmSync(buildDir, { recursive: true, force: true });
}

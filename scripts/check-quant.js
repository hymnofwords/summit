/**
 * scripts/check-quant.js — Per-topic validator & evidence check for Summit Quant Trading.
 *
 * Usage:
 *   node scripts/check-quant.js                  Validate all authored topics
 *   node scripts/check-quant.js --topic A01      Validate a single topic and its fixture/lab
 *   node scripts/check-quant.js --python <exe>   Run Python labs with this interpreter (default: python on PATH)
 *
 * Python labs need Python 3.12 or newer with numpy and pandas. Reading the lessons needs neither.
 */

import { existsSync, readFileSync, readdirSync } from 'node:fs';
import { execFileSync } from 'node:child_process';
import path from 'node:path';
import { fileURLToPath } from 'node:url';
import { validateAuthoredTopic } from './build-quant.js';

const ROOT = path.resolve(path.dirname(fileURLToPath(import.meta.url)), '..');
const QUANT_DIR = path.join(ROOT, 'learn', 'quant');

function main() {
  const args = process.argv.slice(2);
  const topicIdx = args.indexOf('--topic');
  const onlyTopic = topicIdx >= 0 && args[topicIdx + 1] ? args[topicIdx + 1].toUpperCase() : null;

  const curPath = path.join(QUANT_DIR, 'curriculum.json');
  const srcPath = path.join(QUANT_DIR, 'sources.public.json');
  if (!existsSync(curPath) || !existsSync(srcPath)) {
    console.error('Missing learn/quant/curriculum.json or sources.public.json. Run: node scripts/build-quant.js --extract');
    process.exit(1);
  }
  const curriculum = JSON.parse(readFileSync(curPath, 'utf8'));
  const sources = JSON.parse(readFileSync(srcPath, 'utf8'));
  const curMap = new Map(curriculum.topics.map((t) => [t.id, t]));
  const unitMap = new Map(sources.units.map((u) => [u.code, u]));

  const topicsDir = path.join(QUANT_DIR, 'topics');
  if (!existsSync(topicsDir)) {
    console.log('No authored Quant topics yet.');
    return;
  }

  const ids = onlyTopic
    ? [onlyTopic]
    : readdirSync(topicsDir, { withFileTypes: true }).filter((d) => d.isDirectory()).map((d) => d.name).sort();

  // Lab wrappers call "python", so the chosen interpreter's folder goes first on PATH.
  const pyIdx = args.indexOf('--python');
  const python = pyIdx >= 0 && args[pyIdx + 1] ? path.resolve(args[pyIdx + 1]) : 'python';
  const pathKey = Object.keys(process.env).find((k) => k.toUpperCase() === 'PATH') || 'PATH';
  const env = { ...process.env, PYTHON: python, PYTHONIOENCODING: 'utf-8' };
  if (path.isAbsolute(python)) env[pathKey] = `${path.dirname(python)}${path.delimiter}${process.env[pathKey] || ''}`;
  try {
    execFileSync(python, ['-c', 'import sys, numpy, pandas; assert sys.version_info >= (3, 12)'], { stdio: 'pipe', env });
  } catch {
    console.error(`Python labs cannot run: "${python}" needs Python 3.12 or newer with numpy and pandas. Install them, or pass --python <path to python.exe>.`);
    process.exit(1);
  }

  const errors = [];
  for (const id of ids) {
    const dir = path.join(topicsDir, id);
    if (!existsSync(dir)) {
      errors.push(`${id}: topic directory does not exist`);
      continue;
    }
    errors.push(...validateAuthoredTopic(dir, id, curMap, unitMap));

    // Check claim ledger references valid source units
    const claimsPath = path.join(dir, 'evidence', 'claims.json');
    if (existsSync(claimsPath)) {
      try {
        const claims = JSON.parse(readFileSync(claimsPath, 'utf8'));
        for (const c of claims.claims || []) {
          if (c.sourceType === 'book' && c.sourceCode && !unitMap.has(c.sourceCode)) {
            errors.push(`${id}: claim "${c.id}" cites unknown source unit "${c.sourceCode}"`);
          }
          if (!c.disposition || !['teach', 'apply', 'link', 'reference', 'historical', 'exclude', 'blocked', 'original'].includes(c.disposition)) {
            errors.push(`${id}: claim "${c.id}" has invalid disposition "${c.disposition}"`);
          }
        }
      } catch (err) {
        errors.push(`${id}: invalid evidence/claims.json (${err.message})`);
      }
    }

    // Run the lab self-check. Some of these call Python themselves.
    const jsCheck = path.join(dir, 'lab', 'check.mjs');
    if (existsSync(jsCheck)) {
      try {
        execFileSync(process.execPath, [jsCheck], { cwd: dir, stdio: 'pipe', env });
      } catch (err) {
        errors.push(`${id}: lab/check.mjs failed: ${err.stderr?.toString() || err.message}`);
      }
    }

    // Learners without Python read lab/output.txt, so it must be what the script prints today.
    const recorded = path.join(dir, 'lab', 'output.txt');
    const labJson = path.join(dir, 'lab', 'lab.json');
    if (existsSync(recorded) && existsSync(labJson)) {
      try {
        const script = path.join(dir, 'lab', path.basename(JSON.parse(readFileSync(labJson, 'utf8')).script));
        const norm = (t) => t.replace(/\r\n/g, '\n').trim();
        if (norm(execFileSync(python, [script], { cwd: dir, stdio: 'pipe', env }).toString()) !== norm(readFileSync(recorded, 'utf8'))) {
          errors.push(`${id}: lab/output.txt is not what the script prints now`);
        }
      } catch (err) {
        errors.push(`${id}: could not refresh lab/output.txt: ${err.stderr?.toString() || err.message}`);
      }
    }
  }

  if (errors.length > 0) {
    console.error(`Quant check FAILED (${errors.length} error${errors.length === 1 ? '' : 's'}):`);
    for (const e of errors) console.error('  -', e);
    process.exit(1);
  }
  console.log(`Quant check PASS · verified ${ids.length} topic(s): ${ids.join(', ')}`);
}

main();

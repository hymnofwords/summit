/**
 * Checks whether your local reference book copies (CP/CS and Quant Trading) are present
 * and named as expected by Summit 2.0.
 *
 * Usage:
 *   node scripts/check-books.js          # checks source-mode folders (SUMMIT_BOOKS_DIR / ../Books)
 *   node scripts/check-books.js --app    # checks Windows app folder (%LOCALAPPDATA%\Summit2\Books)
 *   node scripts/check-books.js --json   # prints machine-readable JSON summary
 *
 * Reference books are never committed to Git or bundled in Summit.exe.
 * All Learn and Quant Trading lessons work without them.
 */

import { existsSync, readdirSync, readFileSync } from 'node:fs';
import os from 'node:os';
import path from 'node:path';
import { fileURLToPath } from 'node:url';

const ROOT = path.resolve(path.dirname(fileURLToPath(import.meta.url)), '..');
const args = new Set(process.argv.slice(2));
const useAppDir = args.has('--app');
const asJson = args.has('--json');

const localAppData = process.env.LOCALAPPDATA || path.join(os.homedir(), 'AppData', 'Local');
const booksDir = useAppDir
  ? path.join(localAppData, 'Summit2', 'Books')
  : (process.env.SUMMIT_BOOKS_DIR || path.resolve(ROOT, '..', 'Books'));

const quantBooksDir = useAppDir
  ? path.join(localAppData, 'Summit2', 'Books', 'Quant')
  : (process.env.SUMMIT_QUANT_BOOKS_DIR
      || (process.env.SUMMIT_BOOKS_DIR && path.join(process.env.SUMMIT_BOOKS_DIR, 'Quant'))
      || path.resolve(ROOT, '..', 'Quant Trading', 'Books'));

function listFilesRecursive(dir) {
  if (!existsSync(dir)) return [];
  const results = [];
  for (const entry of readdirSync(dir, { recursive: true, withFileTypes: true })) {
    if (entry.isFile()) {
      results.push({
        name: entry.name,
        fullPath: path.join(entry.parentPath, entry.name)
      });
    }
  }
  return results;
}

// 1. Check main Learn / CP / CS books (learn/books.public.json)
const publicBooks = JSON.parse(readFileSync(path.join(ROOT, 'learn', 'books.public.json'), 'utf8'));
const booksFiles = listFilesRecursive(booksDir);
const booksByLower = new Map(booksFiles.map((f) => [f.name.toLowerCase(), f.name]));

const learnResults = publicBooks.books.map((book) => {
  const exact = existsSync(path.join(booksDir, book.file));
  const stem = book.file.replace(/\.[^.]+$/, '').toLowerCase();
  const fuzzy = !exact && booksFiles.some((f) => f.name.toLowerCase().startsWith(stem));
  const present = exact || booksByLower.has(book.file.toLowerCase()) || fuzzy;
  return {
    code: book.code,
    title: book.title,
    expectedFile: book.file,
    present
  };
});

// 2. Check Quant Trading books (learn/quant/sources.public.json)
const quantSources = JSON.parse(readFileSync(path.join(ROOT, 'learn', 'quant', 'sources.public.json'), 'utf8'));
const quantFiles = listFilesRecursive(quantBooksDir);

function findQuantBook(code, title) {
  const codeLower = code.toLowerCase();
  const num = code.replace(/^BK/i, '');
  const titleWords = title.toLowerCase().replace(/[^a-z0-9\s]/g, ' ').split(/\s+/).filter((w) => w.length >= 4);
  for (const f of quantFiles) {
    const lower = f.name.toLowerCase();
    if (lower.startsWith(`${codeLower} `) || lower.startsWith(`${codeLower}-`) || lower.startsWith(`${num} -`)) {
      return f.name;
    }
    if (titleWords.length >= 2 && titleWords.slice(0, 3).every((w) => lower.includes(w))) {
      return f.name;
    }
  }
  return null;
}

const quantResults = (quantSources.books || []).map((book) => {
  const matched = findQuantBook(book.code, book.title);
  return {
    code: book.code,
    title: book.title,
    shelf: book.shelf,
    present: Boolean(matched),
    matchedFile: matched
  };
});

const summary = {
  mode: useAppDir ? 'windows-app' : 'source',
  learnBooks: {
    dir: booksDir,
    exists: existsSync(booksDir),
    found: learnResults.filter((b) => b.present).length,
    total: learnResults.length,
    missing: learnResults.filter((b) => !b.present)
  },
  quantBooks: {
    dir: quantBooksDir,
    exists: existsSync(quantBooksDir),
    found: quantResults.filter((b) => b.present).length,
    total: quantResults.length,
    missing: quantResults.filter((b) => !b.present)
  }
};

if (asJson) {
  console.log(JSON.stringify(summary, null, 2));
  process.exit(0);
}

console.log(`Summit 2.0 Reference Book Check (${summary.mode} mode)`);
console.log('='.repeat(56));
console.log(`\nLearn & CP Books: ${summary.learnBooks.found}/${summary.learnBooks.total} found`);
console.log(`  Folder: ${summary.learnBooks.dir} (${summary.learnBooks.exists ? 'exists' : 'not found'})`);
if (summary.learnBooks.missing.length) {
  console.log('  Missing:');
  for (const b of summary.learnBooks.missing) {
    console.log(`    - [${b.code}] ${b.title}`);
    console.log(`      Expected: ${b.expectedFile}`);
  }
}

console.log(`\nQuant Trading Books: ${summary.quantBooks.found}/${summary.quantBooks.total} found`);
console.log(`  Folder: ${summary.quantBooks.dir} (${summary.quantBooks.exists ? 'exists' : 'not found'})`);
if (summary.quantBooks.missing.length) {
  console.log('  Missing:');
  for (const b of summary.quantBooks.missing) {
    console.log(`    - [${b.code}] ${b.title} (${b.shelf})`);
  }
}

console.log('\nNote: Reference books are optional — all Learn, DSA, and Quant lessons work without them.');

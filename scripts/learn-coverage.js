/**
 * Coverage matrix parser & validator (LEARN-ARCHITECTURE §6.7, §8.2 step 9, N-L6).
 * Reads learn/coverage/{ladder,modules,books,cf-tags,cses,acl}.csv and validates every target.
 */

import { existsSync, readFileSync } from 'node:fs';
import path from 'node:path';

export function parseCsv(text) {
  const rows = [];
  const src = String(text || '').replace(/\r\n/g, '\n');
  let i = 0;
  const n = src.length;
  let lineNum = 1;

  while (i < n) {
    // Skip blank trailing lines
    if (src[i] === '\n') { i++; lineNum++; continue; }
    const startLine = lineNum;
    const fields = [];
    while (i < n) {
      let val = '';
      if (src[i] === '"') {
        i++;
        while (i < n) {
          if (src[i] === '"' && src[i + 1] === '"') { val += '"'; i += 2; }
          else if (src[i] === '"') { i++; break; }
          else {
            if (src[i] === '\n') lineNum++;
            val += src[i++];
          }
        }
        while (i < n && src[i] !== ',' && src[i] !== '\n') i++;
      } else {
        while (i < n && src[i] !== ',' && src[i] !== '\n') val += src[i++];
      }
      fields.push(val.trim());
      if (i < n && src[i] === ',') {
        i++;
        if (i === n || src[i] === '\n') fields.push('');
        continue;
      }
      if (i < n && src[i] === '\n') { i++; lineNum++; }
      break;
    }
    if (fields.length > 0 && fields.some((f) => f !== '')) {
      rows.push({ line: startLine, fields });
    }
  }
  if (rows.length === 0) return { headers: [], records: [] };
  const headers = rows[0].fields;
  const records = rows.slice(1).map((r) => {
    const obj = { _line: r.line };
    headers.forEach((h, idx) => { obj[h] = r.fields[idx] ?? ''; });
    return obj;
  });
  return { headers, records };
}

function splitSemi(val) {
  return String(val || '').split(';').map((s) => s.trim()).filter(Boolean);
}

/**
 * Load and validate coverage matrices under <learnDir>/coverage/.
 */
export function evaluateCoverage({
  learnDir,
  strict = false,
  resolveTarget,
  booksByCode,
  ladderData = null,
  validModuleIds = new Set(),
  articlesList = []
}) {
  const covDir = path.join(learnDir, 'coverage');
  const errors = [];
  const warnings = [];
  const report = {
    ladder: { mapped: 0, unmapped: 0, total: 0 },
    modules: { mapped: 0, unmapped: 0, total: 0 },
    books: { mapped: 0, unmapped: 0, total: 0 },
    cfTags: { rows: 0 },
    cses: { rows: 0 },
    acl: { rows: 0 }
  };

  const ladderLinks = new Map(); // day -> string[]
  const moduleLinks = [];        // { moduleId, targetId, ord }
  const tagMap = [];             // { cfTag, targetId, ord }
  const csesMap = [];            // { csesSection, targetId, ord }
  const aclMap = [];             // { aclModule, targetId, ord }

  const pushIssue = (msg, file, line, rule = 'coverage') => {
    const entry = { file, line, col: 1, rule, message: msg };
    if (strict) errors.push(entry);
    else warnings.push(entry);
  };

  const checkTarget = (rawId, file, line) => {
    const resolved = resolveTarget(rawId);
    if (!resolved) {
      errors.push({ file, line, col: 1, rule: 'coverage-broken-target', message: `Unknown Learn target "${rawId}" in coverage matrix.` });
      return null;
    }
    return resolved.id;
  };

  // 1. ladder.csv (day,learnText,sectionIds)
  const ladderCsvPath = path.join(covDir, 'ladder.csv');
  if (existsSync(ladderCsvPath)) {
    const rel = path.relative(learnDir, ladderCsvPath).replaceAll('\\', '/');
    const { records } = parseCsv(readFileSync(ladderCsvPath, 'utf8'));
    report.ladder.total = records.length;
    for (const r of records) {
      const day = Number(r.day);
      if (!Number.isInteger(day) || day < 1) {
        errors.push({ file: rel, line: r._line, col: 1, rule: 'coverage-invalid-day', message: `Invalid ladder day "${r.day}".` });
        continue;
      }
      const targets = splitSemi(r.sectionIds);
      if (targets.length === 0) {
        report.ladder.unmapped++;
        pushIssue(`Unmapped ladder day ${day} ("${r.learnText || ''}").`, rel, r._line, 'coverage-unmapped');
        continue;
      }
      const validIds = [];
      for (const t of targets) {
        const id = checkTarget(t, rel, r._line);
        if (id) validIds.push(id);
      }
      if (validIds.length > 0) {
        ladderLinks.set(day, validIds);
        report.ladder.mapped++;
      }
    }
  }

  // 2. modules.csv (moduleId,articleIds,sectionIds)
  const modulesCsvPath = path.join(covDir, 'modules.csv');
  if (existsSync(modulesCsvPath)) {
    const rel = path.relative(learnDir, modulesCsvPath).replaceAll('\\', '/');
    const { records } = parseCsv(readFileSync(modulesCsvPath, 'utf8'));
    report.modules.total = records.length;
    for (const r of records) {
      const modId = (r.moduleId || '').trim();
      if (validModuleIds.size > 0 && !validModuleIds.has(modId)) {
        errors.push({ file: rel, line: r._line, col: 1, rule: 'unknown-module', message: `Unknown module ID "${modId}" in modules.csv.` });
        continue;
      }
      const targets = [...splitSemi(r.articleIds), ...splitSemi(r.sectionIds)];
      if (targets.length === 0) {
        report.modules.unmapped++;
        pushIssue(`Unmapped curriculum module "${modId}".`, rel, r._line, 'coverage-unmapped');
        continue;
      }
      let ord = 0;
      for (const t of targets) {
        const id = checkTarget(t, rel, r._line);
        if (id) moduleLinks.push({ moduleId: modId, targetId: id, ord: ++ord });
      }
      report.modules.mapped++;
    }
  }

  // Also derive moduleLinks & tagMap from article.json metadata if not already listed
  const seenModPairs = new Set(moduleLinks.map((m) => `${m.moduleId}|${m.targetId}`));
  for (const art of articlesList) {
    for (const modId of (art.modules || [])) {
      const key = `${modId}|${art.id}`;
      if (!seenModPairs.has(key)) {
        seenModPairs.add(key);
        moduleLinks.push({ moduleId: modId, targetId: art.id, ord: moduleLinks.length + 1 });
      }
    }
  }

  // 3. books.csv (bookCode,bookmarkTitle,pdfPage,target)
  const booksCsvPath = path.join(covDir, 'books.csv');
  if (existsSync(booksCsvPath)) {
    const rel = path.relative(learnDir, booksCsvPath).replaceAll('\\', '/');
    const { records } = parseCsv(readFileSync(booksCsvPath, 'utf8'));
    report.books.total = records.length;
    for (const r of records) {
      const code = (r.bookCode || '').trim();
      const book = booksByCode.get(code);
      if (!book) {
        errors.push({ file: rel, line: r._line, col: 1, rule: 'unknown-book', message: `Unknown book code "${code}" in books.csv.` });
        continue;
      }
      const pg = r.pdfPage ? Number(r.pdfPage) : null;
      if (book.kind === 'pdf' && pg !== null && book.pageCount && (pg < 1 || pg > book.pageCount)) {
        errors.push({ file: rel, line: r._line, col: 1, rule: 'page-out-of-range', message: `Book ${code} page ${pg} out of range 1..${book.pageCount}.` });
      }
      const target = (r.target || '').trim();
      if (!target) {
        report.books.unmapped++;
        pushIssue(`Unmapped book bookmark ${code} "${r.bookmarkTitle || ''}".`, rel, r._line, 'coverage-unmapped');
        continue;
      }
      if (target.startsWith('NONCONCEPT:')) {
        report.books.mapped++;
        continue;
      }
      for (const t of splitSemi(target)) checkTarget(t, rel, r._line);
      report.books.mapped++;
    }
  }

  // 4. cf-tags.csv (cfTag,targetIds)
  const cfTagsPath = path.join(covDir, 'cf-tags.csv');
  if (existsSync(cfTagsPath)) {
    const rel = path.relative(learnDir, cfTagsPath).replaceAll('\\', '/');
    const { records } = parseCsv(readFileSync(cfTagsPath, 'utf8'));
    report.cfTags.rows = records.length;
    for (const r of records) {
      const tag = (r.cfTag || r.tag || '').trim().toLowerCase();
      if (!tag) continue;
      let ord = 0;
      for (const t of splitSemi(r.targetIds || r.targets)) {
        const id = checkTarget(t, rel, r._line);
        if (id) tagMap.push({ cfTag: tag, targetId: id, ord: ++ord });
      }
    }
  }
  // Supplement tagMap from article.json cfTags
  const seenTagPairs = new Set(tagMap.map((x) => `${x.cfTag}|${x.targetId}`));
  for (const art of articlesList) {
    for (const rawTag of (art.cfTags || [])) {
      const tag = String(rawTag).trim().toLowerCase();
      if (!tag) continue;
      const key = `${tag}|${art.id}`;
      if (!seenTagPairs.has(key)) {
        seenTagPairs.add(key);
        tagMap.push({ cfTag: tag, targetId: art.id, ord: tagMap.length + 1 });
      }
    }
  }

  // 5. cses.csv (csesSection,targetIds)
  const csesPath = path.join(covDir, 'cses.csv');
  if (existsSync(csesPath)) {
    const rel = path.relative(learnDir, csesPath).replaceAll('\\', '/');
    const { records } = parseCsv(readFileSync(csesPath, 'utf8'));
    report.cses.rows = records.length;
    for (const r of records) {
      const sec = (r.csesSection || r.section || '').trim();
      if (!sec) continue;
      let ord = 0;
      for (const t of splitSemi(r.targetIds || r.targets)) {
        const id = checkTarget(t, rel, r._line);
        if (id) csesMap.push({ csesSection: sec, targetId: id, ord: ++ord });
      }
    }
  }

  // 6. acl.csv (aclModule,targetIds)
  const aclPath = path.join(covDir, 'acl.csv');
  if (existsSync(aclPath)) {
    const rel = path.relative(learnDir, aclPath).replaceAll('\\', '/');
    const { records } = parseCsv(readFileSync(aclPath, 'utf8'));
    report.acl.rows = records.length;
    for (const r of records) {
      const mod = (r.aclModule || r.module || '').trim();
      if (!mod) continue;
      let ord = 0;
      for (const t of splitSemi(r.targetIds || r.targets)) {
        const id = checkTarget(t, rel, r._line);
        if (id) aclMap.push({ aclModule: mod, targetId: id, ord: ++ord });
      }
    }
  }

  return {
    ladderLinks,
    moduleLinks,
    tagMap,
    csesMap,
    aclMap,
    report,
    errors,
    warnings
  };
}

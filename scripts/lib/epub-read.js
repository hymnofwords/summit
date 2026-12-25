/**
 * scripts/lib/epub-read.js — Zero-dependency read-only ZIP/EPUB entry reader
 * and HTML/XHTML sanitizer for Summit Quant Trading local reference books.
 *
 * Uses only node:fs and node:zlib. Never exposes host filesystem paths.
 */

import { openSync, readSync, fstatSync, closeSync } from 'node:fs';
import { inflateRawSync } from 'node:zlib';

const EOCD_SIG = 0x06054b50;
const CDFH_SIG = 0x02014b50;
const LFH_SIG = 0x04034b50;

function isSafeZipTarget(name) {
  if (!name || typeof name !== 'string') return false;
  if (name.includes('\0') || name.startsWith('/') || name.startsWith('\\')) return false;
  if (/^[a-zA-Z]:/.test(name)) return false;
  const parts = name.replaceAll('\\', '/').split('/');
  return !parts.some((p) => p === '..');
}

function readRange(fd, offset, length) {
  const buf = Buffer.allocUnsafe(length);
  const read = readSync(fd, buf, 0, length, offset);
  return read === length ? buf : buf.subarray(0, read);
}

/** List entry names inside a ZIP/EPUB file using Central Directory headers. */
export function listZipEntries(zipPath) {
  const fd = openSync(zipPath, 'r');
  try {
    const size = fstatSync(fd).size;
    const tailLen = Math.min(size, 65557);
    const tail = readRange(fd, size - tailLen, tailLen);
    let eocdPos = -1;
    for (let i = tail.length - 22; i >= 0; i--) {
      if (tail.readUInt32LE(i) === EOCD_SIG) { eocdPos = i; break; }
    }
    if (eocdPos === -1) return [];
    const cdSize = tail.readUInt32LE(eocdPos + 12);
    const cdOffset = tail.readUInt32LE(eocdPos + 16);
    if (cdOffset + cdSize > size) return [];
    const cd = readRange(fd, cdOffset, cdSize);
    const entries = [];
    let p = 0;
    while (p + 46 <= cd.length && cd.readUInt32LE(p) === CDFH_SIG) {
      const method = cd.readUInt16LE(p + 10);
      const compSize = cd.readUInt32LE(p + 20);
      const uncompSize = cd.readUInt32LE(p + 24);
      const nameLen = cd.readUInt16LE(p + 28);
      const extraLen = cd.readUInt16LE(p + 30);
      const commentLen = cd.readUInt16LE(p + 32);
      const localOffset = cd.readUInt32LE(p + 42);
      const name = cd.subarray(p + 46, p + 46 + nameLen).toString('utf8');
      entries.push({ name, method, compSize, uncompSize, localOffset });
      p += 46 + nameLen + extraLen + commentLen;
    }
    return entries;
  } finally {
    closeSync(fd);
  }
}

/** Extract a single UTF-8 entry matching targetSuffix (exact, path suffix, or basename). */
export function readZipEntry(zipPath, targetSuffix) {
  if (!isSafeZipTarget(targetSuffix)) return null;
  const norm = targetSuffix.replaceAll('\\', '/').replace(/^\/+/, '');
  const base = norm.split('/').pop();
  const entries = listZipEntries(zipPath);
  const hit = entries.find((e) => e.name === norm)
    || entries.find((e) => e.name.endsWith('/' + norm))
    || entries.find((e) => e.name.split('/').pop() === base);
  if (!hit) return null;
  if (hit.method !== 0 && hit.method !== 8) {
    throw new Error(`Unsupported ZIP compression method ${hit.method}`);
  }
  const fd = openSync(zipPath, 'r');
  try {
    const lfh = readRange(fd, hit.localOffset, 30);
    if (lfh.length < 30 || lfh.readUInt32LE(0) !== LFH_SIG) return null;
    const lfhNameLen = lfh.readUInt16LE(26);
    const lfhExtraLen = lfh.readUInt16LE(28);
    const dataOffset = hit.localOffset + 30 + lfhNameLen + lfhExtraLen;
    const comp = readRange(fd, dataOffset, hit.compSize);
    const raw = hit.method === 0 ? comp : inflateRawSync(comp);
    return raw.toString('utf8');
  } finally {
    closeSync(fd);
  }
}

function escapeHtmlText(s) {
  return String(s ?? '').replaceAll('&', '&amp;').replaceAll('<', '&lt;').replaceAll('>', '&gt;').replaceAll('"', '&quot;');
}

/** Sanitize extracted XHTML/HTML into a safe standalone offline read-only page keeping id="..." anchors. */
export function sanitizeBookHtml(rawHtml, { title = 'Reference Chapter', bookCode = '', locatorLabel = '' } = {}) {
  let body = String(rawHtml ?? '');
  const bodyMatch = /<body\b[^>]*>([\s\S]*?)<\/body>/i.exec(body);
  if (bodyMatch) body = bodyMatch[1];

  // Remove executable / active / external-embed tags completely
  body = body
    .replace(/<script\b[^>]*>[\s\S]*?<\/script>/gi, '')
    .replace(/<iframe\b[^>]*>[\s\S]*?<\/iframe>/gi, '')
    .replace(/<object\b[^>]*>[\s\S]*?<\/object>/gi, '')
    .replace(/<embed\b[^>]*\/?>/gi, '')
    .replace(/<style\b[^>]*>[\s\S]*?<\/style>/gi, '')
    .replace(/<link\b[^>]*\/?>/gi, '')
    .replace(/<meta\b[^>]*\/?>/gi, '')
    .replace(/\s+on[a-z]+\s*=\s*(?:"[^"]*"|'[^']*'|[^\s>]+)/gi, '')
    .replace(/\s+(?:href|src)\s*=\s*(?:"\s*javascript:[^"]*"|'\s*javascript:[^']*')/gi, '');

  const header = [bookCode, locatorLabel].filter(Boolean).join(' · ');
  return `<!doctype html>
<html lang="en">
<head>
<meta charset="utf-8">
<meta name="viewport" content="width=device-width,initial-scale=1">
<title>${escapeHtmlText(title)}</title>
<style>
  :root { color-scheme: light dark; }
  body { font-family: Georgia, "Times New Roman", serif; line-height: 1.6; max-width: 74ch; margin: 0 auto; padding: 20px 24px 64px; }
  .summit-ref-bar { font-family: system-ui, -apple-system, sans-serif; font-size: 12px; opacity: 0.8; border-bottom: 1px solid #9994; padding-bottom: 8px; margin-bottom: 20px; }
  pre, code { font-family: ui-monospace, SFMono-Regular, Menlo, monospace; font-size: 0.9em; }
  pre { overflow-x: auto; padding: 10px 12px; border: 1px solid #9994; border-radius: 6px; }
  table { border-collapse: collapse; width: 100%; overflow-x: auto; display: block; margin: 12px 0; }
  th, td { border: 1px solid #9994; padding: 6px 8px; text-align: left; }
  img { max-width: 100%; height: auto; }
</style>
</head>
<body>
<div class="summit-ref-bar">Local read-only reference · ${escapeHtmlText(header || title)}</div>
${body}
</body>
</html>`;
}

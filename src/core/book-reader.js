/**
 * Zero-dependency Book Reader back end (LEARN-ARCHITECTURE §12).
 * - Safe path resolution (strictly inside booksDir via path.relative)
 * - Streaming PDF server with HTTP Range support (206 / 416 / 200) and iframe framing headers
 * - PDF page counter (handles classic page trees & FlateDecode object streams)
 * - Zero-dependency ZIP + EPUB reader (on-demand central directory reading + strict chapter sanitisation)
 */

import { closeSync, createReadStream, existsSync, openSync, readFileSync, readSync, statSync } from 'node:fs';
import path from 'node:path';
import { inflateRawSync, inflateSync } from 'node:zlib';
import { sanitizeSvg } from '../../scripts/lib/svg-sanitize.js';

export function resolveSafeSubpath(baseDir, relFile) {
  if (!baseDir || !relFile || typeof relFile !== 'string') return null;
  const resolvedBase = path.resolve(baseDir);
  const resolved = path.resolve(resolvedBase, relFile);
  const rel = path.relative(resolvedBase, resolved);
  if (!rel || rel.startsWith('..') || path.isAbsolute(rel)) return null;
  return resolved;
}

// ==================== PDF PAGE COUNTING ====================

export function countPdfPages(filePath) {
  const buf = readFileSync(filePath);
  const latin = buf.toString('latin1');

  // Helper: extract root /Pages object number from /Root -> /Catalog -> /Pages N 0 R
  const catalogPagesCounts = [];
  const rootPagesMatch = latin.match(/\/Type\s*\/Pages\b(?![\s\S]{0,200}?\/Parent\b)[\s\S]{0,400}?\/Count\s+(\d+)/g);
  if (rootPagesMatch) {
    for (const m of rootPagesMatch) {
      const c = m.match(/\/Count\s+(\d+)/);
      if (c) catalogPagesCounts.push(Number(c[1]));
    }
  }

  // Also check /Count before /Type /Pages (some PDF writers emit /Count first)
  const allPagesDicts = latin.match(/<<[^>]{0,600}?\/Type\s*\/Pages\b[^>]{0,600}?>>/g) || [];
  for (const dict of allPagesDicts) {
    if (/\/Parent\b/.test(dict)) continue;
    const c = dict.match(/\/Count\s+(\d+)/);
    if (c) catalogPagesCounts.push(Number(c[1]));
  }

  if (catalogPagesCounts.length > 0) {
    return Math.max(...catalogPagesCounts);
  }

  // Check compressed PDF 1.5+ /ObjStm streams (FlateDecode) for /Type /Pages /Count N
  const objStmCounts = [];
  const objStmRe = /<<[^>]*\/Type\s*\/ObjStm[^>]*>>\s*stream\r?\n/g;
  let match;
  while ((match = objStmRe.exec(latin)) !== null) {
    const start = match.index + match[0].length;
    const endIdx = latin.indexOf('endstream', start);
    if (endIdx <= start) continue;
    try {
      const rawStream = buf.subarray(start, endIdx);
      const dec = inflateSync(rawStream).toString('latin1');
      const dicts = dec.match(/<<[^>]{0,600}?\/Type\s*\/Pages\b[^>]{0,600}?>>/g) || [];
      for (const dict of dicts) {
        if (/\/Parent\b/.test(dict)) continue;
        const c = dict.match(/\/Count\s+(\d+)/);
        if (c) objStmCounts.push(Number(c[1]));
      }
    } catch {
      // ignore non-flate or partial streams
    }
  }
  if (objStmCounts.length > 0) {
    return Math.max(...objStmCounts);
  }

  // Fallback: largest /Count N inside any /Type /Pages dict or count /Type /Page leaf objects
  const anyPagesCounts = allPagesDicts
    .map((d) => d.match(/\/Count\s+(\d+)/))
    .filter(Boolean)
    .map((m) => Number(m[1]));
  if (anyPagesCounts.length > 0) {
    return Math.max(...anyPagesCounts);
  }

  const leafPages = latin.match(/\/Type\s*\/Page\b(?!s)/g);
  return leafPages ? leafPages.length : 0;
}

// ==================== PDF RANGE STREAMING (§12.2) ====================

export function servePdfWithRange(req, res, filePath) {
  const st = statSync(filePath);
  const size = st.size;

  const baseHeaders = {
    'Content-Type': 'application/pdf',
    'Accept-Ranges': 'bytes',
    'Content-Disposition': 'inline',
    'Content-Security-Policy': "default-src 'none'; frame-ancestors 'self'",
    'X-Frame-Options': 'SAMEORIGIN',
    'Cache-Control': 'private, max-age=3600',
    'X-Content-Type-Options': 'nosniff'
  };

  const rangeHeader = req.headers.range;
  if (!rangeHeader || !rangeHeader.startsWith('bytes=')) {
    res.writeHead(200, { ...baseHeaders, 'Content-Length': String(size) });
    createReadStream(filePath).pipe(res);
    return;
  }

  const spec = rangeHeader.slice('bytes='.length).trim();
  // Multi-range requests fall back to 200 full file (§12.2)
  if (spec.includes(',')) {
    res.writeHead(200, { ...baseHeaders, 'Content-Length': String(size) });
    createReadStream(filePath).pipe(res);
    return;
  }

  const dashIdx = spec.indexOf('-');
  if (dashIdx === -1) {
    res.writeHead(416, { ...baseHeaders, 'Content-Range': `bytes */${size}` });
    res.end();
    return;
  }

  const startStr = spec.slice(0, dashIdx).trim();
  const endStr = spec.slice(dashIdx + 1).trim();

  let start;
  let end;
  if (startStr === '' && endStr !== '') {
    // Suffix range: bytes=-N
    const suffixLen = Number(endStr);
    if (!Number.isInteger(suffixLen) || suffixLen <= 0 || size === 0) {
      res.writeHead(416, { ...baseHeaders, 'Content-Range': `bytes */${size}` });
      res.end();
      return;
    }
    start = Math.max(0, size - suffixLen);
    end = size - 1;
  } else {
    start = Number(startStr);
    end = endStr === '' ? size - 1 : Number(endStr);
    if (!Number.isInteger(start) || !Number.isInteger(end) || start < 0 || start >= size || end < start) {
      res.writeHead(416, { ...baseHeaders, 'Content-Range': `bytes */${size}` });
      res.end();
      return;
    }
    if (end >= size) end = size - 1;
  }

  const chunkSize = end - start + 1;
  res.writeHead(206, {
    ...baseHeaders,
    'Content-Range': `bytes ${start}-${end}/${size}`,
    'Content-Length': String(chunkSize)
  });
  createReadStream(filePath, { start, end }).pipe(res);
}

// ==================== ZERO-DEPENDENCY ZIP READER ====================

export class ZipArchive {
  constructor(filePath) {
    this.filePath = filePath;
    this.fd = openSync(filePath, 'r');
    this.size = statSync(filePath).size;
    this.entries = new Map();
    this._readCentralDirectory();
  }

  _readSlice(offset, length) {
    const buf = Buffer.alloc(length);
    const bytesRead = readSync(this.fd, buf, 0, length, offset);
    return bytesRead === length ? buf : buf.subarray(0, bytesRead);
  }

  _readCentralDirectory() {
    const maxTail = Math.min(this.size, 65557);
    const tailOffset = this.size - maxTail;
    const tail = this._readSlice(tailOffset, maxTail);

    let eocdPos = -1;
    for (let i = tail.length - 22; i >= 0; i--) {
      if (tail.readUInt32LE(i) === 0x06054b50) {
        eocdPos = i;
        break;
      }
    }
    if (eocdPos === -1) {
      throw new Error('Invalid ZIP/EPUB archive: End of Central Directory not found.');
    }

    const totalEntries = tail.readUInt16LE(eocdPos + 10);
    const cdSize = tail.readUInt32LE(eocdPos + 12);
    const cdOffset = tail.readUInt32LE(eocdPos + 16);

    const cd = this._readSlice(cdOffset, cdSize);
    let pos = 0;
    for (let n = 0; n < totalEntries && pos + 46 <= cd.length; n++) {
      if (cd.readUInt32LE(pos) !== 0x02014b50) break;
      const flags = cd.readUInt16LE(pos + 8);
      const method = cd.readUInt16LE(pos + 10);
      const compSize = cd.readUInt32LE(pos + 20);
      const uncompSize = cd.readUInt32LE(pos + 24);
      const nameLen = cd.readUInt16LE(pos + 28);
      const extraLen = cd.readUInt16LE(pos + 30);
      const commentLen = cd.readUInt16LE(pos + 32);
      const localHeaderOffset = cd.readUInt32LE(pos + 42);
      const name = cd.subarray(pos + 46, pos + 46 + nameLen).toString('utf8');

      this.entries.set(name, {
        name,
        flags,
        method,
        compSize,
        uncompSize,
        localHeaderOffset
      });
      pos += 46 + nameLen + extraLen + commentLen;
    }
  }

  has(name) {
    return this.entries.has(name);
  }

  readEntry(name) {
    const entry = this.entries.get(name);
    if (!entry) return null;
    if ((entry.flags & 1) !== 0) {
      throw new Error(`Encrypted EPUB entry "${name}" is not supported.`);
    }
    if (entry.method !== 0 && entry.method !== 8) {
      throw new Error(`Unsupported ZIP compression method ${entry.method} for "${name}".`);
    }
    const lh = this._readSlice(entry.localHeaderOffset, 30);
    if (lh.readUInt32LE(0) !== 0x04034b50) {
      throw new Error(`Corrupt ZIP local header for "${name}".`);
    }
    const nameLen = lh.readUInt16LE(26);
    const extraLen = lh.readUInt16LE(28);
    const dataOffset = entry.localHeaderOffset + 30 + nameLen + extraLen;
    const raw = this._readSlice(dataOffset, entry.compSize);
    if (entry.method === 0) return raw;
    return inflateRawSync(raw);
  }

  close() {
    try { closeSync(this.fd); } catch {}
  }
}

// ==================== ZERO-DEPENDENCY EPUB READER (§12.3) ====================

function normalizePosix(p) {
  return path.posix.normalize(String(p || '').replaceAll('\\', '/')).replace(/^\/+/, '');
}

function decodeXmlEntities(str) {
  return String(str || '')
    .replaceAll('&amp;', '&')
    .replaceAll('&lt;', '<')
    .replaceAll('&gt;', '>')
    .replaceAll('&quot;', '"')
    .replaceAll('&#39;', "'")
    .replaceAll('&apos;', "'");
}

function parseXmlAttrs(attrStr) {
  const attrs = {};
  const re = /([a-zA-Z_:][a-zA-Z0-9_.:-]*)\s*=\s*(?:"([^"]*)"|'([^']*)')/g;
  let m;
  while ((m = re.exec(attrStr)) !== null) {
    attrs[m[1]] = decodeXmlEntities(m[2] ?? m[3] ?? '');
  }
  return attrs;
}

const SAFE_EPUB_ASSET_TYPES = new Set([
  'image/png', 'image/jpeg', 'image/jpg', 'image/gif', 'image/webp', 'image/svg+xml'
]);

const EPUB_DROP_WITH_BODY = ['script', 'style', 'iframe', 'object', 'embed', 'form', 'foreignObject', 'noscript', 'canvas'];
const EPUB_DROP_VOID = ['link', 'meta', 'base', 'input', 'button', 'select', 'textarea'];

export function sanitizeEpubChapterHtml(rawHtml, { code, chapterHref, manifestByPath }) {
  let html = String(rawHtml || '');
  const bodyMatch = html.match(/<body\b[^>]*>([\s\S]*?)<\/body>/i);
  if (bodyMatch) html = bodyMatch[1];

  // Remove dangerous elements completely
  for (const tag of EPUB_DROP_WITH_BODY) {
    const pairRe = new RegExp(`<${tag}\\b[^>]*>[\\s\\S]*?<\\/${tag}>`, 'gi');
    html = html.replace(pairRe, '');
    const selfRe = new RegExp(`<${tag}\\b[^>]*\\/?>`, 'gi');
    html = html.replace(selfRe, '');
  }
  for (const tag of EPUB_DROP_VOID) {
    const re = new RegExp(`<${tag}\\b[^>]*\\/?>`, 'gi');
    html = html.replace(re, '');
  }

  const chapterDir = path.posix.dirname(chapterHref);
  const resolveRel = (rawRef) => {
    const clean = decodeXmlEntities(rawRef || '').trim();
    const [filePart, frag = ''] = clean.split('#');
    if (!filePart) return { href: chapterHref, frag };
    let decodedFile = filePart;
    try { decodedFile = decodeURIComponent(filePart); } catch {}
    const joined = chapterDir === '.' ? normalizePosix(decodedFile) : normalizePosix(path.posix.join(chapterDir, decodedFile));
    return { href: joined, frag };
  };

  // Sanitise attributes on every remaining tag
  html = html.replace(/<(\/?)([a-zA-Z][a-zA-Z0-9:-]*)([^>]*)>/g, (full, slash, rawTag, rawAttrs) => {
    const tagLower = rawTag.toLowerCase();
    if (slash === '/') return `</${rawTag}>`;
    const selfClose = /\/\s*$/.test(rawAttrs);
    const attrSource = selfClose ? rawAttrs.replace(/\/\s*$/, '') : rawAttrs;

    const attrs = [];
    const attrRe = /([a-zA-Z_:][a-zA-Z0-9_.:-]*)\s*(?:=\s*(?:"([^"]*)"|'([^']*)'|([^\s"'=<>`]+)))?/g;
    let m;
    let extraAttrs = [];

    while ((m = attrRe.exec(attrSource)) !== null) {
      const name = m[1];
      const nameLower = name.toLowerCase();
      const val = m[2] ?? m[3] ?? m[4] ?? '';

      // Drop all event handlers and inline style attributes
      if (nameLower.startsWith('on') || nameLower === 'style' || nameLower === 'srcdoc') continue;
      if (/^\s*(?:javascript|vbscript|data\s*:\s*text\/html)/i.test(val)) continue;

      if (tagLower === 'img' && nameLower === 'src') {
        const { href } = resolveRel(val);
        if (manifestByPath.has(href)) {
          attrs.push(`src="/api/learn/book/${encodeURIComponent(code)}/asset?href=${encodeURIComponent(href)}"`);
        }
        continue;
      }

      if (tagLower === 'image' && (nameLower === 'href' || nameLower === 'xlink:href')) {
        const { href } = resolveRel(val);
        if (manifestByPath.has(href)) {
          attrs.push(`href="/api/learn/book/${encodeURIComponent(code)}/asset?href=${encodeURIComponent(href)}"`);
        }
        continue;
      }

      if (tagLower === 'a' && nameLower === 'href') {
        const trimmed = val.trim();
        if (/^https?:\/\//i.test(trimmed)) {
          attrs.push(`href="${trimmed.replaceAll('"', '&quot;')}"`);
          extraAttrs.push('target="_blank"', 'rel="noopener noreferrer"', 'data-external="1"');
        } else if (trimmed.startsWith('#')) {
          attrs.push(`href="${trimmed.replaceAll('"', '&quot;')}"`);
        } else {
          const { href, frag } = resolveRel(trimmed);
          if (manifestByPath.has(href)) {
            attrs.push(`href="#${frag ? frag.replaceAll('"', '&quot;') : ''}"`);
            extraAttrs.push(`data-epub-href="${href.replaceAll('"', '&quot;')}"`);
            if (frag) extraAttrs.push(`data-epub-frag="${frag.replaceAll('"', '&quot;')}"`);
          }
        }
        continue;
      }

      attrs.push(`${name}="${val.replaceAll('"', '&quot;')}"`);
    }

    const all = [...attrs, ...extraAttrs];
    return `<${rawTag}${all.length ? ' ' + all.join(' ') : ''}${selfClose ? ' /' : ''}>`;
  });

  // Pages that only repeat a listing as a picture: the chapter already has the code as text.
  html = html.replace(/<a\b[^>]*data-epub-href="[^"]*_images\.x?html"[^>]*>[\s\S]*?<\/a>/gi, '');

  return html.trim();
}

export class EpubBook {
  constructor(code, filePath) {
    this.code = code;
    this.filePath = filePath;
    this.zip = new ZipArchive(filePath);
    this.opfDir = '';
    this.manifestById = new Map();
    this.manifestByPath = new Map();
    this.chapters = [];
    this._parseMetadata();
  }

  _resolveOpfRelative(href) {
    let clean = decodeXmlEntities(href || '').split('#')[0];
    try { clean = decodeURIComponent(clean); } catch {}
    return this.opfDir ? normalizePosix(path.posix.join(this.opfDir, clean)) : normalizePosix(clean);
  }

  _parseMetadata() {
    const containerBuf = this.zip.readEntry('META-INF/container.xml');
    if (!containerBuf) throw new Error('Invalid EPUB: missing META-INF/container.xml.');
    const containerXml = containerBuf.toString('utf8');
    const rootMatch = containerXml.match(/<rootfile\b[^>]*full-path\s*=\s*["']([^"']+)["']/i);
    if (!rootMatch) throw new Error('Invalid EPUB: missing rootfile full-path.');

    const opfPath = normalizePosix(rootMatch[1]);
    this.opfDir = path.posix.dirname(opfPath);
    if (this.opfDir === '.') this.opfDir = '';

    const opfBuf = this.zip.readEntry(opfPath);
    if (!opfBuf) throw new Error(`Invalid EPUB: missing OPF file "${opfPath}".`);
    const opfXml = opfBuf.toString('utf8');

    // Parse <manifest> items
    let navHref = null;
    let ncxHref = null;
    const itemRe = /<item\b([^>]+)\/?>/gi;
    let m;
    while ((m = itemRe.exec(opfXml)) !== null) {
      const a = parseXmlAttrs(m[1]);
      if (!a.id || !a.href) continue;
      const fullHref = this._resolveOpfRelative(a.href);
      const item = {
        id: a.id,
        href: fullHref,
        relHref: a.href,
        mediaType: a['media-type'] || '',
        properties: a.properties || ''
      };
      this.manifestById.set(a.id, item);
      this.manifestByPath.set(fullHref, item);
      if (item.properties.split(/\s+/).includes('nav')) navHref = fullHref;
      if (item.mediaType === 'application/x-dtbncx+xml') ncxHref = fullHref;
    }

    // Parse chapter titles from EPUB3 nav or EPUB2 NCX
    const titlesByHref = new Map();
    if (navHref && this.zip.has(navHref)) {
      const navHtml = this.zip.readEntry(navHref).toString('utf8');
      const navDir = path.posix.dirname(navHref);
      const aRe = /<a\b[^>]*href\s*=\s*["']([^"']+)["'][^>]*>([\s\S]*?)<\/a>/gi;
      let am;
      while ((am = aRe.exec(navHtml)) !== null) {
        const rawRef = decodeXmlEntities(am[1]).split('#')[0];
        if (!rawRef || /^https?:\/\//i.test(rawRef)) continue;
        let decRef = rawRef;
        try { decRef = decodeURIComponent(rawRef); } catch {}
        const full = navDir === '.' ? normalizePosix(decRef) : normalizePosix(path.posix.join(navDir, decRef));
        const label = decodeXmlEntities(am[2].replace(/<[^>]+>/g, ' ').replace(/\s+/g, ' ').trim());
        if (label && !titlesByHref.has(full)) titlesByHref.set(full, label);
      }
    }
    if (ncxHref && this.zip.has(ncxHref)) {
      const ncxXml = this.zip.readEntry(ncxHref).toString('utf8');
      const ncxDir = path.posix.dirname(ncxHref);
      const npRe = /<navPoint\b[\s\S]*?<text>([\s\S]*?)<\/text>[\s\S]*?<content\b[^>]*src\s*=\s*["']([^"']+)["'][^>]*\/?>/gi;
      let nm;
      while ((nm = npRe.exec(ncxXml)) !== null) {
        const label = decodeXmlEntities(nm[1].replace(/<[^>]+>/g, ' ').replace(/\s+/g, ' ').trim());
        const rawSrc = decodeXmlEntities(nm[2]).split('#')[0];
        let decSrc = rawSrc;
        try { decSrc = decodeURIComponent(rawSrc); } catch {}
        const full = ncxDir === '.' ? normalizePosix(decSrc) : normalizePosix(path.posix.join(ncxDir, decSrc));
        if (label && !titlesByHref.has(full)) titlesByHref.set(full, label);
      }
    }

    // Parse <spine> itemrefs
    const spineMatch = opfXml.match(/<spine\b[^>]*>([\s\S]*?)<\/spine>/i);
    const spineXml = spineMatch ? spineMatch[1] : '';
    const refRe = /<itemref\b([^>]+)\/?>/gi;
    let rm;
    let idx = 0;
    while ((rm = refRe.exec(spineXml)) !== null) {
      const a = parseXmlAttrs(rm[1]);
      const item = this.manifestById.get(a.idref);
      if (!item) continue;
      idx++;
      const fallbackTitle = path.posix.basename(item.href).replace(/\.(xhtml|html|htm)$/i, '');
      this.chapters.push({
        href: item.href,
        shortHref: item.relHref,
        title: titlesByHref.get(item.href) || fallbackTitle || `Chapter ${idx}`
      });
    }
  }

  getToc() {
    return this.chapters.map((c) => ({ href: c.href, title: c.title }));
  }

  /**
   * Resolve either an exact manifest path OR basename/relHref match from the spine (strictly within manifest).
   */
  resolveChapterHref(requestedHref) {
    const clean = normalizePosix(requestedHref || '');
    if (!clean) return this.chapters[0]?.href || null;
    if (this.manifestByPath.has(clean)) return clean;
    const byShort = this.chapters.find((c) => c.shortHref === clean || path.posix.basename(c.href) === clean);
    return byShort ? byShort.href : null;
  }

  getChapter(requestedHref) {
    const exactHref = this.resolveChapterHref(requestedHref);
    if (!exactHref || !this.manifestByPath.has(exactHref)) return null;
    const buf = this.zip.readEntry(exactHref);
    if (!buf) return null;

    const raw = buf.toString('utf8');
    const html = sanitizeEpubChapterHtml(raw, {
      code: this.code,
      chapterHref: exactHref,
      manifestByPath: this.manifestByPath
    });
    const idx = this.chapters.findIndex((c) => c.href === exactHref);
    const titleFromHtml = raw.match(/<title\b[^>]*>([\s\S]*?)<\/title>/i)?.[1]?.trim();
    const title = (idx >= 0 ? this.chapters[idx].title : '') || decodeXmlEntities(titleFromHtml || exactHref);

    return {
      href: exactHref,
      title,
      html,
      prevHref: idx > 0 ? this.chapters[idx - 1].href : null,
      nextHref: idx >= 0 && idx < this.chapters.length - 1 ? this.chapters[idx + 1].href : null
    };
  }

  getAsset(requestedHref) {
    const exactHref = normalizePosix(requestedHref || '');
    const item = this.manifestByPath.get(exactHref);
    if (!item) return null;
    const mt = (item.mediaType || '').toLowerCase();
    if (!SAFE_EPUB_ASSET_TYPES.has(mt)) return null;
    const buf = this.zip.readEntry(exactHref);
    if (!buf) return null;
    if (mt === 'image/svg+xml') {
      const { svg } = sanitizeSvg(buf.toString('utf8'), { idPrefix: `epub_${this.code}` });
      return { contentType: 'image/svg+xml; charset=utf-8', buffer: Buffer.from(svg, 'utf8') };
    }
    return { contentType: mt === 'image/jpg' ? 'image/jpeg' : mt, buffer: buf };
  }

  close() {
    this.zip.close();
  }
}

// ==================== BOOK MANAGER FOR RUNTIME ====================

export class BookManager {
  constructor(booksDir) {
    this.booksDir = booksDir ? path.resolve(booksDir) : null;
    this.epubCache = new Map(); // code -> EpubBook
  }

  checkBookAvailability(bookRow) {
    if (!this.booksDir || !existsSync(this.booksDir)) {
      return { available: false, reason: 'Books folder not found on this machine.', filePath: null };
    }
    const safePath = resolveSafeSubpath(this.booksDir, bookRow.file);
    if (!safePath || !existsSync(safePath)) {
      return { available: false, reason: `Missing file "${bookRow.file}".`, filePath: null };
    }
    try {
      const st = statSync(safePath);
      if (bookRow.bytes && st.size !== bookRow.bytes) {
        return { available: true, sizeMismatch: true, reason: `File size differs (${st.size} vs expected ${bookRow.bytes}).`, filePath: safePath };
      }
      return { available: true, sizeMismatch: false, reason: null, filePath: safePath };
    } catch (err) {
      return { available: false, reason: err.message, filePath: null };
    }
  }

  getEpub(bookRow) {
    const check = this.checkBookAvailability(bookRow);
    if (!check.available || !check.filePath) return null;
    const cached = this.epubCache.get(bookRow.code);
    if (cached && cached.filePath === check.filePath) return cached;
    if (cached) cached.close();
    const epub = new EpubBook(bookRow.code, check.filePath);
    this.epubCache.set(bookRow.code, epub);
    return epub;
  }

  close() {
    for (const epub of this.epubCache.values()) epub.close();
    this.epubCache.clear();
  }
}

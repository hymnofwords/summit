/**
 * Strict Learn Markdown dialect parser, validator, and HTML renderer (LEARN-ARCHITECTURE §6.4, §7.1, §7.5).
 * Zero dependencies. Exported as a library for both scripts/build-learn.js and authoring tools (§17).
 */

import { createHash } from 'node:crypto';
import { texToMathML, texToUnicodePlain } from './tex2mathml.js';

export const CALLOUT_KINDS = {
  story: 'Story',
  picture: 'The picture',
  why: 'Why it works',
  watch: 'Watch out',
  pause: 'Pause and check',
  booknote: 'Book note',
  hard: 'Hard part'
};

export const ALLOWED_FENCE_LANGS = new Set(['text', 'pseudo', 'input', 'output', 'sql', 'python', 'asm', 'bash', 'html', 'js']);
export const ALLOWED_INLINE_HTML_TAGS = new Set(['kbd', 'sub', 'sup', 'br']);
export const ALLOWED_DETAILS_CLASSES = new Set(['answer', 'spoiler', 'proof']);

export const SECTION_FM_KEYS = new Set(['id', 'title', 'level', 'hard', 'prereqs', 'cues']);
export const CARD_FM_KEYS = new Set(['id', 'title', 'level', 'hard', 'prereqs', 'cues', 'book', 'pages']);

export function escHtml(str) {
  return String(str ?? '')
    .replaceAll('&', '&amp;')
    .replaceAll('<', '&lt;')
    .replaceAll('>', '&gt;')
    .replaceAll('"', '&quot;')
    .replaceAll("'", '&#39;');
}

export function slugifyHeading(text) {
  return String(text || '')
    .toLowerCase()
    .replace(/[`*_~$]/g, '')
    .replace(/[^a-z0-9]+/g, '-')
    .replace(/^-+|-+$/g, '') || 'section';
}

export class LearnFormatError extends Error {
  constructor(message, { file = '', line = 1, col = 1, rule = 'format' } = {}) {
    super(`${file ? `${file}:${line}:${col}: ` : ''}${message}`);
    this.name = 'LearnFormatError';
    this.file = file;
    this.line = line;
    this.col = col;
    this.rule = rule;
  }
}

// ==================== STRICT FRONT-MATTER PARSER (§6.4) ====================

function parseScalarToken(raw, ctx) {
  const s = raw.trim();
  if (s === '') return '';
  if (s.startsWith('"')) {
    if (!s.endsWith('"') || s.length < 2) {
      throw new LearnFormatError('Unterminated double-quoted string in front matter.', { ...ctx, rule: 'front-matter' });
    }
    let out = '';
    for (let i = 1; i < s.length - 1; i++) {
      if (s[i] === '\\' && i + 1 < s.length - 1) {
        const next = s[++i];
        if (next === '"' || next === '\\') out += next;
        else if (next === 'n') out += '\n';
        else out += next;
      } else {
        out += s[i];
      }
    }
    return out;
  }
  if (s === 'true') return true;
  if (s === 'false') return false;
  if (/^-?\d+$/.test(s)) return Number(s);
  return s;
}

function parseListValue(raw, ctx) {
  const inner = raw.slice(1, -1).trim();
  if (!inner) return [];
  const items = [];
  let cur = '';
  let inQuote = false;
  for (let i = 0; i < inner.length; i++) {
    const ch = inner[i];
    if (inQuote) {
      cur += ch;
      if (ch === '\\' && i + 1 < inner.length) {
        cur += inner[++i];
      } else if (ch === '"') {
        inQuote = false;
      }
    } else if (ch === '"') {
      inQuote = true;
      cur += ch;
    } else if (ch === ',') {
      items.push(parseScalarToken(cur, ctx));
      cur = '';
    } else {
      cur += ch;
    }
  }
  if (inQuote) throw new LearnFormatError('Unterminated quote inside front-matter list.', { ...ctx, rule: 'front-matter' });
  if (cur.trim() !== '') items.push(parseScalarToken(cur, ctx));
  return items;
}

export function parseFrontMatter(rawText, { file = '', allowedKeys = SECTION_FM_KEYS, requiredKeys = ['id', 'title', 'level'] } = {}) {
  const text = String(rawText || '').replace(/\r\n/g, '\n');
  const lines = text.split('\n');
  if (lines[0]?.trim() !== '---') {
    throw new LearnFormatError('Missing opening --- front-matter delimiter on line 1.', { file, line: 1, col: 1, rule: 'front-matter' });
  }
  let endLine = -1;
  for (let i = 1; i < lines.length; i++) {
    if (lines[i].trim() === '---') {
      endLine = i;
      break;
    }
  }
  if (endLine === -1) {
    throw new LearnFormatError('Missing closing --- front-matter delimiter.', { file, line: 1, col: 1, rule: 'front-matter' });
  }

  const data = {};
  for (let i = 1; i < endLine; i++) {
    const rawLine = lines[i];
    if (!rawLine.trim()) continue;
    const colon = rawLine.indexOf(':');
    if (colon <= 0) {
      throw new LearnFormatError(`Invalid front-matter line "${rawLine}". Expected key: value.`, { file, line: i + 1, col: 1, rule: 'front-matter' });
    }
    const key = rawLine.slice(0, colon).trim();
    const valStr = rawLine.slice(colon + 1).trim();
    if (!allowedKeys.has(key)) {
      throw new LearnFormatError(`Unknown front-matter key "${key}".`, { file, line: i + 1, col: 1, rule: 'unknown-front-matter-key' });
    }
    if (valStr.startsWith('[') && valStr.endsWith(']')) {
      data[key] = parseListValue(valStr, { file, line: i + 1, col: colon + 2 });
    } else {
      data[key] = parseScalarToken(valStr, { file, line: i + 1, col: colon + 2 });
    }
  }

  for (const reqKey of requiredKeys) {
    if (data[reqKey] === undefined || data[reqKey] === '') {
      throw new LearnFormatError(`Missing required front-matter key "${reqKey}".`, { file, line: 1, col: 1, rule: 'front-matter' });
    }
  }

  return {
    frontMatter: data,
    body: lines.slice(endLine + 1).join('\n'),
    bodyLineOffset: endLine + 1
  };
}

// ==================== LEVEL HELPERS ====================

export function parseLevelInt(val, ctx = {}) {
  if (typeof val === 'number' && Number.isInteger(val) && val >= 0 && val <= 8) return val;
  const m = String(val || '').trim().match(/^L([0-8])$/);
  if (m) return Number(m[1]);
  throw new LearnFormatError(`Invalid level "${val}". Expected L0..L8.`, { ...ctx, rule: 'invalid-level' });
}

// ==================== MARKDOWN DIALECT RENDERER (§7.1) ====================

function checkNoHttpUrl(text, ctx) {
  const m = text.match(/https?:\/\/\S+/i);
  if (m) {
    throw new LearnFormatError(`External URL "${m[0]}" is forbidden inside article prose (use article.json -> external).`, {
      ...ctx,
      rule: 'http-in-body'
    });
  }
}

function validateAndSanitizeInlineHtml(rawTag, ctx) {
  const m = rawTag.match(/^<(\/?)([a-zA-Z][a-zA-Z0-9-]*)([^>]*)>$/);
  if (!m) {
    throw new LearnFormatError(`Disallowed HTML construct "${rawTag}".`, { ...ctx, rule: 'disallowed-html' });
  }
  const [, slash, tagName, attrsRaw] = m;
  const lower = tagName.toLowerCase();

  if (lower === 'br') {
    if (attrsRaw.replace('/', '').trim()) {
      throw new LearnFormatError('Attributes are not allowed on <br>.', { ...ctx, rule: 'disallowed-html' });
    }
    return '<br>';
  }
  if (ALLOWED_INLINE_HTML_TAGS.has(lower)) {
    if (attrsRaw.trim()) {
      throw new LearnFormatError(`Attributes are not allowed on <${lower}>.`, { ...ctx, rule: 'disallowed-html' });
    }
    return `<${slash}${lower}>`;
  }
  throw new LearnFormatError(`Disallowed HTML tag "<${tagName}>" in Markdown body.`, { ...ctx, rule: 'disallowed-html' });
}

/**
 * Render inline Markdown constructs (code, math, links, emphasis, allowed inline HTML).
 */
export function renderInline(rawText, ctx, hooks) {
  const s = String(rawText ?? '');
  let out = '';
  let plainOut = '';
  let i = 0;
  const n = s.length;

  const pushPlainAndHtml = (segment) => {
    checkNoHttpUrl(segment, ctx);
    let html = escHtml(segment);
    // Bold **...**, italic *...*, strikethrough ~~...~~
    html = html.replace(/\*\*([^*\n]+?)\*\*/g, '<strong>$1</strong>');
    html = html.replace(/~~([^~\n]+?)~~/g, '<del>$1</del>');
    html = html.replace(/(^|[^*])\*([^*\n]+?)\*(?!\*)/g, '$1<em>$2</em>');
    // Markers still open here may close after an inline code, maths or link span; pairSpanningEmphasis joins them.
    out += html.replace(/\*\*/g, '\uE000').replace(/\*/g, '\uE001');
    plainOut += segment.replace(/\*\*|\*|~~/g, '');
  };

  let buf = '';
  const flushBuf = () => {
    if (buf) {
      pushPlainAndHtml(buf);
      buf = '';
    }
  };

  while (i < n) {
    const ch = s[i];

    // Escaped character
    if (ch === '\\' && i + 1 < n && '\\`*_{}[]()#$+|~<>'.includes(s[i + 1])) {
      buf += s[i + 1];
      i += 2;
      continue;
    }

    // Inline code `...`, or ``...`` when the code itself holds a backtick
    if (ch === '`') {
      flushBuf();
      const ticks = s.startsWith('``', i) && s.indexOf('``', i + 2) !== -1 ? '``' : '`';
      const end = s.indexOf(ticks, i + ticks.length);
      if (end === -1) {
        buf += ch;
        i++;
        continue;
      }
      const codeContent = ticks === '`' ? s.slice(i + 1, end) : s.slice(i + 2, end).trim();
      checkNoHttpUrl(codeContent, ctx);
      out += `<code>${escHtml(codeContent)}</code>`;
      plainOut += ` ${codeContent} `;
      i = end + ticks.length;
      continue;
    }

    // Inline math $...$ (but not $$)
    if (ch === '$' && s[i + 1] !== '$') {
      let end = -1;
      for (let j = i + 1; j < n; j++) {
        if (s[j] === '\\') { j++; continue; }
        if (s[j] === '$') { end = j; break; }
      }
      if (end !== -1 && end > i + 1) {
        flushBuf();
        const tex = s.slice(i + 1, end);
        try {
          out += texToMathML(tex, { display: false });
        } catch (err) {
          throw new LearnFormatError(err.message, { ...ctx, col: i + 1, rule: 'unsupported-tex' });
        }
        plainOut += ` ${texToUnicodePlain(tex)} `;
        i = end + 1;
        continue;
      }
    }

    // Internal link [[...]] or Book link [[book:...]]
    if (ch === '[' && s[i + 1] === '[') {
      const end = s.indexOf(']]', i + 2);
      if (end !== -1) {
        flushBuf();
        const inner = s.slice(i + 2, end).trim();
        const pipe = inner.indexOf('|');
        const targetRaw = (pipe >= 0 ? inner.slice(0, pipe) : inner).trim();
        const customText = pipe >= 0 ? inner.slice(pipe + 1).trim() : '';

        if (targetRaw.startsWith('book:')) {
          const rest = targetRaw.slice('book:'.length);
          const colon = rest.indexOf(':');
          if (colon <= 0) {
            throw new LearnFormatError(`Invalid book link "[[${inner}]]". Expected [[book:CODE:PAGE]] or [[book:CODE:CHAPTER]].`, { ...ctx, col: i + 1, rule: 'invalid-book-link' });
          }
          const bookCode = rest.slice(0, colon).trim();
          const loc = rest.slice(colon + 1).trim();
          const isPage = /^\d+$/.test(loc);
          const linkInfo = { book: bookCode, page: isPage ? Number(loc) : null, chapter: isPage ? null : loc, label: customText, file: ctx.file, line: ctx.line };
          hooks.bookLinks.push(linkInfo);
          const display = customText || (isPage ? `${bookCode} p. ${loc}` : `${bookCode} ${loc}`);
          const locAttr = isPage ? `data-page="${loc}"` : `data-chapter="${escHtml(loc)}"`;
          out += `<a class="book-link" href="#" data-book="${escHtml(bookCode)}" ${locAttr}>${escHtml(display)}</a>`;
          plainOut += ` ${display} `;
        } else {
          hooks.internalLinks.push({ target: targetRaw, label: customText, file: ctx.file, line: ctx.line });
          const resolved = hooks.resolveInternalLink ? hooks.resolveInternalLink(targetRaw, customText) : null;
          if (resolved) {
            const lvlAttr = resolved.level !== null && resolved.level !== undefined ? ` data-level="${resolved.level}"` : '';
            out += `<a class="learn-link" href="#" data-learn-target="${escHtml(resolved.id)}"${lvlAttr}>${escHtml(resolved.label)}</a>`;
            plainOut += ` ${resolved.label} `;
          } else {
            // Defer token for pass-2 resolution
            const token = `__LEARN_LINK_${hooks.deferredLinks.length}__`;
            hooks.deferredLinks.push({ token, target: targetRaw, label: customText, file: ctx.file, line: ctx.line });
            out += token;
            plainOut += ` ${customText || targetRaw} `;
          }
        }
        i = end + 2;
        continue;
      }
    }

    // Markdown standard link [text](url) -> forbidden if http(s) or external; reject
    if (ch === '[') {
      const mLink = s.slice(i).match(/^\[([^\]]+)\]\(([^)]+)\)/);
      if (mLink) {
        const href = mLink[2].trim();
        if (/^https?:\/\//i.test(href)) {
          throw new LearnFormatError(`External Markdown link "${href}" is forbidden in prose (use article.json -> external).`, { ...ctx, col: i + 1, rule: 'http-in-body' });
        }
        throw new LearnFormatError(`Markdown links [text](url) are disallowed in Learn prose; use [[ID]] or [[book:CODE:PAGE]].`, { ...ctx, col: i + 1, rule: 'disallowed-link' });
      }
    }

    // Raw HTML tag check
    if (ch === '<') {
      const mTag = s.slice(i).match(/^<\/?[a-zA-Z][^>]*>/);
      if (mTag) {
        flushBuf();
        const sanitized = validateAndSanitizeInlineHtml(mTag[0], { ...ctx, col: i + 1 });
        out += sanitized;
        i += mTag[0].length;
        continue;
      }
    }

    buf += ch;
    i++;
  }

  flushBuf();
  return { html: pairSpanningEmphasis(out), plain: plainOut };
}

// Joins emphasis whose text contains a code, maths or link span. A marker without a partner stays a plain asterisk (A*, 10*).
function pairSpanningEmphasis(html) {
  return html
    .replace(/\uE000([^\uE000\n]+?)\uE000/g, '<strong>$1</strong>')
    .replace(/(^|[\s(>“"])\uE001(?=\S)([^\uE001\n]*?\S)\uE001(?![\w*])/g, '$1<em>$2</em>')
    .replace(/\uE000/g, '**')
    .replace(/\uE001/g, '*');
}

// A pipe inside `code` or [[link|label]] belongs to the cell.
function parseTableRow(line) {
  const trimmed = line.trim().replace(/^\|/, '').replace(/\|$/, '');
  const cells = [];
  let cur = '';
  for (let i = 0; i < trimmed.length; i++) {
    if (trimmed[i] === '\\' && trimmed[i + 1] === '|') { cur += '|'; i++; }
    else if (trimmed[i] === '|') { cells.push(cur.trim()); cur = ''; }
    else if (trimmed[i] === '`' || trimmed.startsWith('[[', i)) {
      const close = trimmed.startsWith('``', i) ? '``' : trimmed[i] === '`' ? '`' : ']]';
      const end = trimmed.indexOf(close, i + close.length);
      const span = end === -1 ? trimmed[i] : trimmed.slice(i, end + close.length);
      cur += span.replace(/\\\|/g, '|');
      i += span.length - 1;
    }
    else cur += trimmed[i];
  }
  cells.push(cur.trim());
  return cells;
}

function isTableSeparator(line) {
  const cells = parseTableRow(line);
  return cells.length >= 1 && cells.every((c) => /^:?-{3,}:?$/.test(c));
}

function tableAlignments(sepLine) {
  return parseTableRow(sepLine).map((c) => {
    if (c.startsWith(':') && c.endsWith(':')) return 'center';
    if (c.endsWith(':')) return 'right';
    if (c.startsWith(':')) return 'left';
    return '';
  });
}

function countVisibleWords(text) {
  const matches = String(text || '').match(/[A-Za-z0-9][A-Za-z0-9'’-]*/g);
  return matches ? matches.length : 0;
}

/**
 * Parse and render a Markdown body according to the §7.1 dialect.
 * Options:
 *  - file: filename for error reporting
 *  - lineOffset: 0-based line offset (e.g. after front matter)
 *  - allowH2: true for article.md frame prose, false for section bodies
 *  - resolveCode(codePath, region, ctx) -> { html, lineCount, caption }
 *  - resolveTrace(tracePath, ctx) -> rawMarkdownString
 *  - resolveFrames(globPattern, caption, ctx) -> { html }
 *  - resolveImage(imgPath, alt, ctx) -> { html }
 *  - resolveInternalLink(target, label) -> { id, label, level } | null
 */
export function renderLearnMarkdown(body, {
  file = '',
  lineOffset = 0,
  allowH2 = false,
  resolveCode = null,
  resolveTrace = null,
  resolveFrames = null,
  resolveImage = null,
  resolveInternalLink = null
} = {}) {
  const lines = String(body || '').replace(/\r\n/g, '\n').split('\n');
  const hooks = {
    internalLinks: [],
    bookLinks: [],
    deferredLinks: [],
    resolveInternalLink
  };
  const toc = [];
  const seenHeadings = new Set();
  const seenSlugs = new Set();
  let visibleWords = 0;
  let longCodeBlocks = 0;
  const searchChunks = [];
  const headingTexts = [];

  const htmlParts = [];
  let pendingAnswerDetailsIdx = -1;
  let answerFallbackSeq = 0;
  let i = 0;

  const lineNo = (idx) => lineOffset + idx + 1;

  while (i < lines.length) {
    const raw = lines[i];
    const trimmed = raw.trim();

    if (!trimmed) {
      i++;
      continue;
    }

    // 1. Display math block $$...$$ (single line or multi-line)
    if (trimmed.startsWith('$$')) {
      const startLine = lineNo(i);
      let tex = '';
      if (trimmed.length > 2 && trimmed.endsWith('$$')) {
        tex = trimmed.slice(2, -2).trim();
        i++;
      } else {
        const buf = [trimmed.slice(2)];
        i++;
        let closed = false;
        while (i < lines.length) {
          const cur = lines[i].trim();
          if (cur.endsWith('$$')) {
            buf.push(cur.slice(0, -2));
            i++;
            closed = true;
            break;
          }
          buf.push(lines[i]);
          i++;
        }
        if (!closed) {
          throw new LearnFormatError('Unclosed $$ display maths block.', { file, line: startLine, col: 1, rule: 'unclosed-math' });
        }
        tex = buf.join('\n').trim();
      }
      try {
        htmlParts.push(`<div class="learn-math-display">${texToMathML(tex, { display: true })}</div>`);
      } catch (err) {
        throw new LearnFormatError(err.message, { file, line: startLine, col: 1, rule: 'unsupported-tex' });
      }
      searchChunks.push(texToUnicodePlain(tex));
      continue;
    }

    // 2. Fenced code block (text | pseudo | input | output only; cpp forbidden!)
    const fenceMatch = trimmed.match(/^```([a-zA-Z0-9_+-]*)\s*$/);
    if (fenceMatch) {
      const startLine = lineNo(i);
      const lang = (fenceMatch[1] || 'text').toLowerCase();
      if (!ALLOWED_FENCE_LANGS.has(lang)) {
        throw new LearnFormatError(
          lang === 'cpp' || lang === 'c++'
            ? 'Fenced C++ code blocks are disallowed; include tested code via {{code: <path>}}.'
            : `Unsupported fenced code block language "${lang}". Allowed: text, pseudo, input, output.`,
          { file, line: startLine, col: 1, rule: 'disallowed-fence' }
        );
      }
      i++;
      const buf = [];
      let closed = false;
      while (i < lines.length) {
        if (lines[i].trim() === '```') {
          i++;
          closed = true;
          break;
        }
        buf.push(lines[i]);
        i++;
      }
      if (!closed) {
        throw new LearnFormatError('Unclosed fenced block.', { file, line: startLine, col: 1, rule: 'unclosed-fence' });
      }
      const codeBody = buf.join('\n');
      checkNoHttpUrl(codeBody, { file, line: startLine, col: 1 });
      htmlParts.push(`<pre class="lang-${lang}"><code>${escHtml(codeBody)}</code></pre>`);
      continue;
    }

    // 3. Include directives: {{code: ...}}, {{trace: ...}}, {{frames: ...}}
    const incMatch = trimmed.match(/^\{\{(code|trace|frames):\s*([^}]+?)\}\}$/);
    if (incMatch) {
      const startLine = lineNo(i);
      const kind = incMatch[1];
      const spec = incMatch[2].trim();
      i++;

      if (kind === 'code') {
        const parts = spec.split(/\s+/);
        const codePath = parts[0];
        let region = null;
        for (const p of parts.slice(1)) {
          const rm = p.match(/^region=(.+)$/);
          if (rm) region = rm[1];
        }
        if (!resolveCode) {
          throw new LearnFormatError(`Code include "${codePath}" has no resolver.`, { file, line: startLine, col: 1, rule: 'missing-include' });
        }
        const resolved = resolveCode(codePath, region, { file, line: startLine, col: 1 });
        htmlParts.push(resolved.html);
        if (resolved.lineCount >= 30) longCodeBlocks++;
        continue;
      }

      if (kind === 'trace') {
        if (!resolveTrace) {
          throw new LearnFormatError(`Trace include "${spec}" has no resolver.`, { file, line: startLine, col: 1, rule: 'missing-include' });
        }
        const traceMd = resolveTrace(spec, { file, line: startLine, col: 1 });
        const sub = renderLearnMarkdown(traceMd, {
          file: `${file} -> ${spec}`,
          lineOffset: 0,
          allowH2: false,
          resolveCode, resolveTrace, resolveFrames, resolveImage, resolveInternalLink
        });
        htmlParts.push(`<div class="learn-trace">${sub.html}</div>`);
        hooks.internalLinks.push(...sub.internalLinks);
        hooks.bookLinks.push(...sub.bookLinks);
        hooks.deferredLinks.push(...sub.deferredLinks);
        continue;
      }

      if (kind === 'frames') {
        const pipe = spec.indexOf('|');
        const pattern = (pipe >= 0 ? spec.slice(0, pipe) : spec).trim();
        const caption = pipe >= 0 ? spec.slice(pipe + 1).trim() : '';
        if (!resolveFrames) {
          throw new LearnFormatError(`Frames include "${pattern}" has no resolver.`, { file, line: startLine, col: 1, rule: 'missing-include' });
        }
        const resolved = resolveFrames(pattern, caption, { file, line: startLine, col: 1 });
        htmlParts.push(resolved.html);
        continue;
      }
    }

    // 4. Local SVG image: ![alt text](img/tree.svg) or ![alt text](img/tree.svg){size=s|m|l} (G11)
    const imgMatch = trimmed.match(/^!\[([^\]]*)\]\(([^)]+)\)(?:\{size=(s|m|l)\})?$/i);
    if (imgMatch) {
      const startLine = lineNo(i);
      const alt = imgMatch[1].trim();
      const imgPath = imgMatch[2].trim();
      const size = imgMatch[3] ? imgMatch[3].toLowerCase() : null;
      i++;
      if (/^https?:\/\//i.test(imgPath)) {
        throw new LearnFormatError(`External image URL "${imgPath}" is forbidden; use local SVG files only.`, { file, line: startLine, col: 1, rule: 'http-in-body' });
      }
      if (!imgPath.toLowerCase().endsWith('.svg')) {
        throw new LearnFormatError(`Only local .svg images are allowed (got "${imgPath}").`, { file, line: startLine, col: 1, rule: 'disallowed-image' });
      }
      if (!resolveImage) {
        throw new LearnFormatError(`Image "${imgPath}" has no resolver.`, { file, line: startLine, col: 1, rule: 'missing-include' });
      }
      const resolved = resolveImage(imgPath, alt, { file, line: startLine, col: 1 }, { size });
      htmlParts.push(resolved.html);
      if (alt) {
        visibleWords += countVisibleWords(alt);
        searchChunks.push(alt);
      }
      continue;
    }

    // 5. Headings (# forbidden; ## allowed only when allowH2; ### and #### allowed)
    const headMatch = trimmed.match(/^(#{1,6})\s+(.+)$/);
    if (headMatch) {
      const startLine = lineNo(i);
      const level = headMatch[1].length;
      const text = headMatch[2].trim();
      i++;

      if (level === 1 || level > 4 || (level === 2 && !allowH2)) {
        throw new LearnFormatError(
          `Heading level h${level} ("${text}") is not allowed here. Sections may use only ### and ####.`,
          { file, line: startLine, col: 1, rule: 'disallowed-heading' }
        );
      }
      const normKey = text.toLowerCase();
      if (seenHeadings.has(normKey)) {
        throw new LearnFormatError(`Duplicate heading "${text}" inside the same section.`, { file, line: startLine, col: 1, rule: 'duplicate-heading' });
      }
      seenHeadings.add(normKey);

      let slug = slugifyHeading(text);
      let suffix = 2;
      while (seenSlugs.has(slug)) slug = `${slugifyHeading(text)}-${suffix++}`;
      seenSlugs.add(slug);

      const inline = renderInline(text, { file, line: startLine, col: level + 2 }, hooks);
      htmlParts.push(`<h${level} id="${escHtml(slug)}">${inline.html}</h${level}>`);
      toc.push({ level, id: slug, text: inline.plain.trim() });
      headingTexts.push(inline.plain.trim());
      visibleWords += countVisibleWords(inline.plain);
      searchChunks.push(`${inline.plain.trim()}.`);
      continue;
    }

    // 6. <details ...> and </details> and <summary> folds (§7.1, G6 stable data-q)
    if (/^<details\b/i.test(trimmed)) {
      const startLine = lineNo(i);
      const dm = trimmed.match(/^<details(?:\s+class="([^"]+)")?(?:\s+data-q="([a-zA-Z0-9_-]+)")?\s*>$/i);
      if (!dm) {
        throw new LearnFormatError(`Invalid <details> tag "${trimmed}". Only class="answer|spoiler|proof" is allowed.`, { file, line: startLine, col: 1, rule: 'disallowed-html' });
      }
      const cls = dm[1] || '';
      const explicitQ = dm[2] || '';
      if (cls && !ALLOWED_DETAILS_CLASSES.has(cls)) {
        throw new LearnFormatError(`Disallowed <details> class "${cls}". Expected answer, spoiler, or proof.`, { file, line: startLine, col: 1, rule: 'disallowed-html' });
      }
      if (cls === 'answer' && !explicitQ) {
        pendingAnswerDetailsIdx = htmlParts.length;
        htmlParts.push('<details class="answer">');
      } else if (cls === 'answer' && explicitQ) {
        pendingAnswerDetailsIdx = -1;
        htmlParts.push(`<details class="answer" data-q="${escHtml(explicitQ)}">`);
      } else {
        pendingAnswerDetailsIdx = -1;
        htmlParts.push(cls ? `<details class="${cls}">` : '<details>');
      }
      i++;
      continue;
    }
    if (/^<\/details>$/i.test(trimmed)) {
      if (pendingAnswerDetailsIdx >= 0) {
        answerFallbackSeq++;
        htmlParts[pendingAnswerDetailsIdx] = `<details class="answer" data-q="q_${answerFallbackSeq}">`;
        pendingAnswerDetailsIdx = -1;
      }
      htmlParts.push('</details>');
      i++;
      continue;
    }
    if (/^<summary\b/i.test(trimmed)) {
      const startLine = lineNo(i);
      const sm = trimmed.match(/^<summary>([\s\S]*?)<\/summary>$/i);
      if (!sm) {
        throw new LearnFormatError(`Invalid <summary> line "${trimmed}". Use <summary>Text</summary> on one line.`, { file, line: startLine, col: 1, rule: 'disallowed-html' });
      }
      let summaryRaw = sm[1].trim();
      let stableQ = '';
      const explicitAnchor = summaryRaw.match(/\s*\{#([a-zA-Z0-9_-]+)\}\s*$/);
      if (explicitAnchor) {
        stableQ = explicitAnchor[1];
        summaryRaw = summaryRaw.slice(0, explicitAnchor.index).trim();
      }
      const inline = renderInline(summaryRaw, { file, line: startLine, col: 10 }, hooks);
      if (pendingAnswerDetailsIdx >= 0) {
        const key = stableQ || `q_${createHash('sha256').update(inline.plain.trim().toLowerCase()).digest('hex').slice(0, 8)}`;
        htmlParts[pendingAnswerDetailsIdx] = `<details class="answer" data-q="${escHtml(key)}">`;
        pendingAnswerDetailsIdx = -1;
      }
      htmlParts.push(`<summary>${inline.html}</summary>`);
      visibleWords += countVisibleWords(inline.plain);
      searchChunks.push(inline.plain);
      i++;
      continue;
    }

    // Reject any other block-level raw HTML tag!
    if (/^<\/?[a-zA-Z]/.test(trimmed) && !/^<(kbd|sub|sup|br)\b/i.test(trimmed)) {
      throw new LearnFormatError(`Disallowed raw HTML block "${trimmed}".`, { file, line: lineNo(i), col: 1, rule: 'disallowed-html' });
    }

    // 7. Callouts (> [!kind]) and blockquotes (>)
    if (trimmed.startsWith('>')) {
      const startLine = lineNo(i);
      const qLines = [];
      while (i < lines.length && lines[i].trim().startsWith('>')) {
        qLines.push(lines[i].trim().replace(/^>\s?/, ''));
        i++;
      }
      const marker = qLines[0]?.match(/^\[!([a-z]+)\]\s*(.*)$/i);
      if (marker) {
        const kind = marker[1].toLowerCase();
        if (!Object.prototype.hasOwnProperty.call(CALLOUT_KINDS, kind)) {
          throw new LearnFormatError(`Unknown callout kind "[!${kind}]".`, { file, line: startLine, col: 1, rule: 'unknown-callout' });
        }
        const customTitle = marker[2].trim();
        const innerMd = qLines.slice(1).join('\n');
        const sub = renderLearnMarkdown(innerMd, {
          file,
          lineOffset: startLine,
          allowH2: false,
          resolveCode, resolveTrace, resolveFrames, resolveImage, resolveInternalLink
        });
        const label = customTitle
          ? `<span>${renderInline(customTitle, { file, line: startLine, col: 1 }, hooks).html}</span>`
          : escHtml(CALLOUT_KINDS[kind]);
        htmlParts.push(`<aside class="callout callout-${kind}" role="note"><div class="callout-label">${label}</div>${sub.html}</aside>`);
        hooks.internalLinks.push(...sub.internalLinks);
        hooks.bookLinks.push(...sub.bookLinks);
        hooks.deferredLinks.push(...sub.deferredLinks);
        visibleWords += sub.wordCount;
        longCodeBlocks += sub.longCodeBlocks;
        searchChunks.push(sub.searchText);
      } else {
        const sub = renderLearnMarkdown(qLines.join('\n'), {
          file,
          lineOffset: startLine - 1,
          allowH2: false,
          resolveCode, resolveTrace, resolveFrames, resolveImage, resolveInternalLink
        });
        htmlParts.push(`<blockquote>${sub.html}</blockquote>`);
        hooks.internalLinks.push(...sub.internalLinks);
        hooks.bookLinks.push(...sub.bookLinks);
        hooks.deferredLinks.push(...sub.deferredLinks);
        visibleWords += sub.wordCount;
        longCodeBlocks += sub.longCodeBlocks;
        searchChunks.push(sub.searchText);
      }
      continue;
    }

    // 8. Pipe Table (header row + separator row)
    if (trimmed.includes('|') && i + 1 < lines.length && isTableSeparator(lines[i + 1])) {
      const startLine = lineNo(i);
      const headers = parseTableRow(lines[i]);
      const aligns = tableAlignments(lines[i + 1]);
      i += 2;
      const rows = [];
      while (i < lines.length && lines[i].trim() && lines[i].includes('|')) {
        rows.push({ line: lineNo(i), cells: parseTableRow(lines[i]) });
        i++;
      }
      const theadCells = headers.map((cell, ci) => {
        const a = aligns[ci] ? ` style="text-align:${aligns[ci]}"` : '';
        const inl = renderInline(cell, { file, line: startLine, col: 1 }, hooks);
        searchChunks.push(inl.plain);
        return `<th${a}>${inl.html}</th>`;
      }).join('');
      const tbodyRows = rows.map((r) => {
        const tds = headers.map((_, ci) => {
          const a = aligns[ci] ? ` style="text-align:${aligns[ci]}"` : '';
          const inl = renderInline(r.cells[ci] ?? '', { file, line: r.line, col: 1 }, hooks);
          searchChunks.push(inl.plain);
          return `<td${a}>${inl.html}</td>`;
        }).join('');
        return `<tr>${tds}</tr>`;
      }).join('');
      // Note per §7.5: tables are excluded from reading-time word count, but kept in search text.
      htmlParts.push(`<div class="learn-table-wrap"><table class="learn-table"><thead><tr>${theadCells}</tr></thead><tbody>${tbodyRows}</tbody></table></div>`);
      continue;
    }

    // 9. Lists (- or 1.), nested up to 3 levels
    const listStart = raw.match(/^(\s*)(-|\d+\.)\s+(.+)$/);
    if (listStart) {
      const items = [];
      while (i < lines.length) {
        const lm = lines[i].match(/^(\s*)(-|\d+\.)\s+(.+)$/);
        if (!lm) break;
        const indent = Math.min(2, Math.floor(lm[1].replace(/\t/g, '  ').length / 2));
        const ordered = lm[2] !== '-';
        const inl = renderInline(lm[3], { file, line: lineNo(i), col: lm[1].length + 1 }, hooks);
        visibleWords += countVisibleWords(inl.plain);
        searchChunks.push(inl.plain);
        items.push({ indent, ordered, html: inl.html });
        i++;
      }
      const stack = [];
      let listHtml = '';
      for (const item of items) {
        const tag = item.ordered ? 'ol' : 'ul';
        while (stack.length > 0 && stack[stack.length - 1].indent > item.indent) {
          const popped = stack.pop();
          listHtml += `</li></${popped.tag}>`;
        }
        if (stack.length === 0 || stack[stack.length - 1].indent < item.indent) {
          listHtml += `<${tag}><li>${item.html}`;
          stack.push({ indent: item.indent, tag });
        } else if (stack[stack.length - 1].tag !== tag) {
          const popped = stack.pop();
          listHtml += `</li></${popped.tag}><${tag}><li>${item.html}`;
          stack.push({ indent: item.indent, tag });
        } else {
          listHtml += `</li><li>${item.html}`;
        }
      }
      while (stack.length > 0) {
        const popped = stack.pop();
        listHtml += `</li></${popped.tag}>`;
      }
      htmlParts.push(listHtml);
      continue;
    }

    // 10. Paragraph (collect consecutive non-special lines)
    const startLine = lineNo(i);
    const paraLines = [];
    while (i < lines.length) {
      const cur = lines[i];
      const t = cur.trim();
      if (!t) break;
      if (t.startsWith('$$') || t.startsWith('```') || t.startsWith('>') || /^(#{1,6})\s+/.test(t)) break;
      if (/^\{\{(code|trace|frames):/.test(t) || /^!\[[^\]]*\]\([^)]+\)(?:\{size=(?:s|m|l)\})?$/i.test(t)) break;
      if (/^<\/?(details|summary)\b/i.test(t)) break;
      if (/^(\s*)(-|\d+\.)\s+/.test(cur)) break;
      if (t.includes('|') && i + 1 < lines.length && isTableSeparator(lines[i + 1])) break;
      paraLines.push(t);
      i++;
    }
    const paraText = paraLines.join(' ');
    const inl = renderInline(paraText, { file, line: startLine, col: 1 }, hooks);
    htmlParts.push(`<p>${inl.html}</p>`);
    visibleWords += countVisibleWords(inl.plain);
    searchChunks.push(inl.plain);
  }

  const readMinutes = visibleWords === 0 && longCodeBlocks === 0
    ? 0
    : Math.ceil(visibleWords / 200) + longCodeBlocks;

  return {
    html: htmlParts.join('\n'),
    toc,
    headings: headingTexts,
    wordCount: visibleWords,
    longCodeBlocks,
    readMinutes,
    searchText: searchChunks.map((c) => String(c || '').trim()).filter(Boolean).join(' · ').replace(/\s+/g, ' ').trim(),
    internalLinks: hooks.internalLinks,
    bookLinks: hooks.bookLinks,
    deferredLinks: hooks.deferredLinks
  };
}

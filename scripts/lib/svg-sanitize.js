/**
 * Zero-dependency SVG sanitiser and ID prefixer (LEARN-ARCHITECTURE §7.4).
 * Removes script, foreignObject, style, image, on* handlers, and external hrefs.
 * Prefixes internal id="..." and url(#...) / href="#..." references with sectionId.
 */

const ALLOWED_SVG_TAGS = new Set([
  'svg', 'g', 'defs', 'title', 'desc', 'symbol', 'use',
  'path', 'rect', 'circle', 'ellipse', 'line', 'polyline', 'polygon',
  'text', 'tspan', 'marker', 'clippath', 'lineargradient', 'radialgradient', 'stop', 'pattern'
]);

const FORBIDDEN_WITH_BODY = ['script', 'foreignObject', 'style', 'iframe', 'object', 'embed', 'audio', 'video', 'animate', 'set'];

function escapeAttr(val) {
  return String(val ?? '')
    .replaceAll('&', '&amp;')
    .replaceAll('"', '&quot;')
    .replaceAll('<', '&lt;')
    .replaceAll('>', '&gt;');
}

function sanitizeIdPrefix(prefix) {
  return String(prefix || 'svg').replace(/[^a-zA-Z0-9_-]/g, '_');
}

/**
 * Sanitise an SVG string and optionally inject <title> + prefix all internal IDs.
 * Returns { svg, warnings, removed }.
 */
export function sanitizeSvg(rawSvg, { idPrefix = '', titleText = '', roleImg = true } = {}) {
  const removed = [];
  let svg = String(rawSvg || '').trim();

  // Strip XML declarations, DOCTYPE, and comments
  svg = svg
    .replace(/<\?xml[\s\S]*?\?>/gi, '')
    .replace(/<!DOCTYPE[\s\S]*?>/gi, '')
    .replace(/<!--[\s\S]*?-->/g, '')
    .trim();

  // Strip forbidden container elements completely
  for (const tag of FORBIDDEN_WITH_BODY) {
    const pairRe = new RegExp(`<${tag}\\b[^>]*>[\\s\\S]*?<\\/${tag}>`, 'gi');
    if (pairRe.test(svg)) {
      removed.push(`<${tag}>`);
      svg = svg.replace(pairRe, '');
    }
    const selfRe = new RegExp(`<${tag}\\b[^>]*\\/?>`, 'gi');
    if (selfRe.test(svg)) {
      removed.push(`<${tag}>`);
      svg = svg.replace(selfRe, '');
    }
  }

  // Strip <image> tags (external/data raster images disallowed per §7.4)
  if (/<image\b/i.test(svg)) {
    removed.push('<image>');
    svg = svg.replace(/<image\b[^>]*>[\s\S]*?<\/image>/gi, '').replace(/<image\b[^>]*\/?>/gi, '');
  }

  // Extract root <svg ...>...</svg>
  const rootMatch = svg.match(/<svg\b[\s\S]*<\/svg>/i);
  if (!rootMatch) {
    throw new Error('Invalid SVG: missing <svg> root element.');
  }
  svg = rootMatch[0];

  // Collect all local IDs so we can prefix them cleanly
  const pfx = idPrefix ? `${sanitizeIdPrefix(idPrefix)}__` : '';
  const idMap = new Map();
  if (pfx) {
    svg.replace(/\bid\s*=\s*(?:"([^"]+)"|'([^']+)')/gi, (_, d1, d2) => {
      const orig = d1 ?? d2;
      if (orig && !idMap.has(orig)) idMap.set(orig, `${pfx}${orig}`);
      return '';
    });
  }

  // Process every tag: filter unknown tags, strip on* handlers & external hrefs, rewrite local IDs
  svg = svg.replace(/<(\/?)([a-zA-Z][a-zA-Z0-9:-]*)([^>]*)>/g, (full, slash, rawTag, rawAttrs) => {
    const tagLower = rawTag.toLowerCase();
    if (!ALLOWED_SVG_TAGS.has(tagLower)) {
      removed.push(`<${rawTag}>`);
      return '';
    }
    if (slash === '/') {
      return `</${rawTag}>`;
    }
    const selfClose = /\/\s*$/.test(rawAttrs);
    const attrSource = selfClose ? rawAttrs.replace(/\/\s*$/, '') : rawAttrs;
    const keptAttrs = [];

    const attrRe = /([a-zA-Z_:][a-zA-Z0-9_.:-]*)\s*(?:=\s*(?:"([^"]*)"|'([^']*)'|([^\s"'=<>`]+)))?/g;
    let m;
    while ((m = attrRe.exec(attrSource)) !== null) {
      const name = m[1];
      const nameLower = name.toLowerCase();
      let val = m[2] ?? m[3] ?? m[4] ?? '';

      // Drop all event handlers (on*)
      if (nameLower.startsWith('on')) {
        removed.push(name);
        continue;
      }
      // Drop inline style attributes with dangerous url(http...) or expression()
      if (nameLower === 'style') {
        if (/url\s*\(\s*['"]?\s*(?:https?:|data:|javascript:)/i.test(val) || /expression\s*\(/i.test(val)) {
          removed.push('style(unsafe)');
          continue;
        }
      }
      // Check href / xlink:href: allow ONLY local #fragment references!
      if (nameLower === 'href' || nameLower === 'xlink:href') {
        const trimmed = val.trim();
        if (!trimmed.startsWith('#')) {
          removed.push(`${name}(external)`);
          continue;
        }
        const refId = trimmed.slice(1);
        const mapped = idMap.get(refId) || (pfx ? `${pfx}${refId}` : refId);
        keptAttrs.push(`${name}="#${escapeAttr(mapped)}"`);
        continue;
      }
      // Reject javascript: anywhere
      if (/javascript\s*:/i.test(val)) {
        removed.push(`${name}(javascript)`);
        continue;
      }
      // Rewrite id="..."
      if (nameLower === 'id' && pfx) {
        const mapped = idMap.get(val) || `${pfx}${val}`;
        keptAttrs.push(`id="${escapeAttr(mapped)}"`);
        continue;
      }
      // Rewrite url(#id) references inside presentation attributes (fill, stroke, marker-end, clip-path, etc.)
      if (val.includes('url(')) {
        if (/url\s*\(\s*['"]?\s*(?:https?:|data:|\/\/)/i.test(val)) {
          removed.push(`${name}(external-url)`);
          continue;
        }
        if (pfx) {
          val = val.replace(/url\(\s*['"]?#([^'")\s]+)['"]?\s*\)/g, (_, refId) => {
            const mapped = idMap.get(refId) || `${pfx}${refId}`;
            return `url(#${mapped})`;
          });
        }
      }

      keptAttrs.push(`${name}="${escapeAttr(val)}"`);
    }

    return `<${rawTag}${keptAttrs.length ? ' ' + keptAttrs.join(' ') : ''}${selfClose ? ' /' : ''}>`;
  });

  // Inject accessibility role="img" + aria-labelledby + <title> when titleText is provided
  if (titleText) {
    const titleId = `${pfx || 'svg_'}title`;
    const safeTitle = String(titleText).replaceAll('&', '&amp;').replaceAll('<', '&lt;').replaceAll('>', '&gt;');
    const hasTitle = /<title\b[^>]*>[\s\S]*?<\/title>/i.test(svg);
    if (hasTitle) {
      svg = svg.replace(/<title\b[^>]*>[\s\S]*?<\/title>/i, `<title id="${titleId}">${safeTitle}</title>`);
    } else {
      svg = svg.replace(/<svg\b([^>]*)>/i, `<svg$1><title id="${titleId}">${safeTitle}</title>`);
    }
    if (roleImg) {
      svg = svg.replace(/<svg\b([^>]*)>/i, (_, attrs) => {
        const cleaned = attrs
          .replace(/\brole\s*=\s*"[^"]*"/gi, '')
          .replace(/\baria-labelledby\s*=\s*"[^"]*"/gi, '')
          .trim();
        return `<svg${cleaned ? ' ' + cleaned : ''} role="img" aria-labelledby="${titleId}">`;
      });
    }
  }

  // Extract viewBox dimensions so figure max-width can prevent tiny SVGs from scaling up huge (G11)
  let viewBoxWidth = null;
  let viewBoxHeight = null;
  const vbMatch = svg.match(/<svg\b[^>]*\bviewBox\s*=\s*["']\s*[+-]?[\d.]+\s+[+-]?[\d.]+\s+([+-]?[\d.]+)\s+([+-]?[\d.]+)\s*["']/i);
  if (vbMatch) {
    viewBoxWidth = Math.round(Number(vbMatch[1]));
    viewBoxHeight = Math.round(Number(vbMatch[2]));
  } else {
    const wMatch = svg.match(/<svg\b[^>]*\bwidth\s*=\s*["'](\d+(?:\.\d+)?)/i);
    const hMatch = svg.match(/<svg\b[^>]*\bheight\s*=\s*["'](\d+(?:\.\d+)?)/i);
    if (wMatch) viewBoxWidth = Math.round(Number(wMatch[1]));
    if (hMatch) viewBoxHeight = Math.round(Number(hMatch[1]));
  }

  return { svg, removed, viewBoxWidth, viewBoxHeight };
}

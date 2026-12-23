// Only read labelled examples. Input/output format descriptions are not test data.
const label = /^(?:(sample|example)\s*(?:#?(\d+)\s*[·:.-]?\s*)?)?(input|output)\s*(?:#?(\d+))?\s*:?\s*$/i;
const clean = s => s.replace(/\r\n?/g, '\n').replace(/^\n+|\n+$/g, '');
function decode(s) {
  return s.replace(/<br\s*\/?>/gi, '\n').replace(/<\/div>\s*(?=<div\b)/gi, '\n')
    .replace(/<[^>]+>/g, '').replace(/&(?:#(x[\da-f]+|\d+)|(lt|gt|amp|quot|apos|nbsp));/gi,
      (all, code, name) => {
        if (!code) return ({ lt: '<', gt: '>', amp: '&', quot: '"', apos: "'", nbsp: ' ' })[name.toLowerCase()];
        const cp = Number.parseInt(code.replace(/^x/i, ''), /^x/i.test(code) ? 16 : 10);
        return cp <= 0x10ffff ? String.fromCodePoint(cp) : all;
      });
}

function pair(blocks) {
  const pending = [];
  const samples = [];
  for (const { match, value } of blocks) {
    const id = match[2] || match[4];
    if (match[3].toLowerCase() === 'input') {
      pending.push({ id, input: clean(value) });
      continue;
    }
    const idx = id ? pending.findIndex(p => p.id === id) : pending.length - 1;
    if (idx < 0 || !pending.length) continue;
    const [{ input }] = pending.splice(idx, 1);
    samples.push({ name: `Sample ${samples.length + 1}`, input, expected: clean(value) });
  }
  return samples;
}

export function extractSamplesFromHtml(html) {
  const text = String(html || '').replace(/<details\b[^>]*>[\s\S]*?<\/details>/gi, '');
  const blocks = [];
  // Match adjacent labels only. A statement may describe its I/O in earlier sections.
  const re = /<(h[1-6]|strong|p|div)\b[^>]*>\s*([^<>]{1,80}?)\s*<\/\1>\s*(?:<p>\s*)?<pre\b[^>]*>([\s\S]*?)<\/pre>/gi;
  for (const m of text.matchAll(re)) {
    const match = decode(m[2]).trim().match(label);
    if (match) blocks.push({ match, value: decode(m[3]) });
  }
  if (blocks.some(b => b.match[1])) {
    // Archived "Sample 1 · input" has a bare "Output" immediately after it.
    return pair(blocks.filter(b => b.match[1] || b.match[3].toLowerCase() === 'output'));
  }
  const pairs = pair(blocks);
  if (pairs.length) return pairs;
  blocks.length = 0;
  // Some Codeforces pages omit the title or put a Copy button inside it.
  for (const m of text.matchAll(/<div\b[^>]*class=["'](input|output)["'][^>]*>(?:(?!<pre\b|<div\b[^>]*class=["'](?:input|output)["'])[\s\S]){0,500}?<pre\b[^>]*>([\s\S]*?)<\/pre>/gi)) {
    blocks.push({ match: m[1].match(label), value: decode(m[2]) });
  }
  return pair(blocks);
}

export function extractSamplesFromText(contentText) {
  const lines = String(contentText || '').replace(/\r\n?/g, '\n').split('\n');
  const blocks = [];
  let examples = false;
  for (let i = 0; i < lines.length; i++) {
    const title = lines[i].trim().replace(/^[-#* ]+|[-* ]+$/g, '');
    if (/^(?:examples?|samples?|sample input and output)\s*\d*:?$/i.test(title)) {
      examples = true;
      continue;
    }
    const match = title.match(label);
    if (!match) continue;
    let j = i + 1;
    while (j < lines.length && !lines[j].trim()) j++;
    const fenced = /^```/.test(lines[j] || '');
    if (!match[1] && !examples && !(match[4] && fenced)) continue;
    if (fenced) j++;
    const start = j;
    for (; j < lines.length; j++) {
      const line = lines[j];
      if (fenced) {
        if (/^```/.test(line)) break;
      } else if (!line || label.test(line.trim()) || /^(?:-----|#{1,5} |(?:input|output) (?:format|details)|explanation:|note:|scoring:)/i.test(line)) break;
    }
    if ((fenced && j < lines.length) || (!fenced && j > start)) {
      blocks.push({ match, value: lines.slice(start, j).join('\n') });
    }
    i = fenced ? j : j - 1;
  }
  return pair(blocks);
}

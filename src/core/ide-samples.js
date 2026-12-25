// Only read labelled examples. Input/output format descriptions are not test data.
const label = /^(?:(sample|example)\s*(?:#?(\d+)\s*[·:.-]?\s*)?)?(input|output)\s*(?:#?(\d+))?\s*:?\s*$/i;
const inlineLabel = /^((?:(?:sample|example)\s*#?\d*\s*)?(?:input|output)\s*#?\d*)\s*:\s*(\S.*)$/i;
const fence = /^\s*```/;
// A line that ends an unfenced value.
const boundary = /^(?:-----|#{1,5} |(?:input|output) (?:format|details)|explanation:|note:|scoring:|(?:- ){5}-\s*$|\[problem credits)/i;
const boundaryTitle = /^\W*(?:E(?:xplanation|XPLANATION)s?|Constraints|CONSTRAINTS|Notes?|NOTES?|Warning|Problem ?[Ss]etter)\W*(?:$|:)/;
// Several archives put the explanation directly under the output.
const sentence = l => /^[A-Z(]/.test(l) && (l.match(/\b[a-z]+\b/g) || []).length >= 5;
// Format prose under an "Input" label is not a test.
const prose = /\b(?:the first line|first line (?:of|contains)|for each (?:test ?case|query)|print (?:a|one|the) |contains? (?:an?|one|two|three|the) )|\\leq?\b/i;

const clean = s => {
  let v = s.replace(/\r\n?/g, '\n').replace(/\s*\u00a0\s*$/, '').replace(/[\u00a0\u2007\u202f]/g, ' ').replace(/[\u200b\ufeff]/g, '')
    .replace(/^\n+|\n+$/g, '');
  // Some archives wrap every number in $…$.
  if (/\$/.test(v) && v.trim().split(/\s+/).every(t => /^\$[^$]+\$$/.test(t))) v = v.replace(/\$/g, '');
  return v;
};

function entities(s) {
  return s.replace(/&(?:#(x[\da-f]+|\d+)|(lt|gt|amp|quot|apos|nbsp));/gi, (all, code, name) => {
    if (!code) return ({ lt: '<', gt: '>', amp: '&', quot: '"', apos: "'", nbsp: ' ' })[name.toLowerCase()];
    const cp = Number.parseInt(code.replace(/^x/i, ''), /^x/i.test(code) ? 16 : 10);
    return cp <= 0x10ffff ? String.fromCodePoint(cp) : all;
  });
}

function decode(s) {
  return entities(s.replace(/<br\s*\/?>/gi, '\n').replace(/<\/div>\s*(?=<div\b)/gi, '\n').replace(/<[^>]+>/g, ''));
}

// "Output for the Sample Input" names the output, not the input.
const readLabel = s => s.trim().replace(/^output for (?:the )?sample input/i, 'Sample Output')
  .replace(/\bouptut\b/i, 'Output').match(label);

// An address hidden by the archive or a shortened list cannot be compared.
function unusable({ input, expected }) {
  if (/\[email.protected\]/.test(input + expected)) return true;
  // "None" is the archive's word for a missing sample. Lone "?" or ":" lines are gaps, not output.
  if ((!input || input === 'None') && (expected === 'None' || /^[?:]$/m.test(expected))) return true;
  const shortened = l => /^\s*(?:\.\.\.|…)\s*$/.test(l);
  const lines = expected.split('\n');
  return lines.some(shortened) && !/[.#]/.test(input) && lines.some(l => !shortened(l))
    && lines.every(l => shortened(l) || /^[\w -]*$/.test(l));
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
    const sample = { name: `Sample ${samples.length + 1}`, input, expected: clean(value).replace(/\n\s*\**Explanation\**\s*:[\s\S]*$/i, '') };
    if (!unusable(sample)) samples.push(sample);
  }
  // A task without input says "None" everywhere. Next to real samples it means the input was lost.
  if (!samples.every(s => s.input === 'None')) return samples.filter(s => s.input !== 'None');
  return samples.map(s => ({ ...s, input: '' }));
}

export function extractSamplesFromHtml(html) {
  const text = String(html || '').replace(/<details\b[^>]*>[\s\S]*?<\/details>/gi, '');
  const blocks = [];
  // Match adjacent labels only. A statement may describe its I/O in earlier sections.
  const re = /<(h[1-6]|strong|p|div)\b[^>]*>\s*((?:[^<>]|<\/?(?:i|em|b)>){1,80}?)\s*<\/\1>\s*(?:<p>\s*)?<pre\b[^>]*>([\s\S]*?)<\/pre>/gi;
  for (const m of text.matchAll(re)) {
    const match = readLabel(decode(m[2]));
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

// Older AtCoder translations keep "Sample Input and Output: None" and print bare fenced pairs instead.
function unlabelledPairs(text) {
  if (!/^## Sample Input and Output\s+None\b/m.test(text)) return [];
  const parts = text.split(/^\s*```\s*$/m);
  const samples = [];
  for (let i = 1; i + 2 < parts.length; i += 2) {
    const [input, expected] = [parts[i], parts[i + 2]].map(v => v.replace(/^\s*<pre\b[^>]*>/, ''));
    if (parts[i + 1].trim() || /\$|::=|<\w|```/.test(input + expected)) continue;
    samples.push({ name: `Sample ${samples.length + 1}`, input: clean(input), expected: clean(expected) });
    i += 2;
  }
  return samples.every(s => s.input && s.expected) ? samples : [];
}

export function extractSamplesFromText(contentText, { emptyOutput = true } = {}) {
  let text = entities(String(contentText || '')).replace(/\r\n?/g, '\n').replace(/^(\s*)<pre class="[\w ]+">/gm, '$1');
  // A few SPOJ records keep the sample's line breaks as the two characters "\n".
  text = text.replace(/^.*\\n.*$/gm, l => /\\n[^\\]*\\n|^[\s\d]*\\n/.test(l) ? l.replace(/\\n/g, '\n') : l);
  const lines = text
    // "-----Example:-----Input:" and "2 3Output:" lost their line breaks in the archive.
    .replace(/^(-----[^\n-]+-----)(?=(?:sample |example )?(?:input|output)\b)/gim, '$1\n')
    .replace(/^(\s*```)(?=#)/gm, '$1\n')
    .replace(/([^\s*#>_-])((?:Sample )?Output:)[ \t]*$/gm, '$1\n$2')
    .split('\n');
  const blocks = [];
  let examples = false;
  let open = false;
  for (let i = 0; i < lines.length; i++) {
    if (fence.test(lines[i])) open = !open;
    const title = lines[i].trim().replace(/^[-#* ]+|[-* ]+$/g, '');
    if (/^(?:examples?|samples?|sample (?:test )?cases?|sample input and output)\s*\d*\s*:?$/i.test(title)) {
      examples = true;
      continue;
    }
    let match = readLabel(title);
    let first = null;
    if (!match) {
      const inline = title.match(inlineLabel);
      if (!inline || !(examples || /^(?:sample|example)/i.test(title))) continue;
      match = readLabel(inline[1]);
      first = lines[i].slice(lines[i].indexOf(':') + 1).replace(/^\*+|\*+\s*$/g, '').trim();
      // "nums = [1, 2]" is a function argument, not standard input.
      if (!match || prose.test(first) || /^[A-Za-z_]\w* = /.test(first)) continue;
      if (!first || fence.test(first) || /^#\d+$/.test(first)) first = null;
    }
    let j = i + 1;
    if (first === null) while (j < lines.length && !lines[j].trim()) j++;
    const fenced = first === null && fence.test(lines[j] || '');
    if (fenced) open = false;
    if (!match[1] && !examples && !(match[4] && fenced)) continue;
    if (fenced) j++;
    const start = j;
    for (; j < lines.length; j++) {
      const line = lines[j];
      if (fence.test(line)) break;
      if (fenced) continue;
      // Inside one fence, blank lines belong to the value.
      if ((!line && !open) || readLabel(line.trim().replace(/^[-#* ]+|[-* ]+$/g, ''))
        || (examples && /^\W*output\s*:\s*\S/i.test(line)) || boundary.test(line) || boundaryTitle.test(line)) break;
      if (match[3].toLowerCase() === 'output' && (j > start || first !== null) && sentence(line)
        && ![first ?? '', ...lines.slice(start, j)].some(sentence)) break;
    }
    if ((fenced && j < lines.length) || (!fenced && (j > start || first !== null))) {
      const value = lines.slice(start, j);
      if (first !== null) value.unshift(first);
      const joined = value.join('\n');
      if (!prose.test(joined)) blocks.push({ match, value: joined });
    }
    i = fenced ? j : j - 1;
  }
  // Some archives lost the output. An empty answer there is missing data, not a test.
  const samples = pair(blocks).filter(s => emptyOutput || !['', 'None'].includes(s.expected.trim()));
  return samples.length ? samples : unlabelledPairs(text);
}

// Tasks whose samples cannot decide the verdict on their own.
const INTERACTIVE = /\b(?:this is an )?interactive (?:problem|task)\b|\bflush (?:the |your )?(?:standard )?output\b|\binteractor\b/i;
const SEVERAL_ANSWERS = [
  /\b(?:if|when)\b[^.!?]{0,40}\b(?:several|multiple|many|more than one)\b[^.!?]{0,80}\b(?:any|either)\b/i,
  /\b(?:print|output|find|report|write|give|return)\s+any\s+(?:one|of (?:them|these)|valid|such|suitable|correct|possible|solution|answer)\b/i,
  /\bany\b[^.!?]{0,60}\b(?:is|are|will be|would be|can be)\s+(?:considered\s+)?(?:accepted|acceptable)\b/i
];

export function judgeNote(statement) {
  const text = decode(String(statement || '')).replace(/<[^>]+>/g, ' ').replace(/\s+/g, ' ');
  if (INTERACTIVE.test(text)) return 'interactive';
  return SEVERAL_ANSWERS.some((re) => re.test(text)) ? 'several' : null;
}

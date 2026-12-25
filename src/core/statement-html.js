/**
 * Turns archived problem statements into readable HTML: TeX becomes MathML, bare TeX symbols
 * and exponents become text, and section and sample labels get real structure.
 * Sample extraction works on the raw text, so nothing here can change a test.
 */
import { texToMathML, texSymbol } from '../../scripts/lib/tex2mathml.js';

const escapeHtml = (s) => String(s ?? '')
  .replaceAll('&', '&amp;').replaceAll('<', '&lt;').replaceAll('>', '&gt;').replaceAll('"', '&quot;').replaceAll("'", '&#39;');
const unescapeHtml = (s) => s
  .replace(/&lt;/g, '<').replace(/&gt;/g, '>').replace(/&quot;/g, '"').replace(/&#(?:39|x27);/gi, "'").replace(/&nbsp;/g, ' ').replace(/&amp;/g, '&');

const LOST_POWERS_NOTE = '<p class="small muted">This archive copy lost its raised digits. Powers of ten in the limits were restored. Check other formulas against the original.</p>';

function mathHtml(escapedTex, display) {
  const tex = unescapeHtml(escapedTex).trim().replace(/(?<!\\)\\$/, '');
  if (!tex) return '';
  try {
    return texToMathML(tex, { display });
  } catch {
    return `<code class="math-chip">${escapeHtml(tex)}</code>`;
  }
}

// "1 ≤ N ≤ 105$1 \leq N \leq 10^5$": CodeChef's archive keeps each formula twice.
const bareMath = (s) => unescapeHtml(s).replace(/\\([A-Za-z]+)/g, (all, name) => texSymbol(name) || name)
  .replace(/[\s{}^_\\]/g, '').replace(/−/g, '-');
function dropDoubled(before, tex) {
  const wanted = bareMath(tex);
  if (!wanted) return before;
  for (let cut = before.length - 1, size = 0; cut >= 0 && size <= wanted.length + 40; cut--, size++) {
    const tail = before.slice(cut);
    if (tail.includes('\n') || tail.includes('\u0001')) break;
    if (bareMath(tail) === wanted) return before.slice(0, cut);
  }
  return before;
}

const POWER = '(1[0-8]|[3-9])';
const LOST_POWERS = [
  new RegExp(`((?:≤|&lt;=?|&gt;=?|·|×|\\*|\\bto|\\bthan|\\bexceed(?:s|ing)?)\\s*\\|?\\s*[-−]?\\s*)10${POWER}(?![\\d]|[.,]\\d)`, 'g'),
  new RegExp(`(\\(\\s*\\|?\\s*[-−]\\s*)10${POWER}(?=\\s*(?:≤|&lt;))`, 'g'),
  /((?:^|[\s(]))10(9)(?=\s*\+\s*[79]\b)/g
];
const LOST_PRECISION = /((?:error|precision|exceed|than|within|accuracy)[^.\d]{0,40}\s)10\s*[-−]\s*(1[0-2]|[3-9])\b/g;

function formatText(text, { lostPowers }) {
  let s = text
    .replace(/\\(?:mathrm|mathbf|mathit|mathtt|text|textrm|textbf|texttt|operatorname)\s*\{([^{}\n]*)\}/g, '$1')
    .replace(/\\[dt]?frac\s*\{([^{}\n]{1,40})\}\s*\{([^{}\n]{1,40})\}/g, '($1)/($2)')
    .replace(/\\pmod\s*\{([^{}\n]*)\}/g, '(mod $1)')
    .replace(/\\(?:left|right|displaystyle|textstyle|limits|bigl?|bigr?|Bigl?|Bigr?)(?![A-Za-z])\s?/g, '')
    .replace(/\\([A-Za-z]+)(?![A-Za-z])\s?/g, (all, name) => (texSymbol(name) ? escapeHtml(texSymbol(name)) + (/^[a-z]{2,}$/.test(texSymbol(name)) ? ' ' : '') : all))
    .replace(/(?<![\w/.@])([A-Za-z∑∏])\s?_\s?(?:\{([^{}\n]{1,24})\}|([A-Za-z0-9]))(?![\w(])/g, (all, base, group, single) => `${base}<sub>${group ?? single}</sub>`)
    .replace(/([A-Za-z0-9)\]∑∏]|<\/sub>)\s?\^\s?(?:\{([^{}\n]{1,60})\}|(-?\d+|[A-Za-z]))/g, (all, base, group, single) => `${base}<sup>${group ?? single}</sup>`);
  if (lostPowers) {
    for (const re of LOST_POWERS) s = s.replace(re, '$110<sup>$2</sup>');
    s = s.replace(LOST_PRECISION, '$110<sup>−$2</sup>');
  }
  return s;
}

/** Format everything outside <pre> and <code>. `html` is already escaped and sanitized. */
function formatHtml(html) {
  const kept = [];
  const keep = (value) => `\u0001${kept.push(value) - 1}\u0001`;
  let s = html.replace(/<pre\b[\s\S]*?<\/pre>|<code\b[\s\S]*?<\/code>/gi, keep);
  s = s.replace(/<(span|div)\s+class="math math-(inline|display)">([\s\S]*?)<\/\1>/gi, (all, tag, kind, tex) => keep(mathHtml(tex, kind === 'display')));

  // Display formulas that span lines or hold a whole environment. "$a$$b$" is two inline formulas, so the
  // dollar signs before the match have to pair up.
  s = s.replace(/(?<![\\$])(\$\$?)(?!\$)((?:[^$]|\\\$){1,3000}?)(?<!\\)\1(?!\$)/g, (all, mark, tex, at) => {
    if (!(mark === '$$' ? /<br>|\\begin\{/ : /\\begin\{[\s\S]*<br>|<br>[\s\S]*\\begin\{/).test(tex) || (s.slice(0, at).match(/(?<!\\)\$/g) || []).length % 2) return all;
    const flat = tex.replace(/<br>/g, ' ');
    return /<\w|\u0001/.test(flat) ? all : keep(mathHtml(flat, true));
  });

  s = s.replace(/(?:\\\{\s*(?:<br>)?\s*)?\\begin\{(\w+\*?)\}[\s\S]{1,1500}?\\end\{\1\}/g, (all, name, at) => (
    (s.slice(0, at).match(/\$/g) || []).length % 2 ? all : keep(mathHtml(all.replace(/<br>/g, ' '), true))));

  let out = '';
  let last = 0;
  const delimited = /\${6}([\s\S]+?)\${6}|\${3}([\s\S]+?)\${3}|\$\$([^$]+?)\$\$|\\\[([\s\S]+?)\\\]|\\\(([\s\S]+?)\\\)|(?<!\\)\$((?:\\\$|[^$\n]){1,400}?)(?<!\\)\$/g;
  for (const m of s.matchAll(delimited)) {
    const tex = m[1] ?? m[2] ?? m[3] ?? m[4] ?? m[5] ?? m[6];
    // Two prices in one sentence are not a formula.
    if (m[6] !== undefined && (/^\d[\d.,]*\s+[A-Za-z]{2}/.test(tex) && !/[\\^_{}=<>+]|&[lg]t;/.test(tex))) continue;
    if (/<\w|\u0001/.test(tex)) continue;
    out += dropDoubled(s.slice(last, m.index), tex) + keep(mathHtml(tex, Boolean(m[1] ?? m[3] ?? m[4])));
    last = m.index + m[0].length;
  }
  s = out + s.slice(last);
  // Formulas that lost their dollar signs
  s = s.replace(/\\(?:hspace|vspace)\s*\{[^{}]*\}/g, ' ').replace(/\{\s*\\color\{\w+\}\s*([^{}\n]*)\}/g, '$1')
    .replace(/\{\s*\\(?:rm|bf|tt)\s+([^{}\n]*)\}/g, '$1')
    .replace(/\\(?:sqrt|[dt]?frac|[dt]?binom|underline|overline|hat|vec|bm|boldsymbol|stackrel|xrightarrow|textcolor|mathbin|texttt|cancel)(?:\s*\{(?:[^{}<\n]|\{[^{}<\n]*\})*\}){1,3}/g, (tex) => keep(mathHtml(tex, false)));

  const plain = s.replace(/<[^>]+>/g, ' ');
  const lostPowers = !/10\s*\^|10<sup/i.test(html) && [...LOST_POWERS, LOST_PRECISION].some((re) => plain.search(re) >= 0);
  s = s.split(/(<[^>]+>)/).map((part) => (part.startsWith('<') ? part : formatText(part, { lostPowers }))).join('');
  s = s.replace(/\u0001(\d+)\u0001/g, (all, i) => kept[i]).replace(/\u0001(\d+)\u0001/g, (all, i) => kept[i]);
  if (!lostPowers) return s;
  const title = s.match(/^[\s\S]*?<\/h2>/)?.[0] || '';
  return title + LOST_POWERS_NOTE + s.slice(title.length);
}

// Library Checker keeps its page templates. Show the English part with plain headings.
function readTemplate(html) {
  if (!html.includes('@{')) return html;
  return html
    .replace(/@\{lang\.ja\}[\s\S]*?(?=@\{lang\.(?:en|end)\}|<\/div>|$)/g, '')
    .replace(/@\{lang\.\w+\}/g, '')
    .replace(/(?:^|(?<=>))#+\s*@\{keyword\.(\w+)\}\s*$/gm, (all, word) => `</div><h3>${word[0].toUpperCase()}${word.slice(1)}</h3><div class="text">`)
    .replace(/^~~~.*$/gm, '').replace(/\n\s*\n\s*\n/g, '\n\n')
    .replace(/@\{param\.(\w+)\}/g, (all, name) => `\\texttt{${name.replaceAll('_', '\\_')}}`)
    .replace(/@\{example\.\w+\}/g, '(see the original page)');
}

/** Statement or editorial that is already HTML. */
export function formatStatementHtml(html) {
  return formatHtml(readTemplate(String(html || '')));
}

/** Limits as the archive meant them: some AtCoder rows say "2000 s" for 2000 ms, and CodeChef's "bytes" limit the source file. */
export function statementLimits({ time_limit: time, memory_limit: memory }) {
  const limits = [];
  const seconds = parseFloat(time);
  if (time) limits.push(['Time limit', seconds >= 500 && /^[\d.]+\s*s$/.test(time) ? `${seconds / 1000} s` : time]);
  if (memory) limits.push([/bytes$/.test(memory) ? 'Source limit' : 'Memory limit', memory.replace(/\.0(?=\s*MB)/, '')]);
  return limits;
}

const SAMPLE_LABEL = /^(?:#+\s*)?[-*\s]*(sample\s+(?:input|output)|output for (?:the )?sample input)(?:\s*#?\s*\d+)?\s*:?[-*\s]*$/i;
const IO_LABEL = /^[-*\s]*(input|output)\s*:?[-*\s]*$/i;
const RULE_TITLE = /^-{3,}\s*([^-\n][^\n]*?)\s*:?\s*-{3,}$/;

/** Statement stored as plain text or light Markdown. */
export function formatStatementText(text) {
  const lines = String(text || '').replace(/&#8722;|&minus;/g, '−').replace(/&thinsp;|&nbsp;/g, ' ').replace(/\r\n?/g, '\n').trim().split('\n');
  const out = [];
  let paragraph = [];
  let list = [];
  let examples = false;
  const inline = (raw) => escapeHtml(raw)
    // Project Euler pictures and data files are stored with the app.
    .replace(/\[Image: ([^\]]*?) ?— https:\/\/projecteuler\.net\/resources\/images\/([\w.-]+)[^\]]*\]/g, '<img src="/project-euler/$2" alt="$1">')
    .replace(/https:\/\/projecteuler\.net\/resources\/documents\/([\w.-]+\.txt)[\w?=]*/g, '<a href="/project-euler/$1" target="_blank" download>offline copy</a>')
    .replace(/`([^`\n]{1,160})`/g, '<code>$1</code>')
    .replace(/\*\*([^*\n]{1,160})\*\*/g, '<strong>$1</strong>')
    .replace(/(^|[\s(])_([A-Za-z][^_\n]{0,60})_(?=[\s).,;:-]|$)/g, '$1<em>$2</em>');
  const flush = () => {
    if (paragraph.length) {
      const quoted = paragraph.every((line) => /^>/.test(line));
      const body = paragraph.map((line) => inline(quoted ? line.replace(/^>\s?/, '') : line)).join('<br>');
      out.push(quoted ? `<blockquote>${body}</blockquote>` : `<p>${body}</p>`);
    }
    if (list.length) out.push(`<ul>${list.map((item) => `<li>${inline(item)}</li>`).join('')}</ul>`);
    paragraph = [];
    list = [];
  };
  const heading = (title) => { flush(); out.push(`<h4>${inline(title)}</h4>`); };

  for (let i = 0; i < lines.length; i++) {
    const line = lines[i];
    const trimmed = line.trim();
    if (/^```/.test(trimmed)) {
      const end = lines.findIndex((l, j) => j > i && /^\s*```\s*$/.test(l));
      const stop = end < 0 ? lines.length : end;
      flush();
      out.push(`<pre><code>${escapeHtml(lines.slice(i + 1, stop).join('\n').trimEnd())}</code></pre>`);
      i = stop;
      continue;
    }
    if (!trimmed) { flush(); continue; }
    if (/^\[problemUrl\]:/.test(trimmed)) continue;

    const rule = trimmed.match(RULE_TITLE);
    const hash = trimmed.match(/^#{1,5}\s+(.+)$/);
    const title = (rule?.[1] ?? hash?.[1] ?? trimmed).trim();
    if ((rule || hash) && /^(?:sample|example)s?\b(?!.*\b(?:input|output)\b)/i.test(title)) examples = true;
    const sample = SAMPLE_LABEL.test(trimmed) || SAMPLE_LABEL.test(title) || (examples && !rule && !hash && IO_LABEL.test(trimmed));
    if (sample) {
      heading(title.replace(/:$/, ''));
      let start = i + 1;
      while (start < lines.length && !lines[start].trim()) start++;
      if (/^\s*```/.test(lines[start] || '')) { i = start - 1; continue; }
      let stop = start;
      while (stop < lines.length && lines[stop].trim() && !SAMPLE_LABEL.test(lines[stop].trim()) && !RULE_TITLE.test(lines[stop].trim())
        && !(examples && IO_LABEL.test(lines[stop].trim()))) stop++;
      if (stop > start) out.push(`<pre>${escapeHtml(lines.slice(start, stop).join('\n').trimEnd())}</pre>`);
      i = stop - 1;
      continue;
    }
    if (rule || hash) { heading(title); continue; }
    const item = trimmed.match(/^[-*•]\s+(?=\S)(.+)$/);
    if (item) {
      if (paragraph.length) flush();
      list.push(item[1]);
    } else if (list.length && /^\s/.test(line)) list[list.length - 1] += ` ${trimmed}`;
    else {
      if (list.length) flush();
      paragraph.push(trimmed);
    }
  }
  flush();
  return formatHtml(out.join('\n'));
}

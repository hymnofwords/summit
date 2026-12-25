import { createJudge, initialCases } from './ide-judge.js';
// Summit 2.0 — 100% Offline Built-in Code IDE & Local Runner (Tier 1 + Tier 2)
// Zero external dependencies, strict CSP safe, Midnight Amber design system.

function esc(s) {
  return String(s ?? '')
    .replace(/&/g, '&amp;')
    .replace(/</g, '&lt;')
    .replace(/>/g, '&gt;')
    .replace(/"/g, '&quot;');
}

const CPP_KEYWORDS = new Set([
  'alignas', 'alignof', 'and', 'auto', 'bool', 'break', 'case', 'catch', 'char',
  'class', 'const', 'constexpr', 'continue', 'default', 'delete', 'do', 'double',
  'else', 'enum', 'explicit', 'export', 'extern', 'false', 'float', 'for', 'friend',
  'goto', 'if', 'inline', 'int', 'long', 'mutable', 'namespace', 'new', 'noexcept',
  'nullptr', 'operator', 'or', 'private', 'protected', 'public', 'return', 'short',
  'signed', 'sizeof', 'static', 'static_assert', 'struct', 'switch', 'template',
  'this', 'throw', 'true', 'try', 'typedef', 'typename', 'union', 'unsigned', 'using',
  'virtual', 'void', 'volatile', 'while', 'int64_t', 'uint64_t', 'size_t', 'll', 'vi'
]);

const CPP_TYPES = new Set([
  'string', 'vector', 'array', 'map', 'unordered_map', 'set', 'unordered_set',
  'multiset', 'pair', 'tuple', 'deque', 'queue', 'stack', 'priority_queue',
  'bitset', 'string_view', 'cin', 'cout', 'cerr', 'endl', 'ios', 'std', 'sort',
  'reverse', 'min', 'max', 'swap', 'abs', 'gcd', 'lcm', 'lower_bound', 'upper_bound'
]);

const PY_KEYWORDS = new Set([
  'False', 'None', 'True', 'and', 'as', 'assert', 'async', 'await', 'break', 'class',
  'continue', 'def', 'del', 'elif', 'else', 'except', 'finally', 'for', 'from',
  'global', 'if', 'import', 'in', 'is', 'lambda', 'nonlocal', 'not', 'or', 'pass',
  'raise', 'return', 'try', 'while', 'with', 'yield'
]);

const PY_BUILTINS = new Set([
  'abs', 'all', 'any', 'bin', 'bool', 'chr', 'dict', 'enumerate', 'filter', 'float',
  'input', 'int', 'len', 'list', 'map', 'max', 'min', 'ord', 'pow', 'print', 'range',
  'reversed', 'set', 'sorted', 'str', 'sum', 'tuple', 'zip', 'sys', 'main'
]);

const words = text => new Set(text.split(/\s+/));
const languages = {
  cpp: { label: 'C++20 (g++)', tool: 'g++', keywords: CPP_KEYWORDS, types: CPP_TYPES, seed: 'argv[1]' },
  c: {
    label: 'C17 (gcc)', tool: 'gcc', seed: 'argv[1]',
    keywords: words('auto break case char const continue default do double else enum extern float for goto if inline int long register restrict return short signed sizeof static struct switch typedef union unsigned void volatile while _Bool _Complex _Generic _Static_assert'),
    types: words('size_t int64_t uint64_t bool true false NULL FILE stdin stdout stderr scanf printf getchar putchar puts fgets malloc calloc realloc free qsort strlen strcmp memcpy memset')
  },
  java: {
    label: 'Java (JDK)', tool: 'Java', seed: 'args[0]',
    keywords: words('abstract assert boolean break byte case catch char class const continue default do double else enum extends final finally float for if implements import instanceof int interface long native new package private protected public record return short static strictfp super switch synchronized this throw throws transient try var void volatile while true false null'),
    types: words('String StringBuilder System Math Integer Long Double Character Boolean Scanner ArrayList HashMap HashSet TreeMap TreeSet PriorityQueue ArrayDeque List Map Set Arrays Collections BufferedReader InputStreamReader StringTokenizer IOException PrintWriter')
  },
  python: { label: 'Python 3', tool: 'Python', keywords: PY_KEYWORDS, types: PY_BUILTINS, seed: 'sys.argv[1]' },
  javascript: {
    label: 'JavaScript (Node.js)', tool: 'Node.js', seed: 'process.argv[2]',
    keywords: words('as async await break case catch class const continue debugger default delete do else export extends false finally for from function if import in instanceof let new null of return static super switch this throw true try typeof undefined var void while yield'),
    types: words('Array BigInt Boolean Buffer console Date Error JSON Map Math Number Object Promise RegExp Set String Uint8Array Int32Array parseFloat parseInt process require')
  }
};
const languageIds = Object.keys(languages);

function highlightCode(code, lang) {
  const src = String(code ?? '');
  if (!src) return '\n';
  const isPy = lang === 'python';
  const { keywords: kwSet, types: tySet } = languages[lang];

  let out = '';
  let i = 0;
  const n = src.length;
  while (i < n) {
    const ch = src[i];
    // Comments
    if (isPy && ch === '#') {
      let j = src.indexOf('\n', i);
      if (j === -1) j = n;
      out += `<span class="ide-tok-com">${esc(src.slice(i, j))}</span>`;
      i = j;
      continue;
    }
    if (!isPy && ch === '/' && src[i + 1] === '/') {
      let j = src.indexOf('\n', i);
      if (j === -1) j = n;
      out += `<span class="ide-tok-com">${esc(src.slice(i, j))}</span>`;
      i = j;
      continue;
    }
    if (!isPy && ch === '/' && src[i + 1] === '*') {
      let j = src.indexOf('*/', i + 2);
      j = j === -1 ? n : j + 2;
      out += `<span class="ide-tok-com">${esc(src.slice(i, j))}</span>`;
      i = j;
      continue;
    }
    // C and C++ preprocessor directives
    if ((lang === 'cpp' || lang === 'c') && ch === '#' && (i === 0 || src[i - 1] === '\n' || /^\s*$/.test(src.slice(src.lastIndexOf('\n', i - 1) + 1, i)))) {
      let j = src.indexOf('\n', i);
      if (j === -1) j = n;
      out += `<span class="ide-tok-pre">${esc(src.slice(i, j))}</span>`;
      i = j;
      continue;
    }
    // Strings / chars
    if (ch === '"' || ch === "'" || (lang === 'javascript' && ch === '`')) {
      let j = i + 1;
      while (j < n) {
        if (src[j] === '\\') { j += 2; continue; }
        if (src[j] === ch) { j++; break; }
        if (src[j] === '\n' && ch !== '`') break;
        j++;
      }
      out += `<span class="ide-tok-str">${esc(src.slice(i, j))}</span>`;
      i = j;
      continue;
    }
    // Numbers
    if (/\d/.test(ch) && (i === 0 || !/[A-Za-z_]/.test(src[i - 1]))) {
      let j = i + 1;
      while (j < n && /[0-9a-fA-FxXoObB._'eE+-]/.test(src[j])) {
        if ((src[j] === '+' || src[j] === '-') && !/[eE]/.test(src[j - 1])) break;
        j++;
      }
      out += `<span class="ide-tok-num">${esc(src.slice(i, j))}</span>`;
      i = j;
      continue;
    }
    // Identifiers / keywords
    if (/[A-Za-z_]/.test(ch)) {
      let j = i + 1;
      while (j < n && /[A-Za-z0-9_]/.test(src[j])) j++;
      const word = src.slice(i, j);
      if (kwSet.has(word)) out += `<span class="ide-tok-kw">${esc(word)}</span>`;
      else if (tySet.has(word)) out += `<span class="ide-tok-ty">${esc(word)}</span>`;
      else out += esc(word);
      i = j;
      continue;
    }
    out += esc(ch);
    i++;
  }
  return out.endsWith('\n') ? out + ' ' : out + '\n';
}

function updateGutter(gutterEl, code) {
  const lines = String(code ?? '').split('\n').length;
  let html = '';
  for (let i = 1; i <= lines; i++) html += `<span>${i}</span>`;
  gutterEl.innerHTML = html;
}

const PAIRS = { '(': ')', '{': '}', '[': ']', '"': '"', "'": "'" };

function bindSmartTextarea(ta, { onChange, onRun, onTest, onSave, comment }) {
  ta.addEventListener('keydown', (e) => {
    if ((e.ctrlKey || e.metaKey) && e.key === 'Enter') {
      e.preventDefault();
      if (e.repeat) return;
      if (e.shiftKey) onTest?.();
      else onRun?.();
      return;
    }
    if ((e.ctrlKey || e.metaKey) && e.key.toLowerCase() === 's') {
      e.preventDefault();
      if (!e.repeat) onSave?.();
      return;
    }
    const toggleComment = (e.ctrlKey || e.metaKey) && !e.altKey && e.key === '/';
    if (e.isComposing || (!toggleComment && (e.ctrlKey || e.metaKey || e.altKey))) return;
    const start = ta.selectionStart, end = ta.selectionEnd, val = ta.value;
    const lineStart = start === 0 ? 0 : val.lastIndexOf('\n', start - 1) + 1;
    const insert = (text, from = start, to = end, left = from + text.length, right = left) => {
      e.preventDefault();
      ta.setSelectionRange(from, to);
      // Chromium's native editing command preserves the undo history.
      if (!document.execCommand('insertText', false, text)) {
        ta.setRangeText(text, from, to, 'end');
        onChange?.();
      }
      ta.setSelectionRange(left, right);
    };

    if (e.key === 'Tab' && start === end && !e.shiftKey) return insert('    ');
    if (e.key === 'Tab' || toggleComment) {
      e.preventDefault();
      // Exclude the following line if the selection stops at its first column.
      const through = end > start && val[end - 1] === '\n' ? end - 1 : end;
      const newline = val.indexOf('\n', through);
      const last = newline < 0 ? val.length : newline;
      const lines = val.slice(lineStart, last).split('\n');
      const written = lines.filter(line => line.trim());
      const mark = comment();
      const commented = written.length > 0 && written.every(line => line.trimStart().startsWith(mark));
      const column = Math.min(...written.map(line => line.search(/\S/)));
      const change = line => {
        if (!toggleComment) return e.shiftKey ? line.replace(/^(?:\t| {1,4})/, '') : '    ' + line;
        if (!line.trim()) return line;
        const at = commented ? line.indexOf(mark) : column;
        return commented ? line.slice(0, at) + line.slice(at + mark.length).replace(/^ /, '') : `${line.slice(0, at)}${mark} ${line.slice(at)}`;
      };
      const changed = lines.map(change);
      const text = changed.join('\n');
      if (text === val.slice(lineStart, last)) return;
      const left = Math.max(lineStart, start + changed[0].length - lines[0].length);
      const right = end === start ? left : Math.max(left, end + text.length - (last - lineStart));
      return insert(text, lineStart, last, left, right);
    }

    if (e.key === 'Enter') {
      const line = val.slice(lineStart, start);
      const indent = line.match(/^\s*/)[0];
      const opensBlock = /[{:]\s*$/.test(line);
      const nextLine = '\n' + indent + (opensBlock ? '    ' : '');
      const closing = opensBlock && val[end] === '}' ? '\n' + indent : '';
      return insert(nextLine + closing, start, end, start + nextLine.length);
    }

    if (start !== end) return;
    const next = val[end];
    if (next === e.key && Object.values(PAIRS).includes(e.key)) {
      e.preventDefault();
      ta.setSelectionRange(end + 1, end + 1);
      return;
    }
    if (e.key === 'Backspace' && start && next && PAIRS[val[start - 1]] === next) {
      return insert('', start - 1, start + 1);
    }
    // A quote after a letter or digit is an apostrophe or closes something: don't, 1'000.
    if (/["']/.test(e.key) && /\w/.test(val[start - 1] || '')) return;
    if (Object.hasOwn(PAIRS, e.key) && (!next || /[\s)\]},;]/.test(next))) {
      return insert(e.key + PAIRS[e.key], start, end, start + 1);
    }
  });
}

function statusPillHtml(status) {
  const s = String(status || '').toUpperCase();
  if (s === 'AC' || s === 'OK' || s === 'PASS') return `<span class="pill pill-ok">${esc(s)}</span>`;
  if (s === 'WA' || s === 'PARTIAL' || s === 'TLE' || s === 'RE' || s === 'OLE' || s === 'CE') return `<span class="pill pill-danger">${esc(s)}</span>`;
  return `<span class="pill">${esc(s || 'READY')}</span>`;
}

const DEFAULT_BRUTE_CPP = `#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    // Slow but obviously correct reference
    return 0;
}
`;

const DEFAULT_GEN_CPP = `#include <bits/stdc++.h>
using namespace std;

int main(int argc, char** argv) {
    unsigned seed = argc > 1 ? (unsigned)stoul(argv[1]) : 1u;
    mt19937 rng(seed);
    int n = uniform_int_distribution<int>(1, 10)(rng);
    cout << n << '\\n';
    return 0;
}
`;

const generators = {
  cpp: DEFAULT_GEN_CPP,
  c: `#include <stdio.h>
#include <stdlib.h>

int main(int argc, char **argv) {
    srand(argc > 1 ? (unsigned)strtoul(argv[1], NULL, 10) : 1);
    printf("%d\\n", 1 + rand() % 10);
    return 0;
}
`,
  java: `import java.util.Random;

public class Main {
    public static void main(String[] args) {
        Random rng = new Random(Long.parseLong(args[0]));
        System.out.println(1 + rng.nextInt(10));
    }
}
`,
  python: `import random, sys

rng = random.Random(int(sys.argv[1]))
print(rng.randint(1, 10))
`,
  javascript: `const seed = Number(process.argv[2]);
const value = (Math.imul(seed, 1664525) + 1013904223) >>> 0;
console.log(1 + (value % 10));
`
};

export async function mountOfflineIde(container, { problemId, api, toast, contestActive = false }) {
  if (!container) return;
  container.innerHTML = `<div class="card"><p class="muted small" style="margin:0">Loading offline IDE…</p></div>`;

  let loadFailed = false;
  const loadDraft = async key => {
    const res = await api(`/api/drafts?key=${encodeURIComponent(`ide:${problemId}:${key}`)}`).catch(() => { loadFailed = true; });
    return res?.draft?.payload || {};
  };
  const [statusData, sampleData, meta, drafts] = await Promise.all([
    api('/api/ide/status').catch(() => { loadFailed = true; return {}; }),
    api(`/api/ide/samples?id=${encodeURIComponent(problemId)}`).catch(() => ({ samples: [] })),
    loadDraft('meta'),
    Promise.all(languageIds.map(loadDraft))
  ]);
  if (!container.isConnected) return;
  if (loadFailed) {
    container.innerHTML = '<div class="alert alert-danger">Could not load the IDE or its saved drafts. Reopen this problem to retry.</div>';
    return;
  }
  const { templates = {}, toolchains = {}, learnPacks = [] } = statusData;
  let lang = languageIds.includes(meta.lang) ? meta.lang : 'cpp';
  let mode = meta.mode === 'debug' ? 'debug' : 'release';
  let activeTab = 'tests';
  let running = false;
  let saveTimer = null;

  const buffers = {};
  const stress = {};
  languageIds.forEach((id, index) => {
    const draft = drafts[index];
    buffers[id] = draft.code ?? templates[id] ?? '';
    // Before per-language stress drafts, these two fields were saved on the problem.
    const legacy = id === lang ? meta : {};
    const legacyBrute = id !== 'cpp' && legacy.bruteCode === DEFAULT_BRUTE_CPP ? null : legacy.bruteCode;
    const legacyGen = id !== 'cpp' && legacy.genCode === DEFAULT_GEN_CPP ? null : legacy.genCode;
    stress[id] = {
      bruteCode: draft.bruteCode ?? legacyBrute ?? (id === 'cpp' ? DEFAULT_BRUTE_CPP : templates[id] || ''),
      genCode: draft.genCode ?? legacyGen ?? generators[id]
    };
  });
  let customStdin = meta.stdin ?? (sampleData?.samples?.[0]?.input || '');
  const samples = sampleData?.samples || [];
  const taskNote = sampleData?.note || null;
  const { tests, sampleNames } = initialCases(samples, meta);
  const judge = createJudge({
    taskNote, container, samples, tests, meta, esc,
    save: immediate => immediate ? persistDraft(true) : scheduleSave(),
    source: () => ({ lang, mode, code: buffers[lang], available: toolchains[lang]?.available }),
    isBusy: () => running,
    setBusy: value => { running = value; },
    openPanel: () => {
      container.querySelector('[data-ide-tab="tests"]').click();
      const panel = container.querySelector('#ide-panel-tests');
      panel.scrollTop = 0;
      panel.scrollIntoView({ block: 'nearest' });
    }
  });
  let stressRounds = Number(meta.stressRounds) || 50;

  const isFull = () => Boolean(container.closest('.full'));
  const render = () => {
    const tc = toolchains[lang] || { available: false, version: '' };
    const code = buffers[lang] || '';
    const sampleCount = tests.length;
    container.innerHTML = `
      <div class="card ide-card">
        <div class="ide-toolbar">
          <div class="row" style="gap:6px;flex-wrap:wrap">
            <select id="ide-lang" class="ide-select" aria-label="Language">
              ${languageIds.map(id => `<option value="${id}" ${lang === id ? 'selected' : ''}>${languages[id].label}</option>`).join('')}
            </select>
            <select id="ide-mode" class="ide-select" aria-label="Compiler mode" ${['cpp', 'c'].includes(lang) ? '' : 'hidden disabled'}>
              <option value="release" ${mode === 'release' ? 'selected' : ''}>Release (-O2)</option>
              <option value="debug" ${mode === 'debug' ? 'selected' : ''}>Debug (-g -Wshadow)</option>
            </select>
            <span class="pill ${tc.available ? 'pill-ok' : 'pill-danger'}" title="${esc(tc.version || 'Compiler or runtime missing. Restart Summit after installation.')}">
              ${languages[lang].tool} ${tc.available ? 'ready' : 'unavailable'}
            </span>
            <span class="small muted" id="ide-save-state">${contestActive ? "Fair Mode · session only" : "Saved locally"}</span>
          </div>
          <div class="row" style="gap:6px;flex-wrap:wrap">
            <button type="button" class="btn btn-sm ide-tool" id="ide-btn-template" title="Reset editor to starter template">Template</button>
            <button type="button" class="btn btn-sm ide-tool" id="ide-btn-copy" title="Copy code to clipboard">Copy</button>
            <button type="button" class="btn btn-sm ide-tool" data-font="-1" title="Smaller code text" aria-label="Smaller code text">A−</button>
            <button type="button" class="btn btn-sm ide-tool" data-font="1" title="Larger code text" aria-label="Larger code text">A+</button>
            <button type="button" class="btn btn-sm" id="ide-btn-tools" aria-expanded="false">Tools ▾</button>
            <button type="button" class="btn btn-sm" id="ide-btn-full" aria-pressed="${isFull()}">${isFull() ? 'Exit full screen' : 'Full screen'}</button>
            <button type="button" class="btn btn-sm btn-accent" id="ide-btn-run" title="Run with your own input (Ctrl+Enter)" ${running || !tc.available ? 'disabled' : ''}>${running ? 'Running…' : '▶ Run'}</button>
            <button type="button" class="btn btn-sm" id="ide-btn-test-all" title="Run enabled cases (Ctrl+Alt+B or Ctrl+Shift+Enter)" ${running || !tc.available || sampleCount === 0 ? 'disabled' : ''}>Run Tests (${sampleCount})</button>
          </div>
        </div>

        <div class="ide-work">
        <div class="ide-editor-wrap">
          <div class="ide-gutter" id="ide-gutter" aria-hidden="true"></div>
          <div class="ide-code-stack">
            <pre class="ide-highlight" id="ide-highlight" aria-hidden="true"><code id="ide-highlight-code"></code></pre>
            <textarea class="ide-textarea" id="ide-editor" spellcheck="false" autocomplete="off" autocorrect="off" autocapitalize="off" aria-label="Source code editor">${esc(code)}</textarea>
          </div>
        </div>
        <div class="work-divider" data-divider="code" role="separator" tabindex="0" aria-orientation="horizontal" aria-label="Height of the code area" title="Drag to resize. Double-click to reset."></div>

        <div class="ide-lower">
        <div class="ide-tabs" role="tablist">
          <button type="button" class="ide-tab ${activeTab === 'run' ? 'active' : ''}" data-ide-tab="run">Run (I/O)</button>
          <button type="button" class="ide-tab ${activeTab === 'tests' ? 'active' : ''}" data-ide-tab="tests">Tests (${sampleCount})</button>
          ${!contestActive && learnPacks.length > 0 ? `<button type="button" class="ide-tab ${activeTab === 'learn' ? 'active' : ''}" data-ide-tab="learn">Learn Grader</button>` : ''}
          <button type="button" class="ide-tab ${activeTab === 'stress' ? 'active' : ''}" data-ide-tab="stress">Stress Test</button>
        </div>

        <div class="ide-panel" id="ide-panel-run" ${activeTab === 'run' ? '' : 'hidden'}>
          <div class="ide-io-grid">
            <div>
              <label for="ide-stdin">Standard Input (stdin)</label>
              <textarea id="ide-stdin" class="ide-io-box" spellcheck="false" placeholder="Paste test input here…">${esc(customStdin)}</textarea>
            </div>
            <div>
              <div class="row-between" style="margin-bottom:4px">
                <label style="margin:0">Output</label>
                <span id="ide-run-meta" class="small muted"></span>
              </div>
              <pre id="ide-stdout" class="ide-out-box"><span class="muted">Click ▶ Run (or Ctrl+Enter) to compile and execute locally.</span></pre>
            </div>
          </div>
          <pre id="ide-compiler-out" class="ide-diag-box hidden"></pre>
        </div>

        <div class="ide-panel" id="ide-panel-tests" ${activeTab === 'tests' ? '' : 'hidden'}>
          ${judge.panel()}
        </div>

        ${!contestActive && learnPacks.length > 0 ? `
          <div class="ide-panel" id="ide-panel-learn" ${activeTab === 'learn' ? '' : 'hidden'}>
            <p class="small muted" style="margin:0 0 8px">Grade the code in the editor above directly against any local Learn Practice pack (<code>tests.json</code>).</p>
            <div class="row" style="gap:8px;flex-wrap:wrap;margin-bottom:10px">
              <select id="ide-pack-article" class="ide-select">
                ${learnPacks.map((p) => `<option value="${esc(p.articleId)}">${esc(p.articleId)} (${p.tasks.length} tasks)</option>`).join('')}
              </select>
              <select id="ide-pack-task" class="ide-select"></select>
              <button type="button" class="btn btn-sm btn-accent" id="ide-run-pack-btn" ${running || !tc.available ? 'disabled' : ''}>Grade Task</button>
            </div>
            <div id="ide-pack-result"></div>
          </div>
        ` : ''}

        <div class="ide-panel" id="ide-panel-stress" ${activeTab === 'stress' ? '' : 'hidden'}>
          <p class="small muted" style="margin:0 0 8px">Differential test your editor code against a slow brute force and a random generator (<code>${languages[lang].seed}</code> is the seed).</p>
          <div class="ide-io-grid">
            <div>
              <label for="ide-brute">Brute Force (reference)</label>
              <textarea id="ide-brute" class="ide-io-box ide-code-mini" spellcheck="false">${esc(stress[lang].bruteCode)}</textarea>
            </div>
            <div>
              <label for="ide-gen">Generator (${languages[lang].seed})</label>
              <textarea id="ide-gen" class="ide-io-box ide-code-mini" spellcheck="false">${esc(stress[lang].genCode)}</textarea>
            </div>
          </div>
          <div class="row" style="gap:8px;margin-top:8px;flex-wrap:wrap">
            <label class="row small" style="margin:0;gap:6px">Rounds:
              <input id="ide-stress-rounds" type="number" min="1" max="200" value="${stressRounds}" style="width:76px">
            </label>
            <button type="button" class="btn btn-sm btn-accent" id="ide-run-stress-btn" ${running || !tc.available ? 'disabled' : ''}>Run Stress Test</button>
            <button type="button" class="btn btn-sm" id="ide-stop-stress" hidden>Stop</button>
          </div>
          <div id="ide-stress-result" style="margin-top:10px"></div>
        </div>
        </div>
        </div>
      </div>
    `;
    wire();
  };

  let saveQueue = Promise.resolve(true);
  let revision = 0;
  let currentRun = null;
  const saveState = text => {
    const label = container.querySelector('#ide-save-state');
    if (label) label.textContent = text;
  };

  const persistDraft = (silent = true, leaving = false) => {
    clearTimeout(saveTimer);
    saveTimer = null;
    if (contestActive) return Promise.resolve(true);
    const id = ++revision;
    const snapshot = [
      [lang, { code: buffers[lang], ...stress[lang] }],
      ['meta', { lang, mode, stdin: customStdin, tests, sampleNames, ...judge.preferences(), stressRounds }]
    ].map(([key, payload]) => JSON.stringify({ key: `ide:${problemId}:${key}`, payload }));
    const keepalive = leaving && new Blob(snapshot).size < 60000;
    saveState('Saving…');
    // Serialize snapshots, including the switch away from the previous language.
    saveQueue = saveQueue.then(async () => {
      const writes = await Promise.allSettled(snapshot.map(body => api('/api/drafts', { method: 'POST', body, keepalive })));
      const saved = writes.every(r => r.status === 'fulfilled');
      if (id === revision) saveState(saved ? 'Saved locally' : 'Save failed');
      if (!saved) toast?.('Could not save the IDE draft. Keep a copy of your code.', 'error');
      else if (!silent) toast?.('IDE code saved locally.', 'info');
      return saved;
    });
    return saveQueue;
  };

  const scheduleSave = () => {
    if (contestActive) return;
    revision++;
    saveState('Saving…');
    clearTimeout(saveTimer);
    saveTimer = setTimeout(() => persistDraft(true), 600);
  };

  const flush = () => saveTimer ? persistDraft(true, true) : saveQueue;
  const onHidden = () => { if (document.hidden) flush(); };
  window.addEventListener('pagehide', flush);
  document.addEventListener('visibilitychange', onHidden);
  container.closeEditor = async () => {
    if (!await flush() && !window.confirm('Your latest code could not be saved. Leave this problem anyway?')) {
      scheduleSave();
      return false;
    }
    window.removeEventListener('pagehide', flush);
    document.removeEventListener('visibilitychange', onHidden);
    judge.cancel();
    currentRun?.abort();
    return true;
  };

  const clearRun = kind => {
    if (currentRun?.kind === kind) currentRun.abort();
    const result = container.querySelector(`#ide-${kind}-result`);
    if (result) result.replaceChildren();
    if (kind === 'run') {
      for (const selector of ['#ide-stdout', '#ide-run-meta', '#ide-compiler-out']) {
        container.querySelector(selector)?.replaceChildren();
      }
      container.querySelector('#ide-compiler-out')?.classList.add('hidden');
    }
  };

  const invalidateSource = () => {
    judge.invalidate();
    for (const kind of ['run', 'stress', 'pack']) clearRun(kind);
  };

  const startRun = kind => {
    if (running || !toolchains[lang]?.available) return null;
    running = true;
    const controller = new AbortController();
    controller.kind = kind;
    currentRun = controller;
    if (kind === 'stress') container.querySelector('#ide-stop-stress').hidden = false;
    judge.sync();
    persistDraft(true);
    return controller;
  };
  const finishRun = () => {
    container.querySelector('#ide-stop-stress').hidden = true;
    currentRun = null;
    running = false;
    judge.sync();
  };

  const renderBatchResultHtml = (res, headingPrefix = '') => {
    if (!res.compileOk) {
      return `
        <div class="alert alert-danger small"><strong>Compilation failed (${esc(res.status)})</strong></div>
        <pre class="ide-diag-box">${esc(res.compilerOutput)}</pre>
      `;
    }
    const allOk = res.passed === res.total;
    return `
      <div class="alert ${allOk ? 'alert-ok' : 'alert-warn'} small">
        <strong>${esc(headingPrefix)}${res.passed}/${res.total} cases passed</strong>
        ${allOk ? ' — All tests matched!' : ' — Check the failing cases below.'}
      </div>
      ${res.compilerOutput ? `<pre class="ide-diag-box">${esc(res.compilerOutput)}</pre>` : ''}
    `;
  };

  const doRun = async () => {
    const job = startRun('run');
    if (!job) return;
    container.querySelector('[data-ide-tab="run"]').click();
    const stdoutEl = container.querySelector('#ide-stdout');
    const metaEl = container.querySelector('#ide-run-meta');
    const diagEl = container.querySelector('#ide-compiler-out');
    if (metaEl) metaEl.textContent = 'Compiling & running…';
    if (stdoutEl) stdoutEl.textContent = 'Running locally…';
    try {
      diagEl?.classList.add('hidden');
      const res = await api('/api/ide/run', {
        signal: job.signal,
        method: 'POST',
        body: JSON.stringify({ lang, code: buffers[lang], stdin: customStdin, mode, timeLimitMs: 3000 })
      });
      if (job.signal.aborted) return;
      if (metaEl) metaEl.innerHTML = `${statusPillHtml(res.status)} · ${res.timeMs} ms`;
      if (diagEl) {
        if (res.compilerOutput) {
          diagEl.textContent = res.compilerOutput;
          diagEl.classList.remove('hidden');
        } else {
          diagEl.classList.add('hidden');
        }
      }
      if (stdoutEl) {
        if (res.status === 'CE' || res.status === 'UNAVAILABLE') {
          stdoutEl.innerHTML = `<span class="ide-err-text">${esc(res.status === 'UNAVAILABLE' ? res.compilerOutput : 'Compilation error — see diagnostics below.')}</span>`;
        } else {
          let out = res.stdout || '';
          if (res.status === 'RE' && res.exitCode != null) out += `\nExit code ${res.exitCode}`;
          if (res.status === 'TLE') out += '\nTime limit exceeded.';
          if (res.status === 'OLE') out += '\nOutput limit exceeded.';
          if (res.stderr) out += (out ? '\n' : '') + `[stderr]\n${res.stderr}`;
          if (!out) out = '(no output)';
          stdoutEl.textContent = out;
        }
      }
    } catch (err) {
      if (job.signal.aborted) return;
      if (metaEl) metaEl.innerHTML = statusPillHtml('ERROR');
      if (stdoutEl) stdoutEl.textContent = err.message;
    } finally {
      finishRun();
    }
  };

  const wire = () => {
    const ta = container.querySelector('#ide-editor');
    const hl = container.querySelector('#ide-highlight');
    const hlCode = container.querySelector('#ide-highlight-code');
    const gutter = container.querySelector('#ide-gutter');

    const syncEditor = () => {
      if (buffers[lang] !== ta.value) invalidateSource();
      buffers[lang] = ta.value;
      hlCode.innerHTML = highlightCode(ta.value, lang);
      updateGutter(gutter, ta.value);
    };
    const syncScroll = () => {
      hl.scrollTop = ta.scrollTop;
      hl.scrollLeft = ta.scrollLeft;
      gutter.scrollTop = ta.scrollTop;
    };
    // Parsing a textarea in HTML consumes a leading newline.
    ta.value = buffers[lang];
    syncEditor();
    ta.addEventListener('input', () => { syncEditor(); scheduleSave(); });
    ta.addEventListener('scroll', syncScroll);
    bindSmartTextarea(ta, {
      onChange: () => { syncEditor(); scheduleSave(); },
      onRun: doRun,
      comment: () => (lang === 'python' ? '#' : '//'),
      onTest: () => judge.run(),
      onSave: () => {
        if (judge.preferences().judgeOnSave && !running && tests.some(t => t.enabled !== false) && toolchains[lang]?.available) judge.run();
        else persistDraft(false);
      }
    });

    container.querySelector('#ide-lang').onchange = (e) => {
      buffers[lang] = ta.value;
      persistDraft(true);
      judge.invalidate();
      lang = e.target.value;
      render();
      persistDraft(true);
    };
    container.querySelector('#ide-mode').onchange = (e) => {
      invalidateSource();
      mode = e.target.value;
      scheduleSave();
    };
    container.querySelector('#ide-btn-tools').onclick = (e) => {
      const open = container.querySelector('.ide-toolbar').classList.toggle('tools-open');
      e.currentTarget.setAttribute('aria-expanded', String(open));
    };
    container.querySelector('#ide-btn-template').onclick = () => {
      if (ta.value.trim() && ta.value !== templates[lang] && !window.confirm('Replace editor contents with the starter template?')) return;
      judge.invalidate();
      buffers[lang] = templates[lang] || '';
      scheduleSave();
      render();
    };
    container.querySelector('#ide-btn-copy').onclick = async () => {
      try {
        await navigator.clipboard.writeText(buffers[lang] || '');
        toast?.('Code copied to clipboard.', 'info');
      } catch {
        ta.select();
        document.execCommand('copy');
        toast?.('Code copied.', 'info');
      }
    };
    container.querySelector('#ide-btn-run').onclick = doRun;
    const stdinEl = container.querySelector('#ide-stdin');
    if (stdinEl) {
      stdinEl.value = customStdin;
      stdinEl.addEventListener('input', () => { clearRun('run'); customStdin = stdinEl.value; scheduleSave(); });
    }

    container.querySelectorAll('.ide-tab').forEach((btn) => {
      btn.onclick = () => {
        activeTab = btn.dataset.ideTab;
        container.querySelectorAll('.ide-tab').forEach((b) => b.classList.toggle('active', b === btn));
        container.querySelectorAll('.ide-panel').forEach((p) => { p.hidden = p.id !== `ide-panel-${activeTab}`; });
      };
    });

    // Learn Practice Grader wiring
    const artSel = container.querySelector('#ide-pack-article');
    const taskSel = container.querySelector('#ide-pack-task');
    if (artSel && taskSel) {
      const fillTasks = () => {
        const pack = learnPacks.find((p) => p.articleId === artSel.value);
        taskSel.innerHTML = (pack?.tasks || []).map((t) => `<option value="${esc(t.id)}">${esc(t.id)} · ${esc(t.title)} (${t.testCount})</option>`).join('');
      };
      artSel.onchange = () => { clearRun('pack'); fillTasks(); };
      taskSel.onchange = () => clearRun('pack');
      fillTasks();
      container.querySelector('#ide-run-pack-btn').onclick = async () => {
        const job = startRun('pack');
        if (!job) return;
        const resEl = container.querySelector('#ide-pack-result');
        resEl.innerHTML = `<div class="small muted">Grading ${esc(artSel.value)} task ${esc(taskSel.value)}…</div>`;
        try {
          const res = await api('/api/ide/run-learn-pack', {
            signal: job.signal,
            method: 'POST',
            body: JSON.stringify({ articleId: artSel.value, taskId: taskSel.value, lang, code: buffers[lang], mode, timeLimitMs: 3000 })
          });
          if (job.signal.aborted) return;
          let html = renderBatchResultHtml(res, `${res.articleId} · ${res.taskId} ${res.title}: `);
          if (res.compileOk) {
            html += `<div class="stack" style="margin-top:8px">` + res.results.map((r) => `
              <div class="ide-test-card">
                <div class="row-between">
                  <div><strong>${esc(r.name)}</strong> ${statusPillHtml(r.status)}</div>
                  <span class="small muted">${r.timeMs} ms</span>
                </div>
                ${r.diff ? `<div class="judge-mismatch">Line ${r.diff.line}, token ${r.diff.token} · Expected ${esc(r.diff.expected ?? '(missing)')} · Got ${esc(r.diff.got ?? '(missing)')}</div>` : ''}
                ${r.status !== 'AC' ? `
                  <div class="ide-io-grid" style="margin-top:6px">
                    <div><span class="small muted">Input</span><pre class="ide-diag-box">${esc(r.input)}</pre></div>
                    <div><span class="small muted">Expected vs Got</span><pre class="ide-diag-box">EXP:\n${esc(r.expected)}\n\nGOT:\n${esc(r.got || r.stderr || '(empty)')}</pre></div>
                  </div>` : ''}
              </div>
            `).join('') + `</div>`;
          }
          resEl.innerHTML = html;
        } catch (err) {
          if (!job.signal.aborted) resEl.innerHTML = `<div class="alert alert-danger small">${esc(err.message)}</div>`;
        } finally {
          finishRun();
        }
      };
    }

    // Stress Tester wiring
    const bruteEl = container.querySelector('#ide-brute');
    const genEl = container.querySelector('#ide-gen');
    const roundsEl = container.querySelector('#ide-stress-rounds');
    if (bruteEl) bruteEl.value = stress[lang].bruteCode;
    if (genEl) genEl.value = stress[lang].genCode;
    if (bruteEl) bruteEl.addEventListener('input', () => { clearRun('stress'); stress[lang].bruteCode = bruteEl.value; scheduleSave(); });
    if (genEl) genEl.addEventListener('input', () => { clearRun('stress'); stress[lang].genCode = genEl.value; scheduleSave(); });
    if (roundsEl) roundsEl.addEventListener('change', () => { clearRun('stress'); stressRounds = Math.max(1, Math.min(200, Math.round(Number(roundsEl.value) || 50))); roundsEl.value = stressRounds; scheduleSave(); });

    const stressBtn = container.querySelector('#ide-run-stress-btn');
    if (stressBtn) {
      container.querySelector('#ide-stop-stress').onclick = () => {
        clearRun('stress');
        container.querySelector('#ide-stress-result').textContent = 'Stopped. The current process may take a moment to exit.';
      };
      stressBtn.onclick = async () => {
        const job = startRun('stress');
        if (!job) return;
        const resEl = container.querySelector('#ide-stress-result');
        resEl.innerHTML = `<div class="small muted">Compiling sol, brute, and gen — running up to ${stressRounds} rounds…</div>`;
        try {
          const res = await api('/api/ide/stress', {
            signal: job.signal,
            method: 'POST',
            body: JSON.stringify({ lang, solCode: buffers[lang], ...stress[lang], rounds: stressRounds, mode, timeLimitMs: 2000 })
          });
          if (job.signal.aborted) return;
          if (res.ok) {
            resEl.innerHTML = `<div class="alert alert-ok small"><strong>PASS — ${res.roundsRun}/${res.roundsRun} random rounds matched!</strong> (${res.totalMs} ms)</div>`;
          } else if (res.phase?.startsWith('compile_')) {
            resEl.innerHTML = `<div class="alert alert-danger small"><strong>Compile failed (${esc(res.phase)})</strong></div><pre class="ide-diag-box">${esc(res.compilerOutput)}</pre>`;
          } else {
            resEl.innerHTML = `
              <div class="alert alert-danger small"><strong>${res.phase === 'diff' ? 'Mismatch / ' : ''}${esc(res.status)} on round ${res.round} (${esc(res.phase)})</strong></div>
              <div class="ide-io-grid" style="margin-top:6px">
                <div><span class="small muted">Failing Input</span><pre class="ide-diag-box">${esc(res.input || '(none)')}</pre></div>
                <div><span class="small muted">Expected (Brute) vs Got (Yours)</span><pre class="ide-diag-box">EXP:\n${esc(res.expected || '')}\n\nGOT:\n${esc(res.got || res.stderr || '(empty)')}</pre></div>
              </div>
            `;
          }
        } catch (err) {
          if (!job.signal.aborted) resEl.innerHTML = `<div class="alert alert-danger small">${esc(err.message)}</div>`;
        } finally {
          finishRun();
        }
      };
    }

    judge.wire();
  };

  render();
}

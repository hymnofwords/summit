// Reads one problem statement from an online judge, when the user opens a problem that Summit has no copy of.
// The page loads in a hidden window. Only the statement leaves it: no tags, rating, comments or solutions.
const { BrowserWindow, session } = require('electron');

const SITES = {
  'www.codechef.com': { find: ['#problem-statement [class*="problemBodyContent"]', '#problem-statement'], live: true },
  'open.kattis.com': { find: ['.problembody'] },
  'dmoj.ca': { find: ['.content-description'] },
  'atcoder.jp': { find: ['#task-statement .lang-en', '#task-statement .lang-ja', '#task-statement'] },
  'oj.uz': { find: ['#statement'] },
  'codeforces.com': { find: ['.problem-statement'] },
  'usaco.org': { find: ['#probtext-text', '.problem-text'] },
  'www.spoj.com': { find: ['#problem-body'] },
  'algoblazer.com': { find: ['div:has(> .problem-description)'], drop: 'nav, div:has(> h1), div:has(> [title^="Time limit"])' },
  'cses.fi': { find: ['.content > .md'] },
  'leetcode.com': { find: ['[data-track-load="description_content"]'], live: true }
};
const WAIT_MS = 25000;
const CHECK = /just a moment|attention required|verif/i;
const MAX_FILE = 25 * 1024 * 1024;

const judgeSession = () => session.fromPartition('persist:judges');
const siteOf = (url) => {
  try {
    const { protocol, hostname } = new URL(url);
    return protocol === 'https:' && Object.hasOwn(SITES, hostname) ? SITES[hostname] : null;
  } catch {
    return null;
  }
};

/** Runs inside the judge's page. Returns plain statement HTML with formulas as TeX, or null while it is not there. */
async function extract({ find, live, drop }) {
  const pick = (doc) => find.map((s) => doc.querySelector(s)).find((el) => el && el.textContent.trim().length > 1);
  if (!pick(document) && !document.querySelector(find.at(-1))) return null;
  // Scripts turn formulas into pictures of formulas. The page as it was sent still has the TeX.
  let doc = document;
  if (!live) {
    const sent = new DOMParser().parseFromString(await (await fetch(location.href)).text(), 'text/html');
    if (sent.querySelector(find.at(-1))) doc = sent;
  }
  const root = pick(doc) || doc.querySelector(find.at(-1));

  const esc = (s) => s.replace(/&/g, '&amp;').replace(/</g, '&lt;').replace(/>/g, '&gt;').replace(/"/g, '&quot;');
  const math = (tex, display) => `<${display ? 'div' : 'span'} class="math math-${display ? 'display' : 'inline'}">${esc(tex.trim())}</${display ? 'div' : 'span'}>`;
  const DROP = new Set(['script', 'style', 'noscript', 'button', 'svg', 'form', 'input', 'select', 'textarea', 'template', 'link', 'meta']);
  const KEEP = { tt: 'code', kbd: 'code', samp: 'code', var: 'em', center: 'div', section: 'div', article: 'div', header: 'div', figure: 'div', figcaption: 'p' };
  for (const t of 'h1 h2 h3 h4 h5 h6 p br ul ol li pre code b strong i em u s sub sup table thead tbody tfoot tr th td blockquote hr dl dt dd div'.split(' ')) KEEP[t] = t;
  const images = [];

  const preText = (el) => {
    let s = '';
    for (const n of el.childNodes) {
      if (n.nodeType === 3) s += n.data;
      else if (n.nodeName === 'BR') s += '\n';
      else if (n.nodeType === 1 && !DROP.has(n.localName)) {
        if (n.localName === 'div' && s && !s.endsWith('\n')) s += '\n';
        s += preText(n) + (n.localName === 'div' ? '\n' : '');
      }
    }
    return s;
  };
  const pre = (text) => `<pre>${esc(text.replace(/^\n+|\s+$/g, ''))}</pre>`;
  const IO = /^\s*(?:sample |example )?(input|output)\s*(\d*)\s*:?\s*$/i;

  const kids = (el) => [...el.childNodes].map(read).join('');
  let samples = 0;
  function read(node) {
    if (node.nodeType === 3) return esc(node.data.replace(/\s+/g, ' '));
    if (node.nodeType !== 1) return '';
    const name = node.localName;
    if (name === 'script' && /^math\/tex/.test(node.type)) return math(node.textContent, /display/.test(node.type));
    if (DROP.has(name) || (drop && node.matches(drop)) || node.matches('.notranslate, [class*="Accordion"], .problem-statement > .header, .MathJax, .MathJax_Preview')) return '';
    const tex = node.matches('.katex-display, .katex') ? node.querySelector('annotation')?.textContent
      : node.matches('.inline-math, .display-math') ? node.querySelector('img[alt]')?.alt
        : node.matches('.math-inline, .math-display') ? node.textContent
        : name === 'var' && location.hostname === 'atcoder.jp' && !node.children.length ? node.textContent : null;
    if (tex) return math(tex, node.matches('.katex-display, .display-math, .math-display'));
    if (/display\s*:\s*none/.test(node.getAttribute('style') || '')) return '';

    if (name === 'pre' && location.hostname === 'atcoder.jp' && node.querySelector('var')) {
      return `<blockquote>${[...node.childNodes].map((n) => (n.nodeType === 3 ? esc(n.data).replace(/\n/g, '<br>') : read(n))).join('').replace(/^(<br>)+|(<br>)+$/g, '')}</blockquote>`;
    }
    if (name === 'pre') {
      // SPOJ writes "Input: ... Output: ..." inside one block.
      const labels = [...node.querySelectorAll('b, strong')].filter((b) => IO.test(b.textContent));
      if (!labels.length) return pre(preText(node));
      const mark = '\u0002';
      const copy = node.cloneNode(true);
      [...copy.querySelectorAll('b, strong')].filter((b) => IO.test(b.textContent)).forEach((b) => b.replaceWith(`${mark}${b.textContent}${mark}`));
      const parts = preText(copy).split(mark);
      let html = parts[0].trim() ? pre(parts[0]) : '';
      for (let i = 1; i < parts.length; i += 2) html += `<h4>Sample ${esc(parts[i].trim().replace(/:$/, ''))}</h4>${pre(parts[i + 1].replace(/^\s*:/, ''))}`;
      return html;
    }
    if (name === 'table' && node.matches('.sample')) {
      const labels = [...node.querySelectorAll('th')].map((th) => th.textContent.trim());
      const values = [...node.querySelectorAll('td pre')];
      if (labels.length === values.length) return labels.map((label, i) => `<h4>${esc(label)}</h4>${pre(preText(values[i]))}`).join('');
    }
    if (node.matches('.sample-test')) {
      return [...node.querySelectorAll('.input, .output')].map((box) => {
        if (box.matches('.input')) samples++;
        return `<h4>Sample ${box.matches('.input') ? 'Input' : 'Output'} ${samples}</h4>${pre(preText(box.querySelector('pre')))}`;
      }).join('');
    }
    if (node.matches('.section-title')) return `<h4>${kids(node)}</h4>`;
    if (name === 'span') {
      const style = node.className.match?.(/tex-font-style-(tt|bf|it)/)?.[1];
      const tag = { tt: 'code', bf: 'strong', it: 'em' }[style];
      return tag ? `<${tag}>${kids(node)}</${tag}>` : kids(node);
    }
    if (name === 'img') {
      const src = node.getAttribute('src') || node.dataset.src;
      if (!src) return '';
      images.push(new URL(src, location.href).href);
      return `<img src="judge-image:${images.length - 1}" alt="${esc(node.alt || '')}">`;
    }
    const japanese = /^h\d$/.test(name) && node.textContent.normalize('NFKC').match(/^\s*(入|出)力例\s*(\d*)/);
    if (japanese) return `<h3>Sample ${japanese[1] === '入' ? 'Input' : 'Output'} ${japanese[2]}</h3>`;
    const tag = KEEP[name];
    if (!tag) return kids(node);
    if (tag === 'br' || tag === 'hr') return `<${tag}>`;
    const span = ['colspan', 'rowspan'].filter((a) => /^\d+$/.test(node.getAttribute(a) || '')).map((a) => ` ${a}="${node.getAttribute(a)}"`).join('');
    return `<${tag}${span}>${kids(node)}</${tag}>`;
  }

  const html = read(root);
  let pdf = null;
  if (root.textContent.trim().length < 400) {
    const el = root.querySelector('iframe[src*=".pdf"], embed[src*=".pdf"], object[data*=".pdf"], a[href*=".pdf"]');
    if (el) {
      const link = new URL(el.getAttribute('src') || el.getAttribute('data') || el.getAttribute('href'), location.href);
      pdf = link.searchParams.get('file') ? new URL(link.searchParams.get('file'), link).href : link.href;
    }
  }
  if (!pdf && root.textContent.trim().length < 20 && !images.length) return null;

  const info = `${doc.body.textContent} ${[...doc.querySelectorAll('.problem-summary-item[title]')].map((e) => e.title).join(' ')}`.replace(/\s+/g, ' ');
  const cell = (label) => {
    const th = [...doc.querySelectorAll('th')].find((e) => e.textContent.trim().toLowerCase() === label);
    return th?.closest('table').querySelector('tbody tr')?.children[th.cellIndex]?.textContent.trim();
  };
  return {
    html, images, pdf,
    timeLimit: cell('time limit') || info.match(/time limit(?: per test)?\s*:?\s*([\d.]+ ?(?:ms|seconds?|secs?|s))/i)?.[1] || '',
    memoryLimit: cell('memory limit') || info.match(/memory limit(?: per test)?\s*:?\s*([\d.]+ ?(?:megabytes|[KMG]i?B?))/i)?.[1].replace(/ ?megabytes/i, ' MB') || ''
  };
}

async function download(url, wanted) {
  if (!url.startsWith('https:')) return null;
  try {
    const res = await judgeSession().fetch(url, { signal: AbortSignal.timeout(20000) });
    const bytes = Buffer.from(await res.arrayBuffer());
    const type = (res.headers.get('content-type') || '').split(';')[0].trim();
    if (!res.ok || bytes.length > MAX_FILE) return null;
    if (wanted === 'pdf') return bytes.subarray(0, 5).toString() === '%PDF-' ? bytes.toString('base64') : null;
    return /^image\/[\w.+-]+$/.test(type) ? `data:${type};base64,${bytes.toString('base64')}` : null;
  } catch {
    return null;
  }
}

/** { html, pdf, timeLimit, memoryLimit } or { problem: 'offline' | 'check' | 'missing' | 'unsupported' }. */
async function readStatement(url) {
  const site = siteOf(url);
  if (!site) return { problem: 'unsupported' };
  const win = new BrowserWindow({ show: false, width: 1100, height: 900, webPreferences: { session: judgeSession(), sandbox: true, contextIsolation: true, spellcheck: false } });
  const page = win.webContents;
  page.setAudioMuted(true);
  let status = 0;
  let failure = '';
  let ready = 0;
  page.on('did-navigate', (_event, _url, code) => { status = code; ready = 0; });
  page.on('dom-ready', () => { ready = Date.now(); });
  page.on('did-fail-load', (_event, code, name, _url, isMainFrame) => { if (isMainFrame && code !== -3) failure = name; });
  try {
    win.loadURL(url).catch(() => {});
    const code = `(${extract})(${JSON.stringify(site)})`;
    const until = Date.now() + WAIT_MS;
    let last = null;
    while (Date.now() < until) {
      await new Promise((done) => { setTimeout(done, 400); });
      if (failure) return { problem: 'offline' };
      if (status === 404 || status === 410) return { problem: 'missing' };
      // Asked of the frame, not of the page: that would wait until every advert has loaded.
      const found = await Promise.race([
        page.mainFrame.executeJavaScript(code).catch(() => null),
        new Promise((done) => { setTimeout(done, 8000, null); })
      ]);
      // A page that builds itself may still be growing.
      if (found && (!site.live || last?.html === found.html)) {
        const files = await Promise.all(found.images.slice(0, 40).map((src) => download(src, 'image')));
        const html = found.html.replace(/<img src="judge-image:(\d+)" alt="([^"]*)">/g, (_all, i, alt) => (files[i] ? `<img src="${files[i]}" alt="${alt}">` : alt));
        const pdf = found.pdf ? await download(found.pdf, 'pdf') : null;
        if (found.pdf && !pdf) return { problem: 'missing' };
        return { html, pdf, timeLimit: found.timeLimit, memoryLimit: found.memoryLimit };
      }
      last = found;
      if (!site.live && ready && Date.now() - ready > 8000 && !CHECK.test(page.getTitle())) break;
    }
    return { problem: CHECK.test(page.getTitle()) ? 'check' : 'missing' };
  } finally {
    win.destroy();
  }
}

module.exports = { judgeSession, siteOf, readStatement };

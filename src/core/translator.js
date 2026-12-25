/**
 * Shows problem statements in the learner's language, on this computer. The engine is in src/vendor/bergamot.
 * A statement in any other language goes into English first, then into the chosen language.
 * The files of one language come from Mozilla once (the same ones Firefox uses) and then stay in <data folder>/translator.
 */
import { createHash } from 'node:crypto';
import { existsSync, mkdirSync, renameSync, rmSync, writeFileSync } from 'node:fs';
import path from 'node:path';
import { promisify } from 'node:util';
import { Worker } from 'node:worker_threads';
import { zstdDecompress } from 'node:zlib';
import { languageOf } from './translate-html.js';

const unpack = promisify(zstdDecompress);
const RECORDS = 'https://firefox.settings.services.mozilla.com/v1/buckets/main/collections/translations-models-v2/records';
const FILES = 'https://firefox-settings-attachments.cdn.mozilla.net/';
const IDLE_MS = 5 * 60 * 1000;

/** Download size of each language in MB. */
const SIZES = {
  af: 25, ar: 24, az: 24, be: 24, bg: 25, bn: 14, bs: 24, ca: 25, cs: 24, da: 14, de: 25, el: 14, es: 24, et: 24, eu: 24, fa: 15, fi: 24,
  fr: 25, gl: 25, gu: 14, he: 14, hi: 14, hr: 24, hu: 24, id: 14, is: 24, it: 26, ja: 35, kn: 14, ko: 48, lt: 24, lv: 25, ml: 14, mr: 24,
  ms: 15, nb: 15, nl: 25, pl: 24, pt: 25, ro: 14, ru: 31, sk: 24, sl: 24, sq: 15, sr: 24, sv: 14, ta: 24, te: 14, th: 24, tl: 25, tr: 15,
  ug: 25, uk: 24, ur: 24, vi: 26, 'zh-Hans': 36, 'zh-Hant': 35
};
const english = new Intl.DisplayNames(['en'], { type: 'language' });
export const LANGUAGES = Object.entries(SIZES).map(([code, mb]) => ({
  code, mb, name: english.of(code), nativeName: new Intl.DisplayNames([code], { type: 'language' }).of(code), rtl: ['ar', 'fa', 'he', 'ug', 'ur'].includes(code)
})).sort((a, b) => a.name.localeCompare(b.name));

/** The newest complete set of files for a desktop computer. */
export function pickFiles(records) {
  const sets = new Map();
  for (const r of records) {
    if (!/^3\./.test(r.version) || (r.filter_expression && !r.filter_expression.includes("OS != 'Android'"))) continue;
    if (!sets.has(r.version)) sets.set(r.version, new Map());
    sets.get(r.version).set(r.fileType, r);
  }
  const newest = [...sets].sort(([a], [b]) => b.localeCompare(a, 'en', { numeric: true })).map(([, files]) => files)
    .find((f) => f.has('model') && f.has('lex') && (f.has('vocab') || (f.has('srcvocab') && f.has('trgvocab'))));
  if (!newest) throw new Error('Mozilla has no files for this language at the moment.');
  return ['model', 'lex', 'vocab', 'srcvocab', 'trgvocab'].filter((type) => newest.has(type)).map((type) => newest.get(type));
}

const sha256 = (bytes) => createHash('sha256').update(bytes).digest('hex');

export class Translator {
  constructor(rootDir, { fetchFn = fetch } = {}) {
    this.dir = path.join(rootDir, 'translator');
    this.fetch = fetchFn;
    this.download = null; // { language, done, total, error }
    this.intoEnglish = new Map(); // language → { done, total, error } while its files download
    this.workers = new Map(); // folder → { thread, waiting, timer }
  }

  has(language) {
    return existsSync(path.join(this.dir, language, 'model'));
  }

  status() {
    return { languages: LANGUAGES.map((l) => ({ ...l, installed: this.has(l.code) })), download: this.download };
  }

  /** Starts the download. Its progress and result are in `download`. */
  install(language) {
    if (!(language in SIZES)) throw new Error('Choose a language from the list.');
    if (this.has(language) || (this.download?.language === language && !this.download.error)) return;
    const job = { language, done: 0, total: SIZES[language] * 1e6, error: null };
    this.download = job;
    this.finished = this._run(job, 'en', language, language).then(() => { if (this.download === job && !job.error) this.download = null; });
  }

  _run(job, from, to, folder) {
    return this._install(job, from, to, folder).catch((err) => {
      job.error = err.cause || err.name === 'TimeoutError' ? 'The download stopped. Check the internet connection and try again.' : err.message;
    });
  }

  async _install(job, from, to, folder) {
    const get = async (url) => {
      const res = await this.fetch(url, { signal: AbortSignal.timeout(10 * 60 * 1000) });
      if (!res.ok) throw new Error(`Mozilla's server answered with error ${res.status}.`);
      return res;
    };
    const { data } = await (await get(`${RECORDS}?sourceLanguage=${from}&targetLanguage=${to}`)).json();
    const files = pickFiles(data);
    job.total = files.reduce((sum, f) => sum + f.attachment.size, 0);
    const target = path.join(this.dir, folder);
    const partial = `${target}.partial`;
    rmSync(partial, { recursive: true, force: true });
    mkdirSync(partial, { recursive: true });
    for (const file of files) {
      const chunks = [];
      for await (const chunk of (await get(FILES + file.attachment.location)).body) { chunks.push(chunk); job.done += chunk.length; }
      const packed = Buffer.concat(chunks);
      const bytes = sha256(packed) === file.attachment.hash ? await unpack(packed) : null;
      if (!bytes || sha256(bytes) !== file.decompressedHash) throw new Error('A language file arrived damaged. Try again.');
      writeFileSync(path.join(partial, file.fileType), bytes);
    }
    rmSync(target, { recursive: true, force: true });
    renameSync(partial, target);
  }

  /** `folder` is the language that English goes into, or "ja-en" for Japanese into English. */
  _start(folder) {
    if (this.workers.has(folder)) return this.workers.get(folder);
    const from = folder.endsWith('-en') ? folder.slice(0, -3) : 'en';
    const to = from === 'en' ? folder : 'en';
    const thread = new Worker(new URL('./translate-worker.js', import.meta.url), { workerData: { from, to, rtl: Boolean(LANGUAGES.find((l) => l.code === to)?.rtl), dir: path.join(this.dir, folder) } });
    const worker = { thread, waiting: new Map(), next: 0, timer: null };
    thread.unref();
    thread.on('message', ({ id, ...answer }) => { worker.waiting.get(id)?.resolve(answer); worker.waiting.delete(id); });
    const failed = (err) => {
      for (const { reject } of worker.waiting.values()) reject(err);
      worker.waiting.clear();
      if (this.workers.get(folder) === worker) this.workers.delete(folder);
    };
    thread.on('error', failed);
    thread.on('exit', () => failed(new Error('The translator stopped.')));
    this.workers.set(folder, worker);
    return worker;
  }

  /**
   * { html, left, from } where `left` counts the lines that stayed as they were and `from` is the language of the original,
   * or { reason } when there is nothing to show yet. Without a chosen language the statement goes into English. The title goes along when the statement is not in English.
   */
  async translate(language, html, title = '') {
    if (language && !this.has(language)) return { reason: 'missing' };
    const source = languageOf(html);
    if (!source) return { reason: 'unknown' };
    if (source === (language || 'en')) return { reason: 'same' };
    const from = { code: source, name: english.of(source) };
    const heading = source !== 'en' && title ? `<h2>${title}</h2>` : '';
    let answer = { html, left: 0 };
    if (source !== 'en') {
      const folder = `${source}-en`;
      if (!this.has(folder)) return { reason: 'downloading', from, ...this._fetchIntoEnglish(source, folder) };
      answer = await this._ask(folder, heading + html);
    }
    if (language) {
      const { left } = answer;
      answer = await this._ask(language, answer.html);
      answer.left = Math.max(left, answer.left);
    }
    return { ...answer, from };
  }

  /** Starts the download or reports its progress. After an error the next call starts again. */
  _fetchIntoEnglish(source, folder) {
    let job = this.intoEnglish.get(source);
    if (!job) {
      job = { done: 0, total: 0, error: null };
      this.intoEnglish.set(source, job);
      this._run(job, source, 'en', folder).then(() => { if (!job.error) this.intoEnglish.delete(source); });
    }
    if (job.error) this.intoEnglish.delete(source);
    return { ...job };
  }

  async _ask(folder, html) {
    const worker = this._start(folder);
    clearTimeout(worker.timer);
    // The engine needs about 300 MB, so it does not stay open when nobody opens problems.
    worker.timer = setTimeout(() => { if (!worker.waiting.size) worker.thread.terminate(); }, IDLE_MS);
    worker.timer.unref();
    const answer = await new Promise((resolve, reject) => {
      const id = ++worker.next;
      worker.waiting.set(id, { resolve, reject });
      worker.thread.postMessage({ id, html });
    });
    if (answer.error) throw new Error(answer.error);
    return answer;
  }

  close() {
    for (const { timer, thread } of this.workers.values()) {
      clearTimeout(timer);
      thread.terminate();
    }
    this.workers.clear();
  }
}

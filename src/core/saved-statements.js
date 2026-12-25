/**
 * Statements read from a judge's page when the user first opened the problem.
 * They stay on this computer, in <data folder>/saved-statements, and work offline afterwards.
 */
import { existsSync, mkdirSync, readFileSync, writeFileSync } from 'node:fs';
import path from 'node:path';

const TAGS = new Set('h1 h2 h3 h4 h5 h6 p br ul ol li pre code b strong i em u s sub sup table thead tbody tfoot tr th td blockquote hr dl dt dd div span img'.split(' '));
const IMAGE = /\ssrc="(data:image\/[\w.+-]+;base64,[A-Za-z0-9+/=]+)"/;

/** Keeps known tags without their attributes. The text comes from a web page, so nothing else may pass. */
export function cleanStatement(html) {
  return String(html).replace(/<!--[\s\S]*?-->/g, '').split(/(<\/?[a-z][^<>]*>)/i).map((part) => {
    const tag = part.match(/^<(\/?)([a-z][a-z0-9]*)([^<>]*)>$/i);
    if (!tag) return part.replaceAll('<', '&lt;').replaceAll('>', '&gt;');
    const [, close, rawName, attributes] = tag;
    const name = rawName.toLowerCase();
    if (!TAGS.has(name)) return '';
    if (close) return `</${name}>`;
    if (name === 'img') {
      const src = attributes.match(IMAGE)?.[1];
      return src ? `<img src="${src}" alt="${attributes.match(/\salt="([^"]*)"/)?.[1] || ''}">` : '';
    }
    const math = attributes.match(/^ class="math math-(inline|display)"$/)?.[1];
    if (math && (name === 'span' || name === 'div')) return `<${name} class="math math-${math}">`;
    return `<${name}${(attributes.match(/\s(?:colspan|rowspan)="\d{1,3}"/g) || []).join('')}>`;
  }).join('');
}

export class SavedStatements {
  constructor(rootDir) {
    this.dir = path.join(rootDir, 'saved-statements');
  }

  _file(problemId, ext) {
    return path.join(this.dir, `${encodeURIComponent(problemId)}.${ext}`);
  }

  has(problemId) {
    return existsSync(this._file(problemId, 'json'));
  }

  /** { html, time_limit, memory_limit, savedAt, pdfPath } or null. */
  get(problemId) {
    if (!this.has(problemId)) return null;
    try {
      const saved = JSON.parse(readFileSync(this._file(problemId, 'json'), 'utf8'));
      return { ...saved, pdfPath: saved.pdf ? this._file(problemId, 'pdf') : null };
    } catch {
      return null; // A damaged copy is read again from the judge.
    }
  }

  save(problemId, { html = '', pdf = null, timeLimit = '', memoryLimit = '' }, savedAt) {
    const clean = cleanStatement(html);
    const bytes = pdf ? Buffer.from(String(pdf), 'base64') : null;
    if (bytes && bytes.subarray(0, 5).toString() !== '%PDF-') throw new Error('The statement file is not a PDF.');
    if (!bytes && !clean.replace(/<(?!img)[^>]+>/g, '').trim()) throw new Error('The statement is empty.');
    mkdirSync(this.dir, { recursive: true });
    if (bytes) writeFileSync(this._file(problemId, 'pdf'), bytes);
    writeFileSync(this._file(problemId, 'json'), JSON.stringify({
      html: clean, pdf: Boolean(bytes), time_limit: String(timeLimit).slice(0, 30), memory_limit: String(memoryLimit).slice(0, 30), savedAt
    }));
  }
}

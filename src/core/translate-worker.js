/**
 * Runs Mozilla's offline translator (src/vendor/bergamot, the one inside Firefox) away from the server's main thread.
 * workerData: { dir, from, to, rtl } with the files of one language pair. Messages: { id, html } in, { id, html, left } or { id, error } out.
 */
import { existsSync, readFileSync } from 'node:fs';
import path from 'node:path';
import vm from 'node:vm';
import { parentPort, workerData } from 'node:worker_threads';
import { attempts, hasWords, leftToRight, prepareJapanese, protect, splitHtml } from './translate-html.js';

const vendor = (name) => readFileSync(new URL(`../vendor/bergamot/${name}`, import.meta.url));
const loadBergamot = vm.runInThisContext(`(function () {${vendor('bergamot-translator.js')}\nreturn loadBergamot; })()`);
const engine = await new Promise((resolve, reject) => {
  const loaded = loadBergamot({
    wasmBinary: vendor('bergamot-translator.wasm'), print() {}, printErr() {},
    onAbort: () => reject(new Error('The translator could not start.')),
    onRuntimeInitialized: async () => { await null; resolve(loaded); }
  });
});

const memory = (name, alignment) => {
  const bytes = readFileSync(path.join(workerData.dir, name));
  const block = new engine.AlignedMemory(bytes.length, alignment);
  block.getByteArrayView().set(bytes);
  return block;
};
const vocabulary = new engine.AlignedMemoryList();
for (const name of ['vocab', 'srcvocab', 'trgvocab']) if (existsSync(path.join(workerData.dir, name))) vocabulary.push_back(memory(name, 64));

// The settings Firefox uses for the same models.
const settings = { 'beam-size': 1, normalize: '1.0', 'word-penalty': 0, 'max-length-break': 128, 'mini-batch-words': 1024, workspace: 128,
  'max-length-factor': '2.0', 'skip-cost': true, 'cpu-threads': 0, quiet: true, 'quiet-translation': true, 'gemm-precision': 'int8shiftAlphaAll', alignment: 'soft' };
const model = new engine.TranslationModel(workerData.from, workerData.to, `\n${Object.entries(settings).map(([k, v]) => `${k}: ${v}\n`).join('')}`,
  memory('model', 256), memory('lex', 64), vocabulary, null);
const service = new engine.BlockingService({ cacheSize: 0 });
const style = { rtl: workerData.rtl, from: workerData.from };
const foreign = workerData.from !== 'en';

function translateTexts(texts) {
  if (!texts.length) return [];
  const input = new engine.VectorString();
  const options = new engine.VectorResponseOptions();
  for (const text of texts) { input.push_back(text); options.push_back({ qualityScores: false, alignment: false, html: false }); }
  const answers = service.translate(model, input, options);
  const out = texts.map((_, i) => answers.get(i).getTranslatedText());
  for (const used of [input, options, answers]) used.delete();
  return out;
}

/** Translates texts. One whose formulas do not all come back is tried in other ways; the answer is null when none works. */
function translateRuns(texts) {
  const done = texts.map(() => null);
  let open = texts.map((text, at) => ({ at, tries: attempts(protect(text, style), style) }));
  for (let round = 0; open.length && round < open[0].tries.length; round++) {
    const answers = translateTexts(open.map(({ tries }) => tries[round].source));
    open = open.filter(({ at, tries }, i) => {
      done[at] = tries[round].restore(answers[i]);
      return done[at] === null;
    });
  }
  return done;
}

/** A run that fails as a whole is translated sentence by sentence, so only the hard sentence stays as it was. */
function translateHtml(html) {
  const pieces = splitHtml(html);
  if (workerData.from === 'ja') prepareJapanese(pieces);
  const runs = [];
  for (const piece of pieces) {
    if (!piece.text) continue;
    if (hasWords(protect(piece.text, style))) runs.push(piece);
    else if (workerData.rtl && piece.text.trim()) piece.done = leftToRight(piece.text);
  }
  // Formulas move far in a long Japanese or Russian paragraph, so those go sentence by sentence from the start.
  if (foreign) for (const run of runs) run.done = null;
  else translateRuns(runs.map((p) => p.text)).forEach((done, i) => { runs[i].done = done; });
  let left = 0;
  const sentences = [];
  for (const piece of runs.filter((p) => p.done === null)) {
    piece.parts = piece.text.split(foreign ? /(?<=[。！？])|(?<=[.!?])\s+/ : /(?<=[.!?])\s+(?=[A-Z])/).filter((text) => text.trim()).map((text) => ({ text, done: null }));
    if (foreign || piece.parts.length > 1) sentences.push(...piece.parts.filter((p) => hasWords(protect(p.text, style))));
    else left++;
  }
  translateRuns(sentences.map((p) => p.text)).forEach((done, i) => { sentences[i].done = done; if (done === null) left++; });
  const shown = (p) => p.html ?? p.done ?? (p.parts ? p.parts.map((x) => x.done ?? x.text).join(' ') : p.text);
  return { html: pieces.map(shown).join(''), left };
}

parentPort.on('message', ({ id, html }) => {
  try { parentPort.postMessage({ id, ...translateHtml(html) }); } catch (err) { parentPort.postMessage({ id, error: err.message || String(err) }); }
});

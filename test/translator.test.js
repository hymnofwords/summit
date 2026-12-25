import test from 'node:test';
import assert from 'node:assert/strict';
import { createHash } from 'node:crypto';
import { existsSync, mkdtempSync, rmSync } from 'node:fs';
import os from 'node:os';
import path from 'node:path';
import { zstdCompressSync } from 'node:zlib';
import { attempts, hasWords, looksEnglish, protect, splitHtml } from '../src/core/translate-html.js';
import { LANGUAGES, Translator, pickFiles } from '../src/core/translator.js';

const words = (html) => splitHtml(html).filter((p) => p.text).map((p) => protect(p.text));

test('formulas, numbers, names, samples and printed words travel as markers and come back unchanged', () => {
  const lines = [
    'You are given an array <b>a</b> of <var>n</var> integers a<sub>1</sub>, ..., a<sub>n</sub> (1 &lt;= a<sub>i</sub> &lt;= 10<sup>9</sup>).',
    'Print YES if nums[i] + 1 &gt; maxSum, and NO otherwise.',
    'Input: costs = [[1,2],[3,4]], s = &quot;two words&quot;'
  ];
  for (const line of lines) {
    const [first] = attempts(protect(line));
    assert.doesNotMatch(first.source, /YES|NO\b|nums|maxSum|10|costs|two words|≤|<|=/);
    assert.equal(first.restore(first.source), line.replace(/<\/?(?:b|var)>/g, ''));
  }
});

test('formulas keep their direction in a right-to-left language', () => {
  const restored = (html) => { const [first] = attempts(protect(html), { rtl: true }); return first.restore(first.source); };
  assert.equal(restored('0 ≤ start &lt; end ≤ 10<sup>6</sup>'), '<bdi dir="ltr">0 ≤ start &lt; end ≤ 10<sup>6</sup></bdi>');
  assert.equal(restored('The value 1 ≤ n ≤ 5 is given for each cow'), 'The value <bdi dir="ltr">1 ≤ n ≤ 5</bdi> is given for each cow');
});

test('an answer that lost, repeated or changed a marker is refused', () => {
  const [, names] = attempts(protect('There are n cows and m barns.'));
  assert.equal(names.source, 'There are X1 cows and X2 barns.');
  assert.equal(names.restore('Hay X1 vacas y X2 graneros.'), 'Hay n vacas y m graneros.');
  for (const bad of ['Hay X1 vacas.', 'Hay X1 vacas y X2 y X2.', 'Hay X1 vacas y X22.', 'Hay X1 vacas, 5 y X2.']) assert.equal(names.restore(bad), null, bad);
});

test('a number word may come back as a digit, any other new number is refused', () => {
  const [first] = attempts(protect('Each test case has three lines.'));
  assert.equal(first.restore('各テストケースは3行です。'), '各テストケースは3行です。');
  assert.equal(first.restore('各テストケースは4行です。'), null);
});

test('code, samples and math stay out, and wrapped lines are joined', () => {
  const html = '<p>Find it<br>quickly.</p><pre>3 4</pre><p>1 ≤ n ≤ 5</p><p>Input: 3<br>Output: 4</p>';
  assert.deepEqual(splitHtml(html).filter((p) => p.text).map((p) => p.text), ['Find it quickly.', '1 ≤ n ≤ 5', 'Input: 3', 'Output: 4']);
  assert.ok(splitHtml(html).some((p) => p.html === '<pre>3 4</pre>'));
  assert.deepEqual(words(html).map(hasWords), [true, false, true, true]);
  assert.ok(looksEnglish('<p>You are given the number of cows in a field.</p>'));
  assert.ok(!looksEnglish('<p>Дано целое число n. Найдите сумму.</p>'));
  assert.ok(!looksEnglish('<p>Dado un entero n, encuentra la suma de todos los enteros.</p>'));
});

const record = (fileType, content, extra = {}) => {
  const packed = zstdCompressSync(Buffer.from(content));
  const hash = (b) => createHash('sha256').update(b).digest('hex');
  return { packed, fileType, version: '3.0', attachment: { location: `${fileType}.zst`, size: packed.length, hash: hash(packed) }, decompressedHash: hash(Buffer.from(content)), ...extra };
};

test('a language is downloaded once, checked, and never half installed', async (t) => {
  const dir = mkdtempSync(path.join(os.tmpdir(), 'summit-tr-'));
  t.after(() => rmSync(dir, { recursive: true, force: true }));
  const files = ['model', 'lex', 'vocab'].map((type) => record(type, `${type} data`));
  let damaged = true;
  let requests = 0;
  const fetchFn = async (url) => {
    requests++;
    if (url.includes('/records')) return Response.json({ data: files });
    const file = files.find((f) => url.endsWith(f.attachment.location));
    return new Response(damaged && file.fileType === 'vocab' ? Buffer.from('broken') : file.packed);
  };
  const translator = new Translator(dir, { fetchFn });
  assert.throws(() => translator.install('../x'), /from the list/);
  translator.install('es');
  await translator.finished;
  assert.match(translator.download.error, /damaged/);
  assert.equal(translator.has('es'), false);
  assert.deepEqual(await translator.translate('es', '<p>The sum of the numbers.</p>'), { reason: 'missing' });
  damaged = false;
  translator.install('es');
  await translator.finished;
  assert.equal(translator.download, null);
  assert.ok(translator.has('es') && !existsSync(path.join(dir, 'translator', 'es.partial')));
  const before = requests;
  translator.install('es');
  assert.equal(requests, before);
});

test('the newest complete desktop files are chosen', () => {
  const set = (version, extra = {}) => ['model', 'lex', 'vocab'].map((type) => record(type, type, { version, ...extra }));
  const pick = (records) => pickFiles(records)[0].version;
  assert.equal(pick([...set('3.2'), ...set('3.10'), ...set('2.9'), record('model', 'm', { version: '3.11' })]), '3.10');
  assert.equal(pick([...set('3.1', { filter_expression: "env.appinfo.OS == 'Android'" }), ...set('3.0', { filter_expression: "env.appinfo.OS != 'Android'" })]), '3.0');
  assert.equal(LANGUAGES.length, 57);
  assert.ok(LANGUAGES.every((l) => l.name && l.nativeName && l.mb > 0));
});

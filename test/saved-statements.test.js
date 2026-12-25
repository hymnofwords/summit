import test from 'node:test';
import assert from 'node:assert/strict';
import { mkdtempSync, rmSync } from 'node:fs';
import os from 'node:os';
import path from 'node:path';
import { cleanStatement } from '../src/core/saved-statements.js';
import { createSummitApp } from '../src/server.js';

test('a statement from a web page keeps its structure and nothing that can run', () => {
  const dirty = '<p onclick="x()">Hi <a href="javascript:x()">link</a><script>alert(1)</script></p><img src="https://a.b/c.png" alt="x"><img src="data:image/png;base64,AAAA" alt="ok" onerror="x()">'
    + '<span class="math math-inline">a_i &lt; 2</span><td colspan="2" style="x">1</td><iframe src="https://a.b"></iframe><svg/onload=x()><p\nonmouseover=x()>q</p><img src=x onerror=x()//';
  const clean = cleanStatement(dirty);
  assert.doesNotMatch(clean, /<script|<iframe|<svg|<a |onclick=|<[^>]*(?:onerror|onload|onmouseover|javascript|https?:)/i);
  assert.match(clean, /<p>Hi link/);
  assert.match(clean, /<img src="data:image\/png;base64,AAAA" alt="ok">/);
  assert.match(clean, /<span class="math math-inline">a_i &lt; 2<\/span><td colspan="2">1<\/td>/);
  assert.match(clean, /&lt;img src=x onerror=x\(\)\/\/$/);
});

test('a saved statement is shown with limits and samples, for problems without a built-in copy only', async () => {
  const dir = mkdtempSync(path.join(os.tmpdir(), 'summit-saved-'));
  const app = createSummitApp({ dataDir: dir });
  await new Promise((done) => { app.server.listen(0, '127.0.0.1', done); });
  const base = `http://127.0.0.1:${app.server.address().port}`;
  const get = (url) => fetch(base + url).then((r) => r.json());
  const save = (body) => fetch(`${base}/api/problems/saved-statement`, { method: 'POST', headers: { 'Content-Type': 'application/json' }, body: JSON.stringify(body) });
  try {
    const id = 'CodeChef:INVENTRY';
    const pdfId = 'oj.uz:IOI07_training';
    assert.equal((await get(`/api/problems/statement?id=${id}`)).available, false);
    assert.equal((await save({ problemId: id, html: '<p> </p>' })).status, 400);
    assert.equal((await save({ problemId: 'LeetCode:1', html: '<p>x</p>' })).status, 400);
    assert.equal((await save({ problemId: '../x', html: '<p>x</p>' })).status, 400);
    assert.equal((await save({ problemId: pdfId, pdf: Buffer.from('<html>').toString('base64') })).status, 400);

    const html = '<p>Row of <span class="math math-inline">N \\le 5</span></p><h3>Example Input</h3><pre>1\n2</pre><h3>Example Output</h3><pre>3</pre>';
    assert.equal((await save({ problemId: id, html, timeLimit: '1 secs', memoryLimit: '1.5 GB' })).status, 201);
    const shown = await get(`/api/problems/statement?id=${id}`);
    assert.equal(shown.kind, 'html');
    assert.match(shown.html, /Time limit: 1 secs[\s\S]*<math/);
    assert.match(shown.format, /^Saved from CodeChef on \d{4}-\d\d-\d\d$/);
    assert.deepEqual((await get(`/api/ide/samples?id=${id}`)).samples, [{ name: 'Sample 1', input: '1\n2', expected: '3' }]);
    const row = (await get('/api/problems?scope=external&q=INVENTRY')).problems.find((p) => p.id === id);
    assert.equal(row.statementSaved, true);

    assert.equal((await save({ problemId: pdfId, pdf: Buffer.from('%PDF-1.4 x').toString('base64') })).status, 201);
    const pdf = await get(`/api/problems/statement?id=${pdfId}`);
    assert.equal(pdf.kind, 'pdf');
    const file = await fetch(base + pdf.pdfUrl);
    assert.equal(file.headers.get('content-type'), 'application/pdf');
    assert.equal(await file.text(), '%PDF-1.4 x');
  } finally {
    app.server.closeAllConnections();
    await new Promise((done) => { app.server.close(done); });
    app.learn.close();
    app.bookManager.close();
    app.storage.close();
    rmSync(dir, { recursive: true, force: true, maxRetries: 10, retryDelay: 50 });
  }
});

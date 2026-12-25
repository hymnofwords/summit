// Tests belong to a problem, verdicts belong to the current source revision only.
export function initialCases(samples, meta) {
  const saved = Array.isArray(meta.tests) ? meta.tests.filter(t => t && typeof t === 'object') : [];
  const known = new Set(Array.isArray(meta.sampleNames) ? meta.sampleNames : []);
  const tests = saved.map(t => ({ ...t, input: String(t.input ?? ''), expected: String(t.expected ?? '') }));
  for (const sample of samples) {
    if (known.has(sample.name)) continue;
    const existing = tests.find(t => t.name === sample.name);
    if (existing) existing.sample = sample.name;
    else tests.push({ ...sample, sample: sample.name });
    known.add(sample.name);
  }
  return { tests, sampleNames: [...known] };
}

async function streamRun(payload, signal, onItem) {
  const body = JSON.stringify(payload);
  if (new Blob([body]).size > 2 * 1024 * 1024) {
    throw new Error('The selected cases and source exceed 2 MiB. Run fewer cases together.');
  }
  const response = await fetch('/api/ide/test', {
    method: 'POST', signal,
    headers: { 'Content-Type': 'application/json', Accept: 'application/x-ndjson' },
    body
  });
  if (!response.ok) {
    const info = await response.json().catch(() => ({}));
    throw new Error(info.error || `Could not start the judge (HTTP ${response.status}).`);
  }
  const reader = response.body.pipeThrough(new TextDecoderStream()).getReader();
  let pending = '';
  while (true) {
    const { value, done } = await reader.read();
    if (done) throw new Error('Judge disconnected. Run the cases again.');
    const lines = (pending + value).split('\n');
    pending = lines.pop();
    for (const line of lines) {
      if (!line) continue;
      const msg = JSON.parse(line);
      if (msg.error) throw new Error(msg.error);
      if (msg.item) onItem(msg.item);
      if (msg.result) return msg.result;
    }
  }
}

const verdict = { AC: 'Passed', WA: 'Wrong answer', OK: 'Unchecked', TLE: 'Time limit', RE: 'Runtime error', OLE: 'Output limit' };
const failed = r => r && !['OK', 'AC'].includes(r.status);
const clipped = s => s == null ? '(missing)' : s === '' ? '(empty)' : s.length > 70 ? s.slice(0, 67) + '…' : s;

// Tasks where comparing with a sample is not enough.
const TASK_NOTES = {
  interactive: 'Interactive task. Your program talks to a judge that is not available offline, so a sample cannot confirm it. Use Run to play the judge by hand.',
  several: 'This task accepts more than one correct answer. A different output may still be right: check it against the statement.',
  function: 'This task asks for a function. Write a main that reads your own input format, then add your cases.'
};

export function createJudge({ container, taskNote = null, samples, tests, meta, save, source, isBusy, setBusy, esc, openPanel }) {
  const find = q => container.querySelector(q);
  const results = new Map();
  // A code edit invalidates the verdicts, but the failing inputs are still useful.
  const retryCases = new Set();
  let inFlight = null;
  let diagnostic = '', notice = '';
  let queued = new Set();
  let onSave = Boolean(meta.judgeOnSave);
  let limit = [1000, 2000, 3000, 5000, 10000].includes(meta.judgeLimit) ? meta.judgeLimit : 3000;
  const enabled = () => tests.filter(t => t.enabled !== false);

  function panel() {
    return `<div class="judge-controls">
      <button type="button" class="btn btn-sm btn-accent" id="ide-run-tests-btn">Run all</button>
      <button type="button" class="btn btn-sm" id="ide-stop-tests" hidden>Stop</button>
      <button type="button" class="btn btn-sm" id="ide-failed-tests" hidden>Retry failed</button>
      <button type="button" class="btn btn-sm" id="ide-add-test">+ Add case</button>
      <button type="button" class="btn btn-sm" id="ide-reset-tests" hidden>Restore samples</button>
      <select class="ide-select" id="judge-limit" aria-label="Time limit per case">
        ${[1000, 2000, 3000, 5000, 10000].map(ms => `<option value="${ms}" ${ms === limit ? 'selected' : ''}>${ms / 1000}s / case</option>`).join('')}
      </select>
      <label class="judge-toggle"><input type="checkbox" id="judge-on-save" ${onSave ? 'checked' : ''}> Run on Ctrl+S</label>
    </div>
    <div class="judge-caption">${samples.length ? `${samples.length} statement sample${samples.length === 1 ? '' : 's'}` : 'No input/output pairs found. Add a custom case.'} · Local checks only</div>
    ${TASK_NOTES[taskNote] ? `<div class="judge-caption judge-note">${TASK_NOTES[taskNote]}</div>` : ''}
    <div id="ide-tests-summary" role="status" aria-live="polite"></div>
    <div id="ide-tests-list"></div>
    <p class="small muted judge-foot">Checks lines and tokens, allowing extra spaces and 10⁻⁶ float tolerance. Other valid answers may differ from the sample. Hidden judge tests are unavailable offline.</p>`;
  }

  function sync() {
    const ready = source().available && !isBusy();
    const count = enabled().length;
    const retry = enabled().filter(t => retryCases.has(t)).length;
    const judge = find('#ide-btn-test-all');
    judge.textContent = inFlight ? 'Judging…' : `Judge (${count})`;
    judge.disabled = !ready || !count;
    find('[data-ide-tab="tests"]').textContent = `Tests (${tests.length})`;
    find('#ide-run-tests-btn').textContent = count === tests.length ? 'Run all' : `Run selected (${count})`;
    find('#ide-run-tests-btn').disabled = judge.disabled;
    find('#ide-stop-tests').hidden = !inFlight;
    find('#ide-failed-tests').hidden = !retry || !!inFlight;
    find('#ide-failed-tests').disabled = !ready;
    find('#ide-reset-tests').hidden = !samples.some(s => !tests.some(t => t.sample === s.name));
    for (const el of container.querySelectorAll('#ide-add-test, #ide-reset-tests, #judge-limit, #ide-lang, #ide-mode, #ide-btn-template')) el.disabled = isBusy() || (el.id === 'ide-mode' && !['cpp', 'c'].includes(source().lang));
    for (const el of container.querySelectorAll('#ide-btn-run, #ide-run-pack-btn, #ide-run-stress-btn, [data-judge-run]')) el.disabled = !ready;
    summary();
  }

  function summary() {
    const items = enabled().map(t => results.get(t)).filter(Boolean);
    const good = items.filter(r => r.status === 'AC').length;
    const bad = items.filter(failed).length;
    const unchecked = items.length - good - bad;
    const elapsed = Math.max(0, ...items.map(r => r.timeMs));
    const state = bad ? 'bad' : good && good === enabled().length ? 'good' : '';
    const counts = items.length ? `${good}/${enabled().length} passed${enabled().length > items.length ? ` · ${enabled().length - items.length} pending` : ''}${bad ? ` · ${bad} failed` : ''}${unchecked ? ` · ${unchecked} unchecked` : ''} · Slowest ${elapsed} ms` : '';
    find('#ide-tests-summary').innerHTML = `${counts ? `<div class="judge-totals ${state}">${counts}</div>` : ''}
      ${notice ? `<div class="judge-caption">${esc(notice)}</div>` : ''}
      ${diagnostic ? `<pre class="ide-diag-box">${esc(diagnostic)}</pre>` : ''}`;
  }

  function resultHtml(r, i) {
    if (!r) return '';
    const d = r.diff;
    return `${d ? `<div class="judge-mismatch">Line ${d.line}, token ${d.token} · Expected <b>${esc(clipped(d.expected))}</b> · Got <b>${esc(clipped(d.got))}</b></div>` : ''}
      <div class="judge-outputs">
        <div><span>Expected</span><pre>${r.status === 'OK' ? 'Unchecked' : esc(r.expected || '(empty)')}</pre></div>
        <div><span>Actual</span><pre>${esc(r.got || '(empty)')}</pre></div>
      </div>
      ${r.status === 'RE' && r.exitCode != null ? `<div class="judge-mismatch">Exit code ${r.exitCode}</div>` : ''}
      ${r.stderr ? `<pre class="ide-diag-box">${esc(r.stderr)}</pre>` : ''}
      ${r.status === 'OK' && r.got.trim() ? `<button class="btn btn-sm" type="button" data-use-output="${i}" ${inFlight ? 'disabled' : ''}>Use output as expected</button>` : ''}`;
  }

  function card(t, i) {
    const r = results.get(t);
    const status = queued.has(t) ? 'Queued' : r ? verdict[r.status] : t.enabled === false ? 'Skipped' : 'Ready';
    return `<article class="ide-test-card judge-case" data-verdict="${r?.status || ''}">
      <div class="judge-case-head">
        <label class="judge-toggle"><input type="checkbox" data-enabled="${i}" ${t.enabled === false ? '' : 'checked'} ${inFlight ? 'disabled' : ''}>${esc(t.name)}</label>
        <span class="judge-status">${status}${r ? ` · ${r.timeMs} ms` : ''}</span>
        <button type="button" class="btn btn-sm" data-judge-run="${i}" ${isBusy() || !source().available ? 'disabled' : ''}>Run</button>
        <button type="button" class="btn btn-sm" data-ide-del-test="${i}" ${inFlight ? 'disabled' : ''}>Remove</button>
      </div>
      <details ${r?.status === 'AC' || t.enabled === false ? '' : 'open'}>
        <summary>${r ? 'Case details' : 'Input and expected output'}</summary>
        <div class="ide-io-grid">
          <label>Input<textarea class="ide-io-box ide-io-sm" data-ide-test-in="${i}" spellcheck="false" ${inFlight ? 'readonly' : ''}>${esc(t.input)}</textarea></label>
          <label>Expected output<textarea class="ide-io-box ide-io-sm" data-ide-test-exp="${i}" spellcheck="false" placeholder="${t.sample ? 'Blank expects empty output' : 'Blank runs without checking'}"  ${inFlight ? 'readonly' : ''}>${esc(t.expected)}</textarea></label>
        </div>
        <div class="judge-result">${resultHtml(r, i)}</div>
      </details>
    </article>`;
  }

  function draw() {
    find('#ide-tests-list').innerHTML = tests.map(card).join('');
    for (const box of find('#ide-tests-list').querySelectorAll('textarea')) {
      const { ideTestIn, ideTestExp } = box.dataset;
      box.value = ideTestIn == null ? tests[ideTestExp].expected : tests[ideTestIn].input;
    }
    sync();
  }

  function invalidate() {
    if (!results.size && !inFlight && !notice && !diagnostic) return;
    results.clear();
    queued.clear();
    diagnostic = '';
    notice = inFlight ? 'Code changed. Run again to check this version.' : '';
    inFlight?.abort();
    draw();
  }

  async function run(selected = enabled()) {
    if (isBusy()) return;
    openPanel();
    if (!selected.length || !source().available) {
      notice = selected.length ? 'Compiler unavailable.' : 'Add or enable a case to run.';
      summary();
      return;
    }
    save(true);
    const controller = new AbortController();
    inFlight = controller;
    setBusy(true);
    queued = new Set(selected);
    for (const t of selected) results.delete(t);
    diagnostic = '';
    notice = `Compiling and running ${selected.length} case${selected.length === 1 ? '' : 's'}…`;
    draw();
    try {
      const payload = { ...source(), timeLimitMs: limit, tests: selected.map(t => ({
        name: t.name, input: t.input, expected: t.expected,
        check: !!t.sample || !!t.expected.trim()
      })) };
      const result = await streamRun(payload, controller.signal, item => {
        if (controller.signal.aborted) return;
        const t = selected[item.index - 1];
        queued.delete(t);
        results.set(t, item);
        if (failed(item)) retryCases.add(t);
        else retryCases.delete(t);
        notice = `Ran ${selected.length - queued.size} of ${selected.length}…`;
        const i = tests.indexOf(t);
        find('#ide-tests-list').children[i].outerHTML = card(t, i);
        summary();
      });
      if (controller.signal.aborted) return;
      diagnostic = result.compilerOutput || '';
      notice = result.compileOk ? '' : `Compilation failed (${result.status})`;
      if (!result.compileOk) results.clear();
    } catch (error) {
      if (!controller.signal.aborted) notice = error.message;
    } finally {
      inFlight = null;
      queued.clear();
      setBusy(false);
      draw();
    }
  }

  function wire() {
    const list = find('#ide-tests-list');
    list.oninput = e => {
      const el = e.target;
      if (!el.matches('textarea')) return;
      const t = tests[Number(el.dataset.ideTestIn ?? el.dataset.ideTestExp)];
      if (el.dataset.ideTestIn != null) t.input = el.value;
      else t.expected = el.value;
      // Keep focus and the caret in the editor while clearing stale output.
      const row = el.closest('article');
      results.delete(t);
      retryCases.delete(t);
      diagnostic = notice = '';
      row.dataset.verdict = '';
      row.querySelector('.judge-status').textContent = t.enabled === false ? 'Skipped' : 'Ready';
      row.querySelector('.judge-result').replaceChildren();
      sync();
      save();
    };
    list.onchange = e => {
      if (e.target.dataset.enabled == null) return;
      const t = tests[Number(e.target.dataset.enabled)];
      t.enabled = e.target.checked;
      results.delete(t);
      retryCases.delete(t);
      notice = '';
      save();
      draw();
    };
    list.onclick = e => {
      const { judgeRun, ideDelTest, useOutput } = e.target.dataset;
      if (judgeRun != null) {
        const t = tests[Number(judgeRun)];
        if (t.enabled === false) { t.enabled = true; save(); }
        return run([t]);
      }
      if (ideDelTest == null && useOutput == null) return;
      const i = Number(ideDelTest ?? useOutput);
      const t = tests[i];
      if (ideDelTest != null) tests.splice(i, 1);
      else t.expected = results.get(t).got;
      results.delete(t);
      retryCases.delete(t);
      notice = '';
      save();
      draw();
    };
    find('#ide-add-test').onclick = () => {
      let n = 1;
      while (tests.some(t => t.name === `Custom ${n}`)) n++;
      tests.push({ name: `Custom ${n}`, input: '', expected: '' });
      notice = '';
      save();
      draw();
      find(`[data-ide-test-in="${tests.length - 1}"]`).focus();
    };
    find('#ide-reset-tests').onclick = () => {
      for (const s of samples) {
        if (!tests.some(t => t.sample === s.name)) tests.push({ ...s, sample: s.name });
      }
      save();
      draw();
    };
    find('#judge-limit').onchange = e => { limit = Number(e.target.value); invalidate(); save(); };
    find('#judge-on-save').onchange = e => { onSave = e.target.checked; save(); };
    find('#ide-btn-test-all').onclick = find('#ide-run-tests-btn').onclick = () => run();
    find('#ide-failed-tests').onclick = () => run(enabled().filter(t => retryCases.has(t)));
    find('#ide-stop-tests').onclick = () => {
      notice = 'Stopped. The current process may take a moment to exit.';
      inFlight?.abort();
    };
    container.onkeydown = e => {
      if (e.ctrlKey && e.altKey && e.code === 'KeyB') {
        e.preventDefault();
        if (!e.repeat) run();
      }
    };
    draw();
  }

  return { wire, panel, run, invalidate, sync, cancel: () => inFlight?.abort(),
    preferences: () => ({ judgeLimit: limit, judgeOnSave: onSave }) };
}

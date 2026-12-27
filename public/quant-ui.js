/**
 * public/quant-ui.js — Quant Trading Learn views.
 *
 * - Strictly zero inline style="..." attributes (DESIGN.md / styles.css owns all styling)
 * - Never shows unwritten topics as completed
 * - Never communicates profit/loss by colour alone (explicit + / - signs and text labels)
 * - Includes the interactive integer-unit Trade-Ticket Lab for A01
 * - Shows worked answers only after an attempt; the server holds them until then
 */

import { foldReader } from './learn-ui.js';
import { growBranches } from './dsa-ui.js';
import { STAGES, AREA_LINE, stageOf, areaArt, climbArt } from './quant-art.js';

const scrollMotion = () => (document.documentElement.classList.contains('reduced-motion') || matchMedia('(prefers-reduced-motion: reduce)').matches ? 'instant' : 'smooth');

/** Calls `onCurrent` with the first of `sections` that is in the upper part of the window, each time it changes. */
function watchSections(sections, onCurrent) {
  const visible = new Set();
  let current = null;
  const spy = new IntersectionObserver((entries) => {
    for (const e of entries) visible[e.isIntersecting ? 'add' : 'delete'](e.target);
    const first = sections.find((el) => visible.has(el));
    if (first && first !== current) onCurrent(current = first);
  }, { rootMargin: '-12% 0px -65% 0px' });
  sections.forEach((el) => spy.observe(el));
}

function fmtMoney(minor) {
  const n = Number(minor || 0);
  const sign = n < 0 ? '-' : '';
  const abs = Math.abs(n);
  return `${sign}${Math.floor(abs / 100)}.${String(abs % 100).padStart(2, '0')}`;
}

function fmtSigned(minor) {
  const n = Number(minor || 0);
  const sign = n > 0 ? '+' : (n < 0 ? '-' : '');
  const abs = Math.abs(n);
  return `${sign}${Math.floor(abs / 100)}.${String(abs % 100).padStart(2, '0')}`;
}

function computeTicketSteps({ buyerCash, sellerUnits, orderQty, limitPrice, fillQty, fillPrice, fee, cancelRest, duplicateFill, limitBreach }) {
  const bc = Math.round(Number(buyerCash) * 100);
  const su = Math.max(1, Math.round(Number(sellerUnits)));
  const oq = Math.max(1, Math.round(Number(orderQty)));
  const lp = Math.max(1, Math.round(Number(limitPrice) * 100));
  const fq = Math.max(0, Math.min(oq, Math.round(Number(fillQty))));
  const fp = limitBreach ? lp + 10 : Math.max(1, Math.round(Number(fillPrice) * 100));
  const feeM = Math.max(0, Math.round(Number(fee) * 100));

  let bCash = bc;
  let bRes = 0;
  let bUnits = 0;
  let sCash = 0;
  let sUnits = su;
  let vCash = 0;
  let mark = lp;
  let filled = 0;
  let cancelled = 0;
  let remaining = oq;
  const seen = new Set();

  const snap = (label, note, ok = true, code = '') => ({
    label,
    note,
    ok,
    code,
    buyerCash: bCash,
    buyerReserved: bRes,
    buyerAvail: bCash - bRes,
    buyerUnits: bUnits,
    buyerEquity: bCash + bUnits * mark,
    sellerCash: sCash,
    sellerUnits: sUnits,
    venueCash: vCash,
    filled,
    cancelled,
    remaining,
    totalCash: bCash + sCash + vCash,
    totalUnits: bUnits + sUnits,
    mark
  });

  const steps = [snap('0. Start', 'No order sent. Both parties hold their starting counters.')];

  // Step 1: submit order
  const need = oq * lp + feeM;
  if (bCash - bRes < need) {
    steps.push(snap('1. Order rejected', `Need ${fmtMoney(need)} buying power, but only ${fmtMoney(bCash - bRes)} is available.`, false, 'INSUFFICIENT_CASH'));
    return steps;
  }
  bRes += need;
  steps.push(snap(
    '1. Submit limit buy',
    `Order ORD-1 sent (${oq} @ max ${fmtMoney(lp)}). Buying power ${fmtMoney(need)} reserved. Ownership has NOT moved.`,
    true
  ));

  // Step 2: fill(s)
  const doFill = (fid, qty, price, applyFee) => {
    if (seen.has(fid)) {
      steps.push(snap(`REJECT: Duplicate ${fid}`, `Fill ID ${fid} was already booked. Ignored so cash and shares never double-count.`, false, 'DUP_FILL'));
      return false;
    }
    if (price > lp) {
      steps.push(snap(`REJECT: Limit breach (${fid})`, `Fill price ${fmtMoney(price)} exceeds buy limit ${fmtMoney(lp)}. Rejected by venue rule.`, false, 'LIMIT_BREACH'));
      return false;
    }
    if (qty > remaining) {
      steps.push(snap(`REJECT: Overfill (${fid})`, `Fill quantity ${qty} exceeds working remaining ${remaining}.`, false, 'OVERFILL'));
      return false;
    }
    if (qty > sUnits) {
      steps.push(snap(`REJECT: Seller short (${fid})`, `Seller only has ${sUnits} share(s) to deliver.`, false, 'INSUFFICIENT_UNITS'));
      return false;
    }
    const notional = qty * price;
    const fAmt = applyFee ? feeM : 0;
    const release = qty * lp + (filled === 0 ? feeM : 0);
    bRes = Math.max(0, bRes - release);
    bCash -= notional + fAmt;
    bUnits += qty;
    sCash += notional;
    sUnits -= qty;
    vCash += fAmt;
    filled += qty;
    remaining -= qty;
    mark = price;
    seen.add(fid);
    steps.push(snap(
      `Fill ${fid}: ${qty} @ ${fmtMoney(price)}`,
      `Double-entry posting: Buyer ${fmtSigned(-(notional + fAmt))} cash / +${qty} sh · Seller ${fmtSigned(notional)} cash / -${qty} sh${fAmt ? ` · Fee ${fmtMoney(fAmt)} to venue` : ''}.`,
      true
    ));
    return true;
  };

  if (fq > 0) {
    doFill('FIL-1', fq, fp, true);
    if (duplicateFill) {
      doFill('FIL-1', fq, fp, false);
    }
  }

  // Step 3: cancel request + confirm
  if (cancelRest && remaining > 0) {
    steps.push(snap(
      'Cancel requested (in flight)',
      `Reserve (${fmtMoney(bRes)}) stays locked until the venue confirms. A fill can still win the race!`,
      true
    ));
    const rem = remaining;
    const rel = rem * lp + (filled === 0 ? feeM : 0);
    bRes = Math.max(0, bRes - rel);
    cancelled += rem;
    remaining = 0;
    steps.push(snap(
      'Cancel confirmed',
      `Removed ${rem} unfilled share(s) and released ${fmtMoney(rel)} reserved cash. Already-filled shares (${filled}) stay yours.`,
      true
    ));
  }

  return steps;
}

const TASK_STATUS = {
  new: 'Not tried',
  needs_correction: 'Fix the calculation',
  awaiting_check: 'Compare your answer',
  not_yet: 'Try again',
  correct: 'Right'
};

const taskStatus = (t) => (t.review ? 'Review due' : t.state === 'correct' ? (t.unaided ? 'Right first time' : 'Right, not first time') : TASK_STATUS[t.state]);

const STAGE_LABEL = {
  planned: 'not written',
  not_started: 'not started',
  in_progress: 'in progress',
  unaided_pass: 'one right first time',
  complete: 'complete (self-checked)',
  self_study_complete: 'self-study done · project review pending',
  project_verified: 'project verified'
};

/** Which part of a topic a stored section key opens. */
const tabForSection = (key) => {
  const part = String(key || '').replace(/^QT-/, '').split('.')[1];
  return part === 'LAB' ? 'lab' : /^0[1-5]$/.test(part) ? String(key).replace(/^QT-/, '') : 'frame';
};

/** What the learner has typed, kept per account and question so hints, errors and reloads do not lose it. */
function draftStore(ctx, task) {
  const key = `summit-quant-draft:${ctx.state.accountId || 'local'}:${task.id}:v${task.version}`;
  const read = () => { try { return JSON.parse(sessionStorage.getItem(key)) || {}; } catch { return {}; } };
  return {
    read,
    // The attempt ID stays the same until the answer changes, so a repeated send cannot save twice.
    write: (values) => {
      const old = read();
      const same = old.attemptKey && JSON.stringify(old.values) === JSON.stringify(values);
      const draft = { values, attemptKey: same ? old.attemptKey : `qt-${task.id}-${crypto.randomUUID()}` };
      try { sessionStorage.setItem(key, JSON.stringify(draft)); } catch { /* storage full or blocked: typing still works */ }
      return draft;
    },
    clear: () => sessionStorage.removeItem(key)
  };
}

function solutionHtml(sol, esc) {
  if (!sol) return '';
  const isLab = 'html' in sol;
  return `
    <section class="card card-muted quant-solution" aria-label="Worked answer">
      <div class="eyebrow">WORKED ANSWER</div>
      ${isLab ? `
        ${sol.html ? `<div class="learn-section-body">${sol.html}</div>` : ''}
        ${sol.output ? `<p class="small"><strong>What the finished script prints</strong></p><pre class="quant-pre">${esc(sol.output)}</pre>` : ''}
        ${sol.command ? `<p class="small">With Python installed, run it yourself from the Summit folder: <code>${esc(sol.command)}</code></p>` : ''}
        ${sol.source ? `<details><summary>Finished script</summary><pre class="quant-pre">${esc(sol.source)}</pre></details>` : ''}
      ` : `
        ${sol.answer ? `<p class="quant-prose"><strong>${esc(sol.answer)}</strong></p>` : ''}
        ${(sol.values || []).length ? `<ul class="small">${sol.values.map((v) => `<li>${esc(v.label)}: <strong>${esc(v.value)}</strong>${v.unit ? ` ${esc(v.unit)}` : ''}</li>`).join('')}</ul>` : ''}
        <p class="quant-prose">${esc(sol.working)}</p>
        ${(sol.rubric || []).length ? `<p class="small"><strong>A full answer has:</strong></p><ul class="small">${sol.rubric.map((r) => `<li>${esc(r)}</li>`).join('')}</ul>` : ''}
      `}
    </section>`;
}

const PROJECT_VERDICTS = [
  ['approve_shadow', 'Yes: good enough to run on paper, without money'],
  ['hold_underpowered', 'Not yet: too little data to decide'],
  ['reject_negative', 'No: the idea does not hold up']
];
const PROJECT_PROOFS = [
  ['reconciliationMatched', 'The totals match a second, separate calculation.', 'RECONCILIATION_MISMATCH'],
  ['emptyFolderRerun', 'The reviewer ran it again from an empty folder and got the same result.', 'REPRODUCTION_NOT_SHOWN'],
  ['incidentLogPresent', 'There is a log of what went wrong and how it was fixed.', 'INCIDENT_LOG_MISSING'],
  ['dissentRecorded', 'The strongest argument against the decision is written down.', 'DISSENT_NOT_RECORDED']
];
const PROJECT_PROBLEMS = {
  CONTENT_VERSION_MISMATCH: 'This topic has changed since you opened it. Reload the page.',
  RUN_REFERENCE_MISSING: 'Say which run you are handing in.',
  INPUTS_HASH_MISSING: 'Give the fingerprint of the input files.',
  EVIDENCE_SUMMARY_MISSING: 'Describe what you did and what came out.',
  REVIEW_MISSING: 'Give both names: who made it and who reviewed it.',
  REVIEWER_NOT_INDEPENDENT: 'The reviewer must be someone else, not the author.',
  INVALID_VERDICT: 'Choose a decision.',
  CRITICAL_ERRORS_NOT_STATED: 'Enter the number of serious errors still open. Zero is a valid answer.',
  UNSEEN_TASK_REVEALED: 'You opened a solution before your first try at a question. Pass that question in a later review first.',
  ...Object.fromEntries(PROJECT_PROOFS.map(([, label, code]) => [code, `Still missing: ${label}`]))
};

/** Hand-in form for a project topic. A second person signs; "no" is as good a result as "yes". */
function renderProjectReview(host, topic, { api, esc, toast }, onSaved) {
  const proofs = PROJECT_PROOFS.filter(([name]) => name !== 'dissentRecorded' || topic.id === 'T08');
  const status = topic.projectStatus === 'verified' ? 'Verified. You can hand in a newer run at any time.'
    : topic.projectStatus === 'open_critical' ? 'Open: the last review found a serious error. Fix it and hand in again.'
      : 'Nothing has been verified yet.';
  const text = (name, label, note, multi) => `
    <div class="quant-field">
      <label for="qp-${name}">${label}</label>
      ${multi ? `<textarea id="qp-${name}" name="${name}" rows="5" aria-describedby="qp-${name}-note"></textarea>` : `<input id="qp-${name}" name="${name}" type="text" autocomplete="off" aria-describedby="qp-${name}-note">`}
      <span class="small muted" id="qp-${name}-note">${note}</span>
    </div>`;
  host.innerHTML = `
    <div class="card">
      <h3>Have your project checked</h3>
      <p>Finish the lab first. Then ask another person to repeat your work and fill in this page together. A well-supported "no" passes just like a "yes".</p>
      <p class="small"><strong>${status}</strong></p>
      <form class="quant-check-form" novalidate>
        ${text('runReference', 'Which run is this?', 'A folder name, file name or date that leads back to exactly this run.')}
        ${text('inputsHash', 'Fingerprint of the input files', 'A SHA-256 of the inputs, so nobody can swap them unnoticed.')}
        ${text('evidenceSummary', 'What did you do, and what came out?', 'Include the main numbers and the weakest point.', true)}
        ${text('author', 'Who made it?', 'A name or initials.')}
        ${text('reviewer', 'Who reviewed it?', 'Must be a different person.')}
        <fieldset class="quant-field">
          <legend>The reviewer confirms</legend>
          ${proofs.map(([name, label]) => `<label><input type="checkbox" name="${name}"> ${label}</label>`).join('')}
        </fieldset>
        <div class="quant-field">
          <label for="qp-verdict">Decision</label>
          <select id="qp-verdict" name="verdict"><option value="">Choose…</option>${PROJECT_VERDICTS.map(([v, label]) => `<option value="${v}">${label}</option>`).join('')}</select>
        </div>
        <div class="quant-field">
          <label for="qp-criticalErrors">Serious errors still open</label>
          <input id="qp-criticalErrors" name="criticalErrors" type="number" min="0" step="1" aria-describedby="qp-criticalErrors-note">
          <span class="small muted" id="qp-criticalErrors-note">An error is serious if it could change the decision. With one or more, the project stays open.</span>
        </div>
        <ul class="small quant-problem" role="alert" data-problems hidden></ul>
        <div class="quant-actions"><button type="submit" class="btn btn-accent">Hand in</button></div>
      </form>
    </div>`;

  const form = host.querySelector('form');
  form.onsubmit = async (e) => {
    e.preventDefault();
    const el = form.elements;
    const btn = form.querySelector('[type="submit"]');
    const list = form.querySelector('[data-problems]');
    btn.disabled = true;
    list.hidden = true;
    const errors = el.criticalErrors.value.trim();
    const payload = {
      topicId: topic.id,
      contentVersion: topic.version,
      criticalErrors: errors === '' ? null : Number(errors),
      ...Object.fromEntries(['runReference', 'inputsHash', 'evidenceSummary', 'author', 'reviewer', 'verdict'].map((n) => [n, el[n].value])),
      ...Object.fromEntries(proofs.map(([n]) => [n, el[n].checked]))
    };
    try {
      const saved = await api('/api/learn/quant/project-review', { method: 'POST', body: JSON.stringify(payload) });
      toast(saved.projectVerified ? 'Project verified.' : 'Saved. The project stays open until the serious error is fixed.');
      await onSaved();
    } catch (err) {
      btn.disabled = false;
      const problems = err.data?.problems || [];
      list.innerHTML = (problems.length ? problems.map((c) => PROJECT_PROBLEMS[c] || c) : [err.message]).map((m) => `<li>${esc(m)}</li>`).join('');
      list.hidden = false;
    }
  };
}

/**
 * One question or lab: write an answer, see which numbers are wrong, then compare the reasoning with the worked answer.
 * `intro` is the prompt HTML. `onSaved` reloads the topic after the server has stored something.
 */
function renderAttempt(host, task, ctx, { topicId, intro, isLab = false, onSaved }) {
  const { api, esc, toast } = ctx;
  const drafts = draftStore(ctx, task);
  const fields = isLab
    ? [{ name: 'response', label: 'What did you get, and how do you know it is right?', type: 'text' }]
    : task.fields;
  const latest = task.latest;
  const comparing = latest?.state === 'awaiting_check';
  let retrying = false;

  const post = (route, payload) => api(`/api/learn/quant/${route}`, { method: 'POST', body: JSON.stringify(payload) });

  const fieldHtml = (f, i, values, problems) => {
    const id = `qf-${esc(task.id)}-${i}`.replace(/[^\w-]/g, '-');
    const value = values[f.name] ?? '';
    const problem = problems[f.name];
    const attrs = `id="${id}" name="${esc(f.name)}" ${problem ? 'aria-invalid="true"' : ''} aria-describedby="${id}-note"`;
    const note = problem || (f.tolerance ? `Accepted within ${f.tolerance} either side.` : f.type === 'integer' ? 'Whole number.' : '');
    const control = f.type === 'text'
      ? `<textarea ${attrs} rows="${isLab ? 7 : 4}" placeholder="${esc(f.placeholder || '')}">${esc(value)}</textarea>`
      : f.type === 'choice'
        ? `<select ${attrs}><option value="">Choose…</option>${(f.options || []).map((o) => {
          const v = typeof o === 'object' ? o.value : o;
          return `<option value="${esc(v)}" ${String(v) === String(value) ? 'selected' : ''}>${esc(typeof o === 'object' ? o.label : o)}</option>`;
        }).join('')}</select>`
        : `<input ${attrs} type="text" inputmode="${f.type === 'integer' ? 'numeric' : 'decimal'}" autocomplete="off" value="${esc(value)}">`;
    return `
      <div class="quant-field">
        <label class="small" for="${id}"><strong>${esc(f.label)}</strong>${f.unit ? ` <span class="muted">(${esc(f.unit)})</span>` : ''}</label>
        ${control}
        <span class="small ${problem ? 'quant-problem' : 'muted'}" id="${id}-note">${esc(note)}</span>
      </div>`;
  };

  const feedbackHtml = () => {
    if (!latest || comparing) return '';
    if (latest.state === 'needs_correction') {
      return `
        <div class="alert alert-warn quant-feedback" role="status">
          <strong>${esc(latest.correctCount)} of ${esc(latest.totalFields)} right. Your answer is saved.</strong>
          <ul class="small">${latest.details.map((d) => `<li>${d.correct ? '✓ Right' : '✗ Not right'}: ${esc(d.label)}${d.hint ? `. ${esc(d.hint)}` : ''}</li>`).join('')}</ul>
        </div>`;
    }
    const done = {
      covers: latest.unaided
        ? 'You marked this right on the first try, with no hints.'
        : 'You marked this right, but not on the first try without hints.',
      partly: 'You marked this partly right. Read the worked answer, then write it again in your own words.',
      missed: 'You marked this as missed. Read the worked answer, then write it again in your own words.'
    };
    return `<div class="alert ${latest.state === 'correct' ? 'alert-info' : 'alert-warn'} quant-feedback" role="status">${esc(done[latest.selfCheck?.verdict] || '')}</div>`;
  };

  const draw = (problems = {}) => {
    const showForm = !comparing && (retrying || latest?.state !== 'correct');
    const saved = drafts.read().values;
    const values = saved || (latest?.state === 'needs_correction' ? latest.submitted : {});
    host.innerHTML = `
      <div class="card quant-check">
        ${intro}
        ${task.review ? '<div class="alert alert-info small">This is a review from an earlier day. Answer it without looking back.</div>' : ''}
        ${!isLab && showForm && task.hintsTotal ? `
          <div class="quant-hints">
            ${task.hints.map((h, i) => `<div class="alert alert-info small"><strong>Hint ${i + 1}:</strong> ${esc(h)}</div>`).join('')}
            ${task.hints.length < task.hintsTotal ? `<div><button type="button" class="btn btn-sm" data-act="hint">Show a hint (${task.hints.length} of ${task.hintsTotal} used)</button></div>` : ''}
          </div>` : ''}
        ${feedbackHtml()}
        ${showForm ? `
          <form class="quant-check-form" novalidate>
            ${fields.map((f, i) => fieldHtml(f, i, values, problems)).join('')}
            <div class="quant-actions">
              <button type="submit" class="btn btn-accent">${isLab ? 'Save and compare' : 'Check answer'}</button>
              ${latest && !task.solution ? '<button type="button" class="btn" data-act="reveal">Show the worked answer</button>' : ''}
            </div>
          </form>` : ''}
        ${comparing || (latest?.state === 'correct' && !retrying) ? `
          <section class="card card-muted quant-yours" aria-label="Your answer">
            <div class="eyebrow">YOUR ANSWER</div>
            ${fields.map((f) => `<p class="quant-prose"><span class="small muted">${esc(f.label)}</span><br>${esc((f.options || []).find((o) => typeof o === 'object' && o.value === latest.submitted[f.name])?.label ?? latest.submitted[f.name] ?? '')}</p>`).join('')}
          </section>` : ''}
        ${solutionHtml(comparing ? latest.solution : task.solution, esc)}
        ${comparing ? `
          <div class="quant-selfcheck" role="group" aria-label="Compare your answer">
            <p><strong>${latest.totalFields ? 'Your numbers are right. Does your explanation say the same thing?' : 'How does your answer compare?'}</strong></p>
            <div class="quant-actions">
              <button type="button" class="btn btn-accent" data-verdict="covers">Yes, it covers it</button>
              <button type="button" class="btn" data-verdict="partly">Partly</button>
              <button type="button" class="btn" data-verdict="missed">No, I missed it</button>
            </div>
          </div>` : ''}
        ${latest?.state === 'correct' && !retrying ? '<div class="quant-actions"><button type="button" class="btn btn-sm" data-act="retry">Answer it again</button></div>' : ''}
      </div>`;

    const guarded = (btn, run) => async () => {
      btn.disabled = true;
      try { await run(); } catch (err) { toast(err.message, 'error'); btn.disabled = false; }
    };
    const form = host.querySelector('form');
    if (form) {
      const collect = () => Object.fromEntries(fields.map((f) => [f.name, form.elements[f.name].value]));
      form.oninput = () => { drafts.write(collect()); };
      form.onsubmit = async (e) => {
        e.preventDefault();
        const btn = form.querySelector('[type="submit"]');
        if (btn.disabled) return;
        btn.disabled = true;
        const submitted = collect();
        const { attemptKey } = drafts.write(submitted);
        try {
          await post('attempt', { topicId, taskId: task.id, taskVersion: task.version, submitted, idempotencyKey: attemptKey });
          drafts.clear();
          await onSaved();
        } catch (err) {
          btn.disabled = false;
          toast(err.message, 'error');
          if (err.data?.problems && host.isConnected) {
            draw(err.data.problems);
            host.querySelector('[aria-invalid="true"]')?.focus();
          }
        }
      };
    }
    host.querySelectorAll('[data-verdict]').forEach((b) => {
      b.onclick = guarded(b, async () => { await post('self-check', { attemptId: latest.attemptId, verdict: b.dataset.verdict }); await onSaved(); });
    });
    const act = (name) => host.querySelector(`[data-act="${name}"]`);
    if (act('hint')) act('hint').onclick = guarded(act('hint'), async () => { await post('hint', { topicId, taskId: task.id }); await onSaved(); });
    if (act('reveal')) act('reveal').onclick = guarded(act('reveal'), async () => { await post('reveal', { topicId, taskId: task.id }); await onSaved(); });
    if (act('retry')) act('retry').onclick = () => { retrying = true; draw(); host.querySelector('textarea, input')?.focus(); };
  };
  draw();
}

const topicDone = (t) => ['complete', 'self_study_complete', 'project_verified'].includes(t.learnerStage);

/** The steps A to T with their stage and the learner's counts. */
const stepsOf = (ov) => ov.areas.map((a) => ({
  ...a,
  stage: stageOf(a.code),
  done: a.topics.filter(topicDone).length,
  read: a.topics.reduce((n, t) => n + (t.lessonsRead || 0), 0)
}));
const readPct = (a) => Math.round((a.read / (a.topics.length * 5)) * 100);

/** Page one: the catalog of steps. A step opens its own page with the topics. */
export async function renderQuantHome(root, ctx) {
  const { api, esc, navigate } = ctx;
  const ov = await api('/api/learn/quant/overview');

  if (ov.fairModeLocked) {
    root.innerHTML = `<div class="card"><div class="eyebrow">FAIR MODE ACTIVE</div><h1>Quant Trading is locked</h1><p class="muted">Finish or freeze your timed contest round to reopen Quant Trading.</p><button type="button" class="btn" data-go="contests">Back to Contests</button></div>`;
    root.querySelector('[data-go="contests"]').onclick = () => navigate('contests');
    return;
  }

  if (!ov.available) {
    root.innerHTML = `<div class="card"><div class="eyebrow">QUANT TRADING</div><h1>Manifest not built yet</h1><p class="muted">${esc(ov.reason || 'Run node scripts/build-quant.js --extract to load the curriculum.')}</p></div>`;
    return;
  }

  const c = ov.counts;
  const written = new Map((ov.authoredTopics || []).map((t) => [t.id, t]));
  const areas = stepsOf(ov);
  const doneTopics = areas.reduce((n, a) => n + a.done, 0);

  const stepCard = (a) => `
    <button type="button" class="cat-card quant-step" data-family="${a.stage.family}" data-quant-area="${esc(a.code)}">
      <span class="cat-stage">${areaArt(a.code, 'qc')}</span>
      <span class="quant-step-head"><b class="quant-step-letter">${esc(a.code)}</b><span class="cat-name">${esc(a.title)}</span></span>
      <span class="cat-blurb">${esc(AREA_LINE[a.code] || '')}</span>
      <span class="quant-step-foot">${a.topics.length} topics · ${readPct(a)}% read<progress class="cat-progress" value="${readPct(a)}" max="100" aria-hidden="true"></progress></span>
    </button>`;

  const stageSection = (s, n) => {
    const mine = areas.filter((a) => a.stage === s);
    if (!mine.length) return '';
    return `
      <section class="quant-stage" data-family="${s.family}" aria-labelledby="quant-stage-${n}">
        <div class="quant-stage-head">
          <h2 id="quant-stage-${n}">${s.name}</h2>
          <span class="small muted">${esc(mine[0].code)} to ${esc(mine[mine.length - 1].code)} · ${mine.reduce((sum, a) => sum + a.topics.length, 0)} topics</span>
        </div>
        <div class="quant-steps" data-count="${mine.length}">${mine.map(stepCard).join('')}</div>
      </section>`;
  };

  root.innerHTML = `
    <div class="quant-wrap">
      <div class="page-header quant-header">
        <div class="quant-hero">
          <div>
            <div class="eyebrow"><button type="button" class="btn btn-sm learn-back-btn" id="btn-quant-back-learn">← Learn</button></div>
            <h1>Quant Trading</h1>
            <p class="quant-lead">From your first trade to running a desk, one rung at a time.</p>
            <p class="small muted">${esc(c.areas)} steps · ${esc(c.topics)} topics · ${esc(c.lessons)} lessons · ${doneTopics} topics done</p>
          </div>
          <div class="quant-hero-side">
            ${ov.resume ? `<button type="button" class="btn btn-accent" id="btn-quant-resume">${ov.resume.lastOpenedAt ? 'Continue' : 'Start with'} ${esc(ov.resume.topicId)} · ${esc(written.get(ov.resume.topicId)?.title || '')} →</button>` : ''}
            <input type="search" id="quant-concept-search" placeholder="Find a topic or an idea, like VaR or G07" aria-label="Search concepts or topics" autocomplete="off">
          </div>
        </div>
        <div id="quant-search-results" class="quant-search-results"></div>
        ${climbArt(areas, esc)}
      </div>

      ${(ov.dueReviews || []).length ? `
      <section class="card quant-section">
        <div class="eyebrow quant-mb-sm">REVIEWS DUE</div>
        <ul class="quant-due">
          ${ov.dueReviews.map((r) => `
            <li class="row-between">
              <span>${esc(r.topicId)} · ${esc(r.title)} <span class="small muted">due ${esc(r.dueDate)}</span></span>
              <span class="quant-actions">
                <button type="button" class="btn btn-accent btn-sm" data-review-topic="${esc(r.topicId)}" data-review-task="${esc(r.taskId)}">Start</button>
                <button type="button" class="btn btn-sm" data-postpone="${esc(r.id)}">Move to tomorrow</button>
              </span>
            </li>`).join('')}
        </ul>
      </section>` : ''}

      <div class="card dsa-guide">
        <p>Open a step to see its topics, and take the steps in order. Only have one goal in mind? Pick a route.</p>
        ${(ov.milestones || []).length ? `
        <details>
          <summary>Routes to a goal</summary>
          <p class="small muted">Each button opens the next topic on the way there.</p>
          <div class="quant-routes">
            ${ov.milestones.map((m) => `
              <button type="button" class="quant-route" data-quant-open="${esc(m.nextEligibleId || m.targetId)}">
                <strong>${esc(m.title)}</strong>
                <span class="small muted">${esc(m.completedCount || 0)} of ${esc(m.totalTopics)}</span>
                <progress class="cat-progress" value="${esc(m.completedCount || 0)}" max="${esc(m.totalTopics)}" aria-hidden="true"></progress>
              </button>`).join('')}
          </div>
        </details>` : ''}
      </div>

      <div class="quant-catalog">${STAGES.map(stageSection).join('')}</div>
    </div>
  `;

  root.querySelectorAll('[data-quant-area]').forEach((b) => {
    b.onclick = () => navigate('quant-area', { quantArea: b.dataset.quantArea });
  });

  root.querySelector('#btn-quant-back-learn').onclick = () => navigate('learn');
  const resumeBtn = root.querySelector('#btn-quant-resume');
  if (resumeBtn && ov.resume) {
    resumeBtn.onclick = () => navigate('quant-topic', { quantTopic: ov.resume.topicId, quantTab: tabForSection(ov.resume.sectionKey) });
  }
  root.querySelectorAll('.quant-route').forEach((b) => {
    b.onclick = () => navigate('quant-topic', { quantTopic: b.dataset.quantOpen, quantTab: 'frame' });
  });
  root.querySelectorAll('[data-review-topic]').forEach((b) => {
    b.onclick = () => {
      ctx.state.quantTask = b.dataset.reviewTask;
      navigate('quant-topic', { quantTopic: b.dataset.reviewTopic, quantTab: 'check' });
    };
  });
  root.querySelectorAll('[data-postpone]').forEach((b) => {
    b.onclick = async () => {
      b.disabled = true;
      try {
        await api('/api/learn/quant/review/postpone', { method: 'POST', body: JSON.stringify({ reviewId: Number(b.dataset.postpone), days: 1 }) });
        if (b.isConnected) await renderQuantHome(root, ctx);
      } catch (err) { ctx.toast(err.message, 'error'); b.disabled = false; }
    };
  });

  // Back from a step: its card is in view again. The frame wait lets the page's own scroll reset run first.
  const cameFrom = ctx.state.quantFrom;
  ctx.state.quantFrom = null;
  if (cameFrom) requestAnimationFrame(() => {
    const card = root.querySelector(`.quant-step[data-quant-area="${cameFrom}"]`);
    if (!card) return;
    // Layout position: the entrance animation still moves the page at this moment.
    let top = (card.offsetHeight - window.innerHeight) / 2;
    for (let el = card; el; el = el.offsetParent) top += el.offsetTop;
    window.scrollTo({ top, behavior: 'instant' });
  });

  const searchInput = root.querySelector('#quant-concept-search');
  const resultsEl = root.querySelector('#quant-search-results');
  if (searchInput && resultsEl) {
    const concepts = ov.concepts || [];
    const topics = ov.authoredTopics || [];
    const drawSearch = () => {
      const q = searchInput.value.trim().toLowerCase();
      if (!q) {
        resultsEl.innerHTML = '';
      } else {
        const hits = [];
        for (const item of concepts) {
          const hay = [item.id, item.title, item.summary, item.owner, item.ownerTitle, ...(item.aliases || [])].join(' ').toLowerCase();
          if (hay.includes(q)) {
            hits.push({ kind: 'Concept', code: item.owner.replace(/^QT-/, ''), title: item.title, sub: item.summary || item.ownerTitle, topic: item.ownerTopic, tab: item.ownerTab });
          }
        }
        for (const tp of topics) {
          const hay = [tp.id, tp.appId, tp.title, tp.build].join(' ').toLowerCase();
          if (hay.includes(q)) {
            hits.push({ kind: 'Topic', code: tp.id, title: tp.title, sub: tp.build || '', topic: tp.id, tab: 'frame' });
          }
        }
        const shown = hits.slice(0, 12);
        resultsEl.innerHTML = shown.length
          ? shown.map((h) => `
            <button type="button" class="quant-search-hit" data-jump-topic="${esc(h.topic)}" data-jump-tab="${esc(h.tab)}">
              <span class="pill quant-pill-id">${esc(h.code)}</span>
              <strong>${esc(h.title)}</strong>
              <span class="small muted">${esc(h.sub)}</span>
            </button>`).join('')
          : '<p class="small muted quant-mt-0">No matching concept or topic found.</p>';
      }
      resultsEl.querySelectorAll('[data-jump-topic]').forEach((b) => {
        b.onclick = () => navigate('quant-topic', { quantTopic: b.dataset.jumpTopic, quantTab: b.dataset.jumpTab || 'frame' });
      });
    };
    searchInput.oninput = drawSearch;
    drawSearch();
  }
}

/** Page two: one step and its topics, drawn as a branch of the DSA map. */
export async function renderQuantArea(root, code, ctx) {
  const { api, esc, navigate } = ctx;
  const ov = await api('/api/learn/quant/overview');
  // The catalog page explains a locked or missing curriculum.
  if (ov.fairModeLocked || !ov.available) return renderQuantHome(root, ctx);

  const areas = stepsOf(ov);
  const at = Math.max(0, areas.findIndex((a) => a.code === code));
  const a = areas[at];
  const written = new Map((ov.authoredTopics || []).map((t) => [t.id, t]));
  ctx.state.quantFrom = a.code;

  const topicCard = (t) => {
    const w = written.get(t.id);
    const status = topicDone(t) ? '<span class="pill pill-ok">✓ Done</span>'
      : t.learnerStage !== 'not_started' ? `<span class="pill pill-info">${esc(STAGE_LABEL[t.learnerStage] || t.learnerStage)}</span>`
        : `<span class="pill">${esc(w?.totalQuestions || 0)} questions</span>`;
    return `
      <button type="button" class="learn-card dsa-card" data-quant-open="${esc(t.id)}">
        <div class="row-between"><span class="dsa-card-icon quant-code">${esc(t.id)}</span>${status}</div>
        <strong class="learn-card-title">${esc(t.title)}</strong>
        <span class="small muted quant-card-line">${esc(w?.build || '')}</span>
        <span class="small muted dsa-card-solved">${esc(t.lessonsRead)} of 5 lessons read</span>
        <progress class="learn-card-progress" value="${esc(t.lessonsRead)}" max="5" aria-hidden="true"></progress>
      </button>`;
  };
  const stepLink = (b, text) => (b ? `<button type="button" class="btn" data-quant-area="${esc(b.code)}">${text}</button>` : '<span></span>');
  const [before, after] = [areas[at - 1], areas[at + 1]];

  root.innerHTML = `
    <div class="quant-wrap">
      <div><button type="button" class="btn btn-sm learn-back-btn" id="btn-qt-home">← All steps</button></div>
      <div class="dsa-tree quant-area" data-family="${a.stage.family}">
        <svg class="dsa-branches" aria-hidden="true"></svg>
        <section class="dsa-tier" aria-labelledby="quant-area-title">
          <div class="dsa-tier-head quant-area-head">
            <span class="dsa-node" aria-hidden="true"><b>${esc(a.code)}</b></span>
            <div class="dsa-tier-name">
              <div class="cat-kicker">${a.stage.name}</div>
              <h1 id="quant-area-title">${esc(a.title)}</h1>
              <p>${esc(AREA_LINE[a.code] || '')}</p>
              <span class="small muted">${a.done} of ${a.topics.length} topics done · ${a.read} of ${a.topics.length * 5} lessons read</span>
            </div>
            <span class="quant-area-art">${areaArt(a.code, 'qa')}</span>
          </div>
          <div class="learn-grid">${a.topics.map(topicCard).join('')}</div>
        </section>
      </div>
      <nav class="quant-pager" aria-label="Other steps">
        ${stepLink(before, `← ${esc(before?.code)} · ${esc(before?.title)}`)}
        ${stepLink(after, `${esc(after?.code)} · ${esc(after?.title)} →`)}
      </nav>
    </div>`;

  const tree = root.querySelector('.dsa-tree');
  tree.querySelector('.dsa-node').style.setProperty('--done', `${readPct(a)}%`);
  growBranches(tree);
  root.querySelector('#btn-qt-home').onclick = () => navigate('learn-quant');
  root.querySelectorAll('[data-quant-area]').forEach((b) => {
    b.onclick = () => navigate('quant-area', { quantArea: b.dataset.quantArea });
  });
  root.querySelectorAll('[data-quant-open]').forEach((b) => {
    b.onclick = () => navigate('quant-topic', { quantTopic: b.dataset.quantOpen, quantTab: 'frame' });
  });
}

function renderSimulator(container, lab, esc) {
  let cfg = { ...lab.defaults, cancelRest: true, duplicateFill: false, limitBreach: false };
  let stepIdx = 0;

  const draw = () => {
    const steps = computeTicketSteps(cfg);
    if (stepIdx >= steps.length) stepIdx = steps.length - 1;
    const cur = steps[stepIdx];
    container.innerHTML = `
      <div class="card quant-lab">
        <h3>${esc(lab.title)}</h3>
        <p class="small muted">${esc(lab.prompt)}</p>

        <div class="quant-presets" role="group" aria-label="Preset scenarios">
          ${(lab.scenarios || []).map((s) => `<button type="button" class="btn btn-sm" data-preset="${esc(s.id)}">${esc(s.label)}</button>`).join('')}
        </div>

        <div class="quant-controls-grid">
          <label class="small">Buyer cash <input type="number" step="1" min="0" data-cfg="buyerCash" value="${esc(cfg.buyerCash)}"></label>
          <label class="small">Seller shares <input type="number" step="1" min="1" data-cfg="sellerUnits" value="${esc(cfg.sellerUnits)}"></label>
          <label class="small">Order qty <input type="number" step="1" min="1" data-cfg="orderQty" value="${esc(cfg.orderQty)}"></label>
          <label class="small">Buy limit price <input type="number" step="0.5" min="0.5" data-cfg="limitPrice" value="${esc(cfg.limitPrice)}"></label>
          <label class="small">Fill qty <input type="number" step="1" min="0" data-cfg="fillQty" value="${esc(cfg.fillQty)}"></label>
          <label class="small">Fill price <input type="number" step="0.5" min="0.5" data-cfg="fillPrice" value="${esc(cfg.fillPrice)}"></label>
          <label class="small">Fee per fill <input type="number" step="0.5" min="0" data-cfg="fee" value="${esc(cfg.fee)}"></label>
        </div>

        <div class="quant-step-bar">
          <button type="button" class="btn btn-sm" id="ql-reset">Reset</button>
          <button type="button" class="btn btn-sm" id="ql-prev" ${stepIdx === 0 ? 'disabled' : ''}>← Back</button>
          <button type="button" class="btn btn-accent btn-sm" id="ql-next" ${stepIdx >= steps.length - 1 ? 'disabled' : ''}>Step →</button>
          <span class="small muted">Step ${stepIdx + 1} of ${steps.length}</span>
        </div>

        <div class="alert ${cur.ok ? 'alert-info' : 'alert-warn'} quant-step-note" role="status">
          <strong>${esc(cur.label)}</strong>${cur.code ? ` · <code>${esc(cur.code)}</code>` : ''} — ${esc(cur.note)}
        </div>

        <div class="quant-ledger-wrap">
          <table class="quant-table">
            <thead>
              <tr><th>Account</th><th>Cash</th><th>Reserved</th><th>Available</th><th>Shares</th><th>Marked value (@ ${esc(fmtMoney(cur.mark))})</th></tr>
            </thead>
            <tbody>
              <tr>
                <td><strong>Buyer</strong></td>
                <td>${esc(fmtMoney(cur.buyerCash))}</td>
                <td>${esc(fmtMoney(cur.buyerReserved))}</td>
                <td>${esc(fmtMoney(cur.buyerAvail))}</td>
                <td>${esc(cur.buyerUnits)}</td>
                <td>${esc(fmtMoney(cur.buyerEquity))}</td>
              </tr>
              <tr>
                <td><strong>Seller</strong></td>
                <td>${esc(fmtMoney(cur.sellerCash))}</td>
                <td>0.00</td>
                <td>${esc(fmtMoney(cur.sellerCash))}</td>
                <td>${esc(cur.sellerUnits)}</td>
                <td>${esc(fmtMoney(cur.sellerCash + cur.sellerUnits * cur.mark))}</td>
              </tr>
              <tr>
                <td><strong>Venue (fees)</strong></td>
                <td>${esc(fmtMoney(cur.venueCash))}</td>
                <td>—</td>
                <td>—</td>
                <td>0</td>
                <td>${esc(fmtMoney(cur.venueCash))}</td>
              </tr>
            </tbody>
          </table>
        </div>
        <p class="small muted quant-conservation">
          Order conservation: filled <strong>${cur.filled}</strong> + cancelled <strong>${cur.cancelled}</strong> + working <strong>${cur.remaining}</strong> = <strong>${cur.filled + cur.cancelled + cur.remaining}</strong> ·
          Table totals: cash <strong>${esc(fmtMoney(cur.totalCash))}</strong> · shares <strong>${cur.totalUnits}</strong>
        </p>
      </div>
    `;

    container.querySelector('#ql-reset').onclick = () => { stepIdx = 0; draw(); };
    container.querySelector('#ql-prev').onclick = () => { if (stepIdx > 0) { stepIdx--; draw(); } };
    container.querySelector('#ql-next').onclick = () => { if (stepIdx < steps.length - 1) { stepIdx++; draw(); } };
    container.querySelectorAll('[data-preset]').forEach((b) => {
      b.onclick = () => {
        const sc = (lab.scenarios || []).find((x) => x.id === b.dataset.preset);
        if (!sc) return;
        cfg = { ...lab.defaults, fillQty: sc.fillQty, cancelRest: sc.cancelRest, duplicateFill: sc.duplicateFill, limitBreach: sc.limitBreach };
        stepIdx = 0;
        draw();
      };
    });
    container.querySelectorAll('[data-cfg]').forEach((inp) => {
      inp.onchange = () => {
        cfg[inp.dataset.cfg] = Number(inp.value);
        cfg.duplicateFill = false;
        cfg.limitBreach = false;
        stepIdx = 0;
        draw();
      };
    });
  };

  draw();
}

export async function renderQuantTopic(root, topicId, ctx) {
  const { api, esc, toast, navigate } = ctx;
  const id = String(topicId || 'A01').replace(/^QT-/i, '').toUpperCase();
  let topic = await api(`/api/learn/quant/topic/${encodeURIComponent(id)}`);

  if (!topic.authored) {
    root.innerHTML = `
      <div class="quant-wrap">
        <div class="page-header">
          <button type="button" class="btn btn-sm" id="btn-qt-home">← Quant Trading</button>
          <div class="eyebrow quant-mt-sm">${esc(topic.appId)} · WAVE ${esc(topic.wave)} · PLANNED (NOT WRITTEN YET)</div>
          <h1>${esc(topic.title)}</h1>
          <p class="small muted">Prerequisites: ${(topic.requires || []).length ? topic.requires.map((r) => `<code>${esc(r)}</code>`).join(', ') : 'None'}</p>
        </div>
        <div class="card">
          <h2>Lesson briefs in the plan</h2>
          <ul class="quant-plan-list">
            ${(topic.lessons || []).map((l) => `<li><strong>${esc(l.appId)}</strong> · ${esc(l.title)} ${l.firstSource ? `<span class="small muted">(${esc(l.firstSource.code)}${l.firstSourceLocator ? ` · ${esc(l.firstSourceLocator)}` : ''})</span>` : ''}</li>`).join('')}
          </ul>
          <p class="small"><strong>Planned lab:</strong> ${esc(topic.build)}</p>
          <p class="small"><strong>Planned exit check:</strong> ${esc(topic.exitCheck)}</p>
        </div>
      </div>`;
    root.querySelector('#btn-qt-home').onclick = () => navigate('learn-quant');
    return;
  }

  const topicLinks = (list) => list.map((t) => `<button type="button" class="learn-link small dsa-inline" data-quant-open="${esc(t.id)}">${esc(t.id)} · ${esc(t.title)}</button>`).join('');
  const jumpLinks = (list) => `<div class="quant-side-list">${list.map((p) => `<button type="button" class="learn-link small dsa-inline" data-quant-jump="${esc(p.topicId)}" data-quant-tab="${esc(p.lessonTab)}">${esc(p.targetId)} · ${esc(p.title)}</button>`).join('')}</div>`;
  const stage = stageOf(topic.area);

  const furtherSources = (sources) => `<h3>Sources</h3>
    <p class="small muted">These open in your browser and need the internet. The text and exercises above work without them.</p>
    <ul>${sources.map((s) => `<li><a href="${esc(s.url)}" target="_blank" rel="noopener noreferrer">${esc(s.title)}</a> · ${esc(s.locator)}. ${esc(s.use)} <span class="small muted">Checked ${esc(s.checkedAt)}.</span></li>`).join('')}</ul>`;

  // The whole topic is one page. A part is one stretch of it: a lesson, the lab, the questions or the project.
  const buildParts = () => [
    { id: 'frame', label: 'Overview', section: topic.frame },
    ...(topic.lessons || []).map((l) => ({ id: l.lessonId, label: `${l.order}. ${l.title}`, section: l })),
    ...(topic.practice ? [{ id: 'practice', label: `Practice (${topic.practice.problems})`, html: topic.practice.html }] : []),
    { id: 'lab', label: 'Lab', key: `QT-${topic.id}.LAB`, done: topic.lab.state === 'correct' },
    ...(topic.realData ? [{ id: 'real', label: 'Real data', html: topic.realData.html }] : []),
    ...(topic.further ? [{ id: 'further', label: 'Going further', html: topic.further.html + furtherSources(topic.further.sources) }] : []),
    ...(topic.tasks.length ? [{ id: 'check', label: `Questions (${topic.tasks.length})`, done: topic.tasks.every((t) => t.state === 'correct') }] : []),
    ...(topic.projectCode ? [{ id: 'project', label: `Project ${topic.projectCode}`, done: topic.projectVerified }] : [])
  ];
  let parts = buildParts();
  const isDone = (p) => Boolean(p.section?.readMarked || p.done);

  const bookTools = (s) => {
    const src = s.firstSource;
    if (!src) return '';
    const at = s.openAt;
    const anchor = src.kind === 'pdf' && at?.page ? `#page=${at.page}`
      : (src.kind === 'epub' || src.kind === 'html') && at?.fragment ? `#${encodeURIComponent(String(at.fragment).replace(/^#/, ''))}`
        : '';
    const copy = at?.label ? `<button type="button" class="btn btn-sm" data-copy-locator="${esc(`${src.code} · ${at.label}`)}">Copy page</button>` : '';
    return src.availableLocally && ['pdf', 'epub', 'html'].includes(src.kind)
      ? `<a class="btn btn-sm" target="_blank" rel="noopener" href="/api/learn/quant/book/${encodeURIComponent(src.code)}${anchor}">Open the book${at ? ` (${esc(at.label)})` : ''}</a>${copy}`
      : `<span class="small muted quant-book-note">Book: ${esc(src.title)}${at ? ` · ${esc(at.label)}` : ''}${src.availableLocally ? '' : ' (not on this computer; the lesson works without it)'}</span>${copy}`;
  };

  const partHtml = (p) => `
    <section class="learn-section" data-part="${esc(p.id)}" aria-label="${esc(p.label)}">
      <header class="learn-section-head"><h2 class="learn-section-title">${esc(p.label)}</h2></header>
      ${p.section ? `
        <div class="learn-section-tools">
          <button type="button" class="btn btn-sm ${p.section.readMarked ? 'btn-accent' : ''}" data-mark-read="${esc(p.id)}">${p.section.readMarked ? '✓ Read' : 'Mark as read'}</button>
          ${bookTools(p.section)}
        </div>
        <div class="learn-section-body">${p.section.html}</div>` : p.html ? `<div class="learn-section-body">${p.html}</div>` : '<div class="quant-part-body"></div>'}
    </section>`;

  const side = [
    topic.prereqLessons?.length ? `<div class="card learn-card-flush"><div class="eyebrow learn-eyebrow-mb">USED FROM EARLIER</div>${jumpLinks(topic.prereqLessons)}</div>` : '',
    topic.optionalExtensions?.length ? `<div class="card learn-card-flush"><div class="eyebrow learn-eyebrow-mb">MORE ON THIS, LATER</div>${jumpLinks(topic.optionalExtensions)}</div>` : '',
    topic.firmResources?.length ? `<div class="card learn-card-flush"><div class="eyebrow learn-eyebrow-mb">OUTSIDE SUMMIT (OPTIONAL)</div>
      <ul class="small quant-resources-list">${topic.firmResources.map((r) => `<li><strong>${esc(r.code)}</strong> · ${esc(r.label)}. ${esc(r.note)}<br><span class="muted">${esc(r.offlineSubstitute)}</span></li>`).join('')}</ul></div>` : '',
    '<div class="card learn-card-flush" data-left></div>'
  ].join('');

  root.innerHTML = `
    <div class="page-header learn-header has-art">
      <span class="cat-header-art" data-family="${stage.family}">${areaArt(topic.area, 'qh')}</span>
      <div class="eyebrow"><button type="button" class="btn btn-sm learn-back-btn" id="btn-qt-home">← Step ${esc(topic.area)}</button> ${esc(topic.id)} · ${stage.name}${topic.reviewStatus === 'drafted' ? ' · Not reviewed yet' : ''}</div>
      <h1 class="learn-article-title">${esc(topic.title)}</h1>
      <p class="learn-article-summary">${esc(topic.summary || '')}</p>
      ${topic.requiresTopics.length ? `<div class="row learn-prereq-row"><span class="small muted">Builds on:</span>${topicLinks(topic.requiresTopics)}</div>` : ''}
    </div>
    <div class="learn-reader">
    <div class="learn-reader-layout">
      <details class="learn-toc-toggle" open>
        <summary class="learn-toc-summary">Sections (${parts.length})</summary>
        <nav class="learn-toc" aria-label="Topic sections">
          <div class="eyebrow learn-toc-heading">SECTIONS (${parts.length})</div>
          ${parts.map((p) => `<button type="button" class="learn-toc-item ${isDone(p) ? 'is-read' : ''}" data-qtab="${esc(p.id)}"><span class="learn-toc-label">${esc(p.label)}</span></button>`).join('')}
        </nav>
      </details>
      <article class="learn-article quant-article">
        ${parts.map(partHtml).join('')}
        ${topic.nextTopics.length ? `
          <div class="learn-frame">
            <h3 class="quant-mt-0">Where to go next</h3>
            <div class="row learn-gap-md learn-wrap">${topic.nextTopics.map((t) => `<button type="button" class="btn btn-sm" data-quant-open="${esc(t.id)}">${esc(t.id)} · ${esc(t.title)}</button>`).join('')}</div>
          </div>` : ''}
      </article>
      <details class="learn-side-toggle">
        <summary class="learn-toc-summary learn-side-summary">Links and what is left</summary>
        <aside class="learn-side" aria-label="Links and what is left">${side}</aside>
      </details>
    </div>
    </div>`;

  const article = root.querySelector('.quant-article');
  const partEl = (pid) => article.querySelector(`[data-part="${CSS.escape(pid)}"]`);
  const partBody = (pid) => partEl(pid)?.querySelector('.quant-part-body');
  const tocItems = [...root.querySelectorAll('[data-qtab]')];
  foldReader(root);

  const drawMarks = () => {
    parts = buildParts();
    parts.forEach((p) => tocItems.find((b) => b.dataset.qtab === p.id)?.classList.toggle('is-read', isDone(p)));
    root.querySelector('[data-left]').innerHTML = (topic.stillNeeded || []).length
      ? `<div class="eyebrow learn-eyebrow-mb">LEFT TO FINISH</div><ul class="small quant-resources-list">${topic.stillNeeded.map((m) => `<li>${esc(m)}</li>`).join('')}</ul>`
      : '<div class="eyebrow learn-eyebrow-mb">ALL DONE</div><p class="small quant-mt-0">You marked the written parts yourself, so the best test now is to explain it to someone else.</p>';
  };

  /** Reads the saved state back from the server, then redraws only what changed. The reader's place stays. */
  const reload = async (redraw) => {
    const fresh = await api(`/api/learn/quant/topic/${encodeURIComponent(id)}`);
    if (!article.isConnected) return;
    topic = fresh;
    redraw?.();
    drawMarks();
  };

  const drawLab = () => {
    const lab = topic.lab;
    renderAttempt(partBody('lab').querySelector('[data-lab-work]'), { ...lab, id: lab.taskId, hints: [], hintsTotal: 0 }, ctx, {
      topicId: topic.id,
      isLab: true,
      intro: `
        <h3>${lab.simulator ? 'Write down what you saw' : esc(lab.title)}</h3>
        <div class="learn-section-body">${lab.simulator ? '<p>Run at least two of the scenarios above. For each one, write what moved, what did not, and why the totals still balance.</p>' : lab.html}</div>
        ${lab.kind === 'script' ? '<p class="small muted">You can work this by hand, in a spreadsheet or in Python. The finished script and its output appear after you save your own result.</p>' : ''}`,
      onSaved: () => reload(drawLab)
    });
  };
  const drawQuestion = (taskId) => {
    const at = topic.tasks.findIndex((t) => t.id === taskId);
    const task = topic.tasks[at];
    renderAttempt(partBody('check').querySelector(`[data-task="${CSS.escape(taskId)}"]`), task, ctx, {
      topicId: topic.id,
      intro: `
        <div class="eyebrow">QUESTION ${at + 1} OF ${topic.tasks.length} · ${esc(taskStatus(task))}</div>
        ${/^Question \d+$/.test(task.title) ? '' : `<h3>${esc(task.title)}</h3>`}
        <p class="quant-prose">${esc(task.prompt)}</p>`,
      onSaved: () => reload(() => drawQuestion(taskId))
    });
  };
  const drawProject = () => renderProjectReview(partBody('project'), topic, ctx, () => reload(drawProject));

  partBody('lab').innerHTML = '<div data-lab-sim></div><div data-lab-work></div>';
  if (topic.lab.simulator) renderSimulator(partBody('lab').querySelector('[data-lab-sim]'), topic.lab.simulator, esc);
  drawLab();
  if (topic.tasks.length) {
    partBody('check').innerHTML = topic.tasks.map((t) => `<div class="quant-question" data-task="${esc(t.id)}"></div>`).join('');
    topic.tasks.forEach((t) => drawQuestion(t.id));
  }
  if (topic.projectCode) drawProject();
  drawMarks();

  const go = (pid, behavior = scrollMotion()) => {
    if (pid === 'frame') window.scrollTo({ top: 0, behavior });
    else partEl(pid)?.scrollIntoView({ behavior, block: 'start' });
  };
  root.querySelector('#btn-qt-home').onclick = () => navigate('quant-area', { quantArea: topic.area });
  root.querySelectorAll('[data-quant-open]').forEach((b) => {
    b.onclick = () => navigate('quant-topic', { quantTopic: b.dataset.quantOpen, quantTab: 'frame' });
  });
  root.querySelectorAll('[data-quant-jump]').forEach((b) => {
    b.onclick = () => navigate('quant-topic', { quantTopic: b.dataset.quantJump, quantTab: b.dataset.quantTab || 'frame' });
  });
  article.querySelectorAll('[data-copy-locator]').forEach((b) => {
    b.onclick = async () => {
      const text = b.dataset.copyLocator;
      try { await navigator.clipboard.writeText(text); toast(`Copied ${text}`, 'success'); }
      catch { toast(text, 'info'); }
    };
  });
  // Delegated, because worked answers with links appear later.
  article.onclick = (e) => {
    const a = e.target.closest('a[href^="#quant-"]');
    const m = a && /^([A-T]\d{2})(?:\.(0[1-5]))?$/.exec(a.getAttribute('href').slice('#quant-'.length).replace(/^QT-/i, '').toUpperCase());
    if (!m) return;
    e.preventDefault();
    const tab = m[2] ? `${m[1]}.${m[2]}` : 'frame';
    if (m[1] === topic.id) go(tab);
    else navigate('quant-topic', { quantTopic: m[1], quantTab: tab });
  };
  article.querySelectorAll('[data-mark-read]').forEach((b) => {
    const { section } = parts.find((p) => p.id === b.dataset.markRead);
    b.onclick = async () => {
      if (b.textContent.startsWith('✓')) return;
      b.disabled = true;
      try {
        await api('/api/learn/quant/reading', { method: 'POST', body: JSON.stringify({ topicId: topic.id, sectionKey: section.key, readMarked: true }) });
        b.classList.add('btn-accent');
        b.textContent = '✓ Read';
        await reload();
      } catch (err) { toast(err.message, 'error'); }
      b.disabled = false;
    };
  });

  // The part on screen is marked in the contents. After 5 seconds there it becomes the place to continue from.
  let dwell = 0;
  const setCurrent = (pid) => {
    ctx.state.quantTab = pid;
    tocItems.forEach((b) => b.classList.toggle('is-current', b.dataset.qtab === pid));
    clearTimeout(dwell);
    const p = parts.find((x) => x.id === pid);
    const key = p.section?.key || p.key;
    if (!key) return;
    dwell = setTimeout(() => {
      if (!article.isConnected || document.hidden) return;
      api('/api/learn/quant/reading', { method: 'POST', body: JSON.stringify({ topicId: topic.id, sectionKey: key, readMarked: false }) }).catch(() => {});
    }, 5000);
  };
  tocItems.forEach((b) => { b.onclick = () => go(b.dataset.qtab); });

  const target = partEl(ctx.state.quantTab) ? ctx.state.quantTab : 'frame';
  const askedTask = target === 'check' && ctx.state.quantTask;
  ctx.state.quantTask = null;
  setCurrent(target);
  // The frame wait lets the page's own scroll reset run first.
  requestAnimationFrame(() => {
    const question = askedTask && article.querySelector(`[data-task="${CSS.escape(askedTask)}"]`);
    if (question) question.scrollIntoView({ behavior: 'instant', block: 'start' });
    else go(target, 'instant');
    watchSections([...article.querySelectorAll('[data-part]')], (el) => setCurrent(el.dataset.part));
  });
}

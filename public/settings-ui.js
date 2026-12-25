/* Settings in three layers: overview, page, and extra detail inside a page.
   Profile, accounts and level live here too. The user menu in the sidebar opens them directly. */
import { levelPicker, pickedLevel } from './levels.js';
import { signOut } from './opening.js';

const GROUPS = [
  ['You', ['profile', 'accounts']],
  ['Learning', ['level', 'plan', 'translation', 'compiler', 'books']],
  ['App', ['display', 'about']],
  ['Your data', ['backup', 'restore', 'import', 'reset']]
];

const levelNow = (boot) => boot.levels.find((l) => l.phase === (boot.dayTracker?.phaseNumber ?? 0)) || boot.levels[0];

/** title, one line about the page, and a short current value for the overview. */
const PAGES = {
  profile: { title: 'Profile', about: 'Your name, handles and progress so far.', value: ({ boot }) => boot.account.username, render: renderProfile },
  accounts: { title: 'Accounts', about: 'Everyone who learns on this computer. Each account keeps its own progress.', value: ({ boot }) => `${boot.account.accounts.length} on this computer`, render: renderAccounts },
  level: { title: 'Level', about: 'Where you are on the Ladder. Your level decides which day you are on.', value: ({ boot }) => levelNow(boot).name, render: renderLevel },
  plan: { title: 'Study plan', about: 'Time per day, language and goal.', value: ({ boot }) => `${boot.profile.weekday_minutes} minutes a day · ${boot.profile.language}`, render: renderPlan },
  translation: { title: 'Translation', about: 'Read problem statements in your own language.', value: ({ boot }) => boot.statementLanguage?.name || 'English', render: renderTranslation },
  compiler: { title: 'Compiler check', about: 'Ten minutes to make sure you can compile and run C++ outside Summit too.', value: () => 'Optional', render: renderCompiler },
  books: { title: 'Learn and books', about: 'The Learn library and your own copies of the books.', value: () => 'Library and folder', render: renderBooks },
  display: { title: 'Display', about: 'Text size and motion.', value: ({ boot }) => `Text ${boot.profile.text_scale}%`, render: renderDisplay },
  about: { title: 'About Summit', about: 'Version and where your progress is stored.', value: ({ boot }) => `Version ${boot.version}`, render: renderAbout },
  backup: { title: 'Back up', about: 'Save a copy of everything in this account.', value: () => 'JSON or Markdown', render: renderBackup },
  restore: { title: 'Restore', about: 'Bring a backup into this account. You see what is inside first.', value: () => 'From a backup', render: renderRestore },
  import: { title: 'Import', about: 'Add results from online judges or from the first Summit.', value: () => 'Judges, Summit 1', render: renderImport },
  reset: { title: 'Reset progress', about: 'Start this account again from Day 1.', value: () => 'Asks twice', render: renderReset }
};

const json = (method, body) => ({ method, body: JSON.stringify(body) });

export function renderSettings(root, ctx) {
  const c = { ...ctx, boot: ctx.state.bootstrap, locked: Boolean(ctx.state.bootstrap.contestActive) };
  const page = PAGES[ctx.state.settingsPage];
  ctx.state.previewedRestorePayload = null;
  ctx.state.previewedLegacyPayload = null;
  if (!page) return renderOverview(root, c);

  root.innerHTML = `
    <div class="settings-layout">
      <nav class="settings-rail" aria-label="Settings">
        <button type="button" class="settings-back" data-settings="">‹ All settings</button>
        ${GROUPS.map(([group, ids]) => `
          <div class="nav-group">${group}</div>
          ${ids.map((id) => `<button type="button" class="settings-link" data-settings="${id}" ${id === ctx.state.settingsPage ? 'aria-current="page"' : ''}>${PAGES[id].title}</button>`).join('')}`).join('')}
      </nav>
      <div class="settings-page">
        <header class="settings-head"><h1>${page.title}</h1><p>${page.about}</p></header>
        <div id="settings-body"></div>
      </div>
    </div>`;
  bindSettingsLinks(root, c);
  return page.render(root.querySelector('#settings-body'), c);
}

function bindSettingsLinks(root, { navigate }) {
  root.querySelectorAll('[data-settings]').forEach((b) => {
    b.onclick = () => navigate('settings', { settingsPage: b.dataset.settings });
  });
}

function renderOverview(root, c) {
  root.innerHTML = `
    <div class="page-header work"><h1>Settings</h1><p>Everything here belongs to ${c.esc(c.boot.account.username)}'s account on this computer.</p></div>
    ${GROUPS.map(([group, ids]) => `
      <section class="settings-group" aria-label="${group}">
        <h2>${group}</h2>
        <div class="settings-tiles">
          ${ids.map((id) => `
            <button type="button" class="settings-tile" data-settings="${id}">
              <strong>${PAGES[id].title}</strong>
              <span class="small muted">${PAGES[id].about}</span>
              <span class="settings-value">${c.esc(PAGES[id].value(c))}</span>
            </button>`).join('')}
        </div>
      </section>`).join('')}`;
  bindSettingsLinks(root, c);
}

/* ---------- You ---------- */

async function renderProfile(root, c) {
  const { api, esc } = c;
  const { account, profile: p, dayTracker, stats } = await api('/api/accounts');
  const locks = account.accounts.find((a) => a.isActive)?.hasPassword;
  root.innerHTML = `
    <div class="card hero-card">
      <div class="row" style="gap:14px">
        <div class="account-avatar-lg" aria-hidden="true">${esc(account.username.trim().charAt(0).toUpperCase() || 'L')}</div>
        <div>
          <h2 style="margin:0">${esc(account.username)}</h2>
          <div class="small muted">Learning since ${esc(account.startDate)} · ${esc(levelNow(c.boot).name)}</div>
        </div>
      </div>
      <div class="grid grid-4" style="margin-top:16px">
        <div class="kpi"><div class="kpi-label">Today</div><div class="kpi-val">Day ${esc(dayTracker.calendarDay)}</div><div class="kpi-sub">of ${esc(dayTracker.totalDays.toLocaleString())}</div></div>
        <div class="kpi"><div class="kpi-label">Ladder days done</div><div class="kpi-val" data-count>${esc(stats.completedDays)}</div></div>
        <div class="kpi"><div class="kpi-label">Attempts</div><div class="kpi-val" data-count>${esc(stats.attempts)}</div></div>
        <div class="kpi"><div class="kpi-label">Timed contests</div><div class="kpi-val" data-count>${esc(stats.contests)}</div></div>
      </div>
    </div>
    <div class="card">
      <h2>Details</h2>
      <form id="form-profile" class="stack">
        <div class="grid grid-2">
          <div><label for="pf-name">Name</label><input id="pf-name" type="text" maxlength="48" value="${esc(p.display_name)}" required></div>
          <div><label for="pf-tz">Time zone</label><input id="pf-tz" type="text" value="${esc(p.timezone)}" placeholder="Asia/Calcutta"></div>
          <div><label for="pf-cf">Codeforces handle (optional)</label><input id="pf-cf" type="text" value="${esc(p.cf_handle)}"></div>
        </div>
        <div><button type="submit" class="btn btn-accent">Save</button></div>
      </form>
    </div>
    <div class="card">
      <h2>Password</h2>
      <p class="small muted">Asked on the login screen. It locks that screen only: the files on this computer are not encrypted.</p>
      <form id="form-password" class="stack">
        <div class="grid grid-2">
          ${locks ? '<div><label for="pw-current">Current password</label><input id="pw-current" type="password" maxlength="128" autocomplete="current-password" required></div>' : ''}
          <div><label for="pw-new">New password</label><input id="pw-new" type="password" maxlength="128" autocomplete="new-password" required></div>
        </div>
        <div class="row">
          <button type="submit" class="btn">${locks ? 'Change password' : 'Set password'}</button>
          ${locks ? '<button type="button" class="btn" id="pw-remove">Remove password</button>' : ''}
        </div>
      </form>
    </div>`;
  root.querySelector('#form-profile').onsubmit = (e) => saveProfile(e, c, () => ({
    display_name: root.querySelector('#pf-name').value.trim() || 'Learner',
    timezone: root.querySelector('#pf-tz').value.trim() || 'UTC',
    cf_handle: root.querySelector('#pf-cf').value.trim()
  }));
  const setPassword = async (password, done) => {
    try {
      await api('/api/password', json('POST', { current: root.querySelector('#pw-current')?.value, password }));
      await c.refreshBootstrap();
      c.toast(done);
      await renderProfile(root, c);
    } catch (err) { c.toast(err.message, 'error'); }
  };
  root.querySelector('#form-password').onsubmit = (e) => {
    e.preventDefault();
    setPassword(root.querySelector('#pw-new').value, 'Password saved.');
  };
  const remove = root.querySelector('#pw-remove');
  if (remove) remove.onclick = () => setPassword('', 'Password removed.');
}

async function saveProfile(event, c, read) {
  event.preventDefault();
  try {
    await c.api('/api/profile', json('PATCH', read()));
    await c.refreshBootstrap();
    c.toast('Saved.');
  } catch (err) { c.toast(err.message, 'error'); }
}

function renderAccounts(root, c) {
  const { esc, api, toast, locked, boot } = c;
  const off = locked ? 'disabled' : '';
  root.innerHTML = `
    ${locked ? '<div class="alert alert-warn small">You can switch accounts again when your timed round ends.</div>' : ''}
    <div class="card">
      <h2>On this computer</h2>
      <div class="stack">
        ${boot.account.accounts.map((a) => `
          <div class="account-list-item ${a.isActive ? 'active' : ''}">
            <div class="row" style="gap:10px;min-width:0">
              <div class="account-avatar-sm" aria-hidden="true">${esc((a.username || 'L').charAt(0).toUpperCase())}</div>
              <div style="min-width:0"><strong>${esc(a.username)}</strong><div class="small muted">Learning since ${esc(a.startDate || (a.createdAt || '').slice(0, 10))}</div></div>
            </div>
            ${a.isActive ? '<span class="pill pill-ok">Active</span>' : `<button type="button" class="btn btn-sm btn-accent" data-switch-account="${esc(a.id)}" ${off}>Switch</button>`}
          </div>`).join('')}
      </div>
    </div>
    <details class="card settings-more" id="add-account">
      <summary>Add an account</summary>
      <form id="form-new-account" class="stack">
        <div class="grid grid-2">
          <div><label for="new-acc-name">Name</label><input id="new-acc-name" type="text" maxlength="48" required></div>
          <div><label for="new-acc-pass">Password</label><input id="new-acc-pass" type="password" maxlength="128" autocomplete="new-password" required></div>
        </div>
        <div><div class="field-label">Level</div>${levelPicker(boot.levels, 0, esc, 'new-level')}</div>
        <div><button type="submit" class="btn btn-accent" ${off}>Add and switch to it</button></div>
      </form>
    </details>`;
  root.querySelectorAll('[data-switch-account]').forEach((b) => {
    b.onclick = async () => {
      // A locked account is opened from the login screen, with its name filled in.
      const target = boot.account.accounts.find((a) => a.id === b.dataset.switchAccount);
      if (target.hasPassword) return signOut(target.username);
      try {
        await api(`/api/accounts/${encodeURIComponent(b.dataset.switchAccount)}/switch`, json('POST', {}));
        // A full reload, so nothing the last account opened or unlocked stays in this window.
        location.reload();
      } catch (err) { toast(err.message, 'error'); }
    };
  });
  root.querySelector('#form-new-account').onsubmit = async (e) => {
    e.preventDefault();
    const password = root.querySelector('#new-acc-pass').value;
    if (!password) return toast('Please enter a password.', 'error');
    try {
      await api('/api/accounts', json('POST', { username: root.querySelector('#new-acc-name').value.trim(), password, level: pickedLevel(root, 'new-level') }));
      location.reload();
    } catch (err) { toast(err.message, 'error'); }
  };
}

/* ---------- Learning ---------- */

function renderLevel(root, c) {
  const { esc, api, toast, navigate, state, boot, locked } = c;
  const p = boot.profile;
  const current = levelNow(boot);
  const fresh = !p.setup_completed;
  root.innerHTML = `
    <div class="card">
      <h2>${fresh ? 'Choose where you start' : 'Your level'}</h2>
      <p class="small muted">${fresh ? 'Pick the step that fits you today. You can change it at any time.' : `You are on Day ${esc(boot.dayTracker.calendarDay)}. A new level moves you to the first open day of that step. Finished days and results stay.`}</p>
      <form id="form-level" class="stack">
        ${levelPicker(boot.levels, current.phase, esc)}
        <div><button type="submit" class="btn btn-accent" ${locked ? 'disabled' : ''}>${fresh ? 'Start here' : 'Change level'}</button></div>
      </form>
    </div>
    <details class="card settings-more" id="level-test" ${state.placementSession ? 'open' : ''}>
      <summary>Not sure? Take the level test</summary>
      <p class="small muted">Up to three rounds of two unseen problems with tags hidden. Two solved moves the rating band up 200, none solved moves it down 200. A problem you know already is replaced.</p>
      <div class="row" style="align-items:flex-end">
        <div style="width:220px"><label for="pl-start-rating">Your rating, if you know it</label><input id="pl-start-rating" type="number" min="800" max="2400" step="100" placeholder="800"></div>
        <button type="button" class="btn btn-accent" id="btn-start-placement" ${locked ? 'disabled' : ''}>Start the test</button>
      </div>
      <div id="placement-area" style="margin-top:14px"></div>
    </details>
    <details class="card settings-more" id="level-fine">
      <summary>Fine tuning: stage and rating band</summary>
      <p class="small muted">Your level sets both. Change them only if practice feels too easy or too hard. Your Ladder day stays the same. Current status: ${esc(c.placementStatus(p.placement_status))}.</p>
      <form id="form-manual-place" class="stack">
        <div class="grid grid-2">
          <div><label for="mp-stage">Stage</label>
            <select id="mp-stage">${boot.stages.map((s) => `<option value="${s.id}" ${(p.stage_override || p.starting_stage) === s.id ? 'selected' : ''}>Stage ${s.id} · ${esc(s.name)} (${esc(s.practiceBand)})</option>`).join('')}</select>
          </div>
          <div><label for="mp-band">Practice rating band</label><input id="mp-band" type="number" min="800" max="2600" step="100" value="${esc(p.practice_band)}"></div>
        </div>
        <div><button type="submit" class="btn" ${locked ? 'disabled' : ''}>Save stage and band</button></div>
      </form>
    </details>`;

  root.querySelector('#form-level').onsubmit = async (e) => {
    e.preventDefault();
    const level = pickedLevel(root);
    if (!fresh && level === current.phase) return toast('That is already your level.');
    try {
      const { dayTracker } = await api('/api/setup/level', json('POST', { level }));
      Object.assign(state.ladder, { phase: null, week: null });
      toast(`You are on Day ${dayTracker.calendarDay} now.`);
      navigate('today');
    } catch (err) { toast(err.message, 'error'); }
  };
  root.querySelector('#form-manual-place').onsubmit = async (e) => {
    e.preventDefault();
    try {
      await api('/api/placement/manual', json('POST', { startingStage: root.querySelector('#mp-stage').value, practiceBand: Number(root.querySelector('#mp-band').value) }));
      await c.refreshBootstrap();
      toast('Stage and band saved.');
    } catch (err) { toast(err.message, 'error'); }
  };
  root.querySelector('#btn-start-placement').onclick = async () => {
    const rating = root.querySelector('#pl-start-rating').value;
    try {
      state.placementSession = await api('/api/placement/start', json('POST', { currentRating: rating ? Number(rating) : null }));
      c.renderPlacementArea(root.querySelector('#placement-area'));
    } catch (err) { toast(err.message, 'error'); }
  };
  if (state.placementSession) c.renderPlacementArea(root.querySelector('#placement-area'));
}

function renderPlan(root, c) {
  const { esc, boot: { profile: p } } = c;
  root.innerHTML = `
    <div class="card">
      <form id="form-plan" class="stack">
        <div class="grid grid-2">
          <div><label for="pf-min">Minutes on a weekday</label><input id="pf-min" type="number" min="15" max="360" value="${esc(p.weekday_minutes)}"></div>
          <div><label for="pf-ac-target">AtCoder rating goal</label><input id="pf-ac-target" type="number" min="400" max="3600" step="100" value="${esc(p.atcoder_target)}"></div>
          <div><label for="pf-lang">Language</label><input id="pf-lang" type="text" value="${esc(p.language)}"></div>
          <div><label for="pf-ed">Editor you use outside Summit</label><input id="pf-ed" type="text" value="${esc(p.editor)}"></div>
        </div>
        <div><button type="submit" class="btn btn-accent">Save</button></div>
      </form>
    </div>`;
  root.querySelector('#form-plan').onsubmit = (e) => saveProfile(e, c, () => ({
    weekday_minutes: Number(root.querySelector('#pf-min').value || 90),
    atcoder_target: Number(root.querySelector('#pf-ac-target').value || 2400),
    language: root.querySelector('#pf-lang').value.trim() || 'C++20',
    editor: root.querySelector('#pf-ed').value.trim() || 'External Editor'
  }));
}

async function renderTranslation(root, c) {
  const { esc, api, toast, boot, refreshBootstrap } = c;
  let now = await api('/api/translation');
  const chosen = boot.statementLanguage?.code || '';
  root.innerHTML = `
    <div class="card">
      <form id="form-translation" class="stack">
        <div><label for="tr-language">Show problem statements in</label>
          <select id="tr-language">
            <option value="">English</option>
            ${now.languages.map((l) => `<option value="${esc(l.code)}" ${l.code === chosen ? 'selected' : ''}>${esc(l.name)}${l.nativeName === l.name ? '' : ` · ${esc(l.nativeName)}`}</option>`).join('')}
          </select>
        </div>
        <p class="small muted" id="tr-state" role="status" style="margin:0"></p>
        <div><button type="submit" class="btn btn-accent">Save</button></div>
      </form>
    </div>
    <p class="small muted">Every statement written in another language is shown in this one. The first statement in a new language downloads its translator from Mozilla once (about 15 to 50 MB).</p>
    <p class="small muted">A computer does the translation, so a sentence can be wrong. Formulas, numbers, code and samples stay exactly as they are, and every problem has a button for the original text.</p>`;
  const select = root.querySelector('#tr-language');
  const button = root.querySelector('button[type="submit"]');
  const describe = () => {
    const l = now.languages.find((x) => x.code === select.value);
    const job = now.download?.language === select.value ? now.download : null;
    button.disabled = Boolean(job && !job.error);
    root.querySelector('#tr-state').textContent = !l ? 'Statements in other languages are translated to English.'
      : job?.error ? job.error
        : job ? `Downloading ${l.name}: ${Math.floor(job.done / 1e6)} of ${Math.ceil(job.total / 1e6)} MB`
          : l.installed ? `${l.name} is on this computer and works without internet.`
            : `Summit downloads ${l.name} once from Mozilla (about ${l.mb} MB). After that it works without internet.`;
  };
  const follow = async () => {
    while (now.download && !now.download.error && root.isConnected) {
      describe();
      await new Promise((done) => setTimeout(done, 500));
      now = await api('/api/translation');
    }
    describe();
  };
  select.onchange = describe;
  root.querySelector('#form-translation').onsubmit = async (e) => {
    e.preventDefault();
    try {
      now = await api('/api/translation', json('POST', { language: select.value }));
      await refreshBootstrap();
      if (!now.download) toast('Saved.');
      await follow();
    } catch (err) { toast(err.message, 'error'); }
  };
  await follow();
}

function renderCompiler(root, { api, toast, navigate, bindCommonLinks, refreshBootstrap }) {
  root.innerHTML = `
    <div class="card">
      <p class="small">Write a C++20 program that reads <code>n</code> and then <code>n</code> numbers, and prints their sum. Run it with a file as input: <code>Sum.exe &lt; input.txt</code> in cmd, or <code>Get-Content input.txt | .\\Sum.exe</code> in PowerShell. Enter your three outputs.</p>
      <form id="form-setup-check" class="stack">
        <div class="grid grid-3">
          <div><label for="sc-1">Output for [3, -2, 9]</label><input id="sc-1" type="text"></div>
          <div><label for="sc-2">Output for no numbers (n = 0)</label><input id="sc-2" type="text"></div>
          <div><label for="sc-3">Output for [2000000000, 2000000000]</label><input id="sc-3" type="text"></div>
        </div>
        <div class="stack" style="gap:6px">
          <label class="row" style="margin:0"><input id="sc-redir" type="checkbox" style="width:auto"> The input came from a file</label>
          <label class="row" style="margin:0"><input id="sc-idx" type="checkbox" style="width:auto"> I know that indexes start at 0</label>
          <label class="row" style="margin:0"><input id="sc-ovf" type="checkbox" style="width:auto"> I know why a 32-bit integer overflows on the third input</label>
        </div>
        <div class="row">
          <button type="submit" class="btn btn-accent">Check</button>
          <button type="button" class="btn" id="btn-setup-blocked">I am stuck: open the compiler lesson</button>
        </div>
      </form>
      <div id="setup-check-result"></div>
    </div>`;
  root.querySelector('#form-setup-check').onsubmit = async (e) => {
    e.preventDefault();
    const box = root.querySelector('#setup-check-result');
    try {
      const { passed } = await api('/api/setup/check', json('POST', {
        sum10: root.querySelector('#sc-1').value,
        sumEmpty: root.querySelector('#sc-2').value,
        sumOverflow: root.querySelector('#sc-3').value,
        redirectOk: root.querySelector('#sc-redir').checked,
        indexingZeroBased: root.querySelector('#sc-idx').checked,
        overflow32Detected: root.querySelector('#sc-ovf').checked
      }));
      if (passed) await api('/api/setup/complete', json('POST', {}));
      box.innerHTML = passed
        ? '<div class="alert alert-ok"><strong>All correct.</strong> Your compiler is ready. <button type="button" class="btn btn-sm btn-accent" data-go="today">Go to Today</button></div>'
        : '<div class="alert alert-warn"><strong>Not yet.</strong> Lesson A01 goes through it step by step. <button type="button" class="btn btn-sm btn-accent" data-open-lesson="A01">Open A01</button></div>';
      bindCommonLinks(box);
      await refreshBootstrap();
    } catch (err) { toast(err.message, 'error'); }
  };
  root.querySelector('#btn-setup-blocked').onclick = async () => {
    await api('/api/setup/check', json('POST', { sum10: '', redirectOk: false }));
    navigate('lesson', { lessonId: 'A01' });
  };
}

async function renderBooks(root, { api, esc, locked, statePanel, navigate }) {
  if (locked) {
    root.innerHTML = statePanel('locked', 'Learn is locked during your timed round', 'It comes back when the round ends.');
    return;
  }
  const [ov, books] = await Promise.all([api('/api/learn/overview'), api('/api/learn/books')]);
  const missing = books.books.filter((b) => !b.available);
  root.innerHTML = `
    <div class="card" id="settings-learn-card">
      <h2>Learn library</h2>
      <p id="settings-learn-meta">${ov.available
        ? `<strong>${esc(ov.counts?.articles || 0)}</strong> articles and <strong>${esc(ov.counts?.sections || 0)}</strong> sections, built ${esc(ov.builtAt ? new Date(ov.builtAt).toLocaleString() : 'at an unknown time')}.`
        : 'The Learn library is not installed on this computer.'}</p>
    </div>
    <div class="card">
      <h2>Your books</h2>
      <p><strong>${esc(books.foundCount)} of ${esc(books.totalCount)}</strong> books found in this folder:</p>
      <p><code>${esc(books.booksDir || 'Not configured')}</code></p>
      <button type="button" class="btn" id="btn-learn-books-recheck">Look again</button>
    </div>
    ${missing.length ? `<details class="card settings-more"><summary>Books not found (${missing.length})</summary><ul class="small">${missing.map((b) => `<li>${esc(b.code)} · ${esc(b.title)}</li>`).join('')}</ul></details>` : ''}`;
  root.querySelector('#btn-learn-books-recheck').onclick = () => navigate('settings', { settingsPage: 'books' });
}

/* ---------- App ---------- */

function renderDisplay(root, c) {
  const p = c.boot.profile;
  root.innerHTML = `
    <div class="card">
      <form id="form-display" class="stack">
        <div><label for="set-scale">Text size: <span id="set-scale-value">${p.text_scale}%</span></label><input id="set-scale" type="range" min="90" max="140" step="5" value="${p.text_scale}"></div>
        <label class="row" style="margin:0"><input id="set-motion" type="checkbox" style="width:auto" ${p.reduced_motion ? 'checked' : ''}> Reduce motion</label>
        <div><button type="submit" class="btn btn-accent" id="btn-save-a11y">Save</button></div>
      </form>
    </div>`;
  const scale = root.querySelector('#set-scale');
  scale.oninput = () => { root.querySelector('#set-scale-value').textContent = `${scale.value}%`; };
  root.querySelector('#form-display').onsubmit = (e) => saveProfile(e, c, () => ({
    text_scale: Number(scale.value), reduced_motion: root.querySelector('#set-motion').checked
  }));
}

function renderAbout(root, { esc, boot }) {
  root.innerHTML = `
    <div class="card">
      <h2>Summit ${esc(boot.version)}</h2>
      <p>A competitive programming coach that works without the internet. The library holds ${esc(boot.inventory.fullLibraryProblems.toLocaleString())} problems.</p>
      <div class="field-label">Your progress is stored here</div>
      <p><code>${esc(boot.dataDir)}</code></p>
    </div>`;
}

/* ---------- Your data ---------- */

function renderBackup(root, { api, toast, locked, statePanel }) {
  if (locked) {
    root.innerHTML = statePanel('locked', 'Backups are locked during your timed round', 'They hold your notes. They come back when the round ends.');
    return;
  }
  root.innerHTML = `
    <div class="grid grid-2">
      <div class="card"><h2>Full backup</h2><p class="small muted">One JSON file with everything. Restore reads this file.</p><button type="button" class="btn btn-accent" id="btn-export-json">Save backup</button></div>
      <div class="card"><h2>Notebook</h2><p class="small muted">Your notes and attempts as Markdown, to read or print.</p><a class="btn" href="/api/backup/markdown" download="summit-notebook.md">Save notebook</a></div>
    </div>`;
  root.querySelector('#btn-export-json').onclick = async () => {
    try {
      const backup = await api('/api/backup/export');
      const a = document.createElement('a');
      a.href = URL.createObjectURL(new Blob([JSON.stringify(backup, null, 2)], { type: 'application/json' }));
      a.download = `summit-backup-${new Date().toISOString().slice(0, 10)}.json`;
      a.click();
      toast('Backup saved.');
    } catch (err) { toast(err.message, 'error'); }
  };
}

function renderRestore(root, { api, esc, state, locked, refreshBootstrap }) {
  const off = locked ? 'disabled' : '';
  root.innerHTML = `
    <div class="card">
      <div class="stack">
        <div><label for="restore-file">Backup file</label><input id="restore-file" type="file" accept=".json,application/json" ${off}></div>
        <details class="settings-more"><summary>Paste the backup as text instead</summary><textarea id="restore-json" aria-label="Backup text" placeholder='{"schema": "summit.backup.2", ...}' ${off}></textarea></details>
        <div class="row">
          <button type="button" class="btn" id="btn-preview-restore" ${off}>Check the backup</button>
          <button type="button" class="btn btn-danger" id="btn-apply-restore" disabled>Restore it</button>
        </div>
      </div>
      <p class="small muted">Restoring replaces this account's progress. Summit saves a copy of the current progress first.</p>
      <div id="restore-output"></div>
    </div>`;
  const text = root.querySelector('#restore-json');
  const apply = root.querySelector('#btn-apply-restore');
  const out = root.querySelector('#restore-output');
  // Only the exact text that was checked can be restored.
  const forget = () => { state.previewedRestorePayload = null; apply.disabled = true; };
  text.oninput = forget;
  root.querySelector('#restore-file').onchange = async (e) => {
    forget();
    if (e.target.files[0]) text.value = await e.target.files[0].text();
  };
  root.querySelector('#btn-preview-restore').onclick = async () => {
    const raw = text.value;
    forget();
    try {
      const r = await api('/api/backup/preview', json('POST', { payload: raw }));
      if (!r.valid) {
        out.innerHTML = `<div class="alert alert-danger small"><strong>This is not a usable backup.</strong> ${esc(r.error)} Nothing was changed.</div>`;
        return;
      }
      state.previewedRestorePayload = raw;
      apply.disabled = false;
      out.innerHTML = `<div class="alert alert-info small"><strong>${esc(r.incomingProfileName)}</strong>, saved ${esc(r.exportedAt)}: ${r.incomingCounts.attempts} attempts (now ${r.currentCounts.attempts}), ${r.incomingCounts.reviews} reviews, ${r.incomingCounts.contests} contests.</div>`;
    } catch (err) { out.innerHTML = `<div class="alert alert-danger small">${esc(err.message)}</div>`; }
  };
  apply.onclick = async () => {
    if (!state.previewedRestorePayload) return;
    try {
      const r = await api('/api/backup/restore', json('POST', { payload: state.previewedRestorePayload }));
      forget();
      out.innerHTML = `<div class="alert alert-ok small"><strong>Restored.</strong> Your earlier progress is saved in <code>${esc(r.recoveryFile)}</code>.</div>`;
      await refreshBootstrap();
    } catch (err) { out.innerHTML = `<div class="alert alert-danger small"><strong>Not restored.</strong> ${esc(err.message)}</div>`; }
  };
}

function renderImport(root, { api, esc, state }) {
  root.innerHTML = `
    <details class="card settings-more" open>
      <summary>Results from online judges</summary>
      <p class="small muted">Paste a JSON list with <code>problemId</code>, <code>externalSubmissionId</code> and <code>verdict</code>. Repeats are skipped. Imported results count as covered, not as fresh solves.</p>
      <textarea id="judge-import-json" aria-label="Judge results" placeholder='[{"problemId":"CSES:1068","externalSubmissionId":"12345","verdict":"AC"}]'></textarea>
      <button type="button" class="btn btn-accent" id="btn-judge-import" style="margin-top:8px">Import</button>
      <div id="judge-import-out"></div>
    </details>
    <details class="card settings-more">
      <summary>Progress from Summit 1</summary>
      <p class="small muted">Paste the export of the first Summit, or a simple list of solved problems. Notes and review dates are kept.</p>
      <textarea id="legacy-import-json" aria-label="Summit 1 export" placeholder='{"version":1,"log":{"s1068":{"solved":true,"notes":"..."}}}'></textarea>
      <div class="row" style="margin-top:8px">
        <button type="button" class="btn" id="btn-legacy-preview">Check it</button>
        <button type="button" class="btn btn-accent" id="btn-legacy-import" disabled>Import</button>
      </div>
      <div id="legacy-import-out"></div>
    </details>`;
  const alertBox = (kind, html) => `<div class="alert alert-${kind} small">${html}</div>`;
  const judgeOut = root.querySelector('#judge-import-out');
  root.querySelector('#btn-judge-import').onclick = async () => {
    try {
      const records = JSON.parse(root.querySelector('#judge-import-json').value);
      const r = await api('/api/imports/judge', json('POST', { records }));
      judgeOut.innerHTML = alertBox('ok', `Added ${r.inserted}, skipped ${r.duplicatesSkipped} repeats and ${r.unknownSkipped} unknown problems.`);
    } catch (err) { judgeOut.innerHTML = alertBox('danger', esc(err.message)); }
  };

  const text = root.querySelector('#legacy-import-json');
  const apply = root.querySelector('#btn-legacy-import');
  const out = root.querySelector('#legacy-import-out');
  const forget = () => { state.previewedLegacyPayload = null; apply.disabled = true; };
  text.oninput = forget;
  root.querySelector('#btn-legacy-preview').onclick = async () => {
    const raw = text.value;
    forget();
    try {
      const r = await api('/api/imports/legacy/preview', json('POST', { payload: raw }));
      if (!r.valid) { out.innerHTML = alertBox('danger', `<strong>Unknown format.</strong> ${esc(r.error)}`); return; }
      state.previewedLegacyPayload = raw;
      apply.disabled = false;
      out.innerHTML = alertBox('info', `<strong>${esc(r.format)}</strong>: ${r.summary.solvesCount} solves, ${r.summary.notesCount} notes, ${r.summary.dueReviewsCount} reviews, ${r.summary.unknownCount} unknown problems.${r.unsupportedFields.length ? ` Kept in the archive only: ${esc(r.unsupportedFields.join(', '))}.` : ''}`);
    } catch (err) { out.innerHTML = alertBox('danger', esc(err.message)); }
  };
  apply.onclick = async () => {
    if (!state.previewedLegacyPayload) return;
    try {
      const r = await api('/api/imports/legacy', json('POST', { payload: state.previewedLegacyPayload }));
      forget();
      out.innerHTML = alertBox('ok', `Imported ${r.importedSolves} solves, ${r.importedNotes} notes and ${r.importedDueReviews} reviews. Your earlier progress and the original export are saved.`);
    } catch (err) { out.innerHTML = alertBox('danger', esc(err.message)); }
  };
}

function renderReset(root, { esc, boot, locked, openReset }) {
  root.innerHTML = `
    <div class="account-action-card danger-zone">
      <div>
        <h2 style="margin:0 0 6px">Start again from Day 1</h2>
        <p class="small" style="margin:0">Clears the Ladder days, attempts, reviews, contests and lessons of <strong>${esc(boot.account.username)}</strong>. Summit saves a recovery copy first. Other accounts are not touched.</p>
      </div>
      <div><button type="button" class="btn btn-danger" id="btn-open-reset-modal" ${locked ? 'disabled' : ''}>Reset progress</button></div>
    </div>`;
  root.querySelector('#btn-open-reset-modal').onclick = () => openReset(boot.account.username);
}

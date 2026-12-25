/* Opening screen: the logo first, then log in. The markup, the logo and the background film
   live in index.html, so they paint before any script runs. */

import { levelPicker, pickedLevel } from './levels.js';

const root = document.documentElement;

const INTRO_MS = 2700;
/* The remembered name. Empty means "do not remember"; missing means nothing chosen yet. */
const NAME_KEY = 'summit-user';
/* A name handed over by "Switch" in Settings, for an account that has a password. */
const HANDOVER_KEY = 'summit-login-name';

const film = document.getElementById('fx-open-film');
const still = () => root.classList.contains('reduced-motion') || matchMedia('(prefers-reduced-motion: reduce)').matches;

// With motion off the film stays on its poster frame.
if (!root.classList.contains('fx-entered') && !still()) {
  film.src = '/media/opening.mp4';
  film.play().catch(() => {});
}

const dayNumber = (from, to) => Math.max(1, Math.round((Date.parse(to) - Date.parse(from)) / 86400000) + 1);

const ladderDay = (a, today) => (a.dayAnchor ? a.dayAnchor.day - 1 + dayNumber(a.dayAnchor.date, today) : dayNumber(a.startDate, today));

const icon = (paths) => `<svg viewBox="0 0 24 24" aria-hidden="true">${paths}</svg>`;
const EYE = '<path d="M2.5 12S6 5.5 12 5.5 21.5 12 21.5 12 18 18.5 12 18.5 2.5 12 2.5 12Z"/><circle cx="12" cy="12" r="3"/>';
const USER_ICON = icon('<circle cx="12" cy="8" r="4.2"/><path d="M4.5 20.5c.8-4 3.8-6.2 7.5-6.2s6.7 2.2 7.5 6.2"/>');

const userField = (value, list = '') => `
  <div class="fx-field">
    <input id="fx-open-user" type="text" maxlength="48" autocomplete="off" placeholder="User Name" aria-label="User Name" value="${value}" ${list} required>
    <span class="fx-field-ico" aria-hidden="true">${USER_ICON}</span>
  </div>`;

const passwordField = (placeholder, autocomplete) => `
  <div class="fx-field">
    <input id="fx-open-pass" type="password" maxlength="128" autocomplete="${autocomplete}" placeholder="${placeholder}" aria-label="${placeholder}" required>
    <button type="button" class="fx-field-ico" id="fx-open-eye" aria-label="Show password" aria-pressed="false">${icon(`${EYE}<path class="fx-eye-slash" d="M4 3.5 20 20.5"/>`)}</button>
  </div>`;

function loginHtml({ account, contestActive, dayTracker }, name, remember, esc) {
  const names = account.accounts.map((a) => `<option value="${esc(a.username)}">${a.startDate && dayTracker ? `Day ${ladderDay(a, dayTracker.todayDate)}` : ''}</option>`).join('');
  return `
    <h1 class="fx-open-title">Login</h1>
    <p class="fx-open-sub">Welcome back</p>
    <form id="fx-open-form">
      ${userField(esc(name), 'list="fx-open-names"')}
      ${passwordField('Password', 'current-password')}
      <p class="fx-open-note small" id="fx-open-note" hidden></p>
      <label class="fx-remember"><input type="checkbox" id="fx-open-remember" ${remember ? 'checked' : ''}> Remember me</label>
      <button type="submit" class="fx-open-submit">Login</button>
    </form>
    <datalist id="fx-open-names">${names}</datalist>
    <p class="fx-open-alt">Don't have an account? <button type="button" class="fx-open-link" id="fx-open-add" ${contestActive ? 'disabled' : ''}>Signup</button></p>
    ${contestActive ? '<p class="small muted">A timed round is running, so other accounts are locked until it ends.</p>' : ''}`;
}

function signupHtml(first, levels, esc) {
  return `
    <h1 class="fx-open-title">Signup</h1>
    <p class="fx-open-sub">${first ? 'Create your account' : 'Add an account'}. It is saved on this computer only.</p>
    <form id="fx-open-form">
      <div class="fx-field-row">
        ${userField('')}
        ${passwordField('Password', 'new-password')}
      </div>
      <div class="field-label">Where are you today?</div>
      ${levelPicker(levels, 0, esc)}
      <button type="submit" class="fx-open-submit">Signup</button>
    </form>
    ${first ? '' : '<p class="fx-open-alt">Already have an account? <button type="button" class="fx-open-link" id="fx-open-back">Login</button></p>'}`;
}

/** Shows the login step and resolves once the chosen account is the active one. */
export function chooseAccount({ boot, api, esc }) {
  const screen = document.getElementById('fx-opening');
  const panel = document.getElementById('fx-open-panel');
  const stillFrame = still();
  let first;

  return new Promise((resolve) => {
    // The logo has the screen to itself first. A key or click goes straight to the login.
    const ready = () => {
      if (screen.classList.contains('fx-open-ready')) return;
      screen.classList.add('fx-open-ready');
      panel.querySelector(first)?.focus({ preventScroll: true });
    };
    const skip = (e) => {
      if (screen.classList.contains('fx-open-ready')) return;
      e.preventDefault();
      screen.classList.add('fx-open-skip');
      ready();
    };
    screen.addEventListener('pointerdown', skip);
    addEventListener('keydown', skip);
    setTimeout(ready, stillFrame ? 0 : Math.max(0, INTRO_MS - performance.now()));

    const field = (id) => panel.querySelector(id);
    const fail = (err) => {
      panel.querySelectorAll('button').forEach((b) => { b.disabled = b.dataset.locked === '1'; });
      field('.fx-open-error').textContent = err.message;
      if (/password/i.test(err.message)) field('#fx-open-pass')?.select();
    };
    const run = async (work) => {
      panel.querySelectorAll('button').forEach((b) => { b.dataset.locked = b.disabled ? '1' : ''; b.disabled = true; });
      field('.fx-open-error').textContent = '';
      try { await work(); removeEventListener('keydown', skip); resolve(); } catch (err) { fail(err); }
    };
    const show = (html, focus) => {
      panel.innerHTML = `${html}<p class="fx-open-error small" role="alert"></p>`;
      first = focus;
      const eye = field('#fx-open-eye');
      eye.onclick = () => {
        const shown = eye.getAttribute('aria-pressed') !== 'true';
        eye.setAttribute('aria-pressed', String(shown));
        field('#fx-open-pass').type = shown ? 'text' : 'password';
      };
      if (screen.classList.contains('fx-open-ready')) field(focus)?.focus({ preventScroll: true });
    };
    const post = (url, body) => api(url, { method: 'POST', body: JSON.stringify(body) });
    const showSignup = (isFirst) => {
      show(signupHtml(isFirst, boot.levels, esc), '#fx-open-user');
      field('#fx-open-form').onsubmit = (e) => {
        e.preventDefault();
        const username = field('#fx-open-user').value.trim();
        const password = field('#fx-open-pass').value;
        if (!password) {
          field('.fx-open-error').textContent = 'Please enter a password.';
          field('#fx-open-pass').focus();
          return;
        }
        run(async () => {
          await post('/api/accounts', { username, password, level: pickedLevel(panel), claimDefault: isFirst });
          if (localStorage.getItem(NAME_KEY)) localStorage.setItem(NAME_KEY, username);
        });
      };
      const back = field('#fx-open-back');
      if (back) back.onclick = showLogin;
    };
    const showLogin = () => {
      const { accounts } = boot.account;
      const saved = localStorage.getItem(NAME_KEY);
      const findAccount = (name) => accounts.find((a) => a.username.toLowerCase() === String(name).trim().toLowerCase());
      const handed = sessionStorage.getItem(HANDOVER_KEY);
      const name = [handed, saved].find((n) => n && findAccount(n)) ?? '';
      const remember = Boolean(saved && findAccount(saved));
      show(loginHtml(boot, name, remember, esc), name ? '#fx-open-pass' : '#fx-open-user');
      const userEl = field('#fx-open-user');
      const passEl = field('#fx-open-pass');
      const noteEl = field('#fx-open-note');
      const submitEl = field('.fx-open-submit');
      const syncPasswordPrompt = () => {
        const acc = findAccount(userEl.value);
        const needsSetup = Boolean(acc && !acc.hasPassword);
        noteEl.hidden = !needsSetup;
        noteEl.textContent = needsSetup ? 'This account has no password yet. Enter a new password to lock it and sign in.' : '';
        passEl.placeholder = needsSetup ? 'Create a password' : 'Password';
        passEl.setAttribute('aria-label', passEl.placeholder);
        passEl.autocomplete = needsSetup ? 'new-password' : 'current-password';
        submitEl.textContent = needsSetup ? 'Set Password & Login' : 'Login';
      };
      userEl.addEventListener('input', syncPasswordPrompt);
      syncPasswordPrompt();
      field('#fx-open-form').onsubmit = (e) => {
        e.preventDefault();
        const typed = userEl.value.trim();
        const password = passEl.value;
        if (!password) {
          field('.fx-open-error').textContent = 'Please enter a password.';
          passEl.focus();
          return;
        }
        const acc = findAccount(typed);
        const needsSetup = Boolean(acc && !acc.hasPassword);
        run(async () => {
          if (needsSetup) {
            await post('/api/accounts/login', { username: typed, password: '' });
            await post('/api/password', { current: '', password });
          } else {
            await post('/api/accounts/login', { username: typed, password });
          }
          localStorage.setItem(NAME_KEY, field('#fx-open-remember').checked ? typed : '');
          sessionStorage.removeItem(HANDOVER_KEY);
        });
      };
      field('#fx-open-add').onclick = () => showSignup(false);
    };
    if (boot.account.accountCreated || boot.contestActive) showLogin();
    else showSignup(true);
  });
}

/** Reveals the app under the opening screen. */
export function leaveOpening() {
  if (root.classList.contains('fx-entered')) return;
  sessionStorage.setItem('summit-entered', '1');
  root.classList.add('fx-entered', 'fx-leaving');
  setTimeout(() => {
    root.classList.remove('fx-leaving');
    // Free the decoder: the film is not seen again until the next sign-out reloads the window.
    film.pause();
    film.removeAttribute('src');
    film.load();
  }, 700);
}

/** Back to the opening screen, to log in again. A name can be filled in ahead. */
export function signOut(name = '') {
  if (name) sessionStorage.setItem(HANDOVER_KEY, name);
  sessionStorage.removeItem('summit-entered');
  location.reload();
}

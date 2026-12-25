// The Summit window. Summit.exe starts the local server, then this program with SUMMIT_URL set.
// It runs in its own process with its own engine. No installed browser is used.
const { app, BrowserWindow, ipcMain, Menu, nativeTheme, screen, shell } = require('electron');
const { spawn } = require('node:child_process');
const { mkdirSync, readFileSync, writeFileSync } = require('node:fs');
const path = require('node:path');
const { judgeSession, siteOf, readStatement } = require('./judge-page.js');

const { SUMMIT_URL, SUMMIT_HOME, SUMMIT_EXE } = process.env;
if (!SUMMIT_URL || !SUMMIT_HOME) process.exit(1);

app.setPath('userData', path.join(SUMMIT_HOME, 'Window'));
app.setAppUserModelId('Summit.App');
app.commandLine.appendSwitch('disable-background-networking');
app.commandLine.appendSwitch('disable-component-update');
nativeTheme.themeSource = 'dark';
Menu.setApplicationMenu(null);

const LOOK = {
  backgroundColor: '#05080f',
  autoHideMenuBar: true,
  webPreferences: { preload: path.join(__dirname, 'preload.js'), spellcheck: false, sandbox: true, contextIsolation: true, nodeIntegration: false }
};
const boundsFile = path.join(SUMMIT_HOME, 'window.json');
let win = null;

function savedBounds() {
  try {
    const { x, y, width, height, maximized } = JSON.parse(readFileSync(boundsFile, 'utf8'));
    const area = screen.getDisplayMatching({ x, y, width, height }).workArea;
    const visible = x < area.x + area.width - 80 && x + width > area.x + 80 && y >= area.y - 8 && y < area.y + area.height - 80;
    return visible ? { bounds: { x, y, width, height }, maximized } : {};
  } catch {
    return {};
  }
}

function openWindow() {
  const { bounds, maximized } = savedBounds();
  win = new BrowserWindow({ width: 1366, height: 860, minWidth: 480, minHeight: 480, ...bounds, ...LOOK, title: 'Summit', show: false });
  if (SUMMIT_EXE) {
    // Pinning the running window to the taskbar must pin Summit.exe, which also starts the server.
    win.setAppDetails({ appId: 'Summit.App', appIconPath: SUMMIT_EXE, relaunchCommand: `"${SUMMIT_EXE}"`, relaunchDisplayName: 'Summit' });
  }
  win.once('ready-to-show', () => { if (maximized) win.maximize(); win.show(); });
  win.on('close', () => {
    try { writeFileSync(boundsFile, JSON.stringify({ ...win.getNormalBounds(), maximized: win.isMaximized() })); } catch { /* the default size is fine */ }
  });
  win.on('closed', () => app.quit());
  win.on('app-command', (_e, cmd) => {
    const nav = win.webContents.navigationHistory || win.webContents;
    if (cmd === 'browser-backward' && nav.canGoBack()) nav.goBack();
    else if (cmd === 'browser-forward' && nav.canGoForward()) nav.goForward();
  });
  win.loadURL(SUMMIT_URL);
}

function onKey(event, input, contents) {
  if (input.type !== 'keyDown') return;
  const window = BrowserWindow.fromWebContents(contents);
  const zoom = { '+': 0.5, '=': 0.5, '-': -0.5 }[input.key];
  if (input.key === 'F11') window?.setFullScreen(!window.isFullScreen());
  else if (input.key === 'F5') contents.reload();
  else if (input.control && !input.alt && zoom) contents.setZoomLevel(Math.max(-3, Math.min(4, contents.getZoomLevel() + zoom)));
  else if (input.control && !input.alt && input.key === '0') contents.setZoomLevel(0);
  else return;
  event.preventDefault();
}

function onRightClick(contents, { isEditable, selectionText, editFlags }) {
  if (!isEditable && !selectionText.trim()) return;
  Menu.buildFromTemplate([
    ...(isEditable ? [{ role: 'undo' }, { role: 'redo' }, { type: 'separator' }, { role: 'cut', enabled: editFlags.canCut }] : []),
    { role: 'copy', enabled: editFlags.canCopy },
    ...(isEditable ? [{ role: 'paste', enabled: editFlags.canPaste }, { type: 'separator' }, { role: 'selectAll' }] : [])
  ]).popup({ window: BrowserWindow.fromWebContents(contents) ?? undefined });
}

const isLocal = (url) => { try { return new URL(url).origin === new URL(SUMMIT_URL).origin; } catch { return false; } };
const openOutside = (url) => { if (/^https?:\/\//i.test(url)) shell.openExternal(url); };

/** The judge's own page in a Summit window, for a sign-in or a "are you human" check. Statements are read with the same sign-in. */
function openJudgePage(url) {
  const { preload, ...webPreferences } = LOOK.webPreferences;
  const page = new BrowserWindow({ ...LOOK, width: 1100, height: 860, parent: win, webPreferences: { ...webPreferences, session: judgeSession() } });
  page.loadURL(url).catch(() => {});
}

/** A normal terminal window that starts in the student's own folder. It stays open when Summit closes. */
function openTerminal() {
  const folder = path.join(app.getPath('documents'), 'Summit');
  mkdirSync(folder, { recursive: true });
  // "start" gives PowerShell its own window. RemoteSigned lets tools installed with npm run.
  const start = spawn('cmd.exe', ['/d', '/c', 'start', 'powershell.exe', '-NoLogo', '-ExecutionPolicy', 'RemoteSigned'], { cwd: folder, stdio: 'ignore', windowsHide: true });
  return new Promise((resolve, reject) => {
    start.once('error', reject);
    start.once('exit', (code) => (code ? reject(new Error(`Windows answered with code ${code}`)) : resolve(folder)));
  });
}

ipcMain.handle('read-statement', (event, url) => (isLocal(event.senderFrame.url) ? readStatement(String(url)) : null));
ipcMain.handle('open-terminal', (event) => { if (isLocal(event.senderFrame.url)) return openTerminal(); });
ipcMain.handle('open-judge-page', (event, url) => { if (isLocal(event.senderFrame.url) && siteOf(String(url))) openJudgePage(String(url)); });

app.on('web-contents-created', (_event, contents) => {
  if (contents.session === judgeSession()) {
    contents.setWindowOpenHandler(({ url }) => {
      if (/^https:/.test(url)) contents.loadURL(url).catch(() => {});
      return { action: 'deny' };
    });
    contents.on('will-navigate', (event) => { if (!/^https:/.test(event.url)) event.preventDefault(); });
    contents.on('before-input-event', (event, input) => onKey(event, input, contents));
    contents.on('context-menu', (_e, params) => onRightClick(contents, params));
    return;
  }
  // Statements and books open in a Summit window. Links to online judges open where the user reads the web.
  contents.setWindowOpenHandler(({ url }) => {
    if (isLocal(url)) return { action: 'allow', overrideBrowserWindowOptions: LOOK };
    openOutside(url);
    return { action: 'deny' };
  });
  contents.on('will-navigate', (event) => {
    if (isLocal(event.url)) return;
    event.preventDefault();
    openOutside(event.url);
  });
  contents.on('before-input-event', (event, input) => onKey(event, input, contents));
  contents.on('context-menu', (_e, params) => onRightClick(contents, params));
  contents.session.setPermissionRequestHandler((_wc, permission, allow) => allow(['clipboard-sanitized-write', 'fullscreen'].includes(permission)));
});

app.on('second-instance', () => {
  if (!win) return;
  if (win.isMinimized()) win.restore();
  win.show();
  win.focus();
});
if (app.requestSingleInstanceLock()) {
  app.whenReady().then(() => {
    judgeSession().setPermissionRequestHandler((_wc, _permission, allow) => allow(false));
    judgeSession().on('will-download', (event) => event.preventDefault());
    openWindow();
  });
}
else app.quit();

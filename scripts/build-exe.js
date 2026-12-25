/**
 * Builds dist/Summit.exe, the self-contained Windows app.
 *
 * Usage: node scripts/build-exe.js [--stage DIR]
 *
 * Needs MSYS2 (UCRT64 g++), 7-Zip, the internet once for the Electron window engine, data/catalog.db and the offline statement library.
 * Never packs books, planning notes or user progress. Stops if a personal path slips in.
 */
import { spawnSync } from 'node:child_process';
import { createHash } from 'node:crypto';
import { appendFileSync, cpSync, existsSync, mkdirSync, readdirSync, readFileSync, renameSync, rmSync, statSync, writeFileSync } from 'node:fs';
import os from 'node:os';
import path from 'node:path';
import { fileURLToPath } from 'node:url';
import { buildLearn } from './build-learn.js';

const ROOT = path.resolve(path.dirname(fileURLToPath(import.meta.url)), '..');
const LIBRARY = process.env.SUMMIT_LIBRARY_DIR || path.resolve(ROOT, '..', 'Summit Library', 'Collection');
const MSYS = process.env.SUMMIT_MSYS_DIR || 'C:/msys64';
const SEVEN_ZIP = path.join(process.env.ProgramFiles, '7-Zip');
const stageArg = process.argv.indexOf('--stage');
const WORK = stageArg > 0 ? path.resolve(process.argv[stageArg + 1]) : path.join(os.tmpdir(), 'summit-exe');
const APP = path.join(WORK, 'app');
const DIST = path.join(ROOT, 'dist');
const ELECTRON = {
  url: 'https://github.com/electron/electron/releases/download/v45.8.2/electron-v45.8.2-win32-x64.zip',
  sha256: '995589212d0daceb6e37e828dcc565765c343aba9bf2b7acbc4f912c8b1be3b3'
};
const { version: VERSION } = JSON.parse(readFileSync(path.join(ROOT, 'package.json'), 'utf8'));

function run(cmd, args, options = {}) {
  const r = spawnSync(cmd, args, { encoding: 'utf8', maxBuffer: 64 * 1024 * 1024, ...options });
  if (r.error || r.status !== 0) throw new Error(`${path.basename(cmd)} failed: ${r.error?.message || r.stderr || r.stdout}`);
  return r.stdout;
}
function walk(dir) {
  return readdirSync(dir, { recursive: true, withFileTypes: true }).filter((e) => e.isFile()).map((e) => path.join(e.parentPath, e.name));
}
function step(name) {
  console.log(`[${new Date().toTimeString().slice(0, 8)}] ${name}`);
}

function stageApp() {
  rmSync(APP, { recursive: true, force: true });
  const skipCache = (src) => !/[\\/]__pycache__(?:$|[\\/])|\.pyc$/i.test(src);
  const copy = (from, to = from) => cpSync(path.resolve(ROOT, from), path.join(APP, to), { recursive: true, filter: skipCache });
  for (const p of ['src', 'public', 'cpp', 'package.json', 'scripts/lib', 'learn/books.public.json',
    'learn/quant/curriculum.json', 'learn/quant/sources.public.json', 'learn/quant/concepts.json', 'learn/quant/glossary.md',
    'learn/quant/shared', 'learn/quant/topics',
    'data/Summit-Data.json', 'data/ladder-2600.json', 'data/dsa.json', 'data/problem-links.db']) copy(p);

  // catalog.new.db is the staged replacement for catalog.db while a running server holds the old file.
  const staged = path.join(ROOT, 'data', 'catalog.new.db');
  const catalog = existsSync(staged) ? staged : path.join(ROOT, 'data', 'catalog.db');
  copy(catalog, 'data/catalog.db');

  for (const id of readdirSync(path.join(ROOT, 'learn', 'work'))) {
    const pack = `learn/work/${id}/Practice/tests.json`;
    if (existsSync(path.join(ROOT, pack))) copy(pack);
  }
  for (const dir of ['Papers', 'IOI', 'Solutions']) copy(path.join(LIBRARY, dir), `library/${dir}`);
  copy(process.execPath, 'runtime/node.exe');

  const learn = buildLearn({
    strict: true, publicBooks: true, catalogDbPath: catalog, outPath: path.join(APP, 'data', 'learn.db'),
    cacheDir: path.join(ROOT, 'data', '.learn-cache')
  });
  if (!learn.ok) throw new Error(`Learn build failed: ${JSON.stringify(learn.errors.slice(0, 5))}`);
}

/** Copies the parts of the MSYS2 compiler that C and C++ solutions need. */
function stageToolchain() {
  const packages = ['gcc', 'binutils', 'crt', 'headers', 'winpthreads', 'libwinpthread', 'gcc-libs', 'isl', 'gmp', 'mpfr', 'mpc',
    'zlib', 'zstd', 'gettext-runtime', 'libiconv', 'windows-default-manifest'];
  const pacman = path.join(MSYS, 'usr/bin/pacman.exe');
  const files = run(pacman, ['-Qlq', ...packages.map((p) => `mingw-w64-ucrt-x86_64-${p}`)]).split(/\r?\n/)
    .filter((f) => f.startsWith('/ucrt64/') && !f.endsWith('/')).map((f) => f.slice('/ucrt64/'.length));
  const libs = /^lib\/lib(mingw32|mingwex|mingwthrd|moldname|msvcrt|msvcrt-os|ucrt|ucrtbase|ucrtapp|m|stdc\+\+(exp|fs)?|supc\+\+|gcc_s|kernel32|user32|gdi32|advapi32|shell32|ws2_32|winmm|psapi|ntdll|bcrypt|(pthread|winpthread|stdc\+\+|atomic|quadmath|gomp)(\.dll)?)\.a$/;
  const bins = /^bin\/((gcc|g\+\+|as|ld|ld\.bfd)\.exe|(lib(gcc_s_seh|stdc\+\+|winpthread|gmp|mpfr|mpc|isl|iconv|intl|atomic|quadmath|gomp)-\d+|libzstd|zlib1)\.dll)$/;
  const keep = files.filter((f) => {
    if (f.startsWith('share/licenses/')) return true;
    if (/^(share|etc)\/|\/plugin\/|\/install-tools\/|lto1\.exe|libgcov|^lib\/(cmake|pkgconfig)\/|\.py$/.test(f)) return false;
    if (f.startsWith('bin/')) return bins.test(f);
    return /^lib\/lib[^/]*\.a$/.test(f) ? libs.test(f) : true;
  });
  for (const f of new Set(keep)) cpSync(path.join(MSYS, 'ucrt64', f), path.join(APP, 'toolchain', f));

  mkdirSync(path.join(APP, 'licenses'), { recursive: true });
  cpSync(path.join(SEVEN_ZIP, 'License.txt'), path.join(APP, 'licenses', '7-Zip.txt'));
  cpSync(path.join(ROOT, 'src', 'vendor', 'bergamot', 'LICENSE'), path.join(APP, 'licenses', 'Bergamot.txt'));
  const nodeLicense = path.join(path.dirname(process.execPath), 'LICENSE');
  if (existsSync(nodeLicense)) cpSync(nodeLicense, path.join(APP, 'licenses', 'Node.js.txt'));
  writeFileSync(path.join(APP, 'licenses', 'README.txt'),
    'Summit includes Node.js (https://nodejs.org), Electron (https://www.electronjs.org), 7-Zip (https://www.7-zip.org), Mozilla\'s Bergamot translator (https://github.com/mozilla/translations) and the GCC compiler from MSYS2.\n'
    + 'GCC licences are in toolchain/share/licenses. GCC source code: https://packages.msys2.org/base/mingw-w64-gcc\n');
}

/** Unpacks the window engine and puts Summit's window program inside. */
async function stageWindow() {
  const zip = path.join(process.env.LOCALAPPDATA, 'summit-build', path.basename(ELECTRON.url));
  if (!existsSync(zip)) {
    mkdirSync(path.dirname(zip), { recursive: true });
    const res = await fetch(ELECTRON.url);
    if (!res.ok) throw new Error(`Electron download failed: ${res.status}`);
    writeFileSync(zip, Buffer.from(await res.arrayBuffer()));
  }
  if (createHash('sha256').update(readFileSync(zip)).digest('hex') !== ELECTRON.sha256) throw new Error(`Wrong checksum: ${zip}`);

  const dir = path.join(APP, 'window');
  run(path.join(SEVEN_ZIP, '7z.exe'), ['x', zip, `-o${dir}`, '-y', '-bso0', '-bsp0']);
  for (const f of readdirSync(path.join(dir, 'locales'))) if (f !== 'en-US.pak') rmSync(path.join(dir, 'locales', f));
  rmSync(path.join(dir, 'resources', 'default_app.asar'), { force: true });
  cpSync(path.join(ROOT, 'launcher', 'window'), path.join(dir, 'resources', 'app'), { recursive: true });
  renameSync(path.join(dir, 'electron.exe'), path.join(dir, 'Summit.exe'));
  renameSync(path.join(dir, 'LICENSE'), path.join(APP, 'licenses', 'Electron.txt'));
  renameSync(path.join(dir, 'LICENSES.chromium.html'), path.join(APP, 'licenses', 'Chromium.html'));
}

/** The app is shared with other people, so nothing personal may be inside. */
function checkPrivate() {
  const user = os.userInfo().username;
  const needles = [`Users\\${user}`, `Users\\\\${user}`, `Users/${user}`, 'z-library', 'z-lib.sk', '1lib.sk'].map((s) => Buffer.from(s));
  const bad = walk(APP).filter((f) => !f.includes(`${path.sep}toolchain${path.sep}`) && !f.endsWith('node.exe') && !f.includes(`${path.sep}window${path.sep}`))
    .filter((f) => { const b = readFileSync(f); return needles.some((n) => b.includes(n)); });
  if (bad.length) throw new Error(`Personal paths or book file names found in:\n${bad.slice(0, 20).join('\n')}`);
}

/** Compiles icon, version and manifest, and gives the window program the same icon and version. */
function compileResources(build) {
  const slash = (p) => p.replaceAll('\\', '/');
  writeFileSync(path.join(WORK, 'app.manifest'), `<?xml version="1.0" encoding="UTF-8" standalone="yes"?>
<assembly xmlns="urn:schemas-microsoft-com:asm.v1" manifestVersion="1.0">
  <dependency><dependentAssembly><assemblyIdentity type="win32" name="Microsoft.Windows.Common-Controls" version="6.0.0.0" processorArchitecture="*" publicKeyToken="6595b64144ccf1df" language="*"/></dependentAssembly></dependency>
  <trustInfo xmlns="urn:schemas-microsoft-com:asm.v3"><security><requestedPrivileges><requestedExecutionLevel level="asInvoker" uiAccess="false"/></requestedPrivileges></security></trustInfo>
  <application xmlns="urn:schemas-microsoft-com:asm.v3"><windowsSettings><dpiAware xmlns="http://schemas.microsoft.com/SMI/2005/WindowsSettings">true</dpiAware></windowsSettings></application>
</assembly>`);
  writeFileSync(path.join(WORK, 'summit.rc'), `#include <windows.h>
1 ICON "${slash(path.join(ROOT, 'launcher', 'summit.ico'))}"
1 RT_MANIFEST "app.manifest"
10 RCDATA "${slash(path.join(SEVEN_ZIP, '7z.exe'))}"
11 RCDATA "${slash(path.join(SEVEN_ZIP, '7z.dll'))}"
1 VERSIONINFO
FILEVERSION ${VERSION.replaceAll('.', ',')},0
PRODUCTVERSION ${VERSION.replaceAll('.', ',')},0
BEGIN
  BLOCK "StringFileInfo" BEGIN BLOCK "040904B0" BEGIN
    VALUE "FileDescription", "Summit"
    VALUE "ProductName", "Summit"
    VALUE "FileVersion", "${VERSION}"
    VALUE "ProductVersion", "${VERSION} (${build})"
    VALUE "OriginalFilename", "Summit.exe"
  END END
  BLOCK "VarFileInfo" BEGIN VALUE "Translation", 0x409, 1200 END
END
`);
  const env = { ...process.env, PATH: `${path.join(MSYS, 'ucrt64/bin')};${process.env.PATH}` };
  const bin = (name) => path.join(MSYS, 'ucrt64/bin', name);
  run(bin('windres.exe'), ['summit.rc', 'summit.res.o'], { cwd: WORK, env });
  run(bin('g++.exe'), ['-std=c++20', '-O2', '-Wall', '-Wextra', '-municode', '-static', '-DUNICODE', '-D_UNICODE',
    path.join(ROOT, 'launcher', 'brand.cpp'), 'summit.res.o', '-o', 'brand.exe'], { cwd: WORK, env });
  run(path.join(WORK, 'brand.exe'), [path.join(APP, 'window', 'Summit.exe')]);
  return { bin, env };
}

function buildExe(build) {
  writeFileSync(path.join(APP, 'build.txt'), build);
  step('Compiling launcher');
  const { bin, env } = compileResources(build);
  const unpackedMb = Math.ceil(walk(APP).reduce((n, f) => n + statSync(f).size, 0) / 1048576);
  step(`Compressing ${unpackedMb} MB`);
  const payload = path.join(WORK, 'payload.7z');
  rmSync(payload, { force: true });
  run(path.join(SEVEN_ZIP, '7z.exe'), ['a', '-t7z', '-mx=5', '-md=64m', '-bso0', '-bsp0', payload, '.'], { cwd: APP });

  run(bin('g++.exe'), ['-std=c++20', '-O2', '-Wall', '-Wextra', '-municode', '-mwindows', '-static', '-s',
    '-DUNICODE', '-D_UNICODE', '-D_WIN32_WINNT=0x0A00', `-DSUMMIT_BUILD="${build}"`, `-DSUMMIT_UNPACKED_MB=${unpackedMb}`,
    path.join(ROOT, 'launcher', 'SummitLauncher.cpp'), 'summit.res.o', '-o', 'Summit.exe',
    '-lwinhttp', '-lws2_32', '-lcomctl32', '-lshell32', '-lgdi32'], { cwd: WORK, env });

  mkdirSync(DIST, { recursive: true });
  const out = path.join(DIST, 'Summit.exe');
  cpSync(path.join(WORK, 'Summit.exe'), out);
  appendFileSync(out, readFileSync(payload));
  return out;
}

step('Copying app, statements and practice packs, building Learn');
stageApp();
step('Copying compiler');
stageToolchain();
step('Adding the window');
await stageWindow();
step('Checking for personal data');
checkPrivate();
const build = new Date().toISOString().replace(/[-:]/g, '').slice(0, 15);
const out = buildExe(build);
step(`Done: ${out} (${(statSync(out).size / 1048576).toFixed(0)} MB, build ${build})`);

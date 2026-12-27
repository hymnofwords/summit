# Building `Summit.exe` (Windows x64)

`scripts/build-exe.js` compiles and packages Summit 2.0 into a single portable Windows executable (`dist/Summit.exe`) that requires no external installation on the target machine.

---

## Prerequisites

1. **Windows x64**
2. **Node.js 22.15+** (Node 24 recommended; `process.execPath` is copied into `runtime/node.exe`)
3. **MSYS2 with UCRT64 GCC toolchain** installed at `C:\msys64` (override with `SUMMIT_MSYS_DIR`):
   - Required packages: `mingw-w64-ucrt-x86_64-gcc`, `binutils`, `crt`, `headers`, `winpthreads`, `gcc-libs`, `windows-default-manifest`
4. **7-Zip** installed at `%ProgramFiles%\7-Zip` (`7z.exe`, `7z.dll`, `License.txt`)
5. **Offline data in place** (`npm run setup-data` restores both):
   - `data/catalog.db` and `data/problem-links.db`
   - Offline statement library (`..\Summit Library\Collection` or `SUMMIT_LIBRARY_DIR`) containing `Papers/`, `IOI/`, and `Solutions/`
6. **Internet access once** to download and SHA-256 verify the pinned Electron runtime (`v45.8.2`), cached under `%LOCALAPPDATA%\summit-build\`.

---

## Build Steps

```powershell
# 1. Verify code and tests before packaging
npm run build-learn:strict
npm test
npm run verify-cpp

# 2. Build dist/Summit.exe
npm run build-exe
```

Optional custom staging directory (useful if `%TEMP%` is on a small drive):

```powershell
node scripts/build-exe.js --stage D:\temp\summit-stage
```

---

## What Happens During the Build

1. **App & Data Staging:** Copies `src/`, `public/`, `cpp/`, `learn/quant/`, practice packs (`learn/work/*/Practice/tests.json`), `data/catalog.db`, `data/problem-links.db`, JSON sources, and `Papers/`, `IOI/`, `Solutions/` from `SUMMIT_LIBRARY_DIR`.
2. **Strict Learn Build:** Builds a fresh `data/learn.db` with `{ strict: true, publicBooks: true }` directly into the staged payload.
3. **Toolchain Packaging:** Queries MSYS2 `pacman -Qlq` to copy only the minimal UCRT64 GCC binaries, headers, import libraries, and licenses needed to compile C17/C++20 solutions.
4. **Electron Window Branding:** Unpacks Electron, strips unused Chromium locales (keeping `en-US.pak`), copies `launcher/window`, renames `electron.exe` to `Summit.exe`, and stamps the Summit icon and `VERSIONINFO` via `launcher/brand.cpp`.
5. **Privacy Audit (`checkPrivate`):** Scans every non-binary staged file and aborts if the builder's username path or private book markers appear anywhere.
6. **Self-Extracting Archive Assembly:** Compresses the staged directory to `payload.7z` (`-mx=5 -md=64m`), compiles `launcher/SummitLauncher.cpp` with embedded `7z.exe`/`7z.dll` resources, and appends `payload.7z` to produce `dist/Summit.exe`.

---

## Post-Build Verification

```powershell
# Record the release SHA-256 checksum
Get-FileHash dist\Summit.exe -Algorithm SHA256
```

Test `dist/Summit.exe` on a clean launch to verify first-run extraction, Ladder/Learn/DSA/Quant rendering, and C++20 compilation in the built-in judge.

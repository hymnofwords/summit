<div align="center">

<img src="public/icon.svg" alt="Summit 2.0" width="96" height="96" />

# Summit 2.0

**Offline-first competitive programming, computer science, cryptography, security, and quantitative trading platform for Windows.**

From zero to 2600+ with a 1,918-day Ladder, 346 deep Learn articles, 18 CS & security subjects, an interactive DSA Map, an 870-lesson Quant Trading curriculum, 113,022 problems, 19,765 archived contests, offline translation, and a built-in multi-language judge — engineered on **pure Node.js with zero npm dependencies**.

<p>
  <a href="https://github.com/hymnofwords/summit/actions/workflows/ci.yml"><img alt="CI" src="https://github.com/hymnofwords/summit/actions/workflows/ci.yml/badge.svg" /></a>
  <a href="https://github.com/hymnofwords/summit/releases/latest"><img alt="Release" src="https://img.shields.io/badge/release-v2.2.1-2f6feb?style=flat-square" /></a>
  <img alt="Platform" src="https://img.shields.io/badge/platform-Windows%20x64-0078d4?style=flat-square" />
  <img alt="Node.js" src="https://img.shields.io/badge/node-%3E%3D22.15-339933?style=flat-square" />
  <img alt="Dependencies" src="https://img.shields.io/badge/npm%20dependencies-0-1f883d?style=flat-square" />
  <img alt="Tests" src="https://img.shields.io/badge/tests-148%20passing-1f883d?style=flat-square" />
  <a href="LICENSE"><img alt="License" src="https://img.shields.io/badge/license-MIT-6e7781?style=flat-square" /></a>
</p>

<p>
  <a href="#quick-start--windows-app-summitexe"><strong>Download Summit.exe</strong></a> ·
  <a href="#quick-start--running-from-source">Run from Source</a> ·
  <a href="#visual-tour">Screenshots</a> ·
  <a href="#offline-data-packs--local-assets">Offline Data Packs</a> ·
  <a href="#architecture">Architecture</a> ·
  <a href="CHANGELOG.md">Changelog</a>
</p>

</div>

---

![Summit 2.0 — The 1,918-Day Competitive Programming Ladder](docs/screenshots/ladder.png)

---

## Why Summit 2.0?

- **Built for true offline mastery:** Train without an internet connection. The Ladder, Learn library, DSA Map, Quant Trading track, 46,143 problem statements, 11,274 offline-complete contests, local judge, and neural statement translator all run on your PC.
- **Zero npm dependencies:** Powered exclusively by Node.js built-ins (`node:http`, `node:sqlite`, `node:worker_threads`), vanilla HTML/CSS/JavaScript, and a native C++20 + Electron desktop launcher — fast startup, deterministic builds, and zero supply-chain bloat.
- **Spoiler-free discipline (Fair Mode):** Virtual contests and blind practice lock out problem tags, difficulty ratings, editorials, snippets, and private notes across every API endpoint until the round finishes.
- **One unified engineering curriculum:** Go from first C++ compile to 2600+ competitive programming while cross-training in core Computer Science, Cryptography, Security, Data Structures & Algorithms, and Quantitative Trading inside the same workspace.

---

## Platform at a Glance

| Track / Subsystem | Verified Scope |
|---|---|
| **The Ladder** | `1,918` daily sessions across 9 phases (`P0 Setup` → `P8 IGM 2600+`), `155` topic blocks & spaced reviews, `74` write-from-memory C++ templates (`26` core), and phase mastery gates |
| **Summit Learn** | `346` in-depth articles, `1,770` sections, `1,294` practice problems, `2,399` tested C++20 code files, `15` reference shelves, and `6` diagnostic tools (Stuck Method, Constraint → Technique, Symptom Index, CF Tags, CSES, ACL) |
| **CS, Cryptography & Security** | `18` subjects and `154` topics across Systems, Software, Theory & Intelligence, Cryptography, and Security |
| **DSA Map** | `37` tiered visual topics (`Fundamentals`, `Intermediate`, and advanced) with animated figures and `176` curated problems |
| **Quant Trading** | `20` steps (`A`–`T`) across 5 stages, `174` topics, `870` lessons, `29` waves, `13` milestones, answer-before-reveal self-checks, real market data labs, and end-to-end trading projects |
| **Problem Catalogue** | `113,022` problems across `16` collections (`46,143` offline-readable), `6,795` editorial references, `11,814` blind-pool problems, `1,825` cross-judge aliases, and spoiler-free FTS5 search |
| **Contest Room** | `19,765` archived contests (`2,160` Codeforces, `6,846` AtCoder, `738` LeetCode, `10,018` other judges; `11,274` offline-complete) with Fair Mode enforcement |
| **Smart Learn Hints** | `281,775` problem-to-Learn links covering all `113,022` problems (title-inferred links are explicitly badged) |
| **Local IDE & Judge** | C++20, C17, Java, Python 3, and JavaScript with automatic sample extraction, custom tests, practice pack graders, and randomized stress testing |
| **Offline Translation** | Local HTML-preserving statement translation via Mozilla Bergamot WASM (`src/vendor/bergamot`) after a one-time per-language model download |
| **Verification Suite** | `148` automated Node tests across `28` suites + `5` C++20 differential reference harnesses (`-Wall -Wextra -Werror`) verified in Windows CI |

---

## Visual Tour

### Summit Learn — Articles, Search & Diagnostic Indexes

Instant full-text search across 346 articles, 1,770 sections, and 25 local reference books, paired with diagnostic lookup tools (**Stuck Method**, **Constraint → Technique**, **Symptom Index**, **Codeforces Tags**, **CSES Sections**, and **AtCoder Library**) and direct portals into DSA Map, Computer Science, and Quant Trading.

![Summit Learn](docs/screenshots/learn.png)

### The Catalog — Computer Science, Cryptography & Security

18 structured university-to-production subjects and 154 topics across **Systems** (Computer Architecture, Operating Systems, Networks, Distributed & Parallel Systems), **Software** (Databases, Software Engineering), **Theory & Intelligence**, **Cryptography**, and **Security**.

![Computer Science Catalog](docs/screenshots/computer-science.png)

### Data Structures & Algorithms Map

A tiered visual skill tree covering 37 topics and 176 problems with animated conceptual figures, completion tracking per topic, and a one-click random problem picker.

![Data Structures and Algorithms Map](docs/screenshots/dsa-map.png)

### Quant Trading Curriculum

20 progressive steps (`A` through `T`) spanning **First steps**, **Mathematics**, **Research**, **Strategies and pricing**, and **The trading desk** — 174 topics and 870 lessons with goal-based routes, quantitative self-checks, market data labs, and research projects.

![Quant Trading](docs/screenshots/quant-trading.png)

---

## Quick Start — Windows App (`Summit.exe`)

The fastest way to use Summit 2.0 on Windows x64 is the portable single-file desktop app from [**Releases**](https://github.com/hymnofwords/summit/releases/latest).

`Summit.exe` bundles everything inside one executable: Node.js, Electron, 7-Zip, Mozilla Bergamot, a trimmed MSYS2 UCRT64 C++20 compiler, the compiled Learn database, the full 113,022-problem catalogue, and offline statement libraries. **No external runtime or compiler install is required.**

### 1. Download & Verify

Download `Summit.exe` and `SHA256SUMS.txt` from the [latest release](https://github.com/hymnofwords/summit/releases/latest), then verify its SHA-256 checksum:

```powershell
(Get-FileHash .\Summit.exe -Algorithm SHA256).Hash
```

### 2. Launch

Double-click `Summit.exe`:

- **First run:** Unpacks the runtime and databases to `%LOCALAPPDATA%\Summit2\app` (~2 GB of free disk space required).
- **Upgrades:** Running a newer `Summit.exe` cleanly replaces `%LOCALAPPDATA%\Summit2\app` while preserving your SQLite progress in `%LOCALAPPDATA%\Summit2\summit.db`.
- **SmartScreen notice:** `Summit.exe` is unsigned, so Windows may prompt *"More info → Run anyway"* on first launch.
- **Uninstall:** Export a JSON backup from Settings first if you want to keep your progress, then delete `Summit.exe` and `%LOCALAPPDATA%\Summit2`.

### 3. Optional Local Enhancements

An optional private companion archive is available at [**Summit Files.zip** (Google Drive)](https://drive.google.com/file/d/1XVpThpMhjsiKWejyjfgnLbxfgy62ZKYR/view?usp=drivesdk) for restoring optional local files into `%LOCALAPPDATA%\Summit2` (private personal use only).

| Folder | Purpose | Required? |
|---|---|---|
| `%LOCALAPPDATA%\Summit2\Books` | Your own copies of the 25 CP/CS reference books (`learn/books.public.json`) | Optional — all Learn articles work without them |
| `%LOCALAPPDATA%\Summit2\Books\Quant` | Your own copies of the 32 Quant Trading reference books (`learn/quant/sources.public.json`) | Optional — all Quant lessons & labs work without them |
| `%LOCALAPPDATA%\Summit2\statement-pdfs` | 11,785 PDF problem statements | Optional — affected problems open directly on their judge if absent |

---

## Quick Start — Running from Source

### Prerequisites

| Requirement | Details |
|---|---|
| **Operating System** | Windows x64 |
| **Node.js** | `22.15.0` or newer (developed and CI-tested on **Node 24**) |
| **C++20 Compiler** | `g++` with C++20 support for the local judge (MSYS2 UCRT64 recommended) |
| **Data Pack Installer** | [GitHub CLI (`gh`)](https://cli.github.com/) authenticated to this repo + [7-Zip](https://www.7-zip.org/) |
| **Optional** | Python 3 (for Python judge execution & catalogue refresh scripts) and JDK (for Java judge execution) |

### Full Offline Setup (3 Commands)

```powershell
git clone https://github.com/hymnofwords/summit.git
cd summit

# 1. Download, SHA-256 verify, and extract all offline Release data packs
npm run setup-data

# 2. Build data/learn.db from learn/
npm run build-learn

# 3. Start Summit 2.0 at http://127.0.0.1:4780
npm start
```

> **Minimal run without Release data packs:** You can skip `npm run setup-data` and run `npm run build-learn` + `npm start`. Without `data/catalog.db`, Summit falls back cleanly to its built-in curriculum problems, full Learn library, DSA Map, and Quant Trading track.

---

## Offline Data Packs & Local Assets

Because GitHub enforces a 100 MB limit on regular Git blobs and a 1 GB free Git LFS cap, Summit 2.0 ships its large databases and statement collections as **checksum-verified `.7z` Release assets** restored automatically by `npm run setup-data`.

| Asset / Path | Source | Size (Compressed) | Contents & Restoration |
|---|---|---|---|
| `data/catalog.db`, `data/problem-links.db`, `data/site-statements.db`, `data/extra-statements.db`, `data/catalog-updates.json`, `data/problem-set-statements.json`, `public/project-euler/` | Release asset `summit-data-pack.7z` | ~108 MB | Full 113,022-problem catalogue, 281,775 Learn hint links, cached judge statements, and 275 Project Euler assets. Restored by `npm run setup-data` (or `-Only core`). |
| `..\Summit Library\Collection` (`Papers`, `IOI`, `Solutions`, `Data`, `Index`, `Study`, `Books`) | Release asset `summit-statement-library.7z` | ~278 MB | Offline statement library used at runtime and by `build-catalog` / `build-exe`. Restored by `npm run setup-data` (or `-Only library`). |
| `data/learn.db` | Built locally from `learn/` | ~103 MB uncompressed | Compiled Learn articles, FTS5 search index, code files, and shelves (`npm run build-learn` or `npm run build-learn:strict`). |
| `%LOCALAPPDATA%\Summit2\statement-pdfs` & optional local books | External companion archive ([**Summit Files.zip**](https://drive.google.com/file/d/1XVpThpMhjsiKWejyjfgnLbxfgy62ZKYR/view?usp=drivesdk)) | ~2.6 GB (Google Drive) | Optional private companion archive for local `%LOCALAPPDATA%\Summit2` extras (private personal use only; not hosted on GitHub). Verify local books with `npm run check-books` (or `npm run check-books -- --app`). |

### Environment Variables

| Variable | Default (Source Mode) | Purpose |
|---|---|---|
| `SUMMIT_PORT` | `4780` | Local HTTP loopback port (`127.0.0.1`) |
| `SUMMIT_LIBRARY_DIR` | `..\Summit Library\Collection` | Path to offline statement library |
| `SUMMIT_PDF_DIR` | `%LOCALAPPDATA%\Summit2\statement-pdfs` | Path to optional offline statement PDFs |
| `SUMMIT_BOOKS_DIR` | `..\Books` | Path to optional CP/CS reference books |
| `SUMMIT_QUANT_BOOKS_DIR` | `..\Quant Trading\Books` | Path to optional Quant Trading books (defaults to `<SUMMIT_BOOKS_DIR>\Quant` when `SUMMIT_BOOKS_DIR` is set) |

See [`docs/DATA-SETUP.md`](docs/DATA-SETUP.md) for custom installer flags and full database rebuild instructions.

---

## Architecture

```mermaid
flowchart LR
    UI["Browser / Electron Window<br/>public/ + launcher/window"] <-->|"127.0.0.1 HTTP / JSON"| Server["Zero-Dep Node.js Server<br/>src/server.js"]
    Server --> Core["Domain Engines<br/>ladder · learn · dsa · quant · catalog"]
    Server --> Judge["Local IDE & Judge<br/>worker_threads + g++ / python / java / node"]
    Server --> Trans["Offline Translator<br/>Bergamot WASM worker"]
    Core --> LearnDB[("data/learn.db<br/>Articles & FTS5")]
    Core --> CatDB[("data/catalog.db<br/>problem-links.db")]
    Core --> UserDB[("%LOCALAPPDATA%\\Summit2\\summit.db<br/>Accounts & Progress")]
    Core --> Assets["Offline Library, PDFs & Local Books"]
```

### Repository Layout

| Directory | Purpose |
|---|---|
| `src/` | HTTP server (`src/server.js`), core engines (`src/core/`), and Mozilla Bergamot WASM runtime (`src/vendor/`) |
| `public/` | Frontend HTML, CSS, JavaScript, animated DSA/Learn figures, fonts, and opening media |
| `learn/` | Learn articles, tested C++20 implementations, reference shelves, practice packs, DSA Map (`dsa/`), and Quant Trading (`quant/`) |
| `data/` | Tracked curriculum/ladder/DSA JSON sources + locally restored/built SQLite databases |
| `scripts/` | Release data installer (`setup-data.ps1`), book checker (`check-books.js`), DB builders, content auditors, and `build-exe.js` |
| `launcher/` | C++20 self-extracting Windows launcher (`SummitLauncher.cpp`), resource brander (`brand.cpp`), and Electron shell (`window/`) |
| `cpp/` | Standalone C++20 reference implementations and differential test harnesses |
| `test/` | 28 automated Node test suites (`148` tests) covering APIs, Fair Mode, grading, search, IDE execution, and translation |
| `docs/` | Architecture, data setup, Windows build guides, and screenshots |

See [`docs/ARCHITECTURE.md`](docs/ARCHITECTURE.md) for SQLite schemas, Fair Mode boundaries, and `Summit.exe` internals.

---

## Development, Testing & Building

### npm Scripts

| Command | Description |
|---|---|
| `npm start` | Launch local server on `http://127.0.0.1:4780` |
| `npm run setup-data` | Download, SHA-256 verify, and extract Release data packs |
| `npm run check-books` | Check local CP/CS and Quant reference book folders (`-- --app` for `%LOCALAPPDATA%\Summit2\Books`) |
| `npm run build-learn` | Build `data/learn.db` from `learn/` (draft mode) |
| `npm run build-learn:strict` | Build `data/learn.db` with strict link, schema, and code validation |
| `npm run build-catalog` | Rebuild `data/catalog.db` from the offline library and judge caches |
| `npm run build-ladder` | Regenerate `data/ladder-2600.json` |
| `npm run build-exe` | Build self-contained `dist/Summit.exe` (see [`docs/BUILDING.md`](docs/BUILDING.md)) |
| `npm test` | Run the full 148-test suite (`node --test test/*.test.js`) |
| `npm run test:learn-perf` | Benchmark Learn SQLite / FTS5 query latency |
| `npm run verify-cpp` | Compile (`-std=c++20 -O2 -Wall -Wextra -Werror`) and verify all 5 C++20 differential harnesses |

### Refreshing Contests & Problem Catalogue

Each step in the Python refresh pipeline can be stopped and resumed safely:

```powershell
python scripts/update-catalog.py          # fetch contest and problem lists from every judge
python scripts/fetch-site-statements.py   # fetch statements from sites that permit it
python scripts/build-site-statements.py   # build data/site-statements.db and statement-pdfs/
npm run build-catalog                     # rebuild data/catalog.db
python scripts/build-problem-links.py     # rebuild data/problem-links.db (requires scikit-learn)
```

---

## Troubleshooting & FAQ

<details>
<summary><strong>Windows SmartScreen warns when launching <code>Summit.exe</code></strong></summary>

`Summit.exe` is not Authenticode-signed. Verify the SHA-256 hash against `SHA256SUMS.txt` from the GitHub Release, then choose **More info → Run anyway** on the first launch.

</details>

<details>
<summary><strong>Port 4780 is already in use when running from source</strong></summary>

Set `SUMMIT_PORT` to any free port before starting:

```powershell
$env:SUMMIT_PORT = "4880"; npm start
```

</details>

<details>
<summary><strong>Some problems open online instead of rendering offline</strong></summary>

46,143 problems are readable offline (34,358 inside `catalog.db` / the bundled statement library, plus 11,785 from `%LOCALAPPDATA%\Summit2\statement-pdfs`). The remaining problems and any missing local PDFs automatically open on their original judge website.

</details>

<details>
<summary><strong>How do I back up or move my progress to another PC?</strong></summary>

Use the built-in JSON Backup & Restore in **Settings**, or copy `%LOCALAPPDATA%\Summit2\summit.db` while Summit is closed. Upgrading `Summit.exe` never modifies your progress database.

</details>

<details>
<summary><strong>Do I need the reference books to use Learn or Quant Trading?</strong></summary>

No. Every Learn article, DSA topic, and Quant Trading lesson is self-contained. If you have personal copies of the referenced textbooks, place them in `%LOCALAPPDATA%\Summit2\Books` (and `Books\Quant` for Quant) and run `npm run check-books -- --app` to verify naming.

</details>

---

## Documentation & Policies

| Document | Description |
|---|---|
| [`docs/ARCHITECTURE.md`](docs/ARCHITECTURE.md) | System design, SQLite schemas, Fair Mode isolation, and `Summit.exe` packaging |
| [`docs/DATA-SETUP.md`](docs/DATA-SETUP.md) | Release data pack setup, environment variables, local books, and full rebuild pipeline |
| [`docs/BUILDING.md`](docs/BUILDING.md) | Step-by-step guide to building `dist/Summit.exe` with MSYS2 UCRT64, 7-Zip, and Electron |
| [`CHANGELOG.md`](CHANGELOG.md) | Versioned release history from `v2.0.0` to `v2.2.1` |
| [`CONTRIBUTING.md`](CONTRIBUTING.md) | Development workflow, zero-dependency rules, and verification checklist |
| [`SECURITY.md`](SECURITY.md) | Local judge execution model, path containment, checksums, and vulnerability reporting |
| [`CODE_OF_CONDUCT.md`](CODE_OF_CONDUCT.md) | Community standards and reporting guidelines |
| [`NOTICE`](NOTICE) | Third-party component licenses and private release bundle notices |

---

## Security & Privacy

- **Unsandboxed local judge:** The IDE compiles and runs code directly on your PC without an OS sandbox. Only execute solutions and scripts you trust.
- **Private release bundles:** `Summit.exe`, `summit-data-pack.7z`, and `summit-statement-library.7z` contain third-party problem statements belonging to their respective judges and are strictly for private personal use.
- **Automated privacy gates:** Both `scripts/build-exe.js` and GitHub Actions CI fail automatically if personal user paths or private book markers are detected.

---

## License

Source code and original curriculum content are licensed under the [MIT License](LICENSE). See [NOTICE](NOTICE) for third-party component licenses and private release notices.

# Summit 2.0

<p align="center">
  <img src="public/icon.svg" alt="Summit 2.0 logo" width="84" height="84" />
</p>

<p align="center">
  <strong>An offline-first competitive programming, computer science, cryptography, security, and quantitative trading training platform for Windows.</strong>
</p>

<p align="center">
  <a href="https://github.com/hymnofwords/summit/releases/latest"><img alt="Release" src="https://img.shields.io/badge/release-v2.2.1-2f6feb?style=flat-square" /></a>
  <img alt="Platform" src="https://img.shields.io/badge/platform-Windows%20x64-0078d4?style=flat-square" />
  <img alt="Node.js" src="https://img.shields.io/badge/node-%3E%3D22.15-339933?style=flat-square" />
  <img alt="Dependencies" src="https://img.shields.io/badge/npm%20dependencies-0-1f883d?style=flat-square" />
  <a href="LICENSE"><img alt="License" src="https://img.shields.io/badge/license-MIT-6e7781?style=flat-square" /></a>
</p>

Summit 2.0 takes you from zero to 2600+ with a structured day-by-day Ladder, a full Learn library, an interactive Data Structures and Algorithms Map, computer science, cryptography, security, and quantitative trading tracks, a 113,022-problem catalogue, timed contest replays, offline translation, and a built-in local IDE and judge.

The server is pure Node.js (`node:http`, `node:sqlite`, `node:worker_threads`) with **zero npm dependencies**.

![The Ladder](docs/screenshots/ladder.png)

---

## Table of Contents

- [At a Glance](#at-a-glance)
- [Features](#features)
- [Screenshots](#screenshots)
- [Quick Start — Windows App (`Summit.exe`)](#quick-start--windows-app-summitexe)
- [Quick Start — Running from Source](#quick-start--running-from-source)
- [Offline Data Packs & Local Assets](#offline-data-packs--local-assets)
- [Architecture Overview](#architecture-overview)
- [Development & Testing](#development--testing)
- [Documentation](#documentation)
- [Security & Privacy](#security--privacy)
- [License](#license)

---

## At a Glance

| Module | Scope |
|---|---|
| **Ladder** | `1,918` daily sessions from zero to 2600+ with spaced reviews and mastery gates |
| **Learn Library** | `346` in-depth articles, `1,770` sections, `1,294` practice problems, `2,399` tested C++20 code files, `15` reference shelves |
| **CS, Cryptography & Security** | `18` subjects and `154` topics across systems, software engineering, theory, AI, ciphers, and secure software |
| **DSA Map** | `37` interactive topics with animated figures and `176` curated problems |
| **Quant Trading** | `20` steps/areas, `174` topics, `870` lessons, `29` waves, `13` milestones, real market data labs, and projects |
| **Problem Catalogue** | `113,022` problems across `16` collections (`46,143` readable offline), `6,795` editorial references, `1,825` aliases |
| **Contest Room** | `19,765` archived contests (`2,160` Codeforces, `6,846` AtCoder, `738` LeetCode, `10,018` other judges; `11,274` offline-complete) |
| **Smart Hints** | `281,775` problem-to-Learn links covering all `113,022` problems |
| **Test Suite** | `148` automated tests across 28 test files + 5 C++20 differential reference harnesses |

---

## Features

- **Ladder:** 1,918-day structured curriculum from zero to 2600+ with placement, mastery exams, spaced reviews, and daily session planning.
- **Learn:** 346 deep articles with SVG diagrams, execution traces, tested C++20 implementations, and practice packs.
- **Data Structures and Algorithms Map:** 37 concise visual topics with animated figures and 176 guided problems.
- **Computer Science, Cryptography & Security:** 18 subjects and 154 topics integrated into the same searchable Learn library.
- **Quant Trading:** 20 progressive steps, 174 topics, and 870 lessons featuring quantitative self-checks, market data labs, and end-to-end projects.
- **Problem Catalogue:** 113,022 searchable problems from Codeforces, AtCoder, CodeChef, ICPC, Kattis, DMOJ, LeetCode, CSES, USACO, IOI, Project Euler, and more — 46,143 readable offline, with spoiler-free FTS5 search and alias deduplication.
- **Contest Room:** Timed virtual replays of 19,765 past contests with **Fair Mode** that hides tags, ratings, and editorials until the session finishes.
- **Offline IDE & Judge:** Built-in runner supporting C++20, C17, Java, Python 3, and JavaScript with sample extraction, custom tests, and stress testing.
- **Learn Hint Links:** Problems link directly to the Learn sections that teach their prerequisites; title-guessed links are explicitly marked.
- **Offline Translation:** Local on-device statement translation powered by Mozilla Bergamot (`src/vendor/bergamot`) after a one-time download per language.
- **Local Progress & Backups:** Per-account progress saved in SQLite under `%LOCALAPPDATA%\Summit2`, with one-click JSON backup and restore.

---

## Screenshots

### Learn

![Learn](docs/screenshots/learn.png)

### Computer Science Catalog

![Computer science catalog](docs/screenshots/computer-science.png)

### Data Structures and Algorithms Map

![Data Structures and Algorithms Map](docs/screenshots/dsa-map.png)

### Quant Trading

![Quant Trading](docs/screenshots/quant-trading.png)

---

## Quick Start — Windows App (`Summit.exe`)

Download `Summit.exe` and `SHA256SUMS.txt` from [**Releases**](https://github.com/hymnofwords/summit/releases/latest).

`Summit.exe` is a single self-contained executable that bundles Node.js, Electron, 7-Zip, Mozilla Bergamot, a C++20 compiler (MSYS2 UCRT64 GCC), the Learn database, the full problem catalogue, and offline statement libraries. Nothing else needs to be installed.

```powershell
# Optional: verify integrity before first launch
(Get-FileHash .\Summit.exe -Algorithm SHA256).Hash
```

- **First launch:** Unpacks to `%LOCALAPPDATA%\Summit2\app` (~2 GB of free disk space required).
- **Upgrades:** Launching a newer `Summit.exe` cleanly replaces `%LOCALAPPDATA%\Summit2\app` while keeping your SQLite progress untouched.
- **Uninstall:** Back up your progress first, then delete `Summit.exe` and `%LOCALAPPDATA%\Summit2`.
- **Optional offline statement PDFs:** 11,785 offline problems render from `%LOCALAPPDATA%\Summit2\statement-pdfs` if present; otherwise they open directly on the original judge.
- **Optional reference books:** Place your own copies in `%LOCALAPPDATA%\Summit2\Books` (and Quant Trading books in `%LOCALAPPDATA%\Summit2\Books\Quant`). All lessons work without them.
- **Windows SmartScreen:** `Summit.exe` is unsigned, so Windows may display a warning on first launch.

---

## Quick Start — Running from Source

### Prerequisites

- **OS:** Windows x64
- **Node.js:** `22.15.0` or newer (developed and tested on Node 24)
- **C++ Compiler:** `g++` with C++20 support for the judge (MSYS2 UCRT64 recommended)
- **For one-command data setup:** [GitHub CLI (`gh`)](https://cli.github.com/) authenticated to this repo and [7-Zip](https://www.7-zip.org/)
- **Optional:** Python 3 and a JDK for Python/Java execution in the IDE and Python rebuild scripts

### Install & Launch

```powershell
git clone https://github.com/hymnofwords/summit.git
cd summit

# 1. Download, SHA-256 verify, and extract all offline data packs from Releases
npm run setup-data

# 2. Build the Learn SQLite database (data/learn.db) from learn/
npm run build-learn

# 3. Start the local server at http://127.0.0.1:4780
npm start
```

> **Minimal run without Release data packs:** You can skip `npm run setup-data` and run `npm run build-learn` + `npm start` immediately. Without `data/catalog.db`, Summit falls back cleanly to its built-in curriculum problems, full Learn library, DSA Map, and Quant Trading track.

---

## Offline Data Packs & Local Assets

Because GitHub restricts regular Git files to 100 MB (and `data/catalog.db` alone is ~205 MB), large databases and statement collections are published as checksum-verified `.7z` Release assets and restored automatically via `npm run setup-data`.

| Asset / Folder | Included In | Purpose | How to Obtain / Verify |
|---|---|---|---|
| `data/catalog.db`, `data/problem-links.db`, `data/site-statements.db`, `data/extra-statements.db`, `data/catalog-updates.json`, `data/problem-set-statements.json`, `public/project-euler/` | Release asset `summit-data-pack.7z` | Full 113,022-problem catalogue, 281,775 Learn hint links, offline judge statements, and Project Euler diagrams/data | `npm run setup-data` (or `-Only core`) |
| `../Summit Library/Collection` (`Papers`, `IOI`, `Solutions`, `Data`, `Index`, `Study`, `Books`) | Release asset `summit-statement-library.7z` | Offline statement library used at runtime and by `npm run build-catalog` / `npm run build-exe` | `npm run setup-data` (or `-Only library`); override path with `SUMMIT_LIBRARY_DIR` |
| `data/learn.db` | Built locally from `learn/` | Compiled Learn articles, FTS5 search index, code files, and shelves | `npm run build-learn` (or `npm run build-learn:strict`) |
| `%LOCALAPPDATA%\Summit2\statement-pdfs` | Local only (optional) | 11,785 local statement PDFs; without them, affected problems open online | Built locally with `python scripts/build-site-statements.py` (override via `SUMMIT_PDF_DIR`) |
| `../Books` & `../Quant Trading/Books` (or `%LOCALAPPDATA%\Summit2\Books`) | Local only (optional) | Your own personal copies of reference textbooks listed in `learn/books.public.json` & `learn/quant/sources.public.json` | Never uploaded to GitHub; verify local filenames with `npm run check-books` (or `-- --app`) |

See [`docs/DATA-SETUP.md`](docs/DATA-SETUP.md) for full details on options, environment variables, and rebuilding every database from scratch.

---

## Architecture Overview

```mermaid
flowchart LR
    UI["Browser / Electron Window<br/>(public/ + launcher/window)"] -->|HTTP / JSON| Server["Node.js HTTP Server<br/>(src/server.js)"]
    Server --> Core["Core Engines<br/>(ladder, learn, dsa, quant, catalog)"]
    Server --> Judge["IDE & Local Judge<br/>(worker_threads + g++/python/java/node)"]
    Server --> Trans["Offline Translator<br/>(Bergamot WASM worker)"]
    Core --> LearnDB[("data/learn.db")]
    Core --> CatDB[("data/catalog.db<br/>data/problem-links.db")]
    Core --> UserDB[("%LOCALAPPDATA%\\Summit2\\summit.db")]
    Core --> Files["Offline Library & Local Books"]
```

| Directory | Contents |
|---|---|
| `src/` | Zero-dependency HTTP server (`src/server.js`), core engines (`src/core/`), and Bergamot WASM runtime (`src/vendor/`) |
| `public/` | Frontend HTML, CSS, JavaScript, interactive figures, fonts, and media |
| `learn/` | Learn articles, tested C++20 code, reference shelves, practice packs, DSA map (`dsa/`), and Quant Trading (`quant/`) |
| `data/` | Tracked curriculum/ladder/DSA JSON sources and locally restored/built SQLite databases |
| `scripts/` | Data installer (`setup-data.ps1`), book checker (`check-books.js`), database builders, content auditors, and `build-exe.js` |
| `launcher/` | C++20 Windows self-extracting launcher (`SummitLauncher.cpp`), icon/version brander, and Electron window wrapper |
| `cpp/` | Standalone C++20 reference implementations and differential test harnesses |
| `test/` | 28 automated Node test suites (`node:test`) covering APIs, grading, search, Fair Mode, IDE runner, and translator |
| `docs/` | Architecture, data setup, build guides, and application screenshots |

---

## Development & Testing

### Common Commands

| Command | Description |
|---|---|
| `npm start` | Start Summit 2.0 locally on `http://127.0.0.1:4780` |
| `npm run setup-data` | Download, verify, and extract offline Release data packs |
| `npm run check-books` | Check local CP/CS and Quant reference books (`-- --app` for `%LOCALAPPDATA%\Summit2\Books`) |
| `npm run build-learn` | Build `data/learn.db` from `learn/` (draft mode) |
| `npm run build-learn:strict` | Strict production Learn build with full validation |
| `npm run build-catalog` | Rebuild `data/catalog.db` from the offline statement library and judge caches |
| `npm run build-ladder` | Regenerate `data/ladder-2600.json` |
| `npm run build-exe` | Build self-contained `dist/Summit.exe` (see [`docs/BUILDING.md`](docs/BUILDING.md)) |
| `npm test` | Run the full 148-test suite (`node --test test/*.test.js`) |
| `npm run test:learn-perf` | Run Learn database query performance benchmarks |
| `npm run verify-cpp` | Compile (`-std=c++20 -O2 -Wall -Wextra -Werror`) and verify C++20 reference harnesses |

### Refreshing Contests & Problem Catalogue

Each step in the Python catalogue pipeline is resumable:

```powershell
python scripts/update-catalog.py          # fetch contest and problem lists from judges
python scripts/fetch-site-statements.py   # fetch statements from permitted judges
python scripts/build-site-statements.py   # build data/site-statements.db and statement-pdfs/
npm run build-catalog                     # rebuild data/catalog.db
python scripts/build-problem-links.py     # rebuild data/problem-links.db (requires scikit-learn)
```

---

## Documentation

- [**Architecture Guide**](docs/ARCHITECTURE.md) — Server design, SQLite schemas, Fair Mode, IDE execution, Bergamot translation, and `Summit.exe` packaging.
- [**Data Setup & Pipeline Guide**](docs/DATA-SETUP.md) — Restoring Release data packs, environment variables, local book setup, and rebuilding databases from scratch.
- [**Windows Build Guide**](docs/BUILDING.md) — Building `dist/Summit.exe` with MSYS2 UCRT64, 7-Zip, Electron caching, and privacy gates.
- [**Changelog**](CHANGELOG.md) — Release history from v2.0.0 through v2.2.1.
- [**Contributing Guide**](CONTRIBUTING.md) — Development workflow, testing standards, and content authoring rules.

---

## Security & Privacy

- **Unsandboxed local judge:** The built-in IDE compiles and runs code directly on your PC without an OS sandbox. Only execute code you trust.
- **Private release assets:** `Summit.exe`, `summit-data-pack.7z`, and `summit-statement-library.7z` contain third-party problem statements belonging to their respective online judges and are intended strictly for private personal use.
- **Automated privacy gate:** `scripts/build-exe.js` scans every staged file before packaging and aborts if personal user paths or private book filenames slip in.

See [`SECURITY.md`](SECURITY.md) for the full security model and reporting instructions.

---

## License

Source code and original curriculum content are licensed under the [MIT License](LICENSE). See [NOTICE](NOTICE) for third-party component licenses and private release notices.

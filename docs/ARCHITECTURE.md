# Summit 2.0 Architecture

Summit 2.0 is an offline-first Windows desktop and web application built on **pure Node.js (`>=22.15`)** with **zero npm runtime dependencies**, SQLite (`node:sqlite`), a vanilla HTML/CSS/JavaScript frontend, and a self-extracting C++20 + Electron Windows wrapper.

---

## High-Level System Diagram

```mermaid
flowchart TB
    subgraph Client["Presentation Layer"]
        Browser["Browser / Electron Window<br/>launcher/window + public/"]
    end

    subgraph Server["Node.js Local Server (src/server.js)"]
        API["HTTP JSON & Static Router"]
        Engines["Core Domain Modules (src/core/)"]
        IdeWorker["IDE Judge Worker<br/>(ide-worker.js + runner.js)"]
        TransWorker["Translator Worker<br/>(translate-worker.js + Bergamot WASM)"]
    end

    subgraph Data["SQLite & Local Asset Layer"]
        UserDB[("%LOCALAPPDATA%\\Summit2\\summit.db<br/>User Progress & Accounts")]
        LearnDB[("data/learn.db<br/>Articles, FTS5, Practice, Code")]
        CatalogDB[("data/catalog.db<br/>113k Problems, 19.7k Contests")]
        LinksDB[("data/problem-links.db<br/>281k Problem → Learn Links")]
        Library["Offline Library & Local Books<br/>Summit Library / Books / statement-pdfs"]
    end

    Browser <-->|"127.0.0.1 HTTP/JSON"| API
    API --> Engines
    API --> IdeWorker
    API --> TransWorker
    Engines --> UserDB
    Engines --> LearnDB
    Engines --> CatalogDB
    Engines --> LinksDB
    Engines --> Library
```

---

## Core Modules (`src/core/`)

| Module | Responsibility |
|---|---|
| `storage.js` | Per-account SQLite persistence (`summit.db`, schema v4), WAL mode, profile/progress CRUD, and JSON backup/restore (`summit.backup.2`) |
| `engine.js` & `day-plan.js` & `day-lessons.js` | Daily session planner, spaced-review scheduling, placement, and mastery progression |
| `ladder.js` | Loads the 1,918-day zero-to-2600+ curriculum (`data/ladder-2600.json`) |
| `learn.js` & `lessons.js` & `mastery-exams.js` & `b08-trace.js` | Serves compiled Learn articles, sections, interactive trace verifiers, readiness checks, hints, and mastery exams from `data/learn.db` |
| `dsa.js` | Serves the 37-topic, 176-problem Data Structures and Algorithms Map (`data/dsa.json`) |
| `quant.js` | Runtime read model, answer-before-reveal self-check evaluator (`quant-self-check-v2`), market data labs (`quant-lab-v2`), project verdicts, and isolated Quant book reader |
| `catalog.js` & `search-rank.js` & `statement-html.js` & `saved-statements.js` | Loads `data/catalog.db` + `data/problem-links.db`, runs spoiler-free FTS5 search, enforces Fair Mode sanitization, formats/sanitizes problem statements, and manages user-saved statements |
| `runner.js` & `ide-worker.js` & `ide-samples.js` & `pack-checkers.js` | Toolchain detection (`g++`, `gcc`, `javac`/`java`, `python`, `node`), sample extraction, worker-thread execution, stress testing, and Learn practice pack grading |
| `translator.js` & `translate-worker.js` & `translate-html.js` | Offline HTML-preserving translation via Mozilla Bergamot WASM (`src/vendor/bergamot`) with on-demand per-language model downloads |
| `book-reader.js` | Zero-dependency streaming PDF server (HTTP `Range` 206/416 support + page counting) and on-demand ZIP/EPUB chapter reader with strict path containment and HTML/SVG sanitization |

---

## SQLite Databases

1. **`%LOCALAPPDATA%\Summit2\summit.db` (User Progress — Read/Write):**
   - Stores accounts, learner profile, module progress, attempts, spaced reviews, Quant progress, mastery exams, and Fair Mode contest sessions.
   - Never touched or overwritten when upgrading `Summit.exe`.
2. **`data/learn.db` (Learn Library — Read-Only at Runtime):**
   - Built from `learn/` via `scripts/build-learn.js`.
   - Contains 346 articles, 1,770 sections, 1,294 practice entries, 2,399 code files, 15 shelves, 25 book entries, and an FTS5 index (`learn_fts`).
3. **`data/catalog.db` (Problem Catalogue — Read-Only at Runtime):**
   - Built via `scripts/build-catalog-db.js`.
   - Contains 113,022 problems across 16 collections, 19,765 archived contests, 140,508 contest tasks, 29,887 extra statements, 1,825 aliases, and a spoiler-free FTS5 index (`problems_fts`).
   - If absent at startup, Summit falls back gracefully to built-in curriculum problems.
4. **`data/problem-links.db` (Problem → Learn Links — Read-Only at Runtime):**
   - Single `WITHOUT ROWID` table `links(problem_id, ord, target_id, basis)` holding 281,775 links across all 113,022 problems.

---

## Self-Contained Windows App (`Summit.exe`)

`scripts/build-exe.js` produces a single portable Windows x64 executable:

1. **Staging (`stageApp`, `stageToolchain`, `stageWindow`):**
   - Stages `src/`, `public/`, `cpp/`, `learn/quant/`, `data/` (`catalog.db`, `problem-links.db`, strictly built `learn.db`, JSON sources), offline statement library subsets (`Papers`, `IOI`, `Solutions`), Node.js (`runtime/node.exe`), a trimmed MSYS2 UCRT64 GCC toolchain (`toolchain/`), and a branded Electron shell (`window/Summit.exe`) with third-party licenses (`licenses/`).
2. **Privacy Gate (`checkPrivate`):**
   - Scans every staged payload file and aborts if personal user paths or private book filenames appear.
3. **Payload Packaging & Launcher (`SummitLauncher.cpp`):**
   - Compresses the staged directory into `payload.7z` (`-mx=5 -md=64m`).
   - Compiles the C++20 native Win32 launcher with embedded `7z.exe`/`7z.dll` resources (`RCDATA`), icon, manifest, and `VERSIONINFO`, then appends `payload.7z` directly to `dist/Summit.exe`.
4. **Runtime Boot:**
   - On first launch (or version upgrade), `SummitLauncher.cpp` displays a native Win32 progress bar and unpacks itself into `%LOCALAPPDATA%\Summit2\app`.
   - Launches `runtime/node.exe src/server.js` on a local loopback port with `SUMMIT_BOOKS_DIR=%LOCALAPPDATA%\Summit2\Books`, waits for health check, and opens `window/Summit.exe`.

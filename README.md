# Summit 2.0

An offline-first competitive programming training platform for Windows. It takes you from zero to 2600+ with a day-by-day plan, a full Learn library, a problem catalogue, contest replays and a built-in judge. Learn also has tracks for computer science, cryptography, security and quantitative trading.

The app is a local Node.js server with a browser interface. It has no npm dependencies.

## Features

- **Ladder:** a 1,918-day plan from zero to 2600+, with spaced reviews
- **Learn:** in-depth articles with diagrams, traces, tested C++20 code and practice packs; plus the Data Structures and Algorithms Map, 37 short topics with moving figures and 176 problems with lessons
- **Computer science, cryptography and security:** topics on systems, software, theory, AI, ciphers and safe software, in the same Learn library
- **Quant Trading:** 20 steps, 170 topics and 850 lessons, with tasks, labs and projects
- **Problem catalogue:** searchable problems from Codeforces, AtCoder, CSES, USACO, ICPC, IOI and other judges
- **Contest Room:** timed replays of past contests, with a Fair Mode that hides spoilers
- **Offline IDE and judge:** C++20, C17, Java, Python 3 and JavaScript, with sample tests and stress testing
- **Hints:** problems link to the Learn sections that teach what they need; links guessed from a title alone say so
- **Translation:** problem statements shown in your language, translated on your PC after one download per language
- **Local progress:** saved in SQLite under `%LOCALAPPDATA%\Summit2`, with backup and restore

## Windows app

`Summit.exe` is one file with everything inside, including Node.js and a C++ compiler. Nothing else needs installing.

- The first launch unpacks to `%LOCALAPPDATA%\Summit2\app` and needs about 1.5 GB of free space.
- A newer `Summit.exe` replaces that folder and keeps your progress.
- To uninstall, delete `Summit.exe` and `%LOCALAPPDATA%\Summit2`. That folder also holds your progress, so back it up first if you want to keep it.
- The judge runs code directly on your PC, without a sandbox. Only run code you trust.

Build it with `npm run build-exe` (needs MSYS2 with UCRT64 g++, 7-Zip, `data/catalog.db` and the offline statement library). The result is `dist/Summit.exe`.

## Requirements for running from source

- Windows x64
- Node.js 22.15 or newer (developed on 24)
- g++ with C++20 support for the judge (MSYS2 UCRT64 recommended)
- Optional: Python 3 and a JDK for those languages in the IDE

## Run

```powershell
npm run build-learn   # builds data/learn.db from learn/
npm start             # http://127.0.0.1:4780
```

## Data that is not in this repository

- `data/catalog.db`, the full problem catalogue. It contains problem statements that belong to the judges. Without it, the app falls back to the built-in curriculum problems.
- `data/problem-links.db`, the links from problems to Learn sections. Build it with `python scripts/build-problem-links.py` (needs scikit-learn, `data/catalog.db`, `data/learn.db` and the offline statement library).
- The Project Euler pictures and data files. Fetch them with `python scripts/fetch-project-euler.py --assets`.
- The offline statement library. Set `SUMMIT_LIBRARY_DIR` to its folder.
- The reference books. Set `SUMMIT_BOOKS_DIR` to your own copies, named as in `learn/books.public.json`.

## Development

```powershell
npm test              # needs data/catalog.db
npm run verify-cpp    # compiles and checks the C++ reference programs
npm run build-catalog # rebuilds data/catalog.db from the offline library
```

| Folder | Contents |
|---|---|
| `src/` | Server, storage, judge and Learn API |
| `public/` | Interface: HTML, CSS, JavaScript and fonts |
| `learn/` | Learn articles, code, reference shelves, practice packs, the algorithms map (`dsa/`) and Quant Trading (`quant/`) |
| `data/` | Curriculum and ladder source data |
| `scripts/` | Database builders and content checks |
| `launcher/` | Windows launcher and app window |

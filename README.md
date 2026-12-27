# Summit 2.0

An offline-first competitive programming training platform for Windows. It takes you from zero to 2600+ with a day-by-day plan, a full Learn library, a problem catalogue, contest replays and a built-in judge. Learn also has tracks for computer science, cryptography, security and quantitative trading.

The app is a local Node.js server with a browser interface. It has no npm dependencies.

![The Ladder](docs/screenshots/ladder.png)

## Features

- **Ladder:** a 1,918-day plan from zero to 2600+, with spaced reviews
- **Learn:** 346 in-depth articles with diagrams, traces, tested C++20 code and practice packs; plus the Data Structures and Algorithms Map, 37 short topics with moving figures and 176 problems with lessons
- **Computer science, cryptography and security:** 18 subjects and 154 topics on systems, software, theory, AI, ciphers and safe software, in the same Learn library
- **Quant Trading:** 20 steps, 174 topics and 870 lessons, with tasks, practice problems, real market data, labs and projects
- **Problem catalogue:** 113,022 searchable problems from Codeforces, AtCoder, CodeChef, ICPC, Kattis, DMOJ, LeetCode, CSES, USACO, IOI and other judges; 46,143 of them can be read offline, and the others are read from the judge when you open them
- **Contest Room:** timed replays of 19,765 past contests, with a Fair Mode that hides spoilers
- **Offline IDE and judge:** C++20, C17, Java, Python 3 and JavaScript, with sample tests and stress testing
- **Hints:** problems link to the Learn sections that teach what they need; links guessed from a title alone say so
- **Translation:** problem statements shown in your language, translated on your PC after one download per language
- **Local progress:** saved in SQLite under `%LOCALAPPDATA%\Summit2`, with backup and restore

## Screenshots

### Learn

![Learn](docs/screenshots/learn.png)

### Computer science catalog

![Computer science catalog](docs/screenshots/computer-science.png)

### Data Structures and Algorithms Map

![Data Structures and Algorithms Map](docs/screenshots/dsa-map.png)

### Quant Trading

![Quant Trading](docs/screenshots/quant-trading.png)

## Windows app

Download `Summit.exe` from [Releases](https://github.com/hymnofwords/summit/releases/latest).

`Summit.exe` is one file with everything inside, including Node.js and a C++ compiler. Nothing else needs installing.

- The first launch unpacks to `%LOCALAPPDATA%\Summit2\app` and needs about 2 GB of free space.
- A newer `Summit.exe` replaces that folder and keeps your progress.
- To uninstall, delete `Summit.exe` and `%LOCALAPPDATA%\Summit2`. That folder also holds your progress, so back it up first if you want to keep it.
- About 34,000 offline problems are inside the app. Another 11,785 are shown from PDF files in `%LOCALAPPDATA%\Summit2\statement-pdfs`, which are not part of the app; without that folder they open online.
- The reference books are not part of the app either. It opens your own copies from `%LOCALAPPDATA%\Summit2\Books`, and the Quant Trading books from the `Quant` folder inside it. The lessons work without them.
- The app is not signed, so Windows may show a warning on the first launch.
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

To add new contests and problems (each step can be stopped and started again):

```powershell
python scripts/update-catalog.py          # lists of contests and problems from every judge
python scripts/fetch-site-statements.py   # statements, only from sites that allow it
python scripts/build-site-statements.py   # data/site-statements.db and the PDF folder
npm run build-catalog
python scripts/build-problem-links.py
```

| Folder | Contents |
|---|---|
| `src/` | Server, storage, judge and Learn API |
| `public/` | Interface: HTML, CSS, JavaScript and fonts |
| `learn/` | Learn articles, code, reference shelves, practice packs, the algorithms map (`dsa/`) and Quant Trading (`quant/`) |
| `data/` | Curriculum and ladder source data |
| `scripts/` | Database builders and content checks |
| `launcher/` | Windows launcher and app window |
| `docs/` | Screenshots |

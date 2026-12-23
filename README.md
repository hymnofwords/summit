# Summit 2.0

An offline-first competitive programming training platform for Windows. It takes you from zero to 2600+ with a day-by-day plan, a full Learn library, a problem catalogue, contest replays and a built-in judge.

The app is a local Node.js server with a browser interface. It has no npm dependencies.

## Features

- **Ladder:** a 1,918-day plan from zero to 2600+, with spaced reviews
- **Learn:** in-depth articles with diagrams, traces, tested C++20 code and practice packs
- **Problem catalogue:** searchable problems from Codeforces, AtCoder, CSES, USACO, ICPC, IOI and other judges
- **Contest Room:** timed replays of past contests, with a Fair Mode that hides spoilers
- **Offline IDE and judge:** C++20, C17, Java, Python 3 and JavaScript, with sample tests and stress testing
- **Local progress:** saved in SQLite under `%LOCALAPPDATA%\Summit2`, with backup and restore

## Requirements

- Windows x64
- Node.js 22.5 or newer (developed on 24)
- g++ with C++20 support for the judge (MSYS2 UCRT64 recommended)
- Optional: Python 3 and a JDK for those languages in the IDE

## Run

```powershell
npm run build-learn   # builds data/learn.db from learn/
npm start             # http://127.0.0.1:4780
```

## Data that is not in this repository

- `data/catalog.db`, the full problem catalogue. It contains problem statements that belong to the judges. Without it, the app falls back to the built-in curriculum problems.
- The offline statement library. Set `SUMMIT_LIBRARY_DIR` to its folder.
- The reference books, and the book list `learn/books.json` that `npm run build-learn` needs. Set `SUMMIT_BOOKS_DIR` to your own copies.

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
| `learn/` | Learn articles, code, reference shelves and practice packs |
| `data/` | Curriculum and ladder source data |
| `scripts/` | Database builders and content checks |
| `launcher/` | Windows launcher |

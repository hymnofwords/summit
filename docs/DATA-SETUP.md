# Offline Data Setup & Pipeline Guide

GitHub enforces a 100 MB limit on regular Git objects and a 1 GB cap on free Git LFS storage. Because Summit 2.0's compiled databases and offline statement collections exceed those limits, they are packaged as checksum-verified `.7z` archives attached to each GitHub Release.

---

## 1. One-Command Setup (Recommended)

After cloning the repository, run:

```powershell
npm run setup-data
npm run build-learn
npm start
```

### What `npm run setup-data` Does

`scripts/setup-data.ps1` uses GitHub CLI (`gh`) and 7-Zip (`7z.exe`) to:

1. Download `SHA256SUMS.txt`, `summit-data-pack.7z`, and `summit-statement-library.7z` from the latest release of `hymnofwords/summit`.
2. Verify the SHA-256 hash of every archive against `SHA256SUMS.txt` before extracting.
3. Extract `summit-data-pack.7z` into the repository root:
   - `data/catalog.db` (~205 MB) — 113,022 problems, 19,765 contests, spoiler-free FTS5 index
   - `data/problem-links.db` (~10 MB) — 281,775 links from problems to Learn sections
   - `data/site-statements.db` (~83 MB) — cached judge statements
   - `data/extra-statements.db` (~26 MB) — extra public problem statements
   - `data/catalog-updates.json` (~32 MB) — contest/problem catalogue cache
   - `data/problem-set-statements.json` (~0.8 MB) — problem-set statement cache
   - `public/project-euler/` (~9.4 MB, 275 files) — Project Euler diagrams and data files
4. Extract `summit-statement-library.7z` into `..\Summit Library\Collection` (or `$env:SUMMIT_LIBRARY_DIR`):
   - `Papers/`, `IOI/`, `Solutions/`, `Data/`, `Index/`, `Study/`, `Books/`, `START.html`, `Sources.html`, `SHA256SUMS.txt`

### Useful Options

```powershell
# Download only the core databases + Project Euler assets (skip the offline statement library)
powershell -ExecutionPolicy Bypass -File scripts/setup-data.ps1 -Only core

# Download a specific release tag and build data/learn.db immediately after
powershell -ExecutionPolicy Bypass -File scripts/setup-data.ps1 -Tag v2.2.1 -BuildLearn

# Extract the offline statement library to a custom folder
powershell -ExecutionPolicy Bypass -File scripts/setup-data.ps1 -LibraryDir "D:\Summit Library\Collection"
```

---

## 2. Environment Variables

Summit resolves external data folders automatically, and every location can be overridden with environment variables:

| Variable | Default (Source Mode) | Default (`Summit.exe`) | Purpose |
|---|---|---|---|
| `SUMMIT_LIBRARY_DIR` | `..\Summit Library\Collection` | `%LOCALAPPDATA%\Summit2\app\library` | Offline statement library (`Papers`, `IOI`, `Solutions`, etc.) |
| `SUMMIT_PDF_DIR` | `%LOCALAPPDATA%\Summit2\statement-pdfs` | `%LOCALAPPDATA%\Summit2\statement-pdfs` | Optional 11,785 offline statement PDFs |
| `SUMMIT_BOOKS_DIR` | `..\Books` | `%LOCALAPPDATA%\Summit2\Books` | Optional local copies of CP/CS reference books |
| `SUMMIT_QUANT_BOOKS_DIR` | `..\Quant Trading\Books` | `%LOCALAPPDATA%\Summit2\Books\Quant` | Optional local copies of Quant Trading reference books |
| `SUMMIT_PORT` | `4780` | Dynamic loopback port | Local HTTP server port (`127.0.0.1`) |

---

## 3. Optional Local Assets (Not Hosted on GitHub)

An optional private companion bundle is hosted externally at [**Summit Files.zip** (Google Drive)](https://drive.google.com/file/d/1XVpThpMhjsiKWejyjfgnLbxfgy62ZKYR/view?usp=drivesdk) for personal setup of optional local files (exceeds GitHub's 2 GiB per-asset release limit; private personal use only).

### Reference Books (`Books` & `Quant Trading`)

Copyrighted reference textbooks are never committed to Git or uploaded to GitHub Releases. Every Learn, DSA, and Quant Trading lesson works without them.

If you own personal copies:
- **Source mode:** place CP/CS books in `..\Books` (named per `learn/books.public.json`) and Quant books in `..\Quant Trading\Books` (matching `learn/quant/sources.public.json`).
- **Windows app (`Summit.exe`):** place CP/CS books in `%LOCALAPPDATA%\Summit2\Books` and Quant books in `%LOCALAPPDATA%\Summit2\Books\Quant`.

Verify your local book folders at any time:

```powershell
npm run check-books            # check source-mode folders
npm run check-books -- --app   # check %LOCALAPPDATA%\Summit2\Books
npm run check-books -- --json  # JSON output
```

### Offline Statement PDFs (`statement-pdfs`)

11,785 PDF-based problem statements can be generated locally into `%LOCALAPPDATA%\Summit2\statement-pdfs` via `python scripts/build-site-statements.py`. Without that folder, those problems open directly on their original judge website.

---

## 4. Rebuilding All Databases from Scratch

If you want to refresh or regenerate data locally instead of downloading prebuilt packs:

```powershell
# Rebuild Learn database (draft or strict production validation)
npm run build-learn
npm run build-learn:strict

# Refresh judge contests, problem lists, and statements (resumable Python scripts)
python scripts/update-catalog.py
python scripts/fetch-site-statements.py
python scripts/build-site-statements.py

# Refresh Project Euler images and data files
python scripts/fetch-project-euler.py --assets

# Rebuild catalog.db and problem-links.db (build-problem-links.py requires scikit-learn)
npm run build-catalog
python scripts/build-problem-links.py
```

# Changelog

All notable changes to **Summit 2.0** are documented in this file.

The format follows [Keep a Changelog](https://keepachangelog.com/en/1.1.0/), and this project adheres to [Semantic Versioning](https://semver.org/spec/v2.0.0.html).

---

## [2.2.1] — 2026-12-27

### Added
- **One-command offline data installer (`scripts/setup-data.ps1` / `npm run setup-data`):** Downloads, SHA-256 verifies against `SHA256SUMS.txt`, and extracts the Release data packs (`summit-data-pack.7z` and `summit-statement-library.7z`) directly into the repository and `Summit Library\Collection`.
- **Local reference book checker (`scripts/check-books.js` / `npm run check-books`):** Audits local CP/CS (`learn/books.public.json`) and Quant Trading (`learn/quant/sources.public.json`) book folders in both source mode and Windows app mode (`--app`).
- **Release data packs & checksums:** Published `summit-data-pack.7z` (`catalog.db`, `problem-links.db`, `site-statements.db`, `extra-statements.db`, `catalog-updates.json`, `problem-set-statements.json`, and Project Euler assets), `summit-statement-library.7z`, rebuilt `Summit.exe` (`2.2.1`), and `SHA256SUMS.txt`.
- **Quant Trading book support in Windows app (`0d1aef66`):** `Summit.exe` now reads Quant Trading books and book metadata from `%LOCALAPPDATA%\Summit2\Books\Quant`.
- **Production GitHub documentation & standards:** Added `LICENSE`, `CHANGELOG.md`, `CONTRIBUTING.md`, `SECURITY.md`, `CODE_OF_CONDUCT.md`, `docs/ARCHITECTURE.md`, `docs/DATA-SETUP.md`, `docs/BUILDING.md`, GitHub Actions CI (`.github/workflows/ci.yml`), and Issue/PR templates.

### Changed
- Upgraded `README.md` with verified database counts, quick-start guides for both `Summit.exe` and source builds, architecture diagram, and complete offline data setup documentation.
- Updated `package.json` metadata (`version`, `license`, `repository`, `homepage`, `bugs`, `keywords`, `setup-data`, `check-books`).

---

## [2.2.0] — 2026-12-27

### Added
- **Full past contests & offline statements (`f310dd96`):** Expanded the catalogue to 113,022 problems across 16 collections, 46,143 offline-readable statements, and 19,765 archived contests (2,160 Codeforces, 6,846 AtCoder, 738 LeetCode, 10,018 other judges).
- **Computer Science, Cryptography & Security tracks (`4d85f7e3`):** Added 18 subjects and 154 topics across systems, software engineering, theory, AI, cryptography, and security inside the Learn library.
- **Quant Trading track (`76dfc43d`, `0bafa015`):** Added 20 steps, 174 topics, and 870 lessons with self-checks, market data labs, and end-to-end projects.
- **Data Structures & Algorithms Map (`71a4bf93`):** Added 37 visual topics with animated figures and 176 guided problems.
- **Self-contained Windows app (`Summit.exe`):** Bundled Node.js, Electron, 7-Zip, MSYS2 UCRT64 GCC, Bergamot offline translator, Learn DB, and catalogue into a single portable executable.
- **Smart Learn hints (`data/problem-links.db`):** Added 281,775 links connecting all 113,022 catalogue problems to relevant Learn sections.
- **Offline statement translation:** Integrated Mozilla Bergamot WASM translator with per-language one-time downloads.
- **Documentation screenshots (`e1239ce9`):** Added screenshots for Ladder, Learn, Computer Science catalog, DSA Map, and Quant Trading.

---

## [2.0.0] — 2026-12-23

### Added
- Initial release of **Summit 2.0** (`e50cbe65`, `867fe72a`):
  - Zero-dependency Node.js HTTP + SQLite server and browser UI.
  - 1,918-day Ladder from zero to 2600+ with spaced reviews, placement, and mastery exams.
  - Full Learn library with 346 articles, diagrams, tested C++20 implementations, reference shelves, public book registry, and practice packs.
  - Built-in local IDE and multi-language judge (C++20, C17, Java, Python 3, JavaScript) with sample tests and stress testing.
  - Contest Room with Fair Mode spoiler isolation and per-account SQLite progress backups.
  - Automated Node test suite (`node --test`) and C++20 reference verification harnesses.

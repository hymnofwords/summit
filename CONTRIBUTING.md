# Contributing to Summit 2.0

Thank you for contributing to Summit 2.0. This guide covers local setup, coding standards, testing requirements, and content authoring conventions.

## Development Setup

1. Ensure you have **Windows x64**, **Node.js 22.15+**, and **g++ with C++20 support** (MSYS2 UCRT64 recommended).
2. Clone the repository and restore the offline data packs:
   ```powershell
   npm run setup-data
   npm run build-learn
   ```
3. Start the local server:
   ```powershell
   npm start
   ```
   Open `http://127.0.0.1:4780`.

## Engineering Constraints

- **Zero npm dependencies:** Keep the runtime (`src/`, `public/`, `scripts/`) strictly on built-in Node.js modules (`node:http`, `node:sqlite`, `node:worker_threads`, `node:crypto`, etc.) and vanilla browser JavaScript/CSS. Do not add a `node_modules` dependency without prior discussion.
- **Offline-first & graceful degradation:** Every feature must continue to work cleanly when optional assets (`data/catalog.db`, `statement-pdfs`, or local reference books) are absent.
- **Fair Mode integrity:** Search indexes, problem responses, and contest APIs must never leak problem tags, difficulty ratings, or editorials while Fair Mode is active.
- **Privacy & copyright hygiene:** Never commit personal user paths, local database files, private book registries (`learn/books.json`, `learn/quant/sources.private.json`), or copyrighted textbook binaries.

## Verification Checklist

Run these checks before opening a pull request:

```powershell
# 1. Strict Learn build (validates links, markdown, code blocks, and schemas)
npm run build-learn:strict

# 2. Full automated test suite (148 tests)
npm test

# 3. C++20 reference implementations & differential harnesses
npm run verify-cpp

# 4. Optional: Learn query performance benchmark
npm run test:learn-perf
```

## Pull Request Guidelines

- Keep pull requests focused on a single feature, bug fix, or curriculum unit.
- Add or update tests in `test/` for any server, storage, grading, or UI logic changes.
- Update `CHANGELOG.md` and relevant files under `docs/` when changing user-facing behavior or data formats.
- Use the PR template checklist so reviewers can verify tests, privacy, and documentation quickly.

---
id: SE-01.02
title: "Working tree, index and daily commands"
level: L1
hard: false
prereqs: ["SE-01.01"]
cues: ["working tree", "staging area", "git index", "git add -p", "git diff", "git status", "atomic commit", "commit message", "gitignore", "conventional commits"]
---

Every file you touch in a Git repository lives simultaneously in three distinct places. Understanding which commands read or copy between these three areas prevents almost every everyday Git surprise.

### The three areas

1. **Working Tree (working directory):** the ordinary files on disk that your editor opens and saves.
2. **Staging Area (Index, `.git/index`):** a draft blueprint of the *next commit*—storing exactly which file versions (`blob` hashes) will be committed next.
3. **Repository (`HEAD`):** the last permanent commit snapshot on the current branch.

| command | compares / moves |
|---|---|
| `git status` | shows Working vs Index (unstaged) and Index vs `HEAD` (staged) |
| `git diff` | **Working Tree** vs **Index** (unstaged edits only!) |
| `git diff --staged` | **Index** vs **`HEAD`** (what the next commit will change) |
| `git diff HEAD` | **Working Tree** vs **`HEAD`** (all uncommitted edits) |
| `git add <file>` | copies file from **Working Tree** $\to$ **Index** (stages it) |
| `git restore --staged <file>` | copies file from **`HEAD`** $\to$ **Index** (unstages; keeps disk edits!) |
| `git restore <file>` | copies file from **Index** $\to$ **Working Tree** (**discards** unstaged edits!) |
| `git commit` | snapshots **Index** $\to$ new **commit** in `.git`, advances branch pointer |

> [!why] Why does the staging area even exist?
> Suppose you fixed a typo *and* refactored a helper inside the same file. Without a staging area, you'd be forced to cram both unrelated edits into one messy commit. With **`git add -p`** (patch staging), Git walks hunk by hunk (`y` stage, `n` skip, `s` split) so you build **two clean, focused, atomic commits** from one messy editing session!

### Writing atomic commits and useful commit messages

An **atomic commit** makes *one logical change* that builds and passes tests on its own. Good commits make `git blame`, code review, `git revert`, and `git bisect` dramatically easier six months later.

Structure commit messages so the **why** survives:
- **Subject line ($\le 50$ chars, imperative mood):** `"Fix NULL crash when coupon expires"` (completes *"If applied, this commit will..."*).
- **Blank line.**
- **Body (wrapped ~72 chars):** explain *why* the change was needed, alternatives rejected, and any subtle constraint or issue ID. The diff already shows *what* changed!

### `.gitignore` and secrets hygiene

Tell Git never to track build artifacts, dependencies (`node_modules/`, `__pycache__/`, `target/`), OS junk (`.DS_Store`), or local `.env` secrets via `.gitignore`.

> [!watch] `.gitignore` does NOT untrack already-committed files!
> If you committed `.env` once and later add `.env` to `.gitignore`, Git keeps tracking it (and leaking updates!). Run `git rm --cached .env` to remove it from the index without deleting your local file—and **immediately rotate any leaked password or API key**, because deleting it in a new commit still leaves it forever in old commit history!

### Configuring sane defaults once

```bash
git config --global init.defaultBranch main
git config --global pull.rebase false      # or true if your team prefers linear history
git config --global rerere.enabled true    # remembers conflict resolutions automatically!
git config --global diff.algorithm histogram
```

> [!pause] Pause and check
> You ran `git add app.py`, edited `app.py` again with a quick debug `print`, and then ran `git commit -m "Refactor parser"`. Is the debug `print` inside that commit?
> <details class="answer">
> <summary>Reveal answer</summary>
> **No!** `git commit` snapshots the **Staging Area (Index)**, NOT the Working Tree. Because you never ran `git add app.py` a second time after adding the `print`, the debug line remains safely unstaged in your working directory (run `git status` to verify).
> </details>

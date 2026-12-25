---
id: SE-01.05
title: "Undoing mistakes, reflog and team workflows"
level: L2
hard: false
prereqs: ["SE-01.03"]
cues: ["git reflog", "git reset", "git revert", "git bisect", "git stash", "trunk-based development", "GitHub Flow", "GitFlow", "undo commit"]
---

Everyone breaks a Git branch eventually. What distinguishes calm senior engineers from panicked ones is knowing how to **recover committed state via `reflog`** and picking the right **undo command** for each situation.

### Choosing the right undo command

| mistake | best command |
|---|---|
| Typo in latest commit message / forgot one file (local only) | `git add file && git commit --amend` |
| Undo a commit **already pushed to shared `main`** | `git revert <hash>` (creates safe inverse commit) |
| Uncommit last 2 local commits, **keep changes staged** | `git reset --soft HEAD~2` |
| Uncommit last 2 local commits, **keep changes unstaged** | `git reset HEAD~2` (default `--mixed`) |
| Throw away local commits *and* uncommitted edits | `git reset --hard HEAD~2` (**careful!**) |
| Unstage a file added by mistake | `git restore --staged <file>` |
| Discard unstaged edits in one file | `git restore <file>` (**cannot undo!**) |
| Temporarily park dirty edits to switch branches | `git stash push -u -m "wip"` / `git stash pop` |

### `git reflog`: your 30-day time machine

Whenever `HEAD` moves (commit, checkout, merge, rebase, reset), Git appends a log line to **`.git/logs/HEAD`**. Even if you ran `git reset --hard HEAD~5` or deleted a branch before merging it, **the commits are still inside `.git/objects`**!

```bash
git reflog
# Output:
# a9f1c20 HEAD@{0}: reset: moving to HEAD~5
# 7d3e8b1 HEAD@{1}: commit: Finish payment retries    <-- still alive!

git switch -c rescued-work 7d3e8b1
```

Reflog entries stay local (never pushed) and expire by default after 30–90 days—enough to save nearly every botched rebase or accidental reset!

### Finding regressions in $O(\log N)$ with `git bisect`

Suppose a test passes on tag `v1.0` and fails today on `HEAD`, 1,000 commits later. Binary search finds the **exact commit** that introduced the bug in just **10 steps**:

```bash
git bisect start
git bisect bad HEAD
git bisect good v1.0
# Automate it completely with a test command!
git bisect run pytest tests/test_checkout.py
git bisect reset
```

Git checks out the midpoint commit, runs your command (exit `0` = good, `1..127` except `125` = bad, `125` = skip unbuildable commit), and prints the exact culprit commit hash!

### Team branching workflows

| workflow | how it works | best fit |
|---|---|---|
| **Trunk-based development** | everyone merges tiny short-lived branches ($\le 1$ day) into `main` continuously; hide unfinished features behind **feature flags** | high-velocity CI/CD SaaS teams |
| **GitHub Flow** | branch off `main` $\to$ open PR $\to$ CI + review $\to$ merge & deploy `main` | most web apps & open-source repos |
| **GitFlow** | long-lived `main`, `develop`, `feature/*`, `release/*`, `hotfix/*` | scheduled versioned desktop/embedded releases |

For most modern teams, **GitHub Flow or trunk-based development** beats heavy GitFlow: long-lived branches create painful merge conflicts ("integration hell") and delay feedback.

> [!pause] Pause and check
> You ran `git merge feature` into `main`, pushed `main`, and noticed the merge broke production. Should you use `git reset --hard HEAD~1 && git push --force`, or `git revert -m 1 <merge-hash>`?
> <details class="answer">
> <summary>Reveal answer</summary>
> Use **`git revert -m 1 <merge-hash>`**! Because `main` is shared, resetting and force-pushing breaks every teammate's clone. A merge commit has two parents, so `-m 1` tells Git which mainline parent (`main`) to revert back toward, creating a clean new inverse commit while preserving history. (Note: if you later fix `feature` and re-merge it, Git thinks those commits were already merged—you'll need to revert the revert first or cherry-pick/rebase!)
> </details>

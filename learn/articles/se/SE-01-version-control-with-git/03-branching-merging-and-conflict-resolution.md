---
id: SE-01.03
title: "Branching, merging and conflict resolution"
level: L2
hard: false
prereqs: ["SE-01.02"]
cues: ["git branch", "git switch", "git merge", "fast-forward merge", "three-way merge", "merge base", "merge conflict", "conflict markers", "diff3", "zdiff3", "git fetch vs git pull"]
---

Branches let you build a feature, test a risky idea, or patch a production bug without disturbing `main`. Because branches are just 41-byte pointers to commits, switching and merging are fast and central to every Git workflow.

### Two kinds of merge

Suppose you are on `main` and run `git merge feature`:

#### 1. Fast-forward merge (no divergence)
If `main` has no new commits since `feature` branched off (`main` is a direct ancestor of `feature`):

```text
Before:  A <--- B (main) <--- C <--- D (feature)
After:   A <--- B <--- C <--- D (main, feature)
```

Git simply **slides the `main` pointer forward** to `D`—no merge commit created! (Pass `--no-ff` if your team wants an explicit merge bubble recording the feature group.)

#### 2. Three-way merge (divergent histories)
If *both* branches gained new commits since diverging at common ancestor **`B`** (the **merge base**):

```text
Before:  A <--- B <--- C (main)
                 \
                  D <--- E (feature)

After:   A <--- B <--- C <------ M (main)    [parents: C and E]
                 \             /
                  D <--- E ---+    (feature)
```

Git performs a **three-way merge** comparing:
- **`BASE` (`B`):** the nearest common ancestor (`git merge-base main feature`).
- **`OURS` (`C`):** your current checked-out branch (`main`).
- **`THEIRS` (`E`):** the branch being merged in (`feature`).

For every file/line:
- Changed only in `OURS` $\implies$ keep `OURS`.
- Changed only in `THEIRS` $\implies$ take `THEIRS`.
- Changed identically in both $\implies$ keep once.
- Changed **differently** in both (same or adjacent lines) $\implies$ **merge conflict!**

### Reading conflict markers properly (use `zdiff3`!)

Enable `git config --global merge.conflictStyle zdiff3` right now! Standard conflict markers show only `OURS` and `THEIRS`; **`zdiff3` also prints `||||||| BASE`**—which makes resolving conflicts 10× easier because you can see *what each side actually changed*:

```text
<<<<<<< HEAD
timeout = 30
||||||| merged common ancestors
timeout = 10
=======
timeout = 10
retries = 5
>>>>>>> feature/retry
```

Seeing `BASE` (`timeout = 10`) instantly reveals that `HEAD` changed `timeout` to `30` while `feature/retry` only *added* `retries = 5`! The correct merged code keeps **both**:

```python
timeout = 30
retries = 5
```

Then run your test suite (conflicts can also be *semantic*—code that merges cleanly textually yet fails to compile or breaks logic!), `git add <resolved-file>`, and `git merge --continue` (or `git merge --abort` to bail out cleanly).

### `git fetch` versus `git pull`

- **`git fetch`** downloads new commits and updates remote-tracking refs (`origin/main`) **without touching your local branch or working tree**. Always safe!
- **`git pull`** is literally **`git fetch` followed immediately by `git merge`** (or `git rebase` if `--rebase` is set). Fetching first lets you inspect incoming commits (`git log HEAD..origin/main --oneline`) before integrating them.

> [!pause] Pause and check
> Why can't Git resolve a merge conflict accurately by looking only at `OURS` and `THEIRS` (without `BASE`)?
> <details class="answer">
> <summary>Reveal answer</summary>
> Suppose `OURS` has a line and `THEIRS` does not. Without `BASE`, Git cannot tell whether **`OURS` added** that line (so we should keep it) or **`THEIRS` deleted** that line (so we should remove it)! The common ancestor `BASE` breaks the ambiguity cleanly.
> </details>

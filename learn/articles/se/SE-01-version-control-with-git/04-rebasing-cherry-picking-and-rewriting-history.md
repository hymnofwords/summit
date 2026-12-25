---
id: SE-01.04
title: "Rebasing, cherry-picking and rewriting history"
level: L3
hard: true
prereqs: ["SE-01.03"]
cues: ["git rebase", "interactive rebase", "rebase -i", "squash", "fixup", "autosquash", "cherry-pick", "merge vs rebase", "force-with-lease", "golden rule of rebasing"]
---

While `git merge` preserves the exact messy timeline of branching and joining, **`git rebase`** rewrites your branch's commits so they appear as if you had branched off the *latest* tip of `main` all along—producing a clean, linear history.

### How `git rebase main` works under the hood

Suppose you are on `feature`:

```text
Before:  A <--- B <--- C (main)
                 \
                  D <--- E (feature)

After:   A <--- B <--- C (main) <--- D' <--- E' (feature)
```

1. Git finds the merge base (`B`) and temporarily saves the diffs of `D` and `E`.
2. Git moves `HEAD` to `C`.
3. Git reapplies `D` as a **brand-new commit `D'`** (new parent `C` $\implies$ **new hash!**), then `E` as **`E'`**.
4. Git moves the `feature` pointer to `E'`. (Old `D` and `E` sit orphaned in `.git/objects` until garbage collection.)

> [!watch] The Golden Rule of Rebasing
> **Never rebase commits that already exist outside your machine and that other people have pulled or based work on!**
> Because `D'` and `E'` have brand-new hashes, teammates still pointing at `D` and `E` will end up with duplicated, tangled history.
>
> **Safe:** rebasing your own local/personal feature branch before merging (using `git push --force-with-lease` if already pushed to your own PR branch).
> **Unsafe:** rebasing `main`, `release/*`, or a shared team branch.

### Merge versus rebase: trade-offs

| dimension | `git merge` | `git rebase` |
|---|---|---|
| History shape | branching DAG (records exact parallel work) | clean linear line (easy `git log` / `git bisect`) |
| Commit hashes | preserves existing hashes | **rewrites hashes** |
| Conflict resolution | once, in the merge commit | once per replayed commit (sometimes repetitive; `rerere` helps!) |
| Safe on shared branches? | **yes** | **no** |

A widely loved middle ground: **rebase your feature branch** locally on top of `main` before opening/updating a PR, then integrate into `main` via a clean fast-forward, squash merge, or `--no-ff` merge commit.

### Interactive rebase (`git rebase -i`): sculpting commits

Before submitting a pull request, clean up `"wip"`, `"oops typo"`, and `"fix test"` commits using **`git rebase -i main`** (or `HEAD~4`):

```text
pick a1b2c3d Add parser skeleton
fixup e4f5g6h oops missing semicolon
reword h7i8j9k Add token tests
squash k1l2m3n Handle empty string edge case
```

| verb | effect |
|---|---|
| `pick` | keep commit as-is |
| `reword` | keep changes, edit commit message |
| `squash` | fold into previous commit, combine messages |
| `fixup` | fold into previous commit, discard this commit's message |
| `drop` | remove commit entirely |
| `edit` | pause so you can split or amend the commit |

*(Pro tip: commit fixes with `git commit --fixup=<hash>` and later run `git rebase -i --autosquash main`—Git reorders and marks every fixup automatically!)*

### Cherry-picking (`git cherry-pick <hash>`)

Need **one single hotfix commit** from `main` copied onto `release/v2.1` without merging 40 unrelated features?

```bash
git switch release/v2.1
git cherry-pick <commit-hash>
```

Git applies just that commit's diff onto the current branch, producing a *new* commit hash with the same message (add `-x` to append `"(cherry picked from commit ...)"` for traceability). Avoid overusing cherry-pick across long-lived branches—duplicate commits with different hashes complicate future merges!

> [!pause] Pause and check
> Why should you always prefer `git push --force-with-lease` over `git push --force` after rebasing a personal PR branch?
> <details class="answer">
> <summary>Reveal answer</summary>
> `--force` blindly overwrites the remote branch no matter what happened on the server. `--force-with-lease` checks that the remote branch still points to the exact commit your local repo last fetched—if a teammate (or CI bot) pushed a new commit in the meantime, Git **refuses** the push so you don't silently destroy their work!
> </details>

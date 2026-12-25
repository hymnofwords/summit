## The 60-second version

Git is **not** a folder of diffs—it is a **content-addressable filesystem** storing immutable **snapshots** inside a **Directed Acyclic Graph (DAG)** of commits. Every file (`blob`), directory (`tree`), and commit (`commit`) is named by its cryptographic hash. Branches are just tiny 41-byte movable pointers to commits!

```text
Working Tree  --git add-->  Staging Area (Index)  --git commit-->  Repository (.git DAG)
      ^                                                                    |
      +-------------------- git restore / git switch ----------------------+
```

- Four immutable object types (**blob**, **tree**, **commit**, **tag**) form the entire repository history inside `.git/objects/` ([[SE-01.01]]).
- Most confusion vanishes once you keep the three areas separate: **working tree**, **staging index**, and **HEAD commit** ([[SE-01.02]]).
- **Branches** are cheap labels; **merging** picks either a **fast-forward** pointer slide or a **three-way merge** using the lowest common ancestor ([[SE-01.03]]).
- **Rebasing** replays commits onto a new base (changing their hashes!), and **cherry-picking** copies a single commit—never rewrite **shared** public history ([[SE-01.04]]).
- Almost no committed work is truly lost for 30+ days thanks to **`git reflog`**; pick `git revert` for shared branches and `git reset` for local cleanup ([[SE-01.05]]).

## Use this when

**Working on any code, documentation, or config that matters.** Even solo projects benefit from atomic commits, safe experiments on branches, and `git bisect` to pinpoint regressions ([[SE-01.02]], [[SE-01.05]]).

**A merge or rebase reports conflicts.** Understand the three versions (`BASE`, `OURS`, `THEIRS`) so you keep the right semantics—not just whichever block looks shorter ([[SE-01.03]]).

**You accidentally ran `git reset --hard`, deleted a branch, or botched a rebase.** Don't panic and don't delete `.git`—run `git reflog` to recover the previous commit hash immediately ([[SE-01.05]]).

**A bug appeared sometime in the last 500 commits.** Run `git bisect` to find the exact offending commit in $\lceil \log_2 500 \rceil = 9$ tests ([[SE-01.05]]).

**Not this topic:** code-review etiquette and PR workflows belong in [[SE-08]]; CI/CD pipelines triggered by Git pushes live in [[SE-07]].

### What will the next commit contain?

You fix a spelling mistake, stage the file, then add a paragraph to that same file. You make an ordinary commit without staging again. Will the paragraph be there?

Staging captured the version with the spelling fix. The later paragraph lives in your working copy. The commit uses the staged version, so you can still review the paragraph separately. Compare the working copy with the staging area to see what remains and compare the staging area with the last commit to see what goes in.

## When you're stuck on a problem like this

Locate where your changes live before typing any destructive command:

1. **Run `git status` and `git log --oneline --graph --decorate -n 15`.** Visualise the DAG first!
2. **Ask: *has this commit already been pushed to a branch others pull from?***
   - **Yes (shared):** use **`git revert <hash>`** (adds a new inverse commit). Never rebase or force-push shared history!
   - **No (local only):** `git commit --amend`, `git rebase -i`, or `git reset` are safe.
3. **Check whether a command overwrites uncommitted working-tree files.** Uncommitted changes are the *only* things `git reset --hard` or `git clean -fd` can destroy permanently (not saved in `.git/objects`). Stash or commit them first!

## Cheat card

| command | moves `HEAD`? | updates Index? | updates Working Tree? | safe on shared history? |
|---|---|---|---|---|
| `git commit --amend` | replaces tip | from index | no | no (changes hash) |
| `git reset --soft <c>` | yes | no | no | no |
| `git reset --mixed <c>` | yes (default) | yes | no | no |
| `git reset --hard <c>` | yes | yes | **yes (wipes edits!)** | no |
| `git revert <c>` | adds new commit | yes | yes | **yes** |
| `git switch -c <br>` | switches branch | matches target | matches target | yes |
| `git push --force-with-lease` | updates remote | N/A | N/A | only personal feature branch |

**The Golden Rule of Rewriting History:** *never rebase, amend, or reset commits that other people have already based work on.* And prefer `--force-with-lease` over raw `--force` so you never silently overwrite a teammate's push.

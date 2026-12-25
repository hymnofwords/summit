---
id: SE-01.01
title: "Git objects and the commit DAG"
level: L0
hard: false
prereqs: []
cues: ["Git internals", "blob", "tree", "commit object", "annotated tag", "SHA-1", "SHA-256", "content-addressable store", "DAG", "HEAD", "detached HEAD", "snapshot not diff"]
---

> [!story] Why Git feels bizarre until you see `.git/objects`
> People who memorize Git commands as magic incantations get terrified by "detached `HEAD`" or "merge conflicts". Spend ten minutes learning Git's tiny four-object data model and every command clicks into place like basic geometry.

At its heart, Git is a **content-addressable key-value database** inside `.git/objects/`. Give it any object's bytes; Git hashes the header plus bytes (traditionally SHA-1, now optionally SHA-256) and stores the compressed object under that hash. Identical content **always** produces the exact same hash—automatic deduplication and tamper detection!

![Git's three areas (Working Tree, Staging Index, Repository) and an immutable commit DAG where arrows point child to parent and HEAD points via main to merge commit C5.](img/overview.svg)

### The four immutable object types

| object | stores | points to |
|---|---|---|
| **`blob`** | raw contents of one file (NO filename, NO permissions!) | nothing |
| **`tree`** | directory listing: `(mode, name, hash)` entries | `blob`s and child `tree`s |
| **`commit`** | root `tree` hash, **parent commit hash(es)**, author/committer, timestamp, message | root `tree` + 0, 1, or more parent `commit`s |
| **`tag`** (annotated) | tagger, date, message, optional GPG signature | one target object (usually a `commit`) |

Notice what is **not** stored inside a commit: a diff! Every commit points to a **full snapshot** (a root `tree`). When you ask for `git diff A B`, Git computes the difference between `A`'s tree and `B`'s tree on the fly—and because unchanged files share the exact same `blob` and `tree` hashes, snapshots stay tiny!

### Commits form a DAG (Directed Acyclic Graph)

Because every commit records its parent commit hash(es), history forms a **DAG** ([[GR-03]]) pointing **backward** toward the initial root commit:

```text
  A <--- B <--- C <--- D    (main)
          \
           E <--- F         (feature)
```

- Commit `A`: 0 parents (root commit).
- Commits `B, C, D, E, F`: 1 parent each (ordinary commits).
- A **merge commit** has **2 (or more) parents**!

Because a commit's hash covers its tree, message, timestamp, *and* its parent hashes, changing even one comma in an old commit produces a **brand-new hash** and forces every descendant commit hash to change too. History is cryptographically immutable!

### Branches and `HEAD` are just tiny text files

- A **branch** (`.git/refs/heads/main`) is literally a 41-byte file containing a single commit hash! Creating a branch costs microseconds and 41 bytes.
- **`HEAD`** (`.git/HEAD`) normally holds a symbolic reference: `ref: refs/heads/main` (saying *"which branch is currently checked out"*).
- **Detached `HEAD`** simply means `.git/HEAD` contains a **raw commit hash** directly instead of a branch name! Any new commits you make while detached aren't pointed to by any branch—so if you switch away without creating a branch (`git switch -c saved-work`), they become unreachable and will eventually be garbage-collected (though `reflog` still finds them for weeks!).

### Inspecting objects yourself

```bash
git cat-file -t HEAD      # prints: commit
git cat-file -p HEAD      # prints tree hash, parent(s), author, message
git ls-tree HEAD          # lists filenames, modes, and blob/tree hashes
```

> [!pause] Pause and check
> Suppose you rename `notes.txt` to `readme.md` without editing a single byte of the file, and commit. How many new `blob` objects does Git create?
> <details class="answer">
> <summary>Reveal answer</summary>
> **Zero!** Because a `blob` stores only file contents (not the filename), `readme.md` points to the exact same existing `blob` hash. Git creates only a new `tree` object (with the updated name) and a new `commit` object pointing to that tree.
> </details>

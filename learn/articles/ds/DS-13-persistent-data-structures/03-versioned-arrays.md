---
id: DS-13.03
title: "Versioned arrays"
level: L6
hard: false
prereqs: [DS-13.02]
cues: ["versioned array", "persistent array", "read an old version", "copy on write", "branching history", "undo to any version"]
---

> [!story] The wiki
> Each page of a wiki has a history. You can read how it looked in March, and you can go on writing from that state without losing the present one. Nevertheless, the server does not store the whole wiki for each comma that is changed.
>
> An array with a history is the simplest building block of this kind. And since nearly every structure can be stored in arrays, one gets with it a history for nearly everything.

### The picture: a family tree of states

> [!picture] Page histories
> Each change makes a new state from an old one. So the states form a tree.
>
> | In the wiki | In the program |
> |---|---|
> | a state of all pages | a version with its root |
> | changing one page | `write(v, p, x)`: one path is copied |
> | reading an old state | `read(v, p)`: walking down from `root[v]` |
> | going on from March | a new version made from an old one: a branch |
> | the first state | version 0, built completely |

![Versions branch like a tree.](img/versions.svg)

### The idea in plain words

Put the array into the leaves of a balanced binary tree. The inner nodes contain only the numbers of their children. Reading: walk down to the leaf. Writing: copy the path and put the new value into the new leaf. That is the tree of [[DS-13.01]] without any sums.

### A tiny example by hand

{{trace: DS-13/versions.trace.md}}

Version 3 has inherited the 9 from version 1, but it knows nothing of version 2.

> [!pause] Predict first
> What does cell 3 contain in version 3?
>
> <details class="answer">
> <summary>Answer</summary>
>
> 7. The change to 1 was made in version 2, on another branch.
>
> </details>

### The precise version

- `build`: a tree over the start values, with `2n − 1` nodes.
- `write(version, pos, value)`: copy the path from `root[version]` to the leaf `pos`, and append the new root. The new version has the next free number.
- `read(version, pos)`: go down from `root[version]`, in each step into the half with `pos`.

{{code: DS-13/versions.teach.cpp region=solve}}

### Why it works

The same reasoning as in [[DS-13.01]]: old nodes are never changed. So each root leads to the same leaves for ever.

**What reading has to know.** Only the borders `l` and `r` and the middle. They follow from `n`, and need not be stored in the nodes. So all versions have the same shape.

**In one breath.** An array is a tree with values in the leaves, and a tree can be copied path by path.

**Check on the tiny example.** Version 3 comes from 1: 5 9 7, with cell 1 := 4: 4 9 7 ✓.

### What it costs

Reading costs `O(log n)` in place of `O(1)`. Writing costs `O(log n)` time and `log2 n + 1` new nodes. A full copy per version would be `O(n)` each: for `n = q = 10^5` that is 10^10 numbers.

### Example problem E1: read and write in versions

> **Problem.** Given an array, process `1 v p x` (new version from `v` with cell `p` set to `x`) and `2 v p` (print cell `p` of version `v`).
>
> Limits: `n ≤ 8`, `q ≤ 25` in the tests.
>
> Example: after `1 0 1 6` on `[5]`, version 0 still reads 5 and version 1 reads 6.

**From first reading to a plan.** The version `v` is arbitrary, and not always the newest one. So the history branches. Path copying with values at leaves.

**Testing.** The output was compared with copying the whole array for every write.

{{code: DS-13/versions.contest.cpp region=snippet}}

### Which kind of history do you need?

| Name | Reading | Writing | Example |
|---|---|---|---|
| only the present | newest | newest | normal array |
| **partially** persistent | all versions | only the newest | "What was there on day 17?" |
| **fully** persistent | all | from every version | wiki with branches |
| with undo | newest | newest, and going back | text editor |

The weaker the demand, the simpler the solution.

**Partially persistent arrays** need no tree. Keep for each cell a list of (version, value), sorted by itself, since time grows. Reading: binary search for the last entry with a version `≤ v`: `O(log)` of the length of the list. Writing: append, `O(1)`. Memory: one entry per change.

**Example.** The cell 2 has the entries (0, 6), (1, 9), (5, 3). What did it contain in version 4? The last entry with a version at most 4 is (1, 9): so 9.

**With undo only,** a pile of old values is enough ([[DS-14.02]]).

### All versions known in advance: walk through the tree

If all operations are read before the first answer, there is an even simpler way for the branching history. The versions form a tree: the version `v` is the parent of the one made from it. Go through this tree with a DFS, with **one** normal array:

1. Enter a version: carry out its change, and remember the old value.
2. Answer all queries for this version.
3. Visit all children.
4. Leave it: write the old value back.

Reading now costs `O(1)`, and no tree of nodes is needed. This works for each structure that can undo its last change. In the example: 0, then 1 (cell 2 := 9), then 3 (cell 1 := 4), back (cell 1 := 5), back (cell 2 := 6), then 2 (cell 3 := 1).

> [!pause] Quick check
> In which order are the versions visited if 2 was made from 0 and 3 from 1?
>
> <details class="answer">
> <summary>Answer</summary>
>
> 0, 1, 3, 2 (or 0, 2, 1, 3). Each parent comes before its children.
>
> </details>

### The nodes of the small example

Take the array 1 2 3 4 and three versions: version 1 from 0 with cell 1 := 8, version 2 from 1 with cell 3 := 9, version 3 from 0 with cell 2 := 7. The start tree has 7 nodes: a root, two halves, four leaves.

| version | new root's left half | new root's right half | cells |
|:---:|---|---|---|
| 0 | L0 (1, 2) | R0 (3, 4) | 1 2 3 4 |
| 1 | L1 (8, 2), new | R0, shared | 8 2 3 4 |
| 2 | L1, shared | R2 (9, 4), new | 8 2 9 4 |
| 3 | L3 (1, 7), new | R0, shared | 1 7 3 4 |

Each version makes a new root, a new half and a new leaf: 3 nodes. In all `7 + 9 = 16`. The leaf with the 2 is used by L0 and L1, the leaf with the 4 by R0 and R2. Four full copies would have 16 cells as well. So for four cells nothing is gained. With 10^5 cells, it is 18 nodes in place of 10^5 numbers.

This also shows when copying is the better choice: for small arrays (up to about 30 cells), a plain copy per version is shorter, faster and hardly larger.

### Other structures from a versioned array

**A pile (stack).** It does not even need an array. Each version is a pointer to the top element, and each element knows the one below. `push` makes a new element whose lower neighbour is the old top. `pop` gives the version of the lower neighbour. Everything in `O(1)`, and all versions remain. This is the simplest persistent structure of all, and worth remembering: a **linked list to which one only adds at the front**.

**Example.** `push 5` gives A = (5). `push 7` on A gives B = (7, A). `push 2` on A gives C = (2, A). `pop` on B gives A again. The element 5 exists once and belongs to three versions.

**A queue.** With a versioned array and the numbers of its first and last place. Or with binary lifting on the linked list: the first element is the ancestor of the last one, `length − 1` steps up ([[TR-03]]).

**A DSU.** Parents and sizes as versioned arrays, without path compression: `find` costs `log n` steps with `log n` each ([[DS-13.04]]).

**A hash comparison of versions.** If each node stores a hash of its subtree, two versions can be compared in `O(1)`. And the first cell in which they differ is found in `O(log n)`: go left if the left hashes differ, otherwise right. So one can sort versions in dictionary order, although each one has 10^5 cells. This trick solves problems like "find the smallest sum of powers of two on a path", where the distances themselves are numbers with 10^5 binary digits.

### Wider nodes

If one reads often and writes rarely, a tree with 16 or 32 children per node is better. Then the tree for 10^6 cells has only 4 levels. Reading costs 4 steps, writing copies `4·32` numbers. Programming languages in which data are never changed (such as Clojure and Scala) use just this for their lists. In contests, the binary version is usual, because it is shorter.

### Where the picture breaks

> [!picture] Where the wiki differs
> A wiki stores who changed what. Our structure stores only states.
>
> | The picture suggests | What is true |
> |---|---|
> | the newest version is something special | all versions are equal; "newest" is just the last number |
> | you can see what was changed | only by comparing two versions |
> | two branches can be merged | there is no such operation here |
> | reading is free | it costs a way through the tree: `log2 n` steps in place of one |

### Mistakes and misconceptions

> [!watch] Copying the array "because `n` is small"
> With `n = 1000` and `q = 10^5` that would be 10^8 numbers: 800 MB.

> [!watch] Giving the first change the number 0
> Version 0 is the untouched array. If your list of roots begins with the first change, "go on from version 1" leads to the second change. Store the root of the initial array first; then the numbers fit.

> [!watch] Overlooking that reading creates a version too
> "Every operation creates a new version": then a mere question also gets a number. If you store roots only for writes, version 5 of the statement is number 3 for you. For a question append the old root once more; that costs nothing.

> [!watch] Lists per cell although versions branch
> Cell 2 has the entries (version 1: 8) and (version 2: 9). Version 3 was made from version 1. "The last entry up to 3" gives the 9 from a different branch. This simple method works only if each version follows the one before it.

> [!watch] Recursion through a long chain
> In the DFS over the versions, the depth can be 10^5. Use a list of your own as a stack, or increase the stack.

> [!watch] Undoing the change too early
> In the tree of versions, version 3 builds on version 1. If you undo the change of 1 before you visit 3, then 3 begins with the initial array, and cell 1 has its old value. Order: make the change, answer, visit all children, undo.

> [!watch] A reference into a growing list
> `nodes[x].left = write(...)`: the call adds nodes, and the list may move in memory. The left side then points to the old place, and the new number gets lost. First `int c = write(...)`, then `nodes[x].left = c`. Small tests rarely show it.

### Check yourself

**1. Compute by hand.** The array 1 2 3. Version 1 = version 0 with cell 1 := 8. Version 2 = version 1 with cell 3 := 9. Version 3 = version 0 with cell 2 := 7. What does version 3 contain?

<details class="answer">
<summary>Answer</summary>

1 7 3. It builds on version 0 and knows neither the 8 nor the 9.

</details>

**2. Compute by hand.** How many nodes are there in all, for `n = 4` cells and 3 writes?

<details class="answer">
<summary>Answer</summary>

`7 + 3 · 3 = 16`. The first tree has 7 nodes, and each write copies one path from the root to a leaf, which is 3 nodes.

</details>

**3. Predict.** A write puts the same value into the cell that was already there. How many new nodes?

<details class="answer">
<summary>Answer</summary>

Just as many: `log2 n + 1`. The code does not compare.

</details>

**4. True or false.** For a partially persistent array, binary search in lists is faster than the tree.

<details class="answer">
<summary>Answer</summary>

True in most cases: the lists are short, and writing is `O(1)`.

</details>

**5. Find the bug.** In the DFS over versions, the old value is remembered in a global variable.

<details class="answer">
<summary>Answer</summary>

It is overwritten by the children. The old value belongs into the call itself, as a local variable or on a pile.

</details>

**6. What changes if.** a version is made by changing **two** cells?

<details class="answer">
<summary>Answer</summary>

Two writes one after another. Enter only the second root in the list of versions.

</details>

**7. Explain it back.** Why do the versions form a tree and not just a chain?

<details class="answer">
<summary>Answer</summary>

Each version has exactly one origin, but several versions can arise from the same one.

</details>

### Change one thing

The operation "copy the cells `a … b` from version `u` into version `v`" is added. Predict whether the tree can do that quickly.

Yes, and beautifully. All versions have the same shape. So build a new tree: subtrees that lie completely in `a … b` are taken from `u`, completely outside from `v`. Only the nodes at the two borders are new: `O(log n)`. No cell is touched.

### Quick recap

- Array in the leaves; writing copies a path, reading walks down.
- First clarify: partially, fully persistent, or only undo?
- Only reading old states: a list per cell with binary search.
- All known in advance: DFS over the tree of versions with one array.
- From versioned arrays come piles, queues, DSUs with a history.

---
id: DS-13.01
title: "A persistent segment tree by copying one path"
level: L6
hard: false
prereqs: [DS-09]
cues: ["persistent segment tree", "path copying", "old versions", "query a previous version", "new root per update", "immutable tree"]
---

> [!story] The architect's drawings
> An architect draws a house on transparent sheets: one sheet per floor. The client wants a second version in which only the kitchen is different. Does she draw all floors again? No. She draws one new sheet, puts it together with the old ones, and now has two complete plans. Neither of them spoils the other.
>
> A persistent structure does the same. It keeps **all** earlier versions, although each new version costs only a few new sheets.

### The picture: a new path, everything else is shared

> [!picture] Old and new plan
> A change concerns only one leaf. So only the nodes above this leaf look different. All others can be used by both versions.
>
> | For the architect | In the program |
> |---|---|
> | the complete plan | a root: `root[version]` |
> | the changed sheet | a copied node |
> | the sheets that remain the same | shared subtrees |
> | never erasing anything on an old sheet | nodes are not changed after they have been made |
> | the cover with the number of the plan | the list of the roots |

![An update copies the nodes from the root to one leaf and shares the rest.](img/path.svg)

### The idea in plain words

In a normal segment tree ([[DS-08]]), a change overwrites the nodes on the way from the root to one leaf. There are only about `log2 n` of them. Now do not overwrite them, but make a **copy** of each and change the copy. The copy of the root is the entrance to the new version. The old root still leads to the old nodes. All subtrees beside the path are used by both.

### A tiny example by hand

Four cells; cell 3 changes:

{{trace: DS-13/path.trace.md}}

The new root points to the old left half `A` and to the copy of `B`.

> [!pause] Predict first
> How many new nodes does a change need with 1024 cells?
>
> <details class="answer">
> <summary>Answer</summary>
>
> 11: one per level, `log2 1024 + 1`. The full tree has 2047 nodes.
>
> </details>

### The precise version

A node contains the numbers of its two children and the sum. The nodes stand in one long list `t`. The node 0 is the **empty tree**: sum 0, and both children are 0 again. So an array full of zeros needs no nodes at all.

`add(old, l, r, pos, delta)` returns the number of a new node:

1. Copy the node `old`, and add `delta` to the sum.
2. If it is not a leaf: go into the half with `pos`, and enter the result as the new child.

A query works as in the normal tree, only starting from the wanted root.

{{code: DS-13/path.teach.cpp region=solve}}

The number of the child is first stored in `c`. If one wrote `t[node].left = add(…)`, the list could move in memory during the call, and the address calculated before would be wrong.

### Why it works

**Old versions remain right.** No existing node is changed. So everything that can be reached from an old root looks exactly as before.

**The new version is right.** Along the path, each copy has the right sum: the old one plus `delta`. Beside the path nothing has changed, so the old subtrees fit.

**The empty tree as a node.** The node 0 refers to itself. So one can go down in it as deep as one likes, and always finds the sum 0.

**In one breath.** Only what looks different is written anew, and that is one path.

**Check on the tiny example.** 3 new nodes for 4 cells: `log2 4 + 1` ✓.

### What it costs

Each change: `O(log n)` time and about `log2 n + 1` new nodes. Each query: `O(log n)`. In a local run with 100,000 cells and 100,000 changes, 1,769,022 nodes were made. With 16 bytes each, that is 28 MB. It took 0.03 seconds.

### Example problem E1: sums in old versions

> **Problem.** Version 0 is all zeros. `1 v p d` makes a new version from `v` by adding `d` at `p`; `2 v a b` prints a range sum in version `v`.
>
> Limits: `n ≤ 8` and `q ≤ 25` in the tests; in contests `10^5`.
>
> Example: add 5 to cell 1 of version 0, then ask version 1: 5.

**From first reading to a plan.** Old versions are asked **and** changed further. Keep a list of roots, one per version.

**Testing.** The output was compared with keeping a full copy of the array for every version, with branching versions and large values.

{{code: DS-13/path.contest.cpp region=snippet}}

### Four changes, node by node

Four cells, at the start all 0. One after another, add 1 to each of the cells 1 to 4, always beginning from the newest version.

| version | new nodes | what they are | nodes in all |
|:---:|:---:|---|:---:|
| 0 | — | the empty tree, node 0 | 1 |
| 1 | 3 | root, left half, cell 1 | 4 |
| 2 | 3 | root, left half (again), cell 2 | 7 |
| 3 | 3 | root, right half, cell 3 | 10 |
| 4 | 3 | root, right half (again), cell 4 | 13 |

Look at version 2: its left half has the children "cell 1 from version 1" and "cell 2, new". Version 3 uses the left half of version 2 without any change. Ask for the sum of the cells 1 to 2: version 1 gives 1, versions 2, 3 and 4 give 2 each.

> [!pause] Quick check
> Now version 5 is made from version **1**, with +7 at cell 4. What is the total sum in version 5?
>
> <details class="answer">
> <summary>Answer</summary>
>
> `1 + 7 = 8`. The versions 2 to 4 play no role: the history branches.
>
> </details>

### What a version can stand for

The most useful step is to let a "version" be something other than time.

- **Time:** "What was the sum on day 17?" The direct meaning.
- **A prefix of the array:** version `i` contains the first `i` elements. Then "version `r` minus version `l − 1`" describes a range. This gives the k-th smallest number ([[DS-13.02]]).
- **A limit:** version `x` contains all places with values at most `x`. So the offline method from [[DS-14.01]] becomes an online one: build all versions once, and for a query pick the right one by binary search.
- **A vertex of a tree:** the version of `v` is made from the version of its parent, plus the value of `v`. Then it contains the way from the root to `v`. Here the versions branch like the tree itself.

**An example for the limit.** The values 5 2 7 2. In the order of the values, the places are switched on: 2, 4, 1, 3. Version 0 is empty, version 2 (values up to 2) contains the places 2 and 4, version 3 (up to 5) also 1. "How many values at most 6 lie between the places 1 and 3?" The largest value at most 6 is 5: version 3, and in it the sum from 1 to 3 is 2 ✓ (5 and 2).

### Different values in a range, online

"How many different values lie between `l` and `r`?" For each right end `r`, make a version in which exactly the **last** place of each value up to `r` has a 1. From `r − 1` to `r`: take away the 1 at the previous place of the same value, and set one at `r`. That is two changes per step. The answer is the sum from `l` to `r` in version `r`.

For 1 2 1 3: in version 4, there are ones at the places 3 (value 1), 2 (value 2) and 4 (value 3). The query from 2 to 4: three ones, three different values ✓. The query from 3 to 4: two ✓.

### Range updates

A normal lazy tree ([[DS-09]]) pushes marks down to the children. In a persistent tree, pushing means copying both children each time: the number of nodes grows by a factor of 2 to 4.

It is better to leave the marks where they are: a node says "everything below me gets `+d`", and a query adds up the marks on its way down. The sum of a node then contains only what lies inside itself and below. So a range update copies only the nodes it visits, about `4·log2 n` at most.

### Saving memory

- **A list in place of `new`.** Numbers of 4 bytes are half the size of pointers. And the whole memory is released at once.
- **Reserve beforehand.** `(number of changes)·(log2 n + 2)` nodes. For 2·10^5 changes with `n = 2·10^5` that is about 4·10^6 nodes.
- **`int` in place of `long long`** if only counts are stored: 12 bytes per node in place of 16.
- **Compress the coordinates** ([[SRT-02.04]]): from 30 levels to 17.
- **Several changes in one version.** If only the state after a whole group of changes is needed, nodes made within the same group may be changed directly.

### Where the picture breaks

> [!picture] Where the architect differs
> With transparent sheets, one can still change a sheet by accident. The program must never do that.
>
> | The picture suggests | What is true |
> |---|---|
> | a sheet belongs to one floor | a node can belong to hundreds of versions |
> | an old plan can be thrown away | its nodes may be used by others; usually nothing is released |
> | one can also merge two plans | versions cannot be merged easily; each one arises from **one** older version |
> | the sheets have a fixed order | the versions form a tree, not necessarily a chain |

### Mistakes and misconceptions

> [!watch] Changing a node that already exists
> A single `t[old].sum += delta` spoils all versions that share the node. The mistake shows itself only when an old version is asked.

> [!watch] A reference into a growing list
> `auto& x = t[node]; x.left = add(...);`: the call appends nodes, the list moves, and `x` points to the old memory. The new child is written nowhere. Compute first, `int c = add(...)`, and then write `t[node].left = c`.

> [!watch] Too little memory
> With 200,000 changes and 18 levels, each change makes 19 new nodes: 3.8 million in all. An array for `4n` nodes, as for an ordinary tree, holds 800,000 and is written past its end. Compute changes times (levels + 1), and add the nodes of the first tree.

> [!watch] Counting the versions wrongly
> "Set cell 3" makes a version, "ask cell 3" perhaps not. If your program stores a new root after each line, version 2 of the statement is number 4 in your list. Read what counts as a version, and check it with the sample.

> [!watch] Marking an empty tree with −1
> Then each step down must ask "is there a node?", and one forgotten test reads `t[-1]`. Let node 0 have the sum 0 and point to itself on both sides. It can be walked through like any other.

> [!watch] Pushing lazy marks as usual
> In an ordinary tree a question may push a waiting mark to the children. Here the children belong to old versions as well, and these change their values. Either copy both children before pushing, or leave the mark where it is and add it on the way down.

> [!watch] Building it although everything is known before
> All 200,000 questions are in the input, and nobody demands an answer at once. Sorting them by the right end and using a Fenwick tree needs 200,000 numbers instead of 4 million nodes. Keep versions only if each question depends on the last answer.

### Check yourself

**1. Compute by hand.** 8 cells, 5 changes. How many new nodes?

<details class="answer">
<summary>Answer</summary>

`5·4 = 20`.

</details>

**2. Compute by hand.** The values 1 1 2: which places have a 1 in version 3 for "different values"?

<details class="answer">
<summary>Answer</summary>

The places 2 and 3: the 1 has moved from place 1 to its newest copy.

</details>

**3. Predict.** Two changes at the same cell, one after another, each a new version. How many nodes in all for 4 cells?

<details class="answer">
<summary>Answer</summary>

`1 + 3 + 3 = 7`. The second one copies the copies of the first.

</details>

**4. True or false.** Two versions can have the same root.

<details class="answer">
<summary>Answer</summary>

True, if a version was made without any change. Then only the number of the root is entered twice.

</details>

**5. Find the bug.** After each change a program writes `root[version] = add(root[version], …)`, although `version` is the old one.

<details class="answer">
<summary>Answer</summary>

The entrance to the old version is lost. The new root must be **appended** to the list.

</details>

**6. What changes if.** the operation is "set to `x`" in place of "add"?

<details class="answer">
<summary>Answer</summary>

The leaf gets the value `x`, and the sums above are calculated anew from both children on the way back.

</details>

**7. Explain it back.** Why can an old version never be spoilt by a new one?

<details class="answer">
<summary>Answer</summary>

The new one only makes new nodes. Old nodes are read, and never written.

</details>

### Change one thing

You want to go back in time: "undo the last 3 changes, then go on". Predict how much work that is.

None. The present version is just a number. Going back 3 changes means: continue from the root three places earlier. The undone versions still exist, so even "redo" is free.

### Quick recap

- A change copies one path: `log2 n + 1` nodes. The rest is shared.
- A list of roots, one per version; old nodes are never changed.
- Node 0 as an empty tree that refers to itself.
- "Version" can mean time, prefix, limit or a vertex of a tree.
- Marks stay where they are; memory: changes × levels × 16 bytes.

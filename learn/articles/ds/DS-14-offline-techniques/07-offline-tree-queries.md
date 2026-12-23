---
id: DS-14.07
title: "Offline tree queries"
level: L6
hard: false
prereqs: [DS-14.06]
cues: ["offline subtree queries", "small to large merging", "distinct values in subtree", "merge sets", "DSU on tree"]
---

> [!story] The family archive
> Every family in a large clan keeps a box with the coats of arms of all its descendants. When two brothers join their boxes, they could make a new one and copy everything. It is wiser to put the contents of the **smaller** box into the larger one. Then each card is only seldom touched.
>
> Questions about the subtrees of a tree are of this kind: "How many different colours are below `v`?", for all `v` at once. Since all questions are known, one can work from the leaves to the root, and throw away what is no longer needed.

### The picture: boxes that are joined

> [!picture] The smaller into the larger
> Each vertex receives the boxes of its children. The large one is taken over, the small ones are emptied into it.
>
> | In the archive | In the program |
> |---|---|
> | a box | the set `bag[v]` |
> | a card | a colour |
> | taking over the larger box | `swap`, costs `O(1)` |
> | emptying the smaller one | inserting each element |
> | the box is full enough: count | `answer[v] = bag[v].size()` |

![Each payment at least doubles the payer's group.](img/tree.svg)

### The idea in plain words

The set of a vertex is its own colour together with the sets of its children. If one always copied everything, a long path would cost `n²` steps. But if the larger set stays where it is, each element moves rarely: after each move, it lies in a set at least twice as large.

### A tiny example by hand

{{trace: DS-14/tree.trace.md}}

The root's answer is 2, although there are three vertices: colour 1 occurs twice.

> [!pause] Predict first
> Why must `answer[v]` be noted **before** the box is handed to the parent?
>
> <details class="answer">
> <summary>Answer</summary>
>
> Afterwards it belongs to the parent and receives cards from the brothers.
>
> </details>

### The precise version

Here the parent always has a smaller number than its children. So the vertices from `n − 1` down to 0 are an order "children first".

For `v` from `n − 1` to 0:
1. Insert the colour of `v` into `bag[v]`. The boxes of all children have already arrived.
2. `answer[v]` = size of `bag[v]`.
3. Hand over to the parent `p`: if `bag[p]` is smaller, swap. Then insert the elements of the smaller one.

{{code: DS-14/tree.teach.cpp region=solve}}

For any numbering, first produce an order with a DFS or BFS and go through it backwards.

### Why it works

**The right set.** When `v` is treated, all its descendants have been treated already, since their numbers are larger. So `bag[v]` contains the colours of all of them.

**The cost.** Two boxes `A` and `B` are joined. Behind them stand `a` and `b` vertices of the tree. The joining costs `min(|A|, |B|)` insertions. A box never contains more colours than it has vertices behind it, so this is at most `min(a, b)`. Let each vertex of the **smaller group of vertices** pay for one insertion. After paying, it belongs to a group at least twice as large as before. So each vertex pays at most `log2 n` times. Together there are at most `n·log2 n` insertions.

Note the trick in this proof: the program compares the sizes of the boxes, but the bill is made with the numbers of vertices. Colours can melt together when boxes are joined, vertices cannot.

**In one breath.** Each payment doubles the payer's group, and that cannot happen often.

**Check on the tiny example.** right {1}, left {2}, root {1, 2} ✓.

### What it costs

At most about `n·log2 n` insertions of `O(log n)` each: `O(n·log² n)`. For `n = 200,000`, at most about 3.5 million insertions. In a local run with random colours, a random tree of this size took 0.18 seconds, a path 0.03.

### Example problem E1: colours in the subtree

> **Problem.** Print, for each vertex, the number of different colours in its subtree.
>
> Limits: `n ≤ 12` in the tests; `2·10^5` in contests.
>
> Example: a single vertex answers 1.

**From first reading to a plan.** A question for each subtree, about a property that can be joined. Merge sets upward, smaller into larger.

**Testing.** Compared with collecting each subtree separately.

{{code: DS-14/tree.contest.cpp region=snippet}}

### An example with seven vertices

The root 0 has the children 1 and 2. Vertex 1 has the children 3 and 4, vertex 2 has 5 and 6. The colours of the vertices 0 to 6: 1, 2, 1, 2, 3, 3, 1.

| vertex | box after its own colour | answer | handing over |
|:---:|---|:---:|---|
| 6 | {1} | 1 | to 2: taken over |
| 5 | {3} | 1 | to 2: 1 move, box {1, 3} |
| 4 | {3} | 1 | to 1: taken over |
| 3 | {2} | 1 | to 1: 1 move, box {2, 3} |
| 2 | {1, 3} | 2 | to 0: taken over |
| 1 | {2, 3} | 2 | to 0: 2 moves, box {1, 2, 3} |
| 0 | {1, 2, 3} | 3 | — |

Four moves in all. The answers in the order of the vertices: 3, 2, 2, 1, 1, 1, 1 ✓.

> [!pause] Quick check
> For which tree does no element ever move?
>
> <details class="answer">
> <summary>Answer</summary>
>
> For a path: each vertex has one child, and its box is taken over.
>
> </details>

### Three ways to answer subtree questions offline

**1. Small into large,** as here. Good if the box contains a set, a map or a sorted list. More in [[TR-06]].

**2. The "sack" with one global array.** Keep one array `count[colour]` for all. Go down into the light children first, and clear the array after each one. Go into the heavy child (the largest) last, and do **not** clear. Then insert the light subtrees again. Each vertex is inserted at most `log2 n + 1` times, each time in `O(1)`: `O(n·log n)`, without any sets ([[TR-06.02]]).

**3. Subtree = range.** Write down the vertices in the order of the DFS. Each subtree is then a connected piece ([[TR-04.02]]). Now it is a question about ranges in an array, and everything from [[DS-14.01]] applies: "different values in `[l, r]`", sorted by the right end, with a Fenwick tree: `O(n·log n)`.

For the example: the order is 0, 1, 3, 4, 2, 5, 6 with the colours 1, 2, 2, 3, 1, 3, 1. Vertex 1 has the places 2 to 4, that is 2, 2, 3: two colours ✓.

| Method | suited for |
|---|---|
| small into large | sets, "nearest in value", joining of any lists |
| sack | counts with an easy adding of one element |
| range + sorting | sums, different values, conditions by size |

### Lowest common ancestors, all at once

Given are `q` pairs; for each one, the lowest common ancestor is wanted. If all pairs are known, a single DFS with a DSU is enough (Tarjan, [[TR-03.08]]):

- When the DFS leaves a vertex, unite its group with that of the parent, and note the parent as "ancestor" of the group.
- When it enters `v`, look at all pairs `(v, u)`. If `u` has already been visited, the answer is the ancestor of the group of `u`.

**In the example** with the pairs (3, 4), (4, 6), (5, 2). The DFS visits 0, 1, 3. It leaves 3: the group {1, 3} with the ancestor 1. It enters 4: the pair (3, 4) is due, and 3 lies in the group with the ancestor 1: the answer is 1. Later, 4 and then 1 are left: the group {0, 1, 3, 4} with the ancestor 0. It enters 2, then 5: the pair (5, 2), and 2 is its own ancestor: 2. It enters 6: the pair (4, 6), ancestor of the group of 4: 0 ✓.

**Why is that right?** When `v` is being visited, exactly the vertices on the way from the root to `v` are not finished yet. Each finished vertex belongs to the group of the lowest vertex on this way from which it branched off. That is the common ancestor.

### Questions about the way to the root

"How many vertices on the way from the root to `v` have a value of at most `x`?" Go through the tree with a DFS. On entering a vertex, add its value to a Fenwick tree. On leaving, take it out. At `v`, the tree contains exactly the values on the way from the root to `v`. So answer all questions about `v` at that moment.

For the way from `a` to `b` with the common ancestor `c`: (root to `a`) + (root to `b`) − 2·(root to `c`) + (1 if `c` itself counts). So each path question becomes three questions about ways to the root, plus one test.

**This is rollback again:** entering means "do", leaving means "undo". In the same way, a DSU with rollback, a knapsack row or a hull of lines can go along with the DFS.

### Where the picture breaks

> [!picture] Where the archive differs
> In an archive a box could be kept. Here the box of a child is gone afterwards.
>
> | The picture suggests | What is true |
> |---|---|
> | each family has its own box to the end | only until it is handed over; write down the answer before |
> | the larger **family** has the larger box | the size of the set decides, not that of the subtree; both are allowed, but do not mix them |
> | emptying is a single step | it costs one insertion per element |
> | the way of the cards does not matter | the wrong direction (large into small) makes `n²` out of `n·log n` |

### Mistakes and misconceptions

> [!watch] Large into small
> On a path, each step would then move the whole box. For 200,000 vertices, that is 2·10^10 moves.

> [!watch] Copying where swapping would do
> `bag[p] = bag[v]` copies every element. On a path of 100,000 vertices with different colours that is 5 · 10^9 copies. `swap(bag[p], bag[v])` exchanges only the pointers, in one step.

> [!watch] Not emptying the child's box
> After pouring, the elements stand in both boxes. If the small ones stay, up to `n log n` elements remain in memory, for 200,000 vertices several hundred megabytes. Clear the small box, or replace it by an empty one.

> [!watch] Recursion for deep trees
> A path with 200,000 vertices needs as many calls. An order from a list avoids this.

> [!watch] A numbering in which the parent is not smaller
> Then the simple loop from `n − 1` to 0 is wrong. Produce an order first.

> [!watch] Reading the answer after handing the box over
> After the swap `bag[v]` belongs to somebody else or is empty. Then `size()` gives 0 or the number of a sibling. Note `answer[v]` at the moment when all children are in and before the parent takes the box.

> [!watch] `unordered_set` as the default choice
> Most boxes hold one or two elements. A hash table still reserves buckets for each, and is often slower than a `set`. In addition, prepared inputs can bring all keys into one bucket. Measure before you change it.

### Check yourself

**1. Compute by hand.** A star with the centre 0 and four leaves, all with different colours, also different from the centre: how many moves?

<details class="answer">
<summary>Answer</summary>

Three: the first box is taken over, the other three leaves move once each.

</details>

**2. Compute by hand.** For the seven vertices: how many colours are in the subtree of 2?

<details class="answer">
<summary>Answer</summary>

The colours 1, 3, 1: two.

</details>

**3. Predict.** All vertices have the same colour. How large do the boxes become?

<details class="answer">
<summary>Answer</summary>

Always 1. A set keeps each colour only once.

</details>

**4. True or false.** If all colours are different, each colour moves at most `log2 n` times.

<details class="answer">
<summary>Answer</summary>

True. Then a box has exactly as many colours as vertices behind it, and each move at least doubles its size.

</details>

**5. Find the bug.** A program compares `bag[p].size() < bag[v].size()`, but inserts `bag[p]` into `bag[v]` without swapping back.

<details class="answer">
<summary>Answer</summary>

The result then lies at `v`, and the parent has an empty box.

</details>

**6. What changes if.** the question is "how many colours occur **at least twice**?"

<details class="answer">
<summary>Answer</summary>

A set is no longer enough. Use a map with counts, plus a separate counter that is updated when a count reaches 2.

</details>

**7. Explain it back.** Why does it help that all questions are known?

<details class="answer">
<summary>Answer</summary>

The boxes of the children can be destroyed as soon as their answers are noted. An online method would have to keep all of them, or be persistent.

</details>

### Change one thing

Each vertex has a number `k`, and you want the `k`-th smallest value in its subtree. Predict which method you change least.

In the first method: an ordered set that knows positions ([[DS-15]]). In the third: the DFS order and a persistent tree ([[DS-13]]), or the parallel binary search from [[DS-14.04]]. If you already have the boxes, the first way changes only one line.

### Quick recap

- Work from the leaves to the root, and reuse the largest box.
- At most `n·log2 n` insertions in all.
- Note the answer before handing over; `swap` in place of copying.
- Alternatives: one global array (sack), or DFS order and range questions.
- All LCAs in one DFS; ways to the root with "add on entering, take out on leaving".

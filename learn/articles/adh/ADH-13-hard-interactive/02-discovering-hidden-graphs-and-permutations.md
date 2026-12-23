---
id: ADH-13.02
title: "Discovering hidden graphs and permutations"
level: L8
hard: true
prereqs: [ADH-13.01]
cues: ["discovering hidden graphs and permutations", "hidden graph", "find all edges by queries", "count edges inside a set", "hidden permutation", "reconstruct permutation from differences", "divide and conquer queries", "subtract two query answers"]
---

> [!story] The closed guest list
> At a reunion, some pairs of people have exchanged letters. You cannot see who. The organiser answers one kind of question: "among these people, how many pairs have written to each other?". There are 256 guests and about 256 pairs. Can you name every pair without asking about all 32,640 of them?

The first plan asks about each pair of guests separately. It works and it is hopeless: `n(n-1)/2` questions, almost all answered "0".

The reply is a number, not a yes or no. A number can be **subtracted**, and that changes everything. When the hidden object has few parts compared with the number of places they could be, you search for the parts, not the places.

### The picture: a meter on a fuse box

> [!picture] Finding the live sockets
> A meter tells you how much current a chosen set of fuses draws. To learn what one new appliance adds, you read the meter with and without it.
>
> | In the house | In the problem |
> |---|---|
> | switching on a set of fuses | asking about a set `S` |
> | the meter reading | `count(S)`, the edges inside `S` |
> | adding one appliance | adding vertex `v` |
> | the rise in the reading | edges from `v` into `S` |
> | testing half the sockets | splitting `S` in two |

![A set with one internal edge. Adding a vertex v raises the count from 1 to 3, so v has two neighbours in the set.](img/02.svg)

**Where the picture breaks.** A meter reads instantly and costs nothing. Here every reading is a counted question, so you must remember readings and never repeat one.

### The idea in plain words

Bring the vertices in one at a time. For each new vertex, ask how many earlier vertices it is joined to. If none, move on. Otherwise split the earlier vertices into halves, count how many neighbours are on the left, and derive the right count by subtraction. Follow only the halves that hold a neighbour.

### A tiny example by hand

There are six vertices and five hidden edges. Before reading, predict how the program learns how many neighbours vertex 3 has among 1 and 2.

{{trace: ADH-13/graph.trace.md}}

Question 2 counts inside `{1, 2, 3}` and gets 1, the same as `{1, 2}` in question 1. The difference is 0, so vertex 3 has no earlier neighbour. Nothing else is asked for it.

> [!pause] How many neighbours does vertex 5 have in 1..4, from questions 3 and 4?
> <details class="answer">
> <summary>Two readings subtracted</summary>
>
> `count({1..5}) - count({1..4}) = 2 - 1 = 1`.
>
> </details>

### The precise version

Vertices are `1..n`. `count(S)` is the number of edges with both ends in `S`.

- `links(v, [l, r]) = count([l, r] ∪ {v}) - count([l, r])`, for `v > r`.
- `split(v, [l, r], k)` knows that `v` has exactly `k` neighbours in the block.
  1. If `k = 0`, return.
  2. If `l = r`, record the edge `l - v`.
  3. Otherwise ask `left = links(v, [l, mid])`, then split both halves with `left` and `k - left`.

Block counts `count([l, r])` are stored the first time they are asked.

{{code: ADH-13/graph.hpp region=finder}}

{{code: ADH-13/graph.teach.cpp region=solve}}

### Why it works

> [!why] One sentence
> Each call knows the exact number of neighbours in its block, so it descends only into blocks that hold one and stops exactly at the neighbours.

**Invariant.** In `split(v, [l, r], k)`, `k` is the true number of neighbours of `v` in `[l, r]`. It holds for the first call by the subtraction. For the children, `left` is true by subtraction, and the two halves partition the block, so `k - left` is true.

**Completeness.** A neighbour `u < v` lies in the first block, and in exactly one half at every split. That half has a positive count, so the recursion follows it down to `[u, u]`.

**Soundness.** A leaf is recorded only with `k > 0`, so it really is a neighbour. Each edge is found once, when its larger end is processed.

**Question count.** Each vertex needs at most 2 questions to find its degree among earlier ones. Each neighbour accounts for at most `⌈log₂ n⌉` splits, and each split costs at most 2 questions. The total is at most `2(n-1) + 2m⌈log₂ n⌉`.

The stored readings only reduce the real number. The second table of the trace shows it well inside the bound. It also shows a warning: with 8,000 edges on 256 vertices the method still asks 22,676 questions, nearly as many as all pairs. Use it when the graph is **sparse**.

### The second picture: a search party with a counter

> [!picture] Counting heads in each wing
> A warden knows how many guests are missing from a hotel. A runner counts one wing. The other wing's number is the total minus that count, with no second visit.
>
> | In the hotel | In the problem |
> |---|---|
> | the number missing | `k` |
> | sending a runner to the east wing | asking about the left half |
> | the west wing's number | `k - left`, free |
> | an empty wing | a block with no neighbour, dropped |

**Where the picture breaks.** A runner can see which guest is missing. A query only counts, so you must reach a block of size one before you know a name.

This is the same free half that [[ADH-09.02]] used for counting lamps. The new idea is making the count itself by subtraction.

### What it costs

`O(n + m log n)` questions. The program also stores up to `O(n + m log n)` block counts and builds each query set in `O(n)`, so printing the sets dominates the time. If the judge accepts a range as two numbers, the output shrinks to a few digits per question.

**Order of the vertices.** Any order works. Processing vertices in order keeps every block a prefix interval, which makes the stored readings reusable.

### Example problem E1: a permutation from differences

> **Problem (interactive).** A hidden permutation `p` of `1..n`, `n ≤ 1000`. `? i j` returns `|p_i - p_j|`. Find `p`, or `n + 1 - p` position by position, within `2n - 3` questions.

You cannot do better than that choice: replacing every `p_i` by `n + 1 - p_i` leaves every difference unchanged.

**The idea.** Find a position holding 1 or `n`. From such an anchor, a difference determines the value. Which position is farthest from position 1? Its value is either 1 or `n`, because the farthest number from any number on a line is one of the two ends.

{{trace: ADH-13/diff.trace.md}}

The first `n - 1` questions alone leave 8 permutations. Each position could be above or below `p_1`, subject to every value appearing once. The anchor removes all the doubt except the mirror.

{{code: ADH-13/diff.teach.cpp region=solve}}

**Count.** `n - 1` questions from position 1, then `n - 2` from the anchor, since the pair `(end, 1)` is already known: `2n - 3`.

### Example problem E2: a permutation by comparisons

> **Problem.** `? i j` says whether `p_i < p_j`. Recover `p`.

This is sorting. Sort the positions with the comparison as the question, then assign 1, 2, 3, … in sorted order. Binary insertion uses at most `Σ⌈log₂ k⌉` comparisons for `k = 1..n`. No method can beat `⌈log₂ n!⌉`, about `n log₂ n - 1.44n`. Keep `std::sort` for an easy limit. Count comparisons when the limit is tight, because it does not promise a number.

### Example problem E3: finding one edge

> **Problem.** `count(all) > 0`. Report one edge.

Find the smallest `r` with `count([1, r]) > 0` by binary search. Vertex `r` must be an end of an edge. Then search for its partner in `[1, r - 1]` with `links`. That is about `log n` questions for `r` and at most `2 log n` for the partner.

### How far from the floor?

Before trying to improve a method, ask what any method must pay. Take 256 vertices and 256 edges. There are `C(32640, 256)` possible graphs, so naming one needs about 2,150 bits. Each reply is a number from 0 to 256, which carries at most about 8 bits. So every method needs at least about 270 questions.

The method above used 2,644. The gap has a clear cause. Most of its replies are not spread over 257 values. A split with one neighbour in the block can only answer "left" or "right", which is one bit. Closing the gap needs sets chosen so that replies are far more varied. Such methods exist in research papers, and contests rarely ask for them. Read the limit: if it is near `m log n`, subtraction is what was intended.

> [!pause] A graph has 1,000 vertices and one edge
> About how many questions must any method ask, if replies are only 0 or 1?
> <details class="answer">
> <summary>Bits for one pair out of 499,500</summary>
>
> At least 19, since `2^19 = 524,288`. Finding one end by binary search and then its partner costs about 20 to 30, so the simple method is close.
>
> </details>

### When the reply is only yes or no

Suppose `has(S)` says whether `S` contains any edge. Subtraction is gone. You can still find one edge. Binary search the smallest prefix `[1, r]` with an edge. Vertex `r` is an end. Then binary search inside `[1, r - 1]` for its partner, asking about a range together with `r`.

That second step has a catch. The range must hold no edge of its own, or a "yes" tells you nothing about `r`. Here it is automatic, because `[1, r - 1]` is edge-free by the choice of `r`. Finding **all** edges needs the same care: keep the vertex set split into groups with no internal edge, and search between a vertex and one group at a time.

### Where the picture breaks

> [!picture] Limits of subtraction
> | The story suggests | What is true |
> |---|---|
> | any reply can be subtracted | only replies that **add**: counts and sums |
> | the meter is exact | a reply "is there at least one edge?" cannot be subtracted |
> | halving always pays | only when the parts are few |

With a yes-or-no reply ("does `S` contain an edge?"), the free half disappears. You must ask both halves, and you may need to find an independent set first.

### Mistakes and misconceptions

> [!watch] Forgetting to subtract the block's own edges
> `count([l, r] ∪ {v})` includes edges inside `[l, r]`. Input: a triangle. For vertex 3 the raw reading is 3, but it has only 2 neighbours.

> [!watch] Asking about both halves
> You know that `v` has 3 neighbours in the block, and the left half has 1. The right half then has 2, without a question. If you ask anyway, each step costs twice as much, and the limit of questions is broken. Compute `k - left`.

> [!watch] Going into empty blocks
> A block of 512 vertices holds none of the neighbours, and you still split it. Then 511 useless questions follow, one for each split below. You know the count `k` before you ask: for `k = 0` return at once.

> [!watch] Asking about a single vertex
> A set with one vertex has no edge inside, so the answer is 0 before you ask. For 1,000 vertices these empty questions can cost 1,000 of your budget. Return 0 for sizes 0 and 1.

> [!watch] Using the method on a dense graph
> With `m` near `n²/2`, `m log n` is worse than asking all pairs. Compute both before choosing.

> [!watch] Claiming one answer when two are possible
> You learn only the differences `|p_i − p_j|`. For `1 3 2` and its mirror `3 1 2` they are all the same, so no question can tell the two apart. Look at the output rule: often it demands `p_1 < p_2`, or accepts both.

> [!watch] Choosing the anchor as the farthest from the wrong reference
> The farthest position from position 1 holds an end. The position with the *largest reply to anything* must be computed from actual replies, not guessed.

### Check yourself

**1.** `count(S) = 4` and `count(S + v) = 4`. What do you know?

<details class="answer">
<summary>Subtract</summary>

`v` has no neighbour in `S`: the count would have grown otherwise.

</details>

**2.** How many questions can the permutation method use for `n = 1000`?

<details class="answer">
<summary>Two sweeps minus the shared pair</summary>

`2 · 1000 - 3 = 1997`: about two questions for each of the other places.

</details>

**3.** True or false: the farthest position from position 1 holds `n`.

<details class="answer">
<summary>Which end is farther?</summary>

False. The farthest value from `p_1` is one of the two ends of the scale, 1 or `n`. If `p_1` is large, 1 is farther away. Which one it is, a question cannot tell.

</details>

**4.** A graph is a path of 200 vertices. Estimate the bound.

<details class="answer">
<summary>n = 200, m = 199, log = 8</summary>

`2 · 199 + 2 · 199 · 8 = 3582`, against 19,900 pairs.

</details>

**5.** What changes if the reply counts edges with **at least one** end in `S`?

<details class="answer">
<summary>Complement</summary>

That is `m - count(V \ S)`. Knowing `m` from one query of the empty complement, you recover `count` of any set.

</details>

**6.** Why is `k - left` never negative?

<details class="answer">
<summary>The halves partition</summary>

`left` counts neighbours in a part of the block, so it cannot exceed `k`, provided the replies are honest.

</details>

**7.** Which technique fits "sum of hidden values in a range, find the few non-zero ones"?

<details class="answer">
<summary>Same search</summary>

Split the range in halves. Ask for the left sum, and compute the right one as total minus left. Parts with the sum 0 contain nothing (all values are at least 0), so skip them. Only the ways to the few non-zero places cost questions.

</details>

### Variants and extensions

Change one thing: the replies give a **sum of edge weights**. The same subtraction works, but a zero sum no longer means "no edges" if weights can be negative. Then you cannot prune. Another variant hides a tree with distance queries, treated in [[ADH-13.07]].

### Quick recap

- Replies that add can be subtracted, so one part is free.
- Search for the few hidden things, not the many places.
- Store every reading; never pay twice.
- Some secrets are only fixed up to a symmetry. State it.

---
id: SRC-10.04
title: "Divide and conquer on trees: centroid decomposition"
level: L7
hard: false
prereqs: [SRC-10.03]
cues: ["centroid decomposition", "paths in a tree", "count pairs within distance", "small to large", "DSU on tree"]
---

> [!story] The meeting point
> A delivery service has depots in the villages of a country whose roads form a tree. For how many pairs of villages is the way at most `k` roads long? With 100,000 villages there are five billion pairs.
>
> In an array one would halve. What is the "middle" of a tree? If you take any village and cut the tree there, one of the parts may still be nearly as large as the whole. In a country that consists of one long road, cutting at the end removes just one village.

But every tree has a village where each part has at most half of all villages.

### The picture: cut where it hurts most

> [!picture] The balance point
> Look for a village from which no direction contains more than half of the country. Handle all ways through it. Then remove it and do the same in each part.
>
> | In the country | In the program |
> |---|---|
> | the balance point | the **centroid** `v` |
> | the parts after removing it | the trees at its neighbours |
> | ways through the balance point | combining two depths from different parts |
> | ways inside one part | the recursion |
> | removed villages | `removed[v] = 1` |

![Every path is counted at exactly one centroid](img/centroid.svg)

### The idea in plain words

Each path in the tree belongs to exactly one centroid: the first removed village on it. At this moment, the path runs through the centroid, and its length is the sum of two depths. So the question about **pairs of villages** becomes a question about **pairs of numbers**. That is easy with sorting.

### A tiny example by hand

A star with three leaves, `k = 2`:

{{trace: SRC-10/centroid.trace.md}}

The centroid is the middle. The depths are 0, 1, 1, 1. All 6 pairs have a sum of at most 2.

> [!pause] Predict first
> For a path with 7 villages: which is the centroid, and how large are the parts?
>
> <details class="answer">
> <summary>Answer</summary>
>
> The fourth one. Two parts with 3 villages each.
>
> </details>

### The precise version

A **centroid** of a tree with `s` vertices is a vertex whose removal leaves only parts with at most `s/2` vertices.

1. Compute the sizes of all subtrees from any root.
2. Walk from the root towards the neighbour whose subtree has more than `s/2` vertices, as long as there is one.
3. Collect the depths of all vertices from the centroid. Count the pairs with a sum of at most `k`.
4. Subtract the pairs in which both ends lie in the **same** part: their real path does not run through the centroid.
5. Remove the centroid, and go on in each part.

{{code: SRC-10/centroid.teach.cpp region=solve}}

`pairs` sorts the depths and uses two pointers: if `d[i] + d[j] ≤ k`, then `d[i]` fits with all from `i + 1` to `j`.

### Why it works

**A centroid exists.** Walk as in step 2. When you go from `v` to its child `u`, the size of the subtree of `u` is more than `s/2`. So everything on the other side, the part with `v`, has less than `s/2`. Going back is never necessary, and the subtree becomes smaller with each step. So the walk ends, and at the end no part is larger than `s/2`.

**Each pair once.** Take two villages. As long as both are in the same part, their path lies in it. At some point a village on this path is removed. At that moment the pair is counted, and afterwards the two are in different parts, or one of them is removed.

**Why subtract?** Two villages in the same part with the depths 2 and 2 would be counted with the length 4. But their path may be shorter, because it turns round earlier. This wrong pair is taken out again, and the right one is counted later in the recursion.

**In one breath.** Each path is counted at the first of its vertices to be removed, and there are few levels.

**Check on the tiny example.** 6 pairs, and nothing to subtract, since every part has one vertex. ✓

### What it costs

After each step the parts have at most half the size. So there are at most `log2 n + 1` levels, and on each level every vertex is visited a constant number of times. With sorting: `O(n log² n)`. With counting instead of sorting, since depths are small whole numbers, `O(n log n)`.

### Example problem E1: the depots

> **Problem.** Count the pairs of vertices of a tree with a distance of at most `k`.
>
> Limits in the local tests: `n ≤ 30`.
>
> Example: a star with three leaves and `k = 2` gives 6; `k = 0` gives 0.

**From first reading to a plan.** "Pairs of vertices in a tree", "condition on the path". A DP on the tree with an array of depths per vertex would need `O(n·k)`. For large `k`, the centroid helps.

**Testing.** The distances of all pairs by a search from each vertex. Paths, stars and random trees must be included: paths check the depth of the recursion, stars the subtraction.

{{code: SRC-10/centroid.contest.cpp region=snippet}}

### A path by hand

The path 1–2–3–4–5 with `k = 2`. The centroid is 3, with the depths 0, 1, 1, 2, 2.

- Pairs with a sum of at most 2: 0 with each of the four others, and 1 with 1. That is 5.
- The part {1, 2} has the depths 2 and 1, with the sum 3: nothing to subtract. The part {4, 5} is the same.
- In the recursion, {1, 2} gives one pair, and {4, 5} gives one pair.

Together 7. Check: a path with 5 villages has 4 pairs at distance 1 and 3 at distance 2. ✓ With `k = 3`, the pair (1, 2) would have been counted at the centroid 3 with the wrong length 3, and then subtracted again.

### Two ways to avoid pairs from the same part

**Subtract**, as above. This works for counting.

**Go part by part.** For each part: first compare its vertices with a table of all **earlier** parts, then insert them. This works also for maxima, where nothing can be subtracted: "the longest path with exactly 5 red edges". Make sure that the table is cleared at a cost proportional to the size of the part.

### Which method for which question?

| Question | Method |
|---|---|
| one value per subtree | normal tree DP, [[TR-02]] |
| the same question for each root | rerooting |
| subtree with sets of colours | small to large, `O(n log n)` insertions |
| **all paths** with a condition | centroid decomposition |
| path from `a` to `b` with changes on edges | heavy–light decomposition |
| nearest marked vertex, with changes | centroid **tree** |

**Compared with "small to large".** There, information about a subtree is always related to its top vertex, and merging inserts the smaller set into the larger one. It works if depths can be shifted by an offset. It needs a set per vertex, so usually an additional `log`. For "number of pairs with distance exactly `k`" there is even a trick with arrays by depth that takes `O(n)`.

### The centroid tree

Connect each centroid with the centroid of the part from which it came. The result is a tree with a depth of at most `log2 n`. For two villages `a` and `b`, let `c` be their lowest common ancestor in **this** tree. Then `c` lies on the real path from `a` to `b`, and `dist(a, b) = dist(a, c) + dist(c, b)`.

**Example: "mark a village" and "distance to the nearest marked village".** For each centroid store the smallest distance to a marked village in its part. Marking: go through the at most `log n` ancestors and update them. Asking: go through the ancestors `c` and take the minimum of `best[c] + dist(a, c)`. Each operation takes `O(log n)` if the distances to all ancestors have been stored.

A value from the same part does no harm here: it is only too large, never too small, and the right one is found at another ancestor. For **counts**, on the other hand, you must subtract again, with a second table per part.

> [!pause] Quick check
> Why is the centroid tree useful although its edges are not edges of the real tree?
>
> <details class="answer">
> <summary>Answer</summary>
>
> It has a small depth, and each path of the real tree passes through a known common ancestor. That is all the queries need.
>
> </details>

### Where the picture breaks

> [!picture] Where the country differs
> The balance point is about numbers of villages, not about distances.
>
> | The picture suggests | What is true |
> |---|---|
> | the balance point is the centre of the map | the centre of the longest path is another vertex |
> | there is always exactly one | there can be two, connected by an edge; either works |
> | the parts are equally large | at most half; there can be many tiny ones |
> | removing the point changes the tree | only marks are set; the edges stay in memory |

### Mistakes and misconceptions

> [!watch] Taking any vertex instead of the centroid
> On a path with the end as "middle", there are `n` levels: `n²` steps.

> [!watch] Using the sizes from the level before
> A path of 7 villages was measured from village 1, so village 3 has the stored size 5. The path is split at village 4, and the left part now has only 3 villages. With the old numbers, the "centre" of this part may be one of its ends, and the depth grows. Measure the sizes again in each part.

> [!watch] Not subtracting the pairs from one part
> For the path 1–2–3–4 with the centroid 2, the villages 3 and 4 have the depths 1 and 2. They are counted with the length 3, and later once more with the right length 1. For large `k` the result is 7, but there are only 6 pairs. A result above `n(n − 1)/2` is an easy test.

> [!watch] Wrong depths when subtracting
> The depths of a part must be measured from the **centroid**, so they begin with 1. If they begin with 0, wrong pairs are subtracted.

> [!watch] Going back into removed vertices
> Each function must test `!removed[to]`. If one of them forgets it, it walks through the whole tree again: right results, but `n²` steps.

> [!watch] Clearing an array of size `n` at each centroid
> For `n = 10^5`, every village becomes a centroid once. Clearing 10^5 places each time costs 10^10 steps, although most parts have only a few villages. The answers are right, only the time explodes. Remember the largest depth of this part, and clear only up to there.

> [!watch] Recursion that is too deep
> `measure` and `depths` go down as far as the tree. On a path with 2·10^5 vertices, the stack may overflow.

### Check yourself

**1. Predict.** How many levels are there at most for `n = 10^5`?

<details class="answer">
<summary>Answer</summary>

17, since `2^16 < 10^5 < 2^17` and each part has at most half of the villages.

</details>

**2. Compute by hand.** A path with 4 vertices, `k = 2`. How many pairs?

<details class="answer">
<summary>Answer</summary>

5: three pairs at distance 1 and two pairs at distance 2. The two ends are 3 apart.

</details>

**3. True or false.** The centroid of a tree is always the vertex of the largest degree.

<details class="answer">
<summary>Answer</summary>

False. Put a star at the end of a long path: the centroid can lie on the path.

</details>

**4. Find the bug.** A program finds the centroid by minimising the sum of distances to all vertices, with a search from every vertex.

<details class="answer">
<summary>Answer</summary>

The result is right (the two properties are equivalent), but it takes `n²`. One pass with sizes is enough.

</details>

**5. What changes if.** edges have lengths?

<details class="answer">
<summary>Answer</summary>

The depths become sums of lengths. Sorting and two pointers stay. Counting arrays are no longer possible for large lengths.

</details>

**6. Compute by hand.** For the star with 3 leaves, what is subtracted with the version "depths from the centroid"?

<details class="answer">
<summary>Answer</summary>

Each part has the list [1]. It has no pairs. So 0 is subtracted.

</details>

**7. Explain it back.** Why is a path counted exactly once?

<details class="answer">
<summary>Answer</summary>

It is counted at the moment when the first of its vertices is removed. Before that it lies completely in one part, afterwards it is cut.

</details>

### Change one thing

Count the pairs whose path length is a **multiple of 3**. Predict what is stored.

Only three numbers per centroid: how many depths have the remainder 0, 1 and 2 modulo 3. Pairs: `(0,0)` and `(1,2)`. No sorting, so `O(n log n)`.

### Quick recap

- Every tree has a vertex whose removal leaves parts of at most half the size.
- Each path is handled at the first of its vertices to be removed.
- Path condition becomes pair condition on depths.
- Avoid pairs from the same part: subtract, or go part by part.
- The centroid tree answers questions with changes in `O(log n)` steps.

---
id: DS-15.05
title: "Augmented trees (order statistics, interval trees)"
level: L6
hard: true
prereqs: [DS-15.01, DS-08.02]
cues: ["augmented tree", "augmented data structure", "order statistic tree", "rank and select", "interval tree", "find an overlapping interval", "booking clashes", "maximum endpoint in subtree", "dynamic intervals insert delete"]
---

> [!story] The shared meeting room
> A company has one large room and many requests: "Is anyone using it between 14:10 and 15:00?" Bookings are added and cancelled all day. There can be 200,000 of them, with times given as large integers.
>
> Scanning every booking for each question takes 4 · 10^10 checks. Sorting by start time helps a little. But one very long booking that started early can still overlap a question asked much later.

What single extra number on each node would let a search ignore half the tree?

### The picture: report cards, again

[[DS-08.02]] gave every manager a report card built from the cards below. A treap is an org chart too, so it can hand cards up in the same way.

> [!picture] Each manager states the latest finish below them
> Bookings are filed by start time. Each manager also writes on their door the **latest finishing time** anywhere in their team. A visitor who asks about 14:10 can skip a whole team whose door says 13:00.
>
> | In the office | In the tree |
> |---|---|
> | a booking on a desk | a node with `lo` and `hi` |
> | filed by start time | search order on `(lo, hi)` |
> | the number on the door | `max_hi` |
> | written from the two teams below | recomputed in `pull` |
> | skipping a team | not going into that subtree |
>
> **Where the picture breaks:** in an office someone must be told to update the door. In the program, every change already walks back up, and `pull` runs on the way.

> [!picture] A second view: the last bus on a signpost
> At a fork in a road, a sign gives the latest bus from the left branch. If you arrive after that time, the left branch is useless to you. You go right without looking.
>
> | On the road | In the search |
> |---|---|
> | your arrival time | the query's left end `lo` |
> | latest bus on the left | `max_hi` of the left child |
> | "too late, go right" | `max_hi < lo` |
> | "a bus still runs, go left" | `max_hi >= lo` |
>
> **Where the picture breaks:** a bus either catches you or not. An interval also needs a start that is not too late, which the order of the tree handles.

![A tree of seven intervals with the furthest right end written under each, and the path of one query highlighted.](img/05.svg)

### The idea in plain words

An **augmented tree** is a balanced tree where each node stores one more fact about its whole subtree. The rule to choose it: the fact must be computable from the node and its two children. Sizes give ranks and positions. The furthest right end gives overlap search.

### The recipe

[[book:CLRS:640|CLRS §17.2]] gives four steps, in plain terms:

1. choose a balanced tree and its key;
2. choose the extra fact;
3. check that every change can keep the fact right cheaply;
4. write the new queries that use it.

Its theorem says: if the fact in a node depends only on the node and its two children, updates keep it in `O(log n)`. In a treap this is one line of `pull`, called after every link change.

### Order statistics from sizes

With `size` in every node, two queries follow. Here they are on the treap of [[DS-15.01]].

{{code: DS-15/treap.hpp region=order}}

`kth` compares `k` with the size of the left side. `rank` adds a left side plus one each time it turns right. Both walk one path. This is what [[DS-15.03]] gets from the library.

#### A tiny example of order statistics

A treap holds 10, 20, 30, 40, 50, 60, 70. The root is 40, so three keys are on the left. `kth(4)` skips four keys, the left side and the root, and takes position 0 of the right side. `rank(55)` walks right at 40, adding 4, then left at 60, then right at 50, adding 1. The answer is 5.

### A tiny example of overlap search

Intervals are closed: they include both ends. Two intervals overlap when `lo1 ≤ hi2` and `lo2 ≤ hi1`.

> [!pause] Predict first
> The root is [15, 18]. Its left child has `max_hi` 12. A query asks for [9, 9]. Which way do you go?
>
> <details class="answer">
> <summary>Is anything on the left late enough?</summary>
>
> The root does not overlap. The left side reaches 12, which is at least 9, so go left.
>
> </details>

{{trace: DS-15/05.trace.md}}

The second query, [23, 24], falls off the bottom. No interval covers it.

### The precise method

```pseudo
find_overlap(lo, hi):
    v = root
    while v is not empty and v does not overlap [lo, hi]:
        if left(v) exists and max_hi(left(v)) >= lo:  v = left(v)
        else:                                          v = right(v)
    return v
```

### Why one path is enough

> [!why] Going left can never lose an answer
> If the left side reaches far enough and yet holds no overlap, then the right side starts even later.

**What is being proved.** If any interval overlaps the query, the walk finds one.

**Invariant.** If an overlapping interval exists, one exists in the subtree of the current node `v`.

**Going right.** We go right when the left side is empty, or its `max_hi` is below `lo`. Then every left interval ends before the query starts, so none overlaps. The invariant holds.

**Going left.** Some interval `p` on the left has `p.hi = max_hi ≥ lo`. Suppose no left interval overlaps. Then `p` does not overlap, yet ends at or after `lo`. So it must start after the query ends: `p.lo > hi`. Every right interval starts at least as late as `p`, because the tree is ordered by `lo`. So no right interval overlaps either. Going left loses nothing.

**Termination.** Each step goes down one level. When the walk leaves the tree, the invariant says no overlap exists.

**Check.** For [23, 24] the walk went right three times and fell off. A linear scan of the seven intervals also finds none.

> [!pause] One quick question
> Why would ordering the tree by `hi` break the proof?
>
> <details class="answer">
> <summary>Look at the last step</summary>
>
> The step "every right interval starts at least as late" needs order by `lo`.
>
> </details>

### Listing every overlap

To report all of them, do a walk with two cuts. Skip a subtree whose `max_hi` is below `lo`. After the left side, stop if the node's `lo` is beyond `hi`: the node and everything to its right start too late.

{{code: DS-15/interval.hpp region=search}}

With `k` results, this costs `O(min(n, (k + 1) log n))`.

### The code

{{code: DS-15/interval.hpp region=node}}

`max_hi` of the empty node is `INT_MIN`, so `pull` never needs a test. `insert` and `erase` are the split and merge of [[DS-15.01]], keyed on the pair `(lo, hi)`.

### What it costs

Insert, erase and one overlap search are `O(log n)` expected. Each node takes six integers or so. A linear scan needs `O(n)` per question, 4 · 10^10 in the story. The tree needs about 200,000 · 36 steps, a few million.

### Example problem E1: how many bookings clash

> Bookings are added. Each question gives a time range. Print **how many** bookings overlap it.

The list walk costs time per result, which can be all of them. Count the opposite instead. A booking misses the range exactly when it ends before `lo` or starts after `hi`. Both cannot happen at once. So the answer is `n − (ends before lo) − (starts after hi)`.

Keep two ordered bags from [[DS-15.03]], one of starts and one of ends. Bookings [1, 4], [3, 8] and [9, 12], query [5, 9]. One booking ends before 5. None starts after 9. The answer is 3 − 1 − 0 = 2.

The lesson: augment only when a counting trick will not do.

### A second example: the longest gap

A set of numbers changes, and you want the largest gap between neighbours. Store `min`, `max` and `best_gap` per node. A node's gap is the best of the two children's gaps, the step from the left maximum to the node, and from the node to the right minimum. It is computable from the children, so it can be maintained.

### Which facts can be stored?

Size, sum, minimum, maximum, gcd and the largest right end all combine from two children. The **median** of a subtree does not: knowing two medians does not give the median of the union. Storing each node's **rank** is also a poor choice. One insertion at the front would change the rank of every node. Sizes change only along one path.

### Where the picture breaks

The door number names a time, not a booking. It tells you something may be there, not where. And the search returns **one** overlapping booking, not the earliest or the longest. Finding the earliest needs a slightly different walk.

### Mistakes and misconceptions

> [!watch] Strict tests for closed intervals
> [1, 3] and a query [3, 5] share the point 3. Testing `hi <= lo` as "no overlap" answers 0 instead of 1. Decide whether touching counts, then write one test.

> [!watch] A zero for the empty maximum
> With negative times this prunes wrongly. In one found case, the bookings were all below zero, the query [−12, −9] had a hit, and the program said none. Use `INT_MIN`.

> [!watch] Comparing with the wrong end
> Going left when `max_hi >= hi` instead of `>= lo` missed a hit for intervals 8..8, 10..12, 15..18, 17..17 and query 11..14.

> [!watch] A stale maximum after erase
> With five bookings, erase one and skip `pull` on the way back. Query 19..22 then answered "none" although a booking overlaps it. The old maximum led the walk the wrong way.

> [!watch] Pruning before the left side
> Testing `t[v].lo > hi` before visiting the left loses results. With [1, 9] and [6, 7], the query [2, 3] listed none instead of [1, 9].

> [!watch] Stopping at the first hit while listing
> Returning after the first match skips the right side. In one found case it listed 1 interval where 2 overlap.

> [!watch] Augmenting with a fact that does not combine
> "Number of distinct values in the subtree" cannot be made from two counts. The two sides may share values. No amount of `pull` fixes that.

> [!booknote] Different trees, same theorem
> [[book:CLRS:644|CLRS §17.3]] builds interval trees on red-black trees and proves the one-path search as its Theorem 17.2. [[book:CLRS:633|CLRS §17.1]] does order statistics, with ranks counted from 1. The argument does not depend on which balancing scheme you use.

### Check yourself

**1. Compute.** Node [5, 8] has children [1, 12] and [10, 11]. What is its `max_hi`?

<details class="answer">
<summary>Take the largest</summary>

12, from the child [1, 12]. The largest of 8, 12 and 11 counts.

</details>

**2. True or false.** `max_hi` of the root is the largest right end of all.

<details class="answer">
<summary>The root's subtree is everything</summary>

True. The subtree of the root is the complete tree.

</details>

**3. Predict.** Query [19, 19] in the trace tree. Is there a hit?

<details class="answer">
<summary>Check each interval</summary>

No. 19 lies between the nearest intervals, [15, 18] and [20, 22].

</details>

**4. What changes if** intervals are half-open, `[lo, hi)`?

<details class="answer">
<summary>Touching no longer counts</summary>

The overlap test becomes `lo1 < hi2` and `lo2 < hi1`, and the prune tests change to match.

</details>

**5. Which technique?** All bookings are known first, then only queries.

<details class="answer">
<summary>Nothing changes</summary>

Sort the starts and ends and use binary search. No tree is needed.

</details>

**6. Explain it back.** Why can `size` be maintained but not stored rank?

<details class="answer">
<summary>Count the nodes that change</summary>

An insertion changes sizes only on one path. It changes ranks of all later items.

</details>

**7. Find the bug.** `pull` uses `max(t[v].hi, t[left].max_hi)` only.

<details class="answer">
<summary>Which side is missing?</summary>

The right child is ignored, so late finishes on the right are invisible.

</details>

### Change one thing

Ask for the **total length** covered by all bookings, as they change. A maximum is not enough: overlaps must not count twice. With coordinates known in advance, use a segment tree of cover counts. Online, store disjoint merged blocks in a `std::map`. The augmented tree answers "does anything overlap", not "how much is covered".

**Book shelf for this lesson.** [[book:CLRS:644|CLRS §17.3, interval trees (PDF 644)]] · [[book:CLRS:633|CLRS §17.1, order statistics (PDF 633)]] · [[book:CLRS:640|CLRS §17.2, the augmentation theorem (PDF 640)]].

---
id: DS-10.04
title: "Merge sort tree"
level: L5
hard: false
prereqs: [DS-08.01, DS-10.03, SRC-03]
cues: ["how many values at most x in a range", "online range counting with no updates", "smallest value at least x in a range", "k-th smallest in a range", "merge sort tree"]
---
> [!story] The marathon desk
> A marathon records the finishing time of every runner in order of bib number. Then the officials ask questions such as "among bibs 4,000 to 9,000, how many finished within 200 minutes?" The next question is chosen after they hear your answer, so you cannot reorder them.
>
> The offline trick of [[DS-10.03]] is closed to you. A count of "values at most x" also cannot be stored in a node, because x changes with every question.

What if a node stored all of its values, sorted? Then for any x, binary search tells you how many are at most x. A question over [l, r] is split into a few nodes, and you search each one.

### The picture: team rosters sorted by height

> [!picture] Every team captain keeps a sorted list
> A school sports day has teams of two, then pairs of teams forming squads of four, and so on. Each captain holds a list of their members' heights, sorted from shortest to tallest. A squad's list is made by zipping together the two team lists, always taking the shorter person next. To answer "how many children in seats 2 to 7 are at most 140 cm?", you visit a few captains, and each one finds the cut point in their list at a glance.
>
> | At the sports day | In the tree |
> |---|---|
> | A captain | A node |
> | Their members, in seating order | The range of the array |
> | Their sorted list of heights | `node[k]` |
> | Zipping two lists | `std::merge`, as in merge sort |
> | Finding the cut point | `upper_bound` |
> | Adding up counts from a few captains | The sum over the covering nodes |
>
> The picture has limits. They are listed under "Where the picture breaks".

![A merge sort tree over 7 2 9 4 4 1 8 3 with each node holding its range in sorted order](img/04.svg)

### The idea in plain words

Build an ordinary segment tree, but give every node a sorted copy of its range. Building is the same work as merge sort, stopping to keep every intermediate list instead of throwing it away. A query for [l, r] visits about two nodes per level and does one binary search in each.

### A tiny example by hand

The array is 7, 2, 9, 4, 4, 1, 8, 3. How many values in indices 1 to 6 are at most 4?

{{trace: DS-10/04.trace.md}}

Four nodes cover indices 1 to 6 exactly. Each counts the values at most 4 in its own list. The total is the answer, 4. Check by hand: indices 1 to 6 hold 2, 9, 4, 4, 1, 8, and the values at most 4 are 2, 4, 4 and 1.

> [!pause] Predict
> What would `upper_bound` with x = 4 return inside node 5, whose list is 4, 9?
>
> <details class="answer">
> <summary>Where is the first value above 4?</summary>
>
> Position 1, pointing at the 9. So one value in that list is at most 4.
>
> </details>

### The precise version

For the node covering a[lo..hi], `node[k]` is the sorted list of those elements, duplicates included. The root covers everything. The leaves hold one element each.

**Build.** For each leaf, the list is that one value. For each inner node, from the bottom up, merge its children's lists. Because both lists are already sorted, merging takes time equal to their total length.

**Count values at most x in [l, r].** Find the covering nodes, as the loop-based tree does in [[DS-08.05]]. In each, add `upper_bound(list, x) − begin`. That is the number of elements not larger than x.

**Smallest value at least x.** In each covering node, `lower_bound(list, x)` gives the first element not smaller than x. Take the minimum of these candidates, or report none.

**k-th smallest in [l, r].** Binary search over the sorted list of **all** values, which is the root's list. For a candidate value v, ask how many in [l, r] are at most v. The smallest v whose count reaches k is the answer.

**Sum of values at most x.** Store beside each list its running totals. Then the sum of the smallest t elements is one lookup.

```pseudo
countAtMost(l, r, x):
    total ← 0
    for each node k in the cover of [l, r]:
        total ← total + (number of values in node[k] that are ≤ x)
    return total
```

### Why it works

**The reason in one breath:** the covering nodes split [l, r] into disjoint pieces, a count over a disjoint union is the sum of the counts, and each sorted piece answers its own count by binary search.

**The lists.** Leaves are sorted. Merging two sorted lists keeps the output sorted and contains every element of both, so every node's list is the sorted copy of its range.

**The cover.** The loop keeps two ends, one level at a time, and takes a node exactly when its parent would reach outside [l, r]. Each index of [l, r] ends up in exactly one chosen node. That is the same argument as for sums in [[DS-08.01]].

**The k-th.** Let c(v) be the number of values in [l, r] that are at most v. It never decreases as v grows, so the first v with c(v) ≥ k is found by binary search. This v occurs in the range: if it did not, c(v) would equal c of the next smaller value, which contradicts v being first.

### What it costs

On each level, the lists together contain every element once. There are about log₂ n levels, so memory is O(n log n) integers and building takes O(n log n). For n = 2·10^5 that is about 3.6 million integers, roughly 14 MB, plus running totals of 8 bytes each if you keep them.

| Operation | Time |
|---|---|
| Build | O(n log n) |
| Count, sum or smallest ≥ x | O(log² n) |
| k-th smallest | O(log³ n) |

For 2·10^5 questions, log² n is about 300, so about 6·10^7 simple steps. The k-th version adds another factor of about 18. That is often fine, but if it is not, look at a value tree with persistence (DS-13).

**No updates.** Changing one value would mean editing a sorted list at every level, and `std::vector` insertion costs O(length). Updates need node **maps** or sets, covered in [[DS-10.07]].

### The code

{{code: DS-10/msort.hpp region=build}}

The query, with a small helper that visits the covering nodes:

{{code: DS-10/msort.hpp region=query}}

{{code: DS-10/msort.hpp region=kth}}

{{code: DS-10/04.cpp region=main}}

It was checked against sorting each range directly, on 1,000 random arrays with 30 mixed questions, plus 3 hand-made inputs with repeated and large values.

`std::merge` writes through `std::back_inserter`, which appends to the node's list. `upper_bound` returns the first element **greater** than x, and `lower_bound` the first element **not smaller** than x. Mixing them up is the commonest bug here.

### Example problem E1: budget shoppers

**The statement.** A shop keeps item prices in the order the items sit on a shelf. Each query names a stretch [l, r] and a budget x. Print how many items in the stretch cost at most x, and what they would cost altogether. The queries arrive one at a time, and each depends on your last answer.

**Why not offline.** The next query is unknown until the previous answer is printed. Sorting is not possible.

**Why not a plain tree.** x is different every time, so no fixed number in a node can help.

**The solution.** A merge sort tree with running totals. For each covering node, take t = number of values at most x, add t to the count and `sum[k][t]` to the total. Both come from one binary search per node.

**Trace one node.** A node holds 2, 3, 5, 9 with running totals 0, 2, 5, 10, 19. For x = 5, `upper_bound` points past the 5, so t = 3. The count gains 3 and the total gains `sum[3]` = 10.

### Where the picture breaks

- **Real captains could ask each other.** Nodes never exchange lists after building. That is why a later change is expensive.
- **A list per captain is a lot of paper.** Every child appears on one list at every level. That is the n log n memory.
- **Heights sorted forget seating order.** Inside one node you can no longer tell which child sat where. That is fine, because the node is only used when **all** of its range is wanted.

### Mistakes and misconceptions

> [!watch] lower_bound where upper_bound is needed
> For "at most x", you want the first element larger than x. Smallest breaking case: one value 5 and x = 5, where `lower_bound` counts 0.

> [!watch] Sorting a set in the node
> A `std::set` drops duplicates. Smallest breaking case: values 3, 3 and x = 3, which counts 1 instead of 2.

> [!watch] Changing only the leaf
> Place 2 changes from 9 to 1. The leaf is right, but the lists above still contain the 9. Questions that use a larger node count wrongly. Changing all lists costs up to `n` steps, so this tree is for arrays that stay as they are.

> [!watch] Running totals without the leading zero
> With `sum = {a, a + b}` the index t no longer means "the t smallest". Start with 0, so that `sum[0]` is the empty total.

> [!watch] A strict test in the k-th search
> `count > k` returns a value one place too high. Smallest breaking case: values 1, 2 and k = 1, which returns 2.

> [!watch] Combining node answers that do not add up
> Medians do not combine. The median of the medians of two nodes is not the median of the range. Only counts and sums add.

> [!watch] Copying lists inside the query
> Passing a `std::vector` by value into the helper copies thousands of numbers per node. Pass by reference, or use the index `k`.

### Check yourself

**1. Build a node.**
The node's children hold 2, 6 and 1, 6, 8. What is its list?

<details class="answer">
<summary>Zip them from the small end</summary>

1, 2, 6, 6, 8. Both sixes stay, because each is an element of its own.

</details>

**2. Count by hand.**
In that list, how many values are at most 6?

<details class="answer">
<summary>Count up to the first larger value</summary>

Four: 1, 2, 6, 6. `upper_bound` points at the 8, index 4.

</details>

**3. Why is memory O(n log n) and not O(n²)?**

<details class="answer">
<summary>Add up one level at a time</summary>

On one level the nodes cover disjoint ranges, so their lists together hold at most n numbers. There are about log₂ n levels.

</details>

**4. Which question needs the third logarithm?**

<details class="answer">
<summary>One that searches over values</summary>

The k-th smallest: an outer binary search over values, an inner cover of O(log n) nodes, each with a binary search.

</details>

**5. Offline or merge sort tree?**
All questions are known, the array is fixed, and each asks how many values at most x lie in [l, r].

<details class="answer">
<summary>Both work, so compare cost</summary>

Both work. Offline sorts questions by x and keeps a Fenwick tree over positions, inserting values in increasing order. It runs in O((n + q) log n) with O(n + q) memory, which is cheaper. The merge sort tree is the choice when questions arrive one at a time.

</details>

**6. Explain it back.**
Why can the k-th search look only at values that exist in the array?

<details class="answer">
<summary>Look at where the count jumps</summary>

The count c(v) changes only at values that occur, so the first v with c(v) ≥ k is always one of those values.

</details>

### Change one thing

Ask for the number of values in [l, r] that lie **between** x and y inclusive. Nothing new is needed: in each covering node, subtract `lower_bound(x)` from `upper_bound(y)`. Or call the "at most" count twice, for y and for x − 1. The second form is shorter but assumes integer values.

The next section turns the idea around: instead of a tree over positions, build one over **values**. That is [[DS-10.05]].

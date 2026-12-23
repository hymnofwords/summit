---
id: DS-10.05
title: "A tree indexed by value"
level: L5
hard: false
prereqs: [DS-10.02, DS-08.04]
cues: ["k-th smallest in a changing collection", "insert and delete numbers, then ask by rank", "sum of the k smallest values", "coordinate compression", "multiset with rank queries", "range add and point query with a difference array"]
---
> [!story] The crate auction
> Crates arrive at a warehouse, each with a price. Some get sold and leave. At any moment the buyer may ask: "what would the k cheapest crates cost me altogether?" A sorted list answers quickly by position, but inserting into the middle of it costs O(n) each time.

Here is the change of view. So far, the leaves of the tree have been **positions** in an array. Now make the leaves be **prices**. Leaf v records how many crates cost v, and what they add up to. Inserting a crate is a point update on one leaf. Asking about the cheapest crates is a walk from the left.

### The picture: a wall of labelled drawers

> [!picture] Drawers sorted by price
> A wall has one drawer for each possible price, in increasing order. A crate's slip goes into the drawer of its price. Above the drawers hang boards. Each board says how many slips are in the drawers below it, and their total. To find the k cheapest, start at the top board and take whole left sections while they fit.
>
> | On the wall | In the tree |
> |---|---|
> | A drawer | A leaf for one value |
> | The slips in it | `cnt` at that leaf |
> | A board above several drawers | An inner node |
> | "How many, and how much?" on the board | `cnt` and `sum` |
> | Dropping a slip in | `change(v, +1)` |
> | Taking whole left sections | The walk in `sumSmallest` |
>
> The picture has limits. They are listed under "Where the picture breaks".

![A tree whose leaves are the values 10 to 80, holding the items 40, 10, 30, 10 and 50](img/05.svg)

### The idea in plain words

Make the value the index. Each node stores facts about all items whose value lies in its stretch of values. Counting items below v becomes a prefix sum. Finding the k-th smallest becomes the walk from [[DS-10.02]]. Keeping two numbers, count and sum, lets the same walk add up prices.

### But the values are huge

A price may be 10^9. A tree with 10^9 leaves does not fit in memory. There are at most as many different prices as there are insertions, say 2·10^5. So number the distinct values that can ever occur, in increasing order, and use those numbers as leaves. This is **index compression** [[book:GCP:147|(p. 135 printed)]].

For values 555, 109 and 8, the sorted list is 8, 109, 555, so their ranks are 0, 1 and 2. The order is preserved: if a < b then rank(a) < rank(b). Distances are not preserved, so a question such as "how far apart are these two" must use the real values.

The catch: you must know every value **before** you build the tree. If all operations arrive in the input, read them all first, collect the inserted values, then process. If values are produced during the run, use a dynamic tree that creates nodes only when needed, part of DS-17.

### A tiny example by hand

Possible values are 10, 20, …, 80. Insert 40, 10, 30, 10, 50. What is the total of the 4 cheapest?

The items in order are 10, 10, 30, 40, 50, so the answer should be 90. The program walked the tree as follows.

{{trace: DS-10/05.trace.md}}

At the root, the left child holds 4 items, which is not more than 4. So all of it is taken: add its sum 90, and nothing is left to take. The walk then continues downwards with 0 still to take, and adds 0 at the leaf.

> [!pause] Predict
> What is the walk's first move for k = 3?
>
> <details class="answer">
> <summary>Does the whole left child fit?</summary>
>
> It does not. The left child holds 4 items and only 3 are wanted, so the walk goes left without taking anything.
>
> </details>

### The precise version

Let `value` be the sorted list of distinct possible values. A node covers a stretch of ranks. `cnt` is the number of items present with a rank in that stretch, and `sum` is the total of their real values.

- **Insert or erase v:** rank = position of v in `value`. Add ±1 to `cnt` and ±v to `sum` on the leaf and every ancestor.
- **How many below rank r:** a prefix count over ranks 0 to r − 1.
- **How many with lo ≤ value ≤ hi:** `below(first rank > hi) − below(first rank ≥ lo)`. `upper_bound` gives the first rank above hi, `lower_bound` the first rank at least lo.
- **k-th smallest:** walk down, going left if the left child's `cnt` is at least k, otherwise subtract and go right.
- **Sum of the k smallest:** walk the same way, but whenever a whole left child fits, add its `sum`, remove its count from k, and go right. At the leaf, add k times the leaf's value.

A leaf may hold several equal items. The last line takes only the k still wanted, not all of them.

### Why it works

**The reason in one breath:** values increase from left to right across the leaves, so "the smallest k items" are exactly the items gathered by taking whole left parts and then a few copies from one leaf.

**Invariant for the sum walk.** At each node, `total` holds the sum of all items in the leaves left of this node, and k items are still wanted from inside the node. It holds at the root with total 0. Suppose the left child has c items. If c ≤ k, all of them are among the smallest, since everything outside the node's left part is larger or already counted. Add their sum, lower k by c, and go right. If c > k, the k wanted items all lie inside the left child, so go left with k unchanged. At the leaf, all items have the same value, so taking k of them adds k · value.

**Counting.** A prefix count over ranks is a range sum in an ordinary tree, correct by [[DS-08.01]].

### What it costs

Let d be the number of distinct values. Sorting them costs O(d log d). Every operation costs O(log d). Memory is O(d), two arrays of 4d entries at most. Sums reach 2·10^5 · 10^9 = 2·10^14, so `sum` is `long long`.

### The code

{{code: DS-10/valtree.hpp region=values}}

{{code: DS-10/valtree.hpp region=ask}}

The driver reads all operations first, then runs them in order:

{{code: DS-10/05.cpp region=main}}

`countBelowRank` climbs from the position just past the range. Each time the current node is a right child, its left brother lies entirely below the rank and is added. The check `r >= size` handles "everything", where there is no such position.

This was compared with a plain sorted vector on 1,000 random operation lists of up to 60 operations each, plus 3 hand-made lists with all equal and very large values.

`std::set` cannot do "k-th smallest" in logarithmic time: its iterators only step one at a time. A library alternative is the policy-based tree of GCC, which DS-15 discusses. The value tree stays within standard C++ and adds sums for free.

### Example problem E1: the median feed

**The statement.** A sensor sends readings one at a time, up to 2·10^5 of them, each at most 10^9 in size. After each reading, keep only the last w of them and print their median, the ((w + 1) / 2)-th smallest.

**Plan.** All readings are in the input, so compress them first. Insert reading i. If i ≥ w, erase reading i − w. Once w readings are present, print `kth((w + 1) / 2)`.

**Cost.** Each step does at most one insert, one erase and one walk, so O(n log n) overall.

**A small case.** w = 3 with readings 5, 1, 9, 2. After the third reading the window is 1, 5, 9, median 5. After the fourth, it is 1, 9, 2, sorted 1, 2, 9, median 2.

### The same tree, turned around: ranges of additions

A related use of an index-based tree is in GCP and CPH [[book:GCP:148|(p. 136 printed)]]. Suppose you must **add** x to every element of [a, b] and read single elements. Keep the difference array, whose value at i is a[i] − a[i − 1]. Adding x to a range changes only two entries: +x at a and −x at b + 1. Reading a[i] is a prefix sum of the differences. So a sum tree or Fenwick tree over differences does both in O(log n). See [[DS-07.02]] for the Fenwick form.

It does **not** give range sums of the changed array directly. Supporting range updates and range queries together needs lazy propagation, the subject of the lazy segment tree article (DS-09).

### Where the picture breaks

- **Drawers for every price cannot exist.** Only compressed values get a drawer, so you must know them in advance.
- **A drawer can hold many slips.** The tree stores a count, not the slips, so it cannot say which crate was which. If identity matters, keep that information elsewhere.
- **Ranks are not prices.** Two neighbouring drawers may differ by one unit or by a billion.
- **Position is gone.** The tree does not know when a crate arrived. Questions about "crates that arrived between l and r" need two dimensions, [[DS-10.06]].

### Mistakes and misconceptions

> [!watch] Collecting only the values from the start
> The drawers are 10, 30 and 50, and later 40 is inserted. `lower_bound` puts it into the drawer of 50, and all sums are 10 too large. Read all operations first, and collect **every** value that ever occurs.

> [!watch] Removing what is not there
> Removing a 20 that does not exist sets its count to −1. The walk to the third smallest then goes past a node with "−1 elements" and ends one place too far. Test the count first.

> [!watch] lower_bound at the upper end
> "Values ≤ hi" needs the first rank above hi. Smallest breaking case: one item 5 and the question [5, 5], which counts 0.

> [!watch] Taking the whole leaf
> At the end of `sumSmallest`, add k copies, not the leaf's `sum`. Smallest breaking case: items 10, 10 and k = 1, where the whole leaf gives 20.

> [!watch] A k out of range
> `kth` on fewer than k items returns a meaningless leaf. Check `1 ≤ k ≤ cnt[1]` first.

> [!watch] Sums in `int`
> Three prices of 10^9 already exceed an `int`. The count in the node is still right, only the sum is wrong, so the walk goes the right way and ends with a nonsense total. Make the sum a `long long`.

> [!watch] One place for each possible value
> Prices up to 10^9 would need 10^9 entries, 4 GB for an `int`. But only as many different prices occur as there are items and questions. Collect and sort them, and use their ranks as indices.

### Check yourself

**1. Compress.**
Values 70, −3, 70, 12. What are the ranks?

<details class="answer">
<summary>Sort the distinct values first</summary>

The list is −3, 12, 70. So 70 has rank 2, −3 has rank 0 and 12 has rank 1.

</details>

**2. Count by hand.**
With items 1, 4, 4, 9, how many lie in [4, 8]?

<details class="answer">
<summary>Two prefix counts</summary>

Two, the pair of 4s. Below the first rank above 8 there are three items, and below rank of 4 there is one.

</details>

**3. What changes to get the sum of the k largest?**

<details class="answer">
<summary>Walk from the other side</summary>

Ask the right child first, take it whole when it fits, then go left. Or compute `sum[1] − sumSmallest(total − k)`.

</details>

**4. True or false, with a reason.**
Compression must keep the original distances.

<details class="answer">
<summary>Which questions use only order?</summary>

False. It only needs to keep the order. Sums still use the real values, stored separately.

</details>

**5. Predict.**
After inserting 3, 3, 3 and erasing 3 once, what is `kth(2)`?

<details class="answer">
<summary>Count copies left</summary>

3, because two copies remain.

</details>

**6. Explain it back.**
Why must the operations be read before building?

<details class="answer">
<summary>The leaves are fixed at build time</summary>

The tree has one leaf per listed value. A value that appears later has no leaf.

</details>

### Change one thing

Replace "the k cheapest" with "the most items you can buy with budget B". Walk down again, but test `sum[left] ≤ B`: if the whole left part fits in the budget, take it, lower B and go right. At the leaf take ⌊B / value⌋ copies, limited to its count. All prices must be positive for this to be correct, since the test relies on sums only growing as you take more.

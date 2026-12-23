---
id: DS-07.03
title: "Counting inversions"
level: L4
hard: false
prereqs: [DS-07.02]
cues: ["counting inversions"]
---

> [!story]
> A warehouse worker returns a list of parcel priorities in the order they were packed. Higher numbers should come later. The supervisor wants to measure how far the packing order is from increasing order by counting every pair of parcels that appear in the wrong order. For a list of two hundred thousand parcels, comparing all pairs is quadratic. A Fenwick tree can summarise how many earlier parcels have each priority rank.

### The picture

> [!picture] A row of counters for previously seen priorities
> Read parcel labels from left to right. Each time you encounter a new priority, look at the counters for priorities strictly greater than it. Those count the earlier parcels that are inverted with the current parcel. Then add the new parcel to its own counter.
>
> | In the situation | In the method |
> |---|---|
> | parcel priority | array value |
> | counter at a sorted rank | frequency of earlier values |
> | greater-priority counters | earlier strictly greater values |
> | accumulated pair count | inversion count |

![The current value contributes one inversion for each larger value already recorded in the frequency table.](img/03.svg)

### The idea in plain words

An inversion is a pair of positions i and j with i less than j and a[i] greater than a[j]. The positions matter. Equal values are not inversions under this strict definition.

Process the array from left to right. When the current value arrives, count how many earlier values are strictly greater. Every such earlier value forms an inversion ending at the current position. Then record the current value. A Fenwick frequency tree lets us find that count using a prefix query.

### A tiny example by hand

For a = [4,1,3,1,2], the distinct sorted keys are [1,2,3,4]. Give them zero-based ranks 0,1,2,3.

| Current value | Earlier values | Earlier <= current | Earlier greater | Total inversions |
|---:|---|---:|---:|---:|
| 4 | none | 0 | 0 | 0 |
| 1 | 4 | 0 | 1 | 1 |
| 3 | 4,1 | 1 | 1 | 2 |
| 1 | 4,1,3 | 1 | 2 | 4 |
| 2 | 4,1,3,1 | 2 | 2 | 6 |

> [!pause] Why does the second occurrence of one not add an inversion with the first one?
> Compare equal values using the definition of an inversion.

Both have value one, so the earlier one is not strictly greater. There are only two greater earlier values, four and three. The total is six.

Check by explicitly listing all pairs: the first value four is greater than every later value, adding four. The value three at index two is greater than the later one and two, adding two. Other pairs contribute zero. This independent enumeration confirms six.

### The precise version

A frequency array indexed directly by input values may be impractical when values are negative or as large as 10^18. Use **coordinate compression**. Copy the array, sort the copy, erase duplicate keys. Each original value x maps to its position in the distinct sorted list, found by lower_bound.

Compression preserves all comparisons: if x<y then rank(x)<rank(y); if x=y their ranks coincide. It does not preserve numeric differences. For inversion counting we only need the comparison relationship, so compression is safe.

Initialise a Fenwick tree with one counter per distinct key. Keep processed=0. For each value x, find its rank. The count of previous values at ranks zero through rank(x), inclusive, is prefix(rank+1). The number of greater previous values is processed-prefix(rank+1). Add this to the inversion answer. Then add one to the Fenwick counter at rank and increase processed.

{{code: DS-07/range.hpp region=inversions}}

The Fenwick prefix interface is the same as the previous lesson.

{{code: DS-07/range.hpp region=fenwick}}

If the task counts non-strict pairs with a[i]>=a[j], subtract the number of earlier strictly smaller values, which is prefix(rank). This includes equal values in the count. Check the precise inequality before implementing.

You can instead process from right to left, count earlier-in-the-scan values that are strictly smaller than the current one, and add each value to the frequency tree. In that traversal, the earlier-in-the-scan items are actually later original positions. Prefix(rank) counts the required strictly smaller values. Both directions produce the same inversion count under their own invariants.

### Why it works

Prove the compression first. Sorting distinct keys orders them according to the same comparison used by the inversion definition. Every input value occurs exactly once in the key list. Its compressed rank therefore preserves strict order and equality. Counting rank comparisons is equivalent to counting value comparisons.

Before processing original index j, maintain the invariant that the Fenwick tree contains the exact multiplicity of every rank among positions zero through j-1. Initially no positions have been processed and every counter is zero, so the invariant holds.

Let x=a[j] have rank r. Prefix(r+1) sums all frequencies at ranks zero through r. By the compression property, these are precisely the earlier positions whose values are at most x. Every earlier position belongs either to that group or to the group with values strictly greater than x. There are j earlier positions in total. Therefore j-prefix(r+1) equals the number of greater earlier positions, which is the number of inversions with second index j.

Adding one to the frequency at rank r extends the invariant to include j. An inversion has a unique second index. Summing over all j counts each inversion exactly once, neither missing nor duplicating pairs.

There is an additional useful interpretation of inversions. If you swap two adjacent unequal values that are out of increasing order, their relative order changes from inverted to noninverted. Each third item's relative ordering with the two values together stays the same, since the swapped positions were adjacent. Thus exactly one inversion disappears. Likewise swapping an adjacent already-ordered unequal pair adds one inversion. Bubble-sort-style adjacent swaps can remove all inversions by repeatedly swapping adjacent inverted pairs until the array is nondecreasing.

This proves that the minimum number of adjacent swaps required to sort an array by value equals its inversion count: each adjacent swap changes it by at most one, so at least that many are required; a sequence of swaps that always removes one reaches sorted order in exactly that many steps. This statement assumes adjacent swaps, not arbitrary swaps of distant positions.

### What it costs

Sorting the copy for compression costs O(n log n) comparisons and O(n) storage. Each lower_bound lookup costs O(log m), where m is the number of distinct values. A Fenwick prefix and update each cost O(log m). Total work is O(n log n) and memory is O(n) for the copied values and frequency tree.

The maximum inversion count is C(n,2)=n(n-1)/2, attained when all values are distinct and in descending order. With n=200,000 the maximum is 19,999,900,000. An int cannot store it, so use a signed 64-bit answer. The frequency tree itself counts at most n items. The answer expression, however, sums a count across every index and must have a wider bound.

A merge-sort-based inversion counter also runs in O(n log n). It counts inversions across a merge when a right-half element precedes remaining larger left-half elements. If you only need the total and already plan to sort the array, the merge method can be a strong choice. The Fenwick approach is especially useful when you need to maintain previous frequencies or answer additional order-statistics questions.

### Example problem E1: Crossing wires

There are five sockets numbered from left to right on each of two horizontal rails. Each wire connects one top socket to one distinct bottom socket. The top order is 1,2,3,4,5. The corresponding bottom endpoints are 4,1,3,5,2. Two straight wires cross exactly when their bottom endpoint order is reversed relative to their top endpoint order.

Count inversions in [4,1,3,5,2]. Value four is greater than later one, three and two, adding three. Value one adds zero. Value three is greater than later two, adding one. Value five is greater than later two, adding one. Total five.

The geometric observation is that the two wires start in increasing order on one rail. They cross iff they end in the opposite order on the other rail. Thus each crossing corresponds to exactly one inversion. This lets you turn a geometry-looking question into a frequency-count problem.

If the wires share endpoints, the definition of crossing at identical endpoints may differ. The inversion count here assumes distinct bottom endpoints and crossings in the interior. If ties are allowed, determine whether equal endpoints are counted, and adjust the strict comparison accordingly.

### Example problem E2: Reconstructing a sorted arrival count

A stream provides scores 10,-2,10,7,5. On each arrival, report how many greater earlier scores have appeared. Compress the scores to [-2,5,7,10]. The ranks are 3,0,3,2,1.

At the first ten there are no earlier values. At -2, one earlier ten is greater. At the second ten, neither of the two earlier scores is greater. At seven, the two tens are greater. At five, tens and seven are greater, giving three. The outputs are 0,1,0,2,3. Their sum equals the inversion count six.

The offline compression assumes all possible values are known before building the frequency tree. If the stream truly arrives online and future keys are unknown, a simple static compression may not be available. An ordered search tree with multiplicities and subtree-size information can maintain ranks dynamically. If the numeric domain is bounded and small, direct value indexing may also work.

### Example problem E3: Counting increasing instead of decreasing pairs

Suppose the task asks for pairs i < j with a[i] < a[j]. At each current rank r, we want strictly smaller earlier values, which is prefix(r). No subtraction from processed is needed. For the original array [4,1,3,1,2], the increasing pairs are (1,3), the first (1,2), and the second (1,2), giving three.

There are C(5,2)=10 total ordered-by-index pairs with i<j. The strict inversion count is six. The strict increasing count is three. The remaining pair consists of the two occurrences of one, which are equal. This partition into greater, smaller and equal pairs is an excellent consistency check. On an all-equal array, both strict counts are zero. On a strictly increasing array, the inversion count is zero and increasing count is maximal.

### Where the picture breaks

The parcel counters represent frequencies at compressed ranks. They preserve comparisons, not the actual numeric spacing between priorities. You cannot use a rank difference as the original value difference. The online frequency invariant also assumes you insert the current parcel only after counting earlier ones.

### Mistakes and misconceptions

> [!watch] Counting equal values
> For `[2, 2]` nothing is out of order, so the count is 0. If your query asks for "at least as large" instead of "larger", you get 1. Subtract from the number of earlier elements all that are smaller **or equal**.

> [!watch] Forgetting that the prefix ends before its index
> `prefix(rank)` counts the ranks below `rank`, without the own one. Earlier equal values are then missing among the "smaller or equal" and are counted as inversions. Ask for `prefix(rank + 1)`.

> [!watch] Inserting before asking
> If the present value is already in the tree, it counts itself as an earlier element. Then `i` and the number of stored elements no longer fit together, and the result is wrong by one at each step or negative. Ask first, insert afterwards.

> [!watch] Using raw negative keys
> The value −3 becomes the internal index −2, and the program reads in front of the array. Samples with positive numbers pass. Only the order of the values matters for inversions. Sort them, remove repeats, and use the rank. If all values lie between −1000 and 1000, you may also add 1000.

> [!watch] Removing duplicates from the array itself
> For `[4, 1, 3, 1, 2]` the sorted list of keys is 1, 2, 3, 4. If you remove the second 1 from the **array** too, you count 4 inversions instead of 6. Copy the array, sort the copy, remove duplicates there, and keep the original.

> [!watch] The number of inversions in an `int`
> A falling sequence of 200,000 values has 19,999,900,000 inversions, about nine times the limit of `int`. Small tests never come near. Use `long long` for the total.

> [!watch] Confusing arbitrary swaps with adjacent swaps
> `3 2 1` has 3 inversions. If you may swap any two places, one swap of the ends sorts it. With neighbours only, you need 3, because each such swap removes exactly one inversion. Read which swaps the statement allows. For arbitrary swaps, count the cycles instead.

### Check yourself

What is the inversion count of [3,2,1]?

<details class="answer">
<summary>Every pair reversed</summary>

Three: (3,2), (3,1) and (2,1).

</details>

What is the count for [4,4,4]?

<details class="answer">
<summary>Strict inequality</summary>

Zero. Equal values are not in the wrong order.

</details>

Why does prefix(rank+1) count <= current?

<details class="answer">
<summary>Include rank slot</summary>

The half-open prefix `[0, rank + 1)` ends directly behind the present rank, so equal values are included and larger ones are not.

</details>

What does the frequency tree contain before processing index j?

<details class="answer">
<summary>Earlier positions only</summary>

All values at the indices 0 to `j - 1`, each as often as it occurs. The value at `j` is added only after its question.

</details>

How do you count increasing pairs instead?

<details class="answer">
<summary>Strictly smaller</summary>

Add `prefix(rank)`: the number of earlier values that are strictly smaller.

</details>

Why can compression preserve inversions?

<details class="answer">
<summary>Comparison order</summary>

Ranks have the same order as the values, and equal values get equal ranks. So each pair compares as before.

</details>

### Change one thing

Change the original array [4,1,3,1,2] by replacing the final two with four. The first four no longer forms an inversion with the last item. The other earlier values are smaller, so the last arrival contributes zero rather than two. Total four.

### Variants and extensions

The same frequency method helps count dominance pairs after sorting by one coordinate and querying the other. For equal-coordinate groups, process timing carefully to enforce strict or non-strict inequalities. A tree of frequencies can also locate the kth smallest present value, as developed in [[DS-07.04]].

### Verified program outputs

The finished program printed these results. The inputs are written in the order the program reads them.

{{trace: DS-07/03.trace.md}}

### Quick recap

Compress distinct values, query the count of earlier values at most the current one, subtract from the earlier count, then insert the current value. Sum contributions by unique right endpoint.

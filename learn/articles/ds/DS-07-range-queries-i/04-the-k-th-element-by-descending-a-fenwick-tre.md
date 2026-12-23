---
id: DS-07.04
title: "The k-th element by descending a Fenwick tree"
level: L4
hard: false
prereqs: [DS-07.03]
cues: ["the k-th element by descending a Fenwick tree"]
---

> [!story]
> An online shop maintains the number of shirts available at each of many ordered price levels. Restocking or selling a shirt changes one frequency. A customer asks for the price of the 50th cheapest shirt currently in stock, counting duplicates. Expanding all shirts into a sorted list after every change is expensive. A Fenwick tree already stores cumulative counts, and we can locate a rank directly by descending its block structure.

### The picture

> [!picture] A staircase of cumulative stock
> Imagine a staircase where the height at each boundary equals the number of shirts at all earlier price levels. Since frequencies are nonnegative, the staircase never descends. The kth item belongs to the first price level whose right boundary reaches height k. Instead of measuring each stair, use Fenwick blocks to skip whole runs whose cumulative count is still below k.
>
> | In the situation | In the method |
> |---|---|
> | price level | compressed ordered key |
> | number of shirts on a step | nonnegative frequency |
> | cumulative height | prefix count |
> | skip a whole block | Fenwick binary lifting |

![A cumulative staircase is nondecreasing; the kth item lies at the first crossing of the target count.](img/04.svg)

### The idea in plain words

When the array holds nonnegative frequencies, its prefix sums are nondecreasing. The kth smallest active item is located at the first position where the cumulative total including that position reaches at least k.

A binary search over index positions can find this boundary using Fenwick prefix queries. That gives O(log^2 n) work. We can do better by using the internal block structure: build the largest prefix boundary whose cumulative count is still below k, one power-of-two step at a time.

### A tiny example by hand

Suppose there are eight price levels, with frequencies [2,0,1,3,0,0,4,1].

| Boundary i | 0 | 1 | 2 | 3 | 4 | 5 | 6 | 7 | 8 |
|---|---:|---:|---:|---:|---:|---:|---:|---:|---:|
| Prefix count | 0 | 2 | 2 | 3 | 6 | 6 | 6 | 10 | 11 |

We ask for rank k=7, counted from one. The first prefix reaching seven is boundary seven, which includes price level index six. We want external index six.

The binary lifting traversal starts with pos=0 and sum=0. The step sequence is 8,4,2,1.

| Step | Trial boundary | Trial cumulative count | Decision |
|---:|---:|---:|---|
| 8 | 8 | 11 | reject |
| 4 | 4 | 6 | accept |
| 2 | 6 | 6 | accept |
| 1 | 7 | 10 | reject |

> [!pause] Why is pos six the answer when boundary seven is the first reaching k?
> The code returns an external element index, not the right boundary of its prefix.

The item at index six occupies prefix positions seven through ten in the sorted multiset. The right boundary of that item is seven, while its zero-based array index is six.

### The precise version

Require the Fenwick tree to represent nonnegative frequencies. A frequency can be zero. Each update must preserve nonnegativity at every price level. The total count must fit the chosen type. Validate k as positive and no greater than prefix(n); otherwise return a designated missing result, such as -1.

The kth function in the tested structure begins with the highest power of two not exceeding n, obtained with bit_floor on an unsigned value. Track pos, an internal prefix boundary initially zero, and sum, the total of the accepted prefix.

For each step from that power of two down by halving, let next=pos+step. If next<=n and sum+bit[next] < k, advance pos to next and add that stored block sum. Otherwise do not accept this step. After considering step one, pos is the largest prefix boundary with cumulative count strictly less than k. Return pos as the external zero-based index.

{{code: DS-07/range.hpp region=fenwick}}

The all-frequencies nonnegative condition is different from ordinary Fenwick range sums. Additive queries can handle negative values. The kth predicate relies specifically on monotonic cumulative counts.

For coordinate-compressed prices, use the returned rank as an index into the sorted distinct keys.

{{code: DS-07/range.hpp region=inversions}}

The inversion function shows the earlier frequency-tree update pattern. Instead of counting inversions, a live stock application would add or subtract quantities at compressed ranks, ensuring no count becomes negative, and call kth when ordering queries arrive.

### Why it works

Let P(r) be the total frequency of elements at external positions zero through r-1. With nonnegative frequencies, P(r) cannot decrease as r increases. For a valid k>=1 with k<=P(n), P(0) < k and P(n) >= k. Define t to be the largest boundary r with P(r) < k. All earlier boundaries are also below k, and all later boundaries reach or exceed k. Therefore the element at external index t contains the kth item.

We need to show why binary lifting computes t efficiently without a full prefix query at every step. At a step of size s, pos was constructed entirely from previously considered larger powers of two. Therefore pos is divisible by 2s. The trial boundary next=pos+s has lowest set bit exactly s. The Fenwick node bit[next] stores the block [next-s,next), which is [pos,next). If sum=P(pos), then sum+bit[next]=P(next). This is the actual cumulative count at the trial boundary.

At the top step, pos=0 and sum=0, so the invariant holds. When the trial boundary is within n and its prefix remains below k, it is feasible to set that binary bit in the boundary index. Any solution with that bit set is numerically larger than a solution with the same higher bits and that bit clear, so the largest feasible index should include it. If the trial reaches k or exceeds n, no boundary at or beyond that trial can be a feasible prefix below k, by monotonicity. Leave the bit clear. In either case the next smaller step preserves the alignment property.

When a step is accepted, its block begins exactly at the previous pos. Adding its stored sum updates sum to P(next). When it is rejected, pos and sum remain valid. Inducting from the largest power to one proves that every binary digit of the largest feasible prefix has been chosen correctly. The final pos equals t. Returning t as an external element index is therefore correct.

Zero-frequency runs do not invalidate the proof. P can be flat. The strict comparison sum+bit[next] < k ensures the traversal skips an entire flat prefix below k but stops before the earliest prefix reaching k. If a cumulative count equals k at a trial, it is not accepted because a boundary with count k already includes the requested item. This is why <= would be wrong.

### What it costs

There are floor(log2 n)+1 powers considered. Each step uses one stored block sum and constant additional operations. Thus the descent costs O(log n), plus the initial valid-rank check that also costs O(log n). Extra working space is constant.

The binary-search alternative is also correct. At each midpoint, query prefix(mid) and compare to k. There are O(log n) outer steps each costing O(log n) for the Fenwick query, for O(log^2 n) total time. This simpler version can be useful when first learning or debugging. The direct descent avoids repeating work across prefix queries.

For n=200,000, around eighteen powers are considered in one descent. This difference becomes important when there are hundreds of thousands of rank requests. Ensure that prefix totals fit the chosen type and that stored frequencies remain nonnegative. Since sum+bit[next] represents the actual count of a prefix of nonnegative frequencies, it is at most the total count and fits whenever that total fits.

### Example problem E1: Remove the kth item

A shop has five price levels with frequencies [1,2,0,3,1]. The total is seven. The third cheapest item has index one because cumulative counts are 1,3,3,6,7. Call kth(3) and receive external index one. Decrease its frequency by one to represent selling a shirt. The frequencies become [1,1,0,3,1].

Now the third cheapest item has index three because the cumulative counts are 1,2,2,5,6. The former zero-frequency level at index two still contributes no items. The same descent automatically skips it.

If a customer requests rank seven after the sale, the total is six, so kth returns -1. Before using this result as an index, handle the invalid-rank branch. A failure to check it can turn a deliberately reported missing item into an out-of-bounds access.

### Example problem E2: Restoring a permutation order

Suppose you are given factorial digits of a permutation of n labels, as in [[CMB-03.01]], and n is large enough that erasing unused values from a vector is costly. Maintain a Fenwick tree with frequency one for every unused label. At a step with digit d, the desired value is the (d+1)th smallest unused label. Call kth(d+1), append the corresponding label, then subtract one from that frequency.

For digits 2,0,1,0 with labels 1 through four, the first query rank three gives external index two, label three. Remove it. The next rank one gives label one. Remove it. The next rank two among labels two and four gives label four, then the final rank one gives label two. The permutation is 3,1,4,2.

For exact factorial ranks, n<=20 when using an ordinary unsigned 64-bit integer, so a vector erase is already small. The frequency descent becomes valuable for tasks with large n and supplied digits, or a bounded rank represented by a saturated factorial calculation. The choice structure costs O(n log n) across n selections and uses O(n) storage.

### Example problem E3: Median of a changing multiset

A monitoring program maintains a multiset of readings from a known discrete set of possible keys. Insertions and deletions modify rank frequencies. To obtain the lower median, let total be the number of active items and choose one-based rank (total+1)/2 for integer division. For total five, this is three; for total six, it is three. For the upper median use total/2+1. If total is zero, no median exists.

An older solution might maintain a vector and sort it after each change, costing O(m log m) for current size m per query. With a fixed compressed key domain, insertion, deletion and each median query take O(log n) where n is the number of possible keys. If future values are unknown and cannot be compressed in advance, consider a balanced structure supporting rank queries dynamically.

For one-shot median of an immutable vector, nth_element may be more appropriate because it avoids building and maintaining a frequency structure. That is the difference between solving one static selection and supporting many updates and rank queries over time.

### Where the picture breaks

The staircase metaphor only holds for nonnegative frequencies. A Fenwick tree can store negative sums, but then its cumulative line can fall, breaking the monotone search predicate. The direct descent also depends on inspecting aligned Fenwick blocks, rather than testing an arbitrary next index without preserving alignment.

### Mistakes and misconceptions

> [!watch] Negative frequencies
> The descent assumes that the running total never falls. With -1 at one place it falls, and a block that is skipped as "too small" may contain the right position. Counts cannot be negative in truth. If one is, a deletion was wrong; find it there.

> [!watch] Using <= in the acceptance rule
> Value 0 occurs twice and value 1 once. You look for the second smallest, so `k = 2`. The first block has the sum 2. With `<=` you jump over it and land on value 1, but the right answer is 0. A block that already reaches `k` contains the item. Accept only sums **smaller** than `k`.

> [!watch] Confusing prefix boundary with array index
> Value 0 occurs twice and `k = 2`. The largest prefix with a sum below 2 has length 0. This length is already the index of the answer when you count from 0. If you add 1 "because Fenwick trees start at 1", you report value 1. Test with `k = 1` on a single element: it must give 0.

> [!watch] Not checking the rank
> In the example there are 11 items. For `k = 12` the descent runs to the end and returns index 8, which does not exist. For `k = 0` it returns 0, although there is no such item. Test `1 <= k <= total` first.

> [!watch] Starting with the wrong step
> For `n = 8` the first step must be 8. If you start at 4, a boundary behind 7 can never be reached, since `4 + 2 + 1 = 7`. If you start at 16, you read outside unless you test. Take the highest power of two that is at most `n`.

> [!watch] Deleting more than there is
> `add(3, -1)` for a value that is not stored gives a count of -1. Nothing fails at once. But a later search returns a neighbour. Before deleting, look whether the count is positive.

> [!watch] Printing the rank instead of the value
> The search returns the index 2, and the keys are 10, 40, 70. The answer is 70, not 2. After compressing, every result must be translated back with the sorted list of keys.

### Check yourself

For frequencies [0,3,0], what is kth(2)?

<details class="answer">
<summary>Skip empty levels</summary>

Index 1. All three items stand there, so the first and the second do as well.

</details>

Why does kth reject a prefix count equal to k?

<details class="answer">
<summary>It already includes the target</summary>

A prefix that already reaches `k` contains the wanted item. If it is skipped, the answer lies behind the right place.

</details>

What is the initial pos?

<details class="answer">
<summary>No accepted prefix</summary>

Zero. Nothing has been skipped yet, and the total so far is 0.

</details>

What is the direct descent complexity?

<details class="answer">
<summary>One step per bit</summary>

`O(log n)`: one test for each power of two.

</details>

Why is next=pos+step aligned?

<details class="answer">
<summary>Previously chosen higher bits</summary>

pos is divisible by twice step, so the lowest set bit of next is step.

</details>

Can a normal Fenwick sum tree store negative values?

<details class="answer">
<summary>Separate contracts</summary>

Yes, sums still work. But the search for the k-th element needs prefixes that never fall, so there the counts must be 0 or more.

</details>

### Change one thing

In the first table, change frequency at index three from three to four. The prefix at boundary four becomes seven, so rank seven now lies at external index three. The descent rejects boundary four on equality, and the final largest prefix below k is three.

### Variants and extensions

For a limited universe of keys, frequency Fenwick trees provide dynamic order statistics. Segment trees can also descend by left-child counts to find kth items. Both rely on nonnegative counts and a valid rank.

### Verified program outputs

The finished program printed these results. The inputs are written in the order the program reads them.

{{trace: DS-07/04.trace.md}}

### Quick recap

Use nonnegative frequencies. Find the largest prefix boundary with total strictly below the one-based rank. Fenwick binary lifting uses aligned stored blocks to compute that boundary in logarithmic time.

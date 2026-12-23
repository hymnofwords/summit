---
id: SRC-09.01
title: "Splitting the input into halves and combining by sorting or hashing"
level: L5
hard: false
prereqs: [GR-03]
cues: ["splitting the input into halves and combining by sorting or hash"]
---

> [!story]
> A research team has forty optional experiments, each consuming or saving a known number of energy units. The team wants to find a subset whose net energy use exactly equals a target. Listing all subsets would involve 2^40 = 1,099,511,627,776 choices. A dynamic program indexed by total energy might also be too large because values can be billions and can be negative.
> Can you divide the forty yes-or-no decisions into two groups, then combine their results without checking every pair?

### The picture

> [!picture] Two independent shopping lists
> Two friends choose items from separate shelves. Each writes a list of all totals they can make from their own shelf. To reach a shared budget, the first friend names a total and the second looks for the exact missing amount. Neither friend needs to reconsider their entire shelf for each trial.
>
> | In the situation | In the method |
> |---|---|
> | first shelf | left half of array |
> | second shelf | right half |
> | list of possible totals | subset-sum vector |
> | missing budget | target minus a left sum |

![The array is split into two halves, each independently enumerated; matching complementary sums yields a full subset.](img/01.svg)

### The idea in plain words

Divide the independent choices into two nearly equal halves. Enumerate every result of each half. Store one half's results in a structure that supports quick lookup. Then for each result of the other half, ask whether it has a compatible partner.

For subset sum, compatibility is an addition equation. If a left subset has sum a, a right subset must have sum target-a. Sorting one list allows binary search. A hash set supports expected constant-time membership lookup. We will use sorting because it also supports counting and range queries in the next lesson.

### A tiny example by hand

Take values 3,8,-2,7 and target 11. Split them into L={3,8} and R={-2,7}.

| Left subset | Sum |
|---|---:|
| empty | 0 |
| 3 | 3 |
| 8 | 8 |
| 3,8 | 11 |

| Right subset | Sum |
|---|---:|
| empty | 0 |
| -2 | -2 |
| 7 | 7 |
| -2,7 | 5 |

Sort the right sums to obtain -2,0,5,7. For each left sum, compute the required right sum.

| Left sum | Needed right sum | Found? |
|---:|---:|---|
| 0 | 11 | no |
| 3 | 8 | no |
| 8 | 3 | no |
| 11 | 0 | yes |

> [!pause] Which original subset reaches eleven?
> A right sum of zero might be the empty subset. Check the recorded choices.

Choose 3 and 8 on the left, and nothing on the right. Notice that the empty subset of either half must be included. Excluding it would miss solutions lying entirely in one half.

### The precise version

Generate sums for a half by starting with the vector containing only zero. For every item, freeze the old vector length. Append one copy of each old sum plus that item. The old sums represent not choosing the new item. The appended sums represent choosing it. After m items, the vector has exactly 2^m entries.

{{code: SRC-09/meet.hpp region=sums}}

The function reserves enough storage for the number of sums. Its contract assumes each half has a size small enough for the shift and the available memory. For n around forty, each half has at most twenty items and at most 1,048,576 sums. Check that all additions and target-minus-sum calculations fit the chosen integer type. For n<=40 with each absolute value and target at most 10^12, signed 64-bit sums and complements are safe.

The existence function sorts the right vector, then uses binary_search for each left sum's complement. It returns true on the first match and false after exhausting the left list. It works with positive, zero and negative input values.

{{code: SRC-09/meet.hpp region=count}}

This second routine illustrates the extension to counting. It does not stop at one match. It counts every matching right sum position. In the existence version, equal sums could be deduplicated because a single occurrence suffices. In the counting version, equal sums must remain distinct because different subsets can have equal totals.

### Why it works

First prove that the sum generator represents every subset exactly once, counting duplicates as separate entries. Before reading any items there is only the empty subset with sum zero. Assume the current vector represents each subset of the first m processed items once. Any subset of those items plus the next item either excludes the next item or includes it. In the first case it has a unique corresponding old subset and retains its sum. In the second case removing the new item gives a unique old subset, and adding its value to the old sum gives the new sum. The two categories are disjoint by membership of the new item. Doubling the vector in this way generates every subset once.

Now divide the original indices into disjoint halves. Every full subset has a unique intersection with the left half and a unique intersection with the right half. These two smaller subsets are independent, and their union recovers the full subset. Its sum is the sum of the two half sums.

If the algorithm finds a left sum x and a right sum target-x, both come from actual subsets in disjoint halves. Their union is a legal original subset with total target. That proves that every positive answer is sound.

Conversely, suppose a legal original subset has total target. Its two intersections have some sums x and y. The generator includes both, and x+y=target. When the algorithm processes the left entry corresponding to x, binary search finds y in the sorted right list. Thus it cannot return false when a solution exists. This proves completeness.

Finally, sorting the right list only changes its order. It does not change its membership or multiplicities. Binary search is correct because the sorted list admits the usual monotone comparison with the required complement.

### What it costs

For halves of size a and b, with a+b=n, generation by doubling needs O(2^a+2^b) appended entries. Sorting the right side costs O(2^b log(2^b)) comparisons. For every left entry binary search costs O(log(2^b)), so lookups cost O(2^a b). For roughly equal halves, the straightforward deterministic implementation has O(n 2^ceil(n/2)) time and O(2^ceil(n/2)) storage.

Some discussions describe meet-in-the-middle as O(2^(n/2)). That expresses the exponential scale; sorting and binary searching also introduce a polynomial factor. An implementation using hash lookup can achieve expected linear work in the number of generated sums under favourable hashing assumptions, with different memory costs. Be precise about which implementation you analysed.

For n=40, each list has 1,048,576 values instead of a full 1,099,511,627,776 subsets. Two arrays of 64-bit sums hold roughly sixteen mebibytes of elements. Sorting and other program data add extra requirements. If memory is tight, store only the right vector and generate left sums as needed in a recursive traversal. That reduces storage for the left half, although its enumeration work remains.

If n=60, each half contains about thirty items and a billion sums. The same method may be infeasible. Meet-in-the-middle moves the practical limit significantly but does not eliminate exponential complexity.

### Example problem E1: Signed adjustment ledger

The items are 12,-4,7,9,-8,2. The target is five. Divide into left 12,-4,7 and right 9,-8,2.
Left sums are 0,12,-4,8,7,19,3,15. Right sums are 0,9,-8,1,2,11,-6,3.

When scanning left sums, x=0 needs five, unavailable. x=12 needs -7, unavailable. x=-4 needs nine, available. A valid subset is -4 and 9, summing to five. The negative value makes this a useful example: an approach that discards partial sums above the target could miss a solution when later negative items reduce the total.

If the task requests the selected indices, store each half-mask with its sum. During enumeration you can maintain a pair of sum and bit mask. Sorting by sum keeps a witness mask attached. Binary search then finds one right mask with the needed sum; combine it with the left mask by offsetting indices. This increases memory, so only store witnesses when the output requires them.

### Example problem E2: Closest achievable sum

The warehouse can choose some of six optional deliveries with values 4,9,11,20,24,31. Its target is 29, and it wants the achievable total closest to that target. No exact sum may exist. Meet-in-the-middle can still help.

For each left sum x, use lower_bound in the sorted right sums to find the first y>=target-x. If it exists, consider x+y. Also consider the predecessor of that iterator if present. Those are the closest right values above and below the desired complement. The two candidates per left sum are enough because right sums farther away on the same side cannot be closer.

In this example, 9+20=29 is exact, so the best difference is zero. If the target changes to 28, 4+24=28 is also exact. Consider a target of 26 instead: combinations near it include 24, 4+20=24, and 4+24=28, giving error two. A complete complementary search decides whether any other sum is closer. You need not reason through all full subsets by hand.

For absolute error computation, check numeric bounds before subtracting target and candidate. Taking abs of the most negative signed integer is not representable. Under the bounded values from our main task, the differences fit signed 64-bit. With larger ranges, use a wider type or another comparison method.

### Example problem E3: Search from both ends

The term meet-in-the-middle is also used for bidirectional graph search. If an unweighted state graph has branching factor b and the shortest route has depth d, exploring from both start and goal may only need depths around d/2 on each side before meeting. The actual work depends on overlaps, reverse-neighbour enumeration and frontier scheduling.

For subset sums, our two halves are disjoint sets of independent decisions. For bidirectional BFS, the two searches explore the same state space from opposite ends. They meet at a state rather than matching complementary numbers. Directed problems need reverse transitions for the goal-side search, and a correct stopping rule based on complete BFS layers. Do not transplant the subset-sum proof into graph search without establishing its own shortest-path argument.

### Where the picture breaks

Shopping totals work because contributions add and the shelves use disjoint items. If an item on one shelf changes the costs or validity of items on the other, a single numeric sum may not capture compatibility. You may need a richer state such as a pair of sum and selected count. The split is useful only when the join can be checked more cheaply than full pair enumeration.

### Mistakes and misconceptions

> [!watch] Trying every pair of sums
> Two lists of 2^20 have 2^40 pairs, as many as all subsets of the 40 numbers. Nothing is gained. Sort one list, and look up the missing part for each entry of the other: 2^20 times 20 steps.

> [!watch] Forgetting to choose nothing
> For the numbers 3, 8, -2, 7 and the target 11, `3 + 8` uses only the left half. Without the 0 in the right list this solution is missing. Start each list with a single 0.

> [!watch] A list that grows while you walk through it
> For the item 3 the loop runs `for (i = 0; i < v.size(); ++i) v.push_back(v[i] + 3);`. The new sums are extended as well, 3, 6, 9, … without end. Store the old size before the loop.

> [!watch] Cutting off sums above the target
> Target 11, and the partial sum is 13. If you stop here, you miss `13 + (-2) = 11`. Sums may be cut off only if no negative number can follow.

> [!watch] Losing which numbers were chosen
> Two different choices can have the same sum. If only the sums are stored, you can say "possible", but not **which** numbers. Store the mask with each sum when the choice itself is asked for.

> [!watch] A shift that is too wide
> `1 << m` for `m = 40` is not allowed for an `int`, and the number of masks comes out as nonsense. For halves of at most 20 items `1 << 20` is fine. So check first that the halves are small enough.

> [!watch] Calling the whole method linear
> The lists have `2^(n/2)` entries, and sorting adds a factor of `n/2`. For `n = 40` that is about 2 · 10^7 comparisons, for `n = 60` about 3 · 10^10. State it as `O(2^(n/2) · n)`, and check your limit with it.

### Check yourself

How many sums does a half of twenty items produce?

<details class="answer">
<summary>Count subsets</summary>

2^20=1,048,576.

</details>

Why is the empty sum zero included?

<details class="answer">
<summary>Choose no items</summary>

The best subset may lie completely in the other half. Then this half adds nothing, and only the empty sum 0 stands for that.

</details>

What complement is needed for left sum -3 and target 8?

<details class="answer">
<summary>Subtract left</summary>

11, because `8 - (-3) = 11`.

</details>

Can duplicate sums be removed for existence queries?

<details class="answer">
<summary>One witness is enough</summary>

Yes, provided you only need existence and preserve a witness if requested.

</details>

What gives a unique decomposition of a full subset?

<details class="answer">
<summary>Disjoint index sets</summary>

Its part in the left half and its part in the right half. Every element belongs to exactly one half, so each subset is found once and only once.

</details>

Why test the predecessor in a nearest-sum query?

<details class="answer">
<summary>Two sides of lower bound</summary>

`lower_bound` gives the first sum that is **not smaller** than the target. The one just before it may be closer. For the target 10 and the sums 9 and 15 it is the 9.

</details>

### Change one thing

In the first example, change target from eleven to six. Left sum 8 needs -2, which exists in the right list. Choose items 8 and -2. The method is unchanged.

### Variants and extensions

You can split choices other than subsets whenever a compact summary supports a fast compatibility test. For example a subset may carry both its sum and size, requiring lists grouped by selected count. For graph states, bidirectional BFS is another form with a separate shortest-path invariant.

### Verified program outputs

Here is what the finished program printed on some small cases. The input column shows the values in the order the program reads them.

{{trace: SRC-09/01.trace.md}}

### Quick recap

Split independent decisions into balanced halves, enumerate their summaries, and join by fast lookup. For subset sums, the required partner is target minus the left sum. Preserve the empty choice and exact arithmetic.

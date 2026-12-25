---
id: CPX-03.04
title: "Meet in the middle"
level: L5
hard: false
prereqs: [CPX-03.03]
cues: ["meet in the middle", "n is 40", "split into two halves", "subset sum with large values", "sort one half and binary search", "square root of 2^n"]
---

> [!story] The two tunnel crews
> Digging a tunnel from one side takes forty days. Two crews starting from opposite ends meet after twenty, provided they can find each other in the middle.
>
> Forty items give a million million subsets, far too many. Two halves of twenty give a million subsets each, and a million is easy.

When `n` is about 40 and the values are too large for a table, cut the items in half.

### The picture: two lists that meet

> [!picture] Every subset is a left part and a right part
> Any choice of items is a choice from the left half plus a choice from the right half. So make both lists, sort one, and for each entry of the other ask for its best partner.
>
> | In the tunnel | In the algorithm |
> |---|---|
> | left crew | sums of subsets of the first half |
> | right crew | sums of subsets of the second half |
> | meeting point | a left sum plus a right sum |
> | finding each other | binary search in the sorted list |
> | total digging | about `2 * 2^(n/2)` |

![Forty items split into halves; each half gives about a million sums.](img/halves.svg)

### The idea in plain words

**The goal.** The largest total not exceeding a limit, using some of the items.

**Make the lists.** All `2^20` sums of the left half and of the right half.

**Sort** the right list. For each left sum `x`, the best partner is the largest right sum at most `limit - x`, found by binary search.

The work drops from `2^n` to about `2^(n/2)` times a logarithm.

### A tiny example by hand

Items `3, 9, 8, 4, 5, 7`, limit `20`.

> [!pause] Before the table: predict
> Is there a way to reach exactly 20?

{{trace: CPX-03/mitm.trace.md}}

Four rows reach 20, among them left sum `9` with right sum `11`. Each left sum is matched with the largest right sum that fits, so the best total in the table is the best total overall: 20.

### The precise version

Split the items into `[0, n/2)` and `[n/2, n)`. Build each list by doubling: start with the single sum 0, and for each item append every existing sum plus that item.

{{code: CPX-03/mitm.teach.cpp region=solve}}

Three points to watch.

1. **The empty choice** is the sum 0 in each list, so no item is forced.
2. `upper_bound(limit - x)` gives the first sum that is **too large**; the one before it is the best that fits.
3. **Non-negative items** and a non-negative limit keep the answer at least 0. With negative values the same method works if the starting best is very small.

### Why it works

**In one breath.** Every subset splits uniquely into its left and right parts, so the search over pairs is a search over all subsets.

**Proof.** Let `S` be an optimal subset with total at most the limit. Its left part has sum `x` in the left list and its right part sum `y` in the right list, with `x + y ≤ limit`. When the loop reaches `x`, the binary search returns the largest right sum at most `limit - x`, which is at least `y`, so the total found is at least `x + y`. It never exceeds the limit, so the maximum over the loop equals the optimum.

**Check on the tiny example.** Left sum 12 is `3 + 9`; room 8; the best right sum is 7, total 19. Another row reaches 20. ✓

### What it costs

| step | cost |
|:---|:---|
| build two lists | `O(2^(n/2))` |
| sort one | `O(2^(n/2) n)` |
| search for each left sum | `O(2^(n/2) n)` |
| memory | `O(2^(n/2))` |

For `n = 40`, about `2 * 10^7` basic steps and 16 MB. For `n = 50`, the lists hold 33 million entries each, which is the practical edge.

### Example problem E1: the backpack without weights

> **Problem.** Given `n` non-negative integers and a limit, print the largest subset sum not exceeding the limit.
>
> Limits: `n ≤ 40`, values up to `10^9`.
>
> Example: `3 7`, items `8 9 10`, gives `0`, since every item is too large.

**Plan.** The values are far too large for a table over sums, and `n` is too large for all subsets. Split.

**Testing.** The program was compared with enumerating every subset for `n ≤ 14`, including an empty list of items and limits below every item.

**Contest version.**

{{code: CPX-03/mitm.contest.cpp region=snippet}}

### Sorting without sorting

The doubling construction can keep each list sorted: merge the old list with the old list shifted by the new item. Both are sorted, so merging takes linear time, and the whole list is built in `O(2^(n/2))`. Then two pointers, one rising in the left list and one falling in the right, replace the binary searches.

### Counting instead of maximising

To count subsets with total exactly `T`, for each left sum `x` count the right sums equal to `T - x` with `lower_bound` and `upper_bound`. To count subsets with total at most `T`, add the position of `upper_bound(T - x)`. The counts can reach `2^40`, so use 64 bits.

For items `1, 2, 3, 4` and `T = 5`: left `{0,1,2,3}`, right `{0,3,4,7}`. Pairs adding to 5: `1 + 4` and `2 + 3`. So two subsets: `{1,4}` and `{2,3}`. ✓

### Two-dimensional meeting

With weight and value, a left choice has weight `w` and value `v`. Sort the right choices by weight and keep a running **maximum** of value, so that for any remaining room the best value is the prefix maximum. Dominated choices, heavier and no more valuable, can be thrown away.

### Other places the idea appears

The same halving shows up in **shortest paths** (search from both ends), in **discrete logarithms** (baby steps and giant steps), and in counting paths of exactly `k` steps (from both ends to the middle).

### Worked example: four lists, sum zero

Choose one number from each of four lists. In how many ways is the sum 0? Take `A = 1, 2`, `B = -2, -1`, `C = -1, 2` and `D = 0, 2`.

- Sums of `A` and `B`: `-1, 0, 0, 1`.
- Sums of `C` and `D`: `-1, 1, 2, 4`.

Now look for opposite numbers. `-1` meets `1` once, `1` meets `-1` once, and the two zeros find no partner. So there are 2 ways.

With 1,000 numbers per list, trying everything takes `10^12` steps. The two lists of sums have a million entries each. Sorting them is a matter of a fraction of a second. Nothing here was exponential from the start. The idea works whenever a cost is a **product** and can be turned into a **sum** of two halves.

### Worked example: searching from both ends

A puzzle has 3 possible moves in each position, and the solution needs 20 moves. A search from the start visits up to `3^20`, about 3.5 billion positions.

Search from the start **and** from the goal, 10 moves each: `2 · 3^10 = 118,098` positions. Where a position occurs in both sets, the two halves join.

Three conditions must hold. You must know the goal position. The moves must be reversible, or you must be able to compute predecessors. And you need memory for one side, since the other has to look positions up. If there are many goal positions, start the second search from all of them together.

### Where the picture breaks

> [!picture] Where the two crews miss
> The method needs the two halves to be independent.
>
> | The picture says | What to remember |
> |---|---|
> | halves can be chosen freely | constraints linking distant items may not split |
> | meeting is easy | matching needs a sortable or hashable key |
> | twice as good | it halves the exponent, not the time |
> | memory is free | the lists often limit `n` first |

### Mistakes and misconceptions

> [!watch] lower_bound used for at most
> `lower_bound` finds the first element not less than the key; use `upper_bound` and step back.

> [!watch] Forgetting to choose nothing
> For the limit 2 and the items 3 and 5 the best total is 0. If a list does not contain the 0, each half must give something, and totals that use only one half are lost as well. Start both lists with the 0.

> [!watch] Sums in 32 bits
> Twenty values of 10^9 give 2 · 10^10, about ten times the limit of `int`. The list then contains negative sums, they stand at the front after sorting, and the search returns nonsense. Use `long long` in the lists and for the limit.

> [!watch] Splitting unevenly
> 1 and 39 items: one list has 2 entries, the other `2^39`, more than 500 billion. The work is the sum of both lists, and it is smallest when they are equally long. For 40 items take 20 and 20.

> [!watch] Sorting inside the loop
> For each of the million left sums the right list is sorted again: `10^6` times 20 million steps. The answers are right, and the program never ends. The right list does not change. Sort it once, before the loop.

> [!watch] Stepping back from the beginning
> `upper_bound(limit - x)` points to `begin()` if every right sum is too large, for example when `x` alone is above the limit. `*(it - 1)` then reads in front of the list. Test first; in this case the left sum has no partner.

> [!watch] Losing the items behind the best sum
> The answer 20 is found, but the task asks **which** items were taken. From the sum alone you cannot tell. Store the mask with each sum, sort the pairs, and remember both masks of the best total. The memory doubles, so check the limit.

### Check yourself

**1. Predict.** Size of one list for `n = 40`.

<details class="answer">
<summary>2^20</summary>

`2^20 = 1,048,576`, about a million, for each half of 20 items.

</details>

**2. True or false.** The method works for values up to `10^18` if the sums fit.

<details class="answer">
<summary>No table over values</summary>

True. The sums are sorted and compared, never used as an index. Only their size in `long long` matters.

</details>

**3. Find the bug.** `auto it = lower_bound(r.begin(), r.end(), limit - x); best = max(best, x + *it);`

<details class="answer">
<summary>Too large</summary>

`lower_bound` returns the first value that is **at least** `limit − x`. This is often too large, or the end. You need `upper_bound` and then one step back.

</details>

**4. What changes if...** you need exactly the limit?

<details class="answer">
<summary>Binary search</summary>

Then ask with `binary_search` whether `limit - x` itself is in the right list.

</details>

**5. Compute by hand.** Sums of `{4,5,7}`.

<details class="answer">
<summary>Eight sums</summary>

`0, 4, 5, 7, 9, 11, 12, 16`: eight sums, one for each choice of the three items.

</details>

**6. Explain it back.** Why is nothing missed?

<details class="answer">
<summary>Unique split</summary>

Every subset is one left choice and one right choice.

</details>

### Two pointers in place of search

With both lists sorted, walk the left list upward and the right list downward. For left sum `x`, move the right pointer down while `x + r[j]` exceeds the limit. The pointer never needs to move up again, because `x` only grows. The total work is linear in the lengths of the lists, and the memory is read in order, which computers like.

For the example with limit 20, the sorted left list is `0,3,8,9,11,12,17,20` and the right list `0,4,5,7,9,11,12,16`. At `x = 0` the pointer rests on 16. At `x = 3` it still fits (19). At `x = 8` it drops to 12 (20). At `x = 9` to 11 (20). At `x = 11` to 9 (20). At `x = 12` to 7 (19). At `x = 17` to 0 (17). At `x = 20` it stays at 0 (20). ✓

### Matching on two numbers

Suppose each item has two numbers and a subset is good when both totals match. Put each right sum pair into a hash map, then for each left pair look up the complement. Any property that can be written as "left part equals target minus right part" fits, including exclusive or, sums modulo a number, and small vectors.

For exclusive or, `x xor y = T` means `y = x xor T`, so no sorting is needed at all, only a lookup.

### When halves are not enough

For `n = 50` the lists have 33 million entries, about 270 MB each in 64 bits. Splitting into four quarters and merging lazily with two priority queues produces the left sums in increasing order and the right sums in decreasing order while storing only the quarters, `2^(n/4)` entries each. The time stays about `2^(n/2)`, the memory falls to `2^(n/4)`.

### Is it the right tool?

Three quick questions. Can the object be cut into two parts chosen independently? Can two parts be judged together by matching a number or a key? Is the square root of the search size affordable? Three times yes means meet in the middle. A constraint such as "no two adjacent items" spoils the first answer only slightly: record whether the last left item was taken and match accordingly.

### Change one thing

Each item may be taken **0, 1 or 2** times. Predict the list sizes. Each half now has `3^(n/2)` choices: with `n = 26`, about 1.6 million, still fine.

### Variants and extensions

- **Four lists:** split into quarters and use heaps to save memory.
- **XOR targets** with a hash map in place of sorting.
- **Halves of equal cost.** Order the items so that both halves produce lists of similar length. The larger list decides the time.
- **From both ends.** In a puzzle, search from the start and from the goal, and meet in the middle ([[SRC-07.05]]).

### What to practise next

- Run the six item example by hand for another limit.
- Code the counting version.
- Continue with branch and bound.

### Quick recap

- Split into halves, list both.
- Sort one, search from the other.
- `2^n` becomes about `2^(n/2)`.
- Memory is the usual limit.

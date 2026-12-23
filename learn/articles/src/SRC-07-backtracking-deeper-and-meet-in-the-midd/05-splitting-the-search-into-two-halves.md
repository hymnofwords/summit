---
id: SRC-07.05
title: "Splitting the search into two halves"
level: L3
hard: false
prereqs: [SRC-07.01]
cues: ["meet in the middle", "split the input in two halves", "two halves of the search", "2^(n/2) instead of 2^n", "n up to 36 or 40", "subset sums of each half", "closest subset sum", "closest to a target", "four lists sum to zero", "pair sums then match", "sort one half and look up the other", "two pointers on sorted sums", "square root of an exponential", "too big for brute force, too small for dp", "halve the exponent"]
---

> [!story] Two friends and a café
> Aisha and Ben live at opposite ends of a long cycle route, and they want to find a route of exactly 36 km that passes through a café somewhere in the middle. Aisha could list every way to ride the whole route, but there are billions of them. Instead each of them plans only the first 18 km from their own end: Aisha writes down every way to ride 18 km from her door, Ben does the same from his. Each list is small, a few hundred thousand lines. Then they compare: Aisha reads out a line, and Ben looks for a line that finishes at the same café. Together they have found every whole route and nobody wrote down more than a few hundred thousand lines. The work is the square root of the work of listing the whole trip.

When a problem asks for the best (or the number) of combinations of `n` items and `n` is about 30 to 44, `2^n` is too much and a table over the answers does not fit. The trick is to cut the items in two halves, list what each half can produce, and *join* the two lists with a sorted look-up. That makes the work about `2^(n/2)` instead of `2^n`. This article is the first taste. Counting versions, uneven splits and the full toolkit come in [[SRC-09]].

### The picture: two lists and a café

> [!picture] Each half plans on its own, then they meet
> The two halves never need to know about each other while they plan. They only meet at the join, where a look-up replaces a double loop.
>
> | In the story | In the search |
> |---|---|
> | the first 18 km from Aisha's door | the sums of subsets of the left half of the items |
> | the first 18 km from Ben's door | the sums of subsets of the right half |
> | the café where the two meet | the target total `T` |
> | Ben looks for a line ending at the same café | binary search, or a sweep, in the sorted right list |
> | the whole route | one left sum plus one right sum |
> | a few hundred thousand lines each | `2^(n/2)` sums per half |

![Two lists of subset sums, the left one with eight sums and the right one sorted. For the target 20 the left sum 11 pairs with the right sum 9.](img/meet.svg)

The trace takes six numbers, `7 -2 11` on the left and `5 3 9` on the right, with target 20. Each half has eight subset sums. For every left sum the program looks at the two right sums on either side of `T` minus that sum.

{{trace: SRC-07/halves.trace.md}}

The left sum 11 wants 9 from the right, and 9 is there: the total 20 is exactly the target, distance 0. The other rows show how far each left sum can get. There were 8 look-ups instead of 64 pairs. With 18 numbers on each side there would be 262,144 look-ups instead of 68 billion pairs.

### The idea in plain words

**When it applies.** Three things need to be true.

1. **The items split into two groups that do not interact.** A subset of the left group and a subset of the right group together form a subset of the whole, with no extra rule linking them.
2. **Each group has a small number of outcomes.** Subsets of 18 items: 262,144. That fits in memory and sorts in a blink.
3. **The final value is a function that joins easily.** Here the total is `left sum + right sum`, so for a given left sum the best right sum is the one nearest `T - left sum`, and a sorted list finds it by binary search.

**The recipe.**

1. Split the items into halves of sizes `n/2` and `n - n/2`.
2. For each half, list the value of every subset (every choice). Keep the values in a vector.
3. Sort the right list. For each value `s` on the left, search the right list for the value closest to what is needed, here `T - s`.

**Two ways to get the look-up.**

- **Binary search.** Sort the right list once; each left value costs `O(log)`. Total `O(2^(n/2) · n)`, mostly in the sort.
- **Two pointers.** Sort both lists, and walk the left list upwards while a pointer walks the right list downwards. Each list is traversed once. The cost is the sort, `O(2^(n/2) · n)`, or less if the lists are built already sorted (below).

**Building the lists already sorted.** Adding a number `x` to a list of subset sums doubles the list: the old sums, and the old sums plus `x`. Both halves are sorted if the old list was, because adding a constant keeps the order. A *merge* of two sorted lists (the same step as in merge sort) makes the new sorted list in linear time. So a sorted list of all `2^k` sums takes `O(2^k)` in total, with no sorting at all. That shaves the factor `n` from the cost.

**The other kind of split.** Sometimes the halves are not items but *positions in a formula*. For `A + B + C + D = 0`, the left half is the pair `A + B` and the right half the pair `C + D`. The lists are the `n^2` pair sums, and the join is "find the opposite number". It is the same idea with a different notion of half.

### A tiny example by hand

Numbers `7, -2, 11` (left) and `5, 3, 9` (right), target 20.

- Left sums, sorted: `-2, 0, 5, 7, 9, 11, 16, 18`. Right sums, sorted: `0, 3, 5, 8, 9, 12, 14, 17`.
- For the left sum 5 we want about 15 from the right. The right list has 14 and 17 on either side of 15, giving totals 19 and 22, so the best distance is 1.
- For the left sum 11 we want 9, and 9 is on the list. Total 20. Distance 0. Nothing can beat that.

### The precise version

Building the sorted sums by merging, and finding the closest pair of one sum from each list with two pointers.

{{code: SRC-07/snippets.cpp region=halves}}

Rules to remember:

1. **Use** `long long`. Sums of 36 numbers up to `10^12` are up to `3.6 · 10^13`, and the answer to a counting problem can reach `n^4`.
2. **Include the empty subset.** The list starts as `{0}`. Without it, the choice "take nothing from this half" is lost.
3. **Negative numbers are fine.** Adding `x` shifts the whole list, so order is kept whatever the sign of `x`. Do not assume sums are non-negative.
4. **Check both neighbours.** The best partner is either the last sum below the wanted value or the first one above it. Check both.
5. **Sizes may differ.** For odd `n` the halves have sizes `n/2` and `n - n/2`. Either is fine.
6. **Memory.** `2^18` long longs is 2 MB; `2^22` is 32 MB. Halves of 20 are comfortable, and halves above 24 are too big.

### Why it works

**In one breath.** Every subset of the whole set is exactly one pair of a left subset and a right subset, so searching all pairs, but looking each partner up cleverly, covers everything.

**The full argument.** There is a one-to-one correspondence between subsets of the whole set and pairs (left subset, right subset): take the left items it holds and the right items it holds. Its sum is the left sum plus the right sum. So the set of totals is exactly `{l + r}` over the pairs of list entries.

For a fixed left sum `l`, we want the right sum `r` that minimises `|l + r - T|`. The function `r ↦ |l + r - T|` decreases while `r < T - l` and increases after it, so its minimum over a sorted list is at one of the two list entries nearest `T - l`: the largest at most `T - l` or the smallest at least `T - l`. Binary search finds the boundary between them. Checking both neighbours covers both cases. Taking the minimum over all `l` gives the best total.

*The two-pointer version.* As `l` increases, `T - l` decreases, so the boundary index in the right list only moves down. A single pointer that starts at the end and moves left never needs to move right. Each list is walked once.

**Which two entries should you inspect?** Suppose the right sums are `0, 4, 9, 15` and the left choice leaves a target of 6. The first sum at least 6 is 9, three away. Its predecessor 4 is only two away. Nothing farther left can beat 4 and nothing farther right can beat 9. If the target is 18, the first sum at least 18 is past the end. Check the last element without reading that end position. If the target is negative here, there is no predecessor to read.

*Why the merge is sorted.* If `S` is sorted then `S + x` (add `x` to each) is sorted. The merge of two sorted lists is sorted, and it contains the old sums and the new ones, which are exactly the sums of the subsets of the longer list of numbers.

**Check on the tiny example.** The pairs are `8 × 8 = 64`, and the table looked at 8 left sums with two right sums each, 16 candidates, and found the distance 0. The best of all 64 pairs is also 0, since 20 is reached once.

### What it costs

Generating a half takes `O(2^(n/2))` with the merge, or `O(2^(n/2) · n)` with a sort. The sweep takes the same again. Memory is `2^(n/2)` numbers per half. For `n = 36` that is 262,144 numbers per half instead of the 68,719,476,736 subsets of the whole set. The factor between them is `2^18 = 262,144`.

| `n` | whole set, `2^n` | halves, `2 · 2^(n/2)` |
|---:|---:|---:|
| 20 | 1,048,576 | 2,048 |
| 30 | 1,073,741,824 | 65,536 |
| 36 | 68,719,476,736 | 524,288 |
| 40 | 1,099,511,627,776 | 2,097,152 |
| 44 | 17,592,186,044,416 | 8,388,608 |

The right end of the table is about where this technique stops: halves of 22 numbers use 32 MB each and can take a second or more to build. Past that, other ideas are needed.

### Example problem E1: the closest load

> **Problem.** A lift can be loaded with any selection of `n` parcels (`1 <= n <= 36`) whose weights are `a_i` (`|a_i| <= 10^12`; a negative weight is a helium balloon). The target load is `T` (`|T| <= 10^14`). Print the smallest possible value of `|s - T|` where `s` is the total weight of some selection (the empty selection has weight 0).
>
> Sample input: `6 20` and the weights `7 -2 11 5 3 9`. Sample output: `0`.

The selection `{11, 9}` weighs exactly 20.

**Plan.**
1. **Halves.** The first `n/2` numbers on the left, the others on the right.
2. **Lists.** All subset sums of each half.
3. **Join.** Sort the right list. For each left sum `s`, find with a binary search the first right sum at least `T - s`, and test it and its predecessor.

{{code: SRC-07/closest.teach.cpp region=solve}}

The program was compared with a brute-force program that tries every subset, up to 14 numbers in the random inputs and 18 in three hand-made ones. The random inputs use weights up to 10, up to 1,000 or up to `10^12`, with negative weights in a quarter of them, and the target is either random or exactly the total weight of all the parcels. The hand-made inputs include one parcel with the target 0, 5 and -5, three parcels with a reachable target and one far out of reach, negative weights with the target 0, two huge cancelling weights, and three 18-parcel inputs with big weights.

**Cost.** `O(2^(n/2) · n)` for the sort and the searches. The binary search is written by hand here: it is short, and it keeps the debug build of the library from checking the whole list on every call.

**Contest version.** Build both lists already sorted by merging, then sweep with two pointers. No sort, no binary search.

{{code: SRC-07/closest.contest.cpp region=snippet}}

### Example problem E2: four lists that add up to zero

> **Problem.** You are given four lists `A`, `B`, `C`, `D` of `n` integers each (`1 <= n <= 1000`, absolute values up to `10^9`). Count the quadruples `(i, j, k, l)` with `A[i] + B[j] + C[k] + D[l] = 0`.
>
> Sample input: `2` and the lists `1 2`, `-1 0`, `-2 3`, `0 -1`. Sample output: `1`.

The only quadruple is `2 + 0 + (-2) + 0`.

**Plan.**
1. **Halves are pairs.** All sums `A[i] + B[j]` form the left list (`n^2` of them), and all sums `C[k] + D[l]` the right one.
2. **Join.** A quadruple works when a left sum and a right sum are opposite numbers. Sort the left list. For every right sum `v`, count how many left sums equal `-v`.
3. **Count with two binary searches.** The number of elements equal to `x` in a sorted list is the position of the first element at least `x + 1` minus the position of the first element at least `x`.

The count can reach `n^4 = 10^12`, so it needs `long long`.

{{code: SRC-07/quad.teach.cpp region=solve}}

The program was compared with a brute-force program over all `n^4` quadruples. The random inputs have 1 to 8 numbers per list and values in `-2..2`, in `-6..6` or in `-10^9..10^9`. The hand-made inputs include one number per list (all zero, all one, and one that cancels), two numbers with cancelling signs, three zeros, `n = 24` lists with small random values, large random values, all zero (the answer is `24^4`) and the extreme values `±10^9`.

**Cost.** Building the lists is `O(n^2)`, the sort `O(n^2 log n)`, and `n^2` look-ups cost `O(log n)` each: about `10^6 · 20` steps for `n = 1000`, against `10^12` for the four loops. Memory: `10^6` long longs, 8 MB.

**Contest version.** Sort both lists and sweep them from opposite ends. When the two current values cancel, count the run of equal values on each side and multiply the run lengths.

{{code: SRC-07/quad.contest.cpp region=snippet}}

Notice what happened in this problem: no subsets were listed at all. The "half" was a pair of lists, and the join was a match of opposite numbers. The technique is about splitting the *work*, not only the set.

### Where the picture breaks

> [!picture] The two friends never need to agree on anything
> Aisha and Ben plan separately and only meet at the café. A search can split only when the two halves really are independent.
>
> | The friends say | The search must also handle |
> |---|---|
> | each of us plans our own half | a rule that links items across the halves (for instance "at most `k` items in total, and those two cannot both be taken") breaks the split |
> | we meet at one café | the join must be a simple function, such as a sum, that a sorted look-up can use |
> | a few hundred thousand lines each | both lists must fit in memory: halves of 24 or more are too big |
> | the two halves are the same size | for odd `n` the sizes differ by one, which costs nothing |
> | any café will do | when we count *all* totals equal to `T`, runs of equal sums must be counted, not only found |

### Mistakes and misconceptions

> [!watch] Forgetting the empty choice in a half
> Starting a list with no entries instead of `{0}` loses every subset that takes nothing from that half, including the empty subset. Start the list with the single entry 0.

> [!watch] Checking one neighbour only
> The best right sum can be on either side of the wanted value. A search that looks only at the first element at least `T - s` misses the case where the element right below it is closer.

> [!watch] 32-bit overflow
> Weights up to `10^12` already overflow `int`. Even `10^9 + 10^9` does. Use `long long` for sums and for the count.

> [!watch] A split across items that interact
> The halves may not share a rule. "No two chosen items may be neighbours" links the item at the end of the left half with the first item of the right half. The split fails, or needs an extra state that records the boundary.

> [!watch] Halves that are too big
> `2^22` sums per half is 32 MB each and the sort is slow. Know the limit before you start: for `n` up to about 44 it works, beyond that it does not.

> [!watch] Counting equal sums once
> In a counting problem, equal values in the two lists must be counted as runs: if the left has 3 copies of `x` and the right 4 copies of `-x`, there are 12 matches. Stepping a pointer past one copy at a time loses the product.

> [!watch] Searching in a list that is not sorted
> For the items 5 and 3, the sums in the order of the masks are `0 5 3 8`. `lower_bound` looks for 3 in this list and stops at the 5, so the 3 seems to be missing. Halving works only in a sorted list. Sort both lists, or build them by merging.

### Check yourself

**1. Count the work.** `n = 40`. How many subset sums are listed per half, and how many in total?

<details class="answer">
<summary>Show answer</summary>

Each half has 20 numbers and `2^20 = 1,048,576` subset sums. In total about two million sums, against `2^40`, about 1.1 trillion, subsets of the whole set.

</details>

**2. Why both neighbours?** The wanted value is 15. Which is closer if the right list holds 14 and 17 on either side of it, and which if it holds 12 and 16?

<details class="answer">
<summary>Show answer</summary>

With 14 and 17 the nearest is 14 (distance 1), the one *below* the wanted value. With 12 and 16 it is 16 (distance 1 against 3), the one *above*. Either side can win, so both must be tested.

</details>

**3. Why sorted by merging?** The list is `0, 3, 5, 8` and the new number is 4. Write the merged list.

<details class="answer">
<summary>Show answer</summary>

The shifted list is `4, 7, 9, 12`. Merging `0 3 5 8` with `4 7 9 12` gives `0, 3, 4, 5, 7, 8, 9, 12`. Every old sum appears twice, once without the 4 and once with it, and the result is sorted without any sorting step.

</details>

**4. Runs of equal values.** In E2 the left list has three 5s and the right list has two -5s at the point where the sweeps meet. How much does that add to the total?

<details class="answer">
<summary>Show answer</summary>

`3 × 2 = 6` quadruples. Each of the three left pairs can combine with each of the two right pairs. A sweep that moves one pointer at a time would add 1 and move on, losing the product.

</details>

**5. Does it apply?** Choose a subset of `n = 40` items so that no two chosen items are neighbours in a row, maximising the total value. Meet in the middle or something else?

<details class="answer">
<summary>Show answer</summary>

Something else. The rule links neighbours, so the halves interact at the cut. A dynamic programme over the row, with one state for "the previous item was taken", does it in linear time. Splitting in two is for problems where the halves are independent.

</details>

**6. Memory.** For `n = 50`, would you split in halves of 25? What would the lists cost?

<details class="answer">
<summary>Show answer</summary>

`2^25 = 33,554,432` sums per half, 256 MB per list as `long long`. Too much for most limits. Splitting in two is not enough at this size. A further split (four parts), a different method, or a smarter representation would be needed.

</details>

### Variants and extensions

- **Counting pairs.** Count, for each left sum, how many right sums equal `T - s`, instead of finding the nearest. Runs of equal values then need counting as products, a point developed in [[SRC-09]].
- **Uneven halves.** Sometimes one half is cheaper to enumerate, for example when one side has many equal items. Put more items on the cheap side.
- **More than a sum.** Any join that a sorted look-up can handle works: "closest to", "at most", "at least", "equal to".
- **Two pointers on the pair sums.** The four-list problem is also called the "two sum" idea applied to the pair sums.
- **Memory tricks.** If only one half fits, store the smaller list and recompute the other half on the fly.

### What to practise next

- Take the practice pack for this article: it gives four problems that use the ideas of all five sections.
- Continue with [[SRC-09]] for counting versions and the full set of ways to split a search.
- Write the brute-force check for a half-and-half program before you write the fast one. All suites in this article do this.

### Quick recap

- Split the work in two halves that do not interact, list what each can produce and join the lists with a sorted look-up.
- The work falls from `2^n` to about `2^(n/2)`; it works for `n` up to about 40 to 44.
- Build sorted lists by merging, and sweep with two pointers.
- Check both neighbours of the wanted value, include the empty choice and use `long long`.
- Count runs of equal values as a product, not one by one.

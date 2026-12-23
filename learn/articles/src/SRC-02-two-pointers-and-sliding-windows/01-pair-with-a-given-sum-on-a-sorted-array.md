---
id: SRC-02.01
title: "Pair with a given sum on a sorted array"
level: L2
hard: false
prereqs: [LNG-03]
cues: ["two pointers", "pair with a given sum", "sorted array", "opposite ends", "i < j", "move left pointer", "move right pointer", "count pairs at most", "closest pair sum", "pair difference", "same direction pointers", "sort first", "distinct pairs", "skip duplicates", "2SUM", "O(n) after sorting", "invariant"]
---

### Why look at every pair?

A shop has `n` items with prices. A customer has a budget and wants **two** items whose prices add up to exactly the budget. The direct way tests every pair: `n(n − 1)/2` checks. For `n = 2 · 10⁵` that is about `2 · 10¹⁰`, far too slow for a one-second limit.

Sorting the prices changes the game. Look at the cheapest and the dearest item together. If their total is **too small**, the cheapest item can never be part of an answer: even with the dearest partner, it falls short, and every other partner is cheaper still. So throw the cheapest away. If the total is **too big**, the dearest item can never work: even with the cheapest partner, it overshoots. So throw the dearest away. Each look removes one item for good, and after at most `n` looks the search is over.

That is the **two pointers method** in its first form: one pointer at each end of a sorted array, walking toward each other. After one sort, the search is `O(n)`, and the whole thing costs `O(n log n)`. The same dance answers many nearby questions: how many pairs fit under a limit, which pair is closest to a goal, which pairs have a given gap. This section builds the idea from the ground up and shows where it stops working.

> [!picture]
> **Everyday picture: a carpenter choosing two planks to bridge a gap.** The planks lie on the ground in order of length, the shortest at the left and the longest at the right. The stream to cross is 31 units wide, and two planks laid end to end must add up to exactly that. The carpenter looks at the two ends of the row. If the two planks are too short together, she gives up on the shortest one for good, because every other partner is even shorter. If together they are too long, she gives up on the longest one for good.
>
> | At the stream | In the program |
> |---|---|
> | planks in order of length | the sorted array `a` |
> | the shortest plank still in play | `a[i]`, the left pointer |
> | the longest plank still in play | `a[j]`, the right pointer |
> | the width of the gap | the target `t` |
> | "too short together, drop the shortest" | `a[i] + a[j] < t`, so `++i` |
> | "too long together, drop the longest" | `a[i] + a[j] > t`, so `--j` |
> | a pair that fits | `a[i] + a[j] == t`, found |
> | one plank left | `i == j`: no pair |

![Eight planks of length 3, 5, 8, 11, 14, 16, 21 and 25 in order. The left pointer is on the plank of 5 and the right pointer on the plank of 25. The total of 30 is below the gap of 31, so the left pointer moves one plank to the right.](img/planks.svg)

### The idea in plain words

**The setup.** The array `a` is sorted in non-decreasing order. We look for positions `i < j` with `a[i] + a[j] = t`. Put `i = 0` and `j = n − 1`.

**One rule per case.** Compute `s = a[i] + a[j]` and compare it with `t`.

- `s = t`: found.
- `s < t`: move `i` one step right.
- `s > t`: move `j` one step left.

Stop when `i` meets `j`. If nothing was found by then, there is no pair.

**Why the rule is safe.** This is the heart of the method, so take it slowly. Suppose `s < t`. Every pair that uses `a[i]` and some other position `k` with `i < k ≤ j` has a sum `a[i] + a[k] ≤ a[i] + a[j] < t`, because `a[k] ≤ a[j]` (the array is sorted). So **no** pair that contains position `i` and a partner inside the window reaches `t`. Position `i` can be discarded without losing any answer. The case `s > t` is the same argument seen in a mirror: every pair using `a[j]` with a partner `a[k]`, `i ≤ k < j`, has `a[k] + a[j] ≥ a[i] + a[j] > t`.

We can state it as an **invariant**: at every moment, every pair that contains a position outside `[i, j]` has already been ruled out. At the start the window is the whole array, so the invariant holds with nothing to check. Each step keeps it true, and when the window has shrunk to one position, no pair is left.

**Why it is fast.** Each step moves one pointer by one place, and the two pointers can move at most `n − 1` times in total before they meet. So the pointer phase is `O(n)`. Sorting costs `O(n log n)` and dominates.

**Unsorted input and original positions.** If the statement gives an unsorted array and asks for the **values**, sort and go. If it asks for the **positions** in the original order, sort pairs `(value, original index)` instead, and report the saved indices. Sorting destroys positions, so keep them with the values.

**Counting pairs under a limit.** To count pairs with `a[i] + a[j] ≤ limit`, notice that when `a[i] + a[j] ≤ limit`, the value `a[i]` also fits with every position between `i + 1` and `j`, since those values are no larger than `a[j]`. That is `j − i` pairs in one step. Add `j − i` to the count and move `i` right. Otherwise move `j` left. The total is again one pass, so a count that could reach `2 · 10¹⁰` takes `O(n)` after sorting. The count needs `long long`.

**The closest pair to a goal.** If no pair matches exactly, you might want the pair whose total is nearest to `t`. Run the same loop, record `|s − t|` at every step, and keep the smallest. This is safe for the same reason as before. When a total is too small, the largest remaining partner gives the total closest to `t` from below for that left value, so dropping the left value loses no better pair. The mirror holds for a total that is too big.

**Distinct pairs, with duplicates in the array.** When values repeat, the same pair of values could be reported many times. After finding a match, step `i` past every copy of `a[i]` and `j` past every copy of `a[j]`. Be careful when the two values are equal (like `4 + 4`): the checks `i < j` in the skipping loops keep the pointers from crossing.

**Both pointers moving the same way.** Not every pair problem has the pointers meeting. For "is there a pair with `a[j] − a[i] = d`?" on a sorted array, both pointers start at the left. If the gap is too small, move `j` right to enlarge it. If the gap is too large, move `i` right to shrink it. The monotonic idea is the same, only the geometry changes. [[SRC-02.02]] studies this same-direction shape properly.

### The precise version

The basic search on a sorted array:

{{code: SRC-02/pair.cpp region=find-pair}}

Counting how many pairs fit under a limit:

{{code: SRC-02/pair.cpp region=count-at-most}}

The pair whose total is nearest to a goal:

{{code: SRC-02/pair.cpp region=closest-pair}}

Every pair of values with the goal sum, listed once even when values repeat:

{{code: SRC-02/pair.cpp region=distinct-pairs}}

And a pair with a given difference, where both pointers walk to the right:

{{code: SRC-02/pair.cpp region=difference-pair}}

{{trace: SRC-02/pair.trace.md}}

The first two tables follow the planks `3 5 8 11 14 16 21 25`. With the gap 30 the pointers find `5 + 25` after two looks. With the gap 31 the pointers meet after seven looks with no pair, and the totals close in on 31 from both sides (`30` and `32`). The third table counts pairs with a total of at most 10 among `7 2 9 4 4 1 8`: the first row adds six pairs at once. The remaining lines list the value pairs with sum 8, the closest gap to 31 and to 100, and a difference check. The program compared all five routines with a double loop on 3,000 random arrays.

### Example 1 · Two planks for a gap

The planks are `3 5 8 11 14 16 21 25`, already sorted. The gap is 31. Which two planks, if any, add up to 31?

Start with `i = 0` (plank 3) and `j = 7` (plank 25). The sum is 28, too short, so drop plank 3. Next the sum of 5 and 25 is 30, still too short, so drop plank 5. Now 8 and 25 give 33, too long, so drop plank 25. Next 8 and 21 give 29, too short, drop 8. Then 11 and 21 give 32, too long, drop 21. Then 11 and 16 give 27, drop 11. Then 14 and 16 give 30, drop 14. Now only one plank is left, and the answer is "no pair".

Check by listing all pairs that could work: for 31, the partner of 3 would be 28, of 5 it would be 26, of 8 it would be 23, of 11 it would be 20, of 14 it would be 17, of 16 it would be 15. None of those partners exists in the row ✓.

For the gap 30 the walk is shorter: the first look gives 28 (drop 3), the second gives `5 + 25 = 30`, found in two looks.

One more thing to see here: the walk made seven looks for eight planks. That is the bound: at most `n − 1` looks. A double loop would have made 28.

### Example 2 · How many pairs fit under a budget?

A customer has a budget of 10 and the prices are `7 2 9 4 4 1 8`. How many pairs of **different positions** have a total of at most 10?

Sort: `1 2 4 4 7 8 9`. Start with `i = 0`, `j = 6`.

- `1 + 9 = 10 ≤ 10`: the value 1 fits with every value from position 1 to 6, that is 6 pairs. Add 6 and move `i` right.
- `2 + 9 = 11 > 10`: drop the 9 (`j = 5`).
- `2 + 8 = 10 ≤ 10`: the value 2 fits with positions 2 to 5, that is 4 pairs. Total 10. Move `i` right.
- `4 + 8 = 12`: drop 8. `4 + 7 = 11`: drop 7 (`j = 3`).
- `4 + 4 = 8`: one pair (positions 2 and 3). Total 11. Move `i` right and the pointers meet.

The answer is 11. A double loop would confirm it, and the program in the trace did exactly that on thousands of random arrays.

Two things to notice. The two 4s are different positions, so `4 + 4` is a legal pair; the method counts positions, not distinct values. And counting is cheap even when the answer is huge: with `n = 2 · 10⁵` and a large limit, the count is about `2 · 10¹⁰`, produced by adding `j − i` at each of at most `n` steps.

### Example 3 · Repeated values and the closest total

The list `1 2 2 3 4 4 4 5 6 6` is sorted. Which pairs of **values** add up to 8, each listed once?

Start at the ends: `1 + 6 = 7` is small, so move `i`. Then `2 + 6 = 8`: found. Record `(2, 6)`. Now skip every 2 on the left and every 6 on the right, so `i` lands on the 3 and `j` on the 5. Then `3 + 5 = 8`: record `(3, 5)`, skip them, and `i` and `j` land on the first 4 and the last 4. Then `4 + 4 = 8`, record `(4, 4)`, and the skipping loops stop because `i < j` fails. Without skipping, the first match `(2, 6)` would have been reported four times (two 2s times two 6s).

For the closest total, look again at the planks and the goal 100. No pair reaches it, so the best is the biggest pair, `21 + 25 = 46`, and the gap is 54 ✓. The loop reports it when the pointers sit at the two ends and then keeps walking inward, where totals only get smaller and further away.

To end with a caution: the closest-total loop tracks the gap at **every** look, not only when the pointers move to a better pair. A common slip is to check only at the end, which gives the wrong answer when the best pair appears in the middle of the walk.

> [!why]
> **Why no answer is lost.** Take any answer `(p, q)` with `p < q`, and suppose the pointers have not yet passed it, so `i ≤ p` and `q ≤ j`. If `i < p` and `j > q`, the pointer moves cannot touch the answer. The only danger is when the algorithm discards `p` or `q`. It discards `i` only when `a[i] + a[j] < t`, and then `i = p` would give `a[p] + a[q] ≤ a[p] + a[j] < t`, contradicting that `(p, q)` is an answer. The same argument protects `q`. So as long as an answer exists, the pointers can never jump past it, and one of the looks lands on it.

### What it costs

| Task | Time | Extra memory |
|---|---|---|
| sort the array | `O(n log n)` | typically `O(log n)` stack for `std::sort`, plus `O(n)` if copied |
| find a pair with a given sum | `O(n)` after sorting | `O(1)` |
| count pairs at most a limit | `O(n)` scan, `O(n log n)` including the helper’s sort | `O(1)` for the scan, `O(n)` for the helper’s copy of an lvalue vector |
| closest pair to a goal | `O(n)` after sorting | `O(1)` |
| all distinct pairs with a sum | `O(n + k)` after sorting, `k` = pairs reported | `O(k)` |
| the double loop | `O(n²)` | `O(1)` |
| a hash set, one pass | `O(n)` average | `O(n)` |

For an unsorted array, a hash set answers the existence question in `O(n)` average time and `O(n)` extra space. Poor hashing can push the total time to `O(n²)`. On already sorted data the two-pointer scan takes linear time and a constant number of working variables. The `countPairsAtMost` helper accepts the vector by value so it can sort without changing the caller’s array.

The pair count can reach `n(n − 1)/2`, about `2 · 10¹⁰` for `n = 2 · 10⁵`, so store it in `long long`. The sums of two values up to `10⁹` fit in `long long` (and not in `int`).

### Where the picture breaks

- **Planks are positive lengths.** The method does not care about the sign of the values. It uses only the order. Negative prices work exactly the same way.
- **The carpenter can lay planks in any order.** The method needs the array sorted. On an unsorted array, the pointer rules are meaningless.
- **A plank can be used once.** The condition `i < j` means one position cannot pair with itself. If the statement lets one item be used twice, the loop condition becomes `i ≤ j`.
- **A gap is exact.** For an exact match among a few values this is fine. For many queries with different targets on the same array, one walk per query costs `O(n)`, and a hash set or binary search may suit better ([[SRC-03]]).
- **A stream has two banks.** The method handles **pairs**. For triples, you fix one value first ([[SRC-02.04]]).

### Common mistakes

> [!watch]
> **Forgetting to sort.** Symptom: wrong answers that depend on the order of input. Cause: the pointer rules assume a sorted array. Fix: sort first, and sort `(value, index)` pairs when positions matter.

> [!watch]
> **Moving the wrong pointer.** Symptom: an infinite loop or a missed pair. Cause: `--j` on a small total, or `++i` on a big one. Fix: small total, `i` goes right; big total, `j` goes left. Write the rule on a comment line.

> [!watch]
> **Using** `i <= j`. Symptom: an element paired with itself. Cause: the loop condition lets the pointers meet on the same position. Fix: `while (i < j)` for pairs of different positions.

> [!watch]
> **Adding to the count with** `int`. Symptom: wrong or negative counts on large inputs. Cause: the count reaches `2 · 10¹⁰`. Fix: `long long count`, and add `j − i` as a `long long`.

> [!watch]
> **Reporting duplicates many times.** Symptom: the same value pair printed again and again. Cause: after a match only one pointer moves. Fix: skip all copies of both values, keeping `i < j` in the skipping loops.

> [!watch]
> **Measuring the closest pair only at the end.** Symptom: a gap larger than the true best. Cause: the best pair appeared mid-walk and was never recorded. Fix: update the best on every look.

> [!watch]
> **Adding 1 instead of** `j − i`. Symptom: a count that is much too small. Cause: for "total at most 9" in `1 3 4 6 8`, the pair `1 + 8` fits. Then 1 also fits with 3, 4 and 6, but only one pair is counted. In the end you get 2 instead of 6. Fix: add `j − i`, and then move `i`.

### Check yourself

1. **Q1:** The sorted array is `2 4 7 9 12 15`. Walk the pointers for the target 16 and give the pair.

<details class="answer">
<summary>Show answer</summary>

Start `2 + 15 = 17`, too big, so `j` moves left. Then `2 + 12 = 14`, too small, so `i` moves right. Then `4 + 12 = 16`: found, the pair `(4, 12)`.

</details>

2. **Q2:** Why is it safe to drop `a[i]` when `a[i] + a[j] < t`?

<details class="answer">
<summary>Show answer</summary>

Every other partner in the window is no larger than `a[j]`, so the sum of `a[i]` with any of them is at most `a[i] + a[j]`, which is below `t`. No pair containing `a[i]` can reach `t`.

</details>

3. **Q3:** For the sorted array `1 3 4 6 8` and the limit 9, how many pairs have a total of at most 9?

<details class="answer">
<summary>Show answer</summary>

`1 + 8 = 9` fits: 4 pairs (1 with 3, 4, 6 and 8). Then `3 + 8 = 11` is too big, so `j` moves left, and `3 + 6 = 9` fits: 2 pairs (3 with 4 and 6). Then `4 + 6 = 10` is too big, `j` moves left, and the pointers meet. Total 6.

</details>

4. **Q4:** What changes if the same item may be used twice in the pair?

<details class="answer">
<summary>Show answer</summary>

The pointers may meet on one position, so the loop runs while `i <= j`. A pair `(i, i)` is then allowed when `2 · a[i]` equals the target.

</details>

5. **Q5:** An unsorted array and a question about original positions. How do you keep them?

<details class="answer">
<summary>Show answer</summary>

Make an array of `(value, index)` pairs and sort it by value. Run the pointers on the values, and read the stored indices when a pair is found.

</details>

6. **Q6:** The sorted array is `1 2 5 8` and the target is 10. Which steps do the pointers make?

<details class="answer">
<summary>Answer</summary>

`1 + 8 = 9` is too small, so `i` moves to the 2. `2 + 8 = 10` is the pair. Two looks are enough.

</details>

### Variants and extensions

- **Pairs with a given difference.** Both pointers walk right: widen the gap by moving `j`, narrow it by moving `i` ([[SRC-02.02]] has the same shape).
- **Counting pairs inside a range.** Count pairs with total at most `hi`, and subtract pairs with total at most `lo − 1`.
- **Binary search instead of the second pointer.** For each `i`, find its partner with `lower_bound` in `O(log n)`. That gives `O(n log n)` and handles queries on a few different targets ([[SRC-03]]).
- **Hash set.** One pass with a set of values already seen: `O(n)` average, no sort, but no ordered output and no counting trick.
- **Two sorted arrays.** One pointer in each array, one from the left and one from the right: pair an element of `a` with one of `b` ([[SRC-02.03]]).
- **Triples.** Fix one value, then run the pair search on what is to its right ([[SRC-02.04]]).

### What to practise next

- **Drill 1:** by hand, run the pointers on `2 3 5 8 11 14` for the targets 13 and 20, and write each look.
- **Drill 2:** write `findPair`, `countPairsAtMost` and `closestPairGap`, and test them against a double loop on 1,000 random arrays ([[CON-03.07]]).
- **Drill 3:** change `findPair` so that it reports the original positions of an unsorted array, and test it on arrays with repeated values.

### Quick recap

- Sort, put one pointer at each end, and compare `a[i] + a[j]` with the target.
- Too small: `++i`. Too big: `--j`. Equal: found.
- The rule is safe because the discarded value cannot reach the target with any partner left.
- Each step removes one position, so the walk is `O(n)` after an `O(n log n)` sort.
- When `a[i] + a[j]` fits under a limit, add `j − i` pairs at once.
- Skip equal values after a match to list each value pair once.
- Use `long long` for counts and sums, and keep original positions by sorting `(value, index)`.

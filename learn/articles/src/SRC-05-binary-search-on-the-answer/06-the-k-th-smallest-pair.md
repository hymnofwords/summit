---
id: SRC-05.06
title: "The k-th smallest sum or product of a pair"
level: L4
hard: false
prereqs: [SRC-05.05, SRC-02.01]
cues: ["k-th smallest sum", "k-th smallest product", "k-th number in a multiplication table", "count pairs with sum at most x", "too many pairs to list"]
---

> [!story] The set menu
> A café offers 200,000 starters and 200,000 mains. A set menu is one of each, and its price is the sum of the two. The owner wants to advertise "the 1,000,000th cheapest menu" and asks you for its price.
>
> There are 40 billion menus. You cannot write the prices down, and you cannot sort them. But there is one question about them that you can answer quickly: **how many menus cost at most 12 euros?**

### The picture

> [!picture] A staircase through a table of prices
> Put the starters in order down the side and the mains in order along the top. Each cell holds a menu price. Prices grow to the right and downwards. The cells with a price of at most `x` fill the top left corner, and their border is a staircase.
>
> | In the café | In the program |
> |---|---|
> | the sorted starters and mains | the sorted lists `a` and `b` |
> | the guessed price limit | the middle of the search, `mid` |
> | the staircase border | the finger `j`, which only moves left |
> | the number of cells inside | `sumsAtMost(a, b, mid)` |
> | "that is at least k menus" | the guess is big enough |

![The cells with a sum of at most 10 form a staircase in the sorted table](img/kpair.svg)

### The idea in plain words

You do not look for the k-th menu. You guess a price `x` and count the menus up to that price. If the count is at least `k`, the k-th cheapest menu costs at most `x`. If the count is smaller, it costs more. That is a check that flips once, so binary search finds the exact price ([[SRC-05.01]]).

The counting has to be fast. It must never touch all the pairs. With sorted lists one walk along the staircase is enough.

### A tiny example by hand

Take `a = 1 5 8`, `b = 2 3 9` and `k = 5`. The nine sums in order are 3, 4, 7, 8, **10**, 10, 11, 14, 17. The fifth is 10. Now find it without the list.

| guess `x` | row 1 | row 5 | row 8 | count | verdict |
|---:|---:|---:|---:|---:|---|
| 9 | 2 | 2 | 0 | 4 | fewer than 5: the answer is larger |
| 12 | 3 | 2 | 2 | 7 | at least 5: 12 is big enough |
| 10 | 3 | 2 | 1 | 6 | at least 5: 10 is big enough |

9 is too small and 10 is big enough, so the answer is 10.

Look at the last row again. The count for 10 is 6, not 5, because two menus cost exactly 10. This is why the check says "at least `k`" and never "exactly `k`". For `k = 5` and for `k = 6` the answer is the same price.

### The precise version

Let `C(x)` be the number of pairs with `a[i] + b[j] ≤ x`. The k-th smallest sum is the smallest `x` with `C(x) ≥ k`.

1. Sort both lists.
2. Set `lo` to one less than the smallest sum. There `C(lo) = 0`, a sure no. Set `hi` to the largest sum, where every pair counts, a sure yes.
3. While `hi - lo > 1`, test the middle. If `C(mid) ≥ k`, move `hi` to `mid`, otherwise move `lo`.
4. The answer is `hi`.

{{code: SRC-05/kpair.main.cpp region=sums}}

The count uses the two-finger walk from [[SRC-02.01]]. As `v` grows, fewer values of `b` still fit, so the finger `j` moves only to the left.

### Why it works

**The answer is a real price.** Binary search tests numbers that may not be the price of any menu. Can it end on such a number? No. Let the search end at `hi`. Then `C(hi) ≥ k` and `C(hi - 1) < k`. So the count grows exactly at `hi`, which means that at least one pair has the sum `hi`.

**It is the k-th one.** Fewer than `k` pairs are below `hi`, and at least `k` are at or below it. In the sorted list of all sums, position `k` therefore holds the value `hi`.

**In one breath.** Counting up to `x` is monotone, and it jumps only at values that occur.

**Check on the tiny example.** `C(9) = 4` and `C(10) = 6`. The jump happens at 10 ✓.

### What it costs

Sorting costs `O(n log n + m log m)`. One count costs `O(n + m)`. The number of rounds is the logarithm of the range of sums, about 32 for values up to `10^9`. For two lists of 200,000 values that is about 13 million steps, against 40 billion pairs.

The memory is the two lists. No pair is ever stored.

### Example problem E1: products with mixed signs

> **Problem.** Given two lists of whole numbers, some of them negative, print the k-th smallest product `a[i] · b[j]`.
>
> Limits: up to `2 · 10^5` values in each list, `|values| ≤ 10^9`.
>
> Example: `a = -3 2`, `b = -4 5`. The products are 12, -15, -8 and 10. In order: -15, -8, 10, 12. For `k = 2` the answer is -8.

**From first reading to a plan.** The outer search is the same. Only the count changes, and here the sign of `a[i]` matters. Fix one value `v = a[i]` and ask which `b` satisfy `v · b ≤ x`:

- `v > 0`: divide by `v`, so `b ≤ x / v`, rounded down. These are the first values of the sorted `b`.
- `v < 0`: dividing by a negative number turns the sign round, so `b ≥ x / v`, rounded **up**. These are the last values.
- `v = 0`: the product is 0. Every `b` counts if `x ≥ 0`, otherwise none.

{{code: SRC-05/kpair.main.cpp region=products}}

Each `v` costs one binary search in `b`, and there are 61 rounds of the outer search, because products reach `10^18`. The total is `O(n log m · 61)`, about 200 million simple steps for full limits. If that is too slow, two fingers can replace the inner search, one for the positive and one for the negative part.

C++ division rounds towards zero, not down. That is why the code has its own `floorDiv` and `ceilDiv`. For `-7 / 2`, C++ gives -3, but the floor is -4.

### Worked example: the multiplication table

The table with `n` rows and `m` columns holds `i · j` in row `i` and column `j`. What is its k-th smallest entry? Here nothing has to be sorted or stored. Row `i` contains `i, 2i, 3i, …`, so the number of entries up to `x` in this row is `min(m, x / i)`. The count is one short loop over the rows, which adds up these `n` numbers. It needs no array at all, so `n = 10^5` rows with 60 guesses are 6 million steps.

For a 3 by 3 table and `x = 3` the rows give 3, 1 and 1, together 5. The entries are 1, 2, 2, 3, 3, 4, 6, 6, 9, so five of them are indeed at most 3. The median of this table, entry number 5, is 3.

### Finding the pair itself

Sometimes the task wants the pair and not only its value. You know the value `x` now. Run the walk once more: for each `v`, the finger `j` stops behind the last `b` with `v + b ≤ x`. If `b[j-1]` gives exactly `x`, you have found a pair. That is one more pass, `O(n + m)`.

If the pairs have to be numbered fairly, for example "among equal prices, the starter with the smaller number comes first", count how many pairs are strictly cheaper than `x`. The rest, `k` minus that count, is the position among the pairs with the price `x`. Walk through these in the order that the statement asks for.

This two-step plan, first the value and then the object, keeps the binary search clean. Mixing both into one loop is a common source of mistakes.

### Four relatives

**The k-th largest.** Among `N` values, the k-th largest is the `(N + 1 - k)`-th smallest. Convert once and keep one program.

**The sum of the k best pairs.** Find the k-th best value `x`. Add up all pairs strictly better than `x` with prefix sums of `b`, then add `x` once for every pair still missing. This handles ties without any special case.

**Pairs within one list.** If `i < j` is demanded, count all ordered pairs, subtract the pairs of an element with itself that also fit, and halve.

**The k-th smallest distance in one list.** Count pairs with `a[j] - a[i] ≤ x` using a window: for each `j`, the finger `i` moves right until the distance fits.

All four are the same machine with another counter. When you meet a new version, write the counter first and test it alone.

### Where the picture breaks

> [!picture] Where the staircase stops helping
>
> | The picture suggests | What is true |
> |---|---|
> | the border is always one staircase | with mixed signs a product table is not sorted in one direction; treat each sign on its own |
> | the search shows you the pair | it shows only the value; run the walk once more to find a pair with that value |
> | counting is always one walk | for sums over a tree or over all blocks of a list, the counter is a different algorithm |

### Mistakes and misconceptions

> [!watch] Testing for exactly `k`
> With two menus at the same price the count may jump from 4 to 6. A test for "exactly 5" never succeeds.

> [!watch] Trusting C++ division for negative numbers
> `-7 / 2` is -3. For the count you need the floor, -4. The program is right on all positive tests and wrong later.

> [!watch] A range that is too small
> For products of values up to `10^9`, the answer may be `-10^18`. If `lo` starts at `-10^18` itself, that answer is never returned, because `lo` must be a sure no.

> [!watch] Counting pairs in `int`
> Two lists with 200,000 values each have 4 · 10^10 pairs. The counter overflows, `count >= k` gives a random answer, and the binary search goes to the wrong side. Count in `long long`, and read `k` as `long long` too.

> [!watch] Two pointers on unsorted lists
> The pointer in `b` moves only to the left, because larger `a` need smaller `b`. If `a = 5, 1`, it has gone too far for the 1, and pairs are missing. The result looks plausible. Sort both lists first.

> [!watch] Using a heap for a large `k`
> A heap that pops the cheapest pair one by one costs `O(k log n)`. That is good for `k` up to about a million and hopeless for `k = 10^10`.

> [!watch] Expecting that the answer changes when a pair is equal
> For `a = 1 1`, `b = 2 2` there are four pairs with the sum 3. The 1st, 2nd, 3rd and 4th smallest are all 3. If you count only different sums, you find no 2nd one and run to the end of the range. Count pairs, with repeats.

### Check yourself

**1. Compute by hand.** `a = 1 4`, `b = 2 6`. How many sums are at most 6? What is the third smallest sum?

<details class="answer">
<summary>Answer</summary>

The sums are 3, 7, 6 and 10. Two of them are at most 6. The third smallest is 7.

</details>

**2. Predict.** The search range runs from -1 to `10^9`. About how many counts are made?

<details class="answer">
<summary>Answer</summary>

About 30, since each round halves the range and `2^30` is about `10^9`.

</details>

**3. Explain it back.** Why can the search not return a price that no menu has?

<details class="answer">
<summary>Answer</summary>

At the end the count at `hi` is at least `k`, and the count at `hi - 1` is below `k`. The count can change only at a value that occurs, so `hi` occurs.

</details>

**4. Find the bug.** For products someone writes `if (v < 0) count += upper_bound(b, x / v)`.

<details class="answer">
<summary>Answer</summary>

For negative `v` the condition is `b ≥ x / v`. So the values at the **end** of the sorted list count, from `lower_bound` of the quotient rounded up.

</details>

**5. What changes if.** you want the k-th smallest quotient `a[i] / b[j]` of positive numbers?

<details class="answer">
<summary>Answer</summary>

Guess a real number `x` and count the pairs with `a[i] ≤ x · b[j]`. Both lists are sorted, so the finger walk works again. Use a fixed number of rounds ([[SRC-05.04]]), and remember the best fraction seen if the exact pair is needed.

</details>

**6.** How do you count the pairs with a sum of at most `x` without a binary search for each element?

<details class="answer">
<summary>Answer</summary>

With two pointers over the sorted lists. While `a[i]` grows, the largest fitting `b[j]` can only move to the left. So `j` walks once through the list, and one count costs `O(n + m)` steps.

</details>

### Change one thing

The café adds a rule: starter number `i` may only be combined with mains number `i` or higher, in the original order. Predict whether the staircase survives.

It does not. After sorting, the original numbers are mixed up, so "fits the price" and "allowed" are two separate conditions. Counting them together is a job for sorting plus a Fenwick tree ([[DS-07.03]]). The outer binary search stays exactly as it was.

### Quick recap

- "k-th smallest of very many values" means: guess a value and count.
- The check is `count ≥ k`. The answer is the first value that passes, and it always occurs.
- Sorted sums: one finger walk, `O(n + m)`.
- Products: split by the sign of `a[i]` and round in the right direction.
- Multiplication table: `min(m, x / i)` per row.

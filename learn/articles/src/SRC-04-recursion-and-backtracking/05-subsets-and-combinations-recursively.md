---
id: SRC-04.05
title: "Subsets and combinations, recursively"
level: L2
hard: false
prereqs: [SRC-04.01]
cues: ["subsets and combinations recursively", "take or skip", "include or exclude each item", "all subsets recursion", "choose k of n", "combinations in increasing order", "loop bound n minus need plus one", "pascal's triangle counts", "sum divisible by m", "first combination in dictionary order", "repeated values in the list", "combinations with repetition", "subsets of size k", "pruning when not enough items remain", "recursion versus bit masks"]
---

### Two ways to pick things

Subsets and combinations appear in two forms:

- **All subsets** of `n` items: each item is in or out, so there are `2^n` of them.
- **Combinations**: the subsets of exactly `k` items, `C(n, k)` of them. Order inside a subset does not matter, so `{1, 3}` and `{3, 1}` are the same combination.

[[SRC-01.04]] showed how to walk through all subsets with a loop over bit masks. That is short and fast when `n ≤ 20`. Recursion does the same job, and it has three advantages: it can **cut off** a branch as soon as the choices so far make a rule impossible ([[SRC-04.03]]); it can **stop at the first answer**; and the state can be anything you like, not only a mask. This section writes both recursions and uses them to count combinations whose sum has a given property.

> [!picture]
> **Everyday picture: packing a suitcase.** You stand by a pile of `n` items and a suitcase. You go through the pile one item at a time and decide: **in** or **out**. After the last item the suitcase holds one particular subset. To list every way of packing, you go back to the last item you decided, flip your decision, and carry on. The decisions form a tree with two branches at each level, and its leaves are the subsets.
>
> | At the pile | In the search |
> |---|---|
> | the item you are looking at | the index `i` |
> | the suitcase | the list `chosen` |
> | "in" | `chosen.push_back(i)`, then recurse |
> | "out" | recurse without touching `chosen` |
> | taking an item out again | `chosen.pop_back()` |
> | the pile is empty | `i > n`: the suitcase is one subset |
> | the case is already full | `chosen.size() == k`: record and return |

![A tree of three decisions for items 1, 2 and 3, each either skipped or taken. The eight leaves are the eight subsets, from the empty set to the full set.](img/suitcase.svg)

### The idea in plain words

**Take or skip.** Write `go(i)` for "items `1 … i−1` are decided; now decide item `i`". If `i > n`, record the current subset. Otherwise call `go(i + 1)` twice: once without item `i`, and once with it (and undo afterwards). The tree has `n` levels of binary decisions and `2^n` leaves. If you try *skip* before *take*, the subsets of `{1, 2, 3}` come out as

`{}`, `{3}`, `{2}`, `{2, 3}`, `{1}`, `{1, 3}`, `{1, 2}`, `{1, 2, 3}`.

The order looks odd, but it has a pattern: the last item changes fastest.

**Combinations in a loop.** For combinations of size `k` there is a neater form than "take or skip", because it lists each combination in increasing order and in dictionary order between combinations. The function `go(next)` receives the smallest value still allowed and picks the next element of the list:

1. If the list has `k` elements, record it and return.
2. For each value `v` from `next` up to a limit: append `v`, call `go(v + 1)`, remove `v`.

Because the next call starts at `v + 1`, the list is always strictly increasing, so each combination is built in exactly one way. With `n = 5` and `k = 3` the output is

`{1,2,3} {1,2,4} {1,2,5} {1,3,4} {1,3,5} {1,4,5} {2,3,4} {2,3,5} {2,4,5} {3,4,5}`

ten lists, as `C(5, 3) = 10`, in dictionary order.

**The loop bound is a cut-off.** If the list needs `need` more elements, the value `v` must leave room for `need − 1` larger values after it, so `v ≤ n − need + 1`. Without this bound the loop would try values such as `5` as the first element of a triple, and the call would find only two larger values and fail deep inside. With the bound the search never starts a branch that cannot be completed. It is the "cannot reach the target" cut-off of [[SRC-04.03]] in its simplest form.

**Counting combinations.** The count `C(n, k)` follows Pascal's rule: `C(n, k) = C(n−1, k−1) + C(n−1, k)`, "a combination either contains the last value or it does not". The recursion reproduces exactly these numbers:

| n | k = 0 | k = 1 | k = 2 | k = 3 | k = 4 |
|---:|---:|---:|---:|---:|---:|
| 4 | 1 | 4 | 6 | 4 | 1 |
| 5 | 1 | 5 | 10 | 10 | 5 |
| 6 | 1 | 6 | 15 | 20 | 15 |
| 7 | 1 | 7 | 21 | 35 | 35 |
| 8 | 1 | 8 | 28 | 56 | 70 |

**Carrying a summary in the state.** To count the triples from `1 … 10` whose sum is divisible by 5, add the running sum as a parameter: `go(next, sum)`. When the list is full, test `sum % m == 0`. The search finds 24 such triples, and the first in dictionary order is `{1, 2, 7}`. A summary like the sum is cheap to update (`sum + v`) and needs no undo, because it is passed by value.

**Comparing with bit masks.** Both forms visit the same sets:

| | bit masks (loop over `0 … 2^n − 1`) | recursion |
|---|---|---|
| code | very short | slightly longer |
| speed per subset | tiny | small |
| cut-offs | hard to add | easy |
| stop early | needs a `break` out of a loop | return `true` up the chain |
| state beyond the subset | recompute the sum each time | carry it as a parameter |
| `n` above 20 | impossible | possible when cut-offs are strong |

When the work per subset is `O(n)` (summing the elements) the mask loop costs `O(n · 2^n)`. With recursion carrying the sum, the work per node is `O(1)`.

**Repeated values.** If the list has equal values, "take or skip" produces the same set several times (picking the first copy of `2` or the second looks different to the search). Sort the values; when you *skip* a value, skip every copy of it that follows with it, or in the loop form, at one level skip a value equal to the previous value tried at that level. Each distinct subset is then produced once.

**Combinations with repetition.** If a value may be used more than once (choose `k` numbers from `1 … n` where repeats are allowed, in non-decreasing order), call `go(v)` instead of `go(v + 1)`. The list is then non-decreasing, and the count is `C(n + k − 1, k)`.

### The precise version

All subsets by take or skip:

{{code: SRC-04/subsets.cpp region=take-or-skip}}

Combinations in increasing order, with the loop bound as a cut-off:

{{code: SRC-04/subsets.cpp region=combinations}}

Counting the combinations whose sum is divisible by `m`, and remembering the first:

{{code: SRC-04/subsets.cpp region=count-and-first}}

And a check with bit masks:

{{code: SRC-04/subsets.cpp region=mask-check}}

{{trace: SRC-04/subsets.trace.md}}

The trace starts with the eight subsets of `{1, 2, 3}` in the order of the search, and then the ten combinations of three from five. The table of counts matches Pascal's triangle, the triples with a sum divisible by 5 number 24 and the first is `{1, 2, 7}`, and the last line says the recursion matched the mask loop for every `n` up to 12 and every `k`, 91 pairs in all, including the divisible-sum counts.

### Example 1 · Reading the take-or-skip tree for n = 3

The order of calls with the choice made at each level:

| call | decided so far | action |
|---|---|---|
| go(1) | nothing | skip 1 |
| go(2) | skip 1 | skip 2 |
| go(3) | skip 1, 2 | skip 3 |
| go(4) | skip 1, 2, 3 | record `{}` |
| go(3) | skip 1, 2 | take 3 |
| go(4) | `{3}` | record `{3}` |
| go(2) | skip 1 | take 2, then skip 3: record `{2}` |
| … | `{2}` | take 3: record `{2, 3}` |
| go(1) | nothing | take 1, and the same four lists follow with 1 in front |

So there are eight records, and the last four are the first four with `1` added, which shows the structure: *the subsets of `n` items are the subsets of the first `n − 1` items, each with and without the last.* That sentence is the recursion.

### Example 2 · The loop bound at work

List the triples of `1 … 5`. When the list is empty, `need = 3`, so `v` runs up to `5 − 3 + 1 = 3`. The first element can only be 1, 2 or 3. If `v = 3` is chosen, the list is `{3}` and `need = 2`, so the next value runs up to `5 − 2 + 1 = 4`, and the only triple is `{3, 4, 5}`. Without the bound, the search would also try 4 and 5 as the first element and run into dead ends. Counting calls for `n = 20`, `k = 3`, the bounded loop makes `1 + 18 + 171 + 1140 = 1330` calls (the number of lists of lengths 0 to 3 that can still be completed), while an unbounded version would start many more.

### Example 3 · A rule on the sum

Count triples from `1 … 10` with a sum divisible by 5. The first triple in dictionary order is `{1, 2, 7}` with sum 10: `{1, 2, 3}` to `{1, 2, 6}` have sums 6 to 9, and `7` is the first third element that makes 10. The second is `{1, 3, 6}` (sum 10), and so on to a total of 24. Here the recursion carries the sum as a parameter, so each node costs one addition and the test at the leaf costs one remainder. A loop over masks would add up the chosen numbers for each of the 1,024 masks and then filter by popcount. For these small numbers the difference is tiny, but for `n = 30` with `k = 5`, the recursion makes about 170,000 calls against `2^30` masks.

> [!why]
> **Why each combination appears exactly once.** A combination is a set, so we list its elements in increasing order. The search builds exactly the increasing lists: the next call starts above the value chosen last, so no list is built out of order, and every increasing list is reachable by choosing its elements one at a time from smallest to largest. A set corresponds to exactly one increasing list, so each combination is produced once. The same argument for take-or-skip: a subset is determined by the yes/no answer for each item, and the tree has exactly one leaf for each pattern of answers, so `2^n` leaves and every subset once.

### What it costs

| Part | Cost |
|---|---|
| all subsets | `2^n` leaves, about `2^(n+1)` calls |
| combinations | `C(n, k)` leaves and a little more for the paths |
| per call | `O(1)` for take-or-skip; `O(n)` loop for combinations |
| copying a subset when found | `O(k)` or `O(n)` per answer |
| memory | `O(n)` depth |
| limits | about `n ≤ 20–25` for all subsets, and `C(n, k)` up to about `10^7` for combinations |

Count `C(n, k)` before writing code. For example `C(40, 5) = 658,008` is easy, `C(40, 20)` is 1.4 × 10^11 and impossible. Many problems say `n ≤ 40` and want the **meet in the middle** method instead: split into halves of 20 and combine the results ([[SRC-09]]).

### Where the picture breaks

- **A suitcase has a size limit.** In a search the state can have any size, but each added element costs time and memory, so keep it small.
- **The pile of items is in front of you.** The search only sees item `i` and the items after it. For rules that need "what is in the case at the end", carry a summary in the state.
- **Order in the case matters to you.** In a combination it does not. The increasing-list form removes the order, so that `{1, 3}` and `{3, 1}` are not counted twice.
- **Two identical shirts are interchangeable.** The search treats equal values as different items unless you sort and skip repeats.

### Common mistakes

> [!watch]
> **Recording the shared list without copying.** Symptom: all stored subsets look the same or end up empty. Cause: the vector holds references to the one list that is emptied by the undo steps. Fix: push a copy of the list (vector of vectors does that).

> [!watch]
> **Starting the next call at** `v` **instead of** `v + 1`. Symptom: lists with repeated values appear, and the count is too large. Cause: the next call may choose the same value again. Fix: `go(v + 1)` for combinations without repetition.

> [!watch]
> **No loop bound.** Symptom: correct results but many more calls than needed. Cause: the loop runs up to `n` even when the list could not be completed. Fix: the upper limit is `n − need + 1`.

> [!watch]
> **An off-by-one in the limit.** Symptom: the largest combination `{n−k+1, …, n}` is missing. Cause: the limit was written `n − need` instead of `n − need + 1`. Fix: check the case `k = n`, where only one list exists.

> [!watch]
> **Skipping equal values by value instead of by position.** Symptom: some distinct subsets are missing when the list has repeats. Cause: the test skips a value that was merely used earlier, not the one tried right before at this level. Fix: compare with the previous value **at the same level** after sorting.

> [!watch]
> **Using** `int` **for counts.** Symptom: negative or wrong totals. Cause: `C(40, 20)` and similar overflow 32 bits. Fix: use `long long`, and use `__int128` or a formula when even that overflows.

> [!watch] **Leaving out "take nothing".** Symptom: the empty subset is missing, or a sum that needs no further item is never found. Cause: the answer is recorded only after an item was taken. Fix: record at the beginning of each call, if every partial list counts as an answer. For combinations of exactly `k` items, record only at size `k`.


### Check yourself

1. **Q1:** How many subsets of `{1, 2, 3, 4}` are there, and how many have exactly two elements?

<details class="answer">
<summary>Show answer</summary>

`2^4 = 16` in all. `C(4, 2) = 6` of them have exactly two elements: `{1,2} {1,3} {1,4} {2,3} {2,4} {3,4}`.

</details>

2. **Q2:** Why does the combination search call `go(v + 1)` and not `go(v)`?

<details class="answer">
<summary>Show answer</summary>

So the next value is larger than the one chosen last. The list stays strictly increasing, so each set is built in exactly one order, and no value is used twice.

</details>

3. **Q3:** For `n = 7` and `k = 3`, what is the largest first element the loop tries?

<details class="answer">
<summary>Show answer</summary>

`n − need + 1 = 7 − 3 + 1 = 5`. The triple `{5, 6, 7}` is the last combination, and a first element of 6 could not be completed.

</details>

4. **Q4:** The suitcase search lists subsets with *skip* tried before *take*. What is the third subset of `{1, 2, 3}` in that order?

<details class="answer">
<summary>Show answer</summary>

The third subset is `{2}`. With 1 skipped, the first two leaves also skip 2 and choose whether to include 3. They give `{}` and `{3}`. The next branch takes 2 and skips 3, producing `{2}`. The fourth leaf takes both 2 and 3.

</details>

5. **Q5:** Give one reason to prefer the recursion to a mask loop for combinations.

<details class="answer">
<summary>Show answer</summary>

A cut-off. The recursion can stop a branch as soon as the choices so far make the goal impossible, and it can carry a running sum or count in its parameters at `O(1)` cost per node. A mask loop must test each of the `2^n` masks.

</details>

6. **Q6:** Coins 2, 3 and 5 may be used as often as you like. Why does the search for the sum 8 call itself with the same position after taking a coin, and what stops it?

<details class="answer">
<summary>Answer</summary>

The same coin may be taken again, so the position stays. The remaining sum gets smaller with each coin, and the call ends when it is 0 or below. The selections are 3+5, 2+3+3 and 2+2+2+2.

</details>

### Variants and extensions

- **Count with a rule,** `n ≤ 20`. The recursion with a running summary, as in the divisible-sum example.
- **Combinations with repeats.** Call `go(v)` and not `go(v + 1)`; the count is `C(n + k − 1, k)`.
- **The same list with repeated values.** Sort and skip equal values at the same level.
- **The first subset with a property.** Return `true` up the chain at the first success ([[SRC-04.02]]).
- **Subsets of a large set.** Meet in the middle halves the exponent ([[SRC-09]]).
- **Subsets as masks.** Masks and recursion list the same sets, and each has its place ([[BITS-01.07]], [[SRC-01.04]]).
- **Counting without listing.** Dynamic programming counts subsets with a given sum in `O(n · S)` ([[DP-01]]).

### What to practise next

- **Drill 1:** by hand, list the combinations of 2 out of `{1, 2, 3, 4, 5}` in the order of the search.
- **Drill 2:** write both recursions and check them against the mask loop for all `n ≤ 12` ([[CON-03.07]]).
- **Drill 3:** add a running sum and count the pairs, triples and quadruples of `1 … 12` with sum equal to 20 ([[CPX-01]]).

### Quick recap

- Take or skip gives all `2^n` subsets; the last item changes fastest.
- Combinations are increasing lists: the next call starts above the last value.
- The loop bound `n − need + 1` stops branches that cannot be completed.
- A running sum or count can travel as a parameter and needs no undo.
- Sort and skip equal values at the same level to avoid repeats.
- Recursion costs a little more code than masks and pays back with cut-offs and early exits.

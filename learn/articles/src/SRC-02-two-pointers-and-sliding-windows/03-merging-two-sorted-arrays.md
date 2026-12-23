---
id: SRC-02.03
title: "Merging two sorted arrays"
level: L2
hard: false
prereqs: [SRC-02.02]
cues: ["merge two sorted arrays", "merge step", "stable merge", "two sorted lists", "union", "intersection", "difference of sets", "common elements", "count pairs across two arrays", "closest across arrays", "one pointer in each array", "copy the rest", "std::merge", "set_intersection", "inplace_merge", "merge k lists", "O(n + m)"]
---

### Two sorted piles, one sorted pile

A teacher has two piles of exam scripts. Each pile is already in order by candidate number. She wants **one** pile in order. She does not shuffle everything and sort from scratch. She looks at the top script of each pile, takes the one with the smaller number, and puts it on the new pile. She repeats this until both piles are gone. Each script is handled once, so `n + m` scripts cost about `n + m` moves.

That is the **merge**, the third shape of the two pointers method: one pointer in each of two sorted arrays, and both only walk forward. Sorting the combined list from scratch costs `O((n + m) log(n + m))`. Merging two sorted lists costs `O(n + m)`, and it is the engine inside merge sort ([[SRT-01.03]]).

The same walk answers many questions about **two** sorted lists: which values appear in both, which in either, which only in the first, how many pairs `(a_i, b_j)` satisfy a comparison, and which two values, one from each list, are closest. All of them run in one pass with two pointers.

> [!picture]
> **Everyday picture: two piles of exam scripts merged by the top scripts.** The piles are sorted by candidate number, smallest on top. The teacher compares the two top scripts, moves the smaller to the output pile, and uncovers the next script in that pile. When one pile is empty, the other pile goes on the output as it is.
>
> | At the desk | In the program |
> |---|---|
> | the first pile, top script | `a[i]`, the front of the first list |
> | the second pile, top script | `b[j]`, the front of the second list |
> | taking the smaller script | `out.push_back(min)`, then move that pointer |
> | two scripts with the same number | a tie: take the one from `a` first (stable) |
> | one pile runs out | copy the rest of the other list |
> | the output pile | the merged array |

![List a is 1, 4, 4, 9, 12 and list b is 2, 4, 7, 12, 15, 20. After two steps the output holds 1 and 2. The pointer i is on the first 4 of a at position 1 and j on the 4 of b at position 1. The two fronts tie, so the value from a is taken first.](img/piles.svg)

### The idea in plain words

**The merge loop.** Keep `i` in the first list and `j` in the second. While both lists still have values:

- if `b[j] < a[i]`, take `b[j]` and move `j`;
- otherwise take `a[i]` and move `i`.

When one list is used up, copy what is left of the other. The output is sorted, and each value was handled once.

**Why it works.** The smallest value that has not yet been taken must be at the front of one of the two lists, because each list is sorted. So the smaller of the two fronts is the next value of the merged list. Taking it keeps the "smallest untaken" rule true for the next round. That is the whole proof.

**Ties and stability.** If `a[i] == b[j]`, either choice gives a sorted result, but the choice matters for the order of **equal items** that carry other information (for example scripts from different schools). Taking from `a` first on a tie is **stable**: among equal keys, the items of `a` come before the items of `b`, and each list keeps its own order. Writing `b[j] < a[i]` (strict) as the test for taking from `b` gives exactly that rule.

**Set operations on sorted lists.** With sorted lists, the usual set operations are one pass each. The cleanest way to handle duplicates is a round that takes the **smallest value still waiting**, then swallows every copy of that value from both lists. Remember whether it came from `a`, from `b`, or from both:

- in both lists: the **intersection**;
- in either list: the **union**;
- in `a` only: the **difference** `a − b`.

All three lists of distinct values come out in sorted order. The standard library has the same operations (`std::set_intersection`, `std::set_union`, `std::set_difference`, `std::merge`, `std::inplace_merge`), but they work on sorted ranges, so you must understand the invariant to use them.

**Counting pairs across the two lists.** Suppose we want the number of pairs `(i, j)` with `a[i] < b[j]`. For each `b[j]`, the number of values of `a` that are smaller is a count that **only grows** as `b[j]` grows. So walk `j` forward, move one pointer `i` forward while `a[i] < b[j]`, and add `i` to the total. The count can reach `n · m`, so it is a `long long`. Changing `<` to `≤` changes how ties are counted, so read the statement and test with equal values.

**The closest pair across lists.** To find the smallest `|a[i] − b[j]|`, compare the two fronts, record their gap, and move the pointer of the **smaller** front. The reason: the smaller front can only get closer to the other front by moving up, and moving the other pointer forward would only widen the gap with it.

**Merging many lists.** For `k` sorted lists with `N` values in total, a heap of the `k` fronts gives the next value in `O(log k)`, so the merge costs `O(N log k)` ([[DS-04]]).

### The precise version

The merge itself:

{{code: SRC-02/merge.cpp region=merge}}

Union, intersection and difference of the distinct values:

{{code: SRC-02/merge.cpp region=set-operations}}

Counting pairs with `a[i] < b[j]`:

{{code: SRC-02/merge.cpp region=count-across}}

And the closest pair across the two lists:

{{code: SRC-02/merge.cpp region=closest-across}}

{{trace: SRC-02/merge.trace.md}}

The first table merges `1 4 4 9 12` with `2 4 7 12 15 20`. Watch the ties: at step 3 and 4 the fronts are 4 and 4, and the value from `a` goes first both times. When `a` runs out after step 8, the remaining three values of `b` are copied. The set table shows `4` and `12` in both lists, eight distinct values in all, and `1` and `9` only in the first list. The next table adds up, for each `b[j]`, the number of smaller values in `a`: 1, 1, 3, 4, 5, 5, for 19 pairs. The program compared every routine with the standard library and with double loops on 3,000 random pairs of lists.

### Example 1 · Merging with ties

The lists are `1 4 4 9 12` and `2 4 7 12 15 20`. Run the loop:

1. Fronts `1` and `2`: take 1 (from `a`).
2. Fronts `4` and `2`: take 2 (from `b`).
3. Fronts `4` and `4`: tie, take the `4` of `a`.
4. Fronts `4` (second 4 of `a`) and `4`: tie again, take from `a`.
5. Fronts `9` and `4`: take 4 (from `b`).
6. Fronts `9` and `7`: take 7.
7. Fronts `9` and `12`: take 9.
8. Fronts `12` and `12`: tie, take from `a`. List `a` is now empty.

Copy the rest of `b`: `12 15 20`. The merged list is `1 2 4 4 4 7 9 12 12 15 20`, eleven values, sorted ✓. Count the steps: eight comparisons plus three copies, for eleven moves in all. A fresh sort would have needed about `11 · log₂ 11 ≈ 38` comparisons.

Why the strict test `b[j] < a[i]`? With `<=` the value from `b` would win a tie, and the result would still be sorted but no longer stable. In an array of records sorted by one key, that would shuffle records with equal keys.

### Example 2 · Union, intersection and difference

With the same lists, which distinct values are in both, in either, and only in the first?

Take the smallest waiting value each round and swallow all its copies:

- value 1: in `a` only. Either: yes. Only first: yes.
- value 2: in `b` only. Either: yes.
- value 4: three copies, two in `a` and one in `b`. In both. Either: yes.
- value 7: `b` only. Either: yes.
- value 9: `a` only.
- value 12: in both.
- values 15 and 20: `b` only.

So the lists are: both = `4 12`, either = `1 2 4 7 9 12 15 20`, only the first = `1 9`. The swallowing step is what keeps `4` from being counted three times and `12` twice.

A pitfall is to treat the lists as if they had no duplicates. With duplicates, a plain "compare the fronts and move both when equal" loop would handle the first `4` of `a` against the `4` of `b`, then compare the second `4` of `a` with `7`, and report the value 4 as being in `a` only. Swallowing all copies first removes that bug.

For quick use, `set_intersection` on the **deduplicated** lists gives the same answers. Know the manual version, because contests often change the rule ("count each value as many times as it appears in both").

### Example 3 · Pairs and the closest pair

For the same lists, how many pairs `(i, j)` satisfy `a[i] < b[j]`?

Walk `j` over `b` and keep `i` as the number of values of `a` below `b[j]`:

| `b[j]` | values of `a` below it | running total |
|---:|---:|---:|
| 2 | 1 (only the 1) | 1 |
| 4 | 1 (the two 4s are not smaller) | 2 |
| 7 | 3 (1, 4, 4) | 5 |
| 12 | 4 (1, 4, 4, 9) | 9 |
| 15 | 5 | 14 |
| 20 | 5 | 19 |

The answer is 19. A double loop would have made `5 · 6 = 30` comparisons; the walk made 11 pointer moves.

Next, the closest pair across the lists `10 31 50` and `20 27 70`. The fronts `10` and `20` differ by 10. The smaller front is 10, so move it: `31` and `20` differ by 11. The smaller front is now `20` (in the other list), so move that one: `31` and `27` differ by 4. Move `27` forward: `31` and `70`, a gap of 39. Move the 31: `50` and `70`, gap 20. The best gap seen is 4 ✓. The check by hand: 31 and 27 are the only values within 10 of each other, and they differ by 4.

> [!why]
> **Why moving the smaller front is safe.** Suppose `a[i] < b[j]`. The value `a[i]` has been compared with `b[j]`. Any later value of `b` is at least `b[j]`, so it is further from `a[i]` than `b[j]` is. So `b[j]` was the best partner for `a[i]` among the remaining `b` values, and its gap has been recorded. After that, `a[i]` has nothing left to offer and can leave. The same argument, mirrored, covers `b[j] < a[i]`. For the pair-counting walk, the argument is monotonicity: the larger `b[j]` is, the more values of `a` lie below it.

### What it costs

| Task | Time | Extra memory |
|---|---|---|
| merge two lists of sizes `n` and `m` | `O(n + m)` | `O(n + m)` for the output |
| union, intersection, difference | `O(n + m)` | `O(n + m)` for the output |
| count pairs `a[i] < b[j]` | `O(n + m)` | `O(1)` |
| closest pair across lists | `O(n + m)` | `O(1)` |
| sort the joined list instead | `O((n + m) log(n + m))` | `O(n + m)` |
| `k` lists with a heap | `O(N log k)` | `O(k)` |

For the pair count, the answer can reach `n · m`, so use `long long`. If `n` and `m` are each `2 · 10⁵`, the answer is up to `4 · 10¹⁰`.

If the lists are not sorted, sort each one first (`O(n log n)` and `O(m log m)`), and then the walk is linear. If one list is tiny and the other huge, a binary search per value of the small list ([[SRC-03]]) costs `O(m log n)` and may beat the walk.

### Where the picture breaks

- **Scripts come from two piles only.** The walk handles two lists. With three or more, use a heap of fronts.
- **Piles are already sorted.** If a list is not sorted, the "smaller front is next" argument fails, and the output is garbage. Sort first.
- **A pile has distinct candidates.** Real data repeat. Decide how duplicates count (once, or with multiplicity) before you write the loop.
- **The output pile needs room.** A merge writes `n + m` values. In place merging exists but is more delicate (`std::inplace_merge`).
- **Scripts do not have a "closest" rule.** The closest-pair walk uses the absolute difference, which depends on the values, not only on their order.

### Common mistakes

> [!watch]
> **Forgetting to copy the rest.** Symptom: the merged list is too short. Cause: the loop ends when one list is empty, and the other list still has values. Fix: add two loops after it, one for each list.

> [!watch]
> **Reading past the end.** Once `j == m`, reading `b[j]` is out of bounds. In the merge, compare fronts only while both lists have a value, then copy the remaining tail. For set operations, check which list is exhausted before comparing. A made-up infinity can collide with a real input value.

> [!watch]
> **Losing stability with a** `<=` **test.** Symptom: equal records appear in the wrong order. Cause: taking from `b` on a tie. Fix: take from `b` only when `b[j] < a[i]`.

> [!watch]
> **Treating duplicates as unique.** Symptom: a value counted twice in the union, or reported as "only in `a`" when it is also in `b`. Cause: moving one pointer at a time on equal values. Fix: swallow every copy from both lists in one round.

> [!watch]
> **Counting pairs with** `int`. Symptom: wrong totals for large lists. Cause: `n · m` passes `2 · 10⁹`. Fix: `long long total`.

> [!watch]
> **Using the wrong comparison for ties in pair counts.** Symptom: an answer that is off by the number of equal pairs. Cause: `<` versus `<=`. Fix: read the statement, and test with lists full of equal values.

> [!watch]
> **One of the lists is not sorted.** Symptom: the result is nearly sorted, with a few values in wrong places. Cause: merging `5 2` with `1 9` gives `1 5 2 9`. The merge trusts that the front is the smallest. Fix: check with `is_sorted`, or sort first. Watch for lists that come in falling order.

### Check yourself

1. **Q1:** Merge `2 5 9` and `1 5 8 10`. What is the result, and which `5` comes first?

<details class="answer">
<summary>Show answer</summary>

The result is `1 2 5 5 8 9 10`. On the tie of the two 5s, the one from the first list comes first, because the strict test `b[j] < a[i]` takes from `b` only when it is smaller.

</details>

2. **Q2:** How many comparisons does a merge of lists of lengths `n` and `m` make, at most?

<details class="answer">
<summary>Show answer</summary>

At most `n + m − 1`. Each comparison places one value in the output, and the last value needs no comparison.

</details>

3. **Q3:** The lists `1 1 3 3 3` and `3 3 4` are given. List the distinct values in both, in either, and only in the first.

<details class="answer">
<summary>Show answer</summary>

In both: `3`. In either: `1 3 4`. Only in the first: `1`.

</details>

4. **Q4:** How many pairs `(i, j)` have `a[i] < b[j]` for `a = 2 4 6` and `b = 3 5 7`?

<details class="answer">
<summary>Show answer</summary>

For `b = 3` there is one smaller value (2), for 5 there are two, for 7 there are three. The total is `1 + 2 + 3 = 6`.

</details>

5. **Q5:** Why is a merge of two lists faster than sorting the joined list?

<details class="answer">
<summary>Show answer</summary>

The merge uses the fact that both lists are already sorted: the next output value is always one of the two fronts, so one comparison places one value. A general sort knows nothing about the order and needs `O(N log N)` comparisons.

</details>

6. **Q6:** The array `a` has room for all values at its end. Why do you merge from the back?

<details class="answer">
<summary>Answer</summary>

The largest value goes to the last free place, where nothing is overwritten. From the front, the first value of `b` could destroy a value of `a` that is still needed.

</details>

### Variants and extensions

- **Merge** `k` **lists.** Keep the `k` fronts in a heap and pop the smallest each time ([[DS-04]]).
- **Merge sort.** Split the array in halves, sort each, and merge: `O(n log n)` ([[SRT-01.03]]).
- **Counting inversions while merging.** When a value from the second half is taken before values still waiting in the first half, each waiting value forms an inversion with it ([[SRT-01.01]]).
- **Merging intervals.** Sort intervals by start, then sweep and join overlapping ones ([[SRT-02]]).
- **Pairs with a sum across two lists.** One pointer walks `a` upward and the other walks `b` downward, the shape from [[SRC-02.01]].
- **Merging with a custom order.** Replace `<` by a comparison on keys, and keep the stable tie rule.

### What to practise next

- **Drill 1:** by hand, merge `3 6 8 11` and `1 6 9`, writing each front pair and the value taken.
- **Drill 2:** write `mergeSorted` and test it against `std::merge` on 1,000 random pairs of lists ([[CON-03.07]]).
- **Drill 3:** write the set-operations routine and check it against `std::set` on lists full of repeated values.

### Quick recap

- Keep one pointer in each sorted list. Take the smaller front, and move that pointer.
- Copy the rest of the other list when one runs out.
- The merge costs `O(n + m)`, and the tie rule (`b[j] < a[i]`) makes it stable.
- For set operations, take the smallest waiting value and swallow all its copies from both lists.
- Pair counts such as `a[i] < b[j]` grow monotonically, so one extra pointer counts them in one pass.
- The closest pair across lists comes from moving the pointer at the smaller front.
- Use `long long` for pair counts, and sort first when the lists are not sorted.

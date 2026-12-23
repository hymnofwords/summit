---
id: GRD-01.04
title: "Or largest with smallest"
level: L2
hard: false
prereqs: [GRD-01.03]
cues: ["largest with smallest", "pair largest with smallest", "balance pairs", "minimise the maximum pair sum", "two ends of a sorted array", "two pointers from both ends", "even number of items", "heaviest load as small as possible", "min of max", "pairing to even things out", "opposites attract", "nested pairs"]
---

### Sometimes the best partner is the opposite

In [[GRD-01.03]] the rule was "pair like with like": the smallest dog with the smallest kennel that fits. The goal was to waste nothing. Now take a different goal, to **balance**. You have an even number of tasks, each with a size, and you must put them in pairs, two to a worker. A worker's load is the sum of the two sizes. You want the **heaviest load as small as possible**.

If you pair the two biggest tasks together, that worker gets a huge load. If you pair neighbours in size, the biggest pair is still heavy. The balanced answer is the opposite of like-with-like: pair the **largest with the smallest**, the second largest with the second smallest, and so on towards the middle.

Again the method is a sort and a pass. Two pointers start at the two ends and walk towards each other, pairing what they meet. It is a good example of how the *goal* decides which greedy rule is right.

> [!picture]
> **Everyday picture: pairing climbers on ropes.** A guide must tie climbers into pairs, and the pair's total weight matters because the rope has a limit. She wants the heaviest pair to be as light as she can make it. She lines the climbers up by weight. The heaviest climber is the biggest problem, and the only way to soften it is to give them the lightest partner. Then the second heaviest gets the second lightest, and so on. The sums come out nearly equal.
>
> | At the rope | In the program |
> |---|---|
> | the climbers' weights | `tasks`, sorted |
> | a pair on one rope | `tasks[i]` and `tasks[n - 1 - i]` |
> | the pair's total weight | the pair sum |
> | the heaviest pair | the **maximum** pair sum, the answer |
> | the guide walking in from both ends | two pointers `lo` and `hi` |
> | the middle of the line | where the pointers meet |

![Six sorted numbers 2, 3, 4, 7, 8, 9 with three nested arcs: 2 with 9 giving 11, 3 with 8 giving 11, and 4 with 7 giving 11. A note says the heaviest load is 11 and that pairing neighbours would give 17.](img/arcs.svg)

### The idea in plain words

Sort the sizes. Pair the first with the last, the second with the second last, and so on. The arcs in the picture are **nested**: each pair surrounds the next. Take the largest pair sum among them. That is the answer.

Why does the heavy item want the light partner? Because the largest item has to be in *some* pair, and that pair's load is at least the largest item plus its partner. The partner that hurts least is the smallest item. Pairing the largest with anything else only makes that pair heavier. Once the largest and smallest are paired and set aside, the same argument applies to the items that remain.

The same idea works for many "balance" goals. The details change with the goal, so each time the rule must be checked.

### The precise version

{{code: GRD-01/matching.cpp region=min-max-pairs}}

The function expects an even number of tasks. After the sort, index `i` runs over the first half and its partner is `tasks.size() - 1 - i`. The variable `heaviest` is the largest pair sum seen. Because the pairs are nested, that is also the answer.

The same loop written with two walking pointers is often clearer to read:

{{code: GRD-01/snippets.cpp region=pairs-two-pointers}}

The pointers `lo` and `hi` start at the two ends. After each pair `lo` moves right and `hi` moves left. The loop ends when they meet. With an even count they never point at the same cell, because the pairs use up two cells each.

The trace file is the same one as in [[GRD-01.03]]. Its second part compares three pairing rules on the sizes `2 3 4 7 8 9`:

{{trace: GRD-01/matching.trace.md}}

The row **largest with smallest** gives the pairs `(2,9) (3,8) (4,7)` and a heaviest load of 11. The row **neighbours in sorted order** gives `(2,3) (4,7) (8,9)` and a heaviest load of 17. The row **first half with second half, in order** gives `(2,7) (3,8) (4,9)` and a load of 13. The last line says the first rule agreed with a search over every possible pairing on 300 random cases.

### Example 1 · Six tasks

The sizes are `9 2 7 4 8 3`. Sorted: `2 3 4 7 8 9`.

- Pair 2 with 9: load 11.
- Pair 3 with 8: load 11.
- Pair 4 with 7: load 11.

The heaviest load is 11. All three workers are equal, which is the best you can hope for. The total of all sizes is 33, and three workers share it, so some load is at least 11. The rule reached that lower bound, so nothing can beat it.

That "lower bound" thinking is useful. If you can find a number the answer cannot go below, and your rule reaches it, you have a proof in one line.

### Example 2 · Two plausible rules that fail

**Neighbours in sorted order.** Pair `(2,3)`, `(4,7)`, `(8,9)`. The last pair is 17, much heavier than 11. Pairing similar sizes piles the big tasks together.

**First half with second half, in order.** Pair `(2,7)`, `(3,8)`, `(4,9)`. The loads are 9, 11, 13, with 13 the worst. It is better than neighbours but not optimal. The small and large items are matched in the *same* order, so the largest (9) meets the third-smallest (4), when the smallest (2) was available.

Both rules are reasonable-looking and both fail on this six-item input. This is the value of a tiny test: the failures show in seconds. [[GRD-01.07]] turns this habit into a method.

### Example 3 · Why the opposite pairing is safe

The argument is an exchange. Let `s` be the smallest size and `L` the largest. Take any best pairing. Suppose `s` is paired with `x`, and `L` with `y`, where `x` and `y` are other items (if `s` and `L` are already partners we are done).

Change the pairs from `(s, x)` and `(L, y)` to `(s, L)` and `(x, y)`.

- The new pair `s + L` is at most `L + y`, because `s ≤ y`.
- The new pair `x + y` is at most `L + y`, because `x ≤ L`.

Both new sums are at most the old pair `L + y`, which was already in the old pairing. So the heaviest load did not increase, and the new pairing is still best. So some best pairing has `s` and `L` together. Remove them, and the same argument applies to the rest.

> [!why]
> **Why balance wants opposites.** The pair sum `a + b` grows with both parts. The worst pair contains the largest item `L`, and its load is `L` plus a partner. To keep it low, the partner must be as small as possible. The smallest item is the best partner for `L`, and once they are paired, the same reasoning peels off the next outermost pair. In a sentence: *to lower the highest total, give the biggest the smallest.*

### What it costs

| Step | Time | Memory |
|---|---|---|
| sort | `n log n` | in place |
| one pass over half | `n / 2` | `O(1)` |

The pair sum can reach twice the largest size. If sizes go up to `2 · 10⁹`, a sum is up to `4 · 10⁹`, which does not fit in a 32-bit `int`. Even at `10⁹` a sum of `2 · 10⁹` is within a hair of the limit. Use `long long` ([[LNG-04.03]]). The answer for `n = 2 · 10⁵` is still a single `long long`.

For odd `n`, one item has no partner. What the statement says about that item (it works alone, or it is dropped, or you choose which) changes the rule. Read it, then test the rule on small cases.

### Where the picture breaks

- **Ropes have a limit, tasks do not.** If the real condition is "a pair may not exceed a limit", that is a *different* goal (maximise the pairs that fit). The rule "largest with smallest" is for minimising the largest sum. Do not copy it to another goal without checking.
- **Climbers work in pairs only.** Some problems allow groups of three, or let a single item stand alone. The structure changes.
- **Sums only.** The balance goal here is for sums. If the load were a product, or the *difference* in a pair, the best partner could be someone else.
- **Several goals at once.** If the guide also wants pairs to be friends, the sorted-line picture does not apply at all.
- **The picture hides ties.** When many items are equal, many pairings are equally good. That matters if the output lists the pairs.

### Common mistakes

> [!watch]
> **Pairing neighbours in the sorted order.** Symptom: a heavier worst pair than the answer. Cause: like-with-like was copied from [[GRD-01.03]]. Fix: for balance, pair the two ends.

> [!watch]
> **Pairing first half with second half in order.** Symptom: correct on many tests, wrong on others. Cause: the order of the second half is not reversed. Fix: partner of `i` is `n - 1 - i`.

> [!watch]
> **Using** `int` **for the pair sum.** Symptom: negative or small results for large sizes. Cause: `a + b` exceeds 2,147,483,647. Fix: store sizes in `long long`.

> [!watch]
> **Looping over the whole array instead of half.** Symptom: pairs are counted twice, or `n - 1 - i` becomes smaller than `i` and repeats. Cause: the loop bound is `n`. Fix: loop `i < n / 2`, or use two pointers with `lo < hi`.

> [!watch]
> **Forgetting the sort.** Symptom: right for `1 2 5 6`, wrong for the same numbers as `5 1 6 2`. Cause: "first with last" means "smallest with largest" only in a sorted list. Here it would join 5 with 2 and 1 with 6. Fix: sort first, always, also when the sample happens to be sorted.

> [!watch]
> **Taking the sum of all pairs instead of the maximum.** Symptom: an answer that is far too large. Cause: `heaviest += ...` instead of `max`. Fix: for "make the largest as small as possible", keep a running maximum.

> [!watch]
> **Forcing pairs where somebody may go alone.** Symptom: boats carry at most 10, the people weigh `1 5 6 10`, and you pair the two ends: 11, too heavy. Cause: this rule is for tasks in which **everybody** must have a partner. Fix: with a limit, the heaviest goes alone if the lightest does not fit. Here you need three boats: 10, 6 with 1, and 5.

### Check yourself

1. **Q1:** Sizes `1 5 6 10`. What pairing does the rule give, and what is the heaviest load?

<details class="answer">
<summary>Show answer</summary>

Pair `(1, 10)` and `(5, 6)`. Both loads are 11. Their total is 22, so at least one of any two loads must be at least 11. The proposed pairing reaches that lower bound.

</details>

2. **Q2:** Sizes `1 1 1 9`. What is the answer?

<details class="answer">
<summary>Show answer</summary>

Pair `(1,9)` and `(1,1)`. The loads are 10 and 2, so the heaviest is 10. No pairing does better, because the 9 must have some partner and the smallest partner is 1.

</details>

3. **Q3:** Why is the average load, total divided by number of pairs, a lower bound for the heaviest load?

<details class="answer">
<summary>Show answer</summary>

If every load were below the average, the loads would add up to less than the total of all sizes. So at least one load is at least the average. The answer cannot be lower than that.

</details>

4. **Q4:** The rule is applied to sizes `2 3 4 7 8 9` but the code pairs `a[i]` with `a[i + n/2]`. What does it print?

<details class="answer">
<summary>Show answer</summary>

The pairs are `(2,7) (3,8) (4,9)`, with loads 9, 11 and 13, so it prints 13. The correct answer is 11.

</details>

5. **Q5:** Why does the exchange from `(s, x), (L, y)` to `(s, L), (x, y)` never make the worst load larger?

<details class="answer">
<summary>Show answer</summary>

The new sums are `s + L ≤ y + L` because `s ≤ y`, and `x + y ≤ L + y` because `x ≤ L`. Both are at most the old sum `L + y`, which was in the old pairing, so the maximum cannot rise.

</details>

6. **Q6:** Sizes `2 4 6 8`. How can you tell without trying other pairings that the result is the best possible?

<details class="answer">
<summary>Answer</summary>

The rule gives `2 + 8` and `4 + 6`, both 10. The average load is `20 / 2 = 10`, and the heaviest pair can never be below the average.

</details>

### Variants and extensions

- **Output the pairs.** Print `(tasks[i], tasks[n - 1 - i])` for each `i`. Ties may be paired in any way.
- **Minimise the largest difference in a pair.** Sort and pair neighbours, because here like-with-like is the goal.
- **Odd count.** Decide what to do with the extra item, by the statement, and brute-force small cases to confirm.
- **Three per group.** The simple rule no longer works. Think about what the heaviest item needs.
- **Balancing two groups.** Splitting items into two groups with nearly equal totals is a harder problem and needs different tools.
- **Using the lower bound.** Many "minimise the maximum" problems have an easy lower bound such as the average. Match your rule to it to prove it right.

### What to practise next

- **Drill 1:** by hand, sizes `5 1 8 3 9 2 7 4`. Write the sorted row, the four pairs and the heaviest load.
- **Drill 2:** write the brute force over all pairings for up to 8 items and compare it with the rule on 1,000 random inputs ([[CON-03.07]]).
- **Drill 3:** change the goal to "make the *lightest* pair as heavy as possible". Test pairing the two ends and pairing neighbours against brute force. Which wins?

### Quick recap

- To keep the **largest pair total** low, pair the largest with the smallest, the second largest with the second smallest, and so on.
- After sorting, partner of position `i` is `n - 1 - i`. Take the maximum of the sums.
- Like-with-like ([[GRD-01.03]]) wastes nothing. Opposites balance. The goal decides which one you want.
- The proof is an exchange: moving the smallest next to the largest cannot raise the worst sum.
- Use `long long` for sums, an even count, and always sort first.
- A simple lower bound, the average load, can prove the rule right on a given input.

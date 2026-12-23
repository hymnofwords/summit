---
id: ALG-03.05
title: "Sum over subsets in O(n·2^n)"
level: L6
hard: true
prereqs: [BITS-02.06]
cues: ["for every mask, sum over its submasks", "SOS DP", "items that fit inside a set of features", "n up to 20 with 2^n values"]
---

> [!story] The menu and the pantry
> A café has 20 ingredients. Every recipe needs a set of them, written as a 20-bit mask. A supplier visit is planned for each of the 2^20 possible pantry contents. For each pantry, how many recipes can be cooked?
>
> That is a million questions, each asking about all the recipes that fit inside a mask.

The first idea loops over every pantry and, inside it, every subset of the pantry using the submask trick from [[BITS-02.06]]. Each mask with `k` bits has 2^k subsets. Adding over all masks gives 3^n. For `n = 20` that is 3,486,784,401 steps. Too slow.

The trouble is repetition. The pantry {eggs, flour, milk} and the pantry {eggs, flour} share almost all of their subsets. **Can we reuse the sum for the smaller pantry instead of walking those subsets again?**

### The picture: an order form with tick boxes

[[BITS-01.07]] drew a set as an order form with one tick box per dish. Now each form has a total written on it: the number of recipes matching those ticks exactly.

> [!picture] Settle one tick box at a time
> Every form wants the grand total of all forms whose ticks are among its own. Deal with box 1 first. Each form that has box 1 ticked adds the number from its twin with box 1 unticked. Then do box 2, and so on. After box `i`, a form's number covers every way of unticking boxes 1 to `i`.
>
> | On the forms | In the program |
> |---|---|
> | a form | a mask |
> | its ticks | the set bits |
> | the number printed at the start | `f[mask]` |
> | round for box `i` | the outer loop on `bit` |
> | copying from the unticked twin | `f[mask] += f[mask ^ bit]` |
>
> **Where the picture breaks:** a clerk could do all forms at once on a table. The program updates them one by one, which is safe only because a round reads from forms it never writes.

> [!picture] A second view: odometer readings in many directions
> [[SRC-05]] uses running totals along a line, and 2D totals along two. A mask with `n` bits is a box with `n` directions, each of length 2. A prefix sum along each direction in turn gives the total of the whole corner.
>
> | With running totals | With masks |
> |---|---|
> | one direction | one bit |
> | "value at position 0 or 1" | bit off or on |
> | prefix along that direction | add the off twin to the on form |
> | do every direction | do every bit |
>
> **Where the picture breaks:** a road is long, but each direction here has only two stops. There is no "range" to subtract.

### The idea in plain words

Start with exact values: how many items match each mask exactly. Then process one bit at a time. For every mask with that bit on, add the value from the same mask with the bit off. After all bits, each mask holds the total over all its subsets.

### The staircase: three small steps

**Step one, one bit.** With one ingredient there are two masks, 0 and 1. The subset sum of 0 is `f[0]`. The subset sum of 1 is `f[1] + f[0]`. One addition does it.

**Step two, two bits.** Treat bit 0 first: mask 01 receives 00, mask 11 receives 10. Now mask 01 knows about {00, 01}, and mask 11 about {10, 11}. Then bit 1: mask 10 receives 00, mask 11 receives 01. Mask 11 now holds {10, 11} plus {00, 01}. That is all four.

> [!pause] Predict
> After only the round for bit 0, which subsets does mask 11 hold?
>
> <details class="answer">
> <summary>Only bit 0 may be missing</summary>
>
> 10 and 11. Bit 1 has not been relaxed yet.
>
> </details>

**Step three, any number of bits.** Each round doubles the reach of every mask that has the bit.

### Trace example: eight masks

{{trace: ALG-03/05.trace.md}}

![A cube of eight three-bit masks. Gold edges change bit 0, green edges bit 1 and dashed edges bit 2. Each round moves values along one edge direction.](img/05.svg)

The start values are 3, 1, 4, 1, 5, 9, 2, 6 for masks 000 to 111. The last column says mask 111 holds 31, the sum of all eight. Mask 101 holds 3 + 1 + 5 + 9 = 18.

### The precise version

Given `f` indexed by masks of `n` bits, define

$$F[m] = \sum_{s \subseteq m} f[s].$$

In words: `F[m]` adds `f` over every mask that has no bit outside `m`.

```pseudo
F ← f
for i from 0 to n − 1:
    for mask from 0 to 2^n − 1:
        if bit i of mask is set:
            F[mask] ← F[mask] + F[mask without bit i]
```

### Why it works

> [!why] Each subset is reached by exactly one path
> A subset `s` of `m` differs from `m` in some set of bits. It flows into `m` through exactly those rounds, in order.

**What is being proved.** After the rounds for bits `0..i`, `F[m]` is the sum of `f[s]` over all `s ⊆ m` that agree with `m` on every bit above `i`.

**Base.** Before any round, only `s = m` is allowed, and `F[m] = f[m]`.

**Step.** Assume it holds after bit `i − 1`. Consider bit `i`. If `m` lacks bit `i`, then `s ⊆ m` lacks it too, so allowing bit `i` to differ adds nothing. If `m` has bit `i`, the allowed `s` split into two groups. Those with bit `i` set are already in `F[m]`. Those without it are subsets of `m` minus bit `i` that agree above `i`. By the hypothesis, that sum is `F[m ^ bit]`. It is still the value from before this round, because `m ^ bit` lacks bit `i` and is never written during it. So the addition gives the new total.

**End.** After bit `n − 1`, there is no condition above, so `F[m]` sums all subsets.

**Check.** For mask 101 the path is visible in the trace: 9, then 14 after bit 0, unchanged at bit 1, then 18 after bit 2.

> [!pause] One quick question
> Why may the mask loop run in any order within a round?
>
> <details class="answer">
> <summary>Reads and writes are apart</summary>
>
> Writes go to masks with the bit, reads come from masks without it. No value is read after it was changed in the same round.
>
> </details>

### What it costs

There are `n` rounds of 2^n masks, so n·2^n steps and 2^n memory. For `n = 20` that is 20,971,520 steps. The 3^n method needs about 3.5 × 10^9, roughly 170 times more. Values can be large: 2^20 entries of size 10^9 add to about 10^15, so use `long long`.

### The code

{{code: ALG-03/sos.hpp region=fast}}

The slow version is useful for testing. It is the definition written down:

{{code: ALG-03/sos.hpp region=slow}}

The loop `for (sub = mask;; sub = (sub - 1) & mask)` visits `mask` down to 0 and must include 0, so the break comes after the addition.

### Example problem E1: recipes per pantry

> Given `m ≤ 200,000` recipes, each a mask of `n ≤ 20` ingredients, answer how many recipes can be cooked with every possible pantry.

1. `count[r] += 1` for every recipe `r`.
2. Run `subset_sums(count)`.
3. `count[p]` is the answer for pantry `p`.

Cost: O(m + n·2^n). To answer only `q` given pantries, the same table is read `q` times.

**A bigger twist.** Which pantry with at most 8 ingredients can cook the most recipes? Loop over the table and keep masks with `popcount ≤ 8`. The sum is already there.

### Example problem E2: pairs that do not clash

> Guests list their allergens as masks. Count pairs of guests with no allergen in common.

A pair `(a, b)` does not clash when `b` is a subset of the complement of `a`. So build the subset sums of the guest counts and add `F[full ^ a]` over all guests `a`. That counts ordered pairs, and counts `a` with itself only when `a = 0`. Fix both before halving.

### From a DP with a dimension to one array

The name "SOS DP" comes from a two-dimensional table that the code above compresses. Define `dp[i][m]` as the sum of `f[s]` over subsets `s` of `m` that differ from `m` only in bits `0..i−1`. Then

- `dp[0][m] = f[m]`, because no bit may differ yet;
- if bit `i` is off in `m`, `dp[i+1][m] = dp[i][m]`;
- if bit `i` is on, `dp[i+1][m] = dp[i][m] + dp[i][m without bit i]`.

Each row uses only the row before it. The entry read from the row before belongs to a mask with bit `i` off, which does not change in this row. So one array, overwritten in place, holds every row in turn. This is the same space saving as in the 0/1 knapsack, but here the loop order inside a row is free.

Writing the table once in your head is a good habit. When a new problem needs "differs in at most some bits" or "may only remove bits from a certain group", you change the recurrence, not the picture. For instance, to sum only over subsets that keep bit 0 as it is, skip round 0.

### Where the picture breaks

The order-form picture makes each round feel symmetric. The sum is not: values flow only from "bit off" to "bit on". Flip the direction and you get **superset** sums, in [[ALG-03.06]]. Also, the table has one entry per mask. With `n = 40` it needs 2^40 entries and no version of this works; use meet in the middle.

### Mistakes and misconceptions

> [!watch] Mask loop outside, bit loop inside
> Swapping the loops counts paths more than once. On all ones with `n = 3`, mask 111 becomes 16 instead of 8.

> [!watch] Missing the bit test
> Adding `f[mask ^ bit]` for every mask also pushes values from high to low. For values 1, 5 the table becomes 6, 11 instead of 1, 6.

> [!watch] Stopping the submask loop at zero
> `for (s = mask; s; ...)` never adds `f[0]`. On 3, 1, 4, 1, mask 3 gets 6 instead of 9.

> [!watch] Sums in 32 bits
> The full mask holds the sum of all 2^20 values. With values up to 10^9 that is 10^15. An `int` overflows after three additions. Use `long long` for the table.

> [!watch] A two-dimensional table
> `dp[n][2^n]` needs 20 million entries for `n = 20`. One array updated in place is enough.

> [!watch] Overlooking that the table is overwritten
> After the rounds `f[m]` holds a sum over subsets, not the number of items equal to `m`. If you need the exact values later, for instance to exclude the item itself, they are gone. Copy the table first.

> [!watch] A table that is not a power of two
> The loops assume every `mask | bit` exists. Size it `1 << n`, even when many entries are 0.

### Check yourself

**1. Compute.** Exact values 2, 3, 0, 5. Find the subset sums.

<details class="answer">
<summary>Two rounds</summary>

2, 5, 2, 10. Bit 0 gives 2, 5, 0, 5. Bit 1 adds the first pair to the second.

</details>

**2. Predict.** All values 1. What is `F[m]`?

<details class="answer">
<summary>Count subsets</summary>

`2^(number of set bits of m)`, since that is how many subsets `m` has.

</details>

**3. True or false.** After processing bits in the order 2, 0, 1, the table is the same.

<details class="answer">
<summary>Any order of bits</summary>

True. The rounds commute, since each is one independent direction.

</details>

**4. Find the bug.** `if (!(mask & bit)) f[mask] += f[mask ^ bit];`

<details class="answer">
<summary>Direction</summary>

It adds in the other direction: masks **without** the bit collect from those with it, which gives superset sums. For subset sums the bit must be on in `mask` and off in the source.

</details>

**5. Which technique?** "For every set of skills, how many workers have only skills from that set?"

<details class="answer">
<summary>Subset sum of counts</summary>

Count the workers for each exact skill mask, then run the sum over subsets. "Has only skills from that set" means that the worker's mask is a subset of it.

</details>

**6. What changes if** you want the largest value among subsets instead of the sum?

<details class="answer">
<summary>Replace plus with max</summary>

The loop stays. Maximum is associative, so the same proof works. There is no way to undo it, as [[ALG-03.07]] explains.

</details>

**7. Explain it back.** Why does each subset get counted once?

<details class="answer">
<summary>Fixed path</summary>

It differs from the mask in a fixed set of bits and arrives through exactly those rounds, in increasing order.

</details>

### Change one thing

Add 10 to the exact value of mask 000. Predict the new table. Every mask gains 10, because the empty set is a subset of every mask: 13, 14, 17, 19, 18, 28, 24, 41.

### Book shelf for this lesson

[[book:ARN:495|Arndt's arithmetic transform (p. 483 printed)]] is this computation, called Y⁺. It shows the same add-only butterfly written as a fast Walsh-like loop.

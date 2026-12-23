---
id: DP-02.01
title: "0/1 knapsack with a single row, and knapsack on values"
level: L4
hard: false
prereqs: [DP-01.05]
cues: ["0/1 knapsack", "knapsack", "choose items with a weight limit", "maximise value under a capacity", "each item used at most once", "single row knapsack", "iterate capacity downwards", "knapsack on values", "weights are huge but values are small", "minimum weight for a given value", "two limits at once", "pseudo-polynomial", "greedy by value per weight fails", "backpack problem", "budget and count limit"]
---

> [!story] The gift shop
> A gift shop lets you fill one bag. The bag holds 6 kilos. There are three gifts: a 4-kilo hamper worth 6, and two 3-kilo candles worth 4 each. The natural plan is greedy: take the gift with the most value per kilo first. The hamper gives 1.5 per kilo and a candle 1.33, so you take the hamper. Two kilos are left and no candle fits. Your bag is worth 6. Two candles weigh exactly 6 kilos and are worth 8.
>
> Greedy fails, and no simple rule saves it. What does work is to look at *every size of bag*, not only the one you have, and to ask how much the best packing of the first few gifts is worth for each size. That table is small, and it fills in one gift at a time.

This section teaches the **0/1 knapsack**: every item is taken once or not at all, there is a limit on a total, and you maximise a value. It is the template behind a large share of dynamic programming problems. The same loop answers "which totals can I make", "how many ways", "the cheapest way to reach a score", and many more.

### The picture: a bathroom scale and a row of bags

> [!picture] One row of bags, one gift at a time
> Imagine a row of bags with capacities 0, 1, 2, ... up to your capacity `C`. Next to each bag you write the best value you can pack into it so far. You start with no gifts considered, so every bag holds value 0. Then you bring in the gifts one by one. For a new gift of weight `w` and value `v`, each bag asks one question: "is it better to leave this gift out, or to take it and fill the rest of the bag, which is `w` kilos smaller, with what I had before?"
>
> | In the shop | In the program |
> |---|---|
> | a bag of capacity `c` | the cell `best[c]` |
> | the best packing so far | the value stored in `best[c]` |
> | a new gift | the next item `(w, v)` |
> | leave the gift out | keep `best[c]` |
> | take the gift | `best[c - w] + v`, from the row *before* this gift |
> | the packing that did not know about the new gift | the old value of `best[c - w]` |

![A row of bags with capacities 0 to 7 and the best value in each, shown after three gifts. After the first gift of weight 3 and value 4 every bag from 3 upwards holds 4. After the second gift of weight 4 and value 5 the bag of capacity 7 holds 9. The arrows run from a bag to the bag w smaller, to the left.](img/knap.svg)

### The idea in plain words

**Use the old row for "before".** When gift `i` arrives, the question for a bag of size `c` is answered from the bags *before* gift `i` was considered. If you read an entry that already knows about gift `i`, you may take the gift twice.

**One row is enough.** The new row needs only the old row. If you go through the bags from the biggest to the smallest, then when you reach bag `c` the smaller bag `c - w` has not been changed yet, so it still holds the old value. You can overwrite in place.

**The other direction is a different problem.** Go through the bags from the smallest to the biggest and the smaller bag already knows about gift `i`. Then gifts can be taken again and again: that is the *unbounded* knapsack, where every item is in endless supply. Same code, one reversed loop, a different question.

### A tiny example by hand

Three gifts `(weight, value)`: `(3, 4)`, `(4, 5)`, `(5, 6)`. The bag holds 7. Here is the row after each gift, both ways.

> [!pause] Before the table: predict
> After gift 1 (weight 3, value 4), which bags hold 4? Then think about bag 7 when gift 2 (weight 4, value 5) arrives. Which old bag does it look at, and what did that bag hold?

{{trace: DP-02/knap.trace.md}}

Read the first table. After gift 1, every bag from 3 upwards holds 4. When gift 2 arrives, bag 7 looks at bag `7 - 4 = 3`, which held 4, so it becomes `4 + 5 = 9`. Gift 3 (weight 5) cannot improve on that.

In the second table, with the loop reversed, bag 6 shows 8 after gift 1. That is gift 1 taken *twice*: bag 6 looked at bag 3, which had already been updated to 4. This is the whole difference between the two knapsacks.

### The precise version

**The problem.** Given `n` items with weights `w_i` and values `v_i`, and a capacity `C`, choose a set of items with total weight at most `C` and the largest possible total value.

**State and transition.** `best[c]` is the largest value that fits in capacity `c`, using the items considered so far. When item `(w, v)` is added: `best[c] = max(best[c], best[c - w] + v)` for every `c >= w`.

**Method.**
1. Start with `best[c] = 0` for all `c`: with no items, every bag is worth 0.
2. For each item, loop `c` from `C` down to `w`, and apply the transition.
3. The answer is `best[C]`.

{{code: DP-02/snippets.cpp region=knap-row}}

Reverse the inner loop and you get the unbounded version:

{{code: DP-02/snippets.cpp region=knap-wrong}}

**Knapsack on values.** The table above is indexed by *weight*. If the capacity is huge, say `10^9`, but the values are small, index the table by *value* instead: `least[j]` is the smallest weight needed to reach a value of exactly `j`. Capacity is then only a final check: the answer is the largest `j` with `least[j] <= C`. The loop is the same, with `+` and `min` in place of `max`.

**A second limit.** A knapsack can have two constraints at once: weight and a count of fragile gifts. Give the table two indices and run *both* downwards.

Rules to remember:

1. **Capacity downwards for 0/1, upwards for unbounded.** This one choice is the difference.
2. **Initialise with "nothing considered".** For "at most `c`" problems the whole row is 0. For "exactly `c`" it is 0 at `c = 0` and "impossible" elsewhere.
3. **Index the table by the smaller limit.** Weight limit `10^9` and values up to 100: index by value.
4. **Every index that can reach itself must run downwards.** With two limits, both loops go down.

### Why it works

**In one breath.** Going downwards guarantees that the entry `best[c - w]` is read before this item has had a chance to change it, so it describes the packings that do *not* contain the item.

**Proof.** After processing items `1..i`, we claim `best[c]` equals the largest value of a set of items from `1..i` with total weight at most `c`. We prove it by induction on `i`.

- *Base case.* With no items, the only set is empty, with value 0 for every `c`.
- *Hypothesis.* After item `i - 1`, the claim holds.
- *Step.* A best set for `(i, c)` either leaves item `i` out, which has value `best[c]` by the hypothesis, or takes it. If it takes it, the rest is a set from items `1..i-1` with weight at most `c - w`, whose best value is `best[c - w]` after item `i - 1`. When the loop reaches `c`, going downwards, the entries `c - w < c` have not been changed during this item, so `best[c - w]` still holds that value. So the update computes the larger of the two cases.

**Check on the tiny example.** Bag 7 and gift 2: the old `best[3] = 4`, so `best[7] = 4 + 5 = 9`. And 9 is right: gifts 1 and 2 weigh `3 + 4 = 7`.

### What it costs

Time `O(n C)` and memory `O(C)`. Compare with the full two-dimensional table `best[i][c]`: it takes `O(n C)` memory, which for `n = 100` and `C = 10^5` is `10^7` numbers instead of `10^5`. The values can sum to `n` times the largest value, so use `long long` if values are large.

**Pseudo-polynomial.** `O(n C)` is not polynomial in the size of the input. Writing `C` takes only `log C` digits, and the table has `C` entries. That is why the method is fast for `C = 10^5` and useless for `C = 10^18`. It is also why "index by the other limit" matters: when weights are big and values small, the value-indexed table of size `n * maxValue` is the one that fits.

### Example problem E1: gift boxes with a fragile limit

> **Problem.** A shop has `n` gifts. Gift `i` has weight `w_i`, value `v_i` and a flag `f_i`, which is 1 if the gift is fragile. A bag holds total weight at most `C` and at most `F` fragile gifts. Print the largest total value.
>
> Limits: `1 ≤ n ≤ 100`, `0 ≤ C ≤ 2000`, `0 ≤ F ≤ 20`, `1 ≤ w_i ≤ 2000`, `1 ≤ v_i ≤ 10^9`.
>
> Example: gifts `(3, 4, fragile)`, `(4, 5, fragile)`, `(2, 3, plain)`, `(3, 3, plain)` with `C = 7` and `F = 1` give 8.

**Plan.** Two limits, so a table `best[f][c]`: best value with at most `f` fragile gifts and weight at most `c`. For each gift, loop `f` downwards and `c` downwards, so that `best[f - fragile][c - w]` is still from before this gift.

{{code: DP-02/gifts.teach.cpp region=solve}}

The program was compared with a brute force that tries every subset. The random inputs have 1 to 10 gifts, capacity up to 20 and up to 3 fragile gifts allowed. The hand-made inputs include a gift that fits (7), a fragile gift with `F = 0` (0), capacity 0 (0), three gifts where the two lighter ones beat the heaviest (20), a fragile limit that blocks one of the best gifts, and two gifts worth `2 * 10^9` each (`4 * 10^9`, which needs 64 bits).

**Cost.** `O(n C F)`.

**Contest version.**

{{code: DP-02/gifts.contest.cpp region=snippet}}

### Example problem E2: the cheapest score

> **Problem.** A game sells `n` tickets. Ticket `i` costs `c_i` (up to `10^9`) and gives `p_i` points (`1 ≤ p_i ≤ 50`). You want at least `P` points (`P ≤ 5000`). Print the smallest total cost, or `-1` if the points cannot be reached. Each ticket can be bought once.
>
> Example: tickets `(6, 4)`, `(5, 3)`, `(9, 6)`, `(7, 5)` and `P = 10` give 15. Tickets `(10^9, 3)`, `(10^9, 3)`, `(10^9, 1)` and `P = 5` give `2 * 10^9`.

**Why not weights.** The costs are up to `10^9`, so a table indexed by cost is far too large. The points are small, so index by points: `cheapest[j]` is the least cost to reach exactly `j` points, where any score above `P` counts as `P`. The cap keeps the table at `P + 1` entries.

{{code: DP-02/points.teach.cpp region=solve}}

The program was compared with a brute force over all subsets. The random inputs have 1 to 10 tickets; half use costs near `10^9`. The hand-made inputs include a single ticket that is enough (5) and one that is not (-1), two tickets of 2 points for a 3-point target (8), a cheap pair beating a dear single ticket (2), a cheap ticket that overshoots the target (1), three tickets of `10^9` (`3 * 10^9`), and one dear ticket beating three cheap ones (12).

**Cost.** `O(n P)`.

**Contest version.**

{{code: DP-02/points.contest.cpp region=snippet}}

### Where the picture breaks

> [!picture] Where the row of bags stops helping
> The row of bags explains the loop. It leaves out some details.
>
> | The picture says | What to remember |
> |---|---|
> | every bag is a real bag | the capacity must be small enough to be an index; `C = 10^9` is no row |
> | you can see the old value | in one row you cannot see it unless you go downwards |
> | gifts are chosen one by one | the *order of the items* does not change the final row |
> | more capacity is always at least as good | true for "at most `c`"; for "exactly `c`" a bigger bag can be impossible |
> | the table says what to take | it gives the value; to list the gifts you need the full table or a record of choices |

### Mistakes and misconceptions

> [!watch] Greedy by value per kilo
> Bag 6 with items `(4, 6)`, `(3, 4)`, `(3, 4)`: greedy takes the hamper and stops at 6. The best is the two candles, 8.

> [!watch] Running the capacity upwards
> The trace shows it: after one gift of weight 3 and value 4, bag 6 holds 8. A program with the upward loop answers 8 for bag 6 with one such gift. The right answer is 4.

> [!watch] One limit upwards in a two-limit table
> Take a single fragile gift `(2, 5, fragile)`, `F = 2`, `C = 6`. If the loop over `f` runs upwards, the gift is counted twice and the answer is 10. The right answer is 5. Both loops must run downwards.

> [!watch] An "impossible" value that is not big enough
> In the cheapest-score problem, set `INF = 10^9` and the tickets `(10^9, 3)`, `(10^9, 3)`, `(10^9, 1)` with `P = 5`: the program prints `-1`, although the answer is `2 * 10^9`. A cost can be as large as `n * 10^9`, so `INF` must be larger still, and the code must not add to `INF`.

> [!watch] Forgetting that "at most" and "exactly" start differently
> For the weight table you start with the row of zeros. For the cheapest-score table you start with `0` at index 0 and "impossible" elsewhere. Starting the second with zeros claims that every score is free.

> [!watch] Choosing the wrong index for the table
> With capacity `10^9`, a table indexed by capacity does not fit in memory. Check which limit is small before you choose.

> [!watch] Reading the final row as a list of gifts
> `best[C]` is a number. It does not say which gifts. To print them, store the full table (or the decision at each cell) and walk back from the last cell.

### Check yourself

**1. Predict.** After the three gifts `(3, 4)`, `(4, 5)`, `(5, 6)` with the downward loop, what is `best[5]`?

<details class="answer">
<summary>Which single gift fits in 5 kilos?</summary>

6. Two gifts never fit in 5 kilos (`3 + 4 = 7`), so the best is the single gift `(5, 6)`.

</details>

**2. True or false.** If you swap the order of the items, the final row is different.

<details class="answer">
<summary>Compare the reversed run in the demo</summary>

False. The set of choices does not depend on the order. For items `(4, 6)`, `(3, 4)`, `(3, 4)` and their reverse, the final row is `0 0 0 4 6 6 8` both times. Intermediate rows differ.

</details>

**3. Find the bug.** A 0/1 knapsack program loops `for (c = w; c <= C; ++c)`. What does it solve instead?

<details class="answer">
<summary>Which bags already know about the gift?</summary>

The unbounded knapsack: each gift can be used any number of times. With one gift `(3, 4)` and `C = 6` it answers 8 instead of 4.

</details>

**4. What changes if...** the weights are up to `10^9`, the values are at most 50 and `n = 100`?

<details class="answer">
<summary>Which limit is small?</summary>

Index the table by value. `least[j]` is the smallest weight that reaches value exactly `j`, up to `n * 50 = 5000` entries. The answer is the largest `j` with `least[j] <= C`.

</details>

**5. Compute by hand.** Items `(2, 3)`, `(3, 4)`, `(4, 5)` and capacity 5. What is the answer, and which items?

<details class="answer">
<summary>Try pairs of items</summary>

7, from the items of weight 2 and 3 (value `3 + 4`). The item of weight 4 is worth 5 and leaves 1 kilo unused.

</details>

**6. Explain it back.** In three sentences, say why the capacity loop must run from large to small.

<details class="answer">
<summary>Which entry does the update read?</summary>

The update for bag `c` reads bag `c - w`, which must describe the packings *without* the new item. Bag `c - w` is smaller than `c`, so going downwards reaches `c` before `c - w` has been changed. Going upwards would change `c - w` first, and the item could be counted twice.

</details>

### Change one thing

Run the knapsack on the items `(4, 6)`, `(3, 4)`, `(3, 4)` with capacity 6, once in this order and once reversed. Predict first: does the final row change?

The final row is the same for both orders, `0 0 0 4 6 6 8` (for capacities 0 to 6). The intermediate rows do differ, but the final answer for each bag does not. Output of `learn/work/DP-02/demos/variations.py`:

```text
[(4, 6), (3, 4), (3, 4)] [0, 0, 0, 4, 6, 6, 8]
[(3, 4), (3, 4), (4, 6)] [0, 0, 0, 4, 6, 6, 8]
```

The table describes a *set* of items. The order in which you feed them in is an implementation detail.

### Variants and extensions

- **Counting.** Replace `max` by a sum to count the subsets that fill a bag exactly. The next section does this with remainders.
- **Reachable totals.** Replace the numbers by yes or no: a bitset `reach |= reach << w` marks the totals that can be made. The next section shows it.
- **Bounded items.** An item with `k` copies can be split into pieces of size 1, 2, 4, ..., which gives `log k` items per kind.
- **Printing the chosen gifts.** Keep the full table, or keep one bit per cell for "was the gift taken", and walk back from the last cell.
- **Several limits.** One table dimension per limit, all loops downwards, as in E1.
- **Unbounded items.** The upward loop. Coins with an endless supply are an example.

### What to practise next

- Write the single-row knapsack without looking. Then change one loop direction and predict what changes before you run it.
- For a knapsack with capacity `10^9` and small values, write the table indexed by value.
- Continue with the next section: subset sums, and keeping the last value in the state.

### Quick recap

- The 0/1 knapsack keeps `best[c]`, the best value for capacity `c`, and adds one item at a time.
- With the capacity loop running downwards, the table can live in one row, because `best[c - w]` is still the old value.
- The same loop upwards allows an item to be used again: the unbounded knapsack.
- When the capacity is huge and the values small, index by value and minimise weight.
- Two limits need two table indices, and both loops run downwards.
- The cost is `O(n C)`: fast only when the indexed limit is small.

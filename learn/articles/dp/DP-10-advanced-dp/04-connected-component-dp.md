---
id: DP-10.04
title: "Connected-component DP"
level: L7
hard: false
prereqs: [DP-10.03]
cues: ["connected component DP", "insert values in increasing order", "skyscrapers", "sum of adjacent differences", "count blocks not positions"]
---

> [!story] Pearls on many strings
> Someone makes a necklace from pearls of the sizes 1 to `n`. The pearls come in rising order of size. Each new one is put down alone, attached to a short string, or used to join two strings. Nobody needs to know in advance where a pearl will be in the finished chain.
>
> Normally one builds an order from left to right. Here it grows in **many places at once**. That is useful if the costs depend on the size of neighbours: when a pearl is inserted, all that lie there are smaller, and all that come later are larger.

### The picture: strings with open ends

> [!picture] Pearls and blocks
> What matters is only how many strings there are, and how many of their ends are still open.
>
> | On the table | In the program |
> |---|---|
> | the pearls so far, in rising order | the values `1 … i` |
> | a string | a **block**, a connected piece of the order |
> | the number of strings | `c` |
> | a string whose end is the end of the finished chain | `e`: fixed ends, 0 to 2 |
> | an open end | a side that is still waiting for a larger neighbour: `2c − e` in total |

![State: blocks, ends used, cost so far.](img/components.svg)

### The idea in plain words

The blocks have a fixed order from left to right, but the gaps between them are open. A new pearl has three possibilities: form a new block, extend a block, or join two neighbouring blocks. For each one, the number of places is known from `c` and `e`. So one can count without knowing the pearls themselves.

### A tiny example by hand

All orders of 1, 2, 3 and the sum of the differences between neighbours:

{{trace: DP-10/components.trace.md}}

With the limit 2 there are 2 orders, with the limit 3 all 6.

> [!pause] Predict first
> What is the smallest possible sum for the values 1 to `n`?
>
> <details class="answer">
> <summary>Answer</summary>
>
> `n − 1`, for the sorted order and its reverse.
>
> </details>

### The precise version

**The costs.** Let `t` be a threshold between `i − 1` and `i`. A pair of neighbours with values on both sides of it contributes 1 at this threshold. So the sum of all differences is the sum over all thresholds of the number of such pairs. When `i` is inserted, all open sides of the present blocks will get a larger neighbour. So the threshold costs `2c − e`.

**The transitions** when inserting a value, with `c` blocks and `e` fixed ends:

| Action | New state | Ways |
|---|---|---|
| a new block somewhere inside | `c + 1, e` | `c + 1 − e` |
| attach to an open side | `c, e` | `2c − e` |
| join two neighbours | `c − 1, e` | `c − 1` |
| a new block at an end of the chain | `c + 1, e + 1` | `2 − e` |
| extend the outer block to the end of the chain | `c, e + 1` | `2 − e` |

At the end: one block, both ends fixed.

{{code: DP-10/components.teach.cpp region=solve}}

### Why it works

**Each order is built in exactly one way.** Take a finished order. At the time `i`, look only at the values up to `i`. They form blocks. When `i` arrives, its neighbours in the finished order are either smaller (already there) or larger (not yet). That determines which of the actions is taken, and where.

**The number of places.** With `c` blocks in a row there are `c + 1` gaps including the two outer ones. For each fixed end, the outer gap there no longer exists. For attaching, each block has two sides, minus the fixed ones. For joining there are `c − 1` gaps between neighbours.

**The costs are complete.** At each threshold, exactly the open sides are the pairs with one smaller and one larger value. Fixed ends have no neighbour and cost nothing.

**In one breath.** Smaller ones are there, larger ones will come, and only the number of open sides connects both.

**The run for `n = 3`.** States as `(c, e)` with the cost:

- After the 1: (1, 0) with 1 way and (1, 1) with 2 ways, cost 0.
- After the 2: from (1, 0), two open sides, cost 2: (2, 0): 2, (1, 0): 2, (2, 1): 2, (1, 1): 2. From (1, 1), one open side, cost 1: (2, 1): 2, (1, 1): 2, (2, 2): 2, (1, 2): 2.
- After the 3, only (1, 2) counts: from (1, 1) with the cost 1, one more open side: cost 2, 2 ways. From (1, 1) with the cost 2: cost 3, 2 ways. From (2, 2) with the cost 1, two open sides: cost 3, joining, 2 ways.

So 2 orders with the cost 2 and 4 with the cost 3 ✓.

### What it costs

`O(n²·L)` for the values up to `n` and the limit `L`: `n` insertions, up to `n` blocks, `L` costs, 3 values of `e`. For `n = 100`, `L = 1000`: 3·10^7 steps.

### Example problem E1: smooth orders

> **Problem.** How many permutations of `1 … n` have a sum of neighbour differences of at most `L`? Modulo `10^9 + 7`.
>
> Limits in the local tests: `n ≤ 8`.
>
> Example: `n = 1` gives 1.

**From first reading to a plan.** Signs: "count orders" with costs from differences of neighbours, or with conditions such as "each element is smaller or larger than both neighbours". `n` is about 100 to 5000, too large for `2^n`.

**Testing.** All permutations for `n ≤ 8`. For `n = 4`, the sums 3, 4, 5, 6, 7 occur 2, 4, 12, 4, 2 times.

{{code: DP-10/components.contest.cpp region=snippet}}

### Any values in place of 1 to n

If the values are `a_1 ≤ a_2 ≤ …`, sort them. The threshold between `a_(i−1)` and `a_i` has the width `a_i − a_(i−1)`. So the costs rise by `(a_i − a_(i−1))·(2c − e)` in place of `2c − e`. Nothing else changes.

If equal values are regarded as the same, divide by the factorials of their frequencies.

### A second example without costs: zigzag orders

"Count the orders in which each element is either smaller than both neighbours or larger than both." Insert in rising order. When a value arrives, both its future neighbours are either larger (then it forms a **new** block) or smaller (then it **joins** two blocks). Attaching is forbidden! So:

`dp[i][c] = dp[i−1][c−1]·c + dp[i−1][c+1]·c`

if the ends are not considered specially: `c` places for a new block among `c − 1`, and `c` gaps among `c + 1` blocks. This recursion with `O(n²)` solves problems in which start and end are prescribed (then at the prescribed values, attaching to the outer end is allowed instead).

> [!pause] Quick check
> For cyclic orders (a ring): how many open sides are there with `c` blocks?
>
> <details class="answer">
> <summary>Answer</summary>
>
> `2c`. A ring has no ends, so `e` is always 0. Count at the end: one block is closed to a ring.
>
> </details>

**How to choose the direction.** Insert by size if the condition or the cost compares **values** of neighbours: then, at the time of insertion, it is clear who is smaller. Rising or falling order makes no difference for differences and zigzags. It does if the condition is one-sided. Example: "the sum of the maxima of neighbouring pairs". In rising order, a value is the maximum of a pair for each neighbour that is **already there**: 0 for a new block, 1 for attaching, 2 for joining. So the cost is known at once, and thresholds are not needed.

### Do the blocks have an order or not?

There are two ways of counting, and mixing them is the most common mistake.

- **Ordered blocks** (as here): the blocks stand in their final order from left to right. Joining: `c − 1` neighbouring pairs. New block: `c + 1` gaps.
- **Unordered blocks:** the blocks lie on the table without an order. Joining: choose two, and which one is left: `c·(c − 1)`. New block: 1 way. This is convenient when blocks are only joined at the end.

Both are right if you stay with one of them. For `n = 3` without costs, the second one gives: after the 1: `c = 1`: 1. After the 2: `c = 2`: 1, `c = 1`: 2. After the 3: `c = 1` from joining `1·2 = 2` and from attaching `2·2 = 4`: 6 ✓.

### Where the picture breaks

> [!picture] Where the pearls differ
> On the table the strings have a length and a colour. In the state they have not.
>
> | The picture suggests | What is true |
> |---|---|
> | one must know which pearl is at the end | no: it is smaller than everything that comes later, more is not needed |
> | long strings are different from short ones | all blocks count the same |
> | strings can be moved | with ordered blocks, their order is fixed; only the content of the gaps is open |
> | the chain is finished when one string remains | also both ends must be fixed |

### Mistakes and misconceptions

> [!watch] Ordered and unordered counting mixed
> `c + 1` for a new block and `c·(c − 1)` for joining give numbers that are too large. Test with `n = 3`: there must be 6 orders in total.

> [!watch] Costs after inserting
> The threshold concerns the blocks **before** the insertion. With the new `c`, `n = 2` gives the wrong cost.

> [!watch] The first value with costs
> Before the first value there are no blocks: `2·0 − 0 = 0`. For arbitrary values, `a_1 − a_0` must not be counted.

> [!watch] The special case `n = 1`
> There is one order, and its sum of differences is 0, so the answer is 1. In the table, the single value would have to be the left end and the right end at the same time, and each step fixes only one. The program prints 0. Answer `n = 1` before the loop.

> [!watch] Joining when there is only one block
> With `c = 1` there is no gap between blocks. If the program still joins, `c` becomes 0, and an empty arrangement goes on with a positive count. The factor `c − 1` is 0 here and stops it. Keep the factor in the formula and do not test only for `c > 0`.

> [!watch] The upper limit of `c`
> With 10 values, 8 blocks can never become one: each later value joins at most two of them, and only 2 values are left. Such states cost time for nothing. Cut off at about `n/2`. If you cut one too low, small cases become wrong, so compare with brute force up to `n = 7`.

> [!watch] Not clearing the next layer
> With two layers that swap places, `next` still holds the numbers from two rounds ago. Since you add with `+=`, they are counted again. The first two rounds are right, and then everything is too large. Fill `next` with zeros at the start of each round.

### Check yourself

**1. Compute by hand.** How many orders of 1, 2, 3, 4 have a sum of at most 4?

<details class="answer">
<summary>Answer</summary>

`2 + 4 = 6`: two orders with the sum 3 and four with the sum 4.

</details>

**2. Compute by hand.** The state (3, 1): how many ways to put a new block inside, to attach, to join?

<details class="answer">
<summary>Answer</summary>

`c + 1 − e = 3` for a new block, `2c − e = 5` for attaching, `c − 1 = 2` for joining.

</details>

**3. Predict.** How large can the sum of the differences for `n = 4` be?

<details class="answer">
<summary>Answer</summary>

7: 2 4 1 3 has `2 + 3 + 2 = 7`.

</details>

**4. True or false.** The method also works if the values arrive in falling order.

<details class="answer">
<summary>Answer</summary>

True. Then larger ones are there and smaller ones come. The costs are symmetrical.

</details>

**5. Find the bug.** A program for the zigzag orders also allows attaching.

<details class="answer">
<summary>Answer</summary>

Then a value has one smaller and one larger neighbour, and it is neither a peak nor a valley.

</details>

**6. What changes if.** the **product** of the differences or their squares are to be summed?

<details class="answer">
<summary>Answer</summary>

Then the contribution of a pair cannot be split into thresholds. The method fails, unless further quantities are kept.

</details>

**7. Explain it back.** Why does nobody need to know the values at the open sides?

<details class="answer">
<summary>Answer</summary>

The costs are paid in slices, threshold by threshold, and at each threshold only the number of open sides counts.

</details>

### Change one thing

The left end must be the value `s`. Predict the change.

When `s` arrives, only the actions at the left end are allowed: a new block there, or extending the left block to the end. For all other values, exactly these actions at the left end are forbidden. So split `e` into "left end fixed" and "right end fixed".

When the order inside a group does not matter and only its largest and smallest values cost something, the state is even smaller: [[DP-10.10]].

### Quick recap

- Insert the values one by one in rising order, in many blocks at once.
- State: number of blocks and fixed ends, plus the costs. The values themselves never appear in it.
- New, attach, join: the number of ways follows from `c` and `e` alone.
- Differences are paid slice by slice: `2c − e` per threshold.
- Decide between ordered and unordered blocks, and test with `n = 3`.
- If the cost depends only on "who is there already", pay it at once; if it depends on differences, pay it per threshold. Sort arbitrary values first, and multiply by the width of the gap.

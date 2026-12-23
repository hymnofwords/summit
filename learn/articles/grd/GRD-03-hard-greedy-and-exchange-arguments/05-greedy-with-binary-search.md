---
id: GRD-03.05
title: "Greedy with binary search"
level: L8
hard: false
prereqs: [GRD-03.04]
cues: ["binary search on answer", "greedy check", "minimise the maximum", "split array", "monotone predicate"]
---

> [!story] The moving vans
> Boxes must be loaded into two vans in the given order: the first few into the first van, the rest into the second. The weights are 7, 2, 5, 10 and 8. How strong must the vans be at least, if both have the same limit?
>
> "Find the smallest limit" is hard to attack directly. "Does limit 20 work?" is easy: fill the first van as far as possible, then the second, and see whether something is left. This lesson combines an easy question with a clever way of asking it only a few times.

### The picture: guess, load, adjust

> [!picture] Guess a limit and load
> A bigger limit never makes loading harder. So the working limits form one block at the upper end.
>
> | With the vans | In the program |
> |---|---|
> | the limit you guess | the middle of the search range |
> | loading in order until the van is full | the greedy check |
> | the number of vans used | `blocks` |
> | "two vans are enough" | the limit works, try a smaller one |
> | "a third van is needed" | the limit fails, try a larger one |

![If one limit works, every larger limit works too](img/binsearch.svg)

### The idea in plain words

**Binary search on the answer** turns "find the best value" into a few questions of the form "is this value good enough?". [[SRC-05]] covers the search itself. Here we look at the partner of the search: the check. It is often a greedy algorithm, and it needs its own proof.

### A tiny example by hand

For the boxes 7, 2, 5, 10, 8:

| limit | loading | vans |
|:---:|:---|:---:|
| 32 | 7 2 5 10 8 | 1 |
| 21 | 7 2 5 / 10 8 | 2 |
| 18 | 7 2 5 / 10 8 | 2 |
| 17 | 7 2 5 / 10 / 8 | 3 |

> [!pause] Predict first
> What is the smallest limit for two vans?
>
> <details class="answer">
> <summary>Answer</summary>
>
> 18. With 17, the boxes 10 and 8 no longer fit together, and a third van is needed.
>
> </details>

The trace shows the boxes `5 1 1 5`:

{{trace: GRD-03/binsearch.trace.md}}

With limit 6 the loads are `5 1` and `1 5`. With 5, three vans are needed. So the answer is 6.

### The precise version

Given `a[0..n−1]` without negative numbers and a number `k ≥ 1`. Split the list into at most `k` blocks of neighbours so that the largest block sum is as small as possible.

1. The answer is at least `max(a)`, since each element lies in some block. It is at most the sum of all.
2. Take the middle `limit` of the range. Count the blocks that the greedy loading needs.
3. If it needs at most `k`, the answer is at most `limit`. Otherwise it is larger.
4. Repeat until the range has one value.

{{code: GRD-03/binsearch.teach.cpp region=solve}}

The check does not test whether a single element is larger than the limit. It does not have to, since the search starts at `max(a)`. If you copy the check into another program, take this condition with you.

"At most `k` blocks" and "exactly `k` blocks" have the same answer as long as `k ≤ n`. A block with several elements can be split further, and the sums only get smaller.

### Why it works

Two things need a proof: the check and the search.

**The check: greedy loading uses the fewest blocks.** Compare with any other valid loading for the same limit. Claim: after `j` vans, greedy has loaded at least as many boxes as the other.

For `j = 1` greedy loads as many as fit, so it holds. Suppose it holds for `j`. The other loading's van `j + 1` ends at some box `e`. The boxes from greedy's position up to `e` are only a part of that van's load. As no weight is negative, their sum is within the limit too. So greedy gets at least to `e`. This is the "staying ahead" proof from [[GRD-03.01]]. If the other loading finishes with `k` vans, greedy finishes with at most `k`.

**The search: larger limits keep working.** A loading that is valid for `limit` is valid for `limit + 1` as well. So the answers to "is it enough?" read no, no, …, no, yes, yes, …, yes. Binary search finds the first yes.

**In one breath.** Greedy answers each question exactly, and the answers change from no to yes only once.

**Check on the tiny example.** Limit 17 fails and 18 works. ✓

### What it costs

One check takes `O(n)`. The range has at most `S`, the sum of all values, so there are about `log2 S` checks: `O(n log S)`. For `n = 10^5` with values up to `10^9`, `S = 10^14`, which means 47 checks and about `5·10^6` steps.

A DP over positions and number of blocks would take `O(n²·k)`, or `O(n·k)` with extra tricks.

### Example problem E1: the moving vans

> **Problem.** Split a list into at most `k` blocks of neighbours. Print the smallest possible value of the largest block sum.
>
> Limits in the local tests: `n ≤ 10`.
>
> Example: `7 2 5 10 8` with `k = 2` gives `18`.

**From first reading to a plan.** "The largest … as small as possible" is the classic signal. The order is fixed, so a check in one pass is likely.

**Testing.** The comparison tries all positions for the cuts. The cases include `k = 1`, where the answer is the total; `k ≥ n`, where it is the largest element; and zeros.

{{code: GRD-03/binsearch.contest.cpp region=snippet}}

### Three relatives

**Maximise the smallest distance.** Place `c` huts on `n` given positions so that the two nearest are as far apart as possible. Guess a distance `D`. Greedy: put a hut on the first position, then on each next position that is at least `D` away. Taking the first possible one leaves the most room. Here a **smaller** `D` is easier, so you look for the last yes.

For the positions 1, 2, 4, 8, 9 and three huts: `D = 3` gives 1, 4, 8, which works. `D = 4` gives 1, 8 and nothing more. The answer is 3.

**Machines with different speeds.** Machine `i` needs `t_i` minutes per piece. How long until `m` pieces are ready? Guess a time `T`. Then `Σ floor(T/t_i)` pieces are ready. This check is a formula, and it needs no greedy at all.

**The best ratio.** Choose items so that `Σa / Σb` is as large as possible (`b > 0`). Guess a value `x`. The ratio reaches `x` exactly when `Σ(a − x·b) ≥ 0`. So the check is: take the items with the largest `a − x·b`. If exactly `k` items must be chosen, sort by this value and take the top `k`.

> [!pause] Quick check
> For the ratio, why not sort by `a/b` and take the best `k`?
>
> <details class="answer">
> <summary>Answer</summary>
>
> Because a large item pulls the total ratio towards its own. Take `k = 2` and the items (30, 10), (200, 100) and (19, 10), with the ratios 3, 2 and 1.9. The two best ratios together give `230/110 ≈ 2.09`. The first and the third give `49/20 = 2.45`. The check with `x` takes the sizes into account.
>
> </details>

### Choosing the bounds and the midpoint

- **Lower bound:** the largest value that is surely too small, or the smallest that could work. Here it is `max(a)`.
- **Upper bound:** a value that surely works.
- **The loop:** with `hi = limit` and `lo = limit + 1`, use the middle rounded down. For a "last yes" with `lo = limit` and `hi = limit − 1`, round **up**, or the loop never ends when `hi = lo + 1`.
- **Real numbers:** run a fixed number of rounds, for example 100. A loop until `hi − lo < 1e−9` may never end for large values, because neighbouring `double` numbers near `10^9` are about `10^−7` apart.

### Where the picture breaks

> [!picture] Where the vans differ
> The proof used "fixed order" and "no negative weights".
>
> | The picture suggests | What is true |
> |---|---|
> | you could rearrange the boxes | with a free order this is bin packing, for which no fast exact method is known |
> | a van can lose weight | with negative numbers the greedy check fails |
> | all vans are equal | with different limits in a fixed order greedy still works; with a free choice of order it does not |
> | the check tells the best split | it shows that a split exists; the last successful check gives one |

### Mistakes and misconceptions

> [!watch] Starting at 0 instead of `max(a)`
> For the list `10` with `k = 1` and limit 5: the check starts a new block, puts the 10 in it, and counts 2 blocks. For `k = 2` it would say "works" for a limit of 5. The answer is then too small.

> [!watch] Not proving that the yes answers form a block
> "Can the list be cut into blocks with a sum of **exactly** `x`?" may be yes for 6, no for 7 and yes for 12. Binary search then returns nonsense. Ask: if `x` works, does `x + 1` always work?

> [!watch] Using the check with negative numbers
> For `3, −2, 2` and limit 3: greedy keeps all three in one block with sum 3, fine. But for `2, 2, −3, 2` and limit 3, greedy cuts after the first 2. Taking all four in one block gives 3 and needs no cut. Use a DP instead.

> [!watch] An endless loop
> With `lo = limit` and the middle rounded down, `lo = 4, hi = 5` gives `limit = 4` for ever. Test the search on a range of two values.

> [!watch] Overflow in the sum
> 10^5 values of `10^9` add up to `10^14`. With `int`, `hi` is already wrong before the search begins.

> [!watch] Checking inside the loop with a slow method
> 47 checks of `O(n²)` are far too slow for `n = 10^5`. The method pays only if one check is close to linear.

> [!watch] Returning the last tested value
> The last `limit` may have failed. The answer is `lo` after the loop, when the range contains one value.

### Check yourself

**1. Compute by hand.** `1 2 3 4 5` into 2 blocks. What is the best limit?

<details class="answer">
<summary>Answer</summary>

9: `1 2 3` with sum 6 and `4 5` with sum 9. The other cut, `1 2 3 4` and `5`, gives 10.

</details>

**2. Predict.** `k` is larger than `n`. What does the program return?

<details class="answer">
<summary>Answer</summary>

`max(a)`. Each element can have its own block, and the search starts at this value.

</details>

**3. True or false.** If greedy needs fewer than `k` blocks, the limit is certainly not the smallest.

<details class="answer">
<summary>Answer</summary>

False. For `5 5` with `k = 3`, the limit 5 needs 2 blocks and is the smallest possible.

</details>

**4. Find the bug.** The check is `if (blocks < k) hi = limit;`.

<details class="answer">
<summary>Answer</summary>

A limit that needs exactly `k` blocks is treated as a failure. For the vans, 18 would be rejected, and the search would return 32, the first limit for which one van is enough. Use `<=`.

</details>

**5. What changes if.** you also want to know how the boxes are split?

<details class="answer">
<summary>Answer</summary>

Run the check once more with the final limit and write down the positions where a new block begins.

</details>

**6. Explain it back.** Why does the check have to give the **fewest** blocks and not only some valid loading?

<details class="answer">
<summary>Answer</summary>

The answer "no" must be reliable. If a wasteful loading needs 3 vans, 2 might still be enough. Greedy uses the fewest, so its "no" means that no loading works.

</details>

### Change one thing

The two vans have different limits: the second is always twice as strong as the first. Predict whether the method survives.

Yes. Guess the limit `x` of the first van; the second has `2x`. Loading in order still takes as much as possible in each van, and larger `x` never hurts. The proof uses only the fixed order of the vans, not that they are equal.

The largest **average** or **median** of a block follows the same plan, with a different check: [[SRC-05.07]].

### Quick recap

- "Smallest maximum" and "largest minimum" suggest a search over the answer.
- The check is a greedy pass with its own proof: it stays ahead.
- The yes answers must form one block.
- Start at a bound that covers each single element.
- Cost: number of checks (about 50 at most) times one linear pass.

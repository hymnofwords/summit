---
id: SRC-05.07
title: "Averages and medians: shift the numbers, then test a sum"
level: L5
hard: false
prereqs: [SRC-05.06, DS-02.04]
cues: ["maximum average subarray", "largest median of a subarray", "best ratio", "block of length at least L", "plus one minus one", "fractional programming"]
---

> [!story] The best stretch of the season
> A football club wants to print its best stretch of the season on a poster: a run of at least three matches in a row with the highest average number of goals. The goals were 1, 12, -5, -6, 50, 3 in a strange league where penalties count below zero.
>
> The usual tools fail. The best **sum** is easy to find in one pass ([[DS-02.04]]), but an average divides by the length, and every stretch has its own length. A longer stretch may have a bigger sum and a worse average.

### The picture

> [!picture] A bar across the chart
> Draw the goals as columns. Hold a horizontal bar at height `x`. For each match, look only at how far the column sticks out above the bar or stays below it.
>
> | On the chart | In the program |
> |---|---|
> | the height of the bar | the guess `x` |
> | the part above or below the bar | `c[i] = a[i] - x` |
> | the parts above outweigh the gaps below | the sum of `c` over the block is at least 0 |
> | the bar can be raised | some block has an average of at least `x` |

![Subtracting the guess turns "average at least x" into "sum at least 0"](img/mean.svg)

### The idea in plain words

An average is hard because of the division. A guess removes it. A block has an average of at least `x` exactly when its values, each lowered by `x`, add up to at least 0. So the question "is there a block with a good average?" becomes "is there a block with a sum of at least 0?", and that is a prefix sum question.

The same move works for medians. There you replace each value by +1 if it is at least `x` and by -1 otherwise. If the sum is positive, more than half of the values are large, so the median is large too.

### A tiny example by hand

Goals: `4 1 9 2 6 3`, blocks of at least 2 matches. Guess `x = 5`:

| match | 1 | 2 | 3 | 4 | 5 | 6 |
|---|---:|---:|---:|---:|---:|---:|
| goals | 4 | 1 | 9 | 2 | 6 | 3 |
| goals - 5 | -1 | -4 | 4 | -3 | 1 | -2 |

The block of matches 3 to 5 has `4 - 3 + 1 = 2`. That is at least 0, so its average is at least 5. Its real average is `17 / 3 ≈ 5.67`.

Guess `x = 6`: the row becomes -2, -5, 3, -4, 0, -3. The best block with at least two matches is matches 3 to 5 with -1. That is below 0. So no block reaches an average of 6, and the answer lies between 5 and 6. More rounds narrow it down to 5.666….

### The precise version

For the condition "at least `L` values" we need the best block that is long enough. Let `P[i]` be the sum of the first `i` shifted values. A block from `j` to `i` has the sum `P[i] - P[j]` and is long enough when `j ≤ i - L`. For each `i`, take the smallest `P[j]` among the allowed `j`. As `i` moves on, exactly one more `j` becomes allowed, so one running minimum is enough.

{{code: SRC-05/mean.main.cpp region=check}}

Here `before` is the prefix sum `L` steps back, and `lowest` is its smallest value so far. It starts at 0, the prefix sum of nothing.

### Why it works

**One step of algebra.** Let a block have `len` values with the sum `S`. Then

`S / len ≥ x`, so `S ≥ x · len`, so `S - x · len ≥ 0`.

The left side of the last line is the sum of `a[i] - x` over the block. The division is allowed because `len` is positive. Each step can be read backwards, so the two statements are equivalent.

**The check flips once.** If a block has an average of at least `x`, it also has an average of at least every smaller number. So the guesses that work are exactly those up to the best average.

**In one breath.** Subtract the guess, and the unknown length disappears.

**Check on the tiny example.** At `x = 17/3` the block `9 2 6` gives exactly 0 ✓.

### What it costs

One check is a single pass, `O(n)`. With 60 rounds on real numbers the total is `60 n`. For `n = 2 · 10^5` that is 12 million steps.

### Example problem E1: the largest median

> **Problem.** Given `n` numbers and a length `L`, find the largest possible median of a block with at least `L` numbers. The median of `m` numbers is the one at position `⌊(m + 1) / 2⌋` in sorted order.
>
> Limits: `n ≤ 2 · 10^5`.
>
> Example: `3 1 4 1 5` with `L = 3`. The block `4 1 5` has the median 4, and nothing beats it.

**From first reading to a plan.** Guess a median `x`. Write +1 for each value that is at least `x`, and -1 for each smaller one. For the block `4 1 5` and `x = 4` this gives `+1 -1 +1`, a sum of 1.

**The claim.** The median of a block is at least `x` exactly when its sum of ±1 is **positive**. Suppose `big` values are at least `x` and `small` values are below. The median sits at position `⌊(m + 1) / 2⌋`. It is at least `x` when fewer than that many values are small, so `small ≤ ⌊(m + 1)/2⌋ - 1`. For even and for odd `m`, this says `small < big`.

{{code: SRC-05/mean.main.cpp region=median}}

The median is always one of the given values. So the search runs over the sorted values, not over real numbers. That makes the result exact and needs only 18 rounds.

If the statement defines the median of an even number of values as the **upper** middle one, the test becomes "sum at least 0". Read this line of the statement twice.

### Worked example: a cycle with the smallest average

The trick does not need an array. A network has roads with costs, and you look for a round trip with the smallest average cost per road. Guess `x` and lower every road cost by `x`. A round trip with an average below `x` now has a negative total. So the check is "is there a negative cycle?", which Bellman–Ford answers ([[GR-04.03]]).

Take three towns in a ring with the costs 4, 1 and 4, and a direct road back that makes a two-road ring with the costs 4 and 3. The averages are 3 and 3.5. At `x = 3.2` the first ring gives `0.8 - 2.2 + 0.8 = -0.6`, negative. At `x = 2.9` it gives `1.1 - 1.9 + 1.1 = 0.3`, and the second ring is positive as well. So the smallest average lies between 2.9 and 3.2 ✓.

One check costs `O(nm)`. With 40 rounds this is fine for a few thousand roads.

### The general pattern

A ratio `Σa / Σb` with positive `b` is at least `x` exactly when `Σ(a - x·b) ≥ 0`. The average is the case where every `b` is 1. The check is always the same sentence: **find the best object when item `i` has the value `a - x·b`.** Which algorithm does that depends on the object:

| Object | Inner tool |
|---|---|
| any `k` items | take the `k` largest values ([[GRD-03.05]]) |
| a block of length at least `L` | prefix sum with a running minimum |
| a cycle | negative cycle detection |
| a spanning tree | Kruskal with the new costs |
| a path in a DAG | one DP pass |

There is also a faster outer loop. Start with any object, set `x` to its ratio, and find the best object for that `x`. If its value is above 0, its own ratio is better, so jump there. This is **Dinkelbach's method**. It never tests a useless value and usually ends within ten rounds. Its result is the exact fraction of a real object.

### A question to ask first

Before you guess a value, ask whether the answer has a closed form. "The best average of **exactly** `L` values" needs no search at all: it is the best sum of a window divided by `L`. The search earns its place only when the length or the weight can vary.

### Where the picture breaks

> [!picture] Where the bar misleads
>
> | The picture suggests | What is true |
> |---|---|
> | every statistic can be tested with a bar | it works for sums, averages and ranks; the most frequent value, for example, has no such shift |
> | the sum found by the check is the answer | only its sign means something |
> | the weights may be anything | if some `b` is negative, multiplying by `Σb` may turn the inequality round |

### Mistakes and misconceptions

> [!watch] Using Kadane's scan with a minimum length
> The scan restarts whenever its sum drops below 0. With a minimum length it may not restart so soon. Use prefix sums with the delayed minimum.

> [!watch] Updating the minimum too early
> If `P[i]` joins the minimum before it is `L` steps old, blocks that are too short are allowed. For `L = 1` you may even find the empty block with the sum 0.

> [!watch] Testing "sum ≥ 0" for the lower median
> For the block `1 5` and `x = 5` the sum is 0, but the lower median is 1. The test must be "greater than 0".

> [!watch] Looping until `hi - lo` is tiny
> Near `10^9`, neighbouring `double` values are about `10^-7` apart. The loop may never end. Use a fixed number of rounds.

> [!watch] Rounding the answer too soon
> If the statement asks for the answer times 1000, rounded down, search a little further than needed and use `hi`, or compute the exact fraction of the best block.

> [!watch] Believing that the best block has length `L`
> For averages there is always a best block with fewer than `2L` values, since a longer one could be cut into two parts and one part is at least as good. But it need not have exactly `L`. In the tiny example with `L = 2`, the best block has length 3.

> [!watch] Allowing blocks that are too short
> You subtract `x` from every value and look for a block with a sum of at least 0. A single large value passes the test at once, although the block must have at least `L` elements. Compare the prefix at `r` only with prefixes up to `r − L`, and keep the smallest of those.

### Check yourself

**1. Compute by hand.** `2 8 5`, `L = 2`. What is the best average?

<details class="answer">
<summary>Answer</summary>

`8 5` has the average 6.5. `2 8` has 5 and all three together have 5. The answer is 6.5.

</details>

**2. Predict.** All values are equal to 7. What does the check say for `x = 7` and for `x = 7.1`?

<details class="answer">
<summary>Answer</summary>

For 7 all shifted values are 0, so the sum is 0 and the check says yes. For 7.1 every sum is negative and it says no.

</details>

**3. True or false.** If a block has the largest sum, it also has the largest average.

<details class="answer">
<summary>Answer</summary>

False. For `5 1 1` with `L = 1`, the largest sum is 7 for all three, but the largest average is 5 for the first alone.

</details>

**4. Find the bug.** The median search runs over all whole numbers from 0 to `10^9` and returns 4 for the list `3 1 5`, `L = 3`.

<details class="answer">
<summary>Answer</summary>

The only block has the median 3. A result that does not occur in the list means that the check is wrong, for example `a[i] > x - 2` instead of `a[i] ≥ x`. With a right check, even a search over all whole numbers ends on a value of the list.

</details>

**5. What changes if.** the block may have **at most** `L` values?

<details class="answer">
<summary>Answer</summary>

For the average the answer is then the largest single value. For sums or medians, the allowed `j` form a sliding window, and the running minimum becomes a deque ([[DS-12.03]]).

</details>

**6.** For `x = 4` the list `3 6 2 5` becomes which signs in the median test, and what do you look for?

<details class="answer">
<summary>Answer</summary>

`−1 +1 −1 +1`: +1 for values of at least 4, −1 for smaller ones. Then you look for a block of length at least `L` with a positive sum (or at least 0, depending on how the median is defined for even lengths).

</details>

### Change one thing

Each match also has a weight `b[i]`, for example the number of minutes played, and the poster shows goals per minute. Predict which line of the check changes.

Only the shift: `c[i] = a[i] - x · b[i]`. The rest of the program stays the same, as long as all weights are positive.

### Quick recap

- Average at least `x` means: the sum of `a[i] - x` is at least 0.
- Median at least `x` means: the sum of ±1 is above 0 (lower median).
- For a minimum length, keep the smallest prefix that is at least `L` steps old.
- Search the median over the given values; search an average with a fixed number of rounds.
- Any ratio with positive weights works. Only the inner "best object" changes.

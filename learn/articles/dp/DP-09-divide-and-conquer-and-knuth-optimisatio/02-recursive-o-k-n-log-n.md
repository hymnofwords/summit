---
id: DP-09.02
title: "Recursive O(k·n log n)"
level: L6
hard: true
prereqs: [DP-09.01]
cues: ["divide and conquer DP optimisation", "O(k n log n)", "compute layer recursively", "two pointers cost function", "k blocks n large", "cost without closed form"]
---

> [!story] The seating planner
> A planner must seat a long queue of guests at exactly a few tables, keeping the queue order. Two guests from the same family at one table will talk only to each other, and the planner wants as few such pairs as possible.
>
> The cost of a table has no neat formula: it has to be counted. Trying every place for every table change would take all night. But the planner notices that the best last change-over only moves forward as the queue gets longer.

When the best cut never moves left, a whole layer of the table can be computed by solving its middle first and letting that answer limit both halves. The cost function needs no algebraic form at all.

### The picture: solve the middle, then halve

> [!picture] A search party that splits up
> The middle case is searched in full; its answer fences in the search for everything left and right of it.
>
> | In the hall | In the recursion |
> |---|---|
> | the queue length being solved | position `i` in the layer |
> | the range of change-over points | `optLo .. optHi` |
> | the middle queue length | `mid` |
> | its best change-over | `best` |
> | shorter queues | recurse with `optLo .. best` |
> | longer queues | recurse with `best .. optHi` |

![The middle position is solved first and limits the search on both sides.](img/pairs.svg)

### The idea in plain words

To fill positions `lo .. hi` of one layer, knowing that their best cuts lie in `optLo .. optHi`:

1. Take the middle position `mid` and try every allowed cut for it.
2. Every position left of `mid` needs a cut no larger than `best`.
3. Every position right of `mid` needs a cut no smaller than `best`.

Both halves are the same problem with smaller ranges. The positions halve each time and the cut ranges only overlap at their endpoints.

### A tiny example by hand

The array `1 2 1 1 2 1` in two blocks, where a block costs the number of pairs of equal values in it. The first layer is one block; the table below is the second layer.

> [!pause] Before the table: predict
> The first call solves position 4. Which cuts may positions 2 and 3 use afterwards?

{{trace: DP-09/pairs.trace.md}}

The first row solves the middle with every cut allowed. Its best cut then appears as the upper limit for the smaller positions and the lower limit for the larger ones.

### The precise version

`solve(lo, hi, optLo, optHi)` computes `cur[i] = min over j of prev[j] + cost(j, i)` for every `i` in `lo .. hi`, given that `opt[i]` lies in `optLo .. optHi`. Position `mid` scans `j` from `optLo` to `min(optHi, mid - 1)`.

Here `cost(j, i)` counts equal pairs in `a[j .. i-1]`. It is maintained by a window that moves its two ends one element at a time: adding a value `v` creates as many new pairs as there are copies of `v` already inside, and removing it destroys as many as remain afterwards.

{{code: DP-09/pairs.teach.cpp region=solve}}

Rules to remember:

1. **The monotone claim must hold** for this cost; check it first.
2. **Ties: keep the smallest cut,** with a strict `<`.
3. **Cap the scan at** `mid - 1` so the last block is not empty.
4. **Pass** `best` **to both halves,** not `best - 1` or `best + 1`.
5. **Call with** `solve(t, n, t-1, n-1)` for layer `t`.

### Why it works

**In one breath.** The middle is solved exactly, monotonicity says which side of its answer every other position must look, and by repeating this every position is solved exactly.

**In more detail.** **Correctness.** By induction on the size of `lo .. hi`. The call promises that each position there has its smallest best cut inside `optLo .. optHi`. The scan for `mid` covers that whole window, so it finds `opt[mid]`. Since `opt` never decreases, positions below `mid` have best cuts in `optLo .. opt[mid]` and positions above in `opt[mid] .. optHi`. Both recursive calls therefore receive a true promise.

**Running time.** At one depth of the recursion, the position ranges are disjoint and the cut windows are laid end to end, sharing only endpoints. So the total window length at one depth is at most the number of cuts plus the number of calls, which is `O(n)`. There are about `log n` depths, so one layer costs `O(n log n)` cost evaluations.

**The moving window.** The calls visit nearby segments one after another, so the total movement of the two ends is also `O(n log n)` per layer.

**Check on the tiny example.** In the trace, the window of each row contains the best cut found in that row, and children never step outside their parent. ✓

### What it costs

`O(k n log n)` time and `O(n)` memory beyond the input.

| `n` | `k` | every cut | divide and conquer |
|---:|---:|---:|---:|
| 1,000 | 10 | about 5·10^6 | about 10^5 |
| 100,000 | 20 | about 10^11 | about 3.4·10^7 |
| 500,000 | 20 | about 2.5·10^12 | about 2·10^8 |

The memory stays linear because only the previous layer is needed. If you must report the cuts themselves, keep the best cut per layer and position, which costs `O(k n)`.

### Example problem E1: as few equal pairs as possible

> **Problem.** Split `n` values, in order, into exactly `k` blocks. A block costs the number of pairs of positions in it that hold equal values. Print the smallest total.
>
> Limits: `n <= 11` in the tests, values from 1 to 4.
>
> Example: `1 1 1 1 1` in one block costs 10, and in five blocks costs 0.

**Plan.** One divide and conquer pass per layer with a two-pointer cost.

**Testing.** The program was compared with every way of cutting, on random arrays with few distinct values, which produce many pairs and many ties.

**Contest version.**

{{code: DP-09/pairs.contest.cpp region=snippet}}

### Why the two pointers stay cheap

A worry: each call asks for costs of segments `(j, mid]` with `j` running over a window, and different calls sit far apart. Within one call, `j` increases one step at a time and `mid` is fixed, so the left end walks forward once. Moving from one call to the next, both ends travel a distance bounded by the sizes of the two calls' ranges. Summed over a depth this is `O(n)`, so the window never dominates. It would dominate if the calls were visited in a scattered order, which is why the recursion is depth first.

> [!pause] Predict before reading on
> The first call solves the middle of `2 .. 6`. How many cuts does it try at most?

<details class="answer">
<summary>Then check</summary>

The middle is 4, so cuts `1, 2, 3`: three of them. The window allows up to 5, but the last block may not be empty.

</details>

### Choosing between this and the convex hull trick

If the cost expands into one product of a `j` part and an `i` part, the hull from [[DP-08]] gives `O(n)` or `O(n log n)` per layer without needing the recursion. Divide and conquer is the tool for costs that do not expand, such as counting pairs, counting distinct values, or a weighted median cost. It asks only for monotone cuts and a cost that can be updated as its ends move.

### Costs that can be computed in constant time

When prefix sums or a two-dimensional prefix table give `cost(j, i)` directly, drop the window altogether. A common case is a matrix of penalties between pairs of people: a block costs the sum over a square of the matrix, found with four lookups. The code is then shorter than the version here.

### Online versions

If `dp[i]` depends on earlier entries of the same layer, rather than the previous layer, the plain recursion does not apply, since `prev` is not finished when it is needed. The remedy is a second layer of divide and conquer over time: solve the left half, then push its contributions to the right half, then solve the right half. It costs another logarithm.

### Debugging

Keep the quadratic layer function next to the fast one and compare the two layers entry by entry. If they differ first at some position, print that call's window. A best cut outside the window means the monotone claim is false for your cost, not that the recursion is wrong.

### Worked example: the windows get smaller

How much work does the recursion save? Take 1,000 positions and 1,000 possible cuts. The first call examines position 500 with all cuts up to there. Say the best is 300. Then positions 1 to 499 only look at cuts 0 to 300, and positions 501 to 1,000 only at cuts from 300 on.

On each depth the windows lie side by side and overlap only at their ends. So a depth costs about 1,000 cuts plus one per call. With 10 depths that is some 12,000 evaluations for the layer, against 500,000 for the plain double loop.

### Where the picture breaks

> [!picture] Where splitting the search fails
> The party may split only because the clue at the middle is reliable.
>
> | The picture says | What to remember |
> |---|---|
> | the middle answer fences both sides | only if cuts are monotone |
> | halves are independent | not when a layer depends on itself |
> | counting a table is cheap | the window must move in a sensible order |
> | any number of tables | each extra table costs one more full pass |

### Mistakes and misconceptions

> [!watch] Leaving out the best cut for the children
> Neighbouring prefixes often share their best cut. For `1 1 2` with pairs as cost, the first call solves length 2 with cut 1. If the right half starts at 2, length 3 gets the cost 1 instead of 0. Pass `best` itself to both sides.

> [!watch] Allowing the cut at `mid`
> The last block is then empty. For pairs that changes nothing, because an empty block costs 0 and splitting never hurts. But let every block cost a set-up fee of 10: two values in two blocks cost 20, and with an empty block you would report 10. Let `j` end at `mid - 1`.

> [!watch] One array for two layers
> The recursion does not go from left to right. If `cur` and `prev` are the same array, position 6 may read a value of the present layer, and a block too many is counted. Keep two arrays and swap them after each layer.

> [!watch] Computing the cost of each block from the start
> Counting equal pairs in a block takes up to `n` steps. Doing it for each `j` turns `n log n` into `n² log n`. Use prefix sums if they exist, or keep a window with two ends and move it step by step.

> [!watch] Not setting the entry to infinity first
> `cur[mid]` may still hold a value from two layers ago, since the arrays are swapped. If it is smaller than all candidates, it stays, and the answer is too small. Set `cur[mid] = INF` before the loop.

> [!watch] Solving positions that cannot exist
> Two values cannot form three non-empty blocks. If the range of a layer starts at 1, such positions get invented values, and later layers build on them. Layer `t` starts at position `t`.

> [!watch] Trusting the claim without a test
> The recursion gives a result for every cost, right or wrong. For the cost "largest value" it can miss the best cut without any sign. Write the quadratic version first and compare both on thousands of small arrays.

### Check yourself

**1. Predict.** How many depths does the recursion have for `n = 16`?

<details class="answer">
<summary>Halving</summary>

About five: 16, 8, 4, 2, 1. Each level halves the ranges.

</details>

**2. True or false.** The recursion needs a formula for the cost.

<details class="answer">
<summary>Only values</summary>

False: it needs only the value for a given segment.

</details>

**3. Find the bug.** `solve(lo, mid-1, optLo, best-1, ...)`

<details class="answer">
<summary>Ties</summary>

The left half may use `best` itself. With `best - 1`, a shared cut is lost.

</details>

**4. What changes if....** we want at most `k` blocks?

<details class="answer">
<summary>Take the best layer</summary>

Take the smallest value over all layers. With this cost one more cut never makes it dearer, so the last layer is enough here.

</details>

**5. Compute by hand.** Pairs of equal values in `1 2 1 1`.

<details class="answer">
<summary>Three ones</summary>

3: the three 1s form three pairs, and the 2 is alone.

</details>

**6. Explain it back.** Why is a depth only `O(n)` work?

<details class="answer">
<summary>Windows</summary>

The cut windows of the calls at one depth overlap only at their ends.

</details>

**7. Spot the condition.** When would the hull trick be preferable?

<details class="answer">
<summary>Expansion</summary>

When the cost splits into a part for `i`, a part for `j`, and a single product of the two. Then each `j` is a line.

</details>

### Change one thing

The cost of a block becomes the number of distinct values in it, and we want the largest total. Predict whether the same code works with maximum in place of minimum. Check the direction of the monotone claim first: for a maximum of this cost the best cut need not move one way, and a segment tree method is used instead.

### Variants and extensions

- **Cost from a prefix matrix,** constant time per query.
- **Weighted medians** as block costs for placing facilities.
- **Layered recursion** when the layer depends on itself.
- **Binary search on a penalty** to replace the `k` layers when the answer is convex in `k`.

### What to practise next

- Run the trace for `k = 3` by hand.
- Replace the pair count with a squared-sum cost and compare with the first lesson.
- Continue with Knuth.

### Quick recap

- Solve the middle, split the cut window.
- `O(n log n)` per layer.
- Any segment cost that can be maintained.
- Requires monotone best cuts.

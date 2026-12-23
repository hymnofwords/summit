---
id: DP-10.02
title: "Slope trick"
level: L7
hard: false
prereqs: [DP-10.01]
cues: ["slope trick", "convex piecewise linear DP", "priority queue of breakpoints", "make array non-decreasing", "sum of absolute values"]
---

> [!story] The valley made of straight slopes
> Imagine a valley whose sides consist of straight pieces, steep at the top and flat at the bottom. To describe it completely you do not have to note a height for each point. The **bends** are enough: where they are, and the height of the floor.
>
> Many DP tables look like this if you draw them: `dp[x]` as a function of `x` is convex and made of straight pieces. The table has 10^9 columns, but perhaps only 10 bends. Slope trick means: store the bends in a heap and calculate with them.

### The picture: a heap of bends

> [!picture] Valley and heap
> Each bend changes the slope by 1. The floor of the valley begins at the topmost element of the heap.
>
> | In the landscape | In the program |
> |---|---|
> | the height at `x` | the best cost if the last value is at most `x` |
> | a bend | a number in the heap `breaks` |
> | the floor of the valley | the present answer `cost` |
> | the start of the floor | `breaks.top()` |
> | "add a new V-shaped valley" | `push(x)`, and repair |

![The function is fully described by its bends.](img/slope.svg)

### The idea in plain words

The task: change a sequence with as few unit steps as possible so that it never falls. Read the numbers one after another. If the new number is at least as large as the present floor, it costs nothing. If it is smaller, the largest earlier value and the new one must come together. That costs their difference. The heap tells which earlier value is the right partner.

### A tiny example by hand

The sequence 3 1 2:

{{trace: DP-10/slope.trace.md}}

For the 1, the top is 3: cost `3 − 1 = 2`. The 3 is replaced by a 1. The 2 is above the top and is free. The answer is 2.

> [!pause] Predict first
> And for 3 2 1?
>
> <details class="answer">
> <summary>Answer</summary>
>
> The 2 costs 1, the heap is 2, 2. The 1 costs `2 − 1 = 1`, the heap is 2, 1, 1. Total 2: for instance 2 2 2.
>
> </details>

### The precise version

Let `f_i(x)` be the smallest cost for the first `i` numbers if the last changed value is **at most** `x`. Then

`f_i(x) = min over y ≤ x of (f_(i−1)(y) + |y − a_i|)`.

`f_i` falls with slopes `−k, …, −2, −1` and is constant from some point on. The heap contains the places where the slope increases by 1. The largest one is the beginning of the floor.

For a new number `x`: push `x`. If the top `t` is larger than `x`, add `t − x` to the cost, remove `t` and push `x` once more.

{{code: DP-10/slope.teach.cpp region=solve}}

### Why it works

**Adding `|y − a|`.** This function has the slope −1 to the left of `a` and +1 to the right. In the sum, the slope changes by 2 at `a`: **two** bends at `a`. All slopes on the right rise by 1.

**The minimum over `y ≤ x`.** After adding, the last piece has the slope +1. The minimum over all smaller `y` cuts off this rising part and replaces it by a floor. So the largest bend is no longer one: remove it.

**So altogether:** push `a` twice, remove the largest. If `a` is the largest, one `a` remains: that is the first case in the program. Otherwise the old top `t` goes, and both `a` remain.

**The height of the floor.** If `a ≥ t`, the floor contains `a`, and the new part adds 0. If `a < t`, the lowest place of the sum lies between `a` and `t`. There the old slope is −1 or less, plus 1 from the new part. The height rises by exactly `t − a`: at the old floor `t`, the new part adds `t − a`, and going to the left gains nothing.

**In one breath.** Two bends in, the largest out, and the floor rises by the distance.

**Check on the tiny example.** 3 1 2 becomes, for instance, 1 1 2 or 2 2 2, with the cost 2 ✓.

### What it costs

`O(n log n)`. The values may be as large as they like, even real numbers. The usual table over all values in the input costs `O(n²)`.

### Example problem E1: never falling

> **Problem.** With how few unit steps can a sequence be changed so that it never falls?
>
> Limits in the local tests: `n ≤ 10`, values up to `10^9`.
>
> Example: a sorted sequence gives 0.

**From first reading to a plan.** "Smallest sum of absolute changes" and a condition between neighbours. The sum of absolute values is convex, the condition keeps it convex.

**Testing.** A table over all values that occur in the input. That is allowed: there is always a best solution that uses only given numbers.

{{code: DP-10/slope.contest.cpp region=snippet}}

### A longer run, with the changed sequence

5 2 4 3 6 1:

| number | heap afterwards | cost | top |
|:---:|---|:---:|:---:|
| 5 | 5 | 0 | 5 |
| 2 | 2, 2 | 3 | 2 |
| 4 | 4, 2, 2 | 3 | 4 |
| 3 | 3, 3, 2, 2 | 4 | 3 |
| 6 | 6, 3, 3, 2, 2 | 4 | 6 |
| 1 | 3, 3, 2, 2, 1, 1 | 9 | 3 |

**How do you find the sequence?** Note the top after each step: 5, 2, 4, 3, 6, 3. The last value is the last top. From the back to the front: `b_i = min(top_i, b_(i+1))`. That gives 2, 2, 3, 3, 3, 3. The cost: `3 + 0 + 1 + 0 + 3 + 2 = 9` ✓.

Why the minimum? The top is the smallest best place for the prefix. If it is above the next value, one must go down the slope, but no farther than necessary.

### What the function looks like

Take the prefix 3 1 of the first example, with the heap 1, 1 and the cost 2. So `f_2(x)` is 2 for all `x ≥ 1`, and to the left of 1 the slope is −2: `f_2(0) = 4`, `f_2(−1) = 6`. Check `f_2(0)` directly: both values must be at most 0, so the changes cost `3 + 1 = 4` ✓.

Now the 2 arrives. Adding `|x − 2|` gives: slope −3 to the left of 1, −1 between 1 and 2, +1 to the right of 2. At 1 the value is `2 + 1 = 3`, at 2 it is `2 + 0 = 2`. Cutting off the rising part leaves the floor 2 from `x = 2` on. The bends are 2, 1, 1: exactly the heap in the table ✓.

If you are unsure about a variation, do this for two or three numbers on paper: draw the function, add the new part, cut off, and read the bends. After that, the operations on the heap are no longer a mystery.

### Variations that can be reduced to this

- **Strictly increasing** whole numbers: `b_i < b_(i+1)` means `b_i − i ≤ b_(i+1) − (i + 1)`. So subtract the index first: `a_i − i`.
- **Never rising:** reverse the sequence, or change the signs.
- **Different weights:** if a step for `a_i` costs `w_i`, `a_i` is pushed `w_i` times more. Store pairs (place, number of bends).
- **Only upwards changes allowed:** raise each number to the maximum so far. No heap is needed.

> [!pause] Quick check
> What must be pushed for 4 4 4 if a **strictly** increasing sequence is wanted (indices 0, 1, 2)?
>
> <details class="answer">
> <summary>Answer</summary>
>
> 4, 3, 2. The costs are 1 and then 1: total 2, for instance 3 4 5.
>
> </details>

### Two heaps: valleys with two sides

In general, the function also rises again on the right. Then use two heaps: `L` for the bends on the left (largest on top) and `R` for those on the right (smallest on top). Between both tops lies the floor.

| Operation | What to do |
|---|---|
| add `|x − a|` | `a` left of the floor: push `a` twice into `L`, move the top of `L` to `R`; on the right the other way round; inside: `a` into both |
| add `max(0, x − a)` | push `a` into `L`, move its top to `R` |
| "the next value may be smaller too" (minimum over all larger ones) | clear `L` |
| "the next value may be larger too" | clear `R` |
| the next value may differ by up to `d` | move `L` by `−d` and `R` by `+d` |

For the last line, no heap is rebuilt: one number per heap stores by how much all of its entries are to be moved ("lazy").

**Example.** Pay for a wall whose neighbouring heights may differ by at most `d`: in each step, move both heaps, then add `|x − a_i|`. The answer is the height of the floor at the end.

### On trees

If the children's functions are **added** in a tree, their bends are joined. With small-to-large merging, this costs `O(n log² n)`; with mergeable heaps, `O(n log n)`. A well-known use: change the edge lengths in a tree as little as possible so that all leaves have the same distance from the root.

### Where the picture breaks

> [!picture] Where the valley differs
> The function is never stored, only its bends.
>
> | The picture suggests | What is true |
> |---|---|
> | one can read off the height anywhere | only the floor's height is known directly; others have to be calculated from the bends |
> | every DP function is a valley | only convex ones; a minimum of two valleys is usually not convex |
> | slopes change by any amount | here by 1 per entry; larger jumps are several equal entries |
> | the heap contains the new sequence | it contains bends; the sequence comes from the tops, read from the back |

### Mistakes and misconceptions

> [!watch] Pushing `x` only once
> With 3 1 2 0, the heap after the 1 must be 1, 1. With one 1 only, a later small number would find the wrong partner. For 3, 1, 0, 0: right is a cost of `2 + 1 + 1 = 4`.

> [!watch] Reading the top after changing it
> For 3 and then 1 the cost is `3 − 1 = 2`. If you first push 1, remove the 3 and push 1 again, the top is 1, and `t − x` is 0. Save `t` and add the cost **before** you touch the heap.

> [!watch] Reading the sequence from front to back
> The tops 5, 2, 4, 3, 6, 3 are not sorted. Only the minimum from behind makes a valid sequence.

> [!watch] A smallest-on-top heap
> The sequence is `1 5 3`. For the 3, the partner is the largest earlier value, 5, and the cost is 2. With the smallest on top, you compare with 1, see no problem, and answer 0. `priority_queue` has the largest element on top by default, so do not add `greater` here.

> [!watch] Applying it to squares
> For `(x − a)²`, the function has no bends but curves. Then the averages of blocks are the tool: neighbouring blocks in the wrong order are melted together (isotonic regression).

> [!watch] Forgetting that the minimum of two functions is not convex
> "Stand at 0 or at 4" gives `min(|x|, |x − 4|)`: it is 0 at 0, 2 at 2, and 0 again at 4. That is two valleys with a hill between them, and one heap cannot describe it. Sums, shifts and "best so far from the left" keep one valley. An "either-or" does not.

> [!watch] Costs in 32 bits
> With 200,000 numbers up to 10^9 the total can reach about 10^14. Each single step is small enough for an `int`, so only the sum overflows. Use `long long` for the total, and also for differences of numbers with mixed signs.

### Check yourself

**1. Compute by hand.** 2 1 2 1?

<details class="answer">
<summary>Answer</summary>

2: free. 1: cost 1, heap 1, 1. 2: free, heap 2, 1, 1. 1: cost 1. Total 2.

</details>

**2. Compute by hand.** The changed sequence for it?

<details class="answer">
<summary>Answer</summary>

The tops: 2, 1, 2, 1. From behind: 1, 1, 1, 1. Cost `1 + 0 + 1 + 0 = 2` ✓.

</details>

**3. Predict.** What does the heap look like after a sorted sequence?

<details class="answer">
<summary>Answer</summary>

It contains all the numbers, and the cost is 0. No value is ever smaller than the top, so nothing is replaced.

</details>

**4. True or false.** The number of heap entries is always the number of values read.

<details class="answer">
<summary>Answer</summary>

True. In each step either one is added, or one is removed and two are added.

</details>

**5. Find the bug.** A program for "strictly increasing" subtracts `i` from `a_i` and prints the tops unchanged as the sequence.

<details class="answer">
<summary>Answer</summary>

The index must be added again at the end: `b_i + i`.

</details>

**6. What changes if.** the first value is fixed and must not be changed?

<details class="answer">
<summary>Answer</summary>

Give it a very large weight, or treat it as a wall: all later values must be at least as large.

</details>

**7. Explain it back.** Why are two bends added but only one removed?

<details class="answer">
<summary>Answer</summary>

The absolute value changes the slope by 2, so it brings two bends. Cutting off the rising part takes away one of them.

</details>

### Change one thing

Changing `a_i` upwards costs 1 per step, downwards 3 per step. Predict what is pushed.

To the left of `a_i` the final value is smaller, so the slope is −3 there. To the right it is +1. Together the slope changes by 4 at `a_i`: push `a_i` four times. Afterwards there is one rising piece with the slope +1, as before. So remove the largest bend once, and if it is larger than `a_i`, add their distance to the cost.

### Quick recap

- A convex function made of straight pieces is stored by its bends.
- `|x − a|`: two bends; prefix minimum: remove the largest.
- The cost rises by `top − x` if the top is larger.
- Sequence: minimum of the tops from behind.
- Two heaps with a shift handle windows and rising sides.

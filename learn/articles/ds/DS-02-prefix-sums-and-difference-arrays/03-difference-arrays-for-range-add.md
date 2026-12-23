---
id: DS-02.03
title: "Difference arrays for range add"
level: L2
hard: false
prereqs: [DS-02.02]
cues: ["difference array", "range add", "range update", "add x to a range", "D[l] += x", "D[r+1] -= x", "many updates, read once", "offline updates", "sweep line", "events", "busiest moment", "overlapping intervals", "second-order difference", "add an arithmetic progression", "inverse of prefix sum", "coverage count"]
---

### Many small edits, one final read

A painter marks a long fence of 200,000 boards. She is given 200,000 instructions of the form "add `x` coats to every board from `l` to `r`". At the end she wants to know the coats on each board. Doing the instructions one by one means a loop over up to 200,000 boards each time, which is up to 4 · 10¹⁰ steps.

The trick is to be lazy and write down **where the level changes**, not the level itself. An instruction "add `x` to boards `l … r`" changes the level in only two places: it rises by `x` at board `l`, and falls back by `x` right after board `r`. Write those two numbers into a helper array, and move on. After all the instructions, one walk along the fence adds up the changes and gives every board's final level.

The helper array is a **difference array**. It is the exact reverse of a prefix-sum array: prefix sums turn "values" into "running totals", and a difference array turns "values" into "changes". Updating a range in `O(1)` and reading everything once in `O(n)` turns `n · m` work into `n + m`.

The method has one limit: it works when all updates come **before** the reads (or between a few reads). If you must read single values between updates, you need a Fenwick tree or a segment tree ([[DS-08]]).

> [!picture]
> **Everyday picture: flags planted along a trail.** A hiking trail is marked in cells. For every stretch that should be raised by `x`, the ranger plants an up-flag labelled `+x` at the first cell and a down-flag labelled `−x` right after the last cell. A walker then goes along the trail with a counter. Each time she passes a flag, she adds its label to the counter. The number on her counter, cell by cell, is the final level.
>
> | On the trail | In the program |
> |---|---|
> | a stretch to be raised by `x` | the update "add `x` to `a[l … r]`" |
> | the up-flag `+x` at the start | `D[l] += x` |
> | the down-flag `−x` right after the end | `D[r + 1] -= x` |
> | the walker's counter | the running sum of `D` |
> | the counter in a cell | the final value `a[i]` |
> | flags of overlapping stretches in one cell | their labels add up |

![Ten cells with flags +1 at cell 0, +4 at 2, +3 at 4, −4 at 6, −2 at 7, +2 at 8 and −3 at 9, and bars showing the final levels 1, 1, 5, 5, 8, 8, 4, 2, 4, 1. A note says one flag at the start of a stroke and one right after its end.](img/flags.svg)

### The idea in plain words

**The difference array.** For an array `a` of `n` values, let `D[0] = a[0]` and `D[i] = a[i] − a[i − 1]` for `i ≥ 1`. So `D[i]` is how much the level **changes** on entering cell `i`. Then the prefix sums of `D` give back `a`: `a[i] = D[0] + D[1] + … + D[i]`. The two operations are inverses of each other, like adding and subtracting.

**A range update touches two entries.** Adding `x` to `a[l], …, a[r]` raises each of those cells by `x`. In the changes, the level jumps up by `x` on entering `l`, stays unchanged inside the range, and jumps down by `x` on entering `r + 1`. All other changes stay as they were. So the update is

`D[l] += x` and `D[r + 1] -= x`.

Allocate `D` with `n + 1` slots, so that `r + 1 = n` has a place to write.

**Many updates.** Each update is two additions. Overlapping updates add up in the same slots. When all `m` updates are written, one prefix-sum pass gives the final array. The total cost is `O(n + m)`.

**Starting from a non-zero array.** If the board levels start from values `a`, first take `D[i] = a[i] − a[i − 1]`, then apply the updates, then take prefix sums. The result is the original levels plus all the updates.

**Counting open intervals.** An interval `[s, e]` that is "open" from `s` to `e` is a range update of `+1`. After all intervals, `a[t]` is the number of intervals open at time `t`. The busiest time is the maximum of `a`. This is how meeting rooms, overlapping segments and coverage problems are solved. If the time values are huge, put the flags into a list of events, sort them by position, and sweep.

**A second layer.** What if a stroke adds `1, 2, 3, …` along the range instead of a fixed `x`? Then the levels grow like a staircase, and the changes themselves form a range update. Use a second difference array on top of the first: plant the changes of the changes (a small pattern of three numbers), then take prefix sums twice. One layer handles constants, two layers handle steps, three layers handle squares.

### The precise version

A structure for many range additions:

{{code: DS-02/diff.cpp region=range-add}}

`add` writes two numbers. `result` takes the running sum of `D` and returns the final array.

Starting from a given array:

{{code: DS-02/diff.cpp region=from-array}}

The busiest moment among a set of intervals:

{{code: DS-02/diff.cpp region=busiest-moment}}

And the second layer, adding a ramp `1, 2, 3, …` over a range:

{{code: DS-02/diff.cpp region=step-of-steps}}

{{trace: DS-02/diff.trace.md}}

The first table applies four strokes to ten cells (add 4 on `[2, 5]`, add 3 on `[4, 8]`, add 1 on `[0, 9]`, add −2 on `[7, 7]`). The difference row `1 0 4 0 3 0 −4 −2 2 −3 −1` has only a few non-zero entries, and its running sum is `1 1 5 5 8 8 4 2 4 1`. The program compared the result with the slow double loop on 1,000 random cases. The second table shows the difference array of `5 5 9 9 9 2 4`, and the busiest-hour line says that at most 3 of the six meetings overlap. The last table shows the ramp: two strokes with ramps give `0 0 1 2 4 6 3 4 5 0`.

### Example 1 · Strokes on a fence

There are ten boards, all at level 0. The strokes are: add 4 on boards 2 to 5, add 3 on boards 4 to 8, add 1 on all boards 0 to 9, and add −2 on board 7.

Write the flags:

- add 4 on `[2, 5]`: `D[2] += 4`, `D[6] −= 4`
- add 3 on `[4, 8]`: `D[4] += 3`, `D[9] −= 3`
- add 1 on `[0, 9]`: `D[0] += 1`, `D[10] −= 1`
- add −2 on `[7, 7]`: `D[7] −= 2`, `D[8] += 2`

That gives `D = 1 0 4 0 3 0 −4 −2 2 −3 −1`. The running sum is `1 1 5 5 8 8 4 2 4 1`. Check board 4 by hand: the strokes covering it are 4, 3 and 1, total 8 ✓. Board 7: 3 + 1 − 2 = 2 ✓.

How long did this take? Four strokes cost eight additions, and one walk of ten steps gave all the levels. The slow way costs the length of each range: `4 + 5 + 10 + 1 = 20` steps here, but for long ranges the gap grows without limit. The slow way costs `O(n · m)` in total, and the flags cost `O(n + m)`.

The most common error is forgetting that `D` needs one spare slot: for a stroke ending at the last board `n − 1`, the down-flag goes to index `n`. Give `D` the size `n + 1`.

### Example 2 · How many meetings at once?

Meetings run from hour to hour: `(9, 11)`, `(10, 12)`, `(10, 10)`, `(11, 13)`, `(14, 15)`, `(12, 14)`. Each meeting occupies a room during every hour from its start to its end, inclusive. What is the largest number of rooms in use at the same hour?

Treat each meeting as "add 1 on `[start, end]`". Plant `+1` at the start hour and `−1` at `end + 1`. Walk through the hours with a running count. At hour 10 there are three meetings open (`(9, 11)`, `(10, 12)`, `(10, 10)`). At hour 11 there are three as well (`(9, 11)`, `(10, 12)`, `(11, 13)`). Nothing exceeds 3, so three rooms are enough.

Check the end convention. If a meeting `(10, 10)` lasts the single hour 10, the flags are `+1` at 10 and `−1` at 11, so it counts only at hour 10 ✓. If the meeting occupies the time **up to** `end` but not including it, plant the `−1` at `end` instead. Read the statement for which of the two applies.

For times as large as 10⁹, the array would be too big. Keep a list of events `(time, ±1)`, sort it, and sweep. Two events at the same time must be handled together, or in an order that matches the statement (ends before starts if an interval `[a, b)` is half-open and the next starts at `b`).

### Example 3 · Reading the changes of an array, and a ramp

Take the array `5 5 9 9 9 2 4`. Its difference array is `5 0 4 0 0 −7 2`: the level starts at 5, jumps by 4 on entering cell 2, drops by 7 on entering cell 5, and rises by 2 at cell 6. The difference array of a steady array has a lot of zeros. This is why the structure is useful for step-like data, and why a few updates leave it sparse.

A ramp: add `1, 2, 3, …` along a stroke, so that the first cell of the stroke gets +1, the next +2, and so on. Applying it to `[2, 5]` adds `1, 2, 3, 4` to cells 2 to 5. In the array of changes, the level rises by 1 at cell 2, by 1 more at each next cell, and then stops. That is a range update of `+1` on the changes. So the changes get their own difference array. The three numbers planted are `+1` at `l`, `−(r − l + 2)` at `r + 1`, and `+(r − l + 1)` at `r + 2`. Two running sums later, the levels appear. For the strokes on `[2, 5]` and `[4, 8]`, the final levels are `0 0 1 2 4 6 3 4 5 0`. At cell 4 the first ramp gives 3 and the second gives 1, total 4 ✓.

If a ramp starts at a different value, or steps by a different amount, adjust the three numbers by solving the same small equation: after the stroke ends, both layers must be back to zero.

> [!why]
> **Why two flags are enough.** The final array is the running sum of `D`. A range update changes `a[l … r]` by `x` and leaves the rest alone. Take the differences of that change: they are `+x` at `l`, `−x` at `r + 1`, and 0 elsewhere. Since "difference" and "running sum" undo each other, changing `D` in exactly those two places gives exactly that change in `a`. Several updates add their changes, and sums of changes commute, so the order of the updates does not matter. The updates can be read in any order and the answer is the same.

### What it costs

| Task | Time | Extra memory |
|---|---|---|
| one range add | `O(1)` | none |
| `m` range adds, then read all values | `O(n + m)` | `n + 1` numbers |
| the same with a loop per update | `O(n · m)` | `n` numbers |
| intervals on a huge time axis | `O(m log m)` (sort events) | `2m` events |
| a ramp update | `O(1)` | a second array |
| a single value read between updates | `O(n)` for a running sum | — |

The values in `D` can add up: with `m = 2 · 10⁵` strokes of up to `10⁶`, a cell may reach `2 · 10¹¹`. Use `long long`. Even the changes can pile up in one slot.

### Where the picture breaks

- **A trail walker reads flags once.** After the walk, the structure has done its work. If a program reads a single cell mid-way, it must walk from the start (`O(n)`) or use a tree.
- **Flags belong to stretches.** A stroke must be a contiguous range. Updates on arbitrary sets, such as every third cell, need many flags or a different method.
- **Flags sit between cells.** The down-flag goes after the last cell, not on it. This one-off shift is where most bugs live.
- **A trail is straight.** On a circle, a range that wraps around is two ranges.
- **Levels never overflow on paper.** A single cell can reach a large total, so use a wide type.

### Common mistakes

> [!watch]
> **Putting the down-flag at** `r` **instead of** `r + 1`. Symptom: the last cell of every stroke is missing the `x`. Cause: the range is inclusive. Fix: `D[r + 1] -= x`, and allocate `n + 1` slots.

> [!watch]
> **Reading single values from** `D`. Symptom: results that look like the changes, not the levels. Cause: forgetting the final prefix-sum pass. Fix: after all updates, take the running sum.

> [!watch]
> **A difference array of size** `n`. Symptom: a crash or garbage when a stroke ends at the last cell. Cause: `D[n]` is out of range. Fix: size `n + 1`, or skip the write when `r + 1 = n`.

> [!watch]
> **Using** `int` **for the levels.** Symptom: wrong totals with many strokes. Cause: overflow in a single cell. Fix: `long long`.

> [!watch]
> **Mixing 0-based and 1-based ends.** Symptom: all updates shifted by one cell. Cause: the statement uses 1-based ends and the array is 0-based. Fix: convert once, when reading.

> [!watch]
> **Handling equal-time events in the wrong order.** Symptom: the busiest count is one too high or too low. Cause: an end and a start at the same time in the wrong order. Fix: decide from the statement whether the interval is closed or half-open.

> [!watch]
> **Adding more strokes after the running sum.** Symptom: the first questions are right, later ones are wrong. Cause: the sums were written into the same array, so `D` now holds levels and no longer changes. Fix: write the levels into a second array. If updates and questions really alternate, use a Fenwick tree ([[DS-07.02]]).

### Check yourself

**Where does the extra amount stop?** Start with five zeroes at positions 1 through 5. Add 3 to positions 2 through 4 and subtract 1 from positions 4 through 5. Predict position 4 before building the whole array.

<details class="answer">
<summary>Show the reasoning</summary>

Both changes apply at 4, giving 2. Record +3 at 2 and −3 at 5. Record −1 at 4 and +1 at the spare position 6. Running totals through position 5 give 0, 3, 3, 2, −1. Cancelling the first update at 4 instead of 5 loses its final cell.

</details>

1. **Q1:** For `n = 6`, apply "add 5 on `[1, 3]`" and "add 2 on `[3, 5]`". Give `D` and the final array.

<details class="answer">
<summary>Show answer</summary>

The flags give `D = 0 5 0 2 −5 0 −2` with seven slots. The running sums are `0 5 5 7 2 2`. Cell 3 has `5 + 2 = 7`.

</details>

2. **Q2:** What is the difference array of `3 3 3 7 7 1`?

<details class="answer">
<summary>Show answer</summary>

`D = 3 0 0 4 0 −6`. The first entry is the first value, and every other entry is the change from the previous value.

</details>

3. **Q3:** Five intervals `[1, 4]`, `[2, 3]`, `[3, 6]`, `[5, 7]` and `[6, 6]` are given as inclusive hours. How many are open at the busiest hour?

<details class="answer">
<summary>Show answer</summary>

At hour 3 the intervals `[1, 4]`, `[2, 3]` and `[3, 6]` are open, which makes 3. Hour 6 has `[3, 6]`, `[5, 7]` and `[6, 6]`, also 3. No hour has more, so the answer is 3.

</details>

4. **Q4:** Why can the updates be applied in any order?

<details class="answer">
<summary>Show answer</summary>

Each update adds a fixed amount to some entries of `D`, and addition does not depend on order. The final array is the running sum of the combined `D`, so any order gives the same result.

</details>

5. **Q5:** A single stroke adds 7 on `[0, n − 1]`, the whole array. Which entries of `D` change?

<details class="answer">
<summary>Show answer</summary>

`D[0]` rises by 7 and `D[n]` falls by 7. The slot `D[n]` is the spare one, and it is never read in the running sum.

</details>

### Variants and extensions

- **Reading between updates.** If only a few reads are mixed with updates, process them in blocks: apply the flags, rebuild once, and read.
- **Setting instead of adding.** "Set the range to `x`" is not a difference update. It needs a different structure, such as a segment tree with lazy tags ([[DS-09]]).
- **Two dimensions.** A rectangle update plants four flags at the corners, and two running sums (along rows and then columns) read the grid ([[DS-05]]).
- **Counting coverage.** To find which cells are covered by no stroke, check where the running count is 0.
- **Combining with prefix counts.** After the strokes, build a prefix table over the result, so range sums of the final array cost `O(1)` ([[DS-02.01]]).
- **Higher layers.** Squares need three layers, in the same pattern.

### What to practise next

- **Drill 1:** by hand, apply three strokes to an array of 8 zeros with flags, and check by painting.
- **Drill 2:** write `RangeAdd`, and test it against the slow double loop on 1,000 random cases ([[CON-03.07]]).
- **Drill 3:** write `busiest` and compare it with a version that checks every hour against every interval.

### Quick recap

- A difference array stores the change at each cell: `D[i] = a[i] − a[i − 1]`.
- "Add `x` on `[l, r]`" is `D[l] += x` and `D[r + 1] −= x`: two writes.
- After all updates, a running sum gives the final array: `O(n + m)` in total.
- The array needs `n + 1` slots, and the values may need `long long`.
- Intervals on a timeline: `+1` at the start, `−1` after the end, and the busiest time is the maximum running count.
- A ramp needs a second layer of differences.
- It cannot read single values between updates without a pass; for that use a tree.

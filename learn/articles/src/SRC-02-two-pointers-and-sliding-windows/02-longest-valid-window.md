---
id: SRC-02.02
title: "Longest valid window"
level: L2
hard: false
prereqs: [SRC-02.01]
cues: ["sliding window", "longest valid window", "shortest valid window", "count windows", "at most k", "two pointers same direction", "amortised O(n)", "monotone condition", "shrink while bad", "shrink while good", "fixed size window", "window of k values", "max minus min", "at most k zeros", "sum at least S", "exactly k", "add on the right remove on the left"]
---

### Questions about stretches

A weather station records a value each day. The manager asks questions about **stretches of consecutive days**: what is the longest stretch with at most two rainy days? What is the shortest stretch whose rainfall totals at least 12 millimetres? How many stretches stay within a narrow temperature range? Each question has the same shape: look at stretches `[l, r]`, test a property, and report the longest, the shortest or the number of those that pass.

There are about `n²/2` stretches, and testing each one from scratch costs up to `n` more steps. With `n = 2 · 10⁵` that is hopeless. But there is a pattern. If the property is **monotone**, meaning that making a stretch shorter never turns a good stretch bad, then something remarkable happens: as the right end moves forward, the best left end never moves backward. So two pointers, both walking forward and never returning, see every stretch that matters, in `O(n)` steps in total.

This idea is called a **sliding window**, and it is the second shape of the two pointers method. In [[SRC-02.01]] the pointers closed in from both ends. Here both pointers walk the same way, like the two ends of a stretchy band that moves along the array.

> [!picture]
> **Everyday picture: a rubber band hooked over two pegs on a pegboard.** The pegs sit on a long board, and the band between them marks the window. The right peg moves one step forward each turn, which stretches the band over a new day. If the band now covers too much (too many bad days, too wide a spread), the left peg moves forward until the band is acceptable again. The pegs never move back, so each peg moves at most `n` times.
>
> | On the pegboard | In the program |
> |---|---|
> | the board's holes, in order | the array positions `0 … n − 1` |
> | the right peg | `r`, the right end of the window |
> | the left peg | `l`, the left end of the window |
> | the band between the pegs | the window `[l, r]` |
> | "the band is too stretched" | the window breaks the rule |
> | moving the left peg forward | `++l`, taking a value out of the window |
> | the longest band seen | `best = max(best, r − l + 1)` |

![Twelve days with values 1 1 0 1 1 1 0 0 1 1 0 1, where a zero is a bad day. A band is stretched from day 3 to day 9, a window of length 7 with exactly two zeros. The right end moves right each turn and the left end follows when there are too many zeros.](img/band.svg)

### The idea in plain words

**The setup.** Walk `r` from 0 to `n − 1`. For each `r`, keep a left end `l` so that the window `[l, r]` is as long as possible while still **good**. The loop looks like this:

1. Add `a[r]` to the window (update the counters, the sum or the set).
2. While the window is bad, remove `a[l]` and move `l` right.
3. Now `[l, r]` is the longest good window that ends at `r`. Use it.

**Why** `l` **never goes back.** Suppose the property is monotone: if a window is good, every smaller window inside it is good too (for example "at most `k` zeros", "largest minus smallest is at most `d`", or "sum at most `T`" with non-negative values). Let `L(r)` be the smallest left end for which `[L, r]` is good. Moving `r` to `r + 1` only adds a value, which can only make a window worse. So any window `[x, r + 1]` that is good has `[x, r]` inside it good too, which means `x ≥ L(r)`. So `L(r + 1) ≥ L(r)`. The left end only moves right. That is the whole reason the method is fast.

**Why the total cost is** `O(n)`. Each position enters the window once (when `r` reaches it) and leaves at most once (when `l` passes it). So the total number of add and remove operations is at most `2n`. This style of argument is called **amortised**: a single `while` loop may run many times in one turn, but over the whole sweep the loop body runs at most `n` times in total.

**Three questions, one skeleton.**

- *Longest good window:* shrink while the window is **bad**, and after each step record `r − l + 1`.
- *Count good windows:* the good windows that end at `r` are exactly `[l, r], [l + 1, r], …, [r, r]`, because any smaller window inside a good one is good. That is `r − l + 1` of them. Add that number each turn, using `long long`.
- *Shortest good window:* here the property goes the other way: adding values keeps it good (for example "sum at least `S`" with non-negative values). So shrink while the window is still **good**, and record the length at each step.

**Fixed-size windows.** If the length is fixed at `k`, the left end is always `r − k + 1`. Add `a[r]`, and once the window has `k` values, remove `a[r − k]`. Averages, sums and counts over every window of length `k` come out in one pass.

**What the window must be able to do.** The structure that tracks the window needs both **add** and **remove**. A running sum and a counter of zeros are trivial. The largest and smallest of a window need a `multiset` (`O(log n)` per operation), or a monotonic deque for `O(1)` ([[SRC-06]]). A counter that cannot be undone does not fit this method.

**When the method fails.** If the property is not monotone, shrinking from the left no longer finds the answer. A sum bounded by `T` with **negative** values is the classic trap: removing a negative value makes the sum larger, so the left end might have to move back. Use prefix sums and other tools there ([[DS-02]]).

**"Exactly k."** A condition such as "exactly `k` zeros" is not monotone. Count windows with **at most** `k` zeros and subtract those with at most `k − 1`. Each count is a sliding window.

### The precise version

The longest stretch with at most `k` zeros:

{{code: SRC-02/window.cpp region=longest-window}}

The shortest stretch with a total of at least `S`, for non-negative values:

{{code: SRC-02/window.cpp region=shortest-window}}

The longest calm stretch and the number of calm stretches, where *calm* means that the largest value minus the smallest is at most `d`:

{{code: SRC-02/window.cpp region=count-windows}}

And windows of fixed length `k`:

{{code: SRC-02/window.cpp region=fixed-window}}

{{trace: SRC-02/window.trace.md}}

The first table sweeps the twelve days `1 1 0 1 1 1 0 0 1 1 0 1` with at most two zeros. You can watch `l` stay at 0 until the third zero arrives at `r = 7`, jump to 3, and later jump to 7. The best length is 7. The second table shows the shortest stretch of rainfall `4 1 6 2 7 3 5` with total at least 12: the window grows through 4, 5 and 11, becomes good at 13, and the shrinking loop records lengths 4, 4 and 3. The third table counts calm stretches in `5 6 4 9 10 3 4 8` with `d = 3`, adding `r − l + 1` each turn, for 13 in all. The program compared every routine with double loops on 3,000 random arrays.

### Example 1 · The longest stretch with at most two bad days

The days are `1 1 0 1 1 1 0 0 1 1 0 1`, where a zero marks a bad day. The window may hold at most two zeros.

Walk `r` from the left. For `r = 0 … 6` the window starts at 0 and holds at most two zeros, so its length grows to 7 at `r = 6` (the zeros are at positions 2 and 6). At `r = 7` a third zero arrives. The window `[0, 7]` has three zeros, so remove from the left: `a[0] = 1`, `a[1] = 1`, `a[2] = 0` (zeros drop to 2). Now `l = 3` and the window `[3, 7]` has length 5. At `r = 8` and `r = 9` two ones arrive: lengths 6 and 7. At `r = 10` a zero arrives, so the window `[3, 10]` has three zeros, and `l` runs to 7, past the zero at position 6, giving `[7, 10]` of length 4. The best length seen is 7.

To check it by hand, list all stretches of length 8: each contains at least three zeros. So 7 is the longest ✓.

The costs are worth noticing. `l` moved from 0 to 3 to 7, and `r` moved 12 times. Together they made 12 + 7 = 19 moves for 12 days.

### Example 2 · The shortest stretch with enough rain

The rainfall is `4 1 6 2 7 3 5` and we want the shortest stretch with a total of at least 12.

Grow the window: after positions 0, 1, 2 the sum is 4, 5, 11, still short. At `r = 3` the sum is 13, good. Record the length 4 and remove the left value 4, giving 9 (bad). At `r = 4` the sum is 16, good, length 4 (positions 1 to 4). Remove the 1 to get 15, still good, length 3 (positions 2 to 4: `6 + 2 + 7 = 15`). Remove the 6 to get 9, bad. At `r = 5` the sum is 12, good, length 3. At `r = 6` the sum is 15, good, length 3. The shortest is 3.

Could a stretch of length 2 work? The best pair of neighbours is `2 + 7 = 9` or `7 + 3 = 10`, both below 12 ✓. If no stretch ever reaches the target, the code returns 0 (a total of 100 in the trace).

Notice the reversed direction: this time the loop shrinks while the window is **good**, because a smaller good window is the prize. The condition needs non-negative values: if a negative value could appear, adding it could turn a good window bad again, and the monotone argument breaks.

### Example 3 · Counting calm stretches

The readings are `5 6 4 9 10 3 4 8`. Call a stretch calm if the largest minus the smallest is at most 3. How long is the longest calm stretch, and how many calm stretches are there?

Keep the window in a `multiset`, so the largest and smallest are at both ends. Walk `r`:

- `r = 0, 1, 2` (values 5, 6, 4): the spread is at most 2, so the window grows to length 3. The counts added are 1, 2, 3.
- `r = 3` (value 9): the spread of `5 6 4 9` is 5, too wide. Drop 5, then 6, then 4, leaving `9`. Add 1.
- `r = 4` (value 10): `9 10` is calm, length 2. Add 2.
- `r = 5` (value 3): drop 9 and 10, leaving `3`. Add 1.
- `r = 6` (value 4): `3 4`, length 2. Add 2.
- `r = 7` (value 8): `3 4 8` spreads 5, drop 3, then `4 8` spreads 4, drop 4, leaving `8`. Add 1.

The longest is 3, and the number of calm stretches is `1 + 2 + 3 + 1 + 2 + 1 + 2 + 1 = 13`. The number comes from the rule that every calm window ending at `r` is `[x, r]` for `x` from `l` to `r`. Check one case: the calm stretches ending at `r = 2` are `4`, `6 4` and `5 6 4`, three of them ✓.

The number of stretches can reach `n(n + 1)/2`, around `2 · 10¹⁰`, so the count is a `long long`. The multiset costs `O(log n)` per operation, so this version is `O(n log n)`. A monotonic deque brings it back to `O(n)` ([[SRC-06]]).

> [!why]
> **Why the single sweep sees every window that matters.** Suppose some good window `[x, r]` exists, and the sweep, when it reaches `r`, holds `[l, r]` with `l > x`. Then at some earlier `r' ≤ r` the loop removed position `x`, which means `[x, r']` was bad. But `[x, r']` lies inside `[x, r]`, and a good window has only good windows inside it. That is a contradiction. So `l ≤ x` whenever `[x, r]` is good, and the window `[l, r]` is at least as long as `[x, r]`. Counting the windows ending at `r` as `r − l + 1` is exact for the same reason: every start from `l` to `r` is good, and no start before `l` is.

### What it costs

| Task | Time | Extra memory |
|---|---|---|
| longest, shortest or count with a counter or a sum | `O(n)` | `O(1)` |
| window with largest and smallest, using a `multiset` | `O(n log n)` | `O(n)` |
| the same with a monotonic deque | `O(n)` | `O(n)` |
| fixed length `k` | `O(n)` | `O(1)` |
| every stretch tested from scratch | `O(n³)` | `O(1)` |
| every stretch with prefix sums | `O(n²)` | `O(n)` |

The loop makes at most `2n` window updates, so the constant is small. The count of windows needs `long long`, and sums of large values need it too.

### Where the picture breaks

- **A band can be loosened but not tightened from the right.** The right peg only adds. If removing a value from the left made the window **worse**, as a negative number does for a sum bound, the idea fails.
- **The pegs do not look back.** Questions about "exactly `k`" or about conditions that flip between good and bad as the window changes are not monotone, so the pegs cannot settle.
- **The band holds only what is under it.** The state must support **removal**. A running sum does; a running maximum does not, unless it is a `multiset` or a deque.
- **A board is straight.** On a circular array, double the array and look at windows of length at most `n`.
- **One band at a time.** Problems with two independent windows, such as two arrays, need two pairs of pegs ([[SRC-02.03]]).

### Common mistakes

> [!watch]
> **Using** `if` **instead of** `while` **for shrinking.** Symptom: windows that stay bad. Cause: one removal may not be enough to repair the window. Fix: `while (bad) remove(l++)`.

> [!watch]
> **Shrinking the wrong way for "shortest".** Symptom: the answer is always the whole array or a too-long window. Cause: shrinking while bad, when the property flips the other way. Fix: for "shortest good", shrink while the window is still good and record before each removal.

> [!watch]
> **Using it with negative values and a sum bound.** Symptom: wrong answers on mixed signs. Cause: removing a negative value raises the sum, which breaks the monotone argument. Fix: use prefix sums with sorted data or a data structure ([[DS-02]]).

> [!watch]
> **Counting windows with** `int`. Symptom: a negative or wrong total on big inputs. Cause: the count reaches `2 · 10¹⁰`. Fix: `long long count`, adding `r − l + 1` as a `long long`.

> [!watch]
> **Updating the answer before the window is repaired.** Symptom: an answer that is too long. Cause: recording `r − l + 1` before the `while` loop. Fix: shrink first, then record.

> [!watch]
> **Erasing a value from a** `multiset` **by value.** Symptom: several equal values disappear at once. Cause: `erase(value)` removes every copy. Fix: erase one copy with `erase(window.find(value))`.

> [!watch]
> **Counting values that have left the window.** Symptom: "at most two different values" gives windows that are too short. Cause: after the last 1 has left, the map still holds the key 1 with the count 0, and `size()` counts it. Fix: erase the key when its count reaches 0, or keep a separate counter.

### Check yourself

**Why does a negative number break the window?** Find the longest range of sum at most 3 in [5, −2]. A window discards the 5 as soon as the sum exceeds 3. What answer can it no longer find?

<details class="answer">
<summary>Show the reasoning</summary>

The whole pair sums to 3 and has length two. The scan can now find only the last element. Discarding a start was safe for nonnegative entries because extending a range could never lower its sum. Here the next value rescues the abandoned start.

</details>

1. **Q1:** The days are `1 0 1 1 0 0 1` and at most one zero is allowed. What is the longest window?

<details class="answer">
<summary>Show answer</summary>

The window `1 0 1 1` (positions 0 to 3) has one zero and length 4. Any window of length 5 holds at least two zeros, so no longer window works. The answer is 4.

</details>

2. **Q2:** The values `2 3 1 2 4 3` need a stretch with sum at least 7. What is the shortest?

<details class="answer">
<summary>Show answer</summary>

`4 3` at the end sums to 7, so the length is 2. No single value reaches 7, so 2 is the shortest.

</details>

3. **Q3:** Why does the count of good windows ending at `r` equal `r − l + 1`?

<details class="answer">
<summary>Show answer</summary>

`[l, r]` is good and has all the shorter windows ending at `r` inside it, so every start from `l` to `r` is good. No start before `l` is good, because the sweep removed it for being bad.

</details>

4. **Q4:** A stretch with **exactly** two zeros is wanted. How do you count such stretches with sliding windows?

<details class="answer">
<summary>Show answer</summary>

Count the stretches with at most two zeros and subtract the stretches with at most one zero. Each count is one sliding-window sweep.

</details>

5. **Q5:** Why can a sum bound with negative values break the method?

<details class="answer">
<summary>Show answer</summary>

Removing a negative value from the left makes the sum larger, so a window that was good can become bad when `l` moves right, and the best left end for the next `r` could lie before the current `l`. The left end no longer moves in one direction.

</details>

### Variants and extensions

- **At most** `k` **distinct values.** Keep a counter per value and the number of values with a non-zero count ([[DS-01.01]]).
- **Largest and smallest in a window.** A `multiset` is `O(log n)` per step, a monotonic deque is `O(1)` ([[SRC-06]]).
- **Circular arrays.** Duplicate the array and use windows of length at most `n`.
- **Sums over windows with negatives.** Use prefix sums and a sorted structure, or a different method ([[DS-02]]).
- **Binary search on the window length.** If longer windows are always harder, test one length with a fixed window in `O(n)` and binary search over lengths ([[SRC-03]]).
- **Two arrays.** Move two pairs of pegs, one in each array ([[SRC-02.03]]).

### What to practise next

- **Drill 1:** by hand, run the longest-window sweep on `0 1 1 0 0 1 1 1 0 1` with at most one zero, and write `l` and `r` at each step.
- **Drill 2:** write the shortest-window routine and test it against a double loop on 1,000 random arrays of non-negative values ([[CON-03.07]]).
- **Drill 3:** write the calm-stretch counter with a `multiset`, and test the count against `n(n + 1)/2` when `d` is huge.

### Quick recap

- For non-negative values, removing an item cannot increase the sum. This is what lets the left index move in one direction.
- For a sum **at most** `S ≥ 0`, add `a[r]`, shrink while over the limit, then record `r − l + 1`.
- To count those windows, add `r − l + 1` to a `long long` total. Every shorter suffix also fits.
- For the shortest window with sum **at least** `S > 0`, record the length **before** each removal while the sum still qualifies.
- Each position enters once and leaves at most once. The sweep takes `O(n)` time.
- The window state needs add and remove: sums and counters are easy, extremes need a `multiset` or a deque.
- Negative values with a sum bound, and "exactly `k`" conditions, are not monotone; rewrite them or use other tools.

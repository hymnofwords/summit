---
id: SRC-06.04
title: "The monotone-pointer proof"
level: L3
hard: false
prereqs: [SRC-06.03]
cues: ["monotone pointer proof", "why two pointers works", "when two pointers fails", "left end never moves left", "closed under shrinking proof", "amortised linear time", "total pointer moves at most 2n", "negative numbers break two pointers", "window maximum and minimum", "two deques", "multiset window", "longest window with range at most d", "checklist for two pointers", "hereditary property", "exchange argument for windows"]
---

> [!story] The greenhouse
> Karim checks the temperature in his greenhouse every hour. The plants are happy over a stretch of hours when the **highest and lowest readings differ by at most 3 degrees**. One week gave him the readings 4, 2, 5, 3, 8, 6 and 7. He asks: what is the longest happy stretch? He looks at the first hours: 4, 2, 5, 3 differ by 3, so that is fine. Then comes an 8. The stretch is now too wide, and he must give up some old hours. His friend says: "Give up the oldest ones first, and never look back at an hour you have given up." Karim asks the question that this article answers: **is it safe to never look back?**

The earlier articles used the two-pointer loop, and each time the answer was "yes, because the rule is closed under shrinking or growing". Here we **prove** it, find out exactly where the proof stops working, and then use it on a harder window state: the maximum and the minimum of the window.

### The picture: a ratchet

> [!picture] A ratchet that only clicks forward
> Think of a ratchet wrench. The handle can swing as far as you like, but the little pawl inside lets the gear turn only one way. Each time the gear clicks forward it cannot click back. The left end of the window is the gear, and the right end is the handle: as the handle sweeps forward, the gear clicks forward when it has to, and never returns.
>
> | On the ratchet | In a program |
> |---|---|
> | the handle swinging forward | the right end `r` growing |
> | a click of the gear | one move of the left end `l` |
> | the pawl that blocks backward turns | the fact that `l` never needs to move left |
> | the gear's position after each swing | `L(r)`, the smallest good left end for `r` |
> | "the gear's position only goes up" | `L(r) <= L(r + 1)` |
> | a total number of clicks | at most `n` moves of `l` |
> | a ratchet whose pawl is broken | a rule that is not closed under shrinking: `l` might have to go back |

![A staircase chart. The horizontal axis is the right end r from 0 to 10, and the vertical axis is the smallest good left end. The bars climb in steps and never go down.](img/staircase.svg)

The chart shows `L(r)` for one example. Each step up is a click of the left pointer. There are never more than `n` clicks in all, because the staircase starts at 0 and ends at no more than `n`, and it never goes down.

### The idea in plain words

**The statement we want to prove.** Let a rule about windows be **closed under shrinking**: if `[x, y]` is good, then every `[x', y']` with `x <= x' <= y' <= y` is good. Let `L(r)` be the smallest `l` for which `[l, r]` is good (the empty window `[r + 1, r]` is always good). Then:

> `L(0) <= L(1) <= L(2) <= ...`

**Why it is true, in a sentence.** The best left end for `r + 1` cannot be to the left of the best one for `r`, because a good window ending at `r + 1` contains a good window ending at `r`.

The right pointer makes `n` moves and the left pointer makes at most `n`. A single round can be expensive, but the total is bounded by `2n` moves. This is an **amortised** bound. With constant-time updates and tests the whole sweep takes `O(n)`. With logarithmic updates and constant-time tests it takes `O(n log n)`.

**A checklist before you use two pointers.** Ask three questions about the rule:

1. **Which direction preserves a good window?** For longest windows and counting, look for a good window with a bad subwindow. That would disprove closure under shrinking. For shortest windows, look for a good window that becomes bad when extended. That would disprove closure under growing. For instance, with non-negative values, `[2, 3]` reaches a target sum of 5 even though `[2]` does not. This is fine for the shortest-window loop.
2. **Can the state be updated in** `O(1)` **(or** `O(log n)`**) when an element joins on the right and when one leaves on the left?** For sums and counters, yes. For "the maximum", "the minimum" or "the median", you need a helper structure.
3. **Can you test the rule from the state?** The rule must be answerable without scanning the window.

If all three answers are yes, the loop of [[SRC-06.01]] to [[SRC-06.03]] works.

### A tiny example by hand

The greenhouse readings `4 2 5 3 8 6 7` with `D = 3`:

{{trace: SRC-06/range.trace.md}}

The rule "the highest minus the lowest is at most `D`" is closed under shrinking: take any part of a stretch, and its highest value is not higher and its lowest is not lower, so the gap is not larger. The loop walks `r` from 0 to 6.

- At `r = 3` the window `[4 2 5 3]` has highest 5 and lowest 2. The gap is 3. Fine, length 4.
- At `r = 4` the 8 arrives. The gap is now 6. The left end moves right four times, one hour at a time, until only the 8 is left. Each time the gap is checked again; after `l = 1`, 2, 3 it is still 6, 5, 5 (all above 3).
- At `r = 5` the window `[8 6]` has gap 2. At `r = 6` the window `[8 6 7]` has gap 2.

The longest window is 4. The jump of the left end at `r = 4` is allowed to be large: that is the amortised idea. The four moves are paid for once, and the pointer is not going to walk over those hours again.

The two columns of numbers called "max-deque" and "min-deque" are the new part, and we come to them in a moment.

### The precise version

**Lemma (monotone left end).** If the rule is closed under shrinking, then `L(r) <= L(r + 1)` for every `r`.

*Proof.* Let `l' = L(r + 1)`. If `l' = r + 2`, the window `[l', r + 1]` is empty and `L(r) <= r + 1 < l'`, so there is nothing to prove. Otherwise `[l', r + 1]` is a good, non-empty window, and `l' <= r + 1`. The window `[l', r]` is inside it, so it is good (closed under shrinking), and it may be empty. So `l'` is a good left end for `r`, which gives `L(r) <= l'`. ∎

**Lemma (the loop finds** `L(r)`**).** At the start of round `r + 1`, the pointer is at `L(r)`; during the round it moves to the first `l >= L(r)` for which `[l, r + 1]` is good, and by the first lemma this `l` is `L(r + 1)`.

*Proof.* No left end below `L(r)` can be good for `r + 1`, because `L(r + 1) >= L(r)`. Among the left ends from `L(r)` on, the loop tries them in order and stops at the first good one, which is the smallest. ∎

**Lemma (cost).** The loop makes at most `2n` pointer moves.

*Proof.* The pointer `r` makes `n` moves. The pointer `l` only increases, starts at 0, and never exceeds `n` (at worst the window is empty and `l = r + 1 <= n`). So it makes at most `n` moves. ∎

The snippet below is the same sweep with a counter for each move. It is the loop whose cost the third lemma bounds.

{{code: SRC-06/snippets.cpp region=count-moves}}

**Growing rules and shortest windows.** Let `R(r)` be the largest start of a good nonempty window ending at `r`, or `-1` if none exists. Any good window stays good when extended to the right, so `R(r + 1) >= R(r)`. Record a candidate before removing its leftmost element. Stop at the first bad window or when the window is empty. Starts discarded in earlier rounds already gave shorter windows, so skipping them cannot lose the overall minimum.

### Why it works

**In one breath.** Shrinking preserves good windows in the longest-window loop. Growing preserves them in the shortest-window loop. In each case the boundary moves only to the right, so the number of pointer moves is linear.

**The full argument** is the three lemmas above. We add two checks that explain why the conditions in the checklist matter.

*What the closure condition buys.* The first lemma used it in one place: "`[l', r]` is inside `[l', r + 1]`, so it is good". Without the condition this step fails, and `L` may go **down**. Then the loop has already passed the best left end and cannot go back.

*What the data structure for the state must do.* The proof says nothing about how the state is updated. If `drop` costs `O(log n)`, the sweep costs `O(n log n)`. If `drop` needs to scan the window, the sweep may be quadratic again. The proof of linear time counts **moves**; the total time is the number of moves times the cost of each.

**Where it fails: negative numbers.** Take the rule "the sum is at most `S`" on arrays that can hold negative numbers. A good window can have a bad part: in `3 -2 -2` with `S = 2`, the whole array has sum -1 and is good, but its first element `3` alone is bad. The rule is not closed under shrinking, and the lemma fails. The sweep drops the 3 as soon as it sees it, and never looks at the whole array again. The program below finds the smallest array (with values from -2 to 3, in a search of arrays up to length 5) where the **shortest** loop fails for "sum at least 3".

{{trace: SRC-06/negative.trace.md}}

How often does this happen? The next program runs the shortest loop on 20,000 random arrays for each of three ranges of values, and compares with the check of every segment.

{{code: SRC-06/negatives.run.md}}

With non-negative values the loop was always right. With a smallest value of -1 it was wrong in about one array in 27, and with -3 in about one in eight. The failures are not rare, and a program that passes the samples may still fail the real tests. For negative values the usual tools are prefix sums with a data structure, not two pointers (see [[DS-02]]).

### What it costs

The number of moves is at most `2n`. The cost per move depends on the state:

| State | Add | Drop | Total |
|---|---|---|---|
| a sum or a product | `O(1)` | `O(1)` | `O(n)` |
| a table of counts and a counter | `O(1)` | `O(1)` | `O(n)` |
| the maximum and minimum (two deques) | `O(1)` amortised | `O(1)` amortised | `O(n)` |
| the maximum and minimum (a `multiset`) | `O(log n)` | `O(log n)` | `O(n log n)` |

### Example problem E1: the calm stretch

> **Problem.** You are given `n` integers `a_1, ..., a_n` and an integer `D >= 0`. Print the length of the longest contiguous segment in which the largest value minus the smallest value is at most `D`.
>
> Limits: `1 <= n <= 2 · 10^5`, `0 <= a_i <= 10^9`, `0 <= D <= 10^9`.
>
> Sample input: `7 3` and `4 2 5 3 8 6 7`. Sample output: `4`.

**Plan.**
1. **Closed which way?** A part of a stretch has a highest value that is not higher and a lowest value that is not lower, so the gap does not grow. Closed under shrinking: the longest loop.
2. **State.** The maximum and the minimum of the window, with elements joining on the right and leaving on the left. A single number cannot do this, because when the maximum leaves we need the next one.
3. **Two deques.** `maxQ` holds indices whose values fall from front to back. When `a[r]` joins, pop from the back every index whose value is at most `a[r]`: those values are older and not bigger, so they can never again be the maximum while `a[r]` is in the window, and `a[r]` stays at least as long as they do. Then push `r`. The front is always the index of the maximum. `minQ` is the mirror.
4. **Dropping.** When `l` moves past the index at the front, pop it from the front.
5. **Loop.** After adding `a[r]`, while the front values differ by more than `D`, move `l` and pop expired fronts. Then update `best`.

{{code: SRC-06/range.teach.cpp region=solve}}

On the sample the answer is 4, as in the trace.

The program was compared with a brute-force program that, for each left end, extends the segment while tracking the two extremes and stops when the gap exceeds `D`. The 1,000 random inputs have 1 to 14 numbers in three kinds: values up to 5, values up to 40 and values up to `10^9`, with `D` from 0 up to the same size. The hand-made inputs include a single number with `D = 0`, equal numbers, an increasing row with `D = 0` (the answer is 1), alternating 0 and `10^9` with `D = 10^9` (the whole row), a row where the happy stretch is in the middle, a decreasing row with `D` larger than the gap, and an alternating pair of values with `D = 1`.

**Cost.** Every index enters each deque once and leaves it at most once, so the deque work is `O(n)` in total, even though one round may pop many indices. The total is `O(n)` time and `O(n)` memory.

**Contest version.** A `std::multiset` holds the window: its smallest and largest element are at `begin()` and `rbegin()`. Adding is `insert`; dropping is `erase(find(value))`, which removes **one** copy. It costs `O(n log n)` and is shorter to write. It passed the same tests.

{{code: SRC-06/range.contest.cpp region=snippet}}

### Where the picture breaks

- **A ratchet is built to be one-way.** Our pointer is one-way only because a theorem says so, and the theorem needs the rule to be closed under shrinking. A ratchet works whatever the job; a pointer does not.
- **A ratchet does not care what it turns.** The window needs a state, and the state needs updates that are fast. The picture shows the clicks but not the cost of keeping the maximum.
- **A ratchet's handle swings back for free.** In a window, if the right end could move back as well, the amortised argument would fail. Both pointers must be one-way.
- **A ratchet has a fixed pitch.** Our "clicks" can be large: one round may move the left pointer over many hours. The bound holds for the total, not for a single round.

### Mistakes and misconceptions

> [!watch] Using two pointers without checking the closure
> This is the main mistake. A sample may pass by luck, and the failures are rare enough to hide in the real tests. Look for a counter-example: a good window with a bad part, or a bad window with a good part, depending on the direction you need.

> [!watch] Believing "the loop has an inner loop, so it is quadratic"
> The `while` inside the `for` does not make the algorithm quadratic. Count the total moves of each pointer, not the moves in a round. The bound is `2n`.

> [!watch] Forgetting to expire the front of a deque
> When `l` moves past an index, that index must leave the front of both deques. If you forget, the program keeps reading a maximum that is no longer in the window. On `9 1 1` with `D = 0` the old 9 stays at the front, the gap never shrinks, and the loop pushes `l` past the end of the array.

> [!watch] Popping with the wrong comparison
> For the maximum deque, pop while the back value is **at most** the new one (or strictly less, if you prefer; both work as long as you expire the front by index, not by value). Popping while the back is greater loses the maximum.

> [!watch] Treating negative numbers like positive ones
> A rule about a sum does not behave the same way once negative numbers are allowed. For range rules like the gap between the maximum and the minimum, negative values are harmless, because the rule only compares values. For sums, products with zeros or negatives, and similar rules, check again.

> [!watch] Erasing by value from a `multiset`
> `window.erase(x)` removes **all** copies of `x`. To remove one copy, use `window.erase(window.find(x))`. This is a classic way to get wrong answers on inputs with repeated values.

> [!watch] Assuming the best window ends where the loop leaves `l`
> The loop leaves `l` at the left end of the longest good window **ending at** `r`. The best window overall is the best of these, over all `r`. Keep `best`, not the last window.

### Check yourself

**1. Predict.**
In the greenhouse trace, at the end of round `r = 4` what is the window, and why did `l` move four steps?

<details class="answer">
<summary>Show answer</summary>

The window is `[8]` with gap 0. The 8 arrived and made the gap 6, which is above 3. The left end moved one step at a time: the windows `[2 5 3 8]`, `[5 3 8]` and `[3 8]` have gaps 6, 5 and 5, all too wide. Only `[8]` has gap 0, so `l` stopped at position 4.

</details>

**2. Find the bug.**
A program forgets to pop expired indices from the front of the deques. What happens on `9 1 1` with `D = 0`?

<details class="answer">
<summary>Show answer</summary>

At `r = 1` the gap is `9 - 1 = 8`. The loop moves `l` to 1, but the max-deque still has index 0 at its front, so it still reads 9 as the maximum and the gap stays 8. The loop keeps moving `l` right, past `r`, and reads outside the array. The fix is to pop the front when its index is below `l`.

</details>

**3. A sum with negative numbers.**
For the array `3 -2 -2` and the rule "the sum is at most 2", what does the longest loop give, and what is the true answer?

<details class="answer">
<summary>Show answer</summary>

The loop adds 3 (sum 3, too big), drops it (window empty). Then it adds -2 (length 1) and -2 (length 2). It reports 2. The true answer is 3: the whole array has sum -1. The rule is not closed under shrinking, because the whole array is good but its first element alone is bad. The lemma fails, and the left end had to go back.

</details>

**4. Which rules are closed?**
For non-negative numbers, say for each rule whether it is closed under shrinking, under growing, or neither: (a) "the maximum is at most 10"; (b) "the window contains a 7"; (c) "the sum is even".

<details class="answer">
<summary>Show answer</summary>

(a) closed under shrinking: a part has a maximum that is not larger. (b) closed under growing: a bigger window still contains the 7. (c) neither. `[1 1]` has an even sum but its part `[1]` does not, so it is not closed under shrinking. `[2]` has an even sum but the bigger `[2 1]` does not, so it is not closed under growing. Two pointers does not apply directly.

</details>

**5. Counting the work.**
Why is the deque-based sweep `O(n)` although a single round may pop many indices?

<details class="answer">
<summary>Show answer</summary>

Each index is pushed once into each deque and popped at most once from each deque (from the back by a newer element, or from the front when it expires). So the pops over the whole run are at most `n` per deque. The work of one round can be large, but the total over all rounds is at most about `2n` pushes and pops per deque, plus the `2n` pointer moves.

</details>

**6. Deque or multiset?**
When would you choose the `multiset` version of E1?

<details class="answer">
<summary>Show answer</summary>

When `n` is moderate (up to a few hundred thousand), when you want less code, or when the state needs more than the extremes (for example the median, or the second largest value). The multiset costs `O(n log n)`, which is fine for `n = 2 · 10^5`. Use the deques when the limit is tight or you want the clean `O(n)`.

</details>

### Variants and extensions

- **Counting calm stretches.** Add `r - l + 1` in each round, as in [[SRC-06.01]]. The deque state does not change.
- **A different range rule.** "The largest is at most twice the smallest" is also closed under shrinking and uses the same two deques; only the test changes.
- **Sliding window extremes of a fixed length.** One deque, with the same expiry rule. A fuller treatment, with the proof, is in [[DS-12.03]].
- **Rules with the median or a k-th smallest value.** Two heaps or an ordered structure; the pointer logic is the same, the state costs `O(log n)`.
- **Rules that are not closed.** Prefix sums with a map or a sorted structure ([[DS-02]]), or binary search on the answer ([[SRC-05.01]]) when the question has a yes/no shape.
- **Both ends moving right is not the only option.** For some problems, one pointer moves right and the other moves left from the far end; that shape needs a sorted array ([[SRC-02.01]]).

### What to practise next

- **Drill 1:** write a checker that, for a rule given as a function on windows, tests whether it is closed under shrinking on all windows of 50 random small arrays.
- **Drill 2:** change E1 to count the calm stretches, and compare with a double loop.
- **Drill 3:** find a rule that is closed under growing but where the state is awkward to update. How would you maintain it?

### Quick recap

- Two pointers works when the rule is **closed under shrinking** (longest, count) or **closed under growing** (shortest).
- Then the best left end for each right end never moves left: a good window ending at `r + 1` contains a good window ending at `r`.
- A pointer that only moves right makes at most `n` moves, so both pointers together make at most `2n`: **amortised** linear time.
- The total time is the number of moves times the cost of updating the state.
- For the maximum and minimum of the window, use two monotone deques (`O(n)`) or a `multiset` (`O(n log n)`).
- Negative numbers break sum rules. Always look for a counter-example before you trust the loop.
- Check the rule first, then write the loop.

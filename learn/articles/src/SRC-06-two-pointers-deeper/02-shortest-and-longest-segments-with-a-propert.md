---
id: SRC-06.02
title: "Shortest and longest segments with a property"
level: L3
hard: false
prereqs: [SRC-06.01]
cues: ["shortest segment with a property", "longest segment with a property", "shortest subarray with sum at least s", "minimum length window", "maximum length window", "closed under growing", "closed under shrinking", "record then shrink", "shrink while bad", "shrink while good", "stretch and squeeze", "window that never shrinks", "at most k zeros", "sentinel for no answer", "two pointers shortest"]
---

> [!story] The rain gauge
> Tomas grows tomatoes and needs at least **8 millimetres of rain** over some run of neighbouring days, or the plants will not set fruit. His notebook has the daily rainfall for a week: 4, 1, 1, 3, 2, 5 and 1. He wants the **shortest** run of days that gives him enough, because a shorter run means an earlier harvest. A different neighbour, Rosa, has the opposite worry: too much rain rots her plants, and she wants the **longest** run of days with a total of at most 8.

Tomas and Rosa ask almost the same question about the same row of numbers. One wants the shortest good run, the other the longest. The method is the same for both, with one small change in the middle of the loop, and the change depends on one thing: which way the rule is closed. [[SRC-06.01]] counted good segments when the rule survives **shrinking**. Here we meet the other direction, rules that survive **growing**, and we find single best segments instead of counting.

### The picture: a concertina

> [!picture] A concertina with a hand on each end
> Hold a concertina with one hand on each end. To make it longer, pull the **right** hand out. To make it shorter, push the **left** hand in. The right hand only ever pulls out; the left hand only ever pushes in. You look at the length after every move and remember the best one.
>
> | At the concertina | In a program |
> |---|---|
> | the right hand pulling out | the right pointer `r` moving forward: the window grows by one element |
> | the left hand pushing in | the left pointer `l` moving forward: the window loses its oldest element |
> | the length between the hands | the window length `r - l + 1` |
> | "enough rain" | the property that makes a window **good** (sum at least 8) |
> | pulling out until it is enough | adding `a[r]` until the window becomes good |
> | pushing in as far as it is still enough | dropping `a[l]` while the window stays good |
> | remembering the shortest length seen | `best = min(best, r - l + 1)` |

![Seven days of rain: 4, 1, 1, 3, 2, 5, 1. Three rows show the window at three moments. In the first row the window covers days 0 to 3 with a total of 9. In the second row it covers days 3 to 5 with a total of 10. In the third row it covers days 4 to 6 with a total of 8. The shortest length seen is 3.](img/concertina.svg)

Here is the sweep for Tomas's week, printed line by line.

{{trace: SRC-06/shortest.trace.md}}

Notice the rows with several "enough" notes. At `r = 5` the window is so full of rain that the left hand can push in three times and the window is still enough after the first two.

### The idea in plain words

**Two kinds of rule.** Take a rule about windows and ask: *if a window is good, what happens to the windows around it?*

- **Closed under shrinking:** every window **inside** a good window is good. Examples: "the sum is at most 8" (non-negative numbers), "at most 2 zeros", "the product is below `K`". For such rules, longer is harder. We want the **longest** good window, or we want to **count** them.
- **Closed under growing:** every window that **contains** a good window is good. Examples: "the sum is at least 8" (non-negative numbers), "contains at least one zero", "contains every letter of a set". For such rules, longer is easier. We want the **shortest** good window.

**Longest, when the rule is closed under shrinking.** This is the loop from [[SRC-06.01]] with a different last line. Add `a[r]`. While the window is bad, drop from the left. Now `[l, r]` is the longest good window ending at `r`. Update `best = max(best, r - l + 1)`.

**Shortest, when the rule is closed under growing.** The loop turns upside down. Add `a[r]`. Now **while the window is good**: record `r - l + 1`, then drop `a[l]` and move `l`. When the loop stops, the window is bad again, and the last window that was good was the shortest good window that ends at `r`. Then the head moves on.

A side by side comparison makes it easy to remember:

| | Longest (rule closed under shrinking) | Shortest (rule closed under growing) |
|---|---|---|
| Inner loop | `while (bad) drop` | `while (good) { record; drop }` |
| When to record | after the loop | inside the loop, before dropping |
| Window after the loop | good (maybe empty) | bad (maybe empty) |
| What the pointer finds | the **smallest** good `l` for this `r` | the **largest** good `l` for this `r` |

**No answer.** The shortest version may find nothing. Start `best` at a value that cannot be a real length, such as `n + 1`, and test for it at the end.

### A tiny example by hand

The trace above, in words. The rule is "sum at least 8", and the days are `4 1 1 3 2 5 1`.

- `r = 0, 1, 2`: the sums are 4, 5, 6. Not enough. The window only grows.
- `r = 3`: the sum is 9. Enough, length 4. Record it, then drop the 4: sum 5, not enough. Stop.
- `r = 4`: the sum is 7. Not enough.
- `r = 5`: the sum is 12. Enough, length 5. Drop the first 1: sum 11, still enough, length 4. Drop the next 1: sum 10, still enough, length 3. Drop the 3: sum 7, not enough. Stop.
- `r = 6`: the sum is 8. Enough, length 3. Drop the 2: sum 6. Stop.

The shortest length seen is 3. At `r = 5` the recorded windows are `[1..5]`, `[2..5]` and `[3..5]`, with lengths 5, 4 and 3. The last one is `3 2 5`, with sum 10.

### The precise version

For a rule that is closed under growing, the loop is:

{{code: SRC-06/snippets.cpp region=shortest-template}}

For a rule that is closed under shrinking, it is:

{{code: SRC-06/snippets.cpp region=longest-template}}

In both, `add(r)` and `drop(l)` change the state of the window, and the third function tests the rule. The two templates differ in the inner loop and in where `best` is updated.

There is also the older textbook shape, where the **right** pointer lives in an inner loop and the left one in the outer loop. It is the same method, written the other way round. The CPH and GCP chapters on this topic show it for a sum, and it looks like this for our rule:

{{code: SRC-06/shortest.contest.cpp region=snippet}}

For each left end `l`, the right end is pushed out until the sum is enough, the length is recorded, and the left end moves on. If the rest of the array is not enough, no later `l` can be enough either, so the loop stops.

### Why it works

**In one breath.** For each right end, the loop records the largest left end that still gives a good window, and the shortest good window overall is the best of these.

**The full argument for the shortest version.** We show that the shortest good window `[x*, y*]` of the whole array is recorded.

First, `l` never passes `x*` before round `y*` ends. The pointer moves past an index `x` only when the loop drops `a[x]`, which happens only when the window `[x, r']` is good at that moment, for some round `r'`. Suppose `l` passed `x*` in a round `r' < y*`. Then `[x*, r']` was good, and it is shorter than `[x*, y*]`, which contradicts the choice of `[x*, y*]` as the shortest. So `l <= x*` at the start of round `y*`. In round `y*`, the window grows to `[l, y*]`, which contains `[x*, y*]`, so it is good (closed under growing). The loop then drops from the left, recording each length, until `l` passes `x*`. At the moment `l = x*` the window is exactly `[x*, y*]`, and it is good, so the loop records its length before dropping `a[x*]`. So `best` is at most `y* - x* + 1`. Every recorded length is the length of a real good window, so `best` cannot be smaller. So `best` equals the shortest length.

**For the longest version.** It is the proof of [[SRC-06.01]]: after the inner loop, `l` is the smallest good left end for `r`, so `r - l + 1` is the longest good window ending at `r`, and the best of these is the longest of all.

**Check on the tiny example.** The shortest windows are `[3, 2, 5]` at positions 3 to 5 and `[2, 5, 1]` at positions 4 to 6, both of length 3. The proof says the first one, `[3..5]`, is recorded at round 5: and it is, as the third "enough" note on that row.

### What it costs

Each pointer moves right only, so the loop does at most `2n` steps in total. The test and the updates are `O(1)` for sums and counters, so the whole sweep is `O(n)` in time and `O(1)` in extra space. The program below runs the sweep with a sum limit (the one from [[SRC-06.01]]) on 4,000 random arrays and counts every pointer move. It confirms the bound.

{{code: SRC-06/moves.run.md}}

The right pointer makes exactly `n` moves for every array. The left pointer makes at most `n`, and on these arrays it made about four fifths of that. The total per element stays below 2.

### The book's first example: a sum of exactly x

The textbook problem behind this method asks for a segment with an **exact** sum `x`, for positive numbers ([[book:GCP:132|(GCP §8.2.1)]], [[book:CPH:87|(CPH §8.1)]]). For positive numbers the rule "the sum is at most `x`" is closed under shrinking, so the right pointer pushes out while the sum is below `x`, the left pointer pushes in after each look, and we **stop the first time the sum equals** `x`. The check "equals" is made inside the sweep, not used as the rule itself. The book's array is `1 3 2 5 1 1 2 3` and the target is 8.

{{trace: SRC-06/book.trace.md}}

{{code: SRC-06/snippets.cpp region=find-sum}}

The window `[2 5 1]` at positions 2 to 4 has the sum 8. The same loop with `sum >= x` as the "enough" test gives the shortest window with a sum of at least `x`, which is the next example.

### Example problem E1: the shortest stretch that is enough

> **Problem.** You are given `n` integers `a_1, ..., a_n`, each at least 0, and a target `S >= 1`. Print the length of the shortest contiguous segment whose sum is at least `S`, or `-1` if there is none.
>
> Limits: `1 <= n <= 2 · 10^5`, `0 <= a_i <= 10^9`, `1 <= S <= 2 · 10^14`.
>
> Sample input: `7 8` and `4 1 1 3 2 5 1`. Sample output: `3`.

**Plan.**
1. **Which way is the rule closed?** All values are non-negative, so adding elements never lowers the sum. A window that is enough stays enough when it grows. Closed under growing: use the shortest loop.
2. **State.** The sum of the window, as a `long long` (up to `2 · 10^5 · 10^9 = 2 · 10^14`).
3. **Loop.** Add `a[r]`. While the sum is at least `S`: record the length, subtract `a[l]`, move `l`.
4. **Guard.** Because `S >= 1`, the empty window (sum 0) is never enough, so the inner loop stops before `l` passes `r`; no extra test is needed.
5. **No answer.** If `best` is still `n + 1`, print `-1`.

{{code: SRC-06/shortest.teach.cpp region=solve}}

On the sample, the answer is 3, as in the table.

The program was compared with a brute-force program that tries every left end and extends to the right until the sum is enough. The 1,000 random inputs have 1 to 12 numbers, with values up to 3, up to 9 or up to `10^9`, and a target anywhere from 1 to a little above the total (so sometimes the answer is `-1`). The hand-made inputs include a single number equal to the target, a single number below it, a row of zeros, zeros between two useful numbers, two huge numbers around three tiny ones, a single useful number with zeros on both sides, a row where the shortest window sits in the middle, and a target above `10^9` that needs two numbers.

**Cost.** `O(n)` time and `O(1)` extra space.

**Contest version.** The textbook shape from the "precise version" part, with the right pointer in the inner loop. It passed the same tests.

### Example problem E2: the longest run after flips

> **Problem.** You are given a string of `n` characters, each `0` or `1`, and an integer `k`. You may change at most `k` of the zeros into ones. Print the length of the longest run of ones you can make.
>
> Limits: `1 <= n <= 2 · 10^5`, `0 <= k <= n`.
>
> Sample input: `10 2` and `1100111010`. Sample output: `7`.

This is a "longest" problem. A window can become a run of ones exactly when it holds at most `k` zeros, and that rule is closed under shrinking. So the state is one counter (the zeros in the window), the loop is the longest template, and the answer is the best window length seen.

{{trace: SRC-06/ones.trace.md}}

{{code: SRC-06/ones.teach.cpp region=solve}}

**A slimmer version.** The longest window never needs to get shorter. Once a window of length `w` has been found, we only care about windows longer than `w`. So instead of shrinking until the window is good, the tail can move **one step** per round, which keeps the window at the same length when it is bad, and lets it grow when it is good. At the end, the window length is the answer, and it is `n - l`.

{{code: SRC-06/ones.contest.cpp region=snippet}}

The window in the slim version may hold too many zeros at some moments, but its **length** is always the length of the longest good window found so far, so the length is right. It is easy to misread: the final window itself need not be a good one. Both versions passed the same tests (1,000 random strings of up to 16 characters, and 8 hand-made ones such as all zeros with `k = 0`, all zeros with `k = n`, and a string of ones with one gap).

### Where the picture breaks

- **A concertina has two hands that can both move either way.** Our hands move right only. A concertina can be pulled back out after pushing in. The window cannot, and that is what makes the sweep fast and also what limits it to rules that behave well under growing or shrinking.
- **A concertina shows only the length.** The program also keeps a state (the sum, a counter, a table), and it must change in step with the hands. The shortest version records a length in the middle of the inner loop, and the longest version records after it. If you mix up the two, the answer is wrong even though the picture looks the same.
- **Does the problem allow an empty window?** For a target sum of zero, the empty window qualifies. If the problem allows it, return 0 immediately. If the window must be nonempty and the array contains at least one non-negative value, that single value gives the minimum length 1.
- **Real rain does not come in negative amounts.** The whole method rests on adding elements never reducing the sum. With negative numbers a longer window may have a smaller sum, and the picture fails ([[SRC-06.04]]).

### Mistakes and misconceptions

> [!watch] An `if` where a `while` belongs
> In the shortest version the inner loop must be a `while`. With a single `if` the window drops one element and moves on, even when it is still enough. On `1 1 1 9` with target 5, the sweep reaches `r = 3` with sum 12, records length 4 and drops once. The true answer is 1 (the 9 alone), but the `if` version reports 4.

> [!watch] Recording after dropping
> In the shortest loop the record must come **before** `drop(l)`. If you drop first and then record, you record the length of a window that may no longer be good. The window right after the drop could be bad, and you would report a length that is too short.

> [!watch] Mixing up the two directions
> The longest loop shrinks while the window is **bad**; the shortest loop shrinks while the window is **good**. Before you write the loop, say which way the rule is closed. A student who writes the shortest loop for a rule like "sum at most `S`" records lengths of windows that are "good" only because they are small, and the answer collapses to the smallest possible length.

> [!watch] No sentinel for "no answer"
> If `best` starts at 0, the shortest loop can never lower it, and the program prints 0 when there is no good window. Start at a value larger than any real length (`n + 1`), and translate it to `-1` or whatever the problem asks at the very end.

> [!watch] Negative numbers
> With negative values a window that is enough may stop being enough when it grows, because the new element can be negative. The rule "sum at least `S`" is no longer closed under growing, and the shortest loop misses segments. On `-2 3` with `S = 3`, the loop reports no answer, but `[3]` is a segment of length 1 that works.

> [!watch] Walking past the right end with `S <= 0`
> If the target can be zero or negative, the empty window is good. The inner loop of the shortest version then keeps running past `r`, since the empty window has sum 0 and the test is still true. Add the guard `l <= r`, as in the template, and decide what the problem wants for an empty answer.

> [!watch] Treating the slim window as a good window
> In the slimmer version of E2 the window at the end can contain more than `k` zeros. Only its length is meaningful. If you need the actual segment, use the longest template and store the best `l` and `r` when you update `best`.

### Check yourself

**1. Predict.**
In the rain trace, what are the window and the sum at the end of round `r = 6`, and what was recorded there?

<details class="answer">
<summary>Show answer</summary>

At `r = 6` the loop first adds a 1. The window starts at `l = 4`, so it is `[2, 5, 1]` with sum 8: enough, length 3, recorded. The loop then drops the 2 and the sum becomes 6, which is not enough, so it stops. The window at the end of the round is `[5, 1]`.

</details>

**2. Find the bug.**
A student changes the inner `while` of the shortest loop into an `if`. Show a small array where the answer is wrong.

<details class="answer">
<summary>Show answer</summary>

The array `1 1 1 9` with target 5. At `r = 3` the sum is 12. With an `if` the program records length 4, drops one element (sum 11) and moves on. It never sees the shorter windows `[1 1 9]`, `[1 9]` and `[9]`, so it prints 4. The correct answer is 1.

</details>

**3. Negative numbers.**
For the array `-2 3` and the rule "sum at least 3", what does the shortest loop print, and why?

<details class="answer">
<summary>Show answer</summary>

It prints that there is no answer. At `r = 0` the sum is -2: not enough. At `r = 1` the sum is 1: not enough, and the window never reaches 3. But the segment `[3]` alone has sum 3. The rule is not closed under growing: the longer window `[-2, 3]` is **worse** than its part `[3]`. The sweep never looks at `[3]` on its own, because `l` only moves right when the window is enough.

</details>

**4. Which loop?**
For non-negative numbers, you want (a) the longest segment with a sum at most `S` and (b) the shortest segment with a sum at least `S`. Which loop shape does each need?

<details class="answer">
<summary>Show answer</summary>

(a) "Sum at most `S`" is closed under shrinking, so: add `a[r]`, shrink **while bad** (sum above `S`), then update `best = max(best, r - l + 1)`. (b) "Sum at least `S`" is closed under growing, so: add `a[r]`, then **while good** record the length and drop from the left.

</details>

**5. The empty window.**
Why does E1 promise `S >= 1`? What would go wrong in the teaching code with `S = 0`?

<details class="answer">
<summary>Show answer</summary>

Try `a = [5]` and `S = 0`. The unguarded loop records length 1 and removes 5. Now the sum is zero, so it tries another removal and reads past the array. With `S >= 1`, that empty window fails the test. The template’s `l <= r` guard considers only nonempty windows, so it returns **1** on this example. If empty windows are allowed, handle that case separately and return 0.

</details>

**6. The slim window.**
Run the slim version of E2 by hand on `1101` with `k = 0`. What is `l` at the end, and what does it print?

<details class="answer">
<summary>Show answer</summary>

At `r = 2` the character is `0`, so the zero count becomes 1, which is above 0. The tail moves one step (the character it passes is a `1`, so the count stays 1) and `l = 1`. At `r = 3` the count is still 1, so the tail moves again: `l = 2`. At the end `n - l = 4 - 2 = 2`. The answer 2 is right: the longest run of ones is `11`. The final window `[2, 3]` is `01`, which has one zero, so the window itself is not a good one.

</details>

### Variants and extensions

- **Shortest with a different "enough".** Any rule closed under growing works: "contains every flavour" ([[SRC-06.03]]), "contains at least `c` copies of some value", "has an odd total".
- **Longest with a different "ok".** Any rule closed under shrinking: "at most `k` zeros" (E2), "at most `d` between the biggest and the smallest" ([[SRC-06.04]]), "the sum is at most `S`".
- **Both at once.** Some problems ask for the shortest segment with a property and, among those, the one with the smallest sum. Record a pair in the loop.
- **Recover the segment.** Store `bestL` and `bestR` whenever `best` improves, if the problem wants positions.
- **Cyclic arrays.** Write the array twice and search windows of length at most `n`.
- **Check feasibility first.** For the shortest version the whole array is the biggest window. If even that is not good, print `-1` straight away.

### What to practise next

- **Drill 1:** write the shortest loop using the three-function template and use it for "contains at least two equal values". What is the state?
- **Drill 2:** with the longest loop, find the longest stretch with sum at most `S` for non-negative numbers, and compare with a double loop on 50 random arrays.
- **Drill 3:** build an array of five numbers where the shortest-sum loop and the longest-sum loop give the same window. Is that always possible?

### Quick recap

- Ask first: if a window is good, is every window inside it good (closed under shrinking), or every window around it (closed under growing)?
- Closed under shrinking: **longest** or **count**. Loop: add, shrink while bad, then use `r - l + 1`.
- Closed under growing: **shortest**. Loop: add, then while good record and drop.
- For the shortest loop, record **before** you drop, and start `best` at `n + 1`.
- Both pointers move right only, so the work is at most `2n` steps.
- The textbook shape (right pointer in an inner loop) is the same method written the other way round.
- With negative numbers the sum rules are no longer closed in either direction, and the loops can fail.

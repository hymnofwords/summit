---
id: ADH-09.02
title: "Binary and ternary search by questions"
level: L5
hard: false
prereqs: [ADH-09.01]
cues: ["binary and ternary search by questions", "ternary search interactive", "unimodal function peak", "find the maximum of a mountain array by queries", "slope binary search", "golden section search", "fibonacci search", "count in range queries", "find all broken items", "number of ones in segment", "plateau breaks ternary search", "floating ternary search iterations"]
---

> [!story] The fog on the ridge
> A walker stands on a ridge in thick fog. The path rises to one summit and then falls. She can see only her own altimeter. She may send a drone to any point of the path, and each flight reports the height there. Each flight drains the battery. Halving does not work straight away: one height tells her nothing about which side the summit is on. She must compare two heights, and that changes how she halves. Meanwhile, in a warehouse, a clerk has 16 lamps and a counter that reports how many in a range are broken. He wants to know which ones, with as few range counts as possible. Both problems are searches by questions, and each needs a different question to halve the candidates.

In [[ADH-05.04]] the question was yes or no, and it switched once from no to yes. Two new shapes appear here. In the first, the thing you want is a **peak**: values rise, then fall. In the second, each reply is a **count**, so it carries more than one bit, and one reply can settle two halves at once.

### The picture: two altimeter readings

> [!picture] Comparing two heights in fog
> One height says little. Two heights say which part of the ridge cannot hold the summit.
>
> | On the ridge | In the problem |
> |---|---|
> | the path | positions `1..n` |
> | the height at a point | the hidden value `h[i]` |
> | one drone flight | one query `? i` |
> | the summit | the unique maximum |
> | two flights, the first lower | the summit is right of the first point |
> | two flights, the second not higher | the summit is left of the second point |
> | a flat stretch of path | a plateau, which breaks the rule |

![A hill drawn as twelve bars. The probes are at places 4 and 9. The bar at 4 is lower than the bar at 9, so places 1 to 4 are crossed out. Places 5 to 12 are still possible.](img/02.svg)

The picture shows the move. The height at place 4 is lower than at place 9. If the summit were at place 4 or to its left, then moving right from 4 would only go down, and place 9 would be lower. It is higher. So the summit is strictly right of place 4.

### The idea in plain words

**Two probes, throw away one end.** Pick two places `m1 < m2`. Ask both heights. If `h(m1) < h(m2)`, the summit is right of `m1`, so drop `1..m1`. Otherwise drop `m2..n`. Probes a third of the way in from each end remove about a third each round. This is **ternary search**.

**Or compare neighbours.** Probing `mid` and `mid + 1` tells you which way the ground slopes. Uphill means the summit is right of `mid`. That removes half each round for two questions. It is binary search on the slope.

**Or reuse a probe.** If the two probes are spaced in the right ratio, one of them lands where next round needs a probe. Then each round costs a single new question. With integer lengths the ratio comes from the Fibonacci numbers.

### A tiny example by hand

Twelve places, hidden heights `4 9 15 22 30 41 39 33 26 18 11 6`, summit at place 6. The Fibonacci search keeps an open interval `(a, a + L)` whose length `L` is a Fibonacci number. Places beyond `n` are imagined to be very low, so they cost nothing.

{{trace: ADH-09/fib.trace.md}}

Five questions settle twelve places. Each round after the first pays only one new question, because the other probe is already known.

> [!pause] In round 1 the heights at 5 and 8 are 30 and 33
> Which places are dropped, and why is it not safe to drop more?
> <details class="answer">
> <summary>Answer</summary>
>
> Places 1 to 5 are dropped. The summit could still be at 6 or at 7, between the probes, or anywhere to the right of 8. The comparison only says it is right of place 5.
>
> </details>

### The precise version

**Unimodal.** A list `h[1..n]` is **strictly unimodal** if it strictly rises up to one place `p` and strictly falls after it. Either part may be empty.

**The slope method.** Keep `lo ≤ p ≤ hi`. While `lo < hi`, let `mid = (lo + hi) / 2`. Ask `h(mid)` and `h(mid + 1)`. If the second is larger, set `lo = mid + 1`, else set `hi = mid`.

{{code: ADH-09/slope.teach.cpp region=solve}}

**Ternary search.** While at least four places remain, probe `m1 = lo + (hi - lo)/3` and `m2 = hi - (hi - lo)/3`. If `h(m1) < h(m2)`, set `lo = m1 + 1`, else `hi = m2 - 1`. Then ask the at most three places left and take the largest.

{{code: ADH-09/ternary.teach.cpp region=solve}}

**Fibonacci search.** Let the lengths be `L_1 = 2`, `L_2 = 3`, `L_3 = 5`, `L_4 = 8`, and so on. Choose the first `L ≥ n + 1`. The peak is strictly inside `(a, a + L)`. Probe `x = a + L - L'` and `y = a + L'`, where `L'` is the previous length. If `h(x) < h(y)`, move `a` to `x`. Either way the new length is `L'`, and one of the old probes is exactly where a new probe belongs. A `map` of known values stops any place from being asked twice.

{{code: ADH-09/fib.contest.cpp region=snippet}}

All three programs passed the same thousand random hills and the hand-made ones. Each pretend judge also fails a run that uses more questions than that method's own bound.

### Why it works

**In one breath.** A comparison of two heights removes one end that cannot hold the summit, and the interval keeps shrinking until one place is left.

**The argument for ternary search.** Suppose `h(m1) < h(m2)` and `p ≤ m1`. Then both `m1` and `m2` lie at or after the peak, where the values strictly fall. So `h(m1) > h(m2)`, which contradicts the reply. Hence `p > m1`, and `lo = m1 + 1` is right. Suppose `h(m1) ≥ h(m2)` and `p ≥ m2`. Then both lie at or before the peak, where the values strictly rise, so `h(m1) < h(m2)`. Again a contradiction, so `p < m2`. When the two heights are equal, the peak is strictly between the probes, so dropping either end is safe. Each round with `hi - lo ≥ 3` removes at least one place, so the loop ends.

**Why Fibonacci reuses a probe.** The interval `(a, a + L)` has probes at distances `L - L'` and `L'` from `a`. Lengths satisfy `L = L' + L''`. So the probes sit at distances `L''` and `L'`. If the peak is right of the first probe, the new start is `a + L''`. The old second probe is then at distance `L' - L'' = L' - (L - L')` from the new start, which is exactly the first probe position of the shorter interval. The other case is the mirror image.

**Why Fibonacci is the right shape.** Each new question shrinks the length by about `0.618`, the golden ratio's inverse. Ternary search shrinks by `2/3` for two questions, which is about `0.816` per question. Halving on slopes shrinks by `1/2` for two questions, about `0.707` per question. Golden-section search is the real-number version.

### What it costs

Questions, measured over every peak position:

{{trace: ADH-09/queries.trace.md}}

The counts grow like `log n`, with different constants. For `n = 100000`, ternary search needs 50 questions in the worst case, slope search 33, and Fibonacci 24. A limit of 40 rules out ternary search. Memory is the size of the map, at most the number of questions.

### Example problem E1: the broken lamps

> **Problem (interactive).** `n` lamps stand in a row, some of them broken. You may ask `? l r`, and the judge replies with the number of broken lamps in places `l..r`. Report them all: `! d p1 ... pd`, with at most `1 + d·⌈log₂ n⌉` questions. `1 ≤ n ≤ 1000`.

**The naive plan** asks each lamp: `n` questions. With 3 broken lamps among 1000 that is 1000, and the limit is 31.

**The observation.** A count over a range that is zero removes the whole range. A count equal to the length settles the whole range too. Otherwise split in two and ask only the left half. The right half holds the rest: parent minus left. That second half is free.

{{trace: ADH-09/faulty.trace.md}}

{{code: ADH-09/faulty.teach.cpp region=solve}}

**Why the budget holds.** Count questions by splits. A range is split only if it has at least one broken lamp and at least one healthy lamp. At each depth, such ranges are disjoint and each holds a broken lamp, so there are at most `d` of them. The depth is at most `⌈log₂ n⌉`, and each split costs one question. Add the first question for the total.

**The contest version** uses an explicit stack, so deep recursion is never an issue:

{{code: ADH-09/faulty.contest.cpp region=snippet}}

The test compared both with a plain program on a thousand random rows, with 5%, 40% and 90% broken.

### Example problem E2: the summit

> **Problem (interactive).** A hill of `n` places, strictly rising and then strictly falling. `? i` returns the height at place `i`. Find the summit with at most `K` questions, where `K` is the smallest number with `L_K ≥ n + 1` in the sequence `2, 3, 5, 8, ...`. `1 ≤ n ≤ 10^9`.

**Choosing the method from the limit.** For `n = 10^9`, `K` is about 43. Ternary search needs more than that; the slope method needs about 60. Only the Fibonacci search fits. The limit is the clue, as in [[ADH-09.01]].

**The one care point** is the places beyond `n`. The search works on a length from the sequence, so it may probe past the end. Treat place `i > n` as having height `-i`: lower than every real height, and still strictly falling. The unimodal rule still holds and no question is spent. The code above does this inside `height`.

**When the heights are real numbers**, for example a ball's distance at time `t`, use ternary search on reals for a fixed number of rounds instead of stopping on a width. About 100 rounds are more than enough for typical limits. A width test such as `hi - lo > 1e-9` can loop for ever when the values are large, because neighbouring `double` values are wider apart than the tolerance.

### A short variant: the k-th broken lamp

To find only the `k`-th broken lamp, walk down one path. Ask the count of the left half. If it is at least `k`, go left. Otherwise subtract it from `k` and go right. That is `⌈log₂ n⌉` questions, and it is the same walk a segment tree makes to find a `k`-th item. It works because counts are non-decreasing as the range grows, which is the monotone question of [[SRC-03]].

> [!booknote]
> The cp-algorithms page on ternary search describes the integer case the same way: stop when fewer than four places remain and check them all. Its golden-section remark matches the Fibonacci search here.

### Where the picture breaks

> [!picture] Where the fog story stops
> | The story says | What is true |
> |---|---|
> | the path has one summit | the rule needs strict rise, then strict fall |
> | a flat stretch is harmless | two equal probes on a flat part do not say which way to go |
> | heights change smoothly | only the order matters, never the size of the differences |
> | you could look around | you know only the heights you asked for |

Where the picture breaks is the flat stretch. On a ridge you would see that the ground is level. Here two equal readings are only two numbers.

### Mistakes and misconceptions

> [!watch] Ternary search on a plateau
> Heights `1 2 2 2 2 2 2 3 1`: the probes read 2 and 2 three times, and the program keeps the left side. It answers place 2 with height 2, but the summit is place 8 with height 3. Equal readings give no direction. Ternary search needs strict unimodality, or a problem that promises the flat part is only the top.

> [!watch] Looping while `hi - lo >= 2` with `lo = m1; hi = m2`
> On the range `1..3` the probes are 1 and 3. The update `lo = m1` or `hi = m2` changes nothing, so the program asks the same questions for ever. Keep `lo = m1 + 1` and `hi = m2 - 1` and finish the last few places by hand.

> [!watch] Asking the right half too
> On the 16-lamp row, asking both halves every time uses 17 questions. Deriving the right half uses 9. The limit for 3 broken lamps is 13.

> [!watch] Asking the same place twice
> Ternary and Fibonacci search revisit places. Each repeat is a wasted question against the limit. Remember answers in a `map`.

> [!watch] Asking `h(mid + 1)` past the end
> In the slope method `mid < hi ≤ n`, so `mid + 1` exists. A loop written with `mid = (lo + hi + 1) / 2` asks `h(n + 1)`.

> [!watch] Using ternary search on a monotone question
> If the values only rise, ternary search finds the end after many questions. A monotone question is answered by one binary search, at half the cost.

> [!watch] Mixing up maximum and minimum
> For a valley, flip the comparison: `h(m1) > h(m2)` means the lowest point is right of `m1`. Negating every height and keeping the maximum code avoids a second set of bugs.

### Check yourself

**1. Ternary search finds** `h(m1) < h(m2)`**. What is dropped?**

<details class="answer">
<summary>Answer</summary>

The places `lo..m1`. The summit cannot lie there, because the ground still rises towards `m2`.

</details>

**2. Why is dropping either end safe when the two heights are equal?**

<details class="answer">
<summary>Answer</summary>

On a strictly unimodal list two equal values can only lie on opposite sides of the peak. So the peak is strictly between them.

</details>

**3. About how many questions does the slope method need for 1000 places?**

<details class="answer">
<summary>Answer</summary>

20 at most: ten rounds, two questions each. The measured worst case above is 19.

</details>

**4. In the lamp search a range of 8 lamps replies 8. What do you ask next about it?**

<details class="answer">
<summary>Answer</summary>

Nothing. All eight are broken, so every further question about them would be wasted.

</details>

**5. The counter says 3 broken lamps in** `1..8` **and 1 in** `1..4`**. What is known about** `5..8`**?**

<details class="answer">
<summary>Answer</summary>

It holds `3 - 1 = 2` broken lamps, without any question.

</details>

**6. Why may the Fibonacci search treat places beyond the end as very low?**

<details class="answer">
<summary>Answer</summary>

With height `-i` for `i > n`, the list still rises to the peak and falls after it, so the rule keeps holding. No real question is needed for those places.

</details>

**7. A problem promises a plateau at the top only. Does ternary search still work?**

<details class="answer">
<summary>Answer</summary>

Yes. Equal probes then sit around the top or on it. The rule keeps at least one top place, and any top place is a valid answer.

</details>

### Variants and extensions

- **Binary search on the answer by asking.** The threshold may be a value, not a position: "is the hidden number at most `x`?". The loop is the same as before.
- **Unknown length.** Double `x` until the reply switches, then halve, as in [[ADH-05.04]].
- **Two dimensions.** A hill on a grid may be searched by nesting searches, if each row is unimodal and the row maxima are too. Check that condition before using it.

### What to practise next

- Trace the slope search on the twelve places above and compare its question count with Fibonacci's.
- Change the lamp search so that the reply is only "at least one broken, or none". How many questions does it now need?

### Quick recap

- A peak needs two readings: compare and drop one end.
- Slope search costs two questions per halving; Fibonacci costs one per step and wins on count.
- Flat stretches break the comparison.
- A count reply lets you derive the other half for free.
- Check the limit against each method before writing code.

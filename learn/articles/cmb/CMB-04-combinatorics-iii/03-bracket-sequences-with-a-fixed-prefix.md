---
id: CMB-04.03
title: "Bracket sequences with a fixed prefix"
level: L5
hard: false
prereqs: [CMB-04.02]
cues: ["completions of a bracket prefix", "number of correct bracket sequences", "reflection principle", "ballot problem", "Catalan with a start height", "paths that never go below zero", "balance"]
---

> [!story] The half-written formula
> A student's formula has been cut off. The first few brackets survive, and the page says the whole line had exactly `2n` brackets and was balanced. In how many ways could the rest have been written?
>
> With forty characters missing there are a trillion strings to try. The survivors, however, depend only on one number: how many brackets are still open.

A **correct bracket sequence** never closes more than it has opened, and ends with everything closed. Once a prefix is fixed, the future depends only on its **balance**: opens minus closes.

### The picture: a walk that may not go underground

> [!picture] A hiker above sea level
> Each `(` is a step up, each `)` a step down. A correct sequence is a walk that starts and ends at sea level and never dips below. A prefix leaves the hiker at some height with a fixed number of steps left.
>
> | On the walk | In the brackets |
> |---|---|
> | height | balance |
> | step up | `(` |
> | step down | `)` |
> | sea level is the floor | balance never negative |
> | ending at sea level | all closed |

![A walk from height 2 that stays above zero, and one that dips below.](img/bracket.svg)

### The idea in plain words

**Count all walks of the right length, then remove the bad ones.** From height `d` with `m` steps left, ending at 0 means `u` up steps and `m - u` down steps with `d + u - (m - u) = 0`, so `u = (m - d) / 2`. That gives `C(m, u)` walks.

**Reflect the bad ones.** A walk that touches height `-1` can be mirrored after its first touch. The mirrored walks are exactly all walks from `d` to `-2`, and they number `C(m, u - 1)`.

### A tiny example by hand

The prefix `((`, total length 8.

> [!pause] Before the table: predict
> What is the balance and how many characters remain?

{{trace: CMB-04/bracket.trace.md}}

Balance 2 with 6 to go needs `u = 2` opens and 4 closes: `15` walks, of which `6` dip. That leaves `9`.

Where do the 6 bad walks come from? A bad walk drops below zero at some moment. Flip every bracket after that moment. The result has 1 open and 5 closes instead of 2 and 4. Flipping again brings the bad walk back, so the two kinds match one to one. There are `C(6,1) = 6` ways to place the single open bracket.

### The precise version

1. Scan the prefix, keep the balance. If it ever goes negative, the answer is `0`.
2. Let `m` be the remaining length. If `m < d` or `m - d` is odd, the answer is `0`.
3. Let `u = (m - d) / 2`. The answer is `C(m, u) - C(m, u - 1)`.

{{code: CMB-04/bracket.teach.cpp region=solve}}

Rules to remember:

1. **Check the prefix first.** A broken prefix cannot be repaired.
2. **Parity matters:** the leftover length minus balance must be even.
3. `C(m, -1) = 0`**,** so the formula works when `u = 0`.
4. **Subtract modulo** `p` and keep it non-negative.

### Why it works

**In one breath.** Mirroring the tail of a bad walk is a one-to-one match with walks that end two below the floor.

**Proof (reflection).** Take a walk from height `d` to `0` that touches `-1`. Let `t` be the first time it is at `-1`. Flip every step after `t`: ups become downs and downs become ups. The flipped walk ends at `-1 - (0 - (-1)) = -2`. Conversely any walk from `d` to `-2` must pass `-1` (since `d >= 0`), so flipping after its first visit to `-1` returns a bad walk. The two operations undo each other, so the numbers are equal. A walk from `d` to `-2` in `m` steps has `u'` ups with `d + 2u' - m = -2`, so `u' = u - 1`.

**Check on the tiny example.** Walks from 2 to -2 in 6 steps have 1 up and 5 downs: `6`. ✓

### What it costs

`O(m)` to build factorials, then `O(1)` per prefix. The prefix scan is `O(length)`. For many queries, build factorials once up to the largest `m`.

| task | method | cost |
|:---|:---|:---|
| one count | factorials | `O(m)` |
| many prefixes | shared tables | `O(1)` each |
| weighted or limited height | DP on height | `O(m x height)` |

### Example problem E1: the half-written formula

> **Problem.** Given the total length `L` and a prefix (or `-` for empty), count correct bracket sequences of length `L` starting with it, modulo `10^9 + 7`.
>
> Limits: `0 ≤ L ≤ 10^6`, the prefix at most `L` long.
>
> Example: `L = 8` with `((` gives `9`; `L = 4` with `)` gives `0`.

**Plan.** Scan, check parity, apply the formula.

**Testing.** The program was compared with enumeration of all suffixes up to total length 16, including broken and over-long balances.

**Contest version.**

{{code: CMB-04/bracket.contest.cpp region=snippet}}

**The empty prefix** gives the Catalan number: for `L = 2n`, `C(2n, n) - C(2n, n-1)`. For `L = 8` that is `70 - 56 = 14`.

### Ranking: the k-th sequence

The count of completions is exactly what you need to find the `k`-th correct sequence in dictionary order. At each position try `(` first: count the completions; if `k` is within that count, take it, otherwise subtract the count and take `)`. For `L = 6` the five sequences are `((()))`, `(()())`, `(())()`, `()(())`, `()()()`. For `k = 4`: placing `(`, then `(` leaves 3 completions `< 4`, so `k = 1` and the second character is `)`, giving `()(())`.

### Worked example: the ballot problem

In an election, A gets `a` votes and B gets `b < a`. In how many orders of counting is A **always strictly ahead**? The first vote must be A's. Then A leads by 1 and must never fall to 0: shifting the floor by one, it is our walk from height `0` that never dips. The answer is `(a - b) / (a + b) x C(a + b, a)`. For `a = 3, b = 2`: `1/5 x 10 = 2`: `AAABB` and `AABAB`.

### Other floors and ceilings

If the balance must never exceed `h`, reflection must be applied repeatedly, alternating between floor and ceiling; a DP over heights of size `h` is simpler for moderate `h`. If two bracket kinds appear, multiply by the number of ways to colour each matched pair: `Catalan(n) x 2^n` for two kinds that each pair must match.

### Catalan relatives

The same counts appear for binary trees, non-crossing handshakes and monotone paths under a diagonal. When a problem's answers for small sizes are `1, 1, 2, 5, 14, 42`, try to match it to a walk.

### Worked example: the fourth sequence of length 6

In dictionary order, with `(` before `)`, the five sequences are `((()))`, `(()())`, `(())()`, `()(())`, `()()()`. Let us find the fourth without the list. At each place ask: how many completions are there if I write `(` here?

1. `(`: balance 1, five places left: 5 completions. `4 ≤ 5`, keep `(`.
2. `(`: balance 2, four left: 3 completions. `4 > 3`, so skip these 3 and write `)`. Now look for number `4 - 3 = 1`.
3. Balance 0, `(`: balance 1, three left: 2 completions. Keep.
4. `(`: balance 2, two left: 1 completion. `1 ≤ 1`, keep.
5. The rest is forced: `))`.

Result `()(())`. ✓ The way back, from the sequence to its number, is the same walk. Wherever a `)` stands, add the completions that a `(` would have had there. For `()(())` that is only the second place: `3`, and `+ 1` for itself: number 4.

**Two kinds of brackets.** With `()` and `[]` each pair can be of either kind. So a completion with `m` places left and balance `d` counts `2^((m - d)/2)` times: the `d` open brackets already have their partner's kind, only the new pairs are free.

### Worked example: a ceiling

Count the correct sequences of length 6 whose balance never exceeds 2. From the list only `((()))` is dropped, so 4.

By reflection: all paths with three ups and three downs, `C(6, 3) = 20`. Those that touch `-1` correspond to paths ending at `-2`: `C(6, 2) = 15`. Those that touch `3` correspond to paths ending at `6`: `C(6, 6) = 1`. Subtract both: `20 - 15 - 1 = 4`. Paths that touch **both** have been subtracted twice and must be added back. In length 6 there are none.

For longer paths the correction continues: touch the floor and then the ceiling, then the floor again, with alternating signs. The terms are single binomials whose lower index moves by `h + 2` each time, so there are only about `L / h` of them. When the ceiling is low, a simple DP with `L · h` steps does the same and is safer to write. For height 2 the numbers are `1, 2, 4, 8, …`, doubling with each pair.

### Which of the two to use?

| situation | method |
|:---|:---|
| only the floor 0 | one reflection, `O(1)` after factorials |
| floor and ceiling, `L · h` up to `10^8` | DP over the balance |
| floor and ceiling, larger | repeated reflection, `L / h` terms |
| some characters fixed in the middle | DP over the balance |

In contests with `L` up to 5,000 the DP is nearly always enough.

### Where the picture breaks

> [!picture] Where mirroring stops working
> Reflection needs equal step sizes.
>
> | The picture says | What to remember |
> |---|---|
> | steps are `+1` or `-1` | with steps `+2`, the first crossing need not be exactly `-1` |
> | one floor | two walls need repeated reflections or a DP |
> | every walk is equally counted | weighted brackets need a DP |
> | the prefix is one string | a fixed **middle** needs a DP on both sides |

### Mistakes and misconceptions

> [!watch] Overlooking a prefix that is already broken
> `())(` ends with balance 0, and the formula gives a positive number. But after the third character the balance was -1, and nothing can repair that. The answer is 0. While reading the prefix, test the balance after **each** character.

> [!watch] Taking the Catalan number of the rest
> After `((` with 6 characters left, the third Catalan number is 5. The truth is 9, since the two open brackets may be closed at many places. Catalan numbers assume that you start at height 0.

> [!watch] Skipping the parity test
> With balance 1 and 4 characters left, `u = 3 / 2`. Integer division makes it 1, and the program prints some positive number. An odd total length can never be balanced. If `m - d` is odd or negative, the answer is 0.

> [!watch] A negative result after the remainder
> The difference of two binomials is positive, but their remainders may be 3 and 10. C++ prints -7. Add the prime before you take the remainder again.

> [!watch] Factorials that stop too early
> If `n` counts pairs, the string has `2n` characters, and `C(m, u)` needs factorials up to `2n`. With tables up to `n`, the program reads outside for a short prefix. Take the total length as the size.

> [!watch] Reading the marker for "empty" as a bracket
> Some inputs write `-` for an empty prefix. If every character that is not `(` counts as `)`, the balance is -1 and the answer 0. Treat the marker before you compute anything.

> [!watch] Reflecting at height 0
> Touching the ground is allowed: `()()` does it in the middle. Forbidden is height **-1**, so that is the line for the mirror. If you mirror at 0, every completion counts as bad, because each of them ends at 0, and the result is 0 instead of 9.

### Check yourself

**1. Predict.** Completions of `(` with total length 4?

<details class="answer">
<summary>Balance 1, three steps</summary>

`2`: `()()` and `(())`.

</details>

**2. True or false.** If the balance exceeds the remaining length, the answer is 0.

<details class="answer">
<summary>Not enough closers</summary>

True. Each remaining character closes at most one bracket, so some stay open.

</details>

**3. Find the bug.** `u = (m + d) / 2`.

<details class="answer">
<summary>Direction</summary>

More open brackets need **fewer** new ones. For `((` and 6 characters it gives 4 instead of 2. Correct is `(m - d) / 2`.

</details>

**4. What changes if...** the sequence may end with balance `e > 0`?

<details class="answer">
<summary>Shift the end</summary>

The number of steps up rises to `u = (m − d + e) / 2`, since `e` more remain open. The mirrored walks end `e` lower, so subtract `C(m, u − e − 1)`.

</details>

**5. Compute by hand.** Catalan number for `n = 5`.

<details class="answer">
<summary>252 - 210</summary>

`42`: `C(10, 5) / 6 = 252 / 6`.

</details>

**6. Explain it back.** Why reflect at the first visit to `-1`?

<details class="answer">
<summary>Uniqueness</summary>

It fixes a single point, so the map can be undone.

</details>

### Worked example: a table of completions

For sequences of length 6, the number of completions from each balance with each remaining length follows the step rule `T[m][d] = T[m-1][d+1] + T[m-1][d-1]`, with `T[0][0] = 1`.

| remaining m | d = 0 | d = 1 | d = 2 | d = 3 |
|:---:|:---:|:---:|:---:|:---:|
| 0 | 1 | 0 | 0 | 0 |
| 1 | 0 | 1 | 0 | 0 |
| 2 | 1 | 0 | 1 | 0 |
| 3 | 0 | 2 | 0 | 1 |
| 4 | 2 | 0 | 3 | 0 |
| 5 | 0 | 5 | 0 | 4 |
| 6 | 5 | 0 | 9 | 0 |

Read the entry `m = 6, d = 2`: nine, the same number as the trace above. The closed formula is this table without building it. When the problem adds conditions the formula cannot express, such as forbidding three equal brackets in a row, go back to the table and add the condition to the state.

### Random correct sequences

To draw a correct sequence uniformly at random, walk left to right. At balance `d` with `m` characters left, choose `(` with probability `T[m-1][d+1] / T[m][d]`. Every full sequence then has the same chance, because the product of the ratios telescopes to `1 / T[2n][0]`.

The same idea samples or ranks any structure whose completions you can count.

### Large limits

With `L = 10^6`, factorials up to `10^6` fit easily. With `L = 10^12` and a small prime modulus, combine the formula with Lucas, [[NT-05.02]]. With a composite modulus, neither inverses nor Lucas apply directly, and a different route such as counting prime exponents is needed.

### Change one thing

The prefix is fixed **and** the last character must be `)`. Predict. Fix the suffix too: the walk must end at height 1 before the final step, so use the formula for `m - 1` steps ending at height 1.

### Variants and extensions

- **Limited depth.** If the depth may never exceed `h`, use a table over position and depth. For large `n`, reflect at both borders again and again.
- **The `k`-th sequence.** Go from left to right. Count how many sequences start with `(` at this place, and compare with `k` ([[CMB-03.01]]).
- **Several kinds of brackets.** Each of the `n` pairs picks one of `c` kinds. The pairing does not change, so multiply by `cⁿ`.
- **The cycle lemma.** Among the `2n + 1` rotations of a word with `n + 1` ups and `n` downs, exactly one stays positive. This proves Catalan's formula by dividing.

### What to practise next

- Draw all 5 walks for `L = 6`.
- Code the ranking procedure.
- Continue with grids and necklaces.

### Quick recap

- Only the balance matters.
- All walks minus reflected bad walks.
- `C(m,u) - C(m,u-1)`, `u = (m-d)/2`.
- Same formula powers ranking.

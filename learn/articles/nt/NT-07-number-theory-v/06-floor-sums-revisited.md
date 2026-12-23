---
id: NT-07.06
title: "Floor sums revisited"
level: L7
hard: false
prereqs: [NT-07.05]
cues: ["floor sum", "sum of floor (ai+b)/m", "lattice points under a line", "AtCoder floor_sum", "Euclidean-like recursion"]
---

> [!story] Counting tiles under a ramp
> A ramp rises across a tiled wall. How many whole tiles lie completely under it? In column `i` there are `⌊(a·i + b)/m⌋` tiles. The wall has a billion columns.
>
> Adding column by column takes a billion steps. Look at the same tiles **row by row** instead: suddenly there are only as many rows as the ramp is high. And if the ramp is steep, first take out the part that rises evenly. The two steps alternate, and the numbers shrink as quickly as in Euclid's algorithm.

### The picture: cut off and turn

> [!picture] First make it flat, then look from the side
> If the ramp rises by more than one tile per column, there is a full triangle under it that can be computed directly. The flat rest is turned.
>
> | On the wall | In the program |
> |---|---|
> | full tiles because of the steepness | `n(n − 1)/2 · ⌊a/m⌋` |
> | full rows at the bottom | `n · ⌊b/m⌋` |
> | the height of the flat rest | `top / m` |
> | turning the picture | `swap(m, a)`, new `n` and `b` |
> | no whole tile is left | `top < m` |

![The steps are those of the Euclidean algorithm](img/floorsum.svg)

### The idea in plain words

Whole parts can be taken out of a rounded fraction. After that, the slope is less than 1, so the ramp is low, and there are fewer rows than columns. Count along the rows: this is a problem of the same kind, with `a` and `m` exchanged. That is exactly the step `(a, m) → (m, a mod m)`.

### A tiny example by hand

`n = 4`, `m = 10`, `a = 6`, `b = 3`:

{{trace: NT-07/floorsum.trace.md}}

The sum is 3.

> [!pause] Predict first
> How many **rows** contain tiles, and how many tiles are in each?
>
> <details class="answer">
> <summary>Answer</summary>
>
> Two rows. In the bottom row are the tiles of the columns 2 and 3, in the second only that of column 3. `2 + 1 = 3`.
>
> </details>

### The precise version

`S(n, m, a, b) = Σ for i = 0 … n − 1 of ⌊(a·i + b)/m⌋`.

1. If `a ≥ m`: add `n(n − 1)/2·⌊a/m⌋` and replace `a` by `a mod m`.
2. If `b ≥ m`: add `n·⌊b/m⌋` and replace `b` by `b mod m`.
3. Let `top = a·n + b`. If `top < m`, everything left is 0: finished.
4. Otherwise go on with `S(⌊top/m⌋, a, m, top mod m)`.

{{code: NT-07/floorsum.teach.cpp region=solve}}

This is the same function as `floor_sum` in the AtCoder Library. [[NT-06.06]] introduces it. Here the point is what you can do with it.

### Why it works

**Steps 1 and 2.** `⌊(a·i + b)/m⌋ = i·⌊a/m⌋ + ⌊b/m⌋ + ⌊((a mod m)·i + (b mod m))/m⌋`, because whole numbers may be taken out of the rounding.

**Step 4: turning.** Let `Y = ⌊top/m⌋`. That is the height just **behind** the last column. We count the tiles `(i, j)` with `0 ≤ i < n` and `1 ≤ j ≤ (a·i + b)/m`. For a fixed row `j`, the condition is `i ≥ (m·j − b)/a`. So the row contains `n − ⌈(m·j − b)/a⌉` tiles. Number the rows from above: `j = Y − k` with `k = 0, 1, …`. With `top = m·Y + r` a short calculation gives for the row `k` exactly `⌊(m·k + r)/a⌋` tiles. The top row `k = 0` has `⌊r/a⌋` tiles. That is `S(Y, a, m, r)`.

**In one breath.** Whole parts out, then count the rest from the side.

**Check on the tiny example.** `top = 27`, `Y = 2`, `r = 7`. New: `S(2, 6, 10, 7)`. Steps 1 and 2: `1·1 + 2·1 = 3`, and the rest `S(2, 6, 4, 1)` with `top = 9`: `Y = 1`, `r = 3`, `S(1, 4, 6, 3)` = `⌊3/4⌋ = 0`. Together 3. ✓

### What it costs

`O(log m)` rounds, as in Euclid's algorithm. For `m = 10^9` at most about 45.

### Example problem E1: the tiles

> **Problem.** Print `Σ for i = 0 … n − 1 of ⌊(a·i + b)/m⌋`.
>
> Limits in the local tests: small values. The same code handles `n, m ≤ 10^9`.
>
> Example: `4 10 6 3` gives 3; `n = 0` gives 0.

**From first reading to a plan.** A sum with rounded fractions and a linear numerator. `n` too large for a loop. Look whether your sum can be brought into this form. That is most of the work.

**Testing.** Term by term. Cases with `a = 0`, `b = 0`, `m = 1` and `a ≥ m` belong in the tests.

{{code: NT-07/floorsum.contest.cpp region=snippet}}

### Disguises

**A sum of remainders.** `x mod m = x − m·⌊x/m⌋`. So `Σ ((a·i + b) mod m) = Σ (a·i + b) − m·S`.

**How many remainders lie in a range?** For `0 ≤ l ≤ r < m`, the condition "`x mod m` is between `l` and `r`" can be written as a difference of two rounded values:

`⌊(x + m − l)/m⌋ − ⌊(x + m − r − 1)/m⌋` is 1 if it holds, and otherwise 0.

So the number of `i` is the difference of two floor sums. Example: `a = 3`, `b = 0`, `m = 7`, `n = 7`: the remainders are 0, 3, 6, 2, 5, 1, 4. Between 2 and 4 are three.

**Points under a line.** The number of points with whole coordinates in a triangle with the corners (0, 0), (A, 0), (0, B): for each `x`, there are `⌊(B·(A − x))/A⌋ + 1` points. That is a floor sum plus a constant.

**The smallest remainder.** "The smallest value of `(a·i + b) mod m` for `i < n`": search for the limit `v` with binary search and count how many remainders are at most `v`. That costs `O(log² m)`. There is also a direct method with one pass of Euclid's algorithm.

**The first hit.** "The smallest `i` with `(a·i + b) mod m` between `l` and `r`": binary search over `n`, with the count as the test.

> [!pause] Quick check
> A clock hand jumps by 7 minutes per step on a dial with 60 minutes, starting at 0. How do you count the steps `i < n` at which it stands in the first quarter (0 to 14)?
>
> <details class="answer">
> <summary>Answer</summary>
>
> `a = 7`, `m = 60`, `l = 0`, `r = 14`: `S(n, 60, 7, 60) − S(n, 60, 7, 45)`.
>
> </details>

### Two disguises worked out

**The clock.** The hand jumps by 7 on a dial with 60 minutes. For `i = 0 … 17` it stands at 0, 7, 14, 21, 28, 35, 42, 49, 56, 3, 10, 17, 24, 31, 38, 45, 52, 59. In the first quarter: 0, 7, 14, 3 and 10, that is five times. With floor sums: `S(18, 60, 7, 60) − S(18, 60, 7, 45) = 5`. ✓ For `n = 10^9` steps, nobody can make the list, but the formula takes the same 5 or so rounds.

**The triangle.** The corners are (0, 0), (10, 0) and (0, 3). The columns `x = 0 … 10` contain `⌊3(10 − x)/10⌋ + 1` points. Turn the order of the columns round: `Σ for i = 0 … 10 of ⌊3i/10⌋ + 11`. The values `⌊3i/10⌋` are 0, 0, 0, 0, 1, 1, 1, 2, 2, 2, 3, with the sum 12. So there are 23 points. Pick's theorem confirms it: the area is 15, and on the border lie `10 + 3 + 1 = 14` points, so `15 + 14/2 + 1 = 23`. ✓

### Weighted versions

`Σ i·⌊(a·i + b)/m⌋` and `Σ ⌊(a·i + b)/m⌋²` can be computed in the same way. All three sums then refer to each other when the picture is turned: a tile in column `i` and row `j` is weighted with `i` before and with `j` afterwards. So one computes the three together, round by round.

There is a more general view. Draw the ramp as a sequence of moves: "one column to the right" and "one row up". The sequence for the line has a self-similar structure. Give each move an operation that can be combined (for example a matrix), and compute the product of the whole sequence with Euclid's steps and fast powers. This solves all weighted versions with one program, and even sums such as `Σ x^i·y^⌊(a·i+b)/m⌋`.

### Where the picture breaks

> [!picture] Where the wall differs
> The ramp must be straight and rise to the right.
>
> | The picture suggests | What is true |
> |---|---|
> | falling ramps are the same | for negative `a` or `b` first shift: `a = a mod m` with a non-negative remainder, and correct the sum |
> | curved roofs work too | for `⌊√i⌋` or `⌊n/i⌋` there are other methods ([[NT-04.07]]) |
> | half tiles count half | only whole tiles count |
> | turning the picture turns the line | the rows are also numbered from above; without this the formula for `r` is wrong |

### Mistakes and misconceptions

> [!watch] Overflow in `a·n + b`
> With `a < m ≤ 10^9` and `n ≤ 10^9`, `top` is below `10^18 + 10^9`. With `m` up to 10^12 it no longer fits. Then use 128 bits.

> [!watch] Overflow of the result
> `n(n − 1)/2·⌊a/m⌋` for `n = a = 10^9` and `m = 1` is `5·10^26`. The program computes modulo 2^64 without a warning. The library function requires `n < 2^32`, `m < 2^32`, and its result is only right modulo 2^64.

> [!watch] Negative values with C++ division
> `(−3)/2` is −1, but the floor is −2. Replace `a` by `a + k·m` and subtract `k·n(n − 1)/2`.

> [!watch] Counting i from 1
> The formula runs from 0 to `n − 1`. For `i = 1 … n`, use `b + a` in place of `b`.

> [!watch] Swapping without the new b
> Only `swap(m, a)` with the old `b` counts a shifted picture. `n` and `b` come from `top`.

> [!watch] Counting the points on the line by mistake
> For the line `y = i` and "strictly below", at `i = 3` only `y = 1, 2` count, but `⌊3/1⌋` gives 3. For strictly below use `⌊(a·i + b − 1)/m⌋`. A line without lattice points hides the error, so test one with them.

> [!watch] Range of remainders with l > r
> If the wanted range runs over 0, for example 50 to 10 on the dial, split it or count the complement.

### Check yourself

**1. Compute by hand.** `S(3, 4, 6, 1)`: the terms are `⌊1/4⌋, ⌊7/4⌋, ⌊13/4⌋`.

<details class="answer">
<summary>Answer</summary>

`0 + 1 + 3 = 4`: a quarter, seven quarters and thirteen quarters, each rounded down.

</details>

**2. Compute by hand.** The sum of `(3i mod 7)` for `i = 0 … 6`.

<details class="answer">
<summary>Answer</summary>

All remainders 0 to 6 occur once: 21.

</details>

**3. Predict.** How many rounds does `m = 1` need?

<details class="answer">
<summary>Answer</summary>

One. `a mod 1 = 0` and `b mod 1 = 0`, so `top = 0 < 1`.

</details>

**4. True or false.** The number of rounds depends on `n`.

<details class="answer">
<summary>Answer</summary>

Hardly: it is limited by Euclid's algorithm on `a` and `m`. A small `n` can end it earlier.

</details>

**5. Find the bug.** For "remainder at most r" a program computes `S(n, m, a, b + m) − S(n, m, a, b + r)`.

<details class="answer">
<summary>Answer</summary>

The second term must have `b + m − r − 1`. Test with `x = 0`, `r = 0`, `m = 2`: `1 − ⌊(0 + 1)/2⌋ = 1` ✓, but the wrong version gives `1 − 0 = 1` here too. With `x = 1`, `r = 0`: right `1 − 1 = 0`, wrong `⌊3/2⌋ − ⌊1/2⌋ = 1`.

</details>

**6. What changes if.** `i` runs only over the even numbers?

<details class="answer">
<summary>Answer</summary>

Put `i = 2k`: `a` becomes `2a`, and `n` is halved, rounded up.

</details>

**7. Explain it back.** Why do `a` and `m` exchange their roles?

<details class="answer">
<summary>Answer</summary>

Seen from the side, the ramp rises by `m` where it rose by `a` before. Slope `a/m` becomes `m/a`.

</details>

### Change one thing

You want `Σ ⌈(a·i + b)/m⌉` with rounding up. Predict the change.

`⌈x/m⌉ = ⌊(x + m − 1)/m⌋` for whole `x`. So use `b + m − 1` in place of `b`.

### Quick recap

- Take out whole parts, then count from the side: `(a, m)` becomes `(m, a mod m)`.
- `O(log m)` rounds.
- Remainders and conditions on remainders turn into differences of floor sums.
- Points under straight lines are floor sums.
- Watch the 64-bit limits and negative values.

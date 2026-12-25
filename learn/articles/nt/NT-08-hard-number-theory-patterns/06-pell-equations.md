---
id: NT-08.06
title: "Pell equations"
level: L8
hard: false
prereqs: [NT-08.05]
cues: ["Pell equation", "continued fraction of square root", "fundamental solution", "recurrence of solutions", "x^2 - D y^2 = 1"]
---

> [!story] The square parade
> A drill sergeant has `D` equal square blocks of soldiers and one spare soldier. Together they should form one big square.
>
> Trying block sizes one after another works when the answer is small, but for some values of `D` the first block that works is enormous. The sergeant follows a chain of better and better fractions for the square root instead.

**Pell's equation** `x^2 - D y^2 = 1` has infinitely many solutions when `D` is not a square. The smallest comes from the **continued fraction** of `sqrt(D)`, and it generates all the others.

### The picture: a ladder of solutions

> [!picture] One solution builds all
> Multiplying by the smallest solution climbs the ladder.
>
> | On the parade ground | In the program |
> |---|---|
> | D blocks and one spare | D y^2 + 1 |
> | the big square | x^2 |
> | better fractions | convergents x over y |
> | first success | fundamental solution |
> | drilling again | multiply by it |

![One search, then a recurrence.](img/pell.svg)

### The idea in plain words

The equation `x² − D·y² = 1` says that `x²` is almost exactly `D·y²`. So the fraction `x/y` is an extremely good approximation of `√D`. Continued fractions produce such fractions, one after the other, and call them convergents. For `D = 2` they begin with 1/1 and 3/2. The second one already fits: `9 − 2·4 = 1`.

Since `x/y` must be extremely close to `sqrt(D)`, it has to be a convergent. Generate convergents until one satisfies the equation.

### A tiny example by hand

`D = 7`: convergents `2/1, 3/1, 5/2, 8/3`.

> [!pause] Before the table: predict
> Which is first to give 1?

> [!pause] Predict first
> What happens when D is a perfect square?

<details class="answer">
<summary>Then check</summary>

Only x = 1, y = 0: two squares never differ by one otherwise.

</details>

{{trace: NT-08/pell.trace.md}}

`8^2 - 7·3^2 = 64 - 63 = 1`.

### The precise version

With `a0 = floor(sqrt(D))`, iterate `m = d a - m`, `d = (D - m^2)/d`, `a = (a0 + m)/d`, and update convergents `h = a h + h1`, `k = a k + k1` until `h^2 - D k^2 = 1`.

{{code: NT-08/pell.teach.cpp region=solve}}

Rules to remember:

1. **Reject squares first.**
2. **Exact integers only.**
3. **Expect huge answers** for some D.
4. **Powers give the rest.**

### Why it works

**In one breath.** A solution is an unusually good rational approximation of the square root, and only convergents are that good.

**In more detail.** From `x^2 - D y^2 = 1` we get `x/y - sqrt(D) = 1/(y^2 (x/y + sqrt(D)))`, which is below `1/(2 y^2)`. A theorem of Legendre says any fraction that close to a number is one of its convergents. The expansion of a square root is periodic, and at the end of a period the value `h^2 - D k^2` is `+1` or `-1`; after one more period if needed it is `+1`. If `(x1, y1)` is smallest, then `(x1 + y1 sqrt(D))^k` gives solutions, because the norm `x^2 - D y^2` multiplies, and there are no others: any solution between two powers could be divided down to one smaller than the smallest.

**Check on the tiny example.** Squaring `8 + 3 sqrt(7)` gives `127 + 48 sqrt(7)`, and `127^2 - 7·48^2 = 16129 - 16128 = 1`. ✓

### What it costs

The period is `O(sqrt(D) log D)` terms. The numbers, however, grow exponentially in the period.

### Example problem E1: smallest parade

> **Problem.** Print the smallest positive solution, or `0 0` when `D` is a square.
>
> Limits: `D ≤ 60` in the tests.
>
> Example: `D = 4` gives `0 0`.

**Plan.** Walk the convergents.

**Testing.** Compared with trying `y = 1, 2, 3, ...` and testing for a square.

**Contest version.**

{{code: NT-08/pell.contest.cpp region=snippet}}

### The k-th solution

Treat `x + y sqrt(D)` as a pair and multiply pairs: `(a + b r)(c + e r) = (a c + D b e) + (a e + b c) r`. Fast powering then gives the k-th solution modulo `M` for huge `k`. Equivalently `x(k+1) = x1 x(k) + D y1 y(k)` and `y(k+1) = x1 y(k) + y1 x(k)`, a two by two matrix, and both sequences satisfy `s(k+1) = 2 x1 s(k) - s(k-1)`.

{{code: NT-08/pellk.teach.cpp region=solve}}

### Negative Pell

`x^2 - D y^2 = -1` has solutions only when the period of the expansion is odd. For `D = 2` the pair `(1, 1)` works, and squaring `1 + sqrt(2)` gives `3 + 2 sqrt(2)`, the fundamental solution of the positive equation. For `D` divisible by a prime of the form `4k + 3` there is never a solution, since `-1` is not a square modulo that prime.

### General right side

For `x^2 - D y^2 = N`, find all basic solutions with small `y`, then multiply each by powers of the unit `x1 + y1 sqrt(D)`. Every solution arises this way. The bound on the basic `y` is about `y1 · sqrt(|N| / (2 (x1 + 1)))`.

### Disguised Pell equations

Triangular numbers that are also squares satisfy `m(m+1)/2 = n^2`, which becomes `(2m+1)^2 - 8 n^2 = 1`. Balanced sums, where `1 + ... + (k-1)` equals `(k+1) + ... + n`, lead to the same equation. Probability puzzles such as two blue discs drawn with chance exactly one half give `x^2 - 2 y^2 = -1`. The technique is always to complete the square and look for the form.

### Size warning

For `D = 61` the smallest solution has `x = 1766319049`, and for `D = 661` it has 38 digits, beyond 64 bits. The code here returns correct results only while the values fit; in a contest either the statement limits `D` or `k`, or it asks for the answer modulo a number, or big integers are needed.

### Why the recurrence terminates quickly

The pair `(m, d)` always satisfies `0 ≤ m < sqrt(D)` and `0 < d < 2 sqrt(D)`, so there are finitely many states and the expansion must repeat. The period ends when the term equals `2 a0`. All arithmetic on `m, d, a` stays small; only the convergents grow.

### Checking results

When the numbers overflow, the test `h^2 - D k^2 = 1` can still pass by accident in wrapped arithmetic. Verify modulo two different primes, or use a wider type for the check, whenever `D` is not tightly bounded.

### Worked example: nearly equal legs

Find right triangles whose legs are consecutive whole numbers, such as 3, 4, 5.

From `a² + (a+1)² = c²`, multiply by 2 and complete the square: `(2a + 1)² + 1 = 2c²`. With `x = 2a + 1` that is `x² - 2c² = -1`, a negative Pell equation.

The smallest solution is `(1, 1)`, a flat triangle with `a = 0`. The step to the next one multiplies by `3 + 2√2`:

`x' = 3x + 4c`, `c' = 2x + 3c`.

| `x` | `c` | triangle |
|:---:|:---:|:---:|
| 1 | 1 | 0, 1, 1 |
| 7 | 5 | 3, 4, 5 |
| 41 | 29 | 20, 21, 29 |
| 239 | 169 | 119, 120, 169 |

Check the last one: `14161 + 14400 = 28561 = 169²`. ✓

The numbers grow by a factor of almost 6 per step. So below `10^18` there are only about 24 such triangles, and a loop lists them all. This is the typical course of these problems: complete the square, recognise the equation, find the smallest solution, and climb.

Before you climb, always verify the first solution by inserting it into the original statement.

### Where the picture breaks

> [!picture] Where the parade differs
> Soldiers are not negative.
>
> | The picture says | What to remember |
> |---|---|
> | one spare soldier | other right sides need more basic solutions |
> | first block size found by trying | it can be astronomically large |
> | any D | squares have no solution |
> | one answer | there are infinitely many |

### Mistakes and misconceptions

> [!watch] Computing the terms from a decimal root
> Each step takes `1 / (x - floor(x))`, which enlarges the rounding error. After about 15 to 20 terms a `double` gives wrong terms. Use the whole-number recurrence for `(m, d, a)`; it is exact and needs only `floor(√D)`.

> [!watch] Forgetting that `D` can be a square
> For `D = 9` the root is exactly 3 and the fraction part is 0, so the next step divides by zero. The equation `x² - 9y² = 1` has only `(1, 0)`. Test `r · r == D` before the loop.

> [!watch] Overflow when testing a convergent
> For `D = 61` the smallest solution has `x = 1,766,319,049`, so `x²` is about 3·10^18, just inside 64 bits. For `D = 109` it has 15 digits and the square does not fit. Use `__int128`, or read the answer from the period instead of testing.

> [!watch] Stopping at -1
> For `D = 2` the first convergent is 1/1, with `1 - 2 = -1`. It solves the equation with -1 on the right, not with 1. Go on: 3/2 gives `9 - 8 = 1`. Test for exactly +1.

> [!watch] Adding two solutions
> From (3, 2) for `D = 2` you may guess (6, 4) as the next one, but `36 - 32 = 4`. Solutions multiply: `(3 + 2√2)² = 17 + 12√2`, and `289 - 288 = 1`.

> [!watch] Starting the convergents with the wrong pairs
> The recurrence `h = a · h₁ + h₂` needs two starts: `(h, k) = (1, 0)` and `(a₀, 1)`. With `(0, 1)` instead of `(1, 0)` the second convergent of `√7` is not 3/1, and nothing ever gives 1. Check the first two values by hand.

> [!watch] Expecting a small answer for a small `D`
> `D = 60` has the solution (31, 4). `D = 61` needs `y = 226,153,980`. A loop over `y` finds the first at once and the second after a very long time. The size depends on the length of the period, not on `D`.

### Check yourself

**1. Predict.** Smallest solution for D = 2.

<details class="answer">
<summary>Small</summary>

(3, 2), since `9 - 2 · 4 = 1`.

</details>

**2. True or false.** D = 9 has a solution with y > 0.

<details class="answer">
<summary>Square</summary>

False. `x² - 9y² = (x - 3y)(x + 3y) = 1` forces both factors to be equal, so `y = 0`.

</details>

**3. Find the bug.** x2 = 2 x1, y2 = 2 y1.

<details class="answer">
<summary>Pairs multiply</summary>

Doubling is not allowed. Square the number `x₁ + y₁√D`: `x₂ = x₁² + D · y₁²` and `y₂ = 2 · x₁ · y₁`.

</details>

**4. What changes if....** right side is -1?

<details class="answer">
<summary>Period</summary>

Then there is a solution only if the period of the continued fraction has odd length, as for `D = 2`.

</details>

**5. Compute by hand.** Second solution for D = 3.

<details class="answer">
<summary>Square of 2 + r</summary>

(7, 4). The first is (2, 1), and `(2 + √3)² = 7 + 4√3`; check `49 - 48 = 1`.

</details>

**6. Explain it back.** Why convergents?

<details class="answer">
<summary>Closeness</summary>

From `x² − D y² = 1` follows that `x/y` differs from `√D` by less than `1/(2y²)`. By a theorem of Legendre, only convergents come that close.

</details>

**7. Cost.** k = 10^18 modulo M?

<details class="answer">
<summary>Powering</summary>

About 60 squarings, and up to 60 further multiplications of pairs, because `10^18 < 2^60`. Each one takes a few multiplications modulo `M`.

</details>

### A contest walk-through

A statement asks for the smallest `n > 1` such that the sum `1 + 2 + ... + n` is a perfect square, then the k-th such `n` modulo a prime. From `n(n+1)/2 = s^2` we get `(2n+1)^2 - 8 s^2 = 1`. The fundamental solution for `D = 8` is `(3, 1)`, giving `n = 1`; the next powers give `(17, 6)`, `n = 8`, and `(99, 35)`, `n = 49`. So the k-th value is `(x_k - 1)/2`, computed with pair powering modulo the prime and a modular inverse of 2. The whole problem is the change of variable; the rest is twenty lines that are already tested.

### A full trace for D = 13

Here `a0 = 3`. The terms after it are 1, 1, 1, 1, 6 and then repeat, a period of five. The convergents are `3/1, 4/1, 7/2, 11/3, 18/5`, with values of `h^2 - 13 k^2` equal to `-4, 3, -3, 4, -1`. The last one solves the negative equation, because the period is odd. Continuing through a second period gives `119/33, 137/38, 256/71, 393/109, 649/180`, and `649^2 - 13·180^2 = 421201 - 421200 = 1`. Squaring `18 + 5 sqrt(13)` gives the same pair, `649 + 180 sqrt(13)`, which is a good check of both facts at once.

### Reading the loop

Three small numbers drive the expansion: `m`, `d` and `a`. They describe the current tail `(sqrt(D) + m)/d`, and `a` is its integer part. The big numbers `h` and `k` are only accumulators. Each round computes the next small triple and then pushes `a` into both convergent sequences. The loop condition tests the newest pair before doing more work, so it stops on the first success, which is the smallest solution because convergent denominators only increase.

### Testing

Compare with a brute force over `y` for small `D`, as the tests here do, and include squares, `D = 2`, and one value with an odd period such as 13. For larger `D` the brute force is too slow, so verify the identity itself in a wider type and check that the period-based answer is a solution.

### Matrix view and periods modulo a number

The step from one solution to the next is the matrix with rows `(x1, D·y1)` and `(y1, x1)`. Its determinant is `x1^2 - D·y1^2 = 1`, so the matrix is invertible modulo every `M`, and the sequence of solutions modulo `M` is purely periodic: it returns to `(1, 0)`. That answers questions of the form which solution index is divisible by a number: find the first `k` with `y(k)` zero modulo `M`, then every multiple of `k` works too. The same invertibility lets the index run backwards, giving the conjugate solutions with negative `y`, which completes the picture of all integer points on the curve with `x` positive.

### Change one thing

Find the largest solution with `x ≤ 10^18`. Predict. Climb the recurrence while the next value still fits.

### Variants and extensions

- **Negative Pell.** `x² − n·y² = −1` has solutions exactly if the period of the continued fraction of `√n` is odd. For `n = 2`: `1² − 2·1² = −1`.
- **Other right sides.** For `x² − n·y² = c`, find the small solutions by search. Multiplying by the basic solution gives all others.
- **Square triangular numbers.** `k(k + 1)/2 = y²` becomes `(2k + 1)² − 2(2y)² = 1`. The first are 1, 36 and 1225.
- **Matrix.** `(x, y)` goes to `(x₁x + n·y₁y, y₁x + x₁y)`. Matrix powers give the `k`-th solution modulo a prime ([[ALG-01.02]]).

### What to practise next

- Expand the square root of 13.
- Code the walk.
- Then take the practice pack.

### Quick recap

- Convergents of the root.
- Stop at plus one.
- Powers give all.
- Mind the size.

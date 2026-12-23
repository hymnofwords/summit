---
id: MTH-03.05
title: "Finite calculus and summation by parts"
level: L5
hard: false
prereqs: [MTH-03.04]
cues: ["finite calculus", "forward difference", "falling power", "falling factorial", "discrete derivative", "discrete integral", "summation by parts", "Abel summation", "sum of i * 2^i", "sum of harmonic numbers", "difference table", "guess a polynomial", "Newton forward difference", "indefinite sum", "product rule for differences", "closed form for a sum"]
---

### Calculus with steps instead of slopes

Calculus has two partners: the **derivative**, which measures how fast a function changes, and the **integral**, which adds up the changes. They undo each other. A sum and a difference are the same pair in the world of whole numbers. Taking the **difference** `f(x + 1) − f(x)` tells you the change in one step. Adding up differences from `a` to `b − 1` gives `f(b) − f(a)`, which is the telescoping sum of [[MTH-03.03]].

**Finite calculus** takes this analogy seriously. It gives rules for differences that look like the rules for derivatives, and rules for sums that look like the rules for integrals. With them, you can find closed forms for sums that no single trick covers: `Σ i · 2^i`, `Σ H_k`, `Σ i² 2^i`, and many more. The method is also the main tool for guessing the formula behind a table of numbers, which is a common situation when you spot a pattern by running small cases.

This section is more advanced than the earlier ones. It assumes you are comfortable with telescoping and with the sum formulas of [[MTH-03.02]]. The reward is that sums with weights, such as `i` times a power of two, stop being puzzles.

> [!picture]
> **Everyday picture: a bathtub with a depth gauge and a tap meter.** A bathtub has a gauge that shows the water depth at the end of each minute. Beside the tap, a meter shows how much water ran in during each minute. The meter reading for minute `x` is the **difference** of two gauge readings: depth after minus depth before. To know how much the depth changed between minute 0 and minute 6, you add up the six meter readings. The gauge and the meter hold the same information, one as running totals and the other as changes.
>
> | At the bathtub | In finite calculus |
> |---|---|
> | depth gauge at minute `x` | the function `f(x)` |
> | meter reading for minute `x` | the difference `Δf(x) = f(x + 1) − f(x)` |
> | adding up the readings | the sum `Σ Δf(x)` |
> | total change in depth | `f(b) − f(a)`, the fundamental theorem |
> | knowing the readings, finding the depth | the **indefinite sum**, like an antiderivative |
> | depth growing like `x²` | meter readings 1, 3, 5, 7, … |

![Two rows of numbers for minutes zero to six. The top row is the depth 0, 1, 4, 9, 16, 25, 36, and the bottom row is the water added in each minute, 1, 3, 5, 7, 9, 11. A note says adding the bottom row gives 36, the change in depth, and that summing undoes differencing like integrals undo derivatives.](img/bathtub.svg)

### The idea in plain words

**The difference.** For a function `f` on the integers, define `Δf(x) = f(x + 1) − f(x)`. It plays the role of the derivative.

**The fundamental theorem.** Adding the differences from `a` to `b − 1` telescopes: `Σ_{x=a}^{b−1} Δf(x) = f(b) − f(a)`. Note the half-open range: the sum stops at `b − 1`. This is the same pairing of `f` and `Δf` as the gauge and the meter.

**A problem with ordinary powers.** For derivatives, `d/dx x^k = k x^(k−1)`, which makes the integral of `x^k` easy. For differences, `Δ x² = (x + 1)² − x² = 2x + 1`, which is not a clean multiple of `x`. Ordinary powers are not the natural objects here.

**Falling powers fix this.** Define the **falling power**

`x^(k) = x(x − 1)(x − 2)…(x − k + 1)`  (k factors).

For example, `x^(3) = x(x − 1)(x − 2)`. Then

`Δ x^(k) = k · x^(k−1)`.

Check for `k = 2`: `(x + 1)x − x(x − 1) = x[(x + 1) − (x − 1)] = 2x` ✓. The reason: `(x + 1)^(k)` and `x^(k)` share the factors `x, x − 1, …, x − k + 2`. Factor those out, and what remains is `(x + 1) − (x − k + 1) = k`.

Reading the rule backwards gives the sum:

`Σ_{x=0}^{n−1} x^(k) = n^(k+1) / (k + 1)`.

To sum an ordinary power such as `x²`, first write it as a mix of falling powers: `x² = x^(2) + x^(1)`, and `x³ = x^(3) + 3x^(2) + x^(1)`. Then each part sums by the rule above.

**Exponentials.** `Δ c^x = c^(x+1) − c^x = (c − 1)c^x`. So `Σ_{x=0}^{n−1} c^x = (c^n − 1)/(c − 1)`, the geometric sum of [[MTH-03.01]]. For `c = 2`, `Δ 2^x = 2^x`: the power of two is its own difference.

**The product rule.** `Δ(u v)(x) = u(x + 1)v(x + 1) − u(x)v(x)`. Add and subtract `u(x)v(x + 1)`:

`Δ(uv) = u(x) Δv(x) + v(x + 1) Δu(x)`.

Sum both sides from `0` to `n − 1`. The left side telescopes to `u(n)v(n) − u(0)v(0)`. Moving one term across gives **summation by parts**:

`Σ_{x=0}^{n−1} u(x) Δv(x) = u(n)v(n) − u(0)v(0) − Σ_{x=0}^{n−1} v(x + 1) Δu(x)`.

It is the discrete cousin of integration by parts. Its purpose is to trade a hard sum for an easier one, by moving the difference from `v` to `u`. Choose `u` so that `Δu` is simpler than `u`, such as `u(x) = x` (then `Δu = 1`), and choose `v` so that `Δv` is the part of the term you can sum.

### The precise version

Falling powers and the difference rule, in code:

{{code: MTH-03/finite.cpp region=falling-power}}

{{code: MTH-03/finite.cpp region=difference-rule}}

The program checks `Δ x^(k) = k x^(k−1)` for `k` up to 6 and `x` from −10 to 30. The trace shows the case `k = 3`: for `x = 3`, `x^(3) = 6`, and the difference is `24 − 6 = 18 = 3 · 6`.

The sum rule:

{{code: MTH-03/finite.cpp region=sum-falling}}

The program checks it against a loop for `k` up to 5 and `n` up to 25.

Ordinary power sums follow from the change of basis:

{{code: MTH-03/finite.cpp region=power-by-falling}}

For `n = 100`, the sum of `x²` for `x < 100` is 328,350, and the sum of cubes is 24,502,500. Both match the formulas of [[MTH-03.02]], now derived without the perturbation trick. Note the range: `x` from 0 to `n − 1`, as the fundamental theorem has it.

Summation by parts, applied to `Σ i · 2^i`:

{{code: MTH-03/finite.cpp region=parts-by-hand}}

Take `u(i) = i`, so `Δu = 1`, and `v(i) = 2^i`, so `Δv = 2^i`. Then

`Σ_{i<n} i · 2^i = n · 2^n − 0 − Σ_{i<n} 2^(i+1) · 1 = n 2^n − 2(2^n − 1) = (n − 2) 2^n + 2`.

And the harmonic sums:

{{code: MTH-03/finite.cpp region=harmonic-parts}}

Here `u(k) = H_k` has `Δu = 1/(k + 1)`, and `v(k) = k` has `Δv = 1`. Then

`Σ_{k<n} H_k = n H_n − Σ_{k<n} (k + 1) · 1/(k + 1) = n H_n − n`.

{{trace: MTH-03/finite.trace.md}}

The trace table for `Σ i 2^i` gives 2, 10, 34, 8194 for `n = 2, 3, 4, 10`, each equal to `(n − 2)2^n + 2`; for `n = 40` it is 41,781,441,855,490. The harmonic table gives `Σ_{k<10} H_k = 19.289683`. The last line says the by-parts identity itself held for 500 random pairs of sequences.

### Example 1 · Power sums from falling powers

Find `0² + 1² + … + 9²` without the formula of [[MTH-03.02]]. Write `x² = x^(2) + x^(1)`. Then the sum over `x < 10` is

`10^(3)/3 + 10^(2)/2 = (10 · 9 · 8)/3 + (10 · 9)/2 = 240 + 45 = 285`.

Check: `0 + 1 + 4 + 9 + 16 + 25 + 36 + 49 + 64 + 81 = 285` ✓.

For cubes, `x³ = x^(3) + 3x^(2) + x^(1)`. The sum over `x < 10` is `10^(4)/4 + 3 · 10^(3)/3 + 10^(2)/2`. Here `10^(4) = 10 · 9 · 8 · 7 = 5040`, so the first part is 1260. The second is `3 · 720/3 = 720`. The third is 45. The total is `1260 + 720 + 45 = 2025`, which matches the trace and equals `45²`.

Why the conversions have these coefficients: `x^(2) + x^(1) = x(x − 1) + x = x²` ✓, and `x^(3) + 3x^(2) + x^(1) = x(x − 1)(x − 2) + 3x(x − 1) + x = x³ − 3x² + 2x + 3x² − 3x + x = x³` ✓. The coefficients (1, 3, 1 for cubes; 1, 7, 6, 1 for fourth powers) are the Stirling numbers of the second kind. You do not need to memorise them: solve for them by matching small values of `x`.

### Example 2 · A sum with a weight

`S = 1·2 + 2·4 + 3·8 + 4·16 + 5·32`: the terms `i · 2^i` for `i = 1 … 5`. It is neither arithmetic nor geometric. Use the formula from by-parts for `i < n` with `n = 6` (the term `i = 0` is zero): `(6 − 2) · 2⁶ + 2 = 4 · 64 + 2 = 258`. Direct: `2 + 8 + 24 + 64 + 160 = 258` ✓.

A second route, the shifting trick from [[MTH-03.01]], gives the same: let `S = Σ i 2^i`, so `2S = Σ i 2^(i+1)`. Subtract: `S − 2S = Σ 2^i − n 2^n`, and the right side is a geometric sum. By parts is the systematic version of this shift, and it still works when the shifting trick fails, for example with `i² 2^i`.

For that sum, apply by parts twice. With `u = i²`, `Δu = 2i + 1`, `v = 2^i`: `Σ i² 2^i = n² 2^n − Σ 2^(i+1)(2i + 1)`. The new sum has the form `Σ (linear) · 2^i`, which the previous example handles.

### Example 3 · Adding up harmonic numbers

What is `H_0 + H_1 + … + H_9`? By the formula `n H_n − n` with `n = 10`: `10 · 2.928968 − 10 = 19.28968`. The trace gives 19.289683 ✓.

This kind of sum appears in the analysis of algorithms. For instance, the expected cost of inserting `n` random keys into a simple structure often has the form `Σ H_k`. The closed form turns a double harmonic sum into a single term.

The proof by parts is worth studying once, because the choice of `u` and `v` is the whole skill. Here `H_k` is the factor whose **difference** is simple (`1/(k + 1)`), while `1` is the factor that is easy to **sum** (to `k`). When the other factor, `v(k + 1) = k + 1`, multiplies `Δu = 1/(k + 1)`, they cancel to 1. That cancellation is what makes the right side easy.

### Example problem E1: Doubling pay

> **Problem.** A company pays in rounds numbered 0, 1, …, `n − 1`. In round `i`, `2^i` workers each receive `i` coins. For a given `n` with `1 ≤ n ≤ 50`, print the total number of coins paid.

**Plan.**
1. The total is `Σ_{i<n} i · 2^i`. A loop over `i` is fast for `n ≤ 50`, but a closed form is the point of the exercise and scales to much larger `n` when the answer is taken modulo a number.
2. The term has the shape `u(i) Δv(i)` with `u(i) = i` and `v(i) = 2^i`. Then `Δu = 1` and `Δv = 2^i`.
3. By parts: `Σ_{i<n} i · 2^i = n · 2^n − Σ_{i<n} 2^(i+1)`.
4. The remaining sum is geometric: `Σ_{i<n} 2^(i+1) = 2(2^n − 1)`.
5. The total is `n 2^n − 2^(n+1) + 2 = (n − 2) 2^n + 2`.

**Does it fit?** For `n = 50` the answer is `48 · 2⁵⁰ + 2 ≈ 5.4 · 10¹⁶`, far below the `long long` limit. The intermediate value `n · 2^n` is about `5.6 · 10¹⁶`, also safe. For `n = 58`, the answer is about `1.6 · 10¹⁹`, which does not fit in a signed 64-bit integer, so larger `n` needs `__int128` or a modulus.

The function in the code above (`sumITimesPow2`) uses `__int128` and checks the formula against a loop for `n` in 1, 2, 3, 4, 10 and 40. The trace lists them: for `n = 4` the total is 34, from rounds `0·1 + 1·2 + 2·4 + 3·8 = 34`.

**Contest version.** For a positive modulus `m`, compute `2^n mod m` by fast exponentiation. Reduce the coefficient `n − 2` too, normalising a negative remainder for `n = 0` or `1`. Use a wide enough product when evaluating `(n − 2) · 2^n + 2` modulo `m`. This formula needs no modular division.

> [!why]
> **Why the rules mirror calculus.** Calculus works because the derivative and the integral are inverses, and the product rule connects them. Finite calculus has the same three pieces: `Δ` and `Σ` undo each other (the fundamental theorem is telescoping), and the product rule `Δ(uv) = u Δv + v(x + 1) Δu` follows from adding and subtracting one term. Summation by parts is that product rule, summed. The only differences are the shift `v(x + 1)` instead of `v(x)`, and the half-open range ending at `n − 1`. Falling powers play the part of `x^k`, because they are the functions whose differences have the same simple form as `k x^(k−1)`.

### What it costs

| Task | By loop | By finite calculus |
|---|---|---|
| `Σ_{x<n} x^(k)` | `n` steps | constant, `n^(k+1)/(k + 1)` |
| `Σ x²`, `Σ x³` | `n` steps | constant, via falling powers |
| `Σ i · 2^i` | `n` steps | constant, plus a power |
| `Σ H_k` | `n` steps | constant, plus `H_n` |
| guessing a polynomial from a table | trial | a few difference rows |

The derivation costs thinking time, not run time. A formula found by finite calculus should always be **checked** against a brute-force loop for small `n`, because a missing shift or a wrong boundary is the usual mistake. The checks in the demo all pass.

Before replacing division by `k + 1` with multiplication by its modular inverse, check `gcd(k + 1, m) = 1`. For a prime modulus this excludes multiples of the prime. For a composite modulus some divisors still work. For instance, `3 · 3 ≡ 1` modulo 8. If the inverse does not exist, cancel factors in the exact integer expression first or choose a division-free recurrence as in [[MTH-03.01]].

### Where the picture breaks

- **A bathtub is continuous.** Real water changes by tiny amounts, and the meter would integrate. Here the changes happen in whole steps, and `x²` has difference `2x + 1`, not `2x`.
- **The gauge starts at zero.** A sum needs a start index. The constant of summation corresponds to the depth at the start, and the range `a … b − 1` is half-open.
- **Differences of ordinary powers are messy.** `Δ x³ = 3x² + 3x + 1`. Use falling powers when you want clean rules.
- **The meter does not know the future.** The product rule has a shift: `v(x + 1)` on the right side. Forgetting it is the classic error.
- **A transformation may leave another sum.** For instance, rewriting `1/i²` as a difference of consecutive reciprocals fails because `1/i − 1/(i + 1) = 1/(i(i + 1))`. Check the new summand algebraically before cancelling terms.

### Common mistakes

> [!watch]
> **Using** `v(x)` **instead of** `v(x + 1)` **in the by-parts formula.** Symptom: results off by a small correction. Cause: the product rule has the shift on one side. Fix: write `Σ u Δv = [uv] − Σ v(x + 1) Δu`.

> [!watch]
> **Mixing half-open and closed ranges.** Symptom: an answer one term too large or too small. Cause: the fundamental theorem sums up to `b − 1`. Fix: always state the range, and check `n = 1` and `n = 2`.

> [!watch]
> **Treating** `Δ x²` **as** `2x`. Symptom: sums that are close but wrong. Cause: that rule holds for derivatives. Fix: use `x² = x^(2) + x^(1)`.

> [!watch]
> **Skipping the check against a loop.** Symptom: a polished formula that fails the sample. Cause: a single sign or shift error. Fix: test `n = 0, 1, 2, 3` by hand and a random `n` by program.

> [!watch]
> **Choosing** `u` **and** `v` **the wrong way round.** Symptom: the new sum is harder than the old. Cause: `Δu` is more complicated than `u`. Fix: choose `u` to be the factor whose difference simplifies, such as a polynomial or a harmonic number.

> [!watch]
> **Dividing by** `(k + 1)` **modulo a composite number.** Symptom: wrong answers or a missing inverse. Cause: `k + 1` may share a factor with the modulus. Fix: divide first in exact integers when the numbers fit, or use a formula without division.

> [!watch] **Taking the difference of a product as a product of differences.** Symptom: `Δ(x · 2ˣ)` is taken as `1 · 2ˣ`. Cause: at `x = 1` the true value is `2 · 4 − 1 · 2 = 6`, not 2. Fix: use the product rule with its shift: `Δ(u v) = u(x) Δv(x) + v(x + 1) Δu(x)`. Here that is `1 · 2 + 4 · 1 = 6`.


### Check yourself

1. **Q1:** What is `Δ x^(4)`, and what is `Σ_{x=0}^{n−1} x^(2)`?

<details class="answer">
<summary>Show answer</summary>

`Δ x^(4) = 4 x^(3)`. And `Σ_{x<n} x^(2) = n^(3)/3 = n(n − 1)(n − 2)/3`. For `n = 5`: `5 · 4 · 3/3 = 20`, and directly `0 + 0 + 2 + 6 + 12 = 20` ✓.

</details>

2. **Q2:** Use falling powers to find `Σ_{x<6} x²`.

<details class="answer">
<summary>Show answer</summary>

`x² = x^(2) + x^(1)`, so the sum is `6^(3)/3 + 6^(2)/2 = 120/3 + 30/2 = 40 + 15 = 55`.

</details>

3. **Q3:** Find `Σ_{i<5} i · 2^i` by the formula and by hand.

<details class="answer">
<summary>Show answer</summary>

The formula gives `(5 − 2) · 2⁵ + 2 = 3 · 32 + 2 = 98`. By hand: `0 + 2 + 8 + 24 + 64 = 98` ✓.

</details>

4. **Q4:** In a difference table, the sequence 0, 1, 8, 27, 64 has first differences 1, 7, 19, 37. What are the second and third differences, and what does that say about the polynomial?

<details class="answer">
<summary>Show answer</summary>

The second differences are 6, 12, 18, and the third differences are 6, 6. The third differences are constant, so the sequence is a polynomial of degree 3 (it is `x³`).

</details>

5. **Q5:** Why does `Σ_{x=a}^{b−1} Δf(x) = f(b) − f(a)` stop at `b − 1`?

<details class="answer">
<summary>Show answer</summary>

The last term, for `x = b − 1`, is `f(b) − f(b − 1)`, which brings in `f(b)`. A term for `x = b` would bring in `f(b + 1)`. So the sum to `b − 1` ends at `f(b)`.

</details>

6. **Q6:** The first values of a sequence are 2, 5, 10, 17, 26. Which differences do you get, and what kind of formula does this suggest?

<details class="answer">
<summary>Answer</summary>

First 3, 5, 7, 9, then 2, 2, 2. The second differences are constant, so the formula is a polynomial of degree 2: `x² + 1`, beginning with `x = 1`.

</details>

### Variants and extensions

- **Difference tables.** For data that comes from a polynomial of degree `d`, the `d`-th differences are constant. This reveals the degree, and the Newton forward formula `f(x) = Σ C(x, k) Δ^k f(0)` recovers the whole polynomial.
- **Abel summation.** The same by-parts identity, written for sequences and partial sums, is used to estimate sums such as `Σ a_k / k` in number theory.
- **Higher differences.** `Δ² f = Δ(Δf)` gives `f(x + 2) − 2f(x + 1) + f(x)`, the discrete second derivative.
- **Stirling numbers.** The coefficients that convert powers to falling powers are the Stirling numbers of the second kind.
- **Rising powers.** `x^(k)` rising, `x(x + 1)…(x + k − 1)`, has the mirror rule for backward differences.
- **Generating functions.** A sum operator on sequences corresponds to multiplying by `1/(1 − z)`, which connects finite calculus to the power series methods.

### What to practise next

- **Drill 1:** by hand, build the difference table of `0, 1, 5, 14, 30, 55` (the sums of squares) and find which row is constant.
- **Drill 2:** use summation by parts to find `Σ_{i<n} i · 3^i`, then check the formula against a loop for `n ≤ 20` ([[CON-03.07]]).
- **Drill 3:** find a closed form for `Σ_{i<n} i² 2^i` by applying the by-parts step twice, and test it in code with `__int128`.

### Quick recap

- The difference `Δf(x) = f(x + 1) − f(x)` plays the role of the derivative, and a sum plays the role of the integral.
- The fundamental theorem is telescoping: `Σ_{x=a}^{b−1} Δf(x) = f(b) − f(a)`.
- Falling powers `x^(k)` satisfy `Δ x^(k) = k x^(k−1)`, so `Σ_{x<n} x^(k) = n^(k+1)/(k + 1)`.
- Write ordinary powers as falling powers first: `x² = x^(2) + x^(1)`.
- Summation by parts: `Σ u Δv = [uv] − Σ v(x + 1) Δu`. Pick `u` so that `Δu` is simpler.
- Always check a closed form against a loop for small `n`.

---
id: RARE-07.01
title: "Sums of powers through a few known values"
level: L8
hard: true
prereqs: [ALG-04]
cues: ["Lagrange interpolation", "sum of k-th powers", "Faulhaber", "polynomial from samples", "consecutive points interpolation"]
---

> [!story] The stacked oranges
> A grocer stacks oranges in square layers: one on top, then four, then nine. A buyer asks how many are in a pyramid a billion layers high. Adding layer by layer would outlast the fruit. The grocer counts four small pyramids, of heights zero to three, and from those four numbers alone answers for any height.

**Lagrange interpolation** rebuilds a polynomial from a few of its values. The sum `1^k + 2^k + … + n^k` is a polynomial in `n` of degree `k+1`, so `k+2` small sums decide it for **every** `n`, even `n = 10^18`.

### The picture: one switch per sample

> [!picture] Switches that act alone
> Each basis polynomial is 1 at its own sample and 0 at all other samples.
>
> | In the shop | In the mathematics |
> |---|---|
> | a small pyramid | a sample (x_i, y_i) |
> | a switch for that pyramid | basis polynomial L_i |
> | on at its own height | L_i(x_i) = 1 |
> | off at the other heights | L_i(x_j) = 0 |
> | mix the switches | P = Σ y_i L_i |

![The mix agrees with every sample, and only one polynomial of that degree can.](img/switches.svg)

### The idea in plain words

Build, for each sample, a polynomial that is `1` there and `0` at the other samples. Scale each by its sample value and add. The result passes through every sample. Because two polynomials of degree below `m` that agree at `m` points are identical, this **is** the polynomial we wanted.

### A tiny example by hand

Sum of squares from the samples `S(0)=0, S(1)=1, S(2)=5, S(3)=14`, asked at `n = 5`.

> [!pause] Before the table: predict
> The true value is 1+4+9+16+25. Which four weights will produce it?

> [!pause] Predict first
> How many samples does the sum of cubes need?

<details class="answer">
<summary>Then check</summary>

Five: the sum of cubes has the degree 4, and that needs `4 + 1` samples.

</details>

{{trace: RARE-07/sumpow.trace.md}}

The second trace asks the general formula for a parabola far from its samples.

{{trace: RARE-07/interp.trace.md}}

Each weight is a product of three fractions; they may be negative.

### The precise version

Given distinct `x_0 … x_{m−1}` and values `y_i`, the unique polynomial of degree below `m` is

`P(t) = Σ_i y_i · Π_{j≠i} (t − x_j)/(x_i − x_j)`.

For `S_k` take `m = k+2` and `x_i = i`. If `n < m` the sample itself is the answer, and the formula also returns it. All arithmetic is modulo a prime `p > k+2`, and `n` is reduced modulo `p` first, which is valid because a polynomial identity holds in the field.

{{code: RARE-07/sumpow.teach.cpp region=solve}}

Rules to remember:

1. **Degree first.** Count samples as degree plus one.
2. **Sum of k-th powers has degree k+1,** so take k+2 samples.
3. **Never divide by (t − i);** use prefix and suffix products.
4. **The sign of the denominator alternates** with m−1−i.
5. **Reduce n modulo p** before subtracting.

### Why it works

**In one breath.** A polynomial of degree below m has at most m−1 roots, so m values pin it down, and the basis switches write it out.

**In more detail.** **Existence.** `L_i(t) = Π_{j≠i}(t − x_j)/(x_i − x_j)` is defined because the `x` are distinct modulo `p`, so each denominator is non-zero and has an inverse. At `t = x_i` every fraction is 1. At `t = x_j` with `j ≠ i` the factor `(t − x_j)` is 0. Hence `Σ y_i L_i` takes value `y_j` at `x_j`.

**Uniqueness.** Let `P` and `Q` both have degree below `m` and agree at `m` points. Then `P − Q` has degree below `m` and `m` roots. Over a field a non-zero polynomial of degree `d` has at most `d` roots, so `P − Q` is zero. This needs a **prime** modulus: modulo 8 the polynomial `x² − 1` has four roots.

**Degree of the sum.** Shown below by a telescoping identity.

**Check on the tiny example.** Weights at 5 are −4, 15, −20 and 10. Then `0·(−4) + 1·15 + 5·(−20) + 14·10 = 55`. ✓

### What it costs

Building the samples takes `O(k log k)` with fast powers; evaluating takes `O(k)`. Memory is `O(k)`.

| k | samples | powmod steps |
|:---|:---|:---|
| 100 | 102 | about 700 |
| 10^6 | 10^6+2 | about 3·10^7 |

Products of two residues below `10^9+7` fit in a signed 64-bit integer, so reduce after every multiplication.

### Example problem E1: the orange pyramid

> **Problem.** Print `1^k + 2^k + … + n^k` modulo `10^9+7`.
>
> Limits: `0 ≤ n ≤ 10^18`; the stress tests use `n ≤ 3000`, `k ≤ 30`.
>
> Example: `n = 5, k = 2` gives 55.

**Plan.** Sample `k+2` prefix sums, then interpolate at `n mod p`.

**Testing.** Compared with term-by-term addition on a thousand random cases and fixed edge cases, including `n = 0` and `k = 0`.

**Contest version.**

{{code: RARE-07/sumpow.contest.cpp region=snippet}}

### Fitting the consecutive case into linear time

The general formula is `P(t) = Σ_i y_i · Π_{j≠i} (t − x_j) / (x_i − x_j)`. With samples at `0, 1, …, m−1` both products have a shape we can prepare once.

**The top.** It is the product of `(t − j)` over every `j` except `i`. Split it into the part before `i` and the part after `i`. The part before grows by one factor each time `i` increases, so a single running variable holds it. The part after is stored in an array filled from the right. No division by `(t − i)` is needed, which matters because `t − i` can be zero.

**The bottom.** It is the product of `(i − j)`. The factors with `j < i` are `i, i−1, …, 1`, giving `i!`. The factors with `j > i` are `−1, −2, …, −(m−1−i)`, giving `(m−1−i)!` with sign `(−1)^{m−1−i}`. Inverse factorials are computed with one modular power and a backward loop.

So the whole evaluation is one pass, and the only logarithmic costs are the powers `i^k` used to build the samples.

### Why the sum is a polynomial at all

Look at `(x+1)^{k+1} − x^{k+1} = Σ_{j=0}^{k} C(k+1, j) x^j`. Add this for `x = 0, 1, …, n`. The left side telescopes to `(n+1)^{k+1}`. The right side is `Σ_j C(k+1, j) S_j(n)`, with the term `j = 0` counting `n+1` because `0^0 = 1`. The highest sum on the right is `S_k` with coefficient `k+1`, so

`(k+1) · S_k(n) = (n+1)^{k+1} − (terms in S_0 … S_{k−1})`.

By induction every `S_j` with `j < k` is a polynomial of degree `j+1`, so `S_k` is a polynomial of degree exactly `k+1`. The division by `k+1` is legal modulo a prime larger than `k+1`.

The same identity is also a second algorithm: compute `S_0, S_1, …, S_k` in order, in `O(k²)` total. It is too slow for `k = 10^6` but perfect for checking, and it is how the practice oracles in this pack were written.

### The difference test

How do you know the degree of an unknown sequence? Write its values, then the differences of neighbours, then the differences of those. A polynomial of degree `d` has constant `d`-th differences and zero `(d+1)`-th differences. For sums of squares the values are `0, 1, 5, 14, 30, 55`. The first differences are `1, 4, 9, 16, 25`, the second `3, 5, 7, 9`, the third `2, 2, 2`. Constant third differences mean degree three, so four samples are enough.

In a contest this is the fastest way to confirm a guess: print the first dozen answers of your brute force and difference them until they become constant. If they never do, the answer is not a polynomial and interpolation is the wrong tool.

### Newton's forward form

The differences give another formula: `P(n) = Σ_d Δ^d P(0) · C(n, d)`. For squares the leading differences are `0, 1, 3, 2`, so `S_2(n) = C(n,1) + 3·C(n,2) + 2·C(n,3)`. For `n = 5` this is `5 + 30 + 20 = 55`. It takes `O(m²)` to build the difference table, then `O(m)` per query. Choose it when many queries share one small polynomial, and choose Lagrange when the degree is large.

### Recovering the coefficients

Sometimes the coefficients are wanted, not one value. Build `M(x) = Π (x − x_j)` once in `O(m²)`. For each `i`, divide `M` by `(x − x_i)` with synthetic division in `O(m)`, scale by `y_i` over the denominator, and add. The total stays `O(m²)`.

### Degrees hidden in other problems

Polynomials appear in places that do not look like sums. The number of ways to colour a graph with `n` colours is a polynomial in `n` of degree equal to the number of vertices. The number of sequences of length `L` with values up to `n` that satisfy an order condition is usually a polynomial in `n` of degree `L`. A tree DP whose state is "the value chosen at this vertex is at most `v`" produces, at the root, a polynomial in `v` whose degree is the subtree size. In each case the plan is the same: run the direct DP for `v = 0, 1, …, d`, then interpolate at the huge limit.

The degree bound is the part to prove. Count how many independent choices can grow with `n`: each free value adds one to the degree, and each prefix summation adds one more. When unsure, use a few extra samples. Extra samples never change a correct result, so a disagreement between `d+1` and `d+5` samples shows that the bound was too small.

### Linear sieve for the samples

For `k` around `10^6`, computing every `i^k` with fast powering costs about `3·10^7` multiplications. That is acceptable. To cut it further, note that `i^k` is completely multiplicative: compute powers only for primes and set `(p·q)^k = p^k · q^k` during a linear sieve. There are about 78 thousand primes below a million, so the work drops by more than a factor of ten.

### Reading limits

A statement with `n ≤ 10^18` and `k ≤ 100` allows any method, including an `O(k²)` recurrence or a matrix power of size `k+2`. With `k ≤ 5000`, use the recurrence or plain Lagrange. With `k ≤ 10^6` only the linear interpolation survives. If there are many different `n` for one `k`, precompute the samples once and spend `O(k)` per query.

### Where the picture breaks

> [!picture] Where the switches stop working
> The picture assumes the thing being sampled really is a polynomial of known degree.
>
> | The picture says | What to remember |
> |---|---|
> | a few samples decide all | only if the degree bound is true |
> | switches are independent | x values must differ modulo p |
> | any height works | n is taken modulo p, the answer too |
> | a pattern is enough | floors, minimums and powers 2^n are not polynomials |

### Mistakes and misconceptions

> [!watch] Taking k+1 samples for the sum of k-th powers
> The degree is k+1, not k. With k = 1 two samples give a straight line and the answer for triangular numbers is wrong from n = 2 on.

> [!watch] Dividing by `t − i`
> Many write the prefix product divided by `(t − i)`. If `t` itself is one of the samples, for example `t = 3`, one factor is 0 and has no inverse. Return the sample directly for small `t`, or use prefix and suffix products.

> [!watch] Forgetting the alternating signs
> In the denominator for the sample `i` stand the factors `i - j`. For every `j > i` such a factor is negative. With four samples, the weights have the signs −, +, −, +. If all are taken as positive, even the constant function 1 does not give 1. Test exactly that.

> [!watch] Using `n` before reducing it
> For `n = 10^18` and a prefix product near 10^9, `prefix * (n - i)` overflows at the first step. The result looks like any other remainder. Compute `n % MOD` once at the beginning, and take each difference modulo `MOD`.

> [!watch] A modulus that is not prime
> Modulo 6, the denominator 2 has no inverse, so the formula cannot be evaluated. Even worse, `x² + x` is 0 for `x = 0`, `2`, `3` and `5` modulo 6: a polynomial of degree 2 with four zeros. The samples no longer determine it. Look at the modulus first.

> [!watch] Treating 0 to the power 0 as 0
> The sums here start at i = 1, so sample 0 is always 0, even for k = 0.

> [!watch] Using it on something that is no polynomial
> The sum of `2^i` has no fixed degree. The formula still returns a number, and for the samples it is even exact. Test one value **beyond** the samples against a loop.

> [!watch] A modulus smaller than the number of samples
> Modulo 5, the samples at 0 and 5 stand at the same place, and the difference `5 - 0` in the denominator is 0. The inverse does not exist, and the result is 0 or garbage. The number of samples must not be larger than the prime.

### Check yourself

**1. Predict.** What is the degree of the sum of i^4 as a function of n?

<details class="answer">
<summary>One more than the power</summary>

Five, one more than the exponent. So six samples are needed.

</details>

**2. True or false.** Two different polynomials of degree at most 3 can agree at four distinct points.

<details class="answer">
<summary>Count roots</summary>

False: the difference would be a degree-3 polynomial with four roots.

</details>

**3. Find the bug.** A solution builds samples y_0 to y_k for the sum of k-th powers.

<details class="answer">
<summary>Count them</summary>

These are `k + 1` samples, but the sum has the degree `k + 1` and needs `k + 2`.

</details>

**4. What changes if....** the samples are at 1, 2, …, m instead of 0 to m−1?

<details class="answer">
<summary>Shift</summary>

Use `t − 1` in place of `t`. Only the names of the samples are shifted by one; their distances from each other, and so the denominators, stay the same.

</details>

**5. Compute by hand.** A line passes through (0,3) and (1,5). Value at 10?

<details class="answer">
<summary>Two switches</summary>

Weights are −9 and 10: −27 + 50 = 23.

</details>

**6. Explain it back.** Why can the denominator be written with factorials?

<details class="answer">
<summary>Consecutive points</summary>

The distances from i to the others are 1..i on one side and 1..m−1−i on the other.

</details>

**7. Cost.** k = 10^6 and a thousand queries?

<details class="answer">
<summary>Samples once</summary>

About 3·10^7 to sample, then 10^9 for the queries; group queries or use a faster multipoint method.

</details>

**8. Explain it back.** Why is it legal to reduce n modulo p?

<details class="answer">
<summary>Field</summary>

The sum is a fixed polynomial in `n` with coefficients modulo `p`. A polynomial gives equal values for arguments that are equal modulo `p`. This does not hold for `2^n`.

</details>

### Example problem E2: two running totals

> **Problem.** Print the sum over i from 1 to n of (1^k + … + i^k).
>
> Limits: n up to 10^18.
>
> Example: n = 4, k = 1 gives 20.

**Plan.** The inner sum has degree k+1, so the outer one has degree k+2. Build k+3 samples with two accumulators and interpolate.

{{trace: RARE-07/nested.trace.md}}

{{code: RARE-07/nested.contest.cpp region=snippet}}

An independent check: each term j^k is counted n−j+1 times, so the answer equals (n+1)·S_k(n) − S_{k+1}(n). For n = 4, k = 1 this is 5·10 − 30 = 20.

### A general-points example

Three readings of a quantity known to be quadratic were taken at times 2, 5 and 9, with values 7, 40 and 140. To find the value at time 20, take for each reading the product of the fractions (20 − other) / (this − other). No coefficient is ever solved for.

{{code: RARE-07/interp.contest.cpp region=snippet}}

Over the reals the three weights at time 20 are (15·11)/(3·7) = 55/7, then (18·11)/((−3)·4) = −33/2, then (18·15)/(7·4) = 135/14. They add to 1, as weights always must, because the constant polynomial 1 is interpolated exactly. That sum is a free check on any hand calculation.

### Geometric and exponential cousins

Sums such as `Σ i^k · r^i` with a fixed ratio `r ≠ 1` are not polynomials, but they have the form `r^n · Q(n) − Q(0)` where `Q` has degree `k`. The values of `Q(0)` can be solved from the fact that the `(k+1)`-th difference of a degree-`k` polynomial is zero, and then `Q(n)` is interpolated as before. The lesson is general: find the part of an expression that **is** polynomial and interpolate that part only.

A product such as `n!` is not polynomial in `n` for a fixed number of factors, but the block `g(x) = (xB+1)(xB+2)…(xB+B)` is a polynomial of degree `B` in `x`. Evaluating it at `x = 0 … B−1` by shifting samples gives factorials modulo a prime in about square-root time.

### Testing a submission

Keep the term-by-term loop in the file while developing. Compare for every `n` from 0 to 50 and every `k` from 0 to 10; that is about five hundred cases and runs instantly. Then test `n = p`, `n = p+1` and `n = 10^18`. Modulo `p`, `S_k(p + 1) = S_k(1) = 1` whenever `p > k+2`, which checks the reduction of large `n` without any big arithmetic.

### Recognising the problem in disguise

Statements rarely say "interpolate". Look for a huge upper limit paired with a small exponent or a small number of free choices: the total area of all squares with side at most `n`; the expected maximum of `k` dice with `n` faces, which is `n − Σ_{v<n} (v/n)^k`; the number of lattice points under a polynomial curve. In each the small parameter bounds the degree and the large one is only the place of evaluation.

For the dice example, the sum `Σ_{v<n} v^k` is `S_k(n−1)`, and dividing by `n^k` needs one modular inverse. For `n = 6, k = 2` the sum is 55 and the expectation is `6 − 55/36 = 161/36`.

### A full hand run

Take `k = 3` and `n = 10`. The degree is four, so five samples are needed: `0, 1, 9, 36, 100` at `x = 0 … 4`.

First the factors `(10 − j)` for `j = 0 … 4` are `10, 9, 8, 7, 6`. For each `i` the top is the product of the other four: `3024, 3360, 3780, 4320, 5040`.

Next the bottoms. They are `i!·(4−i)!` with sign `(−1)^{4−i}`: `+24, −6, +4, −6, +24`.

Dividing gives the weights `126, −560, 945, −720, 210`. Their sum is 1, as it must be.

Finally `0·126 + 1·(−560) + 9·945 + 36·(−720) + 100·210 = −560 + 8505 − 25920 + 21000 = 3025`. The known closed form for cubes is the square of the triangular number, `55² = 3025`. ✓

Notice how large the intermediate terms are compared with the result. Over the integers this cancellation is exact; in floating point it loses digits quickly as the degree grows, which is one more reason contest solutions work modulo a prime.

### Why not solve a linear system

The unknown polynomial has `m` coefficients, and each sample gives one linear equation, so Gaussian elimination on the Vandermonde matrix also works. It costs `O(m³)`, needs `O(m²)` memory and then only gives coefficients that still have to be evaluated. It is, however, a completely separate method, so it makes a good checker: the brute-force program for the general-points suite in this lesson does exactly that, and the two agreed on every random case.

The Vandermonde determinant is `Π_{i<j} (x_j − x_i)`. It is non-zero exactly when the sample positions are distinct modulo the prime, which is a second proof that the interpolating polynomial exists and is unique.

### Many queries for one exponent

With one `k` and `q` different values of `n`, the samples and the inverse factorials do not depend on the query. Compute them once in `O(k log k)`. Each query then needs only the suffix array and one pass, `O(k)` time. For `k = 2000` and `q = 10^5` that is `4·10^8` multiply-and-reduce steps, heavy but sometimes acceptable. When it is not, compute the coefficients of the polynomial once from the Bernoulli numbers and evaluate by Horner, which has the same `O(k)` per query but a much smaller constant.

With many different exponents and one fixed `n`, the situation is reversed. The generating function `Σ_k S_k(n) x^k / k!` equals `Σ_{i ≤ n} e^{ix}`, a geometric series, so all sums up to `k = 10^5` come from one power-series division. That is a different tool, but knowing that it exists stops you from calling interpolation a hundred thousand times.

### Two variables

A quantity that is a polynomial in two parameters, of degree `a` in the first and `b` in the second, is fixed by an `(a+1) × (b+1)` grid of samples. Interpolate along the first parameter for every row, giving `b+1` numbers, then interpolate those along the second. The same applies to any number of parameters, although the grid grows as the product of the degrees.

### Checklist before coding

Write down four lines. The quantity as a function of the large parameter. The argument that it is a polynomial. The bound on its degree, with the reason. The number of samples, which is the bound plus one. If any line cannot be written, spend the time on the brute force and the difference table instead of on the interpolation code.

### Where the idea is older than computers

Tables of logarithms and trajectories were once filled in by computing a few values with great care and then adding differences to obtain the rest. Interpolation is the same idea run in the other direction: instead of extending a table one step at a time, it jumps straight to the wanted position. When the wanted position is only a little past the table, extending by differences is simpler; when it is `10^18` steps away, only the formula will do.

### A note on sample positions

The samples need not start at zero. Any run of consecutive integers works after shifting the argument, and starting at zero keeps the factorial formula simplest. Samples spread far apart are also allowed by the general formula, but then every denominator needs its own product and the linear-time shortcut is lost. When you may choose where to sample, always choose consecutive small integers: they are the cheapest to compute by the slow method and the cheapest to interpolate from. If the slow method only works for positive arguments, start at one and shift by one.

### Change one thing

Ask for `Σ_{i ≤ n} Σ_{j ≤ i} j^k`. Predict the degree before reading on: each summation adds one, so it is `k+2` and `k+3` samples are needed. The code is the same interpolation with samples built by two running totals.

### Variants and extensions

- **General points:** `O(m²)` formula, used in practice task 02.
- **The coefficients.** Divide the product of all `(x − xᵢ)` by one factor at a time. That gives all basis polynomials in `n²` steps ([[ALG-05.04]]).
- **Shifting of sampling points** with one convolution, for `O(m log m)`.
- **Fast interpolation** with a subproduct tree, `O(m log² m)`.
- **Secret sharing:** the same uniqueness argument splits a secret among people.

### What to practise next

- Difference the sums of cubes by hand and confirm degree four.
- Code the general formula, then the consecutive one, and compare them.
- Do the three practice tasks without copying.

### Quick recap

- A polynomial of degree below m is fixed by m values.
- Basis polynomials are 1 at one sample and 0 at the others.
- Power sums have degree k+1: take k+2 samples.
- Consecutive samples give O(m) evaluation with factorials and prefix products.
- Prime modulus, reduced n, alternating sign.

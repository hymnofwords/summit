---
id: ALG-04.02
title: "Roots of unity and the DFT"
level: L7
hard: false
prereqs: [ALG-04.01]
cues: ["discrete Fourier transform", "roots of unity", "evaluation and interpolation", "pointwise multiplication", "inverse DFT"]
---

> [!story] The two surveyors
> Two surveyors have each measured a hill. A third person must draw the product of the two height curves. Sending every pair of measurements is hopeless. But suppose all three agree on the same list of stations. Each surveyor reports the height at every station. The third multiplies the two heights at each station and draws the one curve that passes through the results.
>
> The multiplying is now cheap: one product per station. All the effort has moved into two other jobs, which are finding the heights and drawing the curve from them. This lesson shows which stations make both jobs manageable.

### The picture: stations on a circle

> [!picture] Agree on the stations first
> A polynomial can be described by its coefficients, or by its values at enough agreed points.
>
> | On the hill | In the program |
> |---|---|
> | a curve | a polynomial |
> | the agreed stations | the `n`-th roots of unity |
> | heights at the stations | the transformed list |
> | multiply the two heights at each station | the pointwise product |
> | draw the curve through the heights | the inverse transform |

![Values at the roots of unity are multiplied one by one, then turned back into coefficients](img/dft.svg)

### The idea in plain words

Two different lines can share one point but never two. In the same way, a polynomial with `n` coefficients is fixed completely by its values at `n` different points. If you know `A` and `B` at a point `x`, then the product has the value `A(x)·B(x)` there. So: **evaluate** both at enough points, **multiply** the values one by one, and **interpolate**, which means recovering the coefficients from the values.

Any distinct points give a correct answer. The **roots of unity** are chosen because they make the way back almost identical to the way there, and because they let the next lesson do both quickly.

### A tiny example by hand

The product of `A = 1 + 2x` and `B = 3 + x` has three coefficients, so three points are enough. We use four, because four points on the unit circle are easy to work with: `1, i, −1, −i`. Here `i` is the number with `i² = −1`.

{{trace: ALG-04/dft.trace.md}}

The trace evaluates the simpler polynomial `1 + x`. Each row puts one root in place of `x`. For example, at `i` the value is `1 + i`.

Now the real pair:

| point `x` | `A(x) = 1 + 2x` | `B(x) = 3 + x` | product |
|:---:|:---:|:---:|:---:|
| 1 | 3 | 4 | 12 |
| `i` | `1 + 2i` | `3 + i` | `1 + 7i` |
| −1 | −1 | 2 | −2 |
| `−i` | `1 − 2i` | `3 − i` | `1 − 7i` |

Check the second row: `(1 + 2i)(3 + i) = 3 + i + 6i + 2i² = 3 + 7i − 2 = 1 + 7i`.

> [!pause] Predict first
> The list we want is `[3, 7, 2, 0]`. What should the average of the four products be?
>
> <details class="answer">
> <summary>Answer</summary>
>
> It should be 3, the constant coefficient. `(12 + 1 + 7i − 2 + 1 − 7i) / 4 = 12 / 4 = 3`. Averaging over the four points makes the contributions of `x`, `x²` and `x³` cancel, because each of those lists of powers adds up to zero around the circle.
>
> </details>

The other coefficients come out the same way, after turning each value back by the matching angle first. For `x¹`: `(12 + (1 + 7i)(−i) + (−2)(−1) + (1 − 7i)(i)) / 4 = (12 + 7 − i + 2 + 7 + i) / 4 = 28 / 4 = 7`. ✓

### Complex numbers, only as much as we need

A complex number `a + bi` is a point in the plane, `a` to the right and `b` up. Two facts are enough here.

- **Multiplying adds angles.** A point at distance 1 from the centre and angle `θ`, times one at angle `φ`, is the point at angle `θ + φ`.
- **Mirroring undoes a turn.** The point at angle `−θ` is the *conjugate*, `a − bi`. Multiplying by it turns back by `θ`.

Write `w = e^(2πi/n)` for the point at angle `360°/n`. Its powers `1, w, w², …, w^(n−1)` are `n` points spaced evenly round the circle, and `w^n = 1`. These are the `n`-th **roots of unity**: the `n` solutions of `x^n = 1`. For `n = 4`, `w = i`.

### The precise version

The **discrete Fourier transform** (DFT) of a list `a` of length `n` is the list of values

`y[k] = Σ a[j]·w^(jk)`, for `k = 0, …, n − 1`.

In words: `y[k]` is the polynomial `A` evaluated at the point `w^k`. The inverse is

`a[j] = (1/n)·Σ y[k]·w^(−jk)`.

In words: use the same formula with the points taken the other way round the circle, then divide by `n`.

{{code: ALG-04/dft.teach.cpp region=solve}}

To multiply:

1. Choose a size of at least `n + m − 1`, the number of coefficients in the answer. Fill both lists with zeros up to that size.
2. Transform both lists with sign `+1`.
3. Multiply them position by position.
4. Transform with sign `−1` and divide by the size.
5. Round to the nearest integer, if the inputs were integers.

The choice of sign is a convention. CLRS uses `+` for the forward direction, as we do [[book:CLRS:1142|(section 30.2)]]. Some libraries use `−`. Either works, as long as the inverse uses the opposite one.

### Why it works

**In one breath.** Going round the circle adds up to zero, except for the one coefficient we turned to face forward.

**Step 1: `n` values determine the polynomial.** Suppose two polynomials with at most `n` coefficients agree at `n` different points. Their difference also has at most `n` coefficients, and it is zero at `n` points. A nonzero polynomial of degree at most `n − 1` has at most `n − 1` roots. So the difference is the zero polynomial, and the two were equal.

**Step 2: sums around the circle.** For a whole number `d`, look at `Σ w^(kd)` for `k = 0, …, n − 1`. If `d` is a multiple of `n`, every term is 1 and the sum is `n`. Otherwise put `r = w^d`, which is not 1. The geometric series gives `(r^n − 1)/(r − 1)`. Its top is `w^(dn) − 1 = 1 − 1 = 0`, so the sum is 0.

**Step 3: the inverse.** Put the definition of `y[k]` into the inverse formula:

`(1/n)·Σ_k (Σ_t a[t]·w^(tk))·w^(−jk) = (1/n)·Σ_t a[t]·(Σ_k w^(k(t − j)))`.

By step 2, the inner sum is `n` when `t = j` and 0 for every other `t` in the range. Only `a[j]·n/n = a[j]` is left.

**Step 4: the product.** With size at least `n + m − 1`, the product polynomial has no more coefficients than there are points. Its values at the points are exactly the pointwise products. By step 1 those values belong to one polynomial only, and step 3 recovers it.

**Check on the tiny example.** For `n = 4` and `d = 1`: `1 + i − 1 − i = 0`. For `d = 2`: `1 − 1 + 1 − 1 = 0`. ✓

### What it costs

Computing one `y[k]` needs `n` terms, and there are `n` of them: `O(n²)` for one transform. The pointwise product is `O(n)`. So this version is **slower** than the double loop of [[ALG-04.01]]. It does three quadratic passes instead of one.

What we have gained is structure. The quadratic part is now one well-understood sum with a lot of symmetry in it, and [[ALG-04.03]] uses that symmetry to reach `O(n log n)`.

### Example problem E1: multiply through values

> **Problem.** Print the coefficients of the product of two integer polynomials, using evaluation and interpolation.
>
> Limits in the local tests: up to 12 coefficients each, values from −100 to 100.
>
> Example: `[1, 2]` and `[3, 1]` give `3 7 2`.

**Plan.** The answer has `n + m − 1` coefficients, so use exactly that many points. The DFT by definition works for every size, not only powers of two. Rounding is safe: the true values are integers below 120,001 in size, and the floating-point error at this scale is far below 0.5. [[ALG-04.04]] makes that claim precise.

**Testing.** The output is compared with the plain double loop, including products with a zero list and lists of length one.

{{code: ALG-04/dft.contest.cpp region=snippet}}

### What happens when the size is too small

> [!pause] Predict first
> The product has three coefficients. What goes wrong if you use only the two points 1 and −1?
>
> <details class="answer">
> <summary>Answer</summary>
>
> Many polynomials with three coefficients share those two values, so the program cannot know which one you meant. It returns the one with only two coefficients.
>
> </details>

Use only two points, `1` and `−1`, for the tiny example. The products are 12 and −2. The inverse gives `[(12 − 2)/2, (12 + 2)/2] = [5, 7]`.

The 5 is `3 + 2`: the coefficient of `x²` was added to the constant. At both points, `x² = 1`, so these stations cannot tell `x²` from the constant term. In general, a transform of size `n` adds the coefficient at position `k + n` onto position `k`. This is a **cyclic convolution**: the indices wrap round like hours on a clock.

**Wrapping with a minus sign.** Sometimes you need the product modulo `xⁿ + 1`. Then `xⁿ = −1`, and what falls out at the top comes back with the opposite sign. Take a number `w` with `wⁿ = −1`. Multiply entry `i` of both lists by `wⁱ`, do a normal cyclic convolution of size `n`, and divide entry `i` of the result by `wⁱ`. In the tiny example `n = 2` and `w = i`. The lists `[3, 1]` and `[1, 2]` become `[3, i]` and `[1, 2i]`. The cyclic product is `[3 + 2i², 6i + i] = [1, 7i]`, and dividing gives `[1, 7]`. The 2 was indeed subtracted: `3 − 2 = 1`.

Both kinds together give the full product. The half sum of `[5, 7]` and `[1, 7]` is the lower part `[3, 7]`, and the half difference is the upper part `[2, 0]`. So two transforms of size `n` can replace one of size `2n`.

Wrapping is a bug when you want an ordinary product. It is the answer when the problem itself is circular, for example a necklace compared with all of its rotations.

### Where the picture breaks

> [!picture] Where the surveyors stop helping
> The stations are complex numbers, so there is no real hill to walk on.
>
> | The picture suggests | What is true |
> |---|---|
> | heights are ordinary numbers | the values are complex even when the inputs are real |
> | any stations will do | true for correctness, but only the circle gives this simple inverse |
> | more stations are always better | extra ones cost time and only return extra zeros |
> | measured heights are exact | cosines and sines are rounded, so results are approximate |

### Mistakes and misconceptions

> [!watch] Choosing the size from the longer input
> For two lists of length 2, a size of 2 returns `[5, 7]` instead of `[3, 7, 2]`. The size must cover the **output**: at least `n + m − 1`.

> [!watch] Forgetting to divide by `n`
> On the tiny example the result is `[12, 28, 8, 0]`, four times too large. The sum in step 2 of the proof is `n`, not 1. A result that is wrong by exactly the transform size points to this line.

> [!watch] Using the same sign in both directions
> The output is `[3, 0, 2, 7]`: position `k` holds what belongs at position `−k` modulo 4. Position 0 is right, so a test that looks only at the first number passes. Turn the other way for the inverse.

> [!watch] Multiplying the lists first and transforming afterwards
> The pointwise product of the **coefficients** is `[3, 2]`. No transform can repair it, because the pairs with `i ≠ j` were never formed. Multiply values, not coefficients.

> [!watch] Casting to an integer instead of rounding
> A result such as `41.9999998` becomes 41 when cast, because the cast drops the fraction. `llround` gives 42. The same cast turns `−1.9999999` into −1.

> [!watch] Reading the imaginary part as an error message
> Tiny imaginary parts such as `3·10^−15` after the inverse are normal rounding. An imaginary part of size 1 or more is a real warning. It means the sign, the size or the input is wrong.

> [!watch] Treating the two lists with different sizes
> If `A` is evaluated at 4 points and `B` at 8, position 1 means `i` in one list and a different point in the other. Fill both with zeros to the same size before transforming.

### Check yourself

**1. Predict.** What is the sum of the four fourth roots of unity?

<details class="answer">
<summary>Answer</summary>

Zero: `1 + i − 1 − i = 0`. This is step 2 of the proof with `d = 1`.

</details>

**2. Compute by hand.** Transform `[1, 1, 0, 0]`.

<details class="answer">
<summary>Answer</summary>

`[2, 1 + i, 0, 1 − i]`. These are the values of `1 + x` at `1, i, −1, −i`, as in the trace.

</details>

**3. True or false.** The values at the roots of unity are real when the coefficients are real.

<details class="answer">
<summary>Answer</summary>

False. `1 + 2x` has the value `1 + 2i` at `i`. For real coefficients, the values at `w^k` and `w^(n−k)` are mirror images, which [[ALG-04.10]] uses to save work.

</details>

**4. Find the bug.** A program returns `[12, 28, 8, 0]` where `[3, 7, 2, 0]` was expected.

<details class="answer">
<summary>Answer</summary>

Every entry is 4 times too big, and the transform size is 4. The division by `n` in the inverse is missing.

</details>

**5. Explain it back.** Why are `n + m − 1` points needed when `A` alone needs only `n`?

<details class="answer">
<summary>Answer</summary>

The values are used to recover the **product**, not `A`. The product has `n + m − 1` coefficients, and fewer points cannot separate them all.

</details>

**6. What changes if.** you use the points `0, 1, 2, 3` instead of roots of unity?

<details class="answer">
<summary>Answer</summary>

The method is still correct. The inverse is no longer the same sum with the angle reversed, so you need Lagrange interpolation. The values also grow very quickly: with 1,000 points, `999^999` has about 3,000 digits.

</details>

### Change one thing

Use size 8 for the tiny example instead of 4. Predict the output, then read on.

It is `[3, 7, 2, 0, 0, 0, 0, 0]`. Extra points add only zeros. This freedom matters: the fast algorithm wants a power of two, and we may always round the size up.

### Quick recap

- A polynomial with `n` coefficients is fixed by `n` values.
- Values multiply one by one, so multiplication becomes linear work.
- The roots of unity make the inverse the same sum turned the other way, divided by `n`.
- The size must be at least `n + m − 1`, or terms wrap round.
- The direct DFT is `O(n²)`. The symmetry of the circle is what the FFT exploits next.

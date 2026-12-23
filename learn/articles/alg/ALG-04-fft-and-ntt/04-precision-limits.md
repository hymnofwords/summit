---
id: ALG-04.04
title: "Precision limits"
level: L7
hard: false
prereqs: [ALG-04.03]
cues: ["FFT precision", "rounding error", "long double", "splitting coefficients", "error bound"]
---

> [!story] The kitchen scale
> A baker weighs sacks on a scale that trembles by a few grams. The true weights are whole kilograms, so rounding the reading to the nearest kilogram is always right. Then the baker starts weighing whole lorries on a bigger scale of the same quality. Now the tremble is six hundred grams. The display still shows a number, rounding still gives a whole number, and nobody is told that it is wrong.
>
> A floating-point FFT is this scale. It never reports failure. You must know beforehand whether the tremble can reach half a unit.

### The picture: a safety margin around each integer

> [!picture] Rounding forgives small errors only
> Around every integer there is a zone of half a unit on each side. A result inside the zone is rounded back correctly.
>
> | In the kitchen | In the program |
> |---|---|
> | the true weight in kilograms | the exact integer coefficient |
> | the reading | the `double` after the inverse transform |
> | the tremble | the accumulated rounding error |
> | half a kilogram | the limit 0.5 |
> | a heavier lorry on the same scale | larger coefficients, longer lists |

![A reading is rounded correctly while its error stays under one half](img/precision.svg)

### The idea in plain words

A `double` keeps about 16 significant decimal digits. If the numbers inside the transform grow to `10^18`, their last correct digit stands for hundreds. The final answer should be an integer, but the information about the last digits is already gone. So the question to ask is: **how large can the numbers get, compared with 2^53?**

### A tiny example by hand

{{trace: ALG-04/precision.trace.md}}

Both readings in the trace are close to 42, one from below and one from above. Rounding gives 42 for both. A cast to an integer would give 41 for the first, since a cast drops the fraction.

> [!pause] Predict first
> What do `llround(−2.0000001)` and a cast of `−1.9999999` give?
>
> <details class="answer">
> <summary>Answer</summary>
>
> `llround` gives −2, the nearest integer. The cast gives −1, because dropping the fraction moves towards zero. For negative values this error is easy to miss when the tests have only positive ones.
>
> </details>

### The precise version

Let both lists have length at most `L`, with entries of absolute value at most `M`. Then:

1. Every exact coefficient of the product is at most `L·M²` in absolute value.
2. A `double` has 53 bits of precision: the relative error of one operation is at most `ε = 2^−53 ≈ 1.1·10^−16`.
3. An FFT with accurately computed roots has a typical error of about `ε·√(log2 N)` relative to the size of the whole list, not relative to each entry.
4. A practical estimate for the error of one coefficient is a small constant times `ε·M²·L·log2 N` in bad cases. For random inputs it is far smaller.
5. The result is safe if that error stays well below 0.5.

The third point surprises many people. Small coefficients do **not** get small errors. The error is spread over all positions, so a coefficient of 1 next to coefficients of `10^15` has the same absolute error as they do.

{{code: ALG-04/precision.teach.cpp region=solve}}

The function `worstError` returns the largest distance between a raw result and the integer it is rounded to. If this is 0.001, you are safe. If it is 0.3, some coefficients are probably already wrong. Note its limits: the distance to the nearest integer can never exceed 0.5, so an error of 7.1 shows up as 0.1. It is a warning light, not a proof.

### Measured errors

The next table shows real runs. The entries are random between 0 and `M`, both lists have length `L`, and about 1,000 coefficients per run were compared with exact sums.

| `L` | `M` | worst error, roots from angles | worst error, roots by repeated multiplication |
|---:|---:|---:|---:|
| 1,024 | 1,000 | 0.00000009 | 0.0000007 |
| 1,024 | 100,000 | 0.0007 | 0.007 |
| 4,096 | 100,000 | 0.005 | 0.16 |
| 16,384 | 100,000 | 0.02 | **26** |
| 1,024 | 10,000,000 | **12** | **79** |
| 16,384 | 10,000,000 | **245** | **262,000** |

Three lessons can be read from it:

- **Values matter most.** Going from `M = 10^5` to `10^7` multiplies the products by `10^4`, and the error grows by about the same factor.
- **How you compute the roots matters.** In the fourth row the same input is safe with one method and hopeless with the other. Repeatedly multiplying `z *= step` carries every earlier rounding error along.
- **The failure is silent.** In the bold rows almost every coefficient was wrong, and the program printed them without complaint.

> [!pause] Quick check
> Lists of length 10^5 with values up to 1,000. Safe or not?
>
> <details class="answer">
> <summary>Answer</summary>
>
> Safe. The products add up to at most `10^5 · 10^6 = 10^11`, far below `2^53 ≈ 9·10^15`. The table's first row and the trend with `L` suggest an error around `10^−5`.
>
> </details>

### Why it works

**In one breath.** If the error is under one half, the nearest integer to the reading is the true value.

**In more detail.** Let `c` be the exact integer and `r` the computed value with `|r − c| < 0.5`. Any other integer `d` is at least 1 away from `c`. So `|r − d| ≥ |c − d| − |r − c| > 1 − 0.5 = 0.5`. The nearest integer to `r` is `c`, and rounding returns it.

**Why the errors stay small.** Each butterfly rounds a few operations. It adds a new relative error of a few `ε` and passes the old ones on. There are only `log2 N` rounds, so an error passes through few steps. A sum computed term by term would pass through `N`. This is why the FFT is both faster and more accurate than the direct DFT. It relies on each root being correct to about `ε`, which repeated multiplication does not give.

**A hard limit.** Integers above `2^53` cannot all be stored in a `double`. If `L·M² > 2^53`, a wrong last digit is possible even with a perfect transform.

### Four ways out when the numbers are too large

**1. Centre the values.** Entries from 0 to `M` have a large average. If you work modulo `p`, replace each value above `p/2` by itself minus `p`. The sizes halve, the signs mix, and typical errors drop much more than by a factor of 4.

**2. Split the values.** Write `a = a1·2^15 + a0` with `a0 < 2^15`, and do the same with `b`. Then

`a·b = a1b1·2^30 + (a1b0 + a0b1)·2^15 + a0b0`.

Each part has entries below `2^15 = 32,768`. With `L = 10^5` the sums stay near `10^14`, inside the safe zone. [[ALG-04.09]] compares this with the exact alternative.

**3. Use `long double`.** On this compiler it has 64 bits of precision, 11 more than `double`, and the error drops by a factor of about 2,000. It is noticeably slower, and on some judges `long double` is the same as `double`.

**4. Leave floating point.** The number theoretic transform in [[ALG-04.05]] works with exact integers modulo a prime. If the answer is wanted modulo `998244353`, use it and forget this lesson's worries.

### What it costs

The check needs `O(N)` extra time and no extra transform if you do it while rounding. Splitting costs two to three times as many transforms. `long double` keeps the number of steps and makes each one slower.

### Example problem E1: refuse to guess

> **Problem.** Multiply two integer polynomials. If the result cannot be trusted, print −1 for every coefficient instead.
>
> Limits in the local tests: small lists with values from −100 to 100.
>
> Example: `[1, 2]` and `[3, 1]` give `3 7 2`.

**Plan.** Multiply as in [[ALG-04.03]], but remember the largest distance to the nearest integer. If it is above 0.25, declare the result untrusted. The threshold is half of the allowed error. True errors slightly above 0.5 would show as slightly **below** 0.5, so they are still caught.

**Testing.** Within the limits the check must never fire, and the output must equal the double loop. That is what the stress test confirms.

{{code: ALG-04/precision.contest.cpp region=snippet}}

### Where the picture breaks

> [!picture] Where the scale misleads
> A scale has the same tremble for every sack. The transform does not work sack by sack.
>
> | The picture suggests | What is true |
> |---|---|
> | a light sack is weighed precisely | a small coefficient has the same error as a large neighbour |
> | the tremble is a fixed number of grams | it grows with the values and slowly with the length |
> | weighing twice helps | the program gives the same wrong answer every time |
> | the reading shows its own quality | a distance to the nearest integer cannot reveal an error of 7.0 |

### Mistakes and misconceptions

> [!watch] Trusting small tests
> With `L = 1,024` and `M = 10^7`, 923 of 1,023 checked coefficients were wrong. The same code is exact for `L = 4`. Test the largest allowed values at the largest allowed length, against an exact method.

> [!watch] Computing the roots by repeated multiplication
> In the fourth row of the table this changes the worst error from 0.02 to 26. Compute each root from its angle, or build the table by doubling, as the code here does.

> [!watch] Casting instead of rounding
> `41.9999998` becomes 41. About half of all correct results lie slightly below their integer, so roughly half of the output would be one too small.

> [!watch] Thinking that zeros are safe
> Two lists that are zero except at a few places still spread their error everywhere. Positions that should hold 0 contain values such as `10^−7` in a small case, and 12 in a large one. Round them as well.

> [!watch] Checking only `L·M² < 2^63`
> Fitting into `long long` is a different question. `10^17` fits into 64 bits, but a `double` near `10^17` moves in steps of 16. Compare with `2^53`, and leave a margin for the error of the transform.

> [!watch] Using `float`
> A `float` has 24 bits, so integers above 16,777,216 are not all representable. Two lists of length 1,000 with values up to 130 already pass that limit.

> [!watch] Applying the modulus and still using large residues
> Residues modulo `10^9+7` are up to `10^9`. Their products are near `10^18`, so a plain `double` FFT is useless even though the final answer is small. Split, or use several primes.

### Check yourself

**1. Predict.** By what factor does the error grow if all values become ten times larger?

<details class="answer">
<summary>Answer</summary>

About 100. Both factors grow by 10, so the products, and the errors relative to them, grow by 100.

</details>

**2. Compute by hand.** Is `L = 10^6`, `M = 10^5` below the hard limit?

<details class="answer">
<summary>Answer</summary>

`10^6 · 10^10 = 10^16`, which is slightly above `2^53 ≈ 9·10^15`. The worst case is not safe. Random signs would usually survive, but a problem setter can choose all values equal to the maximum.

</details>

**3. True or false.** If every result is within 0.01 of an integer, every result is correct.

<details class="answer">
<summary>Answer</summary>

Not guaranteed. An error of 3.0 would also look perfect. It is strong evidence in practice, because errors are spread out: if some were as large as 3, others would lie near 0.5.

</details>

**4. Find the bug.** `long long c = x[i].real() + 0.5;` is used for rounding.

<details class="answer">
<summary>Answer</summary>

It works for non-negative values. For `−2.0000001`, adding 0.5 gives `−1.5000001`, and the cast gives −1. Use `llround`.

</details>

**5. Estimate.** You split values below 10^9 into two 15-bit parts and have `L = 2·10^5`. How large can a sum of products get?

<details class="answer">
<summary>Answer</summary>

Each part is below `2^15`, so a product is below `2^30 ≈ 1.07·10^9`. Times `2·10^5` this is about `2.1·10^14`. The middle sum has two such terms, so about `4.3·10^14`, still 20 times below `2^53`.

</details>

**6. What changes if.** the coefficients are real measurements and not integers?

<details class="answer">
<summary>Answer</summary>

There is nothing to round to. The error stays in the answer, and you state it as a relative error. The tests must then accept a tolerance.

</details>

### Change one thing

You get `M = 10^6` and `L = 2^17`, and the answer is wanted exactly, without a modulus. Predict which method you need.

The bound is `1.3·10^5 · 10^12 = 1.3·10^17`. That is above `2^53`, so a plain FFT is out. It is below the product of two NTT primes, about `10^18`. Two exact transforms with the Chinese remainder theorem recover it. Splitting is the other option.

### Quick recap

- Rounding is right exactly while the error is below 0.5.
- Compare `L·M²` with `2^53 ≈ 9·10^15` and leave a margin.
- Compute the roots from their angles.
- The error does not shrink for small coefficients.
- Too large? Centre, split, or change to an exact transform.

Arndt discusses how to choose the size of the digits when multiplying long numbers this way [[book:ARN:572|(p. 560 printed)]].

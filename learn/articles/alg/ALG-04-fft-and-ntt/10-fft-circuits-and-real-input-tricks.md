---
id: ALG-04.10
title: "FFT circuits and real-input tricks"
level: L7
hard: false
prereqs: [ALG-04.09]
cues: ["real input FFT", "two sequences one transform", "packing into imaginary part", "FFT optimisation", "butterfly network"]
---

> [!story] The half-empty suitcase
> Two travellers each have a suitcase that is half empty. They pay for two. Then one suggests: "Put your things on the left side of mine. At the other end we sort them out again." One suitcase, one fee.
>
> Our transforms work on complex numbers, but the input is usually real. Every imaginary part is zero: half of the suitcase is empty. This lesson fills it. It also looks at the shape of the whole transform, to see why it runs so well on modern hardware.

### The picture: two loads in one case

> [!picture] Pack two real lists into one complex list
> The real part carries one list, the imaginary part the other.
>
> | At the counter | In the program |
> |---|---|
> | the suitcase | one complex array |
> | the left side | the list `a`, stored in the real parts |
> | the right side | the list `b`, stored in the imaginary parts |
> | one fee instead of two | one forward transform instead of two |
> | sorting out at the end | half of the imaginary part |

![One forward transform and one inverse replace the usual three transforms](img/realfft.svg)

### The idea in plain words

For numbers, `(A + iB)² = A² − B² + 2i·AB`. The product `AB` sits alone in the imaginary part. The same identity holds for polynomials with real coefficients. So pack both lists into one, transform once, square each value, transform back, and take half of each imaginary part. That is two transforms instead of three.

### A tiny example by hand

{{trace: ALG-04/realfft.trace.md}}

With numbers: `A = 2`, `B = 3`. `(2 + 3i)² = 4 − 9 + 12i = −5 + 12i`. Half of the imaginary part is 6, which is `2·3`.

Now with lists. Let `a = [1, 2]` and `b = [3, 4]`. The packed list is `[1 + 3i, 2 + 4i]`.

> [!pause] Predict first
> What is the constant coefficient of the packed list multiplied by itself, and what do you read from it?
>
> <details class="answer">
> <summary>Answer</summary>
>
> `(1 + 3i)² = 1 − 9 + 6i = −8 + 6i`. Half of the imaginary part is 3, which is `1·3`, the constant term of the product.
>
> </details>

All three coefficients: `(1 + 3i)² = −8 + 6i`, then `2(1 + 3i)(2 + 4i) = 2(2 − 12 + 10i) = −20 + 20i`, then `(2 + 4i)² = −12 + 16i`. Half of the imaginary parts: `3, 10, 8`. And `(1 + 2x)(3 + 4x) = 3 + 10x + 8x²`. ✓

### The precise version

1. Choose a power of two `n` that covers `size = |a| + |b| − 1`.
2. Set `x[i] = a[i] + i·b[i]`, with missing entries as 0.
3. Apply the forward FFT.
4. Replace each value by its square.
5. Apply the inverse FFT, with the division by `n`.
6. `c[k] = round(Im(x[k]) / 2)`.

{{code: ALG-04/realfft.teach.cpp region=solve}}

Only `multiplyPacked` is new. The `fft` is the one from [[ALG-04.03]]. The calls `x[i].real(a[i])` and `x[i].imag(b[i])` set one part and leave the other unchanged.

### Why it works

**In one breath.** Only the mixed terms contain a single `i`, and the mixed terms are the product we want.

**In more detail.** Convolution, written `∗`, distributes over sums, and constants can be moved out. So

`(a + ib) ∗ (a + ib) = a∗a + i(a∗b) + i(b∗a) + i²(b∗b) = (a∗a − b∗b) + 2i(a∗b)`.

Because `a` and `b` are real, `a∗a − b∗b` and `a∗b` are real lists. So the imaginary part of the result is exactly `2(a∗b)`. The FFT computes the left side: squaring the values corresponds to convolving the packed list with itself.

**Check on the tiny example.** The real parts `−8, −20, −12` should equal `a∗a − b∗b = [1, 4, 4] − [9, 24, 16] = [−8, −20, −12]`. ✓

### The price: precision

The trick puts `a∗a`, `b∗b` and `a∗b` into the same numbers. An FFT's error is relative to the **largest** values around ([[ALG-04.04]]). If `b` is much larger than `a`, then `b∗b` is much larger than the product we want, and its error leaks into our result.

A measured case: 1,024 values each, `a` from 0 to 9 and `b` from 0 to 10^8.

| method | worst error | wrong coefficients |
|---|---:|---:|
| three transforms | 0.00008 | 0 of 2,047 |
| packed, two transforms | 437 | 2,043 of 2,047 |

There is a simple cure. Multiply the smaller list by a constant so that both lists have about the same size, and divide the result by it. Choose a power of two, since that scaling is exact.

### What it costs

Two transforms instead of three, so about a third of the time is saved. For size `2^20`, a measured pair of runs took 0.65 s with three transforms and 0.45 s with two.

### Example problem E1: the packed product

> **Problem.** Multiply two integer polynomials with only one forward transform.
>
> Limits in the local tests: values from −1000 to 1000.
>
> Example: `[1, 2]` and `[3, 4]` give `3 10 8`.

**From first reading to a plan.** Both lists have the same range, so packing is safe. The largest square is `10^6` per term, far below the danger zone for short lists.

**Testing.** The result is compared with the double loop. The edge cases are length 1, negative values, and one list much longer than the other.

{{code: ALG-04/realfft.contest.cpp region=snippet}}

### Getting both transforms out of one

Sometimes you need the transforms of `a` and `b` separately. They can be recovered from the packed transform `X`.

For a real list, the values at opposite positions are mirror images: `A[n − k]` is the conjugate of `A[k]`. This is because the points `w^k` and `w^(n−k)` are mirror images, and real coefficients do not disturb the mirroring. Combine `X[k] = A[k] + iB[k]` with the conjugate of `X[n − k]`, which is `A[k] − iB[k]`:

- `A[k] = (X[k] + conj(X[n − k])) / 2`
- `B[k] = (X[k] − conj(X[n − k])) / (2i)`

For `k = 0`, use `X[0]` in place of `X[n]`.

> [!pause] Quick check
> The packed value is `X[0] = 7 + 2i`. What are `A[0]` and `B[0]`?
>
> <details class="answer">
> <summary>Answer</summary>
>
> 7 and 2. At position 0 the transform is the plain sum of the list, so the sums of two real lists are packed there side by side.
>
> </details>

Splitting for arbitrary moduli in [[ALG-04.09]] uses this: four real lists travel in two complex transforms.

### A real list in a transform of half the size

One real list of length `n` can be packed as well. Put the even positions into the real part and the odd positions into the imaginary part. This gives a complex list of length `n/2`. Transform it, separate the two halves with the formulas above, and do **one last round of butterflies** by hand: `A[k] = E[k] + w^k·O[k]`. The work and the memory are halved. Arndt describes this wrapper and faster special versions [[book:ARN:443|(p. 431 printed)]].

### The transform as a circuit

Draw each butterfly as a box with two inputs and two outputs. A transform of size `n` is then a network with `log2 n` columns of `n/2` boxes, connected by wires. In CLRS this drawing is called an FFT circuit [[book:CLRS:1152|(section 30.3)]].

Two facts can be read from the drawing:

- **The work** is the number of boxes, `(n/2)·log2 n`.
- **The depth** is the number of columns, `log2 n`. The boxes in one column do not depend on each other. With enough processors, all of them could run at the same time.

For size 8 there are 3 columns with 4 boxes each: 12 boxes, but only 3 steps after each other. This is why compilers can compute several butterflies in one instruction, and why graphics processors are good at the job.

The drawing also explains a practical problem. In the last columns, the two inputs of a box lie `n/2` apart in memory. For large `n`, every box touches two far-away places, and the processor waits for memory. Serious libraries process several columns together on blocks that fit into the cache.

### Where the picture breaks

> [!picture] Where the suitcase differs
> The two loads do not lie side by side untouched.
>
> | The picture suggests | What is true |
> |---|---|
> | the loads never touch | inside the transform they are fully mixed |
> | a heavy load does not affect a light one | the error of the large list spoils the small one |
> | any two things can be packed | both lists must be real |
> | three travellers could share | a complex number has two parts, no more |

### Mistakes and misconceptions

> [!watch] Forgetting to halve
> The output for `[1, 2]` and `[3, 4]` is `6 20 16`, twice the right answer. The identity has the factor 2 in `2i·AB`.

> [!watch] Reading the real part
> The real parts are `a∗a − b∗b`. For the example that is `−8 −20 −12`. If both lists are equal, the real part is 0 everywhere, which is a good way to recognise this mistake.

> [!watch] Packing lists of very different sizes
> With values up to 9 and up to `10^8`, 2,043 of 2,047 coefficients were wrong in the measured run. Scale the lists to a similar size first, or use three transforms.

> [!watch] Packing complex lists
> If `a` already has imaginary parts, they mix with `b`, and nothing can be separated. The trick is only for real data.

> [!watch] Using the trick with an NTT
> Modulo `998244353` there is a number whose square is −1, but there is no "imaginary part" to read. The packed value is one remainder, and the two loads cannot be separated.

> [!watch] Optimising before testing
> A packed, table-driven, cache-friendly transform has many places for a mistake. Keep the simple version, and compare the two on random inputs after each change.

> [!watch] Ignoring position 0 when separating
> The formulas use `X[n − k]`. For `k = 0` this is `X[n]`, one past the end of the array. Take the index modulo `n`.

### Check yourself

**1. Compute by hand.** `(1 + 2i)²`, and which product does it contain?

<details class="answer">
<summary>Answer</summary>

`1 − 4 + 4i = −3 + 4i`. Half of the imaginary part is 2, which is `1·2`.

</details>

**2. True or false.** Packing halves the running time of a product.

<details class="answer">
<summary>Answer</summary>

False. It saves one of three transforms, about a third.

</details>

**3. Find the bug.** A program returns `−8 −20 −12` for `[1, 2]` and `[3, 4]`.

<details class="answer">
<summary>Answer</summary>

It reads the real part, which is `a∗a − b∗b`. In `(a + ib)²` the product `2ab` stands in the **imaginary** part. Take this and divide by 2.

</details>

**4. Predict.** You square a single polynomial `a`. Does packing help?

<details class="answer">
<summary>Answer</summary>

Not in this form. Squaring needs only one forward transform and one inverse already. The version with half the size does help, because the list is real.

</details>

**5. Compute.** How many boxes and how many columns has the circuit for size 1,024?

<details class="answer">
<summary>Answer</summary>

10 columns with 512 boxes each: 5,120 boxes.

</details>

**6. What changes if.** `b` is a list of zeros?

<details class="answer">
<summary>Answer</summary>

The packed list is `a` itself. The square is `a∗a`, the imaginary part is 0, and the result is the zero list, as it should be.

</details>

**7. Explain it back.** Why does a large `b` harm a product that is itself small?

<details class="answer">
<summary>Answer</summary>

The error is relative to the largest numbers in the array. The array contains `b∗b`, which is far larger than `a∗b`. Its rounding errors are then large compared with the small number we read.

</details>

### Change one thing

You need `a∗b` and `a∗c` for the same `a`, with all lists real. Predict how few transforms are enough.

Pack `b` and `c` into one list `b + ic`. Transform it and `a`, multiply, and transform back. The result is `a∗b + i(a∗c)`: the first product in the real part, the second in the imaginary part. That makes three transforms for two products, and no halving is needed.

### Quick recap

- `(a + ib) ∗ (a + ib)` has `2(a∗b)` as its imaginary part.
- Two transforms instead of three, about a third saved.
- Lists of very different size destroy the precision: scale them.
- The transforms of two real lists can be separated by mirror symmetry.
- The circuit has `log2 n` columns of independent butterflies.

You now have the full toolbox. The practice pack for this topic asks you to choose between its parts.

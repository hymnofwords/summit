---
id: ALG-04.03
title: "Iterative FFT"
level: L7
hard: false
prereqs: [ALG-04.02]
cues: ["FFT", "Cooley-Tukey", "butterfly", "bit reversal", "O(n log n)"]
---

> [!story] The tournament sheet
> An organiser must report a total for each of a million different combinations of the same million scores. Working each one out alone takes a million additions, so the whole job is 10^12 steps. But many combinations share their halves. If two half-size totals are ready, one addition and one subtraction give **two** full answers.
>
> Do that at every size: pairs, fours, eights and so on. A million is about `2^20`, so twenty rounds finish the job, with about half a million small steps in each.

The **fast Fourier transform** (FFT) applies this to the sum from [[ALG-04.02]]. It turns `O(n²)` into `O(n log n)`.

### The picture: rounds of a tournament

> [!picture] Every match produces two results
> In round 1, neighbours play. In round 2, the winners' tables of size two are merged into tables of size four, and so on.
>
> | In the tournament | In the program |
> |---|---|
> | a table for a group of 2, 4, 8, … | a finished transform of that size |
> | one match | one butterfly: `u + v` and `u − v` |
> | the weight on the second player | the factor `w` |
> | the seeding order | the bit-reversed order of the input |
> | number of rounds | `log2 n` |

![Two half-size transforms are merged: each pair of partial results gives two outputs](img/fft.svg)

### The idea in plain words

Split the coefficients into those at even positions and those at odd positions. Transform each half. The two halves need values only at half as many points, because squaring the points folds the circle onto itself: `w^k` and the opposite point `−w^k` have the same square. So one value from each half serves two answers.

### A tiny example by hand

Transform `a = [1, 2, 3, 4]`, the polynomial `1 + 2x + 3x² + 4x³`, at `1, i, −1, −i`.

Split it: the even positions give `[1, 3]`, the odd positions give `[2, 4]`. As a formula,

`A(x) = (1 + 3x²) + x·(2 + 4x²)`.

Each half depends only on `x²`, and at our four points `x²` is only ever 1 or −1.

| half | at `x² = 1` | at `x² = −1` |
|---|:---:|:---:|
| even: `1 + 3x²` | 4 | −2 |
| odd: `2 + 4x²` | 6 | −2 |

> [!pause] Predict first
> Which two answers use the numbers 4 and 6, and what are they?
>
> <details class="answer">
> <summary>Answer</summary>
>
> The points with `x² = 1` are 1 and −1. So `A(1) = 4 + 6 = 10` and `A(−1) = 4 − 6 = −2`.
>
> </details>

The other two points are `i` and `−i`, both with `x² = −1`. So `A(i) = −2 + i·(−2) = −2 − 2i` and `A(−i) = −2 − i·(−2) = −2 + 2i`.

The transform is `[10, −2 − 2i, −2, −2 + 2i]`. A program confirms it. We used four additions and subtractions after preparing the halves, instead of the full sixteen products.

### Going without recursion

The recursive version splits by even and odd again and again. Follow where each position ends up for size 8:

- after one split: `0 2 4 6 | 1 3 5 7`
- after two: `0 4 | 2 6 | 1 5 | 3 7`

The final order is `0 4 2 6 1 5 3 7`. Position 1 now holds element 4, and position 3 holds element 6. The rule is short: **write the position in binary and read it backwards**.

{{trace: ALG-04/fft.trace.md}}

It works because the first split looks at the lowest bit of the index and sends it to the most important place in the new position. The second split does the same with the next bit. After all splits, the bits stand in reverse order.

So the iterative algorithm first puts the input in bit-reversed order. After that, it only merges: blocks of size 1 become blocks of size 2, then 4, then 8.

> [!pause] Quick check
> For size 16, where does element 1 go?
>
> <details class="answer">
> <summary>Answer</summary>
>
> Index 1 is `0001` in four bits. Backwards it is `1000`, which is 8. The number of bits depends on the size: for size 8 the same element goes to position 4.
>
> </details>

### The precise version

Let `n` be a power of two.

1. Swap `a[i]` with `a[rev(i)]` for every pair, once per pair.
2. For `len = 1, 2, 4, …, n/2`, merge neighbouring blocks of length `len`. For each `k < len`, take `u = a[i + k]` and `v = a[i + k + len]·w`, where `w = e^(πik/len)`.
3. Store `u + v` at `i + k` and `u − v` at `i + k + len`.
4. For the inverse, use the conjugate of each `w`, and divide everything by `n` at the end.

{{code: ALG-04/fft.teach.cpp region=solve}}

Three parts of this code deserve a second look.

**The bit-reversal loop.** The variable `j` always holds the reverse of `i`. Adding 1 to `i` flips its trailing ones to zeros and sets the next bit. The inner loop does the same to `j`, starting from the **top** bit. The test `i < j` makes each pair swap once. Without it, every pair would be swapped twice and end up where it began.

**The table of roots.** `root[len + k]` holds `e^(πik/len)`. Each value is computed directly from its angle, not by repeated multiplication. This costs a little more once, and it keeps rounding errors small ([[ALG-04.04]] measures the difference). The table is `static`, so later calls reuse it.

**The butterfly.** The two results overwrite the two inputs, so no second array is needed. The value `u` must be copied first, because the first assignment destroys `a[i + k]`.

### Why it works

**In one breath.** Opposite points have equal squares, so each half-size value is used twice.

**In more detail.** Write `E` for the polynomial of the even-position coefficients and `O` for the odd ones, so `A(x) = E(x²) + x·O(x²)`. Let `w = e^(2πi/n)`. The squares `(w^k)² = e^(2πik/(n/2))` are the roots of unity of order `n/2`. So `E` and `O` are needed only at those `n/2` points, which is what their own half-size transforms provide.

For `k < n/2`:

- `A(w^k) = E(w^(2k)) + w^k·O(w^(2k))`.
- `A(w^(k+n/2)) = E(w^(2k)) − w^k·O(w^(2k))`, because `w^(n/2) = −1`, and `w^(2k+n) = w^(2k)`.

Those two lines are the butterfly. By induction on the size, if the half-size blocks hold correct transforms, the merged block does too. A block of size 1 is its own transform, which starts the induction. After the bit reversal, each block of the array holds the elements that the recursion would have given it, so merging neighbours is the right order.

**Check on the tiny example.** With `u = −2`, `v = i·(−2)`, the pair is `−2 − 2i` and `−2 + 2i`. ✓

### What it costs

There are `log2 n` rounds, and each does `n/2` butterflies: `(n/2)·log2 n` in total. For `n = 2^20` that is about `10.5` million butterflies per transform. A product needs three transforms. The recurrence is `T(n) = 2T(n/2) + O(n)`, the same as merge sort.

Multiplying two lists of length `10^5` took 0.15 s here with sines and cosines recomputed for each butterfly. The table version above avoids that. The memory is one complex array per input, 16 bytes per element. For size `2^20` that is 16 MB each.

### Example problem E1: a large product

> **Problem.** Multiply two integer polynomials quickly.
>
> Limits in the local tests: up to 12 coefficients, values from −100 to 100. The same code handles 10^5 coefficients.
>
> Example: `[1, 2]` and `[3, 1]` give `3 7 2`.

**From first reading to a plan.** The answer has `n + m − 1` coefficients. The algorithm needs a power of two, so take the smallest one that is at least that large. For lengths 2 and 2, the answer has 3 numbers and the transform has size 4. Fill with zeros, transform twice, multiply, transform back, round, and cut the list to `n + m − 1` entries.

**Testing.** The result is compared with the double loop. The edge cases are length 1, where the size is 1 and no round runs, and lengths where `n + m − 1` is exactly a power of two.

{{code: ALG-04/fft.contest.cpp region=snippet}}

### Where the picture breaks

> [!picture] Where the tournament differs
> The rounds match well. The rest needs care.
>
> | The picture suggests | What is true |
> |---|---|
> | the better player goes on and the other is out | both results of every butterfly are kept |
> | any number of players | this version needs a power of two; fill with zeros |
> | players meet as they arrive | the starting order is the bit-reversed one |
> | each match is independent of the round | the factor `w` depends on the round and on the position in the block |

### Mistakes and misconceptions

> [!watch] Leaving out the bit reversal
> Transforming `[1, 2, 3, 4]` gives `[10, −1 − i, −4, −1 + i]` instead of `[10, −2 − 2i, −2, −2 + 2i]`. The first value is right, because it is only the sum of all inputs. A product such as `(1 + 2x)(3 + x)` comes out as `5, 3.5 − 3.5i, 0, 3.5 + 3.5i`. Large imaginary parts give the mistake away.

> [!watch] Using a size that is not a power of two
> With size 6, the last round tries to merge blocks of length 4 that do not exist, and reads past the end of the array. A run with checked indexing stops there. Round the size up before the first call.

> [!watch] Rounding the longer input up instead of the output
> Lists of length 3 give an answer of length 5. Size 4 is a power of two and holds each input. Yet `[1, 2, 3]·[4, 5, 6]` becomes `22 13 28 27` instead of `4 13 28 27 18`: the last term, 18, wrapped onto the first.

> [!watch] Overwriting `u` before using it
> Writing `a[i+k] += v; a[i+k+len] = a[i+k] − v;` stores the old `u` in the second place, because `(u + v) − v = u`. Copy both values first.

> [!watch] Starting the next round's factors from the wrong angle
> In the round that builds blocks of size `2·len`, the angle step is `π/len`. Using `2π/len` rotates twice as fast. Blocks of size 2 still work, since their only factor is 1. So size-2 tests pass and size-4 tests fail. Always test size 8.

> [!watch] Swapping every index with its reverse
> Without `i < j`, index 1 swaps with 4, and later 4 swaps with 1. The array returns to its original order, and the result is the same as leaving out the bit reversal.

> [!watch] Transforming the same array twice by accident
> A second forward transform does not undo the first. It returns the list reversed (apart from position 0) and multiplied by `n`. If a result looks backwards and too large, count the calls.

### Check yourself

**1. Predict.** How many rounds does a transform of size 16 have, and how many butterflies per round?

<details class="answer">
<summary>Answer</summary>

Four rounds, since `2^4 = 16`, with 8 butterflies each, 32 in total.

</details>

**2. Compute by hand.** Where does position 6 go for size 8?

<details class="answer">
<summary>Answer</summary>

`6 = 110` in three bits. Read backwards it is `011 = 3`. The trace shows the same.

</details>

**3. Compute by hand.** Transform `[5, 3]`.

<details class="answer">
<summary>Answer</summary>

`[8, 2]`. One butterfly with factor 1 gives `5 + 3` and `5 − 3`.

</details>

**4. Find the bug.** A learner divides by 2 in every round of the forward transform and by `n` in the inverse.

<details class="answer">
<summary>Answer</summary>

The forward direction already divides by `n` in total, one factor 2 for each of the `log2 n` rounds. Together with the inverse the result is `n` times too small. Divide in one direction only.

</details>

**5. Estimate the cost.** How many butterflies does one product with answer length 300,000 need?

<details class="answer">
<summary>Answer</summary>

The size is `2^19 = 524,288`. One transform has `2^18 · 19 ≈ 5·10^6` butterflies, and three of them have about `1.5·10^7`.

</details>

**6. What changes if.** you want the transform of 1,000 numbers at exactly 1,000 points?

<details class="answer">
<summary>Answer</summary>

Filling with zeros to 1,024 gives the values at 1,024 **different** points, so it is not the same transform. For multiplying polynomials that does not matter. When exactly 1,000 points matter, Bluestein's method rewrites the sum as a convolution, which is then done with a power-of-two transform.

</details>

**7. Explain it back.** Why does one pair of half-size values give two answers?

<details class="answer">
<summary>Answer</summary>

The points `w^k` and `−w^k` have the same square. The even part is equal at both. The odd part is multiplied by `x`, so it changes sign. One answer adds, the other subtracts.

</details>

### Change one thing

Multiply **ten** polynomials of length 1,000. Does the order matter? Predict first.

Yes. Multiplying one after another makes a long list meet a short one nine times. Combining them in pairs, then pairs of pairs, keeps the lengths balanced. With many factors and a total length `L`, balanced merging costs `O(L log² L)`.

### Quick recap

- Split by even and odd positions; opposite points share the same squares.
- Bit reversal puts the input in the order of the finished recursion.
- `log2 n` rounds of `n/2` butterflies: `u + v` and `u − v`.
- The size is a power of two that covers the whole **output**.
- Divide by `n` once, in the inverse.

CLRS derives the same algorithm recursively and as a circuit [[book:CLRS:1152|(section 30.3)]]. Arndt compares many variants, including ones that use fewer trigonometric values [[book:ARN:428|(p. 416 printed)]].

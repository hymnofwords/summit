---
id: STR-06.05
title: "Strings with FFT, and the periodicity lemma"
level: L8
hard: true
prereqs: [STR-06.04]
cues: ["wildcard string matching", "FFT on strings", "convolution matching", "count mismatches per shift", "periodicity lemma", "Fine-Wilf"]
---

> [!story] The stencil on the wall
> A sign painter slides a stencil with a few holes cut out along a long painted wall, looking for every place where the colours under the solid parts match. Checking each place by eye takes the length of the stencil every time.
>
> A trick of optics helps: shine light through both at once, and the brightness at each offset measures the total disagreement. Dark spots are the matches.

When matching allows **wildcards**, or asks for the number of mismatches at every shift, automata stop working but **convolution** does not. A score for every alignment is one product of polynomials. The **periodicity lemma** explains which shifts can match at all.

### The picture: one product, all shifts

> [!picture] Slide and score at once
> Each coefficient of the product is the score of one alignment.
>
> | At the wall | In the program |
> |---|---|
> | the wall | the text |
> | the stencil | the pattern |
> | a cut-out hole | a wildcard, value 0 |
> | brightness at an offset | one coefficient |
> | total darkness | score 0, a match |
> | shining light once | one transform |

![All offsets cost about the same as one.](img/fft.svg)

### The idea in plain words

Give letters the values 1 to 26 and wildcards 0. The quantity `p·t·(p - t)²` is zero exactly when `p` or `t` is a wildcard or they are equal, and positive otherwise. Sum it over the window. Expanding the square gives three terms, each a convolution.

### A tiny example by hand

Pattern `a?c` against `abcabc`:

> [!pause] Before the table: predict
> At which starts does it match?

> [!pause] Predict first
> Why not use `(p - t)²` alone?

<details class="answer">
<summary>Then check</summary>

It would be positive where one side is a wildcard. The factors `p` and `t` switch the term off.

</details>

{{trace: STR-06/fft.trace.md}}

At 0 and at 3, where the window is `abc` and the wildcard covers the `b`.

### The precise version

Score `S(s) = Σ p_j t_{s+j} (p_j - t_{s+j})²` equals `Σ p³ t - 2 Σ p² t² + Σ p t³`. Reverse the pattern so the sum becomes a convolution coefficient at index `s + m - 1`. With values up to 26 and `m ≤ 2000`, the true score stays below the modulus 998244353, so zero modulo the prime means zero exactly.

{{code: STR-06/fft.teach.cpp region=solve}}

Rules to remember:

1. **Reverse the pattern** before multiplying.
2. **Wildcard is 0,** letters start at 1.
3. **Transform size** at least `n + m`.
4. **Bound the true score** or use random letter values for long patterns.

### Why it works

**In one breath.** Every alignment score is a coefficient of a product, and the transform computes all coefficients together.

**In more detail.** The product of polynomials with coefficients `t_i` and reversed `p` has, at index `k`, the sum of `t_i · p_{m-1-(k-i)}`. Setting `k = s + m - 1` gives `j = i - s`, the window at start `s`. Each term of the score is nonnegative, so the sum is zero only if every term is. The number theoretic transform multiplies exactly modulo the prime, avoiding the rounding of floating-point FFT.

**Check on the tiny example.** For start 0 the pairs are `(a,a)`, `(?,b)`, `(c,c)`: each term is zero. For start 1, `(a,b)` gives `1·2·1 = 2`. ✓

### What it costs

Three convolutions of size about `2(n + m)`, so `O((n + m) log (n + m))`.

| `n`, `m` | naive steps | transform steps |
|:---|:---|:---|
| 10^5, 10^4 | 10^9 | about 10^7 |

A separate pass per letter costs more, about one convolution per alphabet symbol, but counts mismatches exactly.

### Example problem E1: matching with wildcards

> **Problem.** Print the number of starts where the pattern matches the text, then the starts; `?` in either string matches anything.
>
> Limits: `n ≤ 24`, `m ≤ 5` in the tests.
>
> Example: pattern `a?c` in `abcabc` gives starts 0 and 3.

**Plan.** Three transforms summed, one inverse.

**Testing.** Compared with checking every start letter by letter, with wildcards on both sides.

**Contest version.**

{{code: STR-06/fft.contest.cpp region=snippet}}

### Counting matching letters

For the number of **agreeing** letters at each shift, loop over the alphabet: put 1 where the text has the letter and 1 where the reversed pattern has it, convolve, and add. For four letters, as in DNA problems, this is four convolutions. For larger alphabets, handle frequent letters by transform and rare letters by looping over their pairs of positions, the usual square-root split.

**Cyclic alignments.** To compare all rotations, double one string.

**Bitset alternative.** For `m` and `n` near `10^5` and a small alphabet, shifting and combining bitsets costs about `n·m/64` word operations, often fast enough and much shorter.

### The periodicity lemma

`p` is a **period** of `s` when `s[i] = s[i+p]` for all valid `i`. **Fine and Wilf:** if `s` has periods `p` and `q` and its length is at least `p + q - gcd(p, q)`, then `gcd(p, q)` is also a period.

The second program lists every period from the border chain:

{{code: STR-06/period.teach.cpp region=solve}}

**Why it is true, in short.** If `p < q`, then `q - p` is also a period of a shortened string, which is the subtraction step of Euclid's algorithm. Repeating it ends at the greatest common divisor, and the length condition is exactly what keeps enough letters at every step.

**Sharpness.** `aabaabaa` has length 8 and periods 3 and 7, yet 1 is not a period. The bound asks for length `3 + 7 - 1 = 9`, so one letter less is not enough.

### What follows from it

All periods of at most half the length are multiples of the smallest one. So the occurrences of a pattern in a window of twice its length form a single arithmetic progression, which lets an algorithm store many occurrences in three numbers. It also explains why the border chain of a string splits into `O(log n)` groups of equal differences, the fact behind series links in palindromic trees and the speed of several hard solutions.

### When to reach for convolution

Wildcards, "at most k mismatches at any shift", "best alignment of two strings", and anything that sums a product over all shifts. If only one exact pattern is wanted, the prefix function is simpler and faster.

### Worked example: mismatches at every shift

How many letters are wrong if `bca` is laid at each place of `abcabcab`?

| start | 0 | 1 | 2 | 3 | 4 | 5 |
|:---|:---:|:---:|:---:|:---:|:---:|:---:|
| agreeing `a` | 0 | 1 | 0 | 0 | 1 | 0 |
| all agreeing | 0 | 3 | 0 | 0 | 3 | 0 |
| wrong | 3 | 0 | 3 | 3 | 0 | 3 |

The first row is one convolution: ones where the text has an `a`, times ones where the pattern has an `a`, with the pattern reversed. The letters `b` and `c` need one more each. Their sum is the second row.

For DNA with four letters that is a fine method: four products, and you know the number of mistakes at every shift. For 26 letters it takes 26. If you only need an estimate, give each letter a random value `+1` or `-1` and use one product. On average equal letters contribute 1 and unequal ones 0. Several rounds reduce the error.

### Worked example: periods as a self-comparison

Lay `abaab` on itself with a shift `d` and count the agreeing letters.

| shift | overlapping letters | agreeing |
|:---:|:---:|:---:|
| 1 | 4 | 1 |
| 2 | 3 | 1 |
| 3 | 2 | 2 |
| 4 | 1 | 0 |

A shift is a period exactly if **all** overlapping letters agree: here only 3. For a plain string the prefix function finds this faster. But the table also works when some letters are unknown (`?`). Then the shift need only have no contradiction, meaning no pair of an `a` and a `b`. Convolution counts those pairs for all shifts at once.

A trap: with unknown letters, "no contradiction at shift 3" does not yet mean that the unknown ones can be filled in with period 3. Places 0 and 6 may contradict each other, though each agrees with the `?` at place 3. So also check the multiples of the shift. All of them together cost only `n/1 + n/2 + n/3 + …` look-ups.

Remember that a convolution counts for every shift at once. If you only need one shift, a plain loop is faster and has no rounding, no modulus and no reversal to get wrong.

### Where the picture breaks

> [!picture] Where the light differs
> The computation is exact or it is wrong.
>
> | The picture says | What to remember |
> |---|---|
> | brightness is approximate | the transform is exact modulo a prime |
> | a hole passes all light | a wildcard zeroes its term |
> | any long stencil | the score must not wrap the modulus |
> | one shine gives all | three terms need three products |

### Mistakes and misconceptions

> [!watch] Not reversing the pattern
> In a product of polynomials the coefficient `c` collects pairs with `i + j = c`. A window needs pairs with a fixed **difference** `i - j`. Without turning the pattern round, you add letters from unrelated places, and `a?c` "matches" anywhere. Store `p[m - 1 - j]`.

> [!watch] Giving a letter the value 0
> With `a = 0`, each term with an `a` is multiplied by 0 and vanishes. The pattern `a` then matches every place in `bcd`. The value 0 belongs to the wildcard alone. Start the letters at 1.

> [!watch] A transform that is too short
> A text of length 6 and a pattern of length 3 give a product of length 8. With size 4 the coefficients 4 to 7 are added onto 0 to 3, and real matches disappear. Use a power of two that is at least `n + m - 1`.

> [!watch] Using only the square of the difference
> The wildcard is stored as 0, so against `c = 3` it gives `(0 - 3)² = 9`. The sum is positive, and `a?c` never matches `abc`. The factors `p` and `t` switch off each term that touches a wildcard.

> [!watch] Rounding with large values
> A match means "the sum is exactly 0". A transform with `float` has about seven digits, while the sums reach 10^9 and more. A true zero comes out as 37.2, or a small mismatch as 0. Use a number-theoretic transform, which computes in whole numbers.

> [!watch] Reading the coefficient `s`
> The window that starts at `s` ends up in coefficient `s + m - 1`, because the pattern was reversed. If you read `s`, all matches are reported `m - 1` places too late, and the last ones are missing. Test with a pattern equal to the text: the only match is 0.

> [!watch] A sum that reaches the modulus
> A single term can be 67,626 (letters 26 and 9). With 100,000 letters the sum may pass 998,244,353 and can by chance be a multiple of it: a false match. Multiply each term by a random weight, or test the few reported places directly.

### Check yourself

**1. Predict.** Pattern `??` in a text of length 5.

<details class="answer">
<summary>All</summary>

4 starts, `5 - 2 + 1`. A pattern of wildcards fits everywhere it has room.

</details>

**2. True or false.** If `s` of length 7 has periods 3 and 5, then 1 is a period.

<details class="answer">
<summary>3 + 5 - 1</summary>

True: the bound is 7.

</details>

**3. Find the bug.** The coefficient `-2` is written as `-2` in unsigned arithmetic.

<details class="answer">
<summary>Modulus</summary>

In unsigned arithmetic `-2` is a huge number, which is not -2 modulo `P`. Write `P - 2`.

</details>

**4. What changes if....** only the text has wildcards?

<details class="answer">
<summary>Simpler</summary>

The formula stays the same. The factor for the pattern is never 0 now, so it can be left out, which saves a little. Nothing becomes wrong if it stays.

</details>

**5. Compute by hand.** Term for letters `b` and `c`.

<details class="answer">
<summary>Values 2 and 3</summary>

6: `2 · 3 · (2 - 3)² = 6 · 1`.

</details>

**6. Explain it back.** Why is zero a proof of a match?

<details class="answer">
<summary>Nonnegative</summary>

A sum of nonnegative terms is zero only if all are.

</details>

**7. Cost.** Twenty-six convolutions against three?

<details class="answer">
<summary>Alphabet</summary>

About nine times as much: `26 / 3 ≈ 8.7`. So one formula for all letters is worth the effort when the alphabet is large.

</details>

### Worked example: the three terms

Pattern `ab` has values 1 and 2. The window `ab` of the text also has values 1 and 2, so each factor `(p - t)²` vanishes and the score is 0. The window `ba` gives `1·2·1 + 2·1·1 = 4`. Expanded for the window `ba`: the first term is `Σ p³ t = 1·2 + 8·1 = 10`, the second is `2 Σ p² t² = 2·(4 + 4) = 16`, and the third is `Σ p t³ = 1·8 + 2·1 = 10`. Then `10 - 16 + 10 = 4`, the same number.

With a wildcard in the second place, `a?`, only the first pair counts, and both `ab` and `aa` score 0.

### Worked example: periods

For `abaababaaba` the border chain has lengths 6, 3 and 1, so the periods are 5, 8, 10 and 11. Periods 5 and 8 would force period 1 only from length `5 + 8 - 1 = 12`, and this word has length 11: it is exactly one letter short, which is why it can have both without being a single repeated letter. Fibonacci words are the standard example of this tightness.

### Where hard problems use periods

In a sliding comparison, if a pattern of length `m` occurs at two starts closer than `m / 2`, the distance is a period, and further occurrences continue at the same step. Storing a whole progression as start, step and count keeps the total work small even when a pattern occurs a linear number of times in every block. Problems about "all occurrences in a window", with many queries, usually rest on this.

### Change one thing

Report the shifts with **at most** one mismatch. Predict the obstacle. The weighted score no longer counts mismatches, so count agreements per letter instead.

### Variants and extensions

- **Letter by letter.** For each letter, mark its places in text and pattern with 1 and multiply. With 4 letters that is 4 convolutions ([[ALG-04.07]]).
- **Bitsets.** Keep all places that still fit. For each pattern letter, shift and AND. Cost `n·m/64` ([[BITS-03.04]]).
- **Frequent and rare letters.** Use FFT for letters that occur often and direct pairs for the rare ones ([[DS-11.02]]).
- **Wildcards.** `Σ p·t·(p − t)²` is 0 exactly for a match, if a wildcard counts as 0. A formula without squares needs random weights ([[ALG-04.07]]).

### What to practise next

- Expand the three terms by hand.
- Check the lemma on `abaab`.
- Continue with runs.

### Quick recap

- Scores are coefficients.
- Wildcards switch terms off.
- Periods obey Euclid.
- Exact arithmetic matters.

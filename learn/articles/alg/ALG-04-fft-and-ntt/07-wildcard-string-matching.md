---
id: ALG-04.07
title: "Wildcard string matching"
level: L7
hard: false
prereqs: [ALG-04.06]
cues: ["wildcard matching", "FFT string matching", "sum of squared differences", "don't care characters", "convolution for alignment"]
---

> [!story] The stencil
> A sign painter has a stencil of five letters. Some places in it are cut out completely, so any letter may show there. The painter slides the stencil along a banner with 200,000 letters and asks at each position: does every solid letter agree with the banner?
>
> With a long stencil, say 100,000 letters, checking letter by letter takes up to `10^10` comparisons. The usual fast matching algorithms rely on "equal to" being transitive, and with holes it is not: `a` matches `?`, and `?` matches `b`, but `a` does not match `b`.

What the painter wants is one number per position that is 0 when everything fits. It turns out that all these numbers can be computed together.

### The picture: a penalty that is zero only for a perfect fit

> [!picture] Add up penalties, look for zero
> Each place in the stencil hands out a penalty. If no place complains, the total is zero.
>
> | At the banner | In the program |
> |---|---|
> | a solid letter | a positive number, `a = 1, b = 2, …` |
> | a hole | the number 0 |
> | the penalty at one place | `p·t·(p − t)²` |
> | one position of the stencil | one index of a convolution |
> | a perfect fit | total penalty 0 |

![A hole has value 0, so its penalty is 0 against any letter](img/wildcard.svg)

### The idea in plain words

Two letters agree when their difference is 0. Squaring the difference makes every disagreement positive, so disagreements cannot cancel. Multiplying by both values switches the penalty off when either side is a hole. Then the total over the stencil is 0 **exactly** when all places are compatible.

The total is a sum of products of a pattern part and a text part, at a fixed shift. That is a convolution after one list is reversed, so all shifts are computed at once.

### A tiny example by hand

Take the pattern `a?c` and the texts `abc` and `abb`. Give the letters the values `a = 1, b = 2, c = 3`, and the hole 0.

| place | `p` | `t` in `abc` | penalty | `t` in `abb` | penalty |
|:---:|:---:|:---:|:---:|:---:|:---:|
| 0 | 1 | 1 | `1·1·0² = 0` | 1 | 0 |
| 1 | 0 | 2 | `0·2·2² = 0` | 2 | 0 |
| 2 | 3 | 3 | `3·3·0² = 0` | 2 | `3·2·1² = 6` |

The totals are 0, a match, and 6, no match.

> [!pause] Predict first
> Without the factor `p·t`, what penalty does place 1 give for `abc`?
>
> <details class="answer">
> <summary>Answer</summary>
>
> `(0 − 2)² = 4`. The hole would complain about every letter. The factor `p·t` is what makes it silent.
>
> </details>

The program's trace for the pattern `ab` against the text `ab` shows the same: no place complains.

{{trace: ALG-04/wildcard.trace.md}}

### The precise version

Let the text `t` have length `n` and the pattern `p` have length `m ≤ n`. For a start position `s`, define

`D(s) = Σ p[i]·t[s+i]·(p[i] − t[s+i])²`, for `i = 0, …, m − 1`.

Expand the square:

`D(s) = Σ p[i]³·t[s+i] − 2·Σ p[i]²·t[s+i]² + Σ p[i]·t[s+i]³`.

In words: three sums, each made of "a list built from the pattern" times "a list built from the text", with a fixed difference `s` between the indices.

A convolution fixes the **sum** of the indices. So reverse the pattern: let `r[j] = p[m − 1 − j]`. Pattern place `i` is now at `j = m − 1 − i`, and `j + (s + i) = s + m − 1` for every `i`. The value for start `s` is found at **index** `s + m − 1`.

{{code: ALG-04/wildcard.teach.cpp region=solve}}

The steps in `wildcardMatch`:

1. Map letters to 1, 2, 3, … and `?` to 0.
2. For each of the three terms, build a list from the reversed pattern and one from the text, with the right powers.
3. Convolve and add into `total`, with the factor −2 for the middle term.
4. Report every `s` with `total[s + m − 1] == 0`.

> [!pause] Quick check
> The text has length 7 and the pattern length 3. Which indices of the result are read?
>
> <details class="answer">
> <summary>Answer</summary>
>
> `s` runs from 0 to 4, so the indices are 2 to 6. The entries 0, 1, 7 and 8 belong to positions where the stencil hangs over an edge.
>
> </details>

### Why it works

**In one breath.** A sum of terms that are never negative is zero only when every term is.

**In more detail.** All values are at least 0 and a square is at least 0, so each penalty is at least 0. A penalty is 0 exactly when one of its factors is: `p[i] = 0`, a hole in the pattern; or `t[s+i] = 0`, a hole in the text; or `p[i] = t[s+i]`, equal letters. These are the three ways to be compatible. If all places are compatible, `D(s) = 0`. If one is not, its penalty is at least 1, no other term is negative, and `D(s) ≥ 1`.

The expansion changes the form and not the value: `p·t·(p² − 2pt + t²) = p³t − 2p²t² + pt³`.

**Check on the tiny example.** For `p = 3, t = 2`: `27·2 − 2·9·4 + 3·8 = 54 − 72 + 24 = 6`. ✓

Notice that the separate sums are large and their combination is small. This matters for precision.

### What it costs

Three convolutions of size about `n + m`, so `O((n + m) log(n + m))`. Written plainly that is nine transforms. Adding the three products **before** transforming back reduces it to six forward transforms and one inverse.

For precision, look at one term: with values up to 26, `p³·t ≤ 26⁴ = 456,976`. Times `m = 10^5` places this gives about `4.6·10^10`. That is far below `2^53`, so rounding is safe by the rule of [[ALG-04.04]].

### Example problem E1: the stencil

> **Problem.** Given a text and a pattern of lower-case letters and `?`, print all positions where the pattern fits. A `?` on either side matches any letter.
>
> Limits in the local tests: lengths up to 14.
>
> Example: pattern `a?c` in the text `abcaxc` fits at positions 0 and 3.

**From first reading to a plan.** Holes on **both** sides rule out ordinary matching with a prefix function. A bitset solution is possible: about `n·m/64` steps, which is `1.6·10^8` for lengths of `10^5`. The transform is safer for the largest limits.

**Testing.** The comparison tries every position letter by letter. Edge cases: a pattern of only holes, which fits everywhere; and a pattern longer than the text, which fits nowhere.

{{code: ALG-04/wildcard.contest.cpp region=snippet}}

### Counting agreements instead of testing for a perfect fit

Sometimes you want **how many** letters agree at each shift, for example to allow up to `k` errors. Then use one convolution per letter:

1. For the letter `a`, make a list with 1 where the text has `a` and 0 elsewhere. Do the same for the reversed pattern.
2. Their convolution at index `s + m − 1` counts the places where both have `a`.
3. Add up over all letters.

For the text `abab` and the pattern `ab`, the counts at the shifts 0, 1, 2 are 2, 0, 2. The number of errors is `m` minus the count, minus the holes.

With 4 letters, as in DNA, this needs four products. With 26 it needs 26, and the penalty method is better if you only need perfect fits.

### When only the pattern has holes

Then `t` is never 0 and the factor `t` can go. The penalty is `p·(p − t)² = p³ − 2p²t + pt²`. The first part does not depend on the shift, so two convolutions are enough.

### Matching in two dimensions

Now the text is a grid with `H` rows and `W` columns, and the pattern is a smaller grid. One list is still enough. Write the text row by row. Write the pattern row by row too, but **with the row length of the text**: the cell in row `i` and column `j` goes to the place `i·W + j`. All places between the pattern's rows are holes. Now a shift by `r·W + c` puts the pattern on row `r` and column `c`.

**Example.** The text is `1 2 3 / 4 5 6`, the pattern is `1 0 / 0 1`. In one line: text `1 2 3 4 5 6`, pattern `1 0 0 0 1`. At shift 0 the sum of products is `1 + 5 = 6`, at shift 1 it is `2 + 6 = 8`. These are the two diagonals. ✓

Read only the shifts at which the pattern fits, so `c + w ≤ W` for a pattern of width `w`. At other shifts it would wrap round into the next row. The cost is that of one line of length `H·W`. If you need the full product of two grids, use rows of length `W + w − 1`, so that nothing runs into the next row. For small patterns, bitsets are often faster ([[DS-16.04]]).

### An exact version with random values

You can also work modulo `998244353` with the NTT. Give each letter a random nonzero value modulo the prime. The sum `Σ p·t·(p − t)` is enough here, without the square. It is always 0 for a fit. For a misfit it is 0 only by coincidence, with a chance of about `3/p`, because the sum is a nonzero polynomial of degree 3 in the random values. Over `10^5` positions the chance of any mistake is below 0.001. The answer has no rounding, but it is only very probably right.

### Where the picture breaks

> [!picture] Where the stencil differs
> The stencil has a fixed length, and each hole covers exactly one letter.
>
> | The picture suggests | What is true |
> |---|---|
> | a hole could cover several letters | `?` stands for exactly one letter; a `*` needs a different method |
> | a small penalty means nearly a match | the size depends on the letter codes: `a` against `z` costs more than `y` against `z` |
> | the painter stops at the first complaint | all positions are computed in full |
> | one stencil is cheap, so many are too | every new pattern needs new transforms |

### Mistakes and misconceptions

> [!watch] Forgetting to reverse the pattern
> For the text `abc` and the pattern `ab`, position 0 should fit. Without the reversal the program compares `ba` at each shift and reports nothing. With a palindrome such as `aba` the error does not show.

> [!watch] Reading index `s` instead of `s + m − 1`
> For `m = 3` the answers come out two positions late, and positions 0 and 1 look at a stencil hanging over the edge. Check with a pattern equal to the whole text: the only valid index is `m − 1`.

> [!watch] Giving the hole a value other than 0
> With `? = 27`, the hole is an ordinary letter that agrees only with other holes. The pattern `a?c` no longer fits `abc`.

> [!watch] Starting the letters at 0
> With `a = 0`, every `a` behaves like a hole, and `aaa` fits every text. Letters must start at 1.

> [!watch] Dropping the square
> The sum `Σ p·t·(p − t)` can cancel. The pattern `ab` against the text `ba` gives `1·2·(1 − 2) + 2·1·(2 − 1) = −2 + 2 = 0`, a false match. The square, or random values, prevents it.

> [!watch] Comparing a rounded sum with 0
> At a true match the sum should be 0 and comes out as 0.000001. `== 0` misses it, and `< 0.5` may be wrong for large sums. Round each of the three convolutions to a whole number first, and add these.

> [!watch] Using character codes directly
> With `a = 97, …, z = 122`, a term reaches `122⁴ ≈ 2.2·10^8`. Times `10^5` places this is `2.2·10^13`: 480 times larger than with 1 to 26, and closer to trouble for nothing.

### Check yourself

**1. Compute by hand.** What is the penalty of `p = 1` against `t = 2`?

<details class="answer">
<summary>Answer</summary>

`1·2·(1 − 2)² = 2`. By the expansion: `1·2 − 2·1·4 + 1·8 = 2`. ✓

</details>

**2. Predict.** A pattern of four holes is matched against a text of length 10. What is printed?

<details class="answer">
<summary>Answer</summary>

All seven positions 0 to 6. Every penalty has the factor `p = 0`.

</details>

**3. True or false.** Penalties at different places can cancel, so a total of 0 may hide a misfit.

<details class="answer">
<summary>Answer</summary>

False. Each penalty is at least 0. That is the reason for the square.

</details>

**4. Find the bug.** The middle term is added with the factor +2.

<details class="answer">
<summary>Answer</summary>

The total is then `p·t·(p + t)²`, which is positive for equal letters. The program finds only positions where every place has a hole.

</details>

**5. What changes if.** there are no holes at all?

<details class="answer">
<summary>Answer</summary>

Everything still works, but it is a waste. The prefix function or the Z-function solves it in linear time with less code; see [[STR-02]].

</details>

**6. Explain it back.** Why does reversing one list turn "same shift" into a convolution?

<details class="answer">
<summary>Answer</summary>

At a fixed shift the index difference `(s + i) − i` is constant. After the reversal, place `i` sits at `m − 1 − i`, and the index **sum** `s + m − 1` is constant. A convolution groups pairs by their index sum.

</details>

### Change one thing

Allow upper and lower case to match each other, so `A` fits `a`. Predict what must change.

Only the mapping. Convert to lower case before assigning numbers. If instead `a` fits `A` but not the other way round, the relation is not symmetric, and you need a new penalty.

### Quick recap

- The penalty `p·t·(p − t)²` is 0 exactly for equal letters or a hole.
- Expanding it gives three convolutions.
- Reverse the pattern and read index `s + m − 1`.
- Letters from 1, holes 0, round before comparing.
- To count agreements, use one convolution per letter.

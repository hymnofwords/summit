---
id: ALG-04.08
title: "AtCoder Library convolution"
level: L7
hard: false
prereqs: [ALG-04.07]
cues: ["AtCoder convolution", "polynomial power", "dice sums", "binary exponentiation of polynomials", "truncation"]
---

> [!story] The dice table
> A player keeps a table with the number of ways to throw each total. With the table for `k` dice, one more pass gives the table for `k + 1`. For a thousand dice that is a thousand passes.
>
> A friend suggests: combine the table for 500 dice **with itself**. The result is the table for 1,000. And the table for 500 comes from the one for 250. Ten doublings replace a thousand passes.

This lesson uses a convolution as a ready-made part, in the way the AtCoder Library offers it, and builds a power of a polynomial with it.

### The picture: gluing tables together

> [!picture] A table can be combined with itself
> Combining two tables is one convolution. The order of combining does not matter.
>
> | At the dice table | In the program |
> |---|---|
> | one die with faces 1 and 2 | the polynomial `x + x²` |
> | the table for `k` dice | the polynomial `(x + x²)^k` |
> | putting two groups of dice together | multiplying two polynomials |
> | totals that are too large to matter | terms above the limit, cut off |
> | the ready-made tool | `atcoder::convolution(a, b)` |

![Squaring doubles the number of dice; terms above the limit are cut after each step](img/acl.svg)

### The idea in plain words

Fast exponentiation computes `3^13` with a few squarings and multiplications. It needs only one property: grouping does not change the result. Polynomials multiplied by convolution have this property too. So `p^k` takes about `log2 k` squarings. If only totals up to a limit are wanted, everything above it is thrown away after each step, and the lists stay short.

### A tiny example by hand

A die with the faces 1 and 2 is `x + x²`. Two of them:

{{trace: ALG-04/acl.trace.md}}

`(x + x²)² = x² + 2x³ + x⁴`. There are two ways to reach 3, namely 1+2 and 2+1.

> [!pause] Predict first
> Three such dice: how many ways lead to a total of 4?
>
> <details class="answer">
> <summary>Answer</summary>
>
> 3. One die shows 2 and the other two show 1, and any of the three can be the one with 2. The product `(x² + 2x³ + x⁴)(x + x²) = x³ + 3x⁴ + 3x⁵ + x⁶` agrees.
>
> </details>

With the limit 4, the terms `3x⁵` and `x⁶` are cut. The answer for the totals 0 to 4 is `[0, 0, 0, 1, 3]`.

### The library's convolution

The AtCoder Library (ACL) is a free collection of tested algorithms, and AtCoder's judge has it installed. The call is

`auto c = atcoder::convolution(a, b);`

after `#include <atcoder/convolution>`. These are the facts to know before you use it:

- `a` and `b` are vectors of an integer type or of `atcoder::modint998244353`. The default modulus is `998244353`; another one is given as a template argument, `convolution<985661441>(a, b)`.
- The result has length `n + m − 1`. If either input is empty, the result is empty.
- The modulus must be prime, and `mod − 1` must be divisible by a power of two that is at least `n + m − 1`.
- `convolution_ll(a, b)` returns exact values without a modulus, as long as every result fits into `long long`. Inside, it uses three primes, the idea of [[ALG-04.09]].

Summit works offline and most judges do not have the ACL. So this lesson uses its own `convolve` from [[ALG-04.05]], which has the same call shape.

### The precise version

To compute the coefficients 0 to `L` of `p^k`:

1. Start with `result = [1]`, the polynomial 1.
2. While `k > 0`: if `k` is odd, set `result = result · p`. If more bits follow, set `p = p · p`. Halve `k`.
3. After each product, cut the list to `L + 1` entries.
4. At the end, fill `result` with zeros up to `L + 1` entries.

{{code: ALG-04/acl.teach.cpp region=solve}}

Follow it for `k = 5 = 101` in binary. The lowest bit is 1, so `result = p`; then `p` becomes `p²`. The next bit is 0, so nothing is multiplied; `p` becomes `p⁴`. The last bit is 1: `result = p·p⁴ = p⁵`. The test `k > 1` skips a final squaring that nobody would use.

### Why it works

**In one breath.** Grouping does not matter, and high powers can never come back down.

**The power.** Call the original polynomial `q` and the original exponent `K`. Before each round the statement `result · p^k = q^K` holds. At the start it reads `1 · q^K`. If `k` is odd, one factor `p` moves into `result`. Then `p^k` with `k` even equals `(p²)^(k/2)`. So the statement stays true, and at `k = 0` it says `result = q^K`.

**The cut.** Exponents only add, and they are never negative. A term `x^e` with `e > L`, multiplied by anything, gives exponents of at least `e`, which are above `L` too. So it can never influence the coefficients 0 to `L`, and removing it early is safe.

**Check on the tiny example.** Cut `(x + x²)²` at limit 3, giving `x² + 2x³`. Multiply by `x + x²`: `x³ + 3x⁴ + …`. The coefficient of `x³` is still right. But the coefficient of `x⁴` is only right if you cut at 4. The cut limit must be the largest total you will read. ✓

### What it costs

At most `2·log2 k` products, each on lists of length up to `L + 1`: `O(L log L log k)`. For `L = 10^5` and `k = 10^9`, that is at most 60 products of size `2^18`, three transforms each, with about `2.4·10^6` butterflies per transform. The total is about `4·10^8` butterflies: a few seconds with the simple code, and under a second with a fast library.

The memory is a few lists of length `2^18`.

### Example problem E1: many dice

> **Problem.** You throw `k` dice whose faces show 1 to `f`. For every total from 0 to `L`, print the number of ways modulo 998244353.
>
> Limits in the local tests: `k ≤ 30`, `L ≤ 60`.
>
> Example: `f = 2, k = 3, L = 4` gives `0 0 0 1 3`.

**From first reading to a plan.** "The number of ways for every total" and "k equal, independent choices" mean a power of one polynomial. The modulus is the NTT prime. The answer needs exactly `L + 1` numbers, also when the largest possible total `k·f` is smaller than `L`.

**Testing.** The brute force adds one die at a time with a simple dynamic program. Edge cases: `L = 0`, where the answer is 0 unless `k = 0`; and `k·f < L`, where the list ends in zeros.

{{code: ALG-04/acl.contest.cpp region=snippet}}

### From counts to chances

The chance of a total is the number of ways divided by `f^k`. With floating point, start with the polynomial that has `1/f` at each face. Modulo a prime, multiply the counts by the inverse of `f^k`. The result is the usual "fraction modulo p", and it cannot be read as a decimal number.

Different dice are no problem: multiply their different polynomials. A die that shows 6 more often gets a larger coefficient at `x⁶`.

### Many different factors

Suppose you must multiply 1,000 **different** short polynomials. Multiplying them one after another keeps meeting a long list with a short one. Three better plans are:

- **Halves.** Multiply the first half, multiply the second half, combine. With total length `T` this costs `O(T log² T)`.
- **A queue.** Take two lists from the front, multiply them, and put the result at the back. The effect is similar and the code is shorter.
- **A priority queue** that always takes the two shortest lists, when the lengths differ a lot.

> [!pause] Quick check
> Four lists of length 1,000. One after another, or in halves: how long are the lists in each product?
>
> <details class="answer">
> <summary>Answer</summary>
>
> One after another: about 1,000 with 1,000, then 2,000 with 1,000, then 3,000 with 1,000. In halves: 1,000 with 1,000 twice, then 2,000 with 2,000. For four lists the gain is small. For a thousand lists the first way does 999 products with an average length of 500,000, and the second only 10 levels.
>
> </details>

### A faster way for very large powers

If the constant term of `p` is 1, then `p^k = exp(k·log p)` for polynomials cut at `x^(L+1)`. Both functions can be computed in `O(L log L)`, so the factor `log k` disappears. [[ALG-05]] builds them. For a contest, squaring is usually fast enough and much easier to write.

### Where the picture breaks

> [!picture] Where the dice table differs
> The table counts real throws. The program keeps less information.
>
> | The picture suggests | What is true |
> |---|---|
> | the entries are true counts | they are remainders modulo a prime |
> | the whole table is kept | everything above the limit is gone for good |
> | a pair of dice is thrown together | the dice stay different: 1+2 and 2+1 count as two ways |
> | each combination step costs the same | with small `k`, most steps work on very short lists |

### Mistakes and misconceptions

> [!watch] Not cutting the lists
> With `f = 6` and `k = 10^6`, the full power has 6 million coefficients, even if only 100 totals are asked for. The answer is right, but memory and time explode. Cut after every product.

> [!watch] Cutting to `L` entries instead of `L + 1`
> The totals 0 to `L` are `L + 1` numbers. With `L = 4` the last answer, 3, disappears from the example.

> [!watch] Starting `result` with `[0]`
> Zero times anything stays zero, and the program prints only zeros. The neutral start for a product is the polynomial 1, which is `[1]`.

> [!watch] Forgetting that a die has no face 0
> The die `x + x²` has a 0 at position 0: the list is `[0, 1, 1]`. With `[1, 1]` the faces would be 0 and 1, and all totals would shift down by `k`.

> [!watch] Printing fewer than `L + 1` numbers
> For `f = 2, k = 1, L = 5`, the power has only 3 entries. Without the final `resize` the output has 3 numbers instead of 6.

> [!watch] Squaring once too often
> Without `k > 1`, the last round squares `p` for nothing. With lists of length `10^5` this adds one whole product, often the most expensive one. It is not wrong, only slower.

> [!watch] Calling the library with a modulus that does not fit
> `convolution<1000000007>` does not work: the library requires a suitable power of two in `mod − 1`. Use the exact version or three primes.

### Check yourself

**1. Predict.** What does `polyPower(p, 0, 3)` return?

<details class="answer">
<summary>Answer</summary>

`[1, 0, 0, 0]`. An empty product is 1: with no dice, the total 0 is reached in exactly one way.

</details>

**2. Compute by hand.** Four coins; heads counts 1, tails 0. How many ways give a total of 2?

<details class="answer">
<summary>Answer</summary>

The coin is `1 + x`, and `(1 + x)⁴ = 1 + 4x + 6x² + 4x³ + x⁴`. The answer is 6.

</details>

**3. Trace.** Which products are computed for `k = 6`?

<details class="answer">
<summary>Answer</summary>

`6 = 110` in binary. First `p²`, then `result = 1·p²`, then `p⁴`, then `result = p²·p⁴ = p⁶`. Two squarings and two multiplications, one of them by 1.

</details>

**4. True or false.** Cutting at `L` in the middle may change the coefficient of `x^L` in the end.

<details class="answer">
<summary>Answer</summary>

False. That coefficient is built only from terms with exponents of at most `L`, and none of those is removed.

</details>

**5. Find the bug.** A learner cuts `result` but never `p`.

<details class="answer">
<summary>Answer</summary>

The answer is right, but `p` doubles its length in each round. After 20 rounds it has a million times its original length.

</details>

**6. What changes if.** the dice are identical and the order does not count?

<details class="answer">
<summary>Answer</summary>

Then 1+2 and 2+1 are the same throw, and powers count too much. You count multisets, which needs a different generating function; see [[CMB-07]].

</details>

**7. Explain it back.** Why are ten squarings enough for 1,000 dice?

<details class="answer">
<summary>Answer</summary>

Each squaring doubles the number of dice in the table. After nine squarings the table stands for 512 dice, and 1,000 is a sum of the available powers 512, 256, 128, 64, 32 and 8.

</details>

### Change one thing

You want the number of ways to reach each total with **at most** `k` dice. Predict a trick that uses the same function.

Add a "no die" option: the polynomial `1 + x + … + x^f` allows a die to show 0. But then "die 1 unused, die 2 shows 3" and "die 1 shows 3, die 2 unused" count separately. To count sequences of length at most `k`, sum `p^0 + p^1 + … + p^k` instead. Use halving: `S(2m) = S(m) + p^m·(S(m) − 1)`, where `S(m) = p^0 + … + p^m`.

### Quick recap

- `atcoder::convolution(a, b)` works modulo an NTT prime and returns `n + m − 1` values.
- Powers of a polynomial use the same squaring as powers of a number.
- Cut to `L + 1` entries after each product; high terms never come back.
- Start with `[1]`, end with a `resize`.
- Many different factors: combine in halves.

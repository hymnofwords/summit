---
id: ALG-03.08
title: "AND, OR and XOR convolutions"
level: L6
hard: true
prereqs: [ALG-03.07]
cues: ["sum over pairs with a OR b equal to k", "AND convolution", "XOR convolution", "Walsh-Hadamard transform", "subset convolution"]
---

> [!story] Two shelves of parcels
> A depot has two belts. Each parcel carries a 17-bit tag. For every tag `k`, how many pairs, one from each belt, combine to `k`? "Combine" might mean OR, AND or XOR.
>
> With 131,072 possible tags, comparing every tag pair is 1.7 × 10^10 operations.

The first idea loops over every pair of tags and adds `a[i] × b[j]` into `c[i ∘ j]`, where `∘` is the operation. That is 4^n steps. The sums from [[ALG-03.05]] have a gift to offer: a transform in which the messy pairing turns into a plain multiplication. **What would you have to compute so that each output depends on one input position only?**

### The picture: translate, multiply, translate back

> [!picture] A conversation through an interpreter
> Two people speak a language where combining sentences is hard. You translate both into a second language, where combining means "multiply word by word", then translate the answer back.
>
> | In the conversation | In the convolution |
> |---|---|
> | the original sentences | tables `a` and `b` |
> | translating | the transform `T` |
> | word-by-word combination | pointwise multiplication |
> | translating back | the inverse transform |
> | the hard rule of combining | pairs with `i ∘ j = k` |
>
> **Where the picture breaks:** a translation can lose meaning. These transforms are exact, and each has an exact inverse.

> [!picture] A second view: shoppers and bags
> For OR: ask how many pairs fit inside a bag `m`. Both items must fit, so the count is (items of `a` inside `m`) times (items of `b` inside `m`).
>
> | In the shop | In the OR convolution |
> |---|---|
> | the bag `m` | a mask |
> | items fitting from belt A | subset sum of `a` |
> | items fitting from belt B | subset sum of `b` |
> | pairs that fit together | their product |
> | the bag that exactly holds them | undo the sum |
>
> **Where the picture breaks:** bags hold items, but XOR is not about fitting at all. It needs another idea.

### The idea in plain words

Pick a transform `T` so that `T(c)` equals `T(a)` times `T(b)`, entry by entry. For OR, `T` is the subset sum. For AND it is the superset sum. For XOR it is the Walsh–Hadamard transform, which adds and subtracts.

![Two tables are transformed, multiplied entry by entry, and the product is transformed back.](img/08.svg)

> [!pause] Predict
> For one bit, `a = (a0, a1)`, `b = (b0, b1)`. What is the OR convolution at 0?
>
> <details class="answer">
> <summary>Only one pair</summary>
>
> `a0 × b0`, since only 0 OR 0 is 0.
>
> </details>

### Trace example: four entries, four operations

{{trace: ALG-03/08.trace.md}}

The table shows everything for `a = 1, 2, 0, 1` and `b = 3, 1, 1, 0`. The OR row is 3, 9, 1, 7. Entry 01 is `1·1 + 2·3 + 2·1 = 9`: the pairs (00,01), (01,00) and (01,01).

The AND row is 16, 3, 1, 0, the XOR row is 5, 8, 2, 5, and the subset row is 3, 7, 1, 5.

### OR and AND: the precise version

$$c_{\text{or}}[k] = \sum_{i \,|\, j = k} a[i]\, b[j].$$

In words: add the product of every pair whose OR is `k`. To compute it:

1. `A ← subset_sums(a)` and `B ← subset_sums(b)`.
2. `C[m] ← A[m] · B[m]`.
3. `c ← subset_diff(C)`.

For AND, use superset sums and the superset inverse.

### Why the OR rule works

> [!why] Pairs inside a mask factorise
> `i | j` is inside `m` exactly when both `i` and `j` are inside `m`.

**What is being proved.** `A[m] · B[m]` equals the sum of `c[k]` over all `k ⊆ m`.

**Steps.** Expanding the product gives `a[i] b[j]` over all `i ⊆ m` and `j ⊆ m`. A pair has both inside `m` exactly when `i | j ⊆ m`. So grouping by `k = i | j` gives the sum of `c[k]` over `k ⊆ m`. That is the subset sum of `c`. Undoing it with [[ALG-03.07]] gives `c`.

**Check.** Mask 01: `A = 3`, `B = 4`, product 12. The OR row has 3 + 9 = 12 over masks 00 and 01.

The AND rule is the mirror: `i & j` contains `m` exactly when both `i` and `j` contain `m`.

### XOR: the Walsh–Hadamard transform

XOR has no "fits inside". Use signs instead. Define

$$W[s] = \sum_{i} (-1)^{\text{bits}(s \,\&\, i)} a[i],$$

where `bits` counts set bits. In words: add `a[i]`, flipping the sign once for every bit that `s` and `i` share.

The key fact: `(−1)^bits(s & (i ^ j))` equals the product of the signs for `i` and `j`. A bit in both cancels out, which is (−1)². So `W(c)[s] = W(a)[s] · W(b)[s]`.

The transform is computed one bit at a time: each pair `(u, v)` becomes `(u + v, u − v)`. Running it twice multiplies every entry by 2^n. So the inverse is the same transform, followed by division by 2^n.

> [!pause] One quick question
> What is the Walsh transform of `(1, 0)`?
>
> <details class="answer">
> <summary>Add and subtract</summary>
>
> `(1, 1)`.
>
> </details>

### The staircase: build XOR from one bit

Take one bit, so the tables are `(a0, a1)` and `(b0, b1)`. The XOR convolution is `c0 = a0 b0 + a1 b1` and `c1 = a0 b1 + a1 b0`.

Look at the two totals. `c0 + c1` is `(a0 + a1)(b0 + b1)`. The difference `c0 − c1` is `(a0 − a1)(b0 − b1)`. Both are single products. So compute the sum and difference of each input, multiply, and recover `c0` and `c1` by adding and subtracting and halving.

With `a = (2, 3)` and `b = (5, 7)`: the sums are 5 and 12, the differences −1 and −2. The products are 60 and 2. Then `c0 = (60 + 2) / 2 = 31` and `c1 = (60 − 2) / 2 = 29`.

With `n` bits, apply this trick to each bit in turn. That is all the Walsh–Hadamard transform is. Each round splits the table along one bit into sum and difference.

> [!pause] Pause and check
> For one bit, what would `c0 + c1` be for the OR convolution?
>
> <details class="answer">
> <summary>Every pair lands once</summary>
>
> `(a0 + a1)(b0 + b1)` as well. But `c0` alone is `a0 b0`, so OR needs no subtraction of inputs.
>
> </details>

### What it costs

Three transforms of n·2^n steps and one pointwise pass. For `n = 17` that is about 7 × 10^6 steps, against 1.7 × 10^10. Values grow: the Walsh sums reach the total of `a`, and the product squares it. Check it fits in `long long`, or work modulo a prime.

### The code

{{code: ALG-03/conv.hpp region=or}}

{{code: ALG-03/conv.hpp region=and}}

{{code: ALG-03/conv.hpp region=walsh}}

The XOR version divides exactly, because every entry of the double transform is a multiple of 2^n. Under a modulus, multiply by the inverse of 2^n instead.

### Example problem E1: pairs for every target

> Two lists of `m` numbers below 2^17. For every `k`, how many pairs `(x, y)` have `x XOR y = k`?

Count each list into a table of size 2^17 and run `xor_convolution`. The totals are at most `m²`. With `m = 2 × 10^5`, the transformed values reach 2 × 10^5 each and their products 4 × 10^10. Summing 131,072 of those stays near 5 × 10^15, inside `long long`.

For pairs from **one** list, convolve the table with itself. Then `c[0]` counts each element paired with itself, `m` times in all. Subtract and halve for unordered pairs.

### Example problem E2: three parcels

To count triples with `x | y | z = k`, transform once, raise each entry to the third power, then invert. The same holds for AND and XOR. So a `t`-fold convolution costs one forward transform, a power per entry and one inverse.

### Variant: subset convolution

Sometimes the pair must also be **disjoint**: `i | j = k` and `i & j = 0`. That is the subset convolution. Plain OR convolution counts overlapping pairs too. The trick is that a pair is disjoint exactly when the sizes add up: `bits(i) + bits(j) = bits(k)`.

Keep a separate table for each size. Transform each, combine layers `i` and `s − i` by multiplication, invert, and read layer `s` only at masks of size `s`.

{{code: ALG-03/conv.hpp region=subset}}

It costs O(n² 2^n). For `n = 17` that is about 4 × 10^7 steps. On the trace it gives 3, 7, 1, 5 while the OR convolution gives 3, 9, 1, 7. The difference at mask 01 is the overlapping pair (01, 01).

This is the engine behind "partition a set into two groups" sums. A colouring DP over subsets can often use it to drop from 3^n to n²2^n.

Test all three convolutions with a double loop over 8 entries. A wrong round shows at once there.

Then try 1 entry as well, where all three agree.

### Where the picture breaks

The interpreter picture suggests any operation has a dictionary. It does not. `max(i, j)` has a neat running-sum method. Addition of indices needs the Fourier transform of the FFT article. A rule such as `(i + j) mod 3` on each digit needs a three-way version with complex roots. Check the operation before reaching for Walsh.

### Mistakes and misconceptions

> [!watch] Multiplying before transforming
> `a[i] * b[i]` entry by entry is not a convolution. For the trace it gives 3, 2, 0, 0.

> [!watch] Forgetting to transform `b`
> A product of a transformed table and a raw one is meaningless. The trace case prints 3, 4, 2, 3 instead of 5, 8, 2, 5.

> [!watch] No division after the XOR inverse
> Without it, every entry is 2^n times too big: 20, 32, 8, 20 instead of 5, 8, 2, 5.

> [!watch] Using the OR convolution for sets that must not overlap
> In the example, mask 01 gets 9 from the OR convolution. This includes the pair (01, 01), which overlaps. For disjoint sets the value is 7. Sort the masks by number of bits, and keep only pairs whose sizes add up: the subset convolution.

> [!watch] Overflow in the pointwise step
> Two transformed values of 10^12 multiply to 10^24. Reduce modulo a prime, or check the bound.

> [!watch] Dividing by `2^n` after the remainder
> With `n = 2` you must divide by 4. Modulo 7, 20 has become 6, and `6 / 4` is 1. The right value is 5. Multiply by the inverse of 4, which is 2: `6 · 2 = 12 = 5`.

> [!watch] Tables of different sizes
> If one table has 4 entries and the other 8, the transform runs outside the shorter one, or the product mixes unrelated places. All tables need the same length `2^n`. Fill the missing entries with 0.

### Check yourself

**1. Compute.** `a = (2, 3)`, `b = (5, 7)`, XOR convolution.

<details class="answer">
<summary>Four pairs</summary>

`c0 = 10 + 21 = 31`, `c1 = 14 + 15 = 29`.

</details>

**2. Compute.** The same tables, OR convolution.

<details class="answer">
<summary>Three pairs reach 1</summary>

`c0 = 10`, `c1 = 14 + 15 + 21 = 50`.

</details>

**3. Predict.** The sum of all entries of any of these convolutions.

<details class="answer">
<summary>Every pair lands somewhere</summary>

(sum of `a`) × (sum of `b`), except the subset convolution, which drops overlapping pairs.

</details>

**4. Find the bug.** Walsh: `f[mask] = u + v; f[mask | bit] = f[mask] - v;`

<details class="answer">
<summary>Stale read</summary>

The second line reads the new value. Save `u` and `v` first: the result must be `u − v`.

</details>

**5. Which technique?** "For each `k`, pairs of subsets with `i & j = k`."

<details class="answer">
<summary>Superset sums</summary>

The AND convolution: it collects the products of all pairs under `i & j`.

</details>

**6. What changes if** there is one list and you need unordered pairs with distinct positions?

<details class="answer">
<summary>Remove the diagonal</summary>

Subtract the pairs of an element with itself from the right output index, then halve.

</details>

**7. Explain it back.** Why does `W(c) = W(a)·W(b)` for XOR?

<details class="answer">
<summary>Signs multiply</summary>

The sign for `i ^ j` is the product of the signs for `i` and `j`, because shared bits cancel in pairs.

</details>

### Change one thing

Set `b` to `(1, 0, 0, 0)`. What does each convolution give? OR, XOR and subset return `a` unchanged, since 0 is their identity. AND returns a table with every pair landing on 0: (4, 0, 0, 0), the sum of `a`.

### Book shelf for this lesson

[[book:ARN:493|Arndt §23.8 XOR (dyadic) convolution (p. 481 printed)]], [[book:ARN:501|§23.12 OR and AND convolution (p. 489 printed)]] and [[book:ARN:504|§23.14 subset convolution (p. 492 printed)]]. Arndt writes the subset convolution with roots of unity; the layered sizes used here are the standard alternative mentioned at [[book:ARN:508|the end of that section (p. 496 printed)]].

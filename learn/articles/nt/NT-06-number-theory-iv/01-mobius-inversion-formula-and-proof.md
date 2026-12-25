---
id: NT-06.01
title: "Möbius inversion (formula and proof)"
level: L6
hard: false
prereqs: [DS-09]
cues: ["Mobius inversion", "sum over divisors to invert", "Mobius function", "count primitive strings", "inclusion exclusion over primes", "exact period"]
---

> [!story] The necklace catalogue
> A jeweller strings beads in two colours, six to a strand, and wants a catalogue of strands that are not a shorter motif repeated. `ababab` is the motif `ab` three times and does not belong. `aabaab` is `aab` twice and does not belong either.
>
> Counting all 64 strands is easy. Removing the repeated ones is harder than it looks: a strand such as `aaaaaa` is a repeat of a motif of length 1, of length 2 and of length 3 at the same time. Cross out each family in turn and that strand is crossed out three times. The jeweller needs a rule that says how often to subtract and how often to add back.

**Mobius inversion** is that rule. Whenever you know the total of some quantity over all divisors of `n`, it recovers the quantity belonging to `n` alone, using a fixed table of signs called the Mobius function.

### The picture: add, subtract, add back

> [!picture] Signs for overlapping families
> Subtract the families of repeats, then add back what was subtracted twice.
>
> | In the workshop | In the mathematics |
> |---|---|
> | all strands of length `n` | the known total `k^n` |
> | strands whose smallest motif has length `d` | the wanted value `g(d)` |
> | every strand has one smallest motif | the total is the sum of `g(d)` over divisors |
> | subtract, then add back | the sign `mu(d)` |
> | the finished catalogue | `g(n)` |

![Each repeated strand ends up counted zero times, each primitive strand once.](img/mobius.svg)

### The idea in plain words

Every object of size `n` belongs to **exactly one** divisor of `n`: a string has one smallest period, a fraction `i/n` has one reduced form. So the easy total `F(n)` equals the sum of the hard quantity `f(d)` over all divisors `d`. To go back, take the totals of smaller sizes with weights `mu(d)`: `+1` for 1 and for products of an even number of different primes, `-1` for an odd number, and `0` as soon as a prime repeats.

### A tiny example by hand

Strands of length 6 over two colours. The divisors of 6 are 1, 2, 3 and 6.

> [!pause] Before the table: predict
> Which totals do you subtract and which do you add?

> [!pause] Predict the zero
> For length 12, which divisor gets weight zero besides 12?

<details class="answer">
<summary>Then check</summary>

The divisors 4 and 12 are divisible by the square 4, so their weight is zero. Only 1, 2, 3 and 6 take part.

</details>

{{trace: NT-06/mobius.trace.md}}

Take `mu(1) = 1`, `mu(2) = -1`, `mu(3) = -1`, `mu(6) = 1`. Start with all 64, remove the 8 strands of period 3, remove the 4 of period 2, and add back the 2 constant strands that were removed twice.

### The precise version

The **Mobius function** is `mu(1) = 1`; `mu(n) = 0` if some prime square divides `n`; otherwise `mu(n) = (-1)^r` where `r` is the number of distinct primes of `n`. The **inversion theorem** says: if `F(n)` is the sum of `f(d)` over all `d` dividing `n`, for every `n ≥ 1`, then `f(n)` is the sum of `mu(d) F(n/d)` over all `d` dividing `n`. The program computes `mu` for all numbers up to `n` with a linear sieve, then applies the formula with `F(m) = k^m`.

{{code: NT-06/mobius.teach.cpp region=solve}}

Rules to remember:

1. `mu` **is zero on anything divisible by a square.**
2. **The weight goes on** `d`**, the total is taken at** `n/d`**.**
3. **The theorem needs the sum identity for every divisor,** not only for `n`.
4. **Reduce negative results** before printing a residue.

### Why it works

**In one breath.** The weights add up to zero over the divisors of every number except 1, so all unwanted contributions cancel.

**In more detail.** **The key fact.** The sum of `mu(d)` over the divisors `d` of `n` is 1 if `n = 1` and 0 otherwise. Take `n > 1` with distinct primes `p1 ... pr`. Only squarefree divisors have nonzero weight, and each is a choice of a subset of these `r` primes, with weight `(-1)` to the size of the subset. The sum is `(1 - 1)^r`, which is 0 because `r ≥ 1`.

**The theorem.** Expand the right side: the sum over `d` dividing `n` of `mu(d)` times the sum of `f(e)` over `e` dividing `n/d`. The pair `(d, e)` runs over all pairs with `d·e` dividing `n`. Group by `e` instead: each `e` dividing `n` is multiplied by the sum of `mu(d)` over `d` dividing `n/e`. By the key fact that sum is 0 unless `n/e = 1`. Only `e = n` survives, leaving `f(n)`.

**Check on the tiny example.** With `n = 6`: `64 - 8 - 4 + 2 = 54`. The strand `aaaaaa` is in all four totals with weights `+1 -1 -1 +1`, so it counts 0 times. ✓

### What it costs

The sieve is `O(n)` time and memory. One inversion at a single `n` needs only its divisors: `O(sqrt n)` to list them, plus `O(log)` for each power. Inverting a whole table for all `m ≤ n` costs about `n ln n` steps by looping over multiples.

| task | time |
|:---|:---|
| `mu` for all numbers up to `10^7` | about `10^7` steps |
| invert at one `n` | `O(sqrt n)` divisors |
| invert a whole table | `O(n log n)` |
| `mu` of one number near `10^12` | trial division to `10^6` |

The exact count can be astronomically large, so problems ask for it modulo a prime. Keep intermediate values in 64-bit integers.

### Example problem E1: strands with no repeated motif

> **Problem.** Given `n` and `k`, count strings of length `n` over `k` letters that are not some shorter string written two or more times. Print the count modulo 1,000,000,007.
>
> Limits: `n ≤ 9` and `k ≤ 4` in the tests; `n` up to `10^7` is within reach of the method.
>
> Example: `n = 2`, `k = 3`: the strings `ab, ac, ba, bc, ca, cb`, so 6.

**Plan.** The total of all strings is the sum of primitive counts over divisors, so invert.

**Testing.** The program was compared with generating every string and testing each rotation.

**Contest version.**

{{code: NT-06/mobius.contest.cpp region=snippet}}

### From strands to necklaces

A **necklace** is a string up to rotation. A primitive string of length `d` has `d` different rotations, so there are `g(d)/d` primitive necklaces of length `d`, and the number of all necklaces of length `n` is the sum of `g(d)/d` over the divisors. The division is exact over the integers. With a modulus, multiply by the modular inverse of `d`, which exists because the modulus is a large prime.

### The multiplicative twin

The same theorem holds with products in place of sums: if `F(n)` is the product of `f(d)`, then `f(n)` is the product of `F(n/d)` raised to `mu(d)`. It is used to build cyclotomic polynomials from the polynomials `x^d - 1`.

### The second form, over multiples

Contest problems often need the mirror image. Suppose `F(d)` is the number of items whose value is **divisible by** `d`, and `f(d)` the number whose value is **exactly** `d`, with all values at most `L`. Then `F(d)` is the sum of `f` over the multiples of `d`, and `f(d)` is the sum of `mu(m/d) F(m)` over multiples `m` of `d`. The next lesson lives on this form, with `d = 1`: the number of pairs with gcd exactly 1 is the sum over `m` of `mu(m)` times the number of pairs divisible by `m`.

Often you do not even need `mu`. Loop `d` from `L` down to 1, set `f(d) = F(d)` and subtract `f(2d)`, `f(3d)` and so on. That is the same inversion carried out by hand, in `O(L log L)`.

### Worked example: counting by exact gcd

Values 2, 3, 4, 6. How many pairs have gcd exactly 1? The number of values divisible by 1, 2, 3, 4, 6 is 4, 3, 2, 1, 1. Pairs divisible by each: 6, 3, 1, 0, 0. From the top: exact(6) = 0, exact(4) = 0, exact(3) = 1 - exact(6) = 1, exact(2) = 3 - exact(4) - exact(6) = 3, exact(1) = 6 - 3 - 1 = 2. The two coprime pairs are `(2,3)` and `(3,4)`. ✓

### Where it comes from

Inclusion–exclusion over the primes of `n` is the same calculation: each prime gives a condition, and a set of conditions corresponds to the product of its primes. The Mobius function is the sign of that set, with zero for products that name a condition twice. If you can write an inclusion–exclusion over primes, you can write it as a sum over divisors weighted by `mu`, and the second form is usually shorter to code.

**Check the necklaces by hand.** For length 6 and two colours the primitive counts are 2, 2, 6 and 54 for the lengths 1, 2, 3 and 6. Divided by the lengths that gives `2 + 1 + 2 + 9 = 14` necklaces, the same number that Burnside's lemma gives in [[CMB-04.02]].

### Where the picture breaks

> [!picture] Where the catalogue differs
> The rule needs one home for each object.
>
> | The picture says | What to remember |
> |---|---|
> | cross out repeats | weights cancel them, nothing is listed |
> | each strand has one smallest motif | without a unique home the sum identity fails |
> | counts of strands | the values may be any numbers, even negative |
> | divisors of 6 | the identity must hold at every divisor |

### Mistakes and misconceptions

> [!watch] Giving 4 the sign of two primes
> Primitive strings of length 4 over two letters: `F(4) - F(2) = 16 - 4 = 12`. With `mu(4) = +1` you add `F(1) = 2` and get 14. The strings of period 1 were already removed with `F(2)`. A repeated prime means weight 0.

> [!watch] Weighting the total at d with mu(n/d) and F(n/d)
> One argument is `d`, the other `n/d`. Swap both or neither.

> [!watch] Printing a negative remainder
> Modulo 7 the totals 16 and 5 are 2 and 5. Their difference is -3 in C++, but the answer is 4. Every subtraction can do this. End with `(x % M + M) % M`.

> [!watch] Computing powers in `int`
> `2^31` already leaves the range, and the inversion subtracts one wrong number from another. Nothing in the result looks suspicious. Use fast exponentiation with a remainder after each multiplication.

> [!watch] Trying every `d` up to 10^12
> A single number needs only its divisors, and there are at most 6,720 of them up to 10^12. A loop to `n` takes more than ten minutes. Go up to 10^6 and take both `d` and `n / d` whenever `d` divides.

> [!watch] Objects that belong to several divisors
> Inversion starts from "each object is counted in exactly one `f(d)`". If you count strings by "**a** period" instead of "the **smallest** period", `aaaa` belongs to 1, 2 and 4. The first equation is already false. Check it with a small `n` by hand.

> [!watch] Forgetting `mu(1) = 1`
> The term `d = 1` is the whole total `F(n)`. If the loop starts at 2, or `mu[1]` is 0, only the subtractions remain, and length 4 gives `-4` instead of 12.

### Check yourself

**1. Predict.** What is `mu(30)`?

<details class="answer">
<summary>Three primes</summary>

-1, because 30 = 2 · 3 · 5 has three different primes.

</details>

**2. True or false.** `mu(12) = 1`.

<details class="answer">
<summary>Is there a square?</summary>

False, it is 0 since 4 divides 12.

</details>

**3. Compute by hand.** Primitive strings of length 4 over 2 letters.

<details class="answer">
<summary>Divisors 1, 2, 4</summary>

16 - 4 + 0 = 12.

</details>

**4. Find the bug.** `total += mu[n / d] * power(k, n / d);`

<details class="answer">
<summary>Two arguments</summary>

In every term the two indices must multiply to `n`: `mu[n / d]` belongs to `power(k, d)`.

</details>

**5. What changes if....** you need exactly period 3 for length 6?

<details class="answer">
<summary>Which `g`</summary>

That is the primitive count at length 3, `g(3) = 8 - 2 = 6`.

</details>

**6. Explain it back.** Why does the weight sum vanish for `n > 1`?

<details class="answer">
<summary>Subsets</summary>

Only products of different primes count. A set of at least one prime has equally many subsets with an even and with an odd number of elements. Their +1 and −1 cancel.

</details>

**7. A number to check.** Sum of `mu(d)` over divisors of 100.

<details class="answer">
<summary>n greater than 1</summary>

0. The sum of `mu` over all divisors is 0 for each `n > 1`; here `1 - 1 - 1 + 1`, and the rest are zeros.

</details>

### Change one thing

Count strings of length `n` whose smallest period is at most `m`. Predict the method. Compute `g(d)` for every divisor `d ≤ m` by inversion, or by subtracting from smaller divisors upwards, and add them.

### Variants and extensions

- **Necklaces** and Lyndon words by dividing by the length.
- **Products instead of sums.** If `F(n)` is the product of `f(d)` over `d | n`, then `f(n)` is the product of `F(d)^μ(n/d)`.
- **Over multiples.** If `F(d)` counts pairs whose gcd is a multiple of `d`, then `f(d) = Σ μ(k)·F(kd)` counts those with gcd exactly `d`.
- **Subset lattices,** where the sign is the parity of the set difference.

### What to practise next

- Compute `mu` for 1 to 30 by hand and check the zero rows.
- Prove the key fact for `n = 30` by listing all eight squarefree divisors.
- Continue with coprime pairs.

### Quick recap

- Easy total = sum of hard values over divisors.
- `mu` is 0 on squares, else the parity of the primes.
- Invert with `mu(d) F(n/d)`.
- It all rests on the weights summing to zero.

---
id: NT-08.04
title: "Binomials modulo prime powers: Lucas, Legendre and Kummer"
level: L8
hard: false
prereqs: [NT-08.03]
cues: ["Lucas theorem", "binomial modulo prime power", "Legendre formula", "Kummer theorem", "Granville", "carries in base p"]
---

> [!story] The seating cards
> A host counts the ways to pick guests from a long list, but the printer only shows the last few digits in base eight. Multiplying and dividing as usual fails, because some factors to be divided out are even and the last digits forget them.
>
> The host keeps the factors of two in a separate jar, counts them, and multiplies the rest, which can always be divided.

To compute `C(n, k)` modulo `p^e`, split every factorial into **powers of p** and a **unit part**. Lucas, Legendre and Kummer describe the pieces.

### The picture: carries in base p

> [!picture] Carries count the prime
> Adding in base p, each carry is one factor of p.
>
> | At the table | In the program |
> |---|---|
> | the jar of twos | exponent of p |
> | the other factors | unit part modulo p^e |
> | adding guests | k plus n minus k |
> | a carry | one more factor of p |
> | a repeating list | products over blocks of length p^e |

![Units can be inverted; the prime powers are counted.](img/primepow.svg)

### The idea in plain words

You cannot divide by a factorial if it contains the prime `p`, because `p` has no inverse here. So split every factorial into two parts: how many factors `p` it has, and what is left when they are taken out. The part that is left has no `p` in it, so division works. The factors `p` are only counted and subtracted.

Legendre gives the exponent of `p` in `n!` as `n/p + n/p^2 + ...`. The unit part is periodic with period `p^e`, so a table of that size suffices.

### A tiny example by hand

`C(10, 3) = 120` modulo 8.

> [!pause] Before the table: predict
> What is the exponent of 2?

> [!pause] Predict first
> If the exponent of p is at least e, what is the answer?

<details class="answer">
<summary>Then check</summary>

Zero. Then `p^e` divides the binomial, and nothing remains modulo `p^e`.

</details>

{{trace: NT-08/primepow.trace.md}}

Three: `10!` has 8, `3!` has 1, `7!` has 4, and `8 - 1 - 4 = 3`, so 120 is 0 modulo 8.

### The precise version

Let `unit(m)` be `m!` with all factors `p` removed, modulo `q = p^e`: `unit(m) = unit(m/p) · B^(m/q) · pre[m mod q]`, where `B = pre[q]`. Then `C = unit(n) / (unit(k) unit(n-k)) · p^v`.

{{code: NT-08/primepow.teach.cpp region=solve}}

Rules to remember:

1. **Table of size q.**
2. **Invert only units.**
3. **Exponent by Legendre.**
4. **Combine prime powers by the remainder theorem.**

### Why it works

**In one breath.** Division is only dangerous for the factors of p, so they are counted instead of divided.

**In more detail.** The numbers `1..m` not divisible by `p` fall into blocks of length `q`, each with the same product modulo `q`, plus a remainder. The multiples of `p` are `p·1, ..., p·(m/p)`: their unit parts are exactly those of `(m/p)!`, which gives the recursion. The inverse of a unit `u` is `u^(phi(q) - 1)` by Euler. The powers of `p` are collected separately by Legendre, so nothing is divided that cannot be.

**Check on the tiny example.** `C(10,3) = 120 = 15 · 8`, a multiple of 8. ✓

### What it costs

`O(q)` for the table, then `O(log n · log q)` per query.

Here `q = p^e` is the modulus. For `q` around 10^6 the table has a million entries. After that, even `n = 10^18` needs at most 60 rounds, because each round divides `n` by `p`.

### Example problem E1: large choose

> **Problem.** Print `C(n, k)` modulo `p^e`.
>
> Limits: `n ≤ 400` in the tests, `10^18` in problems with `p^e ≤ 10^6`.
>
> Example: `k = 0` gives 1.

**Plan.** Exponent by Legendre, unit parts by blocks.

**Testing.** Compared with a Pascal triangle reduced modulo `p^e`.

**Contest version.**

{{code: NT-08/primepow.contest.cpp region=snippet}}

### Lucas for a prime

When the modulus is just a prime `p`, write `n` and `k` in base `p` with digits `n_i, k_i`. Then `C(n, k)` is the product of `C(n_i, k_i)` modulo `p`, and it is zero as soon as some `k_i` exceeds `n_i`. It follows from `(1 + x)^p = 1 + x^p` modulo `p`, so `(1+x)^n` is the product of `(1 + x^(p^i))^(n_i)`, and the coefficient of `x^k` is forced digit by digit. Precompute factorials below `p` once and each query takes `log_p n` steps.

### Kummer

The exponent of `p` in `C(n, k)` is the number of carries when `k` and `n - k` are added in base `p`. It comes from Legendre in digit form: the exponent in `m!` is `(m - s(m))/(p - 1)` where `s` is the digit sum, and each carry lowers the digit sum of the result by `p - 1`.

{{code: NT-08/kummer.teach.cpp region=solve}}

For `p = 2` there are two neat facts: `C(n, k)` is odd exactly when `k AND n = k`, and the exponent of 2 equals `popcount(k) + popcount(n-k) - popcount(n)`.

### Composite modulus

Factor the modulus into prime powers, solve each one, and merge with the remainder theorem. For example modulo `10^6 = 2^6 · 5^6` the tables have 64 and 15,625 entries.

### Trailing zeros

The number of zeros at the end of `n!` in base `B` is the minimum over primes `p^a` dividing `B` of the Legendre exponent divided by `a`. In base 10 the fives are always the scarcer prime, so it is `n/5 + n/25 + ...`.

### Wilson for prime powers

The block product `B` is `-1` modulo `p^e` for odd `p`, and also for 2 and 4, while it is `1` for `2^e` with `e ≥ 3`. Using that avoids a power, but computing `pre[q]` directly is just as cheap and cannot be misremembered.

### Rows of Pascal

The number of entries of row `n` not divisible by `p` is the product of `n_i + 1` over the base `p` digits, a direct result of Lucas. Counting over all rows up to a large bound then becomes digit dynamic programming.

### Choosing the method

If `p > n` the usual factorial inverses work, since nothing is divisible by `p`. If `p ≤ n` and the modulus is prime, use Lucas. If the exponent is above one, use the unit part method. If `n` is at most a few thousand, a Pascal triangle works for every modulus, prime or not.

### Worked example: a composite modulus

Compute `C(8, 3) = 56` modulo 12 without the number itself. Split `12 = 4 · 3`.

**Modulo 3, with Lucas.** In base 3, 8 is `22` and 3 is `10`. So `C(2, 1) · C(2, 0) = 2 · 1 = 2`.

**Modulo 4, with Kummer.** Add 3 and 5 in binary: `011 + 101 = 1000`. There are 3 carries, so `2^3` divides the result. Since `2^3` is a multiple of 4, the remainder is 0.

**Merge.** Which number below 12 is 0 modulo 4 and 2 modulo 3? The candidates 0, 4, 8 have the remainders 0, 1, 2. So 8. And `56 = 4 · 12 + 8`. ✓

Notice how little was needed for the power of two. Often one of the parts is 0, and only the other needs real work. If all parts are 0, the whole is 0, without any merging.

For a modulus that contains a large prime with exponent 1, such as `2 · (10^9 + 7)`, take Lucas for the small part and plain factorials for the large one, provided that `n` is below the prime.

### Where the picture breaks

> [!picture] Where the cards differ
> The printer is exact arithmetic.
>
> | The picture says | What to remember |
> |---|---|
> | the jar holds coins | only an exponent is kept |
> | any base | primes must be separated |
> | short list | tables need size p to the e |
> | dividing by two later | never divide by the prime |

### Mistakes and misconceptions

> [!watch] Inverting a multiple of `p`
> `C(6, 3) = 20`, so the answer modulo 8 is 4. Dividing by `3! = 6` modulo 8 needs an inverse of 6, and no number times 6 gives 1 modulo 8. Take all factors 2 out first, count them, and invert only the odd rest.

> [!watch] Using Lucas with a prime power
> `C(4, 2) = 6`, which is 2 modulo 4. In base 4 the digits are `10` and `02`, and Lucas would give `C(1,0) · C(0,2) = 0`. The theorem rests on `(1+x)^p = 1 + x^p`, which is true modulo a prime only.

> [!watch] Forgetting the power of the full blocks
> Modulo 4 each block of four contributes `1 · 3 = 3`. For the unit part of numbers up to 4 that is 3, but up to 8 it is `3 · 3 = 1`. If you count the block once, all `n` above `q` may be wrong. Raise it to `n / q`.

> [!watch] Leaving out the multiples of `p`
> In `10!` the even factors are 2, 4, 6, 8, 10. Take one 2 out of each, and `1·2·3·4·5 = 5!` remains. It contains the odd factors 3 and 5, which belong to the rest you want. If you skip them, the rest is wrong. Go on with `n / p` until it is 0.

> [!watch] `k` larger than `n`
> You cannot choose 5 of 3, so the answer is 0. The exponent formula then uses the factorial of a negative number and returns something else. Test `k < 0 || k > n` before all other steps.

> [!watch] A table of size `q` when `q` is huge
> For the modulus `2^30` a table has 10^9 entries, 4 GB as `int`. The method is meant for `p^e` up to about 10^6 or 10^7. For a large prime with small `n`, ordinary factorials up to `n` do the job.

> [!watch] Using the exponent of a prime modulus
> Modulo 9 the inverse of 2 is 5. `2^(9-2) = 128` gives 2, which is wrong. The group of units has `phi(9) = 6` elements, so use `2^(6-1) = 32 = 5`. In general the exponent is `p^e - p^(e-1) - 1`.

### Check yourself

**1. Predict.** Is C(6, 2) odd?

<details class="answer">
<summary>Bits</summary>

6 AND 2 = 2, so yes.

</details>

**2. True or false.** C(5, 2) is divisible by 5.

<details class="answer">
<summary>Digits</summary>

True: `C(5, 2) = 10`. For a prime `p` and `0 < k < p`, the factor `p` in `p!` is never cancelled.

</details>

**3. Find the bug.** inverse = power(denom, q - 2).

<details class="answer">
<summary>Not prime</summary>

Fermat's exponent `q − 2` holds only for a prime `q`. For a prime power use Euler: `phi(q) − 1`. For `q = 9` that is 5, not 7.

</details>

**4. What changes if....** modulus is 12?

<details class="answer">
<summary>Split</summary>

Solve it modulo 4 and modulo 3 on their own, then merge the two remainders with the Chinese remainder theorem.

</details>

**5. Compute by hand.** Zeros of 100!.

<details class="answer">
<summary>Fives</summary>

24: `100/5 = 20` multiples of 5, and `100/25 = 4` of them give a second 5. There are more than enough 2s.

</details>

**6. Explain it back.** Why count carries?

<details class="answer">
<summary>Digit sums</summary>

Kummer: each carry when you add `k` and `n - k` in base `p` is one factor `p` in the binomial.

</details>

**7. Cost.** n = 10^18, q = 1024?

<details class="answer">
<summary>Log</summary>

A table with 1,024 entries, and about 60 levels, since `n` is divided by 2 each time: `10^18 ≈ 2^60`. The size of `n` hardly matters.

</details>

### Reading the program

`pre[i]` holds the product of all integers from 1 to `i` that are not multiples of `p`, reduced modulo `q`. For a multiple of `p` the entry just copies the previous one. The function `unit` walks down `m, m/p, m/p^2` and so on. At each level it multiplies the full blocks, `pre[q]` raised to `m / q`, and then the partial block `pre[m % q]`.

The main expression computes the exponent `v` first. The three unit parts are then combined, the denominator is inverted with the exponent `phi(q) - 1`, and the power of `p` is multiplied back. If `v` is at least `e`, `power(p, v)` is already zero modulo `q`, so no separate branch is needed.

### A worked example with a prime square

Take `C(9, 3) = 84` modulo 9. The exponent of 3 in `9!` is 4, in `3!` is 1, in `6!` is 2, so `v = 1`. The result must be 3 times a unit, and indeed `84 = 9 · 9 + 3`. The block product modulo 9 is `1·2·4·5·7·8 = 2240`, which is `-1`. Skipping it would give 6 instead of 3, a mistake that only shows when a block count differs between top and bottom. Random tests find it quickly, hand examples often do not.

### Legendre in one picture

The numbers from 1 to `n` divisible by `p` contribute one factor each, those divisible by `p^2` one more, and so on. Adding the floors counts every factor exactly once. For `n = 100` and `p = 5` the terms are 20 and 4, so 24. The loop `while (m /= p) v += m` does precisely this in a single line.

### Memory and limits

The table has `q + 1` entries, so `q` up to about `10^7` is comfortable. For a modulus like `10^9 + 7` use factorial tables below `n` or Lucas instead; a table of that size does not fit, and for a large prime with `n < p` nothing needs peeling at all.

### A trace of the unit function

Compute `unit(10)` for `p = 2`, `e = 3`. The table of odd products modulo 8 is 1, 1, 1, 3, 3, 7, 7, 1, 1 for indices 0 to 8. At the first level `m = 10` there is one full block, `pre[8] = 1`, and the remainder `pre[2] = 1`. At the next level `m = 5` there are no full blocks and `pre[5] = 7`. Then `m = 2` gives 1 and `m = 1` gives 1. The product is 7. Check by hand: `10!` is `3628800 = 256 · 14175`, and `14175 mod 8` is 7. Seeing the levels line up with the factors of 2 removed makes the recursion feel ordinary.

### What the carries tell you early

Before computing anything, count the carries. If there are at least `e` of them the answer is zero and the table is never needed. The same count answers questions such as the largest power of `p` dividing any entry of row `n`: it is reached by choosing `k` so that as many places as possible carry, which depends only on the digits of `n`.

### Change one thing

Many queries with one modulus. Predict. Build the prefix table once and reuse it.

### Variants and extensions

- **Lucas.** For a prime `p`, multiply the binomials of the digits in base `p` ([[NT-05.02]]).
- **Multinomials.** Write them as a product of binomials: `C(n, k₁)·C(n − k₁, k₂)·…`.
- **Trailing zeros.** In base 10 it is the smaller of the exponents of 2 and 5. Legendre's formula gives both.
- **Composite modulus.** Split `m` into prime powers, compute modulo each, and join with the Chinese remainder theorem.

### What to practise next

- Add 3 and 5 in base 2.
- Code the unit part.
- Continue with lattice points.

### Quick recap

- Separate p.
- Units are periodic.
- Carries give the exponent.
- Merge with the remainder theorem.

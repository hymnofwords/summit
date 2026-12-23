---
id: NT-03.06
title: "Modular division"
level: L3
hard: false
prereqs: [NT-03.05]
cues: ["modular division", "divide under a modulus", "a / b mod p", "multiply by the inverse", "fraction modulo p", "sum of fractions modulo p", "closed form with division by 2 or 6", "n(n+1)/2 for n up to 10^18", "inverse of 2 is 500000004", "inverse of many numbers with one power", "batch inversion", "prefix products trick", "division when the modulus is not prime", "exact division before reducing", "denominator is a multiple of p"]
---

> [!story] The money-changer's rate card
> At a border post a money-changer does not do long divisions. She has a laminated card. For each currency that people hand in, the card lists the one number to multiply by instead. "Divide by 4" is printed as "times 10". A traveller asks for `3 / 4` and she says "thirty, which is four at this counter". The card was worked out once. She uses it for every customer.

Division in modular arithmetic works exactly like that card. For a prime modulus, "divide by `b`" is "multiply by the inverse of `b`", and the inverse is found once with [[NT-03.05]]. The new questions are practical. Which order of operations is safe? What if the denominator is huge, or zero, or the modulus is not a prime? How do you divide a million numbers without a million powers? This article answers them, and then solves two examples that use closed formulas and sums of fractions.

### The picture: the rate card

> [!picture] A card with one rate per divisor
> Every `b` that is not a multiple of `p` has one rate on the card: its inverse. To divide by `b`, look up the rate and multiply. The card does not depend on the number being divided, so one lookup serves for any number of divisions by the same `b`. There is no rate for 0.
>
> | At the counter | In a program |
> |---|---|
> | the rate card | the table of inverses (or a constant such as `500000004`) |
> | "divide by 4" printed as "times 10" | `a / 4` becomes `a * inv4 % p` with `inv4 = 10` (modulo 13) |
> | working out the card once | computing the inverse once |
> | checking: 4 times 10 is 40, which is 1 | `b * inv(b) % p == 1` |
> | no entry for 0 | a denominator `≡ 0` has no inverse |
> | the rate for 2 | `(p + 1) / 2`, a ready-made constant |

![A rate card modulo thirteen: divide by 2 becomes times 7, by 3 times 9, by 4 times 10, by 5 times 8, by 6 times 11. Example: 3 divided by 4 is 3 times 10, which is 30, which is 4 modulo 13.](img/rates.svg)

The sum of two fractions, `3/4 + 5/6`, modulo 13, done in two ways: invert each denominator, or combine the fractions first and invert once.

{{trace: NT-03/fraction.trace.md}}

Both routes give 7. The first one uses two inverses, the second one inverts `12 = 4 · 6` once. This choice of "invert early" or "invert late" is the heart of the article.

### The idea in plain words

**Definition.** For a prime `p` and `b` not a multiple of `p`, `a / b` means `a · b⁻¹ mod p`, where `b⁻¹` is the inverse of `b`. This is the only meaning of division in the world of residues ([[book:CPH:212|CPH, modular inverse]]).

**It matches real fractions.** If `b` divides `a` in the integers, then `(a / b) mod p` equals `(a mod p) · (b⁻¹)`: the residue of the exact quotient. If it does not, the number `a · b⁻¹` still makes sense as the residue of the **fraction** `a/b`, and all the usual rules of fractions (adding, multiplying, cancelling) hold for it. That is why you can compute a rational answer "modulo `p`".

**Adding fractions.** `a/b + c/d = (a d + b c) / (b d)`. Invert once at the end.

**Division by small constants.** Many formulas have `/ 2` or `/ 6`. Use the inverse constants. For `p = 10⁹ + 7`: `2⁻¹ = 500000004` and `6⁻¹ = 166666668`. The check is `2 · 500000004 = 1,000,000,008 ≡ 1`. A formula such as `n (n + 1) / 2` for `n` up to `10¹⁸` becomes `(n mod p) · ((n + 1) mod p) mod p · 2⁻¹ mod p`. You must not divide the huge product by 2 first, because the product is too big to form.

**Many inverses with one power (batch inversion).** To invert `b₁, ..., bₙ`, compute the prefix products `P_i = b₁ ... b_i`. Invert only `P_n`. Then walk backwards: `b_i⁻¹ = P_{i-1} · P_i⁻¹`, and `P_{i-1}⁻¹ = P_i⁻¹ · b_i`. That is one power and `3n` multiplications.

{{trace: NT-03/batch.trace.md}}

In the trace the prefix products of `2, 3, 4, 5` are `1, 2, 6, 11, 3` modulo 13. The only power is the inverse of `3`, which is `9`. From it the sweep returns `8, 10, 9, 7`, the inverses of `5, 4, 3, 2`.

**When the modulus is not prime.** The inverse exists only for `b` coprime to `m`. If `m` is composite and `b` shares a factor with it, there is nothing to multiply by. Two workarounds.

1. **Divide first when the division is exact.** `n (n + 1) / 2` is an integer. One of `n`, `n + 1` is even: halve that one **before** reducing, then multiply. This works for any `m`, prime or not.
2. **Keep the fraction.** Track numerator and denominator separately and cancel common factors, or use the extended Euclid inverse when `gcd(b, m) = 1` ([[NT-04]]).

**A zero denominator.** If `b ≡ 0 (mod p)`, the fraction has no residue. Decide beforehand whether it can happen. It cannot if every denominator is below `p`, as in the examples below.

### A tiny example by hand

Compute `3/4 + 5/6` modulo 13.

- `4⁻¹ = 10` (since `4 · 10 = 40 = 3 · 13 + 1`). `6⁻¹ = 11` (since `6 · 11 = 66 = 5 · 13 + 1`).
- `3/4 = 3 · 10 = 30 ≡ 4`. `5/6 = 5 · 11 = 55 ≡ 3`.
- Sum: `4 + 3 = 7`.

The other route: `3/4 + 5/6 = (18 + 20) / 24 = 19/12`, and `12⁻¹ = 12` (since `144 = 11 · 13 + 1`). `19 · 12 = 228 = 17 · 13 + 7`, so again `7`.

For the closed form, take `1 + 2 + ... + n = n (n + 1) / 2` with `n = 10¹⁸`, modulo `10⁹ + 7`. Since `10⁹ ≡ -7`, we get `10¹⁸ ≡ 49`, so `n mod p = 49` and `(n + 1) mod p = 50`. The product is `2450`, and `2450 · 500000004 ≡ 1225`, which is half of 2450 as it should be.

For an even modulus take `m = 10`, `n = 7`: `7 · 8 / 2 = 28`, remainder `8`. Doing it the safe way: `8` is the even factor, halve it to `4`, then `7 · 4 = 28 ≡ 8`.

### The precise version

Division by a constant with the inverse written as a constant:

{{code: NT-03/sumpow.contest.cpp region=snippet}}

Batch inversion of many numbers (all non-zero modulo `p`) with one power:

{{code: NT-03/snippets.cpp region=batch-inverse}}

`prefix[i]` is the product of the first `i` numbers. `invAll` starts as the inverse of the whole product and shrinks as numbers are peeled off from the back. At each step `invAll · prefix[i]` is the inverse of `v[i]`.

The same two-line pattern, `a * inverse(b) % p`, is behind every rational answer.

### Why it works

**In one breath.** Multiplying by `b⁻¹` undoes multiplying by `b`, because `b · b⁻¹ ≡ 1`, so the result `x = a · b⁻¹` satisfies `b · x ≡ a`: it is exactly "the number that, times `b`, gives `a`".

**The full argument.**

*Claim 1: `x = a b⁻¹` solves `b x ≡ a`.* `b · a b⁻¹ = a · (b b⁻¹) ≡ a · 1 = a`. The solution is unique: if `b x ≡ b y`, multiplying by `b⁻¹` gives `x ≡ y`.

*Claim 2: for an exact integer quotient the residue agrees.* If `a = b q` in the integers, then `q b ≡ a`, so `q` solves the equation, and by uniqueness `q ≡ a b⁻¹`.

*Claim 3: batch inversion is correct.* The prefix product satisfies `P_i = P_{i-1} b_i`, so `P_{i-1} = P_i b_i⁻¹` and so `b_i⁻¹ = P_{i-1} P_i⁻¹`. Also `P_{i-1}⁻¹ = (P_i b_i⁻¹)⁻¹ = P_i⁻¹ b_i`. Starting from `P_n⁻¹` the loop produces each `b_i⁻¹` and the next `P_{i-1}⁻¹`. All the products `P_i` are non-zero because every `b_i` is non-zero and `p` is prime.

*Claim 4: halving the even factor first is correct for any modulus.* `n (n + 1) / 2` is an integer. If `n` is even it equals `(n / 2) (n + 1)`, and if `n` is odd it equals `n ((n + 1) / 2)`. Both are products of integers, which can be reduced factor by factor.

**Check on the tiny example.** Both routes for `3/4 + 5/6` give 7, and the sweep in the batch trace returns inverses whose products with the numbers are all 1.

### What it costs

One division is one power, `O(log p)`. For constants, the inverse is a precomputed number: free. Batch inversion of `n` numbers is `O(n + log p)` instead of `O(n log p)`. For `n = 2 · 10⁵` that is the difference between about `9 · 10⁶` and `6 · 10⁵` multiplications.

### Example problem E1: sums of powers

> **Problem.** You are given `q` queries `k n` with `k` in `{1, 2, 3}`. For each print `1^k + 2^k + ... + n^k` modulo `1 000 000 007`.
>
> Limits: `1 <= q <= 10^5`, `1 <= n <= 3 · 10^9`.
>
> Sample input: `3`, then `1 100`, `2 10` and `3 3`. Sample output: `5050`, `385` and `36`.

For `k = 2`, `n = 10`: `10 · 11 · 21 / 6 = 385`. For `k = 3`, `n = 3`: `(3 · 4 / 2)² = 36`.

**Plan.**
1. **Formulas.** `k = 1`: `n(n+1)/2`. `k = 2`: `n(n+1)(2n+1)/6`. `k = 3`: `(n(n+1)/2)²`.
2. **Reduce first.** Reduce `n`, `n + 1` and `2n + 1` modulo `p`, multiply, and then multiply by the inverse of the divisor.
3. **Inverse.** `inverse(d) = d^(p-2) mod p`, from [[NT-03.05]].

{{code: NT-03/sumpow.teach.cpp region=solve}}

The program was compared with a brute-force program that uses the exact integer formula in 128-bit arithmetic (the division is exact there) and reduces at the very end. The 1,000 random inputs have 1 to 5 queries with `n` from 1 to 30, around `10⁹ + 7`, up to `3 · 10⁹`, or around 500,000,000. The hand-made inputs include `n = 1`, `n = 3`, `n = 10⁹ + 6`, `n = 10⁹ + 7`, `n = 500000003`, `n = 3 · 10⁹` and `n = 2000000013` to `2000000015`, each for all three powers.

**Cost.** `O(log p)` per query with the teaching code, `O(1)` with the constants.

**Contest version.** The two inverses written as constants (`500000004` and `166666668`).

{{code: NT-03/sumpow.contest.cpp region=snippet}}

### Example problem E2: a sum of fractions

> **Problem.** You are given a prime `p` and `n` fractions `a_i / b_i`. Print their sum modulo `p`.
>
> Limits: `2 <= p <= 10^9 + 7`, `1 <= n <= 2 · 10^5`, `0 <= a_i <= 10^18`, `1 <= b_i < p`.
>
> Sample input: `13 2`, then `3 4` and `5 6`. Sample output: `7`.

**Plan.**
1. **Each fraction.** `a_i mod p`, times the inverse of `b_i`.
2. **Add.** Sum with a reduction at each step.
3. **Output.** The sum.

{{code: NT-03/fracsum.teach.cpp region=solve}}

This costs one power per fraction: 30 squarings each.

The program was compared with a brute-force program that builds the exact sum over a common denominator `lcm(b_1, ..., b_n)` in 128-bit integers and then divides once with the extended Euclid inverse. The 1,000 random inputs use a prime from 31, 37, 101, `998244353` and `10⁹ + 7`, with 1 to 7 fractions: numerators below 30, around `10⁹`, or up to `10¹⁸`, and denominators from 1 to 29. The hand-made inputs include a zero numerator, `5/1`, `1/2 + 1/2`, `1/2 + 1/3 + 1/6` modulo `998244353` (which is exactly 1), two huge numerators over 29 and 28, `3/4 + 5/6 + 7/8 + 9/10` modulo 37, and `31/31 + 1/1 + 100/29` modulo 101.

**Cost.** `O(n log p)`.

**Contest version.** Batch inversion: one power for the whole product of denominators, then a backward sweep.

{{code: NT-03/fracsum.contest.cpp region=snippet}}

The loop walks from the last fraction to the first. At index `i`, `invAll` equals the inverse of `b_0 ... b_i`, so `invAll · prefix[i]` is the inverse of `b_i`. After using it, one multiplication by `b_i` leaves the inverse of the product of the earlier denominators.

### Where the picture breaks

- **A card covers each divisor once.** The card is a fixed table for a fixed modulus. If the modulus changes, the whole card is wrong.
- **The card has no row for a multiple of** `p`. A traveller with a note worth 0 or `p` cannot be served. The picture hides that case: nothing on the card says "refuse".
- **A rate is a number.** On the card it is one number. For a composite modulus the card has gaps: some divisors share a factor with the modulus and have no rate at all.
- **The card gives the same answer for any numerator.** That is true, and it is the point. But it also means the printed residue alone cannot tell you whether `a/b` came from an exact division or from a genuine fraction.

### Mistakes and misconceptions

> [!watch] Dividing the huge product by 2
> `n * (n + 1) / 2` with `n = 10¹⁸` overflows before the division. Reduce first, multiply, then multiply by the inverse of 2.

> [!watch] Integer division on residues
> `(a % p) / (b % p)` is an integer quotient, not a modular division. It is wrong for almost every input. Use `a * inverse(b) % p`.

> [!watch] A denominator that is 0 modulo `p`
> If any denominator is a multiple of `p`, the recipe returns 0 silently. Make sure all denominators are below `p`, or test for 0.

> [!watch] Using `(MOD + 1) / 2` for a modulus that is even
> `(m + 1) / 2` is the inverse of 2 only for an odd modulus. For `m = 10⁹`, the number 2 has no inverse at all.

> [!watch] Inverting zero in batch inversion
> A zero residue makes the total product zero, which has no modular inverse. Skip zero residues when building the products and report those positions separately as having no inverse. A multiple of the modulus counts as zero too.

> [!watch] Mistaking a residue of a half for a floor
> The residue of `n / 2` is `n · 2⁻¹ mod p`. For an odd `n` this is a large number, not `(n - 1) / 2`. If the problem needs the integer half, halve in the integers first.

> [!watch] Mixing exact and modular division
> For an exact division you may first divide in the integers and then reduce. After the numbers have been reduced, only multiplication by the inverse is allowed.

### Check yourself

**Two answers to one division** Suppose you know that twice a number leaves remainder 4 on division by 6. Is the number necessarily 2 modulo 6?

<details class="answer">
<summary>Show the reasoning</summary>

Both 2 and 5 work. Their doubles differ by 6, so reducing the doubles erased the distinction. Divide the whole relation 2x = 4 + 6k by 2 to get x = 2 + 3k. You know x modulo 3. Changing the right side from 4 to 3 leaves no solution at all, since a double is even.

</details>

**1. Predict.**
What is `7 / 2 mod 11`?

<details class="answer">
<summary>Show answer</summary>

`2⁻¹ = 6` since `2 · 6 = 12 ≡ 1`. So `7 · 6 = 42 = 3 · 11 + 9`, giving `9`. Check: `2 · 9 = 18 ≡ 7`.

</details>

**2. Find the bug.**
A program computes `(n * (n + 1) / 2) % MOD` with `n = 10¹⁸` as `long long`. What is wrong?

<details class="answer">
<summary>Show answer</summary>

`n * (n + 1)` is about `10³⁶`, which overflows `long long` long before the division. The correct code reduces `n % MOD` and `(n + 1) % MOD`, multiplies, and multiplies by `500000004`.

</details>

**3. Another bug.**
A program computes the mean of an array modulo `10⁹ + 7` as `(sum % MOD) / n`. What does it compute?

<details class="answer">
<summary>Show answer</summary>

An integer quotient of the remainder by `n`, which has no relation to the mean. It should compute `sum % MOD * inverse(n) % MOD`.

</details>

**4. Count by hand.**
Compute `1/2 + 1/3 + 1/6` modulo 7 with inverses.

<details class="answer">
<summary>Show answer</summary>

`2⁻¹ = 4`, `3⁻¹ = 5`, `6⁻¹ = 6`. The sum is `4 + 5 + 6 = 15 ≡ 1`. As real fractions the sum is exactly 1, and the answer agrees.

</details>

**5. When is the card empty?**
Modulo 15, which of `2, 3, 5, 7` have an inverse?

<details class="answer">
<summary>Show answer</summary>

Those coprime to 15: `2` and `7`. The numbers 3 and 5 share a factor with 15 and have no inverse. (`2⁻¹ = 8`, `7⁻¹ = 13`.)

</details>

**6. Safe halving.**
Compute `(10 · 11 / 2) mod 6` by halving the even factor first.

<details class="answer">
<summary>Show answer</summary>

`10` is even, halve it: `5 · 11 = 55`, and `55 mod 6 = 1`. Check: `10 · 11 / 2 = 55`. (Modulo 6, the number 2 has no inverse, so this is the only way.)

</details>

### Variants and extensions

- **Averages and expected values.** An expected value is a sum of `value × probability` terms with fractional probabilities; each fraction is a modular division.
- **Factorial tables.** Many counting formulas divide by products of factorials: precompute factorials and inverse factorials once ([[CMB-01]]).
- **Composite moduli.** Use extended Euclid, or keep the numerator and denominator apart and cancel gcds ([[NT-04]]).
- **Reciprocals of a range.** The linear table of [[NT-03.05]] gives all `1/i` up to `n` in `O(n)`.
- **Rational reconstruction.** Going back from a residue to a small fraction is possible, but it is an advanced topic.

### What to practise next

- **Drill 1:** compute `1/1 + 1/2 + ... + 1/10` modulo 13 and compare with the exact fraction `7381/2520`.
- **Drill 2:** write batch inversion and test it on 1,000 random non-zero residues against single inverses.
- **Drill 3:** find `1³ + 2³ + ... + n³` modulo 1000 for `n = 10¹²` using the halving trick.

### Quick recap

- Division by `b` is multiplication by `b⁻¹`; it needs `b` coprime to the modulus.
- For a prime `p`, `b⁻¹ = b^(p-2)`; the inverse of 2 is `500000004` specifically modulo `1,000,000,007`.
- Ordinary division of a residue can lose information. If an exact integer factor cancels first, do that safely before multiplication. For `n(n+1)/2`, halve whichever factor is even, then reduce and multiply. This works even modulo 6, where 2 has no inverse.
- A fraction is added as `(ad + bc) / (bd)`; invert once at the end where you can.
- Batch inversion inverts `n` numbers with one power: prefix products, invert the total, peel back.
- For a composite modulus, halve the even factor first or use extended Euclid.

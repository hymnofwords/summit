---
id: NT-03.03
title: "Subtracting and multiplying under a modulus"
level: L3
hard: false
prereqs: [NT-03.02]
cues: ["subtracting under a modulus", "multiplying under a modulus", "difference modulo p", "negative result after subtraction", "a * b % m overflows", "product of two residues", "modulus up to 10^18", "mulmod with __int128", "multiply by doubling", "Horner's rule modulo p", "evaluate a polynomial modulo m", "chain of products modulo", "(a - b) * (c - d) modulo", "int times int overflows before widening", "distributive law with remainders"]
---

> [!story] The egg farmer
> Halina packs eggs into boxes of ten. A customer orders seven trays of eight eggs. That is 56 eggs, so she fills five boxes and has six eggs left over, loose. The boxes go to the van. Only the loose eggs stay on the counter, and she can tell the next customer, "I have six loose eggs." Later a different customer wants five eggs, and Halina has three loose ones. She opens a fresh box of ten, so she has 13, hands over five, and has eight loose.

Multiplying is "pack into boxes, keep the loose ones". Subtracting from too little is "open a box". These two moves are the whole of this article. They look easy, and they hide the two classic ways to get wrong answers: a negative remainder, and a product that overflows. We fix both, then handle a modulus too large for a plain 64-bit product, then see how Horner's rule evaluates a polynomial with no powers at all.

### The picture: egg boxes

> [!picture] Pack the boxes, keep the loose eggs
> A box holds `m` eggs. A number of eggs `n` is `n mod m` loose eggs plus full boxes. Multiplying two counts of loose eggs gives a pile that may fill several boxes. The full boxes are set aside and the loose eggs are the new count. Subtracting more eggs than you have loose means opening a box: add `m`.
>
> | In the farm | In a program |
> |---|---|
> | a box of `m` eggs | the modulus `m` |
> | loose eggs | a residue in `0..m-1` |
> | 7 trays of 8 eggs | the product `a · b` |
> | full boxes set aside | `(a · b) / m`, thrown away |
> | loose eggs after packing | `a · b mod m` |
> | opening a box to give 5 from 3 | `a - b` is negative, so add `m` |
> | the biggest pile you ever pack | `(m - 1)²` |

![Seven trays of eight eggs make fifty-six eggs, packed into five boxes of ten with six loose eggs. Below, three minus five loose eggs: borrow a box of ten to get thirteen, take five, and eight loose eggs remain.](img/eggs.svg)

Here is multiplication done by doubling and adding, which never forms a number larger than `2m`. It multiplies `13` by `11` modulo `17`.

{{trace: NT-03/mulmod.trace.md}}

Read `11` in binary as `1011`. Starting from the lowest bit, each set bit adds the current multiple of `13`, and each step doubles it. The result `7` is what `13 · 11 = 143 = 8 · 17 + 7` gives.

### The idea in plain words

**Subtraction.** For residues `a` and `b` the difference `a - b` is in `-(m-1)..m-1`. If it is negative, add `m`. In code: `d = a - b; if (d < 0) d += m;`. Never leave the `if` out: the `%` operator in C++ does not fix a negative value.

**Chains with** `+` **and** `-`. Reduce after every step, or reduce each term and keep a plain running total in a type that has room. A chain `a - b - c + d` gives a value in `-2m..2m`, so a final `((x % m) + m) % m` is a safe way to finish.

**Multiplication.** For residues the product is at most `(m - 1)²`, which for `m ≈ 10⁹` is about `10¹⁸` and fits in a `long long`. Take `% m` straight after each product.

**Widening comes first.** In C++, `int * int` is computed in `int` and overflows, even if the result is then stored in a `long long`. Make at least one factor `long long` **before** the multiplication, or declare all residues as `long long`.

**Chains of products.** Write `a * b % m * c % m * d % m`: left to right, reducing after every `*`. Never write `a * b * c % m`.

**Mixed expressions.** `(a - b) * (c - d)`: reduce each bracket first, using the subtraction rule, then multiply the two residues. Do not multiply raw differences: they can be as large as `m` in absolute value, and the product is `m²`, which is still fine for `10⁹`, but the sign must be fixed afterwards.

**Large modulus.** If `m` is up to `10¹⁸`, `(m - 1)²` is up to `10³⁶`. Two choices.

1. **128-bit product.** Compute `(unsigned __int128)a * b % m`. One line, a little slower than a 64-bit `%`. The type is a GCC extension; see [[LNG-04.07]].
2. **Doubling.** Multiply by adding: for each bit of `b`, add the current multiple of `a`, then double `a`. Each sum is at most `2m`, so it fits in 64 bits as long as `m ≤ 4.6 · 10¹⁸`, and it needs no wide type. About 60 steps per product.

**Horner's rule.** To evaluate `c₀ + c₁x + c₂x² + ... + c_k xᵏ`, write it as `((c_k x + c_{k-1}) x + ...) x + c₀`. Start with `value = 0` and for `i` from `k` down to 0 do `value = value · x + c_i`. Each step is one multiplication and one addition, and each is reduced at once. There are no powers of `x` to track.

### A tiny example by hand

Work modulo 10, the box size.

- `7 · 8 = 56`, and `56 mod 10 = 6`.
- `3 - 5 = -2`, and `-2 + 10 = 8`.
- A chain: `(3 - 5) · (4 - 9)`. First bracket: `-2 → 8`. Second bracket: `-5 → 5`. Product `8 · 5 = 40 → 0`. Check with true numbers: `(-2)(-5) = 10`, and `10 mod 10 = 0`.

Horner at `x = 3` modulo 7 for `P(x) = 2x² - x + 1` (coefficients `1, -1, 2`):

- Start `value = 0`.
- `i = 2`: `0 · 3 + 2 = 2`.
- `i = 1`: `2 · 3 + (-1) = 5`.
- `i = 0`: `5 · 3 + 1 = 16`, and `16 mod 7 = 2`.

Check: `2 · 9 - 3 + 1 = 16`, and `16 mod 7 = 2`.

Notice what the repair of a negative number does. −2 and 8 are 10 apart, so they stand for the same box in a circle of ten. In the chain it was safe to continue with 8 and 5 instead of −2 and −5: the final remainder is the same, and no negative number is left to cause trouble.

### The precise version

The three cheap operations for a prime-sized modulus of about `10⁹`:

{{code: NT-03/snippets.cpp region=mod-basics}}

`subMod` takes two clean residues. `mulMod` is a single `%`, and the 64-bit product is safe, as the table from [[NT-03.01]] showed.

When the maximum product exceeds the range of the chosen type, widen a factor **before** multiplying. For example, a modulus of 10¹⁸ needs the wider product below:

{{code: NT-03/snippets.cpp region=mulmod128}}

The cast to `unsigned __int128` happens before the multiplication, so no bits are lost. The `%` then reduces the 128-bit product, and the result fits in 64 bits.

The doubling method, without any wide type, is the teaching version of E2 below. Its table above shows how the loop treats `b = 11` bit by bit.

### Why it works

**In one breath.** Both operations produce a number that differs from the true result by a multiple of `m`, and the repair brings it into range without changing which multiple it is.

**The full argument.**

*Claim 1: for residues `a, b`, the value `d = a - b` (if negative, `d + m`) is `(a - b) mod m`.* If `a ≥ b`, `d` is in `0..m-1`. If `a < b`, `a - b` is in `-(m-1)..-1`, and `a - b + m` is in `1..m-1`; it differs from `a - b` by exactly `m`.

*Claim 2: a product of residues is below `m²`, and reducing it gives the true remainder.* This is the identity proved in [[NT-03.01]].

*Claim 3: multiplying by doubling is correct.* Write `b = Σ bᵢ 2ⁱ` with bits `bᵢ`. Then `a · b = Σ bᵢ (a · 2ⁱ)`. The loop keeps `cur = a · 2ⁱ mod m` (doubled each step, reduced by one subtraction because `cur < m` means `2 cur < 2m`) and adds it to the result when `bᵢ = 1`. Each addition and each doubling is between residues, so the invariant "everything is below `m`" holds. The result equals `a · b mod m`.

*Claim 4: Horner's rule is correct.* Expanding the nest gives `c_k x^k + ... + c₀`. Reducing each step is allowed by the identities for `+` and `·`.

**Check on the tiny example.** The trace for `13 · 11 mod 17` gives `7`, and `143 = 8 · 17 + 7`.

### What it costs

A `%` costs about the same as a few dozen additions. A loop of `10⁸` modular multiplications takes about a second. The 128-bit product is two or three times slower than the 64-bit one. Doubling costs about 60 steps per product, so it is for the rare case where the wide type is not available.

### Example problem E1: the polynomial in a hurry

> **Problem.** You are given a modulus `M`, a polynomial with `n` coefficients `c_0, ..., c_{n-1}`, and `q` values `x`. For each `x` print `c_0 + c_1 x + ... + c_{n-1} x^{n-1}` modulo `M`, as a number from `0` to `M - 1`.
>
> Limits: `1 <= M <= 10^9`, `1 <= n <= 2000`, `1 <= q <= 2000`, `|c_i|, |x| <= 10^18`.
>
> Sample input: `7 3 3`, then `1 -1 2`, then `0`, `1` and `-1`. Sample output: `1`, `2` and `4`.

The polynomial is `1 - x + 2x²`: at 0 it is 1, at 1 it is 2, and at `-1` it is `1 + 1 + 2 = 4`.

**Plan.**
1. **Residues.** Reduce each coefficient and each `x` into `0..M-1`.
2. **Horner.** For each `x`, run `value = value · x + c_i` from the top coefficient down to `c_0`, reducing at every step.
3. **Output.** The final `value`.

{{code: NT-03/horner.teach.cpp region=solve}}

Each step multiplies two residues, so the product is below `10¹⁸`, and then adds one more residue. No intermediate value leaves the range of `long long`.

The program was compared with a brute-force program that builds each term `c_i · x^i` by repeated multiplication in 128-bit arithmetic. The 1,000 random inputs have 1 to 6 coefficients and 1 to 4 queries, with a modulus from 1 to 12, `10⁹`, or a random value up to `10⁹`, and values either small and signed or up to `±10¹⁸`. The hand-made inputs include `M = 1`, the sample, the coefficients `±10¹⁸` with `x = ±10¹⁸`, the polynomial `3 + 5x³` modulo 13, a single negative coefficient modulo 10 at `x = 7` and `-7`, and a degree-4 polynomial modulo the prime `999999937`.

**Cost.** `O(n q)` time.

**Contest version.** Reduce the coefficients once, then keep a running power of `x`. It takes the same number of multiplications, but it avoids a reversed loop when the coefficients are given low to high.

{{code: NT-03/horner.contest.cpp region=snippet}}

### Example problem E2: a product with a huge modulus

> **Problem.** You are given `q` queries `a b m`. For each, print `a · b mod m`.
>
> Limits: `1 <= q <= 10^5`, `0 <= a, b <= 10^18`, `1 <= m <= 10^18`.
>
> Sample input: `2`, then `13 11 17` and `1000000000000000000 1000000000000000000 1000000000000000000`. Sample output: `7` and `0`.

**Plan.**
1. **Do not multiply.** The product is up to `10³⁶`, far beyond 64 bits.
2. **Double and add.** Walk the bits of `b` from the lowest. When the bit is 1, add the current multiple of `a` to the result. Then double the multiple. All additions use a helper that never forms a sum above `m`.
3. **Output.** The result.

{{code: NT-03/bigmul.teach.cpp region=solve}}

The helper `addMod` tests `x >= m - y` before adding: this compares the two numbers without ever computing `x + y`, which could pass `2⁶⁴` when `m` is close to `10¹⁹`. For `m ≤ 10¹⁸` the sum would still fit, but the habit is free.

The program was compared with a brute-force program that multiplies in the manner of long multiplication: it processes the decimal digits of `b` and uses only repeated modular addition. The 1,000 random inputs have 1 to 5 queries with a modulus of 1 to 20, `10⁹ + 7`, `10¹⁸ - 2` or less, or a random value up to `10¹⁸`, and with `a` and `b` often equal to `m - 1`. The hand-made inputs include `0 · 0 mod 1`, the product of `10¹⁸` with itself modulo `10¹⁸` and modulo `10¹⁸ - 1`, `(10⁹ + 6)²` modulo `10⁹ + 7`, a zero multiplier, `7 · 8 mod 1`, and the sample `13 · 11 mod 17`.

**Cost.** About 60 steps per query, `O(q log b)`.

**Contest version.** The 128-bit product: one line.

{{code: NT-03/bigmul.contest.cpp region=snippet}}

### Where the picture breaks

- **Boxes are packed once.** The egg picture reduces a product after it is formed. In a program, the product must fit **before** it is reduced. A pile too big for 64 bits cannot be packed.
- **A box has one size.** If you mix two moduli in an expression, there are two kinds of boxes and nothing is sensible. Fix one modulus per computation.
- **Opening a box once.** Subtraction opens at most one box. If your numbers are not reduced, you may need to open several, or use `%` twice.
- **Loose eggs have no sign.** A farmer cannot hold minus two eggs. A program can, and C++ keeps the sign when you take `%`.

### Mistakes and misconceptions

> [!watch] Multiplying three factors before reducing
> `a * b * c % MOD` overflows when each factor is near `10⁹`. Write `a * b % MOD * c % MOD`.

> [!watch] `int * int` widened too late
> `long long x = a * b;` with `int a, b` multiplies in `int` first. Make a factor `long long` in the expression, or store residues in `long long`.

> [!watch] Subtraction without the repair
> `(a - b) % MOD` can be negative. Print `(a - b + MOD) % MOD`. When more terms are subtracted, add `MOD` for each step, or reduce at every step.

> [!watch] Multiplying a negative number
> `(-3) * 5 % 7` is `-15 % 7 = -1`, not `6`. Bring factors into `0..m-1` before multiplying, or repair the product once at the end.

> [!watch] Using `double` for large products
> `(long long)((double)a * b / m)` tricks are inexact once the product passes `2⁵³`. Use `__int128`, or doubling, when the modulus is large.

> [!watch] Doubling that overflows
> In the doubling loop, `a += a` can pass the limit of the type when `m` is above `2⁶²`. Compare against the room left, as `addMod` does.

> [!watch] Forgetting that `m` can be 1
> Modulo 1 every residue is 0. Start a product at `1 % m`, not at `1`, if the modulus can be 1.

### Check yourself

**1. Predict.**
Compute `(5 - 8) · (6 - 9) mod 11` with only residues.

<details class="answer">
<summary>Show answer</summary>

`5 - 8 = -3 → 8`. `6 - 9 = -3 → 8`. Product `64`, and `64 mod 11 = 9`. Check: `(-3)(-3) = 9`.

</details>

**2. Find the bug.**
A program stores `int a = 1000000006, b = 1000000006;` and prints `(long long)(a * b) % 1000000007`. What does it print?

<details class="answer">
<summary>Show answer</summary>

There is no guaranteed output. Both operands are 32-bit `int`s, so the multiplication overflows before the cast. Widen one operand first with `1LL * a * b % 1000000007`. Both factors are congruent to `-1`, so the answer is `1`.

</details>

**3. Another bug.**
A program prints `(a * b - c) % MOD` for `a = 3`, `b = 2`, `c = 10`, with `MOD = 1000000007`. What does it print, and what should it print?

<details class="answer">
<summary>Show answer</summary>

`3 · 2 - 10 = -4`, and `-4 % MOD` is `-4` in C++. The program prints `-4`. The correct output is `MOD - 4 = 1000000003`. A safe form is `(a * b % MOD - c % MOD + MOD) % MOD`.

</details>

**4. Count by hand.**
Evaluate `P(x) = 3x³ + 2x + 1` at `x = 4` modulo 5, using Horner.

<details class="answer">
<summary>Show answer</summary>

Coefficients from the top: `3, 0, 2, 1`. Start 0. `0 · 4 + 3 = 3`. `3 · 4 + 0 = 12 → 2`. `2 · 4 + 2 = 10 → 0`. `0 · 4 + 1 = 1`. The value is 1. Check: `3 · 64 + 8 + 1 = 201`, and `201 mod 5 = 1`.

</details>

**5. Choose the method.**
A modulus is `3 · 10⁹ + 19`. Do two residues multiply safely in `long long`?

<details class="answer">
<summary>Show answer</summary>

`(3 · 10⁹ + 18)² ≈ 9.0 · 10¹⁸`, which is below `9.22 · 10¹⁸`, so a product fits in a signed `long long`, but only barely. The margin is thin: use `unsigned long long` for safety, or `__int128`, for any modulus above `3 · 10⁹`.

</details>

**6. What is the largest safe modulus?**
For a signed 64-bit product, what is the largest `m` for which `(m - 1)²` is still representable?

<details class="answer">
<summary>Show answer</summary>

The largest possible product is `(m - 1)²`. The largest integer whose square fits in a signed 64-bit word is 3,037,000,499. Add one to get the largest safe modulus, **3,037,000,500**. For an unsigned 64-bit word the corresponding limit is exactly `2^32`. Both calculations assume the factors have already been reduced.

</details>

### Variants and extensions

- **Montgomery multiplication.** A faster way to multiply modulo an odd number, used in tight loops. It replaces `%` by shifts.
- **Barrett reduction.** Another replacement of division by a precomputed multiplication.
- **Matrix products.** The same rules apply entrywise: reduce each entry after summing the products. This is the basis of [[NT-04]]'s matrix power.
- **Multiplying polynomials.** The coefficients of a product are sums of products, all reduced.
- **Signed answers.** Some problems ask for a number in `-m/2..m/2`: take the usual residue, then subtract `m` if it exceeds `m/2`.

### What to practise next

- **Drill 1:** write `mulMod` by doubling and test it against `__int128` on random inputs below `10¹⁸`.
- **Drill 2:** evaluate a degree-5 polynomial at five points by Horner modulo 1000 and by powers; compare.
- **Drill 3:** for the primes 5, 7, 11 and 13 compute `(p - 1)! mod p` by reduced multiplication, and look for the pattern.

### Quick recap

- Subtract two residues, and add `m` if the difference is negative.
- A product of two residues is below `m²`: reduce it at once, and reduce after every `*` in a chain.
- Widen before multiplying: one factor must be `long long`, or use `1LL *`.
- For a modulus above about `3 · 10⁹` use a 128-bit product, or multiplication by doubling.
- Horner's rule evaluates a polynomial with one multiplication and one addition per coefficient.
- `m` can be 1: start products at `1 % m`.

---
id: NT-03.04
title: "Binary exponentiation"
level: L3
hard: false
prereqs: [NT-03.03]
cues: ["binary exponentiation", "fast power", "modular exponentiation", "x^n mod m in O(log n)", "square and multiply", "exponent up to 10^18", "halving the exponent", "power by repeated squaring", "geometric series by doubling", "sum 1 + x + ... + x^(n-1) without division", "count strings with no equal neighbours", "x^0 mod 1", "recursive or iterative power", "bits of the exponent", "avoid a loop of n multiplications"]
---

> [!story] The frog on the lily pond
> Bartek the frog must cross a pond of 13 lily pads in one go. He can only make jumps of 1, 2, 4 or 8 pads, and each size once at most. He does not try every combination. He writes 13 in binary, `1101`, and sees at once: jump 8, jump 4, and jump 1. The jump sizes double each time, so there are never more than about `log₂ 13` of them, and any distance can be written with them.

A power `x^n` with `n = 10¹⁸` cannot be built by multiplying `x` by itself `10¹⁸` times. But it can be built from the squares `x, x², x⁴, x⁸, ...`, which cost one multiplication each, and `x^n` is a product of a few of them. The frog's jumps are the exponents of those squares. This is binary exponentiation, also called fast power or square-and-multiply. It needs about `2 log₂ n` multiplications, and with a modulus every number stays small. Together with the rules of [[NT-03.03]] it is the main machine of the rest of the chapter.

### The picture: the frog's jumps

> [!picture] Jumps of 1, 2, 4, 8
> The exponent `n` written in binary says which jumps the frog takes. Each jump `2ⁱ` corresponds to the power `x^(2ⁱ)`, and landing after several jumps means multiplying the powers together, because `x^(a+b) = x^a · x^b`. The jump sizes come from one another by doubling, which is squaring in the world of powers: `x^(2ⁱ⁺¹) = (x^(2ⁱ))²`.
>
> | At the pond | In a program |
> |---|---|
> | jump of size `2ⁱ` | the number `x^(2ⁱ)`, called `base` |
> | the bit `i` of 13 is 1: take the jump | multiply `result` by `base` |
> | the bit is 0: skip it | leave `result` alone |
> | the next jump is twice as long | `base = base * base` |
> | land after all chosen jumps | `result = x^n` |
> | about 4 jumps for 13 pads | about `log₂ n` squarings |
> | stay on the pond | reduce modulo `m` after every multiplication |

![A frog may take jumps of 1, 2, 4 and 8. Thirteen is binary 1101, so the jumps 1, 4 and 8 are taken and 2 is skipped. The matching powers of three modulo 1000 are 3, 9, 81 and 561, and the product of the taken ones is 3 times 81 times 561, which is 323 modulo 1000.](img/frog.svg)

Here is the loop at work for `3¹³ mod 1000`.

{{trace: NT-03/power.trace.md}}

Each row reads the lowest bit of the remaining exponent, multiplies the result by the base if that bit is 1, and squares the base. After four rows the exponent is used up and the result is `323`.

### The idea in plain words

**Split the exponent.** If `n` is even, `x^n = (x^(n/2))²`. If `n` is odd, `x^n = x · x^(n-1)`. Both rules shrink the exponent: the first halves it, and the second makes it even. In a run, the exponent is at least halved every two steps, so there are at most `2 log₂ n` multiplications ([[book:CPH:212|CPH, modular exponentiation]]).

**The bit-by-bit version.** Instead of recursion, read the bits of `n` from the lowest. Keep `base`, which starts at `x` and is squared each round, and `result`, which starts at 1. If the current bit is 1, multiply `result` by `base`. Then square `base` and shift `n` right. This is the loop in the table above.

**With a modulus.** Keep each factor in `[0, m)`. With m = 4,000,000,000, squaring m − 1 should give remainder 1, but the product exceeds signed 64-bit range. The snippet normalises a negative base in signed arithmetic first. It then uses unsigned 64-bit products because `m < 2^32` makes every such product smaller than `2^64`.

**Edge cases.** For `n = 0` the answer is 1, except that modulo 1 it is 0, so write the start value as `1 % m`. A negative base is reduced into `0..m-1` first. A base of 0 gives 0 for any `n ≥ 1`.

**Count the bits.** A positive exponent takes one round per binary digit. Zero skips the loop and returns `1 % m`, which is zero for m = 1. The signed exponent parameter holds every nonnegative value up to 10¹⁸.

**Geometric sums without division.** The sum `S(n) = 1 + x + ... + x^(n-1)` equals `(x^n - 1)/(x - 1)`, but division by `x - 1` is not always allowed: the modulus may not be prime, or `x - 1` may be a multiple of it. Instead use the same halving idea: `S(2k) = S(k) · (1 + x^k)`, and `S(k + 1) = S(k) + x^k`. Carry the pair `(S, x^k)` while walking the bits of `n`.

**Counting with a power.** Whenever every position has a fixed number of choices, the count is a product, and a repeated factor is a power. A string of length `n` over `k` letters with no two equal neighbours: `k` choices for the first letter, `k - 1` for each later one, so `k (k - 1)^(n-1)`.

### A tiny example by hand

Compute `3¹³ mod 1000`. In binary `13 = 1101`: bits from the lowest are `1, 0, 1, 1`.

- Bit 0 is 1: `result = 1 · 3 = 3`. Square the base: `9`.
- Bit 1 is 0: skip. Square: `81`.
- Bit 2 is 1: `result = 3 · 81 = 243`. Square: `81² = 6561 → 561`.
- Bit 3 is 1: `result = 243 · 561 = 136323 → 323`.

The true value is `3¹³ = 1,594,323`, and its last three digits are `323`.

For the geometric sum take `x = 2`, `n = 5`, no modulus: `S(5) = 1 + 2 + 4 + 8 + 16 = 31`. Bits of 5: `101`. Start `(S, P) = (0, 1)` for `k = 0`.

- Bit 2 (value 1): double: `S = 0 · 2 = 0`, `P = 1`. Then add one term: `S = 0 + 1 = 1`, `P = 2`. Now `k = 1`.
- Bit 1 (value 0): double: `S = 1 · (1 + 2) = 3`, `P = 4`. Now `k = 2`.
- Bit 0 (value 1): double: `S = 3 · (1 + 4) = 15`, `P = 16`. Add a term: `S = 15 + 16 = 31`, `P = 32`. Now `k = 5`.

The final `S = 31`, as expected.

### The precise version

The iterative power for a modulus below about `3 · 10⁹`:

{{code: NT-03/snippets.cpp region=modpow}}

Four lines carry it: test the lowest bit, multiply into `result` if set, square `base`, shift `e`. The start value `1 % m` makes `e = 0` correct when `m = 1`. The reduction of a negative base is done once before the loop.

How much work does it save? The next table counts multiplications for exponents of increasing size.

{{code: NT-03/pow.run.md}}

For `e = 10¹⁸` the loop does 84 multiplications: 60 squarings (one per bit) and 24 for the set bits. The one-by-one method would need `10¹⁸ - 1`.

### Why it works

**In one breath.** The stored result accounts for the bits already used. The remaining factor raised to e accounts for the rest. Their product always has the same remainder as the requested power.

**The full argument.** Let the quantity to compute be `x^n`. Before the loop starts, `result = 1`, `base = x`, `e = n`, so `result · base^e = x^n`. Each round does one of two things and preserves the product.

*If `e` is odd:* multiply `result` by `base`, then square `base` and halve `e` rounded down. Now `result' = result · base`, `base' = base²`, `e' = (e - 1)/2`, and `result' · base'^e' = result · base · base^(e-1) = result · base^e`.

*If `e` is even:* only square `base` and halve `e`. Now `base'^e' = (base²)^(e/2) = base^e`, so the product is unchanged.

So the invariant holds. With exact arithmetic it is an equality. When we reduce each product, read the same argument modulo m. For instance, `3^4 = 81`, while the stored result modulo 10 is 1. When e reaches zero the remaining factor contributes 1, leaving the required residue. For positive n there are `⌊log₂ n⌋ + 1` rounds.

*Why the geometric pair is right.* If `S = S(k)` and `P = x^k`, then `S(2k) = S(k) + x^k S(k) = S (1 + P)` and `x^(2k) = P²`. Adding one term gives `S(k + 1) = S + P` and `x^(k+1) = P x`. Reading the bits of `n` from the top, each bit does a doubling and, if the bit is 1, one extra term.

**Check on the tiny example.** `3¹³` ends in `323`. The geometric sum for `x = 2`, `n = 5` is 31.

### What it costs

`O(log n)` multiplications, each one `%`. For `n = 10¹⁸` that is about 84 modular multiplications, a fraction of a microsecond. A million queries take a fraction of a second. Memory `O(1)`. The recursive form uses a stack of depth `log₂ n`, which is at most 64.

### Example problem E1: the geometric sum without division

> **Problem.** You are given `q` queries `x n m`. For each, print `1 + x + x² + ... + x^(n-1)` modulo `m`. The modulus is not necessarily prime.
>
> Limits: `1 <= q <= 10^5`, `0 <= x <= 10^18`, `1 <= n <= 10^18`, `1 <= m <= 10^9`.
>
> Sample input: `2` and `2 10 1000`, `3 4 1000000000`. Sample output: `23` and `40`.

The first: `1 + 2 + 4 + ... + 512 = 1023`, and `1023 mod 1000 = 23`. The second: `1 + 3 + 9 + 27 = 40`.

**Plan.**
1. **State.** For the current length `k` keep `sum = S(k)` and `power = x^k`, both modulo `m`. At the start `k = 0`: `sum = 0`, `power = 1 % m`.
2. **Each bit of** `n`**, from the top.** Double the length: `sum = sum · (1 + power)`, `power = power²`. If the bit is 1, add one term: `sum = sum + power`, `power = power · x`.
3. **Output.** `sum`.

{{code: NT-03/geom.teach.cpp region=solve}}

This version scans all 64 bits. Leading zeros leave the represented length at zero. They still take loop iterations, unlike a loop that stops as soon as the remaining exponent vanishes.

The program was compared with a brute-force program that adds the terms one by one, up to 5,000 of them. The 1,000 random inputs have 1 to 5 queries; the base is a single digit, below `10⁹ + 7`, or up to `10¹⁸`; `n` is up to 40, or up to 5,000 in a quarter of the cases; the modulus is 1 to 10, `10⁹ + 7` or up to `10⁹`; and some queries use `x = 1` or `x = 0`. The hand-made inputs include `n = 1` with several bases and moduli, the sample, `x = 1` with `n = 100000` modulo 7, `x = 0` with `n = 50`, `x = 10¹⁸` with `n = 20` modulo `10⁹`, `x = 999999999` with `n = 10⁶`, and the base 3 for lengths 4 and 5.

**Cost.** `O(log n)` per query.

**Contest version.** A recursive halving: `S(2k) = S(k)(1 + x^k)` and `S(2k + 1) = 1 + x · S(2k)`. It returns the sum and the power together.

{{code: NT-03/geom.contest.cpp region=snippet}}

### Example problem E2: no two equal neighbours

> **Problem.** You are given `q` queries `k n`. Count the strings of length `n` over an alphabet of `k` letters in which no two neighbouring letters are equal. Print the count modulo `1 000 000 007`.
>
> Limits: `1 <= q <= 10^5`, `1 <= k <= 10^9`, `1 <= n <= 10^18`.
>
> Sample input: `3`, then `2 10`, `3 3` and `1 1000`. Sample output: `2`, `12` and `0`.

With two letters the strings must alternate: `abab...` or `baba...`, two strings. With three letters and length 3: `3 · 2 · 2 = 12`. With one letter and length 1000 the second letter would equal the first, so the count is 0.

**Plan.**
1. **Count.** The first letter has `k` choices; each later one has `k - 1` (anything except its left neighbour). So the count is `k · (k - 1)^(n-1)`.
2. **Power.** Compute `(k - 1)^(n-1) mod p` by squaring, with `n - 1` up to `10¹⁸`.
3. **Combine.** Multiply by `k mod p`.

{{code: NT-03/nodup.teach.cpp region=solve}}

For `k = 1` and `n = 1` the power is `0⁰`, which the loop returns as 1, so the answer is `1`. For `k = 1` and `n ≥ 2` the base is 0 and the answer is 0.

The program was compared with a brute-force program that either lists all strings (when `k^n` is at most `3 · 10⁵`) or multiplies one letter at a time. The 1,000 random inputs have 1 to 5 queries: tiny alphabets up to 4 with lengths up to 7, alphabets up to 30 with lengths up to 600, or alphabets up to `10⁹` with lengths up to 600. The hand-made inputs include `k = 1` with lengths 1, 2 and 1000, `k = 2` with lengths 1, 2 and 10, the triple `(3, 3)`, `(10, 1)`, `(10⁹, 1)`, `(10⁹, 600)`, `(999999999, 5)`, `(10⁹, 3)`, and the common cases `(26, 3)` and `(4, 6)`.

**Cost.** `O(log n)` per query.

**Contest version.** A recursive power, three lines.

{{code: NT-03/nodup.contest.cpp region=snippet}}

### Where the picture breaks

- **A frog jumps once.** The loop multiplies into `result` once per set bit. If you accidentally multiply for every bit, you compute a different power.
- **Pads are whole.** The picture has integer exponents. A real-valued or negative exponent needs an inverse ([[NT-03.05]]).
- **Jump sizes are free.** The frog chooses any jump size at no cost. In a program each size `x^(2ⁱ)` must really be computed by squaring, which is what costs the multiplications.
- **A pond has an end.** The picture reaches pad 13 and stops. Programs must also decide what happens for exponent 0 (one jump of size 0, the answer 1).

### Mistakes and misconceptions

> [!watch] A loop of `n` multiplications
> `for (i = 0; i < n; ++i) r = r * x % m;` is fine for `n = 10⁶` and hopeless for `n = 10¹⁸`. Halve the exponent.

> [!watch] Squaring the result instead of the base
> The result is multiplied by the base on set bits only. Squaring the result each round computes `x^(2^bits)`, a different number.

> [!watch] Starting the result at 1 with a modulus of 1
> `powMod(5, 0, 1)` must be 0 because everything is 0 modulo 1. Start `result = 1 % m`.

> [!watch] A negative base
> `(-2) % 11` is `-2` in C++. Reduce the base into `0..m-1` before the loop. Otherwise the intermediate products may be negative, and the answer may be too.

> [!watch] Overflow in the square
> With `m` above about `3 · 10⁹`, `base * base` overflows `long long`. Use `unsigned __int128` for the product, or the doubling method of [[NT-03.03]].

> [!watch] Dividing by `x - 1` for the geometric sum
> `(x^n - 1) / (x - 1)` fails when `x ≡ 1` (division by zero) and when the modulus is composite. The doubling formula has no division and no such cases.

> [!watch] Reading the exponent as `int`
> An exponent of 10¹⁸ fits in `long long`. If the formula uses `n - 1`, deal with n = 0 before subtracting. With a 64-bit unsigned n, zero minus one wraps to 18,446,744,073,709,551,615.

### Check yourself

**1. Predict.**
How many multiplications does the loop do for `e = 1000`? (`1000 = 1111101000` in binary.)

<details class="answer">
<summary>Show answer</summary>

The binary form has 10 bits and 6 ones, so 10 squarings and 6 multiplications into the result: 16. (The table gives 16 for `e = 1000`.)

</details>

**2. Find the bug.**
A function `power(x, e, m)` starts with `result = 1` and calls `power(5, 0, 1)`. What is returned, and what should be?

<details class="answer">
<summary>Show answer</summary>

It returns `1`, but modulo 1 every integer is 0. The correct value is `0`. Start with `result = 1 % m`.

</details>

**3. Another bug.**
A loop squares `result` instead of `base` each round:

`if (e & 1) result = result * base % m; result = result * result % m; e >>= 1;`

Does it still compute `x^e`?

<details class="answer">
<summary>Show answer</summary>

No. The base never changes, so every set bit multiplies by `x` and not by `x^(2ⁱ)`, and the squarings of the result spoil the product. For `e = 1` the loop sets `result = x`, then squares it to `x²`, and returns `x²` instead of `x`.

</details>

**4. Count by hand.**
Compute `2²⁰ mod 1000` with the loop. (Binary `20 = 10100`.)

<details class="answer">
<summary>Show answer</summary>

Bits from the lowest: `0, 0, 1, 0, 1`. Bases: `2, 4, 16, 256, 65536 → 536`. Bit 2 is 1: `result = 1 · 16 = 16`. Bit 4 is 1: `result = 16 · 536 = 8576 → 576`. So `2²⁰ mod 1000 = 576`. Check: `2²⁰ = 1,048,576`.

</details>

**5. Strings.**
How many strings of length 4 over 3 letters have no two equal neighbours?

<details class="answer">
<summary>Show answer</summary>

`3 · 2³ = 24`.

</details>

**6. Geometric by hand.**
Use the pair rule to find `S(6)` for `x = 3`, without a modulus.

<details class="answer">
<summary>Show answer</summary>

`S(3) = 1 + 3 + 9 = 13` and `x³ = 27`, so `S(6) = S(3) · (1 + 27) = 13 · 28 = 364`. Check: `1 + 3 + 9 + 27 + 81 + 243 = 364`.

</details>

### Variants and extensions

- **Matrix powers.** The same loop with a matrix as the base computes linear recurrences in `O(k³ log n)`; the matrix product replaces the number product.
- **Powers in other structures.** Any associative product works: strings by concatenation, permutations by composition, polynomials modulo another polynomial.
- **Many exponents, one base.** Computing `x^n` for many `n` with the same `x` can be sped up by a table of `x^(2ⁱ)`.
- **Integer powers with an overflow check.** The same loop with a cap detects "the power exceeds `10¹⁸`" without overflow.
- **Exponent as a huge number.** If the exponent is given by its digits, reduce it first; that needs [[NT-03.05]] and is beyond this article.

### What to practise next

- **Drill 1:** write the loop with an `unsigned __int128` product and test `powMod(2, 10⁹ + 6, 10⁹ + 7)`.
- **Drill 2:** write the recursive form and verify it gives the same result for 10,000 random inputs.
- **Drill 3:** compute the last two digits of `7ⁿ` for `n = 1` to `8` and look for the period.

### Quick recap

- The loop shown squares once per bit and multiplies the result once per set bit. Zero needs no multiplications.
- Without reduction, `result · factor^e = x^n`. With reduction the two sides are congruent modulo m.
- Reduce after every multiplication; start the result at `1 % m`; reduce a negative base first.
- Exactly 10¹⁸ has 60 bits, 24 of them set, giving 84 multiplications. A smaller exponent can need more. For example, `2^59 - 1` needs 59 squarings and 59 extra products.
- A geometric sum needs no division: double with `S(2k) = S(k)(1 + x^k)`, add a term with `S(k+1) = S(k) + x^k`.
- Counts built from a repeated number of choices are powers.

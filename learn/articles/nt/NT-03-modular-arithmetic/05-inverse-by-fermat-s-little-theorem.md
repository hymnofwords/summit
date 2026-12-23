---
id: NT-03.05
title: "Inverse by Fermat's little theorem"
level: L3
hard: false
prereqs: [NT-03.04]
cues: ["modular inverse", "multiplicative inverse modulo p", "Fermat's little theorem", "a^(p-2) mod p", "a^(p-1) = 1 mod p", "inverse of every number up to n", "linear inverse table", "inv[i] = -(p/i) * inv[p % i]", "inverse does not exist for a multiple of p", "inverse modulo a composite number", "harmonic sum modulo p", "probability as a fraction modulo p", "undo a multiplication", "p must be prime", "sum of reciprocals modulo a prime"]
---

> [!story] The deck that laps after six cards
> Wanda keeps a deck of cards for the number 3 modulo 7. Card 1 says 3, card 2 says 2, card 3 says 6, card 4 says 4, card 5 says 5, and card 6 says 1. Then the cards start again: card 7 says 3. She tries other numbers and the same thing happens: six cards, a 1 on the sixth, and a restart. Each step to the next card is a multiplication by 3. She wants to undo one such step. Going backwards is not allowed, so she walks forward through the other five cards of the lap, which brings her to the card right before the 1.

The lap is Fermat's little theorem. Raising any non-zero number to the power `p - 1` modulo a prime `p` brings you back to 1. So undoing one multiplication is the same as taking the other `p - 2` steps of the lap. That is a recipe for **dividing** under a modulus, and the cost is one fast power from [[NT-03.04]]. In this article we state and prove the theorem, build the inverse from it, build all inverses up to `n` in linear time, and see why it fails for a composite modulus.

### The picture: the lap

> [!picture] One lap and the undo
> Take a prime `p`. Write down the powers of `a`: `a¹, a², ..., a^(p-1)`. Fermat's theorem says the last one is 1: the runner is home after `p - 1` strides. Then the stride right before home, `a^(p-2)`, is the number that, multiplied by `a`, gives `a^(p-1) = 1`. So `a^(p-2)` is the **inverse** of `a`.
>
> | On the deck | In a program |
> |---|---|
> | the deck has `p - 1` cards | the non-zero residues `1..p-1` |
> | one step to the next card | multiplying by `a` |
> | after `k` steps | `a^k mod p` |
> | home again after a lap | `a^(p-1) = 1` |
> | the way to undo one step | multiply by `a^(p-2)` |
> | the card right before the 1 | `a^(p-2)`, the inverse of `a` |
> | no deck for 0 | `0` has no inverse |

![The powers of three modulo seven are three, two, six, four, five and one, shown as six boxes in a row. The sixth is one: a full lap. The fifth, five, is the inverse of three, because three times five is fifteen, which is one modulo seven.](img/track.svg)

The table below does this for every non-zero residue modulo 7: powers 1 to 6, and the product of `a` with its fifth power.

{{trace: NT-03/fermat.trace.md}}

Every row ends with `a⁶ = 1`. The last column is always 1, so `a⁵` is the inverse of `a`: for example the row `a = 3` has `a⁵ = 5`, and `3 · 5 = 15 = 1`.

### The idea in plain words

**What an inverse is.** The inverse of `a` modulo `m` is a number `a⁻¹` in `0..m-1` with `a · a⁻¹ ≡ 1 (mod m)`. It plays the role of `1/a`. With it, "divide by `a`" becomes "multiply by `a⁻¹`" ([[book:GCP:171|GCP, modular multiplicative inverses]]). For example, modulo 17 the inverse of 6 is 3, because `6 · 3 = 18 = 17 + 1`. Then `36 / 6 ≡ 36 · 3 = 108 = 6 · 17 + 6 ≡ 6`.

**When it exists.** `a` has an inverse modulo `m` exactly when `gcd(a, m) = 1`. For a prime `p` every `a` from 1 to `p - 1` qualifies. The number 0 never has an inverse, and for a composite `m` the numbers that share a factor with `m` do not either ([[book:PAPS:302|PAPS, modular inverse]]).

**Fermat's little theorem.** If `p` is prime and `p` does not divide `a`, then `a^(p-1) ≡ 1 (mod p)` ([[book:CPH:212|CPH, Fermat's theorem]]). Equivalent form: `a^p ≡ a (mod p)` for every `a`.

**The inverse.** Write `a^(p-1)` as `a · a^(p-2)`, so the theorem reads `a · a^(p-2) ≡ 1`. So `a^(p-2) mod p` is the inverse of `a`. In code: `powMod(a, p - 2, p)`.

**All inverses up to** `n`. One power per number costs about 45 multiplications each for `p ≈ 10⁹`. For `n = 10⁶` numbers that is 45 million, which is fine but wasteful. A linear table does it with two multiplications per entry. Start with `inv[1] = 1`. For `i ≥ 2`, write `p = (p / i) · i + (p mod i)` with integer division, take both sides modulo `p`, and rearrange: `inv[i] = -(p / i) · inv[p mod i] (mod p)`. The index `p mod i` is below `i`, so it is already in the table.

**What fails for a composite modulus.** For `m = 15` the recipe `a^(m-2)` gives wrong answers for most `a`. The next run shows both cases side by side.

{{code: NT-03/fermat.run.md}}

With the prime 17 all 16 values of `a` work. With 15 only `a = 1, 4, 11, 14` give `a · a¹³ ≡ 1`: those are the numbers whose square is 1. Fermat needs a prime. For a composite modulus there is a different recipe, the extended Euclid algorithm, in [[NT-04]].

**Where inverses show up.** Averages and probabilities given as fractions, geometric sums with a division, and every formula with a `/`. They all become a multiplication by `a^(p-2)` once the modulus is a prime.

### A tiny example by hand

Find the inverse of 3 modulo 7.

- `p - 2 = 5`. Compute `3⁵`: `3¹ = 3`, `3² = 9 → 2`, `3³ = 6`, `3⁴ = 18 → 4`, `3⁵ = 12 → 5`.
- So `3⁻¹ = 5`. Check: `3 · 5 = 15 = 2 · 7 + 1`.

Now the linear table modulo 7. `inv[1] = 1`.

- `i = 2`: `p / i = 3`, `p mod i = 1`. `inv[2] = -(3 · inv[1]) = -3 → 4`. Check `2 · 4 = 8 ≡ 1`.
- `i = 3`: `p / i = 2`, `p mod i = 1`. `inv[3] = -(2 · 1) = -2 → 5`. Check `3 · 5 = 15 ≡ 1`.
- `i = 4`: `p / i = 1`, `p mod i = 3`. `inv[4] = -(1 · inv[3]) = -5 → 2`. Check `4 · 2 = 8 ≡ 1`.

The numbers match the table of powers.

Why is the fifth power the right one? By Fermat, `3⁶` leaves the remainder 1. And `3⁶` is `3 · 3⁵`. So `3⁵` is exactly the number that turns 3 into 1.

The power is handy for a single inverse. The table is better when you need all of them, because each line costs one multiplication with an earlier line.

### The precise version

The inverse by Fermat, using the power of the last section:

{{code: NT-03/snippets.cpp region=modinv}}

The linear table of inverses `1..n`:

{{code: NT-03/snippets.cpp region=inv-table}}

The line inside the loop reads `(p - (p / i) * inv[p % i] % p) % p`. The inner `%` reduces the product, the subtraction from `p` makes the negated value positive, and the outer `%` handles the case when the product is 0.

Here is what the saving looks like. The first column counts the multiplications for one Fermat power per number, the second those of the linear table.

{{code: NT-03/inv.run.md}}

For `n = 10⁶` the table needs 2 million multiplications, the powers 45 million. The table also needs `n + 1` integers of memory.

### Why it works

**In one breath.** Multiplying all non-zero residues by `a` only shuffles them, so the product of all of them is unchanged and equals `a^(p-1)` times itself.

**The full argument for Fermat.** Let `p` be prime and `a` not a multiple of `p`.

*Step 1: the numbers `a, 2a, ..., (p-1)a` have different remainders.* Suppose `ia ≡ ja (mod p)` with `1 ≤ i < j ≤ p-1`. Then `p` divides `(j - i)a`. Since `p` is prime, it divides `a` or `j - i`. It does not divide `a` by assumption, and `0 < j - i < p`, a contradiction.

*Step 2: they are not 0 modulo `p`.* A product of non-multiples of a prime is not a multiple.

*Step 3: so the remainders are exactly `1, 2, ..., p-1` in another order.* There are `p - 1` of them, all different and all in `1..p-1`.

*Step 4: multiply them all.* `a · 2a · ... · (p-1)a ≡ 1 · 2 · ... · (p-1) (mod p)`. The left side is `a^(p-1) (p-1)!`. So `a^(p-1) (p-1)! ≡ (p-1)!`. The factorial `(p-1)!` is a product of non-multiples of `p`, and `p` does not divide it, so it can be cancelled: if a prime divides `X · Y` and does not divide `X`, it divides `Y`. This leaves `a^(p-1) ≡ 1`.

**The inverse.** From `a · a^(p-2) = a^(p-1) ≡ 1`, `a^(p-2)` is an inverse. It is unique: if `x` and `y` both satisfy `ax ≡ 1`, then `x ≡ x (a y) = (x a) y ≡ y`.

**The linear table.** Write `p = q i + r` with `q = ⌊p / i⌋` and `r = p mod i`, `0 < r < i` (because `p` is prime and `i < p`). Modulo `p`, `0 ≡ q i + r`, so `q i ≡ -r`. Multiply both sides by `i⁻¹ r⁻¹`: `q r⁻¹ ≡ -i⁻¹`, so `i⁻¹ ≡ -q r⁻¹`. Here `r⁻¹ = inv[r]` is already known since `r < i`.

**Check on the tiny example.** `3⁻¹ = 5` by the power and by the table, and `3 · 5 = 15 ≡ 1`.

### What it costs

One inverse by power: `O(log p)`, about 45 multiplications for `p = 10⁹ + 7`. The table of `n` inverses: `O(n)` time and memory. If you need a single inverse, use the power. If you need all of `1..n`, use the table.

### Example problem E1: the harmonic sum

> **Problem.** You are given a prime `p` and a number `n` with `1 <= n < p`. Print `1/1 + 1/2 + ... + 1/n` modulo `p`, where `1/i` means the inverse of `i` modulo `p`.
>
> Limits: `2 <= p <= 10^9 + 7`, `1 <= n <= 10^6`.
>
> Sample input: `5 3`. Sample output: `1`.

Modulo 5 the inverses of 1, 2, 3 are 1, 3, 2, and `1 + 3 + 2 = 6 ≡ 1`. As a fraction, `1 + 1/2 + 1/3 = 11/6`, and modulo 5 it is `1/1 = 1`.

**Plan.**
1. **Inverse.** For each `i`, compute `i^(p-2) mod p`.
2. **Add.** Sum all of them, reducing each step.
3. **Output.** The sum.

{{code: NT-03/invsum.teach.cpp region=solve}}

The program was compared with a brute-force program that finds each inverse with the extended Euclid algorithm, a method that does not use powers. The 1,000 random inputs use a prime from the list 2, 3, 5, 7, 11, 13, 101, 1009, 99991, 998244353 and 1000000007, and an `n` between 1 and 300 (or less than `p`). The hand-made inputs include `p = 2` with `n = 1`, `p = 3` with `n = 2`, `p = 5` with `n = 4`, `p = 7` with `n = 6`, `p = 10⁹ + 7` with `n = 1` and `n = 2`, `p = 998244353` with `n = 100`, `p = 13` with `n = 12` and `p = 99991` with `n = 1000`.

**Cost.** `O(n log p)`.

**Contest version.** The linear table. The sum of the table entries is the answer, in `O(n)`.

{{code: NT-03/invsum.contest.cpp region=snippet}}

When `n = p - 1`, the inverses are the numbers `1..p-1` in another order, so the sum is `p(p-1)/2`, which is 0 modulo `p` for odd `p`. The brute-force tests with `p = 7, n = 6` and `p = 13, n = 12` print 0.

### Example problem E2: all red

> **Problem.** A bag holds `r` red and `b` blue balls. You draw `k` balls one after another without putting any back. What is the probability that all `k` are red? Print the fraction `a/c` in lowest terms as `a · c⁻¹ mod p`, for a given prime `p`.
>
> Limits: `2 <= p <= 10^9 + 7`, `0 <= k <= r + b < p`, `r + b <= 10^6`.
>
> Sample input: `23` and `3 2 2`. Sample output: `21`.

The probability is `(3/5) · (2/4) = 6/20 = 3/10`. Modulo 23 the inverse of 10 is 7 (since `70 = 3 · 23 + 1`), so the answer is `3 · 7 = 21`.

**Plan.**
1. **Product of fractions.** The probability is `Π_{i=0}^{k-1} (r - i)/(r + b - i)`.
2. **One division.** Multiply all numerators, all denominators, and divide once by the inverse of the denominator product. The denominator is not a multiple of `p` because every factor is at most `r + b < p`.
3. **Zero.** If `k > r`, the factor `r - r = 0` appears and the product is 0, as it should be.

{{code: NT-03/ratio.teach.cpp region=solve}}

A subtlety: for `i > r` the term `r - i` is negative, so the code reduces it with `((r - i) % p + p) % p`. The product is already 0 by then.

The program was compared with a brute-force program that builds the exact fraction in 64-bit integers (the numbers are at most `22^10`), reduces it by the gcd, and inverts the denominator by the extended Euclid algorithm. The 1,000 random inputs use a prime from 23, 29, 31, 101, `998244353`, `10⁹ + 7` and small bags (at most 11 balls of each colour) with `k` at most 10. The hand-made inputs include a single draw of a blue-only bag with `k = 0`, three red balls with `k = 3` (probability 1), three red with `k = 2`, a 5-5 bag with 2 draws, `2/8/3`, `10/10/10`, a bag of 7 red and 6 blue with 7 draws, a one-ball bag, and a request for more reds than exist (`k = 7`, `r = 6`).

**Cost.** `O(k + log p)`.

**Contest version.** Return 0 at once when `k > r`, and reduce each factor once.

{{code: NT-03/ratio.contest.cpp region=snippet}}

### Where the picture breaks

- **A deck of cards loops for every number.** Powers modulo a **composite** number can fall into a shorter or different loop. The theorem needs the prime and a stride that is not a multiple of it.
- **Every number comes home only after exactly** `p - 1` **steps.** It comes home after **some divisor** of `p - 1` steps. For example, modulo 7 the powers of 2 are 2, 4, 1: home after 3 steps, and 3 divides 6. The inverse recipe only needs the common lap of `p - 1` steps.
- **There is no deck for 0.** Multiplying by 0 never leaves 0, and the picture has no way to undo it. In modular terms 0 has no inverse.
- **Laps are free to count.** Computing `a^(p-2)` is not free: it is a fast power with 45 multiplications. The picture hides that cost.

### Mistakes and misconceptions

> [!watch] Using Fermat for a composite modulus
> `a^(m-2)` is only an inverse when `m` is prime. For `m = 15` it fails for 10 of the 14 non-zero residues. Check that the modulus is a prime, or use the extended Euclid algorithm ([[NT-04]]).

> [!watch] Inverting zero
> `0^(p-2) = 0`, which the code happily returns as "the inverse of 0". It has none. The same happens for a multiple of `p`. Make sure the denominator is not 0 modulo `p`.

> [!watch] Dividing by an integer division
> `a / b` in C++ is the integer quotient. A modular division is `a * inverse(b) % p`. Mixing them gives plausible but wrong numbers.

> [!watch] Reducing an exponent wrongly
> The exponent `p - 2` is used as it is. Reducing it modulo `p`, or using `p - 1` instead, gives the wrong number.

> [!watch] A table of inverses for `i ≥ p`
> The linear table needs `i < p` for every entry; otherwise `p mod i` can be 0 and `inv[0]` is nonsense. Use it only for `n < p`.

> [!watch] Computing the inverse again and again
> A loop that calls `inverse(2)` a million times does 45 million multiplications for nothing. Store the value in a constant (`500000004` for 2 modulo `10⁹ + 7`).

> [!watch] Forgetting that the answer is a residue, not a fraction
> The printed `3` may stand for `3/1`, `1/5` or `6/2`: the residue alone does not say which. Use it only as the final output.

### Check yourself

**1. Predict.**
What is the inverse of 4 modulo 11?

<details class="answer">
<summary>Show answer</summary>

`4 · 3 = 12 ≡ 1`, so the inverse is 3. By the recipe: `4⁹ mod 11`. `4² = 16 → 5`, `4⁴ = 25 → 3`, `4⁸ = 9`, `4⁹ = 36 → 3`.

</details>

**2. Find the bug.**
A program computes `a / b % p` for `a = 6`, `b = 4`, `p = 7`, in `long long`. What does it print, and what should it print?

<details class="answer">
<summary>Show answer</summary>

`6 / 4 = 1` in integer division, so it prints 1. The right answer is `6 · 4⁻¹ mod 7`. The inverse of 4 modulo 7 is 2 (`4 · 2 = 8 ≡ 1`), so `6 · 2 = 12 ≡ 5`.

</details>

**3. Another bug.**
A solution inverts the sum `S` of an array modulo `10⁹ + 7`. For one test the true sum is `10⁹ + 7`. What happens?

<details class="answer">
<summary>Show answer</summary>

`S mod p = 0`, and 0 has no inverse. The recipe returns 0 and every later quantity is wrong. Detect a zero denominator and handle it separately, or choose another approach.

</details>

**4. Count by hand.**
Compute `2⁻¹`, `3⁻¹` and `5⁻¹` modulo 13 using any method.

<details class="answer">
<summary>Show answer</summary>

`2 · 7 = 14 ≡ 1` so `2⁻¹ = 7`. `3 · 9 = 27 ≡ 1` so `3⁻¹ = 9`. `5 · 8 = 40 ≡ 1` so `5⁻¹ = 8`.

</details>

**5. Why does it hold?**
For `p = 5` list `a, 2a, 3a, 4a` modulo 5 for `a = 3`. Are they a rearrangement of `1, 2, 3, 4`?

<details class="answer">
<summary>Show answer</summary>

`3, 6 → 1, 9 → 4, 12 → 2`: the list is `3, 1, 4, 2`, which is `1, 2, 3, 4` in another order. This is step 3 of the proof.

</details>

**6. Table or power?**
You need the inverses of every number up to `3 · 10⁶` modulo `998244353`. Which method, and roughly how many multiplications?

<details class="answer">
<summary>Show answer</summary>

The linear table: about `2 · 3 · 10⁶ = 6 · 10⁶` multiplications. One power per number would cost about `45 · 3 · 10⁶ = 1.35 · 10⁸`.

</details>

### Variants and extensions

- **Euler's theorem.** For any modulus `m` and `a` coprime to `m`, `a^φ(m) ≡ 1`. It gives `a^(φ(m)-1)` as an inverse, but needs `φ(m)`, which needs the factorisation of `m` ([[NT-02.03]]).
- **Extended Euclid.** Works for any modulus when `gcd(a, m) = 1`, with no factorisation. It is the standard tool for composite moduli ([[NT-04]]).
- **Wilson's theorem.** `(p - 1)! ≡ -1 (mod p)`. A curiosity that also explains why all residues pair up with their inverses.
- **Square roots of 1.** Only 1 and `-1` satisfy `x² ≡ 1` modulo a prime. Numbers that are their own inverse are exactly these two.
- **Batch inversion.** The inverse of `n` numbers with one power: the next article.

### What to practise next

- **Drill 1:** print the inverses of `1..12` modulo 13 and check the symmetry `inv[inv[i]] = i`.
- **Drill 2:** modulo 1009, list all `a` with `a² ≡ 1` and check there are exactly two.
- **Drill 3:** time the table against one power per number for `n = 10⁶` and compare with the counts above.

### Quick recap

- The inverse of `a` modulo `m` is `a⁻¹` with `a · a⁻¹ ≡ 1`; it exists when `gcd(a, m) = 1`.
- For prime `p` and `a` not divisible by `p`, Fermat gives `a^(p-1) ≡ 1`, so the inverse is `a^(p-2)`, computed by fast power in `O(log p)`.
- Start with `inv[1] = 1`. For `2 ≤ i ≤ n < p` use `inv[i] ≡ -(p / i) · inv[p mod i]` modulo p, where the division is integer division. The smaller index has already been computed.
- Zero has no inverse; check the denominator is not a multiple of `p`.
- Fermat's recipe fails for composite moduli; use extended Euclid there.
- A residue printed for a fraction is `numerator · inverse(denominator)`.

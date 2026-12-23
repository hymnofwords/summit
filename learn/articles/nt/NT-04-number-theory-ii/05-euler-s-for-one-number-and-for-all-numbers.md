---
id: NT-04.05
title: "Euler's phi for one number and for all numbers"
level: L4
hard: false
prereqs: [NT-04.04]
cues: ["totient", "phi(n)", "count numbers coprime to n", "reduced fractions", "Farey sequence length", "coprime pairs", "Euler's totient for all n"]
---

> [!story] The fraction shelf
> A teacher writes every fraction `k/12` for `k` from `1` to `12`, then reduces each one. Some shrink: `6/12` becomes `1/2`. Only four stay over `12`: `1/12`, `5/12`, `7/12`, `11/12`. How many fractions with denominator `n` are already reduced? For `n = 12` it is `4`. For `n = 1000000` you do not want to test them all.
>
> The count is **Euler's totient**, written `phi(n)`: the number of `k` in `1..n` with `gcd(k, n) = 1`. This section computes it from the primes of `n`, and then for every number up to `n` at once.

`phi` turns up wherever numbers coprime to something matter: the number of invertible values modulo `n` in [[NT-04.03]], the exponent rules in [[NT-04.08]], and counts of lattice points visible from the origin.

### The picture: seats and factors

> [!picture] A hall with regular reserved seats
> A hall has seats `1..n`. For each prime `p` of `n`, every `p`-th seat is reserved. A free seat is one reserved by no prime. Because the primes divide `n`, the reserved pattern fits the hall exactly.
>
> | In the hall | In the program |
> |---|---|
> | seats `1..n` | the numbers to test |
> | a prime `p` of `n` | a rule that reserves every `p`-th seat |
> | free seats | numbers coprime to `n` |
> | applying one rule | `result -= result / p` |
> | rules for different primes do not collide unfairly | the product formula |

![Twelve numbered cells. Those sharing a factor with 12 are labelled with that gcd; 1, 5, 7 and 11 are highlighted, so phi of 12 is 4.](img/totient.svg)

### The idea in plain words

**Start with** `n` **numbers and remove a share for each prime.** For a prime `p` dividing `n`, one number in every `p` is a multiple of `p`. Keeping the others multiplies the count by `(1 - 1/p)`. Do this for each distinct prime of `n`. Repeated primes do not count twice, because removing multiples of `2` already removed the multiples of `4`.

**For all numbers up to** `n`**,** build the values along a sieve. Each new number is a smaller number times one prime.

### A tiny example by hand

List the reduced forms of `k/12`.

> [!pause] Before the table: predict
> Which denominators appear, and how many fractions have each? Guess the total.

{{trace: NT-04/phi.trace.md}}

The denominators are exactly the divisors of `12`: `1, 2, 3, 4, 6, 12`, appearing `1, 1, 2, 2, 2, 4` times. Those counts are `phi(1), phi(2), phi(3), phi(4), phi(6), phi(12)`, and they add up to `12`. That is **Gauss's identity**: the sum of `phi(d)` over the divisors `d` of `n` equals `n`.

### The precise version

**Formula.** If `n = p1^e1 * ... * pk^ek`, then `phi(n) = n * (1 - 1/p1) * ... * (1 - 1/pk)`. Equivalently `phi(p^e) = p^e - p^(e-1)`, and `phi(a*b) = phi(a)*phi(b)` when `gcd(a, b) = 1`.

**One number,** by trial division:

{{code: NT-04/phi.teach.cpp region=one}}

**All numbers up to** `n`**,** along the linear sieve:

{{code: NT-04/phi.teach.cpp region=all}}

Rules to remember:

1. **Divide before multiplying.** `result -= result / p` is exact because `p` divides `result` at that moment.
2. `phi(1) = 1`**,** since `gcd(1, 1) = 1`.
3. **In the sieve, two cases:** `p` divides `i` (multiply by `p`) or not (multiply by `p - 1`).
4. **Use** `long long` **for sums** of `phi`, which grow like `0.3 n^2`.

### Why it works

**In one breath.** Counting coprime residues is a product, one factor per prime power, because residues modulo coprime parts combine independently.

**Prime powers.** Among `1..p^e`, the numbers sharing a factor with `p^e` are exactly the multiples of `p`, and there are `p^(e-1)` of them.

**Multiplicativity.** For `gcd(a, b) = 1`, each `k` in `0..ab-1` matches one pair `(k mod a, k mod b)`, by the Chinese remainder theorem. And `gcd(k, ab) = 1` exactly when both `gcd(k, a) = 1` and `gcd(k, b) = 1`. So the number of good `k` is the number of good pairs, `phi(a)*phi(b)`.

**The sieve recurrence.** If `p` does not divide `i`, then `gcd(p, i) = 1` and `phi(p*i) = phi(p)*phi(i) = (p-1)*phi(i)`. If `p` divides `i`, then `p*i` has the same primes as `i`, and the formula `n * product` scales by `p`.

**Gauss's identity.** Each `k` in `1..n` has `d = gcd(k, n)`, and the `k` with that `d` are `d*j` with `gcd(j, n/d) = 1`, so there are `phi(n/d)` of them. Summing over `d` counts each `k` once.

**Check on the tiny example.** `phi(12) = 12 * 1/2 * 2/3 = 4`. ✓

### What it costs

One number: `O(sqrt(n))`. All numbers: `O(n)` with the linear sieve, or `O(n ln ln n)` with the multiples sieve, which is shorter to write. For `n = 10^7` both run in well under a second.

### Example problem E1: the reduced fractions

> **Problem.** How many reduced fractions `k/m` with `0 < k <= m` and `m <= n` are there? Also print `phi(n)`.
>
> Limits: `1 ≤ n ≤ 10^7`.
>
> Example: `n = 12` gives `phi = 4` and sum `46`, the length of the Farey list up to order 12 without the zero.

**Plan.** The count is `phi(1) + ... + phi(n)`. Sieve once, add.

**Testing.** The program was compared with a brute force that applies `gcd` to every pair, for `n` up to `250`.

**Contest version,** the short multiples sieve:

{{code: NT-04/phi.contest.cpp region=snippet}}

**How it works.** `phi[v]` starts as `v`. A number still equal to itself when reached is prime, since no smaller prime has touched it. Each prime `p` removes a `1/p` share from all its multiples.

**Cost.** `O(n ln ln n)` time and `O(n)` memory.

### Worked example: without fractions

For 60, with the primes 2, 3 and 5, start with 60 and take away the share of each prime: `60 - 30 = 30`, then `30 - 10 = 20`, then `20 - 4 = 16`. So `phi(60) = 16`. Each step is `r -= r / p`, and the division always comes out even. If you multiplied by `p - 1` first, the number could overflow for large `n`.

### Where the picture breaks

> [!picture] Where the hall stops helping
> The hall is finite and the rules are independent. Some counts are not.
>
> | The picture says | What to remember |
> |---|---|
> | seats are `1..n` for the same `n` whose primes you use | counting numbers coprime to `n` in another range `1..m` needs inclusion and exclusion over the primes of `n` |
> | reserved rules never interfere | they interfere for non-primes; only distinct primes give a clean product |
> | the answer depends on the primes only | two numbers with the same primes have the same ratio `phi(n)/n`, not the same `phi` |
> | factorise first | for `n` near `10^18`, trial division is too slow; Pollard's rho is needed |

### Mistakes and misconceptions

> [!watch] Removing a repeated prime twice
> Looping `result -= result/p` once per factor instead of once per distinct prime gives `phi(8) = 8 -> 4 -> 2 -> 1`. The right value is `4`.

> [!watch] Forgetting the large prime
> After trial division up to `sqrt(n)`, a leftover `n > 1` is a prime. Skipping it gives `phi(14) = 7` instead of `6`.

> [!watch] Multiplying n by (p-1) before dividing
> `n * (p-1) / p` can overflow `long long` near `10^18`. The form `result - result/p` never does.

> [!watch] Claiming phi is completely multiplicative
> `phi(4) = 2`, but `phi(2)*phi(2) = 1`. The product rule needs coprime parts.

> [!watch] Summing in int
> The sum of `phi` up to `10^5` is about `3 x 10^9`, past `2^31`.

> [!watch] Mixing up the two cases in the sieve
> If `p` already divides `i`, then `phi(p · i) = p · phi(i)`; if not, the factor is `p - 1`. With the cases swapped, `phi(4)` becomes `1 · phi(2) = 1` instead of 2. Test with 4 and 6: the values are 2 and 2.

> [!watch] Taking `phi` as the count of numbers below `n` for `n = 1`
> `phi(1)` is 1, because the count includes 1 itself, and `gcd(1, 1) = 1`. If your table starts with `phi[1] = 0`, the sum over the divisors of 12 gives 11 instead of 12. Set it by hand before the loop.

### Check yourself

**1. Predict.** `phi(36)` and `phi(100)`?

<details class="answer">
<summary>Use the product formula</summary>

`36 = 2^2 3^2`: `36 * 1/2 * 2/3 = 12`. `100 = 2^2 5^2`: `100 * 1/2 * 4/5 = 40`.

</details>

**2. True or false.** `phi(n)` is even for every `n >= 3`.

<details class="answer">
<summary>Pair k with n - k</summary>

True. `gcd(k, n) = gcd(n-k, n)`, so coprime numbers come in pairs, and `k = n-k` would mean `k = n/2`, which shares a factor when `n > 2`.

</details>

**3. Find the bug.** A sieve sets `phi[p*i] = phi[i] * (p-1)` in both branches.

<details class="answer">
<summary>Compute phi(4)</summary>

It gives `phi(4) = 1`, but the correct value is `2`. When `p` divides `i`, multiply by `p`.

</details>

**4. What changes if...** you want the number of ordered pairs `(a, b)` with `1 <= a, b <= n` and `gcd(a, b) = 1`?

<details class="answer">
<summary>Split by which is bigger</summary>

Pairs with `a < b` number `phi(b)` for each `b`, and by symmetry also those with `a > b`, and one pair `(1,1)`. The total is `2 * (phi(1) + ... + phi(n)) - 1`.

</details>

**5. Compute by hand.** Check Gauss's identity for `n = 10`.

<details class="answer">
<summary>Divisors 1, 2, 5, 10</summary>

`phi(1)+phi(2)+phi(5)+phi(10) = 1+1+4+4 = 10`.

</details>

**6. Explain it back.** Why does a repeated prime not remove twice?

<details class="answer">
<summary>Which seats are multiples of p^2?</summary>

Multiples of `p^2` are already multiples of `p`, so they were removed once.

</details>

### Worked example: building phi along the sieve

Follow the two cases for small numbers. `phi(2) = 1`. At `i = 2` the prime `p = 2` divides `i`, so `phi(4) = phi(2) x 2 = 2`. At `i = 3`, `p = 2` does not divide `i`, so `phi(6) = phi(3) x 1 = 2`; then `p = 3` divides `i`, so `phi(9) = phi(3) x 3 = 6`. At `i = 6`, `p = 2` divides `i`, so `phi(12) = phi(6) x 2 = 4`, which matches the formula.

### Fermat, Euler and Wilson in one place

Three theorems live close together. Fermat says `a^(p-1) = 1 (mod p)` when `p` does not divide `a`. Euler widens it to `a^phi(m) = 1 (mod m)` when `gcd(a, m) = 1`. The proof is short. Multiply every coprime residue by `a`; the results are again coprime and all different, so they are the same set in another order. Their products are equal, so `a^phi(m) x P = P`, and `P` has an inverse, leaving `a^phi(m) = 1`.

Wilson's theorem says `(n-1)! = -1 (mod n)` exactly when `n` is prime. Pair each number with its inverse modulo `p`; only `1` and `p-1` are their own partner, so the product is `p-1`. It is a fine proof and a poor primality test, because computing a factorial costs `n` steps.

Euler's theorem also gives the inverse for any coprime `a`: `a^(phi(m) - 1)`. Computing `phi(m)` needs the factorisation of `m`, while extended Euclid does not, so prefer Euclid unless `phi` is already known.

### How big is phi?

For a prime, `phi(p) = p - 1`, almost all. For a number with many small primes it is much smaller: `phi(30) = 8`. On average over many `n`, the fraction of coprime pairs tends to `6 / pi^2`, about `0.61`. So the sum `phi(1) + ... + phi(n)` is about `0.30 n^2`, which tells you to use `long long` early.

### Change one thing

Ask for `phi` of every number up to `n` with only the trial-division function. Predict the cost: `n * sqrt(n)`, about `3 x 10^10` for `n = 10^7`, too slow. The sieve does the same in `10^7` steps.

### Variants and extensions

- **Euler's theorem.** `a^phi(m) = 1 (mod m)` when `gcd(a, m) = 1`; see [[NT-04.08]].
- **Coprime numbers in** `1..m` for a fixed `n`: inclusion and exclusion over the primes of `n`.
- **Sum of** `gcd(i, n)` uses `phi`, in the next section.
- **Primitive roots.** Exist for `p^k`, and there are `phi(phi(p))` of them modulo `p`.

### What to practise next

- Compute `phi(1..30)` by hand and check Gauss's identity for `30`.
- Write both sieves and compare them up to `10^6`.
- Continue with multiplicative functions.

### Quick recap

- `phi(n) = n * product(1 - 1/p)` over distinct primes.
- One number: trial division; all numbers: sieve.
- Sieve: multiply by `p` if `p | i`, else by `p - 1`.
- Sum of `phi(d)` over `d | n` equals `n`.

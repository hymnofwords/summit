---
id: NT-05.03
title: "Multiplicative functions by sieve"
level: L5
hard: false
prereqs: [NT-05.02]
cues: ["multiplicative function", "linear sieve", "Euler totient for all n", "Mobius values up to 10^7", "number of divisors for every number", "sum over 1 to N of phi", "smallest prime factor sieve"]
---

> [!story] The catalogue of a million numbers
> A librarian must write three facts on a card for every number from 1 to ten million: how many smaller numbers share no factor with it, how many divisors it has, and a sign that records its prime structure.
>
> Factorising each number separately takes far too long. But the card for 360 can be built from the cards for 8, 9 and 5, because those share no prime.

A function `f` on positive integers is **multiplicative** when `f(1) = 1` and `f(a b) = f(a) f(b)` whenever `gcd(a, b) = 1`. Such a function is fixed by its values on prime powers, and a sieve can fill it for all `n` up to `N` in linear time.

### The picture: assembling from coloured blocks

> [!picture] Each number is built from prime-power blocks
> `360 = 8 x 9 x 5`. The blocks have different colours. The card of the assembled number is the product of the cards of its blocks.
>
> | In the block box | In the sieve |
> |---|---|
> | one colour of block | one prime |
> | the height of a stack | the exponent |
> | joining different colours | multiply values |
> | adding to the same colour | a special rule |
> | smallest colour on top | smallest prime factor |

![Numbers from 2 to 12: primes highlighted, composites shown as smallest prime times the rest.](img/sieve.svg)

### The idea in plain words

**Visit each composite exactly once,** as `v = p * i` where `p` is its smallest prime. Then:

- if `p` does not divide `i`, the parts are coprime, so `f(v) = f(p) f(i)`;
- if `p` divides `i`, use the rule for raising an exponent.

That is the **linear sieve**: each composite is produced once, so the work is proportional to `N`.

### A tiny example by hand

> [!pause] Before the table: predict
> What is `phi(12)`? What is `mu(12)`?

{{trace: NT-05/sieve.trace.md}}

`phi(n)` counts the numbers from 1 to `n` that are coprime to `n`. `mu(n)` is `0` when a square divides `n`, and otherwise `+1` or `-1` by the parity of the number of primes. `d(n)` counts divisors. For `12 = 4 * 3`: `phi = 2 * 2 = 4`, `mu = 0`, `d = 3 * 2 = 6`.

### The precise version

| function | at a prime | `p` does not divide `i` | `p` divides `i` |
|:---|:---:|:---|:---|
| `phi` | `p - 1` | `phi(i) (p - 1)` | `phi(i) p` |
| `mu` | `-1` | `-mu(i)` | `0` |
| `d` | `2` | `d(i) * 2` | `d(i) / (e+1) * (e+2)` |

Here `e` is the exponent of `p` in `i`, which the sieve stores.

{{code: NT-05/sieve.teach.cpp region=solve}}

Rules to remember:

1. `f(1) = 1` for all three.
2. **Stop the prime loop at the smallest prime of** `i`**.**
3. **Guard** `p * i` **against overflow** before indexing.
4. **Store whatever the repeated-prime rule needs,** such as the exponent.

### Why it works

**In one breath.** Every composite has one smallest prime, so the loop creates it once, and the coprime test chooses the correct rule.

**Proof.** For composite `v`, let `p` be its smallest prime and `i = v / p`. Then every prime of `i` is at least `p`, so `p <= low[i]`, and the loop for `i` reaches `p` and sets `v`. No other pair works, since a different factorisation would not use the smallest prime. So each composite is assigned exactly once, and primes are detected because nothing assigned them. For the rules: if `p` does not divide `i`, then `gcd(p, i) = 1` and multiplicativity applies. If it does, `v` and `i` have the same primes, and only the exponent of `p` grows. The formulas `phi(p^a m) = p^(a-1) (p-1) phi(m)` and `d(p^a m) = (a+1) d(m)` give the two updates.

**Check on the tiny example.** `12 = 2 * 6`, and `2` divides `6`: `phi = phi(6) * 2 = 4`. ✓

### What it costs

`O(N)` time and memory. For `N = 10^7` the arrays take about 200 MB when all five are kept, so drop what you do not need. The simpler sieve that loops over multiples costs `O(N log log N)` and is often just as fast in practice.

| `N` | linear sieve time |
|:---|:---|
| `10^6` | milliseconds |
| `10^7` | tenths of a second |
| `10^8` | a few seconds and a lot of memory |

### Example problem E1: the librarian

> **Problem.** Print `phi(i)`, `mu(i)` and `d(i)` for every `i` from 1 to `n`.
>
> Limits: `1 ≤ n ≤ 10^6`.
>
> Example: the line for `i = 12` is `4 0 6`.

**Plan.** One sieve, three arrays.

**Testing.** The program was compared with direct gcd counting and trial division for `n` up to 300.

**Contest version.**

{{code: NT-05/sieve.contest.cpp region=snippet}}

### The multiple-loop alternative

For `phi`, start with `phi[x] = x`; for each prime `p`, loop over multiples and do `phi[x] -= phi[x] / p`. For divisor counts, loop `d` from 1 to `N` and increment every multiple of `d`. Both are `O(N log N)` or better and very short.

### Useful identities

- `sum of phi(d)` over divisors `d` of `n` equals `n`. For `12`: `1+1+2+2+2+4 = 12`.
- `sum of mu(d)` over divisors `d` of `n` is `1` when `n = 1`, else `0`. That is the engine of [[NT-05.04]].
- The sum of numbers below `n` coprime to `n` is `n phi(n) / 2` for `n > 1`. For `n = 12`: `1 + 5 + 7 + 11 = 24 = 12 * 4 / 2`.

These are good checks on your arrays.

### Worked example: sum of gcds

`S(n) = sum of gcd(i, n)` over `i = 1 .. n`. Group by the value `g = gcd`: the count of `i` with `gcd(i,n) = g` is `phi(n/g)`, so `S(n) = sum over g dividing n of g * phi(n/g)`. For `n = 6`: `1*phi(6) + 2*phi(3) + 3*phi(2) + 6*phi(1) = 2 + 4 + 3 + 6 = 15`. Directly: `1+2+3+2+1+6 = 15`. ✓

With all values of `phi` sieved, computing `S(n)` for every `n` is a loop over multiples.

### Worked example: the sum of divisors in the same sieve

`s(n)` is the sum of all divisors of `n`. For a prime power it is `1 + p + p² + … + p^e`, and for coprime parts you multiply. To update it, the sieve needs to know that sum for the smallest prime. Call it `low(n)`.

- A new prime `p`: `low = 1 + p`, `s = 1 + p`.
- `v = p · i` with `p` not dividing `i`: `low(v) = 1 + p`, `s(v) = s(i) · (1 + p)`.
- `v = p · i` with `p` dividing `i`: `low(v) = low(i) · p + 1`, `s(v) = s(i) / low(i) · low(v)`.

Follow 72 through the sieve. It is reached as `2 · 36`, 36 as `2 · 18`, 18 as `2 · 9`, 9 as `3 · 3`.

| number | how | `low` | `s` |
|:---:|:---|:---:|:---:|
| 3 | prime | 4 | 4 |
| 9 | 3 divides 3 | `4·3 + 1 = 13` | `4 / 4 · 13 = 13` |
| 18 | 2 is new | 3 | `13 · 3 = 39` |
| 36 | 2 divides 18 | `3·2 + 1 = 7` | `39 / 3 · 7 = 91` |
| 72 | 2 divides 36 | `7·2 + 1 = 15` | `91 / 7 · 15 = 195` |

Check: `72 = 8 · 9`, so `(1 + 2 + 4 + 8)(1 + 3 + 9) = 15 · 13 = 195`. ✓

### Find your own multiplicative function

Many counting questions are multiplicative without saying so. How many ordered pairs `(a, b)` have the least common multiple `n`? Look at one prime with exponent `e`. The larger of the two exponents must be `e`. There are `(e + 1)²` pairs of exponents up to `e`, and `e²` in which both stay below. That leaves `2e + 1`. The primes do not disturb each other, so you multiply.

For `12 = 2² · 3`: `5 · 3 = 15` pairs. For 6: `3 · 3 = 9`. In the sieve you need only the exponent of the smallest prime.

The recipe: **ask the question for one prime power, count, and check that different primes are independent.**

### Combining two functions

For two functions `f` and `g`, the **Dirichlet product** is `h(n) = sum of f(d) · g(n/d)` over all divisors `d`. If `f` and `g` are multiplicative, so is `h`. That explains the identities above in one go:

- The number of divisors is `1 * 1`.
- The sum of divisors is `1 * id`, where `id(n) = n`.
- `phi * 1 = id`: for 12 that is `1 + 1 + 2 + 2 + 2 + 4 = 12`. ✓

All products up to `N` cost `N log N` steps, with the same loops over multiples as before.

There is a generating function behind it too. Write `F(s) = f(1)/1^s + f(2)/2^s + f(3)/3^s + …`, a **Dirichlet series**. Multiply two of them: the terms `d^s` and `e^s` meet at `(d·e)^s`. So numbers are collected by their product, where power series collect them by their sum. For the function that is always 1 this series is the famous zeta function. The identity `mu * 1 = [n = 1]` says that `mu` belongs to its reciprocal.

### Where the picture breaks

> [!picture] Where blocks stop multiplying
> Multiplicativity is a property, not a law of all functions.
>
> | The picture says | What to remember |
> |---|---|
> | different colours multiply | the sum of prime factors adds instead; adapt the rule |
> | a card per number | for `N = 10^12`, sieving is impossible; factorise the few numbers needed |
> | the same colour has a rule | some functions need the full prime power stored |
> | the box fits in memory | at `10^8`, use segmented sieves or bitsets |

### Mistakes and misconceptions

> [!watch] Multiplying values of parts that share a prime
> `phi(4) = 2`, but `phi(2) · phi(2) = 1`. Multiplicative means `f(ab) = f(a) · f(b)` for **coprime** `a` and `b` only. For `p · i` with `p` dividing `i`, use the separate rule, here `phi(p · i) = p · phi(i)`.

> [!watch] Forgetting the `break`
> Without it, 12 is produced as `2 · 6` and again as `3 · 4`. The work is no longer proportional to `N`, and any rule that relies on "`p` is the smallest prime" is applied to a wrong one. Stop as soon as `p` divides `i`.

> [!watch] Overflow of `p · i`
> The next prime is less than twice the last one, so the first product beyond the limit is still below `2N`. In `int` that is safe up to about `N = 10^9`. For larger bounds, or `i · i` in other sieves, use `long long`.

> [!watch] Giving squares the value -1
> `mu(4)` has one distinct prime, which tempts you to -1. The definition says 0 as soon as a prime repeats. With -1, the coprime pairs up to 4 come out as 10 instead of 11. In the sieve: `mu[p * i] = 0` if `p` divides `i`.

> [!watch] Adding 1 to the number of divisors
> From 6 to 12 a second 2 appears. `d(6) + 1 = 5`, but 12 has the six divisors 1, 2, 3, 4, 6, 12. The factor for the prime 2 changes from 2 to 3, so scale: `4 / 2 · 3 = 6`. Keep the exponent of the smallest prime in a second array.

> [!watch] Writing before testing the bound
> `composite[p * i] = true` in front of `if (p * i > n) break;` writes past the end of the array. Often nothing happens at home, and the judge reports a runtime error. Test first.

> [!watch] Leaving `f(1)` at 0
> The loop starts at 2, so `phi[1]` and `mu[1]` keep the initial 0. The number of coprime pairs then misses the whole term for `d = 1` and becomes negative. Set `phi[1] = mu[1] = d[1] = 1` before the loop.

### Check yourself

**1. Predict.** `phi(9)`?

<details class="answer">
<summary>Remove multiples of 3</summary>

`6`: of the numbers 1 to 9, the multiples of 3 are excluded, and 6 remain. With the rule: `phi(9) = 3 · phi(3)`.

</details>

**2. True or false.** `mu(30) = -1`.

<details class="answer">
<summary>Three primes</summary>

True. `30 = 2 · 3 · 5` has three different primes and no square, and an odd number of primes gives -1.

</details>

**3. Find the bug.** `divisors[v] = divisors[i] + 1` when `p` divides `i`.

<details class="answer">
<summary>Factor, not term</summary>

The number of divisors is a product of `e + 1` over all primes. If `p` already occurs `e` times, the factor grows from `e + 1` to `e + 2`: multiply by `(e+2)/(e+1)`. Adding 1 is right only for prime powers.

</details>

**4. What changes if...** you need the sum of divisors?

<details class="answer">
<summary>Store the prime power sum</summary>

Keep `1 + p + ... + p^e` for the smallest prime and update it.

</details>

**5. Compute by hand.** `d(36)`.

<details class="answer">
<summary>2^2 3^2</summary>

`9`. With `36 = 2² · 3²` there are three choices for each exponent.

</details>

**6. Explain it back.** Why is each composite produced once?

<details class="answer">
<summary>Smallest prime</summary>

Only one pair `(p, i)` has `p` as the smallest prime.

</details>

### Worked example: the linear sieve on 2 to 10

Follow the loop. `i = 2`: unassigned, so prime; `low = 2`. Set `4 = 2 * 2` (repeated prime). `i = 3`: prime; set `6 = 2 * 3` (new prime, since `low[3] = 3`), and `9 = 3 * 3` (repeated). `i = 4`: composite with `low = 2`; set `8 = 2 * 4` and then stop, because the next prime `3` exceeds `low[4]`. So `12` is **not** set from `4`; it will be set from `i = 6` with `p = 2`. `i = 5`: prime; set `10 = 2 * 5`.

That stopping rule is the whole point: `12 = 2 * 6 = 3 * 4`, and only the version with the smallest prime `2` is used.

### From values to sums

Often you want `sum of phi(i)` for `i <= n` for every `n`: one prefix loop after the sieve. The number of fractions in lowest terms in `(0, 1]` with denominator at most `n` is exactly that sum. For `n = 4`: `1 + 1 + 2 + 2 = 6`, the fractions `1/1, 1/2, 1/3, 2/3, 1/4, 3/4`.

### Memory choices

`vector<int>` costs 4 bytes per entry. `mu` fits in one byte, and the smallest prime factor of a number up to `10^7` fits in an `int`. If only primality is needed, a bitset is eight times smaller than `vector<char>`.

### Change one thing

The function is `f(n) = n / (largest square dividing n)`. Predict. It is multiplicative: at a prime power the value is `p` for odd exponents and `1` for even ones, so the repeated rule divides or multiplies by `p`.

### Variants and extensions

- **A window far up.** Sieve only the primes up to `√R` and divide them out of the numbers in the window ([[NT-07.01]]).
- **Joining two functions.** `h(n) = Σ f(d)·g(n/d)` can be computed for all `n ≤ N` in `N log N` steps ([[NT-06.04]]).
- **Sums far beyond the sieve.** Some prefix sums up to `10¹¹` need only about `N^(2/3)` steps ([[NT-07.05]]).
- **Smallest prime factors.** The same sieve stores them, and then every number can be factorised in a few steps ([[NT-02.02]]).

### What to practise next

- Extend the table to 20 by hand.
- Add a sum-of-divisors array.
- Continue with the Möbius function.

### Quick recap

- Multiplicative: fixed by prime powers.
- Linear sieve visits each composite once.
- Two rules: new prime or repeated prime.
- `O(N)`.


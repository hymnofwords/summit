## The 60-second version

**Number theory II is one habit: replace a huge or awkward object by a small one that keeps the answer.** A gcd with its two coefficients, a list of prime powers, a run of equal quotients, an exponent reduced by Euler's theorem.

- **Extended Euclid.** `a*x + b*y = gcd(a, b)` is always solvable; rebuild `x, y` while returning from Euclid ([[NT-04.01]]).
- **Equations.** `a*x + b*y = c` has solutions only when the gcd divides `c`; they step by `(b/g, -a/g)`, so counting is one division ([[NT-04.02]]).
- **Composite moduli.** An inverse exists only when `gcd(a, m) = 1`. Otherwise divide `a`, `b` and `m` by the gcd ([[NT-04.03]]).
- **Linear sieve.** Each composite is written once, as its smallest prime times a smaller number ([[NT-04.04]]).
- **Totient.** `phi(n) = n * product(1 - 1/p)`; a sieve gives every value up to `n` ([[NT-04.05]]).
- **Multiplicative functions.** Solve for prime powers and multiply ([[NT-04.06]]).
- **Equal quotients.** `floor(n / i)` takes about `2 sqrt(n)` values; a block starting at `l` ends at `n / (n / l)` ([[NT-04.07]]).
- **Towers.** Reduce exponents modulo `phi(m)` and keep one extra `phi(m)` when the exponent is large ([[NT-04.08]]).

## Use this when

**Two step sizes must add up to a target**, or two repeating events must meet ([[NT-04.01]], [[NT-04.02]]).

**You must divide under a modulus that is not prime** ([[NT-04.03]]).

**You need the primes, smallest factors or a function for every number up to about** `10^7` ([[NT-04.04]], [[NT-04.05]]).

**The statement says "coprime", "reduced fraction" or "visible point"** ([[NT-04.05]]).

**A sum runs over the divisors of** `n`**, or over all** `k <= n` **through** `gcd(k, n)` ([[NT-04.06]]).

**A sum contains** `floor(n / i)` **and** `n` **is too large for a loop** ([[NT-04.07]]).

**An exponent is itself a power or a factorial** ([[NT-04.08]]).

**Not this article:**
- Plain gcd, primality by trial division, the basic sieve and modular powers: the earlier number theory articles.
- Combining several congruences, the Chinese remainder theorem, and binomial coefficients under a composite modulus: later articles.
- Primality and factorisation of numbers near `10^18`: later articles.
- Mobius inversion in depth and prefix sums of multiplicative functions for huge `n`: later articles.

## When you're stuck on a problem like this

Walk down these questions in order. Stop at the first one that gives you something to do.

1. **Can you write the condition as an equation in whole numbers?** Two unknowns and linear means Diophantine ([[NT-04.02]]).
2. **Is there a gcd that must divide something?** Test it first; it settles the impossible cases ([[NT-04.01]]).
3. **Is there a division under a modulus?** Check `gcd(a, m)` before inverting ([[NT-04.03]]).
4. **How many numbers need information?** One number: trial division. All numbers up to `n`: a sieve ([[NT-04.04]]).
5. **Does the function split across coprime parts?** Test `f(6) = f(2) f(3)` on a brute force, then solve prime powers ([[NT-04.06]]).
6. **Is the sum over** `i` **with a quotient inside?** Group equal quotients ([[NT-04.07]]).
7. **Is the exponent enormous?** Reduce by `phi(m)`, remembering whether it was large ([[NT-04.08]]).
8. **Does a brute force on tiny inputs agree?** If not, print both and compare term by term.

## Cheat card

**Write it like this.**

| You want | You write |
|---|---|
| Coefficients | base `b == 0`: `x = 1, y = 0`; back: `x = y1, y = x1 - a / b * y1` |
| Inverse | run Euclid on `(a, m)`; need gcd 1; `(x % m + m) % m` |
| Solve `ax = b (mod m)` | `g = gcd(a, m)`; need `g` divides `b`; solve with `m / g`; `g` answers |
| Count `ax + by = c` | smallest `x0`; `y = (c - a*x0) / b`; `y / (a/g) + 1` |
| Linear sieve | stop inner loop when `p > spf[i]` or `p > n / i` |
| Totient | `res -= res / p` once per distinct prime |
| Sieve totient | `p` divides `i`: `phi[i] * p`, else `phi[i] * (p - 1)` |
| Gcd sum on `p^k` | `(k+1) p^k - k p^(k-1)` |
| Blocks | `q = n / l; r = n / q; l = r + 1` |
| Capped value | `v < m ? v : v % m + m` |

**Numbers to remember.** Extended Euclid needs under 100 steps for 64-bit inputs. A linear sieve up to `10^7` is quick and needs about 40 MB for an `int` table. There are 664,579 primes below `10^7`. The sum of `phi` up to `n` is about `0.30 n^2`. A block sum for `n = 10^12` takes about two million steps.

**The three most common bugs.** Multiplying two numbers near the modulus in 64 bits when the modulus passes `3 * 10^9`. Forgetting the case where the gcd does not divide the target. Reducing an exponent modulo `phi(m)` without adding `phi(m)` back.

### Practice assignment · Six problems

Six tasks, each reading standard input and printing the answer. Task 01 is open; tasks 02 to 06 are folded, one fold each.

**Run your code locally.** Open `learn/work/NT-04/Practice`, write your solution in `01.cpp` (through `06.cpp`), and run `node check.mjs 01` from that folder.

#### 01 · Fewest parcels

Parcels hold either `a` or `b` items, and you must ship exactly `c` items (`1 ≤ a, b ≤ 10^9`, `0 ≤ c ≤ 10^18`). Print the fewest parcels, or `-1` if it cannot be done.

The only line holds `a b c`.

**Sample input**

```input
3 5 31

```

**Sample output**

```output
7
```

<details class="spoiler">
<summary>Hint for 01</summary>

All solutions of `a*x + b*y = c` with `x, y >= 0` lie on one segment, and the total `x + y` changes by the same amount at every step. So the smallest total is at one of the two ends.

</details>

<details class="spoiler">
<summary>More test cases for 01</summary>

**Test 1** — Not divisible by the gcd

```input
6 10 7

```

```output
-1
```

**Test 2** — A mix of both sizes

```input
7 3 100

```

```output
16
```

**Test 3** — Large sizes, very large total

```input
1000000000 999999999 1000000000000000000

```

```output
1000000000
```

**Test 4** — Two large coprime sizes

```input
999999937 999999929 999999999999999999

```

```output
1000000071
```

**Test 5** — Nothing to ship

```input
4 4 0

```

```output
0
```

</details>

<details class="spoiler">
<summary>Task 02 · Two lighthouses</summary>

#### 02 · Two lighthouses

One lighthouse flashes at times `a, a + p, a + 2p, ...` and another at `b, b + q, b + 2q, ...` (`0 ≤ a, b ≤ 10^9`, `1 ≤ p, q ≤ 10^9`). Print the first time both flash together, or `-1` if they never do.

The only line holds `a p b q`.

**Sample input**

```input
1 4 3 6

```

**Sample output**

```output
9
```

<details class="spoiler">
<summary>Hint for 02</summary>

You need `a + k*p = b (mod q)`, a linear congruence in `k`. The smallest `k` gives a time that is late enough for the first lighthouse. It may still be before `b`: move forward by whole periods of length `lcm(p, q)`.

</details>

<details class="spoiler">
<summary>More test cases for 02</summary>

**Test 1**

```input
2 6 5 9

```

```output
14
```

**Test 2** — The second starts first

```input
10 3 0 5

```

```output
10
```

**Test 3** — The first starts much later

```input
10 3 1 5

```

```output
16
```

**Test 4** — Large coprime periods

```input
0 4 110 6

```

```output
116
```

**Test 5** — Neighbouring periods

```input
5 999999937 17 999999929

```

```output
499999934500002147
```

**Test 6** — A shared factor and a late start

```input
3 1000000000 3 999999999

```

```output
3
```

</details>

</details>

<details class="spoiler">
<summary>Task 03 · Posts in view</summary>

#### 03 · Posts in view

A post stands at every point `(x, y)` with `1 ≤ x, y ≤ n`. A post is visible from `(0, 0)` if no other post lies on the segment from the origin to it. Answer `q` questions (`1 ≤ q ≤ 100000`, `1 ≤ n ≤ 10^7`), each asking for the number of visible posts.

The first line holds `q`. The second holds the `q` values of `n`.

**Sample input**

```input
3
1 2 5

```

**Sample output**

```output
1
3
19
```

<details class="spoiler">
<summary>Hint for 03</summary>

The post `(x, y)` is visible exactly when `gcd(x, y) = 1`. Count pairs with `x < y` using the totient, double them, and handle the diagonal. Sieve once up to the largest `n` and keep prefix sums.

</details>

<details class="spoiler">
<summary>More test cases for 03</summary>

**Test 1** — A four by four field

```input
1
4

```

```output
11
```

**Test 2** — Two sizes

```input
2
10 100

```

```output
63
6087
```

**Test 3** — One post

```input
1
1

```

```output
1
```

**Test 4** — Largest sizes

```input
2
10000000 9999999

```

```output
60792712854483
60792704854483
```

</details>

</details>

<details class="spoiler">
<summary>Task 04 · A slice of the ledger</summary>

#### 04 · A slice of the ledger

Print the sum of `floor(n / i)` for all `i` from `L` to `R` (`1 ≤ n ≤ 10^12`, `1 ≤ L ≤ R ≤ 10^12`).

The only line holds `n L R`.

**Sample input**

```input
10 1 10

```

**Sample output**

```output
27
```

<details class="spoiler">
<summary>Hint for 04</summary>

Run the block loop from `L` instead of from 1. A block starting at any `l` still ends at `n / (n / l)`. Clamp the end to `R`, and stop at `n`, since later terms are zero.

</details>

<details class="spoiler">
<summary>More test cases for 04</summary>

**Test 1** — A short slice

```input
20 3 9

```

```output
24
```

**Test 2** — The slice runs past `n`

```input
100 50 1000

```

```output
52
```

**Test 3** — Every term is zero

```input
7 8 20

```

```output
0
```

**Test 4** — The whole sum for `n = 10^12`

```input
1000000000000 1 1000000000000

```

```output
27785452449086
```

**Test 5** — A large slice

```input
1000000000000 12345 7000000

```

```output
6340451388006
```

</details>

</details>

<details class="spoiler">
<summary>Task 05 · Unit fraction pairs</summary>

#### 05 · Unit fraction pairs

Print the number of ordered pairs of positive integers `(x, y)` with `1/x + 1/y = 1/n` (`1 ≤ n ≤ 10^12`).

The only line holds `n`.

**Sample input**

```input
4

```

**Sample output**

```output
5
```

<details class="spoiler">
<summary>Hint for 05</summary>

Clear the fractions and rearrange until a product of two brackets equals `n^2`. Then count divisors of `n^2` from the factorisation of `n`.

</details>

<details class="spoiler">
<summary>More test cases for 05</summary>

**Test 1**

```input
12

```

```output
15
```

**Test 2** — The smallest input

```input
1

```

```output
1
```

**Test 3** — A prime

```input
97

```

```output
3
```

**Test 4** — Many small primes

```input
720720

```

```output
3645
```

**Test 5** — A large prime

```input
999999999989

```

```output
3
```

</details>

</details>

<details class="spoiler">
<summary>Task 06 · Factorial lamps</summary>

#### 06 · Factorial lamps

Print `a` to the power `n!`, modulo `m` (`1 ≤ a ≤ 10^9`, `1 ≤ n ≤ 10^18`, `1 ≤ m ≤ 10^9`).

The only line holds `a n m`.

**Sample input**

```input
2 3 100

```

**Sample output**

```output
64
```

<details class="spoiler">
<summary>Hint for 06</summary>

Compute `n!` as a capped value for the modulus `phi(m)`: exact while it is below `phi(m)`, otherwise the remainder plus `phi(m)`. Once the factorial is large and divisible by `phi(m)`, further factors change nothing, so you may stop. Then raise `a` to that exponent, modulo `m`.

</details>

<details class="spoiler">
<summary>More test cases for 06</summary>

**Test 1** — A composite modulus

```input
2 10 15

```

```output
1
```

**Test 2** — `1!` as exponent

```input
2 1 2

```

```output
0
```

**Test 3** — Modulus one

```input
5 6 1

```

```output
0
```

**Test 4** — A power-of-two modulus

```input
2 100 1024

```

```output
0
```

**Test 5** — A huge factorial

```input
7 1000000000000000000 9999991

```

```output
1
```

**Test 6**

```input
3 4 1000

```

```output
481
```

**Test 7** — A shared factor

```input
6 5 12

```

```output
0
```

</details>

</details>

### Where to return if you get stuck

- Task 01: the segment of solutions in [[NT-04.02]].
- Task 02: congruences with a shared factor in [[NT-04.03]].
- Task 03: the totient sieve in [[NT-04.05]].
- Task 04: the block loop in [[NT-04.07]].
- Task 05: counting over prime exponents in [[NT-04.06]].
- Task 06: capped exponents in [[NT-04.08]].
- If a program passes the sample but fails a large case, check every product for overflow.

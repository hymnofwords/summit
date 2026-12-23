## The 60-second version

**How many numbers must you factor, and how large can they be?** For many queries with a modest upper bound, build a table once. A sieve marks the composites. Recording the first prime that marks each composite lets you peel off prime factors one at a time. Their exponents then tell you how many divisors the number has and whether it is a square.

- Cross out multiples of each prime, starting at `p * p`, and stop when `p * p > n`. The work is about `n log log n`, close to `n` ([[NT-02.01]]).
- A byte per number is fine up to `10⁷`; one bit per odd number is 16 times smaller; a segmented sieve handles a short window far from zero ([[NT-02.01]]).
- Keep the prime that crosses a number out, only if the slot is still empty: that is the **smallest prime factor**. Peel a number by reading it, dividing out all copies, and repeating: at most `log₂ x` divisions ([[NT-02.02]]).
- For numbers too big for a table (up to `10¹²`), divide by the primes up to `√x`, stop when `p * p` is above what is left, and record the leftover as a prime ([[NT-02.03]]).
- From `n = p₁^e₁ · p₂^e₂ · ...`: the number of divisors is `(e₁ + 1)(e₂ + 1)...` and their sum is `(1 + p₁ + ... + p₁^e₁)(1 + p₂ + ...)...` ([[NT-02.04]]).
- The smallest number with a given divisor count has exponents that never increase along 2, 3, 5, ...: this makes the champion search tiny ([[NT-02.04]]).
- `gcd(a, b) = gcd(a, b - a)` and `gcd(0, x) = x`. All numbers leave the same remainder modulo `m` exactly when `m` divides the gcd of the differences ([[NT-02.05]]).
- A running gcd changes at most about 30 times, so counting subarrays by gcd uses short lists of `(gcd, count)` ([[NT-02.05]]).
- To list the divisors of every number up to `N`, loop over `d` and then over its multiples: `N/1 + N/2 + ... + N/N` is about `N ln N` steps ([[NT-02.06]]).
- A number is a perfect square exactly when every exponent is even, and exactly when it has an odd number of divisors. A product is a square when the square-free parts are equal ([[NT-02.07]]).

## Use this when

**Many questions about primes or about the primes inside numbers, with a bound up to about** `10⁷`. Sieve once and answer by look-up ([[NT-02.01]], [[NT-02.02]]).

**A few huge numbers, up to** `10¹²`**, that must be factorised.** Trial division by the primes up to the square root ([[NT-02.03]]).

**The question needs the count, the sum, or the best shape of divisors.** The formulas from the factorisation ([[NT-02.04]]).

**The question is about remainders, differences or ranges of numbers sharing a divisor.** gcd of differences, gcd of an array, groups of equal running gcd ([[NT-02.05]]).

**The question is about every number up to** `N` **and its divisors or multiples.** The harmonic loop ([[NT-02.06]]).

**The question mentions a product being a square, or "an odd number of ...".** Exponent parities and the square-free part ([[NT-02.07]]).

**Not this article:**
- Modular arithmetic, powers and inverses: [[NT-03]].
- The extended Euclid algorithm, Euler's phi, the linear sieve and multiplicative functions: [[NT-04]].
- Counting with divisors and the sum over `⌊n / i⌋` in `O(√n)`: [[NT-04]].
- Parity, floors, digits and divisors of one number in `O(√n)`: [[NT-01]].

## When you're stuck on a problem like this

Walk down these seven checks in order. Stop at the first line that exposes the bug.

1. **How big is the biggest number?** Up to `10⁷`: a table. Up to `10¹²`: trial division by primes. Beyond that: a later chapter ([[NT-02.03]]).
2. **Does the sieve start crossing at** `p * p`**, with** `long long` **for the square?** Starting at `p` removes the primes; an `int` square overflows ([[NT-02.01]]).
3. **Does a prime badge itself, and is a badge written only when the slot is empty?** ([[NT-02.02]])
4. **After the trial-division loop, is the leftover** `x > 1` **recorded as a prime?** ([[NT-02.03]])
5. **Are the formulas using** `e + 1` **and brackets that start at** `p⁰ = 1`**?** And is the sum kept in a type that can hold it ([[NT-02.04]])?
6. **Are the differences taken as absolute values, and is the all-equal case handled?** ([[NT-02.05]])
7. **Is the divisor table built once, for the largest** `N`**, with** `N + 1` **entries?** ([[NT-02.06]])

## Cheat card

**Write it like this.**

| You want | You write |
|---|---|
| Sieve of primes up to `n` | `for (ll p = 2; p * p <= n; ++p) if (sieve[p]) for (ll m = p * p; m <= n; m += p) sieve[m] = 0;` |
| Smallest prime factor table | the same loop, writing `spf[m] = p` only when `spf[m] == 0`, and `spf[p] = p` for primes |
| Factorise `x` with the table | `while (x > 1) { p = spf[x]; e = 0; while (x % p == 0) x /= p, ++e; }` |
| Factorise a big `x` | `for (p : primes) { if ((ll)p * p > x) break; ... } if (x > 1) /* prime */` |
| Number of divisors | `d = d * (e + 1)` for each prime |
| Sum of divisors | for each prime a bracket `1 + p + ... + p^e`, multiplied |
| gcd and lcm | `while (b) { a %= b; swap(a, b); }` and `a / gcd * b` |
| Equal remainders | `g = gcd(g, a[i] - a[0])`, start at `g = 0` |
| Divisor lists up to `N` | `for (d = 1..N) for (m = d; m <= N; m += d) list[m].push_back(d);` |
| Square-free part | multiply the primes whose exponent is odd |
| Integer square root | `r = sqrtl(x); while (r * r > x) --r; while ((r + 1) * (r + 1) <= x) ++r;` |

**Numbers to remember.** The sieve made about 2.3 crossings per number at `n = 10⁷` (22.9 million in all). A table of 32-bit smallest prime factors for `10⁷` costs 40 MB. On random numbers up to `10¹²`, trial division by every `d` needed about 82,000 divisions per number, by `6k ± 1` about 27,500, by the primes only about 7,300 (and 78,498 for a prime near `10¹²`). The harmonic loop made 13.97 million steps at `N = 10⁶`, against a trillion pairs for the naive double loop. Below `10¹⁸` the number with most divisors has 103,680 of them, and the search needs about 33,000 nodes.

**The three most common bugs.** Starting the crossing loop at `p` or letting `p * p` overflow `int`. Forgetting the leftover prime after trial division. Using plain `%` or `int` on differences and forgetting the all-equal case in a gcd.

### Practice assignment · Four problems

Each task asks for one complete C++20 program. They practise a sieve with a pair rule (01), a smallest-prime-factor table (02), the harmonic divisor loop (03) and the gcd of differences with a divisor count (04). Plan about an hour and a half for all four.

**Run your code locally.** Open `learn/work/NT-02/Practice`, write your solution in `01.cpp` (through `04.cpp`), and run `node check.mjs 01` from that folder.

#### 01 · Twin lanterns

Read `n` (`2 ≤ n ≤ 10^7`). A street has lanterns at every position `1, 2, ..., n`. A prime position holds a red lantern. A **twin pair** is two red lanterns at positions `p` and `p + 2`, with `p + 2 ≤ n`. Print two integers: the number of twin pairs, and the position `p + 2` of the last pair, or `0 0` if there is none.

**Sample input**

```input
30
```

**Sample output**

```output
4 19
```

<details class="spoiler">
<summary>Hint for 01</summary>

Sieve up to `n` (a couple of extra cells make the test `p + 2` safe). Cross out multiples of each prime `p` from `p * p`, with the loop variable in `long long`. Then scan `p = 2, 3, ...` while `p + 2 ≤ n`, and count the positions where both `p` and `p + 2` survive. Remember the larger member of the last pair you found.

</details>

<details class="spoiler">
<summary>More test cases for 01</summary>

**Test 1** — The smallest allowed street, with no pair

```input
2
```

```output
0 0
```

**Test 2** — The first pair ends exactly at `n`

```input
5
```

```output
1 5
```

**Test 3** — `n` is the square of a prime

```input
25
```

```output
4 19
```

**Test 4** — A large street with thousands of pairs

```input
1000000
```

```output
8169 999961
```

</details>

#### 02 · Tallest primes

Read `n` (`2 ≤ n ≤ 10^7`). For every integer `k` from 2 to `n`, take its **largest** prime factor. Print the sum of these numbers over all `k`. The sum can be larger than `2·10^9`.

**Sample input**

```input
10
```

**Sample output**

```output
32
```

<details class="spoiler">
<summary>Hint for 02</summary>

Build the smallest-prime-factor table up to `n`: when you reach a prime `i` that has no badge, write `i` on every multiple that still has none, and write `spf[i] = i` for the prime itself. Then, for each `k`, peel it: read `p = spf[x]`, divide out all copies of `p`, and remember `p`. The last prime you read is the largest one, because the primes come out in increasing order. Keep the total in a `long long`.

</details>

<details class="spoiler">
<summary>More test cases for 02</summary>

**Test 1** — The smallest allowed `n`

```input
2
```

```output
2
```

**Test 2** — `n` is prime

```input
3
```

```output
5
```

**Test 3** — `n` is the square of a prime

```input
49
```

```output
555
```

**Test 4** — A sum that does not fit in 32 bits

```input
200000
```

```output
2975309386
```

</details>

#### 03 · Four-seat tables

Read `n` (`1 ≤ n ≤ 10^7`). A restaurant has a table for every number `k` from 1 to `n`, and the table for `k` has one seat for each divisor of `k`. Print how many tables have **exactly four seats**.

**Sample input**

```input
30
```

**Sample output**

```output
9
```

<details class="spoiler">
<summary>Hint for 03</summary>

You need the number of divisors of every `k ≤ n` at once, so do not test each `k` separately. Keep an array `cnt` of size `n + 1`. For every `d` from 1 to `n`, add 1 to `cnt[m]` for `m = d, 2d, 3d, ...` up to `n`: that is about `n ln n` steps. Then count the positions where `cnt[k] == 4`. The array of counts needs only `int`.

</details>

<details class="spoiler">
<summary>More test cases for 03</summary>

**Test 1** — The smallest allowed `n`

```input
1
```

```output
0
```

**Test 2** — `n` itself has four divisors

```input
6
```

```output
1
```

**Test 3** — A round number

```input
100
```

```output
32
```

**Test 4** — A larger table

```input
1000
```

```output
292
```

</details>

#### 04 · Same stop

Read `n` (`1 ≤ n ≤ 2·10^5`) and then `n` integers `a_i` (`-10^12 ≤ a_i ≤ 10^12`), the positions of bus stops along a circular road. A bus of length `m ≥ 2` starts at the first stop and moves in steps of `m`, so it stops at `a_1`, `a_1 + m`, `a_1 + 2m`, and so on, in both directions. Count the values of `m ≥ 2` for which **every** stop is visited. If infinitely many values work, print `-1`.

**Sample input**

```input
4
17 35 53 89
```

**Sample output**

```output
5
```

<details class="spoiler">
<summary>Hint for 04</summary>

A stop is visited exactly when its distance from the first stop is a multiple of `m`. So `m` must divide every difference `a_i - a_1`, which means `m` divides their gcd `g`. Fold the gcd starting from 0, using `long long`. If `g = 0`, all stops are the same place and every `m` works: print `-1`. Otherwise count the divisors of `g` that are at least 2, by trying `d` up to `√g` and counting both `d` and `g / d` (once if they are equal).

</details>

<details class="spoiler">
<summary>More test cases for 04</summary>

**Test 1** — All stops at the same place

```input
2
7 7
```

```output
-1
```

**Test 2** — The differences have no common factor

```input
3
1 2 3
```

```output
0
```

**Test 3** — Two far-apart stops and a gcd with many divisors

```input
2
-1000000000000 1000000000000
```

```output
181
```

**Test 4** — A small gcd of twelve

```input
3
10 22 46
```

```output
5
```

</details>

---
id: NT-08.03
title: "Pollard's rho and Miller–Rabin, and the structure of gcd and lcm"
level: L8
hard: false
prereqs: [NT-08.02]
cues: ["Pollard rho", "Miller-Rabin", "gcd lcm structure", "exponent vectors", "pairs with given lcm", "divisor counting"]
---

> [!story] The two gear wheels
> A clockmaker needs two gear wheels that line up again after exactly a given number of turns. They want to know how many different pairs of tooth counts do that.
>
> Trying every pair up to that number is hopeless. Taking the number apart into its prime ingredients answers it at once, because each ingredient can be shared out on its own.

Gcd and lcm act **prime by prime** as minimum and maximum of exponents. With **Miller-Rabin** and **Pollard rho** we can get those exponents even for numbers near `10^18`.

### The picture: one row for each prime

> [!picture] One exponent reaches the top
> For each prime, one of the two numbers carries the full power.
>
> | At the bench | In the program |
> |---|---|
> | the meeting time | n = lcm |
> | a prime ingredient | a prime power p to the e |
> | teeth of a wheel | exponent choice a or b |
> | one wheel at full share | max(a, b) = e |
> | swapping the wheels | the same unordered pair |

![Independent primes multiply their counts.](img/lcmpairs.svg)

### The idea in plain words

A least common multiple is decided one prime at a time. For each prime, at least one of the two numbers must carry the full exponent `e`. The other may carry anything from 0 to `e`. If the first is full, there are `e + 1` options for the second, and the same the other way round. The case "both full" was counted twice, so `2(e + 1) - 1` options remain.

For 12 = 2² · 3 that makes `5 · 3 = 15` ordered pairs. To do this for a huge `n`, you first need its primes. That is the job of Miller–Rabin and Pollard's rho.

If `n` is the product of `p^e`, then `x` and `y` with `lcm = n` have exponents `a, b ≤ e` with `max(a, b) = e`: that is `2e + 1` choices per prime.

### A tiny example by hand

`n = 12 = 2^2 · 3`.

> [!pause] Before the table: predict
> How many ordered pairs have lcm 12?

> [!pause] Predict first
> Why add one before halving?

<details class="answer">
<summary>Then check</summary>

Only the pair (n, n) is equal to its own swap.

</details>

{{trace: NT-08/lcmpairs.trace.md}}

`5 · 3 = 15`, so `(15 + 1)/2 = 8` unordered pairs.

### The precise version

Factor `n` with a deterministic primality test and rho, count each prime, multiply `2e + 1`, then take `(product + 1) / 2`.

{{code: NT-08/lcmpairs.teach.cpp region=solve}}

Rules to remember:

1. **Test primality before splitting.**
2. **Count exponents**, not distinct primes only.
3. **Think prime by prime.**
4. **Halve with care** for unordered pairs.

### Why it works

**In one breath.** Different primes never interact, so a question about gcd and lcm splits into small questions about exponents.

**In more detail.** A number is determined by its exponents. `lcm(x, y)` has exponent `max(a, b)` at each prime, and `gcd(x, y)` has `min(a, b)`. So `lcm(x, y) = n` means both exponents are at most `e` and one of them equals `e`. There are `e + 1` pairs with `a = e` and `e + 1` with `b = e`, one of them shared, giving `2e + 1`. The choices for different primes are independent, so they multiply. Among ordered pairs only `x = y = n` is symmetric.

**Check on the tiny example.** For 12 the unordered pairs are (1,12), (2,12), (3,4), (3,12), (4,6), (4,12), (6,12), (12,12): eight. ✓

### What it costs

Rho finds a factor `p` in about `sqrt(p)` steps, so about `n^(1/4)`.

| n | steps |
|:---|:---|
| 10^12 | about 1,000 |
| 10^18 | about 30,000 |

### Example problem E1: two wheels

> **Problem.** Count unordered pairs with `lcm(x, y) = n`.
>
> Limits: `n ≤ 10^9` in the tests.
>
> Example: `n = 1` gives 1.

**Plan.** Factor, then multiply.

**Testing.** Compared with listing all divisors and testing every pair.

**Contest version.**

{{code: NT-08/lcmpairs.contest.cpp region=snippet}}

### The two factoring tools

Miller-Rabin writes `n - 1 = d · 2^s` with `d` odd and checks, for a base `a`, that `a^d` is 1 or some repeated square of it is `n - 1`. A prime always passes. With the first twelve primes as bases no composite below `2^64` passes, so the test is exact there. Rho walks `x → x^2 + c mod n` with a slow and a fast pointer and takes the gcd of their difference with `n`. Modulo a hidden prime `p` the walk repeats after about `sqrt(p)` steps, and that repeat shows up in the gcd. When the gcd is `n` itself, change `c` and start again. Call rho only on composites, and recurse on both parts.

### Gcd and lcm identities

`gcd(x, y) · lcm(x, y) = x · y`, since `min + max` of the exponents is their sum. `gcd(a, lcm(b, c)) = lcm(gcd(a, b), gcd(a, c))`, since min distributes over max. Every such identity can be checked on single exponents. The same view shows that `gcd` of consecutive Fibonacci numbers and of `a^m - 1, a^n - 1` follows the gcd of the indices.

### Pairs with given gcd and lcm

Given `g` and `l`, a solution exists only if `g` divides `l`. Put `q = l / g`. Then `x = g·u` and `y = g·v` with `u·v = q` and `gcd(u, v) = 1`, so each distinct prime of `q` goes wholly to one side: `2^ω` ordered pairs, where `ω` counts distinct primes.

### Divisor functions

The number of divisors is the product of `e + 1`, their sum is the product of `(p^(e+1) - 1)/(p - 1)`, and `phi(n)` is `n` times the product of `(1 - 1/p)`. All need only the factorisation. A number up to `10^18` has at most 103,680 divisors, so enumerating them all is usually fine: start with the list containing 1 and, for each prime, append the products by each of its powers.

### Prefix gcds

The gcd of a growing prefix can only stay or drop to a proper divisor, so it takes at most about 60 distinct values. The same holds for the gcds of all subarrays ending at a position. Keeping the distinct values with their start points solves many problems about subarray gcd in `O(n log^2)`.

### Worked factorisation

Take `n = 8051`. It passes no primality test. Rho with `x → x^2 + 1` from 2 visits 5 and 26, then 26 and 7474, then 677 and 871, where `gcd(194, 8051) = 97`. So `8051 = 83 · 97`, both exponents are 1, and there are `(3·3 + 1)/2 = 5` unordered pairs with that lcm: (1, 8051), (83, 97), (83, 8051), (97, 8051), (8051, 8051).

### When not to use rho

For many numbers up to `10^7`, a smallest-prime-factor sieve answers each factorisation in a few steps and is far simpler. For a single number up to `10^12`, trial division by a million candidates is instant and has no failure cases. Reach for rho when the values are too large for both, or when there are many values near `10^14` and above.

### Worked example: when does an lcm overflow?

The lcm of 1 to 20 is 232,792,560. Up to 40 it is about `5.3 · 10^15`, and up to 42 about `2.2 · 10^17`. With 43 the value is `9.4 · 10^18`, which no longer fits into a signed 64-bit number.

So an lcm grows quickly, but **if the statement gives a limit**, you can stop early. Before `x / g * y`, test whether `x / g > limit / y`. If so, the result is above the limit, and from there on it stays there, because an lcm never gets smaller. Store "too large" as a value of its own.

### Where the picture breaks

> [!picture] Where the wheels differ
> Teeth have physical limits.
>
> | The picture says | What to remember |
> |---|---|
> | any tooth count | only divisors of n work |
> | one pair | the count is of all pairs |
> | ingredients are obvious | factoring takes real work |
> | two wheels | three wheels need another count |

### Mistakes and misconceptions

> [!watch] Calling rho on a prime number
> Rho waits for a gcd strictly between 1 and `n`. A prime has none, so the loop runs for ever. Ask Miller–Rabin first and return if `n` is prime. The number 4 is a second trap for many versions: divide out 2 before you start.

> [!watch] Overflow inside the walk
> The step `x² + c mod n` squares a number near 10^18. In 64 bits the product wraps around, the walk is no longer a function of `x mod p`, and factors are found only by luck. Use `__int128` for the product.

> [!watch] Counting a repeated prime only once
> `8 = 2³` and `2` have the same prime, but 7 ordered pairs have the lcm 8 and only 3 the lcm 2. The factor is `2e + 1`, with the exponent `e`. Collect the factors, sort them, and count equal ones.

> [!watch] Halving without adding one
> For `n = 12` there are 15 ordered pairs. `15 / 2 = 7` loses one: the pair (12, 12) is its own mirror and was counted once, not twice. The formula is `(ordered + 1) / 2 = 8`.

> [!watch] Multiplying before dividing in the lcm
> For `x = y = 10^10` the product 10^20 does not fit, although the lcm is only 10^10. Write `x / gcd(x, y) * y`. The division leaves no remainder, so nothing is lost.

> [!watch] Using `gcd · lcm = product` for three numbers
> For 2, 2, 2 the gcd and the lcm are both 2, so their product is 4, but `2 · 2 · 2 = 8`. With two numbers one prime exponent is the smaller and one the larger. With three, a middle one is left over.

> [!watch] Forgetting `n = 1`
> 1 has no prime factors, so the product over the primes is empty and equals 1: the single pair (1, 1). Code that starts the product at 0, or that calls rho with 1, fails here. Start with 1 and test this input.

### Check yourself

**1. Predict.** Ordered pairs with lcm 8.

<details class="answer">
<summary>2e + 1</summary>

7. With `8 = 2³` one number must carry the exponent 3, the other anything from 0 to 3: `4 + 4 - 1`.

</details>

**2. True or false.** gcd(x,y) · lcm(x,y) = xy.

<details class="answer">
<summary>Exponents</summary>

True. For each prime, one side has the smaller exponent and the other the larger, and together they are the two exponents.

</details>

**3. Find the bug.** ordered *= e + 1.

<details class="answer">
<summary>Two numbers</summary>

It must be `2e + 1`. For each prime, one of the two exponents must be `e`, and the other goes from 0 to `e`: `2(e + 1) − 1` pairs. `e + 1` counts only the divisors.

</details>

**4. What changes if....** three numbers with lcm n?

<details class="answer">
<summary>Complement</summary>

Per prime count triples of exponents up to `e`, and subtract those without any `e`: `(e+1)³ - e³`.

</details>

**5. Compute by hand.** Unordered pairs for 30.

<details class="answer">
<summary>Three primes</summary>

(27 + 1)/2 = 14.

</details>

**6. Explain it back.** Why independent primes?

<details class="answer">
<summary>Exponent vector</summary>

The exponents of different primes do not influence each other. So you may choose for each prime alone and multiply the counts.

</details>

**7. Cost.** Factor a 10^18 semiprime.

<details class="answer">
<summary>Fourth root</summary>

The smaller prime is at most 10^9, and rho needs about its square root: some tens of thousands of steps. Trial division would need up to 10^9.

</details>

### Reading the counting code

`factorise` appends each prime as many times as it divides `n`, in no particular order. The map turns that list into exponents, and the loop multiplies `2e + 1` for each entry. The order of the primes never matters because multiplication commutes. For `n = 1` the list is empty, the product stays 1, and `(1 + 1)/2 = 1` is correct for the single pair (1, 1), so no special case is needed.

### A second worked example

For `n = 360 = 2^3 · 3^2 · 5` the factors are `7`, `5` and `3`, giving 105 ordered and 53 unordered pairs. Note that 360 has 24 divisors, so testing all pairs of divisors means 576 checks, which is harmless here. For a number with tens of thousands of divisors the same check needs billions of operations, while the product formula still takes a dozen multiplications. That gap is the reason to prefer the exponent view.

### The overflow trap

The product `x · y` of two divisors can be far larger than `n` itself. Writing the lcm as `x / gcd(x, y) * y` keeps every intermediate value no larger than the answer. The same habit matters when a running lcm of many array elements is kept: cap it, or stop as soon as it passes the limit that the statement allows, because it grows faster than any factorial-sized type can hold.

### Randomness and safety

Rho is a randomised method: it has no worst case guarantee for a fixed constant, which is why a failed attempt changes `c` and retries. Small factors are worth removing by trial division first, both because it is fast and because rho can behave badly on numbers like 4. Test the routine on squares of primes, products of two close primes, and Carmichael numbers such as 561, which fool weaker tests but not Miller-Rabin.

### Questions that hide the same idea

Counting triples whose gcd is `g` and lcm is `l` splits prime by prime: with exponent difference `t`, the three exponents must include both 0 and `t`, giving `6t` choices for `t > 0` and one for `t = 0`. Asking for the smallest `x + y` with lcm `n` means splitting the prime powers into two coprime groups, and there are only `2^ω` splits to try, which is tiny because a number up to `10^18` has at most 15 distinct primes. Asking how many `k` satisfy `lcm(a, k) = n` is again a product: `e + 1` choices where the exponent of `a` already equals `e`, and a single choice where it is smaller.

### A habit worth keeping

When a statement mentions gcd or lcm, write the exponent table for two small primes on paper before writing code. Conditions that look tangled become simple statements about the minimum and maximum of a few integers, and the count is then a product of small factors that can be checked by hand.

### Change one thing

Require `gcd(x, y) = 1` as well. Predict. Each prime goes entirely to one side, giving `2^(ω-1)` unordered pairs for `n > 1`.

### Variants and extensions

- **Given gcd and lcm.** `a = g·x`, `b = g·y` with coprime `x, y` and `x·y = lcm/g`. Each prime power goes wholly to one side: `2^k` ordered pairs for `k` primes.
- **Triples.** For each prime, the smallest exponent must be that of the gcd and the largest that of the lcm. Count per prime and multiply.
- **Listing divisors.** Factorise with Pollard's rho and multiply out the prime powers. A number below `10¹⁸` has at most 103,680 divisors.
- **Gcds of subarrays.** For a fixed right end there are at most `log₂ A + 1` different gcds. Keep them as a short list.

### What to practise next

- List the pairs for 36.
- Code the factorisation.
- Continue with binomials.

### Quick recap

- min and max of exponents.
- Factor with rho.
- Multiply per prime.
- Halve carefully.

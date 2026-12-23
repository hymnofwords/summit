---
id: NT-07.03
title: "Primitive roots and discrete roots"
level: L7
hard: false
prereqs: [NT-07.02]
cues: ["primitive root", "generator modulo prime", "discrete root", "multiplicative order", "discrete logarithm"]
---

> [!story] The clock with one hand
> On a circular dial stand the numbers 1 to 6. The hand does not move on by one. It multiplies: from `x` to `3·x`, modulo 7. It starts at 1 and visits 3, 2, 6, 4, 5 and comes back to 1. It has visited every number.
>
> With the factor 2 it is different: 1, 2, 4, 1. Half of the dial is never reached. The factor 3 is special: its powers produce **everything**. Such a number is called a primitive root. It turns multiplication into addition, as logarithms once did, and with that many problems about powers become simple.

### The picture: a second numbering of the dial

> [!picture] Write the exponent beside each number
> Each number except 0 gets a second name: how many steps the hand needs to reach it.
>
> | On the dial | In the mathematics |
> |---|---|
> | the hand's factor `g` | a **primitive root** |
> | number of steps to `x` | the **discrete logarithm** of `x` |
> | multiplying two numbers | adding their step counts modulo `p − 1` |
> | the `k`-th power | `k` times the step count |
> | a factor that misses numbers | an element of smaller **order** |

![Only the prime divisors of p−1 need checking](img/root.svg)

### The idea in plain words

How do you see that `g` visits everything, without walking round? The number of steps to come back to 1 is called the **order** of `g`. It always divides `p − 1`. If it were smaller than `p − 1`, it would divide `(p − 1)/q` for some prime `q`. So test only these few exponents.

### A tiny example by hand

{{trace: NT-07/root.trace.md}}

`p − 1 = 6 = 2·3`. Test the exponents 3 and 2: `3^3 = 6 ≠ 1`, `3^2 = 2 ≠ 1`. So 3 is a primitive root. For 2: `2^3 = 1`. It is none.

> [!pause] Predict first
> Is 5 a primitive root modulo 7?
>
> <details class="answer">
> <summary>Answer</summary>
>
> `5² = 4` and `5³ = 6`. Neither is 1, so yes.
>
> </details>

Why are two tests enough? The powers run in a loop, and the length of the loop must divide 6. If it is shorter than 6, it divides 3 or 2. Then `3^3` or `3^2` would already be 1. Neither is, so the loop has the full length 6. The table agrees: the 1 appears for the first time at the exponent 6, and every value from 1 to 6 has appeared.

### The precise version

The **order** of `a` modulo `p` is the smallest `t ≥ 1` with `a^t = 1`. A **primitive root** has the order `p − 1`.

**Test:** `g` is a primitive root exactly when `g^((p−1)/q) ≠ 1` for every prime factor `q` of `p − 1`.

{{code: NT-07/root.teach.cpp region=solve}}

The program tries 2, 3, 4, … and stops at the first success. The factorisation of `p − 1` is computed once.

### Why it works

**The order divides p − 1.** Divide: `p − 1 = k·t + r` with `r < t`. Then `1 = a^(p−1) = a^r`. As `t` is the smallest positive exponent, `r = 0`.

**The test.** If the order `t` is a proper divisor of `p − 1`, then `(p − 1)/t` has a prime factor `q`, and `t` divides `(p − 1)/q`. So `g^((p−1)/q) = 1`, and the test notices it.

**Does a primitive root always exist?** For each divisor `t` of `p − 1`, the equation `x^t = 1` has at most `t` solutions, because a polynomial of degree `t` has at most `t` roots modulo a prime. From that it follows that for each `t` there are either 0 or exactly `φ(t)` elements of order `t`. The numbers `φ(t)` over all divisors of `p − 1` add up to `p − 1`. As there are `p − 1` elements, none of the counts can be 0. So there are exactly `φ(p − 1)` primitive roots.

**Which moduli?** Primitive roots exist only modulo 2, 4, `p^k` and `2p^k` with an odd prime `p`. Modulo 8 for example, all odd squares are 1.

**In one breath.** A proper divisor of `p − 1` is hidden under some `(p − 1)/q`, so these exponents are enough.

**Check on the tiny example.** `φ(6) = 2`: exactly 3 and 5. ✓

### What it costs

Factoring `p − 1` by trial division: `O(√p)`. Each candidate needs one power per prime factor, at most 9 for `p < 2^30`. The smallest primitive root is small in practice: for all primes below 10^9 it is under 1,000 and mostly a one-digit number. For `p ≈ 10^18`, factor `p − 1` with rho ([[NT-07.02]]).

### Example problem E1: the smallest root

> **Problem.** Print the smallest primitive root of a prime `p`.
>
> Limits in the local tests: `p ≤ 3000`.
>
> Example: 7 gives 3; 2 gives 1.

**From first reading to a plan.** "Powers that reach everything" is the definition. The only cost is the factorisation of `p − 1`.

**Testing.** For each candidate all powers are listed and counted.

{{code: NT-07/root.contest.cpp region=snippet}}

### A larger prime by hand

`p = 41`, `p − 1 = 40 = 2³·5`. The exponents to be tested are `40/2 = 20` and `40/5 = 8`.

| `g` | `g^20` | `g^8` | root? |
|:---:|:---:|:---:|---|
| 2 | 1 | 10 | no, order at most 20 |
| 3 | 40 | 1 | no, order at most 8 |
| 4 | 1 | 18 | no, it is a square |
| 5 | 1 | 18 | no |
| 6 | 40 | 10 | yes |

Two observations save time. A square is never a primitive root, so 4 and 9 need no test. And a failure tells **why** it failed: 3 has a fifth of the possible order. Multiplying a number of order 8 by one of order 5 gives a number of order 40, since 8 and 5 have no common factor. So one can also **build** a primitive root from parts: for each prime power `q^e` in `p − 1`, find an element of this order, and multiply them.

P: Predict first
Without computing: is 36 a primitive root modulo 41?
= No. `36 = 6²` is a square, so its order is at most 20.

### Discrete roots: solve x^k = a

Write `x = g^y` and `a = g^b`. Then `x^k = a` becomes `k·y = b` modulo `p − 1`. That is a linear equation:

1. Find `g`.
2. Find `b`, the discrete logarithm of `a`, with baby steps and giant steps in `O(√p)`: [[NT-06.05]].
3. Let `d = gcd(k, p − 1)`. If `d` does not divide `b`, there is no solution. Otherwise there are exactly `d` solutions, at distances of `(p − 1)/d`.

**Example.** `x³ = 6` modulo 7. `g = 3`, `b = 3`. `3y = 3` modulo 6 gives `y = 1, 3, 5`. So `x = 3, 6, 5`. Check: `27 = 6`, `216 = 6`, `125 = 6` modulo 7. ✓

**Without a logarithm.** Whether a solution exists can be tested directly: `a^((p−1)/d) = 1`. And if `gcd(k, p − 1) = 1`, the only solution is `x = a^(k')` with `k·k' = 1` modulo `p − 1`.

> [!pause] Quick check
> How many solutions does `x^5 = 3` have modulo 1,000,000,007?
>
> <details class="answer">
> <summary>Answer</summary>
>
> `p − 1 = 2·500,000,003`, and 5 does not divide it. So `gcd = 1`: exactly one.
>
> </details>

**The structure behind it.** The multiples of `k` modulo `p − 1` form a ring with `(p − 1)/d` stops. So exactly `(p − 1)/d` nonzero numbers are `k`-th powers, and each is hit by `d` values of `x`. For `p = 13` and `k = 3`: `d = 3`, so there are 4 cubes: 1, 5, 8, 12. If `k` has no common factor with `p − 1`, taking the `k`-th power only shuffles the numbers. For `p = 1,000,000,007` this is true for every odd `k` below 500,000,003. That explains why cubes modulo this prime are all different.

### What else primitive roots are for

**Roots of unity for NTT.** An element of order `m` exists if `m` divides `p − 1`: take `g^((p−1)/m)`. For `998244353 = 119·2^23 + 1` and `g = 3` this gives elements of order `2^k` up to `k = 23` ([[ALG-04.05]]).

**Convolution over multiplication.** "For each `r`, count the pairs with `a_i·b_j = r` modulo `p`." Replace each number by its logarithm. Products become sums, and one FFT of length `p − 1` solves it. Zeros must be counted separately.

**Random-looking orders.** `g^1, g^2, …` visits all numbers 1 to `p − 1` once without storing them.

**A secret over an open line: Diffie–Hellman.** Two people agree publicly on `p` and `g`. One chooses a secret `a` and sends `g^a`. The other chooses `b` and sends `g^b`. Both can compute `g^(ab)`: one as `(g^b)^a`, the other as `(g^a)^b`. A listener knows `g^a` and `g^b`, but would need a discrete logarithm. For `p ≈ 10^9` that is easy (30,000 steps), for `p` with 600 digits nobody can do it. If `p − 1` has only small prime factors, it is easy even for large `p`: compute the logarithm modulo each prime power separately and combine the results with the Chinese remainder theorem. This is the method of Pohlig and Hellman.

### Where the picture breaks

> [!picture] Where the clock differs
> The second numbering is a tool for multiplication only.
>
> | The picture suggests | What is true |
> |---|---|
> | every dial has such a hand | for composite moduli like 8, 12 or 15 there is none |
> | the step counts are easy to read | going from `x` to its count is hard for large `p` |
> | addition is also simple in the new names | `g^a + g^b` has no simple form |
> | the smallest root is always 2 or 3 | for `p = 41` it is 6 |

### Mistakes and misconceptions

> [!watch] Testing only `g^((p−1)/2)`
> That tests one prime factor. For `p = 7`, `g = 6`: `6³ = 6 ≠ 1`, but `6² = 1`. The order is 2.

> [!watch] Testing every divisor
> For `p − 1 = 12` you test the exponents 1, 2, 3, 4 and 6. The result is right, but 4 and 6 would do: if `g^2 = 1`, then `g^4 = 1` and `g^6 = 1` as well. Test only `(p − 1)/q` for each prime `q`.

> [!watch] Reducing exponents modulo p
> Exponents live modulo `p − 1`. `3^7` modulo 7 is `3^1 = 3`, not `3^0`.

> [!watch] Applying it to composite moduli
> Modulo `n`, `p − 1` is replaced by `φ(n)`, and a primitive root may not exist. The search would then never end.

> [!watch] Forgetting `p = 2`
> Here `p − 1 = 1` has no prime factors. The loop would start at 2 and accept `g = 2`, which is 0 modulo 2.

> [!watch] Forgetting `a = 0` in `x^k = a`
> 0 is no power of a primitive root, so the search for its logarithm runs without success, and the program says "no solution". But `0^k = 0`, so `x = 0` is the only answer. Test for it before the search.

> [!watch] A rounded root as the limit of the loop
> For `m` near 10^18, `sqrt` may be too small by one. If the prime factor sought is exactly this root, it is missed, and a non-root passes as a primitive root. Write `d * d <= m` in 64 bits, or `d <= m / d`.

### Check yourself

**1. Compute by hand.** The order of 4 modulo 7 and modulo 11.

<details class="answer">
<summary>Answer</summary>

Modulo 7: `4, 2, 1`: 3. Modulo 11: `4, 5, 9, 3, 1`: 5.

</details>

**2. Predict.** How many primitive roots does 11 have?

<details class="answer">
<summary>Answer</summary>

`φ(10) = 4`, namely 2, 6, 7 and 8.

</details>

**3. Compute by hand.** From `g = 2` modulo 11: which numbers have the order 5?

<details class="answer">
<summary>Answer</summary>

`2^2, 2^4, 2^6, 2^8 = 4, 5, 9, 3`.

</details>

**4. True or false.** If `g` is a primitive root, `g^k` is one exactly when `gcd(k, p − 1) = 1`.

<details class="answer">
<summary>Answer</summary>

True. The order of `g^k` is `(p − 1)/gcd(k, p − 1)`.

</details>

**5. Find the bug.** To solve `x² = a` a program finds one `y` with `2y = b` modulo `p − 1` and prints one solution.

<details class="answer">
<summary>Answer</summary>

There are two: `y` and `y + (p − 1)/2`. The second is `−x`.

</details>

**6. What changes if.** the hand multiplies by a non-root `h` and you ask whether it reaches `x`?

<details class="answer">
<summary>Answer</summary>

It reaches exactly the powers of `h`. If the order of `h` is `t`, `x` is reached exactly when `x^t = 1`.

</details>

**7. Explain it back.** Why does `x^k = a` become a linear equation?

<details class="answer">
<summary>Answer</summary>

Powers turn into multiples of the logarithm. An equation with a multiple modulo `p − 1` is linear.

</details>

### Change one thing

You need the **order** of `a` modulo `p`, not only whether it is a root. Predict the algorithm.

Begin with `t = p − 1`. For each prime factor `q` of `p − 1`: as long as `q` divides `t` and `a^(t/q) = 1`, replace `t` by `t/q`. What remains is the order.

### Quick recap

- A primitive root reaches every nonzero number by its powers.
- Test: `g^((p−1)/q) ≠ 1` for each prime factor `q` of `p − 1`.
- There are `φ(p − 1)` of them; the smallest is small.
- With logarithms, `x^k = a` becomes `k·y = b` modulo `p − 1`.
- An element of order `m` is `g^((p−1)/m)`.

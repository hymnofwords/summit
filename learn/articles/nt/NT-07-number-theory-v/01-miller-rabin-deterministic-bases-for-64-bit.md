---
id: NT-07.01
title: "Miller–Rabin (deterministic bases for 64-bit)"
level: L7
hard: false
prereqs: [DP-08]
cues: ["Miller-Rabin", "deterministic primality", "64-bit primality test", "witness bases", "strong pseudoprime"]
---

> [!story] The forged banknote
> A bank clerk receives a banknote and tests it with one question that only a genuine note can always answer. A forged one may pass by luck. So the clerk asks twelve different questions. If one answer is wrong, the note is a forgery, and no further discussion is needed.
>
> This is how to test whether a number with 18 digits is prime. Trial division would need up to 10^9 steps for each number. The questions here cost about 60 multiplications each. And for numbers below 2^64 mathematicians have checked that twelve fixed questions expose **every** forgery.

### The picture: a chain that must end in a special way

> [!picture] Walk backwards from 1
> Compute a power and square it again and again. For a prime the last value is 1, and the value before the first 1 can only be −1.
>
> | At the counter | In the program |
> |---|---|
> | one question | a base `a` |
> | the genuine answer | `a^d = 1`, or some square in the chain is `n − 1` |
> | a wrong answer | `n` is composite, for certain |
> | a forgery that passes one question | a strong pseudoprime to base `a` |
> | twelve questions | the bases 2, 3, 5, …, 37 |

![One failing base proves the number composite](img/prime.svg)

### The idea in plain words

Two facts hold for every prime `p`. First, Fermat: `a^(p−1) = 1` modulo `p`, if `p` does not divide `a`. Second: only 1 and −1 have the square 1. A composite number usually breaks one of them. The test looks for such a break. It finds a proof of "composite" without finding any factor.

### A tiny example by hand

`n = 221`. Then `n − 1 = 220 = 4·55`, so `d = 55` and `s = 2`.

{{trace: NT-07/prime.trace.md}}

With the base 2, the chain is 128, 30. Neither is 1 at the beginning, nor does 220 (that is −1) appear. So 221 is composite.

> [!pause] Predict first
> For `n = 13` and the base 2: `12 = 4·3`. Compute the chain `2^3, 2^6`.
>
> <details class="answer">
> <summary>Answer</summary>
>
> 8 and 12. The 12 is −1, so 13 passes. It is a prime.
>
> </details>

### The precise version

Let `n > 2` be odd, and `n − 1 = 2^s·d` with `d` odd. For a base `a` that is not divisible by `n`, compute

`a^d, a^(2d), a^(4d), …, a^(2^(s−1)·d)` modulo `n`.

`n` **passes** if the first value is 1, or if one of these `s` values is `n − 1`. If it does not pass, `n` is composite.

{{code: NT-07/prime.teach.cpp region=solve}}

First the program divides by the twelve small primes. That handles all `n` up to 37 and makes sure that no base is a multiple of `n`.

The products need 128 bits, since two factors below 2^64 are multiplied ([[NT-07.08]]).

### Why it works

**Only 1 and −1 have the square 1.** Let `p` be prime and `x² = 1`. Then `p` divides `(x − 1)(x + 1)`. A prime that divides a product divides one of the factors. So `x = 1` or `x = −1`. For composite numbers this is false: modulo 15, `4² = 16 = 1`.

**Every prime passes.** The next square after the chain would be `a^(p−1) = 1` by Fermat. Go backwards from it: the value before a 1 is 1 or −1. If a −1 comes, `p` passes. Otherwise it is always 1, down to `a^d = 1`: it passes too.

**So a failure is a proof.** No prime ever fails, whatever the base.

**Can a composite number pass?** Yes, for some bases. `2047 = 23·89` passes with the base 2. But for each odd composite `n`, at most a quarter of all bases let it pass. With `k` random bases, a composite number survives with a probability of at most `4^(−k)`.

**The fixed bases.** By computation it has been shown: the first twelve primes as bases expose every composite number below `3·10^23`. So for 64-bit numbers there is no chance involved. Four bases 2, 3, 5, 7 would not be enough: `3,215,031,751` passes all four.

**Check on the tiny example.** `221 = 13·17`. ✓

### What it costs

Per base: a power with about `log2 n` squarings, and the chain is part of it. So up to 64 squarings and as many further multiplications. For twelve bases, at most about 1,500 multiplications modulo `n`. Most composite numbers fail at once with a small divisor or the first base. In a local run with 200,000 random odd numbers of 18 digits, the whole test took about 0.12 seconds, and 9,852 of them were prime.

### Example problem E1: prime or not

> **Problem.** For each of `q` numbers print whether it is prime.
>
> Limits in the local tests: `q ≤ 6`, values up to about `10^12`.
>
> Example: 561 gives `NO`, 1 gives `NO`, 2 gives `YES`.

**From first reading to a plan.** Look at the size. Many numbers up to 10^7: sieve. Few numbers up to 10^12: trial division up to 10^6. Numbers up to 10^18: this test.

**Testing.** Trial division gives the comparison. The tests contain Carmichael numbers and strong pseudoprimes such as 2047.

{{code: NT-07/prime.contest.cpp region=snippet}}

### Why Fermat alone is not enough

The simpler test "is `a^(n−1) = 1`?" is passed by some composite numbers for **every** base without a common factor. They are called **Carmichael numbers**. The smallest is `561 = 3·11·17`. Here `n − 1 = 560` is a multiple of 2, 10 and 16, so Fermat's equation holds modulo all three primes.

The chain exposes it. `560 = 16·35`, and with the base 2 the chain is `2^35 = 263`, then `166`, `67`, `1`. The 1 comes, but the value before it is 67 and not −1. So 67 is a forbidden square root of 1. It even gives a factor: `gcd(67 − 1, 561) = 33`.

> [!pause] Quick check
> Which statement is proved when `n` passes one random base: "n is prime" or "n is probably prime"?
>
> <details class="answer">
> <summary>Answer</summary>
>
> Neither exactly. It proves only that this base found no contradiction. A composite number passes with a probability of at most 1/4 per random base.
>
> </details>

### A long chain by hand

`n = 97`, base 5. `96 = 2^5·3`, so `d = 3` and the chain has up to five values.

| Exponent | 3 | 6 | 12 | 24 | 48 |
|---|:---:|:---:|:---:|:---:|:---:|
| `5^e` mod 97 | 28 | 8 | 64 | 22 | 96 |

The last value is `96 = −1`. So 97 passes, but only at the last moment. A program that squares three times instead of four would call this prime composite. With the base 2 it goes faster: `2^3 = 8`, then 64, 22, and 96 already at the fourth value.

### From "passes the test" to a proof

Can one prove that a very large `n` is prime, without any list of bases? Yes, if the prime factors of `n − 1` are known. Find a number `a` with `a^(n−1) = 1`, but `a^((n−1)/q) ≠ 1` for every prime factor `q` of `n − 1`. Then the powers of `a` take `n − 1` different values modulo `n`. All of them have no common factor with `n`. So every number from 1 to `n − 1` has none, and `n` is prime. The number `a` is a **certificate**: finding it may take a while, but anybody can check it quickly. For 97 the certificate is 5, with the exponents 48 and 32: `5^48 = 96`, `5^32 = 35`.

In 2002, Agrawal, Kayal and Saxena found a method that proves primality in polynomial time without chance and without a certificate. It is important for the theory. For the sizes in contests it is far slower than Miller–Rabin.

### Finding large primes

Sometimes you need a prime yourself, for example as a random modulus for hashing. How long must you search? By the prime number theorem, about one in `ln n` numbers near `n` is prime. Near 10^18 that is one in 41, and among the odd ones one in 21. So take a random odd number and add 2 until the test says yes: about 20 tests on average. A weaker statement, that the number of primes up to `n` lies between two constant multiples of `n/ln n`, was proved by Chebyshev with binomial coefficients. It is enough to guarantee that the search ends quickly.

Two neighbouring primes can be far apart, but for 64-bit numbers the gap has always been under 1,600.

### Where the picture breaks

> [!picture] Where the clerk differs
> A "no" is certain. A "yes" is certain only because of the list of bases.
>
> | The picture suggests | What is true |
> |---|---|
> | the questions reveal the forger | the test says "composite", but gives no factor in general |
> | twelve questions are always enough | proved below `3·10^23`; for larger numbers, only a high probability |
> | more questions are better | for 64 bits, more than the known list bring nothing |
> | genuine notes might fail by bad luck | a prime never fails |

### Mistakes and misconceptions

> [!watch] Products in 64 bits
> `a·a` for `a ≈ 10^18` is about 10^36. Without a 128-bit type the result is garbage, and primes are reported as composite.

> [!watch] Bases that are multiples of n
> For `n = 3` and the base 3, all powers are 0: the test says "composite". The division by small primes at the beginning prevents this.

> [!watch] Squaring once too often
> The chain has `s` values. If the program also accepts −1 as the value `a^(n−1)`, or goes on until the end and looks for 1, it is the Fermat test, and 561 passes.

> [!watch] Forgetting 1, 0 and even numbers
> 1 is not prime. For even `n`, `n − 1` is odd and the chain is empty. Treat them first.

> [!watch] Random bases with a fixed start
> With `mt19937 rng(1)` everybody can compute your bases and look for a composite number that passes all of them. Then your program calls it prime in every run. The proven list of the first twelve primes is safe for all numbers below 2^64.

> [!watch] Using the test for many small numbers
> For all numbers up to 10^7, a sieve is a hundred times faster.

> [!watch] Reading "at most a quarter" as "a quarter"
> For 91 many bases expose the number at once; for most composite numbers hardly any base lets them pass. If you compute 40 rounds "because each one errs in 25 percent", you do far more than needed. The quarter is the worst case.

### Check yourself

**1. Compute by hand.** `n = 15`, base 2. Does it pass?

<details class="answer">
<summary>Answer</summary>

`14 = 2·7`. `2^7 = 128 = 8` modulo 15. That is neither 1 nor 14. It fails.

</details>

**2. Predict.** Does `n = 25` pass with the base 7?

<details class="answer">
<summary>Answer</summary>

`24 = 8·3`. `7^3 = 343 = 18`. `18² = 324 = 24 = −1`. It passes, although it is composite. Trial division by 5 has caught it before.

</details>

**3. True or false.** If `n` fails for the base 2, it can still be prime.

<details class="answer">
<summary>Answer</summary>

False. A prime passes the test for every base, so one failure proves "composite".

</details>

**4. Compute by hand.** Split 96 for the test of 97.

<details class="answer">
<summary>Answer</summary>

`96 = 32·3`, so `s = 5`, `d = 3`.

</details>

**5. Find the bug.** A program computes the chain with `a^(n−1)`, then `a^((n−1)/2)`, and so on, and stops as soon as a value is not 1.

<details class="answer">
<summary>Answer</summary>

That is a correct version going backwards, if it then checks that this value is −1. If it does not check, every composite number with a first value of 1 passes.

</details>

**6. What changes if.** the numbers have only 32 bits?

<details class="answer">
<summary>Answer</summary>

The bases 2, 7 and 61 are enough for `n < 4,759,123,141`, and 64-bit products suffice.

</details>

**7. Explain it back.** Why does a value 1 whose predecessor is neither 1 nor −1 prove "composite"?

<details class="answer">
<summary>Answer</summary>

Its predecessor is a third square root of 1. Modulo a prime there are only two.

</details>

### Change one thing

You need the **smallest prime above** a given 18-digit number. Predict the running time.

About 41 numbers are tested on average, half of them even. Most odd composite ones fail quickly. In total some thousands of multiplications: well under a millisecond.

### Quick recap

- `n − 1 = 2^s·d`; compute `a^d` and square `s − 1` times.
- Prime: the first value is 1, or a −1 appears.
- One failure proves "composite"; the first twelve primes decide all 64-bit numbers.
- Fermat's test alone is fooled by 561.
- Primes near `n` are about `ln n` apart on average.

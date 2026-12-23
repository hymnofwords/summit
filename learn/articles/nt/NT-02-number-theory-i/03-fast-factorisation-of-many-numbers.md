---
id: NT-02.03
title: "Fast factorisation of many numbers"
level: L3
hard: false
prereqs: [NT-02.01, NT-02.02]
cues: ["factorise many large numbers", "numbers up to 10^12", "trial division by primes only", "stop when p squared exceeds what is left", "leftover is prime", "list of primes up to sqrt", "spf table too big", "choose between spf table and trial division", "largest prime factor of a big number", "number of distinct prime factors of a big number", "6k plus minus 1 candidates", "wheel trial division", "cost of factorising q numbers", "when to use Pollard rho", "factorisation of numbers beyond the table"]
---

> [!story] The locksmith's key ring
> Kofi is a locksmith with a ring of keys, one for every prime number up to a million. A customer brings a lock stamped with a huge number, up to a million million. The lock opens with a key if the key's number divides it. When a key opens the lock, Kofi turns it again and again until it no longer turns, and writes down how many turns. Then he goes on to the next key. A hundred customers are waiting. The badge table of [[NT-02.02]] would need a drawer for every number up to a million million, and there is no room for that. Kofi needs a faster way to use the keys he already has.

The smallest-prime-factor table is fast, but it must hold every number up to the largest query. For numbers up to `10⁷` that is fine. For numbers up to `10¹²` it is impossible. This article shows the other tool: divide by the primes up to the square root, and stop early. It also shows the one fact that makes it correct, and how to decide which tool to use when you read the limits.

### The picture: a ring of prime keys

> [!picture] A locksmith and a ring of keys
> The ring holds the primes in increasing order. Try the keys one by one on the number. A key that does not turn is skipped. A key that turns is used again and again, until the number no longer has that prime, and the turns are counted as the exponent. After every key, look at what is left. When the next key times itself is bigger than what is left, there is nothing more to open: whatever remains is a single prime lock that no key on the ring can open, and that remainder is itself the last prime factor.
>
> | At the locksmith | In a program |
> |---|---|
> | the ring of keys in increasing order | the list of primes up to `√(max x)` |
> | a lock stamped with a huge number | one query `x` up to `10¹²` |
> | a key that turns | `x % p == 0` |
> | turning it until it sticks | `while (x % p == 0) x /= p;` |
> | counting the turns | the exponent |
> | what is left on the lock | the current value of `x` |
> | the next key is too big to matter | `p * p > x`: stop |
> | a remainder no key can open | `x > 1` after the loop: it is prime |

![A ring of keys labelled with primes. The keys 71, 839 and 1471 open the lock 600851475143 and divide it down to 6857, after which no key can open the rest and the loop stops because the next key squared exceeds 6857.](img/keys.svg)

Here is Kofi's work on the number 600851475143.

{{trace: NT-02/trial.trace.md}}

The loop tried 233 primes in all, up to 1471. After 1471 the number was down to 6857. The next key is larger than 1471, and `1481 × 1481` is far bigger than 6857, so the loop stops. What is left, 6857, is prime. The whole factorisation is `71 · 839 · 1471 · 6857`.

### The idea in plain words

**Divide by primes only.** A composite divisor is never needed: if 6 divides a number, then 2 and 3 do too, and they were tried first. So the ring needs only primes. The sieve of [[NT-02.01]] builds the list of primes up to a million in a few milliseconds.

**Stop at the square root of what is left.** Suppose `x` has no prime factor up to `p`. If `x` were composite, it would have a prime factor at most `√x` ([[NT-02.01]]). So when `p * p > x` and no prime up to `p` divides `x`, the number `x` must itself be prime (or 1). The test uses the **current** `x`, which shrinks as factors are removed, so the loop often stops long before `√(original x)`.

**The leftover is one prime.** This is the fact that makes the method complete. After the loop ends because `p * p > x`, the value `x` is either 1 or a single prime. It is that prime to the first power, because a prime squared would have been at most `x` and one of the keys would have found it. So you record `x` with exponent 1 if `x > 1`.

**How big a ring?** For queries up to `M`, the primes up to `√M` are enough. For `M = 10¹²` that is 78,498 primes, found by sieving to a million.

**How many divisions?** A number can cost anywhere from a handful to 78,498 divisions. A number like `2²⁰ · 3` finishes in two. A prime near `10¹²` is the worst case: it survives every key and the loop runs through the whole ring. On random numbers up to `10¹²` the average was far lower than the worst case, as the table in the cost section shows.

**When to choose which tool.** Look at the limits:

- All numbers up to about `10⁷`, any number of them: the badge table of [[NT-02.02]]. Each query is `O(log x)`.
- Numbers up to `10¹²` and up to a few thousand queries: the ring of primes, with each query costing up to 78,498 divisions.
- Numbers up to `10¹⁸`, or hundreds of thousands of queries up to `10¹²`: neither is fast enough. Randomised factorisation (Pollard's rho) is the next tool, and it belongs to a later chapter.

### A tiny example by hand

Factorise 91 with the primes 2, 3, 5, 7, 11, ...

- `p = 2`: `2 * 2 = 4 <= 91`. 91 is odd, so the key does not turn.
- `p = 3`: `9 <= 91`. 91 = 3 · 30 + 1, no.
- `p = 5`: `25 <= 91`. No.
- `p = 7`: `49 <= 91`. 91 = 7 · 13, so 7 divides. Divide: `x = 13`. Again: 13 is not divisible by 7. Stop turning.
- `p = 11`: `121 > 13`. The loop stops.

The remainder is 13, which is greater than 1, so it is prime. The factorisation is `7 · 13`. We tried four primes and found a prime factor of 7 and a leftover prime of 13.

Now a number with a big leftover: 1,000,003 × 2 = 2,000,006. The key 2 turns once and leaves 1,000,003. The loop then tries the primes up to 1000, because `1000 * 1000 = 10⁶ < 1,000,003` and the next prime, 1009, squared is above it. None of them divides it. The leftover, 1,000,003, is prime. The answer `2 · 1000003` cost about 168 divisions.

### The precise version

Here is the program for the largest prime factor and the number of different prime factors of each query.

{{code: NT-02/bigfact.teach.cpp region=solve}}

Two functions:

1. `smallPrimes(limit)` is the sieve of [[NT-02.01]]. It returns the primes up to `limit`. The main function picks `limit` as the integer square root of the biggest query, so the program builds only as many primes as it needs.
2. `inspect(x, primes)` is the locksmith. It goes through the list. It stops when `p * p > x`. It divides out every copy of a prime that turns. At the end, if `x > 1`, the leftover is a prime, and it is both the last factor and the largest.

The product `(long long)p * p` is computed in 64 bits, because `p` is an `int`, and `p * p` for `p` near `10⁶` is near `10¹²`, which overflows an `int`.

The variable `largest` is overwritten each time a prime divides, so it ends as the last prime that divided, and then possibly replaced by the leftover, which is larger than every earlier prime (its prime factors were all larger than the keys that were tried).

### Why it works

**In one breath.** Every composite has a prime factor at most its square root, so once the key squared passes what is left, nothing is left but a prime.

**The full argument.** We prove two things.

*Claim 1: when the loop stops because `p * p > x`, the value `x` is 1 or prime.* Suppose `x > 1` and `x` is composite. Then `x = a · b` with `1 < a <= b`, and so `a² <= x`. Let `q` be a prime dividing `a`. Then `q <= a <= √x`. All primes smaller than `p` have been tried and removed, so `q >= p`. Then `q² >= p² > x`, which contradicts `q <= √x`. So `x` is prime.

*Claim 2: the keys needed are only the primes up to `√x₀`, where `x₀` is the original number.* At any moment, `x <= x₀`, so the loop condition `p * p > x` becomes true no later than when `p * p > x₀`. So the list needs primes only up to `√x₀`. If the list is shorter than that, because it was built for the biggest query, the check `p * p > x` still ends the loop first for every smaller query.

*The recorded values are right.* The largest prime factor is either the leftover (if there is one), which is larger than every prime that was tried, or, if the leftover is 1, the last key that turned. The count of different primes is the number of keys that turned, plus one if the leftover exceeds 1.

**Check on the tiny example.** For 91 the loop ended with `x = 13` and `11 * 11 = 121 > 13`. By Claim 1, 13 is prime. Check: 13 has no divisor among 2, 3, 5, 7, 11.

### What it costs

For one number, at most `π(√x)` divisions, where `π` counts primes: 78,498 for `x` up to `10¹²`. For `q` numbers, at most `q · 78,498`. With `q = 1000` that is about 78 million divisions of 64-bit integers, which fits in about a second. With `q = 100,000` it is 8 billion, which does not.

The table shows what the average is on random inputs, for three loops over the same 2,000 numbers up to `10¹²`.

{{code: NT-02/trial.run.md}}

Going through the primes only is about eleven times cheaper than trying every `d`, and about four times cheaper than the 6k ± 1 candidates, which need no prime list at all. The average is small because most numbers have a prime factor that is not small, but have a large cofactor that quickly passes the stop test. The worst case, a prime near `10¹²`, still costs the full 78,498.

Memory: the prime list holds 78,498 integers, about 300 KB. The sieve that builds it needs about a megabyte. Both are tiny next to the badge table for `10¹²`, which would not fit in any machine.

### Example problem E1: the biggest key

> **Problem.** You are given `q` numbers `x_i`. For each, print its **largest prime factor** and its **number of different prime factors**.
>
> Limits: `1 <= q <= 1000`, `2 <= x_i <= 10^12`.
>
> Sample input: `3`, then `12`, `97` and `600851475143`. Sample output: `3 2`, `97 1` and `6857 4`.

**Plan.**
1. **Ring.** Take the biggest query and compute its integer square root. Sieve the primes up to it.
2. **Per query.** Go through the primes. Stop when `p * p > x`. Divide out each prime that turns. Count and remember.
3. **Leftover.** If `x > 1`, count it and let it be the largest.

{{code: NT-02/bigfact.teach.cpp region=solve}}

The sample gives `3 2` for 12 (primes 2 and 3), `97 1` for 97 (it is prime: the keys 2, 3, 5 and 7 do not turn, and the loop stops at `p = 11` because `11 * 11 > 97`), and `6857 4` for the long number, as in the trace.

The program was compared with a brute-force program that tries every integer from 2 while `d * d <= x`. The 1,000 random inputs have 1 to 4 numbers each, below 200 in a third of the inputs, below `10⁶` in another third, and up to `10¹²` in the rest (one number in three of those is `999983` times a small multiplier, so that a big prime sits in the middle of the number). The hand-made inputs include the smallest number 2, the square 4, the round number `10¹²`, the prime 999,999,999,989 (the largest prime below `10¹²`), the square of a prime near a million (999,966,000,289), the famous 600,851,475,143, the pair 97 and 9,409 (97 squared), and the prime 999,983.

**Cost.** `O(q · π(√M))` divisions, with `M` the biggest number.

**Contest version.** No sieve at all: try 2, then 3, then the numbers `6k - 1` and `6k + 1`, which include every prime above 3. It is about three times slower than the prime list on average, but it is five lines and needs no memory. For a few queries that is the better trade.

{{code: NT-02/bigfact.contest.cpp region=snippet}}

The lambda `strip` does the divide-out for one candidate. The loop variable `d` starts at 5 and steps by 6, trying `d` and `d + 2`: these are 5 and 7, then 11 and 13, then 17 and 19, and so on. Neither is divisible by 2 or 3.

### Where the picture breaks

- **A ring has a fixed length.** Kofi's ring holds primes up to a million. A customer with a lock of `10¹⁸` needs primes up to `10⁹`, which would be 50 million keys, and the walk per customer takes far too long. The picture hides how fast the cost grows with the size of the number.
- **Keys are tried one by one.** A real locksmith could check several keys at once. A program could use divisibility tricks, but the loop here is sequential, and its cost is the cost of the slowest case.
- **The remainder is not always a single lock.** The story says that what is left is one prime. That depends on the key list reaching `√x`. If the ring is cut shorter, say it stops at `10⁴` for a number near `10¹²`, the remainder may be a product of two primes, and a different picture is needed.
- **A prime near the limit is the worst customer.** The average customer is cheap. A test set built from primes is not. Plan for the worst case, not for the average.

### Mistakes and misconceptions

> [!watch] Forgetting the leftover prime
> After the loop, `x` may be greater than 1. For 14 the key 2 turns, and `x = 7` is left. Without the final `if (x > 1)`, the program reports only the factor 2. This is the most common bug in factorisation code.

> [!watch] Overflow in `p * p`
> With `p` an `int` near `10⁶`, `p * p` overflows 32 bits. Write `(long long)p * p`, or declare `p` as `long long`. The overflow can make the condition false at the wrong time and end the loop early, or let it run on far too long.

> [!watch] Testing `p <= sqrt(x)` with floating point
> `sqrt` of a 64-bit number can be off by one in either direction. A loop `for (p = 2; p <= sqrt(x); ...)` can skip the last candidate or take one more. The integer test `p * p <= x` is exact and also reacts to the shrinking `x`.

> [!watch] Using the original number as the stop
> A loop that runs to `√x₀` (the original number) ignores the shrinking. For `x = 2 · 999983`, it still walks to 1414 even though `x` is 999,983 after the first division. Use the current `x` in the stop test.

> [!watch] A prime list that is too short
> If the list stops at `10⁵` but a query is `10¹²`, the loop runs out of keys before `p * p > x`. The leftover can then be composite. Build the list up to `√(max x)`, and add one for safety.

> [!watch] Dividing once instead of until it sticks
> For `x = 8`, one division by 2 leaves 4, which is still even. The prime must be removed with `while`, otherwise the number of different primes is still right but the leftover logic is wrong (4 is not prime).

> [!watch] Using this for too many queries
> A hundred thousand numbers near `10¹²` cost billions of divisions in the worst case. Read the limits before you choose the tool. The table of [[NT-02.02]] needs the numbers to be small; this ring needs the queries to be few.

### Check yourself

**1. Predict.**
Factorise 91 with the ring. Which primes are tried and what is left?

<details class="answer">
<summary>Show answer</summary>

The keys 2, 3 and 5 do not turn. The key 7 turns once and leaves 13. The next key, 11, has `11 * 11 = 121 > 13`, so the loop stops. The leftover 13 is prime, and the factorisation is `7 · 13`.

</details>

**2. Find the bug.**
A program stops the loop with `p * p > x0`, where `x0` is the number as it was read, and divides out the primes as usual. It reads `x = 2^20 = 1,048,576`. Is the answer wrong, and what does it cost?

<details class="answer">
<summary>Show answer</summary>

The answer is right, but the loop is slow. After the key 2 turns twenty times, nothing is left, yet the loop keeps trying keys until `p * p > 1,048,576`, which means every prime up to 1024: 172 keys, almost all of them pointless. The test with the current `x` stops at the very next key, because `x = 1`. The right test uses the current `x`.

</details>

**3. Another bug.**
A program has the loop but no final `if (x > 1)`. What does it print for the largest prime factor of 14 and of 97?

<details class="answer">
<summary>Show answer</summary>

For 14 it finds the prime 2 and then stops with `x = 7`. It reports 2, but the answer is 7. For 97 no key turns, and the program reports no prime at all (a default of 1), but 97 is prime. The leftover is the largest factor in both cases.

</details>

**4. How many keys?**
How many primes does the ring need for queries up to `10¹²`, and why that many?

<details class="answer">
<summary>Show answer</summary>

The primes up to `√(10¹²) = 10⁶`, and there are 78,498 of them. Any number up to `10¹²` that is composite has a prime factor up to `10⁶`, so after those keys the leftover must be prime.

</details>

**5. Choose.**
You have `q = 200,000` numbers, all at most `5 · 10⁶`. Which tool do you use, and why not the other?

<details class="answer">
<summary>Show answer</summary>

The badge table of [[NT-02.02]]. It costs about 20 megabytes and each query is a few look-ups. The ring would cost up to about 330 divisions per number (the primes up to 2236), around 66 million divisions in the worst case: fine, but the table is faster and simpler for many queries with a small bound.

</details>

**6. The remainder.**
A ring that holds primes only up to 1000 is used on `x = 1,000,003 · 1,000,033`. What is left, and is it prime?

<details class="answer">
<summary>Show answer</summary>

No key up to 1000 divides it, so the loop ends with the whole number as the remainder, about `10¹²`. It is a product of two primes, so the claim "the remainder is prime" fails. The list must reach `√x`, which is about `10⁶` here.

</details>

### Variants and extensions

- **Primality of one number.** Run the same loop and answer "prime" if no key turns before the stop. For a single number up to `10¹²` this is about a millisecond.
- **Number of divisors of a big number.** Take the exponents from the loop and multiply `(e + 1)` ([[NT-02.04]]).
- **A range of consecutive numbers.** If the queries are all the numbers in `[L, R]` with `R` up to `10¹²` and `R - L` up to a million, cross out multiples of the primes inside the window, as in the segmented sieve of [[NT-02.01]], and keep the remaining part of each number.
- **Randomised methods.** Pollard's rho finds a factor of a number near `10¹⁸` in about the fourth root of `n` steps and is the standard tool for 64-bit numbers.
- **Early exits.** If you only need to know whether a number is square-free or has a small factor, stop as soon as the answer is clear.
- **A smaller ring.** If every query is odd, skip the key 2. If the queries have no factor below 100, start at 101.

### What to practise next

- **Drill 1:** write `inspect` for `x = 10¹⁸` and explain why it is too slow, then estimate the number of divisions.
- **Drill 2:** count how many of the first 10,000 numbers of the form `n² + 1` are prime, with the ring.
- **Drill 3:** write a function that reports whether the leftover is a perfect square of a prime, for the case when the ring stops early at the cube root.

### Quick recap

- Try the primes in increasing order, and stop when `p > x / p`, using the current `x`.
- Divide out each prime that turns with a `while` loop; the number of turns is the exponent.
- What is left after the loop is 1 or one prime: record it.
- A list of primes up to `√(max x)` is enough: 78,498 keys for `10¹²`.
- Compare the tools: badge table for small numbers and many queries, prime ring for big numbers and few queries, randomised methods for the rest.
- Use 64-bit arithmetic for `p * p` and for `x`.

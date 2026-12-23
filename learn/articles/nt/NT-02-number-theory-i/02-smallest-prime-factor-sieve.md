---
id: NT-02.02
title: "Smallest-prime-factor sieve"
level: L3
hard: false
prereqs: [NT-02.01]
cues: ["smallest prime factor sieve", "spf table", "factorise many numbers fast", "peel off the smallest prime", "prime factorisation in log time", "number of distinct prime factors", "omega of n", "least prime divisor", "factorisation by table lookup", "sieve that stores a factor", "spf of a prime is itself", "repeated division by spf", "queries on numbers up to 10^7", "factorisation of every number up to N", "exactly k distinct primes"]
---

> [!story] The badge desk
> Nia runs the badge desk at a conference with ten million visitors. Each visitor holds a number. The organisers ask her, again and again: "What is this visitor's number made of?" She could factorise each number with trial division, one visitor at a time, but a queue of a hundred thousand people is waiting. Nia has a quiet hour before the doors open. She decides to spend it writing a **badge** for every number from 2 to ten million: the name of the smallest prime that divides it. After that, every question takes a handful of look-ups.

The sieve of [[NT-02.01]] answers one yes-or-no question for every number: prime or not. It throws away something useful. When it crosses out a number, it knows **which prime** did the crossing. Keep that prime, and the sieve becomes a factorisation machine. This article builds the table, shows how to read a whole factorisation out of it, and uses it to count the primes inside every number up to `N` in one pass.

### The picture: a badge on every number

> [!picture] The badge desk
> Every number has a badge pinned to it. A prime wears its own name. A composite wears the name of the smallest prime that divides it. To factorise a number, read its badge, divide by the badge, and look at the badge of what is left. Keep going until the number has become 1. The badges you read, in order, are the prime factors from the smallest to the largest.
>
> | At the badge desk | In a program |
> |---|---|
> | the number on a visitor's card | an index `x` |
> | the badge pinned to it | `spf[x]`, the smallest prime factor |
> | a prime wearing its own name | `spf[p] = p` |
> | writing badges once, before the doors open | the sieve, run once for all numbers up to `N` |
> | reading a badge | one array look-up |
> | dividing by the badge and looking at the rest | `x /= spf[x]` |
> | the number reaching 1 | the end of the loop |
> | the same badge read twice in a row | a prime with exponent at least 2 |

![The number 360 is peeled step by step. Each number carries a badge, its smallest prime factor, and dividing by the badge gives the next number: 360, 180, 90, 45, 15, 5, 1 with badges 2, 2, 2, 3, 3, 5.](img/badges.svg)

Here is the table for the numbers 2 to 30, and two numbers taken apart with it.

{{trace: NT-02/spf.trace.md}}

Look at 28. Its badge is 2, so we divide and get 14. The badge of 14 is 2, so we get 7. The badge of 7 is 7 itself, so we get 1 and stop. The badges read 2, 2, 7, which is the factorisation `28 = 2² · 7`. Nothing was searched. Each step was one look-up and one division.

### The idea in plain words

**What the table holds.** `spf[x]` is the smallest prime that divides `x`. For a prime `p`, that prime is `p` itself. For a composite `x` it is a prime at most `√x`, because a composite number always has a factor that small ([[NT-02.01]] proves it).

**Building it.** The plain sieve walks through the numbers in order. When it reaches `i` and finds that nobody has marked it, `i` is prime. The new part is what we write when we cross out a multiple: instead of a flag, we write the prime `i`, but **only if the multiple has no badge yet**. The first prime to reach a number is the smallest one that divides it, because primes are processed in increasing order.

**Reading it.** To factorise `x`: take `p = spf[x]`, divide `x` by `p` as long as it divides, count how many times (that is the exponent), and continue with what is left. Each division at least halves the number, so there are at most `log₂ x` divisions in all.

**Why "smallest" matters.** The badge guarantees progress. After dividing out all copies of `p`, the new number has no prime factor below `p`, so its badge is a **larger** prime. The primes come out in increasing order and never repeat once their copies have been taken out together.

**What it costs.** Building the table costs the same as the sieve of [[NT-02.01]], about `N log log N` steps. The table holds one integer per number, so `N = 10⁷` needs 40 megabytes with 32-bit entries, ten times more than a byte-per-number flag array. That is the price of remembering the factor.

**When to use it.** Use the table when many numbers must be factorised and all of them are at most `N`, with `N` up to about `10⁷`. If the numbers are bigger, see [[NT-02.03]].

### A tiny example by hand

Build the table up to 12.

1. Start with all badges empty.
2. `i = 2` has no badge, so it is prime. Write `spf[2] = 2`. Walk through 2, 4, 6, 8, 10, 12 and write 2 on every empty one: so `spf[4] = spf[6] = spf[8] = spf[10] = spf[12] = 2`.
3. `i = 3` has no badge, so it is prime. Write `spf[3] = 3`. Walk through 3, 6, 9, 12. The numbers 6 and 12 already carry the badge 2. Only 9 is empty, so `spf[9] = 3`.
4. `i = 4` already has a badge, so it is composite. Skip.
5. `i = 5`, `7`, `11` are not badged: each is prime and wears its own name.

The table reads `spf = [-, -, 2, 3, 2, 5, 2, 7, 2, 3, 2, 11, 2]` for the indices 0 to 12.

Now factorise 12. `spf[12] = 2`, and `12 / 2 = 6`, `6 / 2 = 3`. So the exponent of 2 is 2. Then `spf[3] = 3` and `3 / 3 = 1`. The result is `2² · 3`. The 360 example in the trace above reads 2, 2, 2, 3, 3, 5, which groups into `2³ · 3² · 5`.

### The precise version

Here is the code for the table and for the factorisation.

{{code: NT-02/factor.teach.cpp region=solve}}

Read it in two parts.

**The sieve loop.** The outer loop visits `i = 2, 3, ...`. A zero entry means that nobody has claimed `i`, so `i` is prime and claims itself. The inner loop starts at `i * i` for the same reason as in [[NT-02.01]]: any smaller multiple of `i` has a smaller prime factor and is already badged. It uses `long long` for `i * i` because the square of an `int` near `10⁵` overflows 32 bits. The condition `spf[m] == 0` keeps the smallest prime. Without it, a later and larger prime would overwrite the badge.

**The reading loop.** `factorise` keeps dividing. The inner `while` strips every copy of `p` and counts them. The outer `while (x > 1)` ends when nothing is left. A prime number needs one step. A power of two such as 1024 needs ten divisions but only one badge read.

Two details to keep straight:

1. **A prime must badge itself.** The line `spf[i] = i` is easy to forget. Without it, `factorise` reads a zero badge for a prime and divides by zero.
2. `spf` **is only valid up to** `N`. If a query is larger than the table, the look-up goes out of bounds. Build the table to the largest query, as the program does with `top`.

A shorter way to fill the table in one pass lives inside the contest version below.

### Why it works

**In one breath.** The first prime to reach a number is its smallest prime factor, and dividing it out leaves a number whose badge is larger.

**The full argument.** We prove three things.

*Claim 1: after the sieve finishes, `spf[x]` is the smallest prime divisor of `x`, for every `2 ≤ x ≤ N`.* Let `q` be the smallest prime that divides `x`. If `x = q`, then `x` has no badge when the outer loop reaches it (every earlier prime is smaller than `q`, and none of them divides `q`), so it badges itself. If `x` is composite, then `q² ≤ x`, because `x = q · m` with `m ≥ q` (every prime factor of `m` is at least `q`). When the outer loop reaches `q`, the inner loop visits `q², q² + q, ...` and hits `x`. Any earlier prime does not divide `x`, so nobody wrote a badge before. The write happens only if the badge is empty, so `spf[x] = q`. Later primes find the badge filled and skip it.

*Claim 2: the reading loop returns the correct factorisation.* Let `p = spf[x]`. Dividing `x` by `p` while it divides gives `x = p^e · y`, where `p` does not divide `y`. Every prime factor of `y` is a prime factor of `x`, and none of them is smaller than `p` (since `p` was the smallest), nor equal to `p`, so each is larger. The loop then continues with `y`, and by repeating the argument, the primes come out in increasing order, each with its full exponent.

*Claim 3: the loop makes at most `log₂ x` divisions.* Each division by a prime divides the number by at least 2, so after `k` divisions the number is at most `x / 2^k`. It reaches 1 after at most `log₂ x` steps. The look-ups of badges are fewer than that, because one badge covers all copies of a prime.

**Check on the tiny example.** For 12, the badge sequence read by the loop is `2, 2, 3`, which gives `(2, 2)` and `(3, 1)`: the pairs of prime and exponent for `2² · 3`.

### What it costs

The table costs about `N log log N` steps, nearly linear. After it, each query costs `O(log x)` divisions. For ten million numbers the loop runs about 23 million crossings. Looking at the whole factorisation of a number below `10⁷` takes at most 23 divisions (`2²³ > 8 · 10⁶`), and typically about 3 or 4 badge reads, since most numbers have few distinct primes.

Memory is the real limit. A table of `N + 1` 32-bit integers needs `4N` bytes: 40 MB at ten million, 400 MB at `10⁸`. If the memory limit is 256 MB, the table cannot go beyond about `5 · 10⁷`. For bigger bounds, look at the other tool in [[NT-02.03]].

### Example problem E1: take the numbers apart

> **Problem.** You are given `q` numbers `x_i`. For each of them, print its prime factorisation as pairs "prime exponent", with the primes in increasing order, on one line.
>
> Limits: `1 <= q <= 10^5`, `2 <= x_i <= 10^7`.
>
> Sample input: `3`, then `360`, `97` and `1000000`. Sample output: `2 3 3 2 5 1`, then `97 1`, then `2 6 5 6`.

**Plan.**
1. **Table.** Read all the queries first, take the largest, and build `spf` up to it.
2. **Peel.** For each query, read badge, divide out all copies, record the pair.
3. **Print.** Join the pairs with spaces and end with a new line.

{{code: NT-02/factor.teach.cpp region=solve}}

The third sample, `1000000 = 2⁶ · 5⁶`, shows why the exponent loop needs `while (x % p == 0)`: the badge 2 is read once but covers six divisions.

The program was compared with a brute-force program that divides by every integer from 2 upwards. The 1,000 random inputs have 1 to 6 numbers each, below 40 in a third of the inputs, below 1,000 in another third and below 100,000 in the rest. The hand-made inputs include the smallest number 2, the square 4, the example 360, a prime next to a composite (97 and 100), the large prime 9,999,991, a number asked three times, the power 65,536 and the prime 1,000,003.

**Cost.** `O(N log log N + q log N)` time and `4N` bytes.

**Contest version.** The linear-time table fills each composite exactly once, through its smallest prime, and keeps the list of primes on the side. It is faster for `N` near `10⁷`. It uses the idea that gets its own article in [[NT-04.04]]; here it is only a drop-in way to fill `spf`.

{{code: NT-02/factor.contest.cpp region=snippet}}

The inner loop stops as soon as `p` is larger than `spf[i]`, which makes the product `i * p` always get its smallest prime `p` as the badge. The test `(long long)i * p > top` stops the loop from writing outside the table.

### Example problem E2: numbers with three kinds of prime

> **Problem.** Given `N`, print how many integers `k` with `2 <= k <= N` have **exactly three different prime divisors** (counting each prime once, whatever its exponent). So `30 = 2 · 3 · 5` counts, and so does `60 = 2² · 3 · 5`, but `8` and `12` do not.
>
> Limits: `2 <= N <= 10^7`.
>
> Sample input: `100`. Sample output: `8`.

The eight numbers up to 100 are 30, 42, 60, 66, 70, 78, 84 and 90.

**Plan.** Let `omega[k]` be the number of different primes of `k`. For `k` with badge `p` and `rest = k / p`, the prime `p` is **new** if it does not also divide `rest`. So `omega[k] = omega[rest] + (rest % p == 0 ? 0 : 1)`. One pass over the numbers in increasing order fills the array, since `rest < k`.

{{code: NT-02/omega3.teach.cpp region=solve}}

Test with 12. Its badge is 2 and `rest = 6`. The number 6 has `omega = 2`. Since 2 divides 6, the prime 2 is not new: `omega[12] = 2`, not 3. That one test case is the heart of the recurrence.

The program was compared with a brute-force program that divides every `k` by every integer up to `k`. The 1,000 random inputs have `N` below 60, below 300 or below 3,000. The hand-made inputs include `N = 2`, `N = 29` (nothing yet), `N = 30` (the first one), `N = 31`, `N = 60` (the second), `N = 210`, `N = 1000` and `N = 10000`.

**Cost.** `O(N log log N)`, with `8N` bytes if both `spf` and `omega` are kept as 32-bit integers.

**Contest version.** The same count comes out of the sieve itself: every prime adds one to all its multiples. No `spf` table is needed, and a byte per number is enough because no number below `10⁷` has more than eight different primes.

{{code: NT-02/omega3.contest.cpp region=snippet}}

### Where the picture breaks

- **A badge is pinned to a number once.** A real badge desk can keep a card for every visitor. The program must keep a table of the largest number it will ever see. A single query above the table needs a new table, or a different method.
- **A badge tells one prime, not the whole story.** The picture suggests that reading a badge answers the question. It answers only the first step. The exponent needs a loop, and the number of different primes needs more reading.
- **Writing badges is fast, but not free.** The conference desk spends a quiet hour. A program with a tight time limit spends the same time on the sieve for every test case. If the tests are many and the bound is large, build the table once, outside the loop over test cases.
- **Badges do not help with big numbers.** A number near `10¹²` has no card. The tool in [[NT-02.03]] handles it.

### Mistakes and misconceptions

> [!watch] A prime without its own badge
> If the table writes badges only for composites, `spf[7]` stays 0, and the loop `x /= spf[x]` divides by zero. Set `spf[i] = i` when `i` is found prime.

> [!watch] Overwriting a badge with a larger prime
> If the inner loop writes `spf[m] = i` without checking `spf[m] == 0`, then 12 first gets badge 2 and later badge 3 (when `i = 3` reaches it), and the factorisation gets wrong exponents. The first prime to reach a number is the right one: check for an empty badge.

> [!watch] `i * i` in 32 bits
> For `N = 10⁷` the outer index goes up to 10⁷, and `i * i` overflows an `int` for `i > 46340`. Use `long long` for the starting index. The overflow is undefined behaviour and can quietly produce a negative start.

> [!watch] Factorising 1
> The number 1 has no prime factors, and its badge is 0. The loop `while (x > 1)` ends at once. A loop written as `do { ... } while (x != 1)` divides by `spf[1] = 0`.

> [!watch] A query larger than the table
> If a query is `10⁷ + 1` and the table stops at `10⁷`, the look-up is out of bounds. Read all queries first and build to the maximum, or check the limits twice.

> [!watch] Counting a prime again in the omega recurrence
> The rule is "add one unless `p` divides `rest`". Writing `omega[k] = omega[rest] + 1` counts the prime 2 three times in 8, giving 3 where the right answer is 1. The check `rest % p == 0` is the one line that makes the recurrence true.

> [!watch] Forgetting that exponents need a loop
> Reading one badge for 1000000 gives 2 and the quotient 500000, still even. Stopping after one division gives a wrong factorisation. The inner `while (x % p == 0)` collects the whole exponent.

**Why keep the first mark?** The sieve reaches 30 from 2, then from 3 and then from 5. If later primes overwrite earlier ones, the table returns 5. That still divides 30, so a test checking divisibility alone passes. Test that the first factor is 2 and follow the successive quotients 30, 15, 5, 1. The factors should come out in increasing order with repetitions allowed.

### Check yourself

**1. Predict.**
What are `spf[15]`, `spf[16]` and `spf[17]`?

<details class="answer">
<summary>Show answer</summary>

`spf[15] = 3`, because 15 = 3 · 5 and 3 is the smaller prime. `spf[16] = 2`, the only prime factor. `spf[17] = 17`, since 17 is prime and wears its own name.

</details>

**2. Find the bug.**
A program builds the table with `if (spf[i] == 0) { for (m = i * i; m <= n; m += i) spf[m] = i; }` and never sets `spf[i] = i`. What goes wrong on the query 7?

<details class="answer">
<summary>Show answer</summary>

The prime 7 is never badged: `spf[7]` stays 0. The reading loop computes `p = spf[7] = 0`, and then `7 % 0` divides by zero, which crashes. The fix is the line `spf[i] = i` for each prime.

</details>

**3. Another bug.**
A program omits the test `spf[m] == 0` and writes `spf[m] = i` every time. What does it store for `spf[12]`?

<details class="answer">
<summary>Show answer</summary>

It writes 2 when `i = 2` reaches 12, and then writes 3 when `i = 3` reaches 12 (the multiples of 3 from 9 are 9, 12, ...), so the final value is 3. The loop then peels 12 as 3, then 2, 2, and the pairs come out as `(3, 1)` and `(2, 2)`: right values, but not in increasing order, and the badge is no longer the smallest prime. Keep the first writer.

</details>

**4. Count by hand.**
How many divisions does the reading loop make for 360, and how many badge reads?

<details class="answer">
<summary>Show answer</summary>

360 = 2³ · 3² · 5. The loop divides 6 times (three 2s, two 3s, one 5) but reads only three badges (2, then 3, then 5), because each badge covers all copies of its prime.

</details>

**5. Memory.**
How much memory does a table of 32-bit integers for `N = 5 · 10⁷` need, and what would you do for `N = 10⁹`?

<details class="answer">
<summary>Show answer</summary>

`4 · 5 · 10⁷ = 200 MB`, near a typical limit. For `N = 10⁹` the table would be 4 GB, far beyond the limit. Use trial division with the primes up to `√x` per query ([[NT-02.03]]), or a segmented approach, instead of one big table.

</details>

**6. The omega recurrence.**
Compute `omega[18]` from `omega[9]` with the rule, and explain the step.

<details class="answer">
<summary>Show answer</summary>

The badge of 18 is 2 and `rest = 9`. Since 2 does not divide 9, the prime 2 is new, so `omega[18] = omega[9] + 1`. And `omega[9] = 1` (the prime 3), so `omega[18] = 2`. The two primes of 18 = 2 · 3² are 2 and 3.

</details>

### Variants and extensions

- **Largest prime factor.** Peel the number with the loop above and keep the last badge you read. It is the largest prime factor, because the badges come out in increasing order.
- **Number of prime factors with multiplicity.** Let `big[k] = big[k / spf[k]] + 1`. For `k = 12` this gives 3 (2, 2, 3).
- **The radical.** The product of the different primes of `k`: use `rad[k] = rad[rest] * (rest % p == 0 ? 1 : p)`.
- **Divisor counts for all** `k`. An array of exponents of the badge gives `d(k)` in one pass ([[NT-02.04]]).
- **Linear sieve.** The contest version fills each number once and forms the basis of the multiplicative-function tables in [[NT-04.04]] and [[NT-04.06]].
- **Smaller tables.** If memory is tight, store only the badge's index in the list of primes, in 16 or 24 bits, or store the badge only for odd numbers.

### What to practise next

- **Drill 1:** write the table by hand for `N = 50`, then factorise 48, 49 and 50 with it.
- **Drill 2:** change E2 to count numbers with exactly two different primes, and compare with a brute-force loop for `N` up to 200.
- **Drill 3:** print, for every `k` up to 30, the number of prime factors counted with multiplicity, and check it against `2^a · 3^b · ...`.

### Quick recap

- `spf[x]` is the smallest prime factor of `x`; a prime wears its own name.
- Fill it with the sieve, writing a badge only where none is set.
- Factorise by reading the badge, dividing out all its copies, and repeating: at most `log₂ x` divisions.
- Build the table once, up to the largest query, and use `long long` for `i * i`.
- The table costs `4N` bytes: fine at `10⁷`, too big at `10⁹`.
- For counting distinct primes per number, either use the recurrence on `rest = k / p` or add one to every multiple of every prime.

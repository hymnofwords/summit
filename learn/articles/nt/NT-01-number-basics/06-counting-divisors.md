---
id: NT-01.06
title: "Counting divisors"
level: L2
hard: false
prereqs: [NT-01.05]
cues: ["count divisors", "number of divisors", "divisor function", "prime factorisation", "product of (e + 1)", "sum of divisors formula", "sieve of divisor counts", "smallest prime factor", "exactly k divisors", "most divisors", "highly composite", "ordered factorisations", "n = a * b * c", "square of a prime", "trial division"]
---

### Count them, do not list them

In the last section you listed the divisors of 360 and found 24. You can also get that number without listing anything, by looking at how 360 is built from primes:

`360 = 2³ · 3² · 5`

A divisor of 360 is a number made from the same primes, with each prime used no more often than in 360. For the prime 2 you may use it 0, 1, 2 or 3 times. For 3 you may use it 0, 1 or 2 times. For 5, 0 or 1 time. The choices are independent, so the number of divisors is `4 · 3 · 2 = 24`.

This is the **divisor-count formula**: if `n = p₁^e₁ · p₂^e₂ · … · p_k^e_k`, then the number of divisors is `(e₁ + 1)(e₂ + 1)…(e_k + 1)`. Its relatives give the sum of the divisors and the number of ways to split `n` into several ordered factors.

This section shows how to factorise a number, how to turn the factorisation into counts, how to find the counts for **every** number up to `N` at once, and how large a divisor count can get. That last fact decides whether a loop over all divisors is cheap or expensive.

> [!picture]
> **Everyday picture: a combination lock with one dial per prime.** The lock for 360 has three dials, one for each prime factor: 2, 3 and 5. The dial for 2 shows positions 0 to 3, because 2 appears three times in 360. The dial for 3 shows 0 to 2, and the dial for 5 shows 0 or 1. A **setting** of the lock names a divisor: the setting `(2, 1, 1)` means `2² · 3¹ · 5¹ = 60`. Different settings give different divisors, and every divisor has a setting. So counting divisors means counting the settings.
>
> | On the lock | In the program |
> |---|---|
> | one dial for each prime `p` | one entry `(p, e)` in the factorisation |
> | positions on the dial | exponents `0..e`, that is `e + 1` positions |
> | a full setting | one divisor |
> | number of settings | the product of `(e + 1)` |
> | the dial value tells how many copies | exponent of `p` in the divisor |
> | a setting of all zeros | the divisor 1 |

![A lock with three dials for 360, which is two cubed times three squared times five. The dial for 2 has positions 0, 1, 2 and 3, the dial for 3 has positions 0, 1 and 2, and the dial for 5 has positions 0 and 1. The setting 2, 1, 1 is highlighted and means 2 squared times 3 times 5, which is 60. A note says 4 times 3 times 2 is 24 divisors.](img/dials.svg)

### The idea in plain words

A **prime** is a whole number above 1 whose only divisors are 1 and itself. Every whole number above 1 splits into primes in exactly one way, apart from the order. That fact is called **unique factorisation**. The exponents `e₁ … e_k` describe a number completely, and everything about its divisors can be read from them.

- **Count.** Each divisor picks an exponent from `0..e_i` for every prime, so there are `(e₁ + 1) · … · (e_k + 1)` of them.
- **Sum.** For one prime, the possible contributions are `1, p, p², …, p^e`, and their sum is `1 + p + … + p^e`. Multiply these sums over the primes. For 12 = 2² · 3: `(1 + 2 + 4) · (1 + 3) = 7 · 4 = 28`.
- **Ordered triples.** The number of ordered triples `(a, b, c)` with `a·b·c = n` is the product of `(e + 2 choose 2)` over the primes. Each prime splits its exponent among three places.
- **Exact counts.** A number has exactly 2 divisors when it is prime, exactly 3 when it is the square of a prime, and exactly 4 when it is a product of two different primes or the cube of a prime.

To factorise one number, divide out primes from 2 upwards while `p · p ≤ n`. If something larger than 1 remains at the end, it is a prime above the square root of what is left, so it is the last factor. That is the same `√n` loop as before.

For **many** numbers up to a limit `N`, a better way is to let each `d` add one to every multiple of itself. After all `d` are processed, each number has been counted once for each divisor. The total work is `N/1 + N/2 + … + N/N`, the sum from the floors section, about `N ln N`.

### The precise version

Factorising by trial division:

{{code: NT-01/countdiv.cpp region=factorise}}

The loop divides out each prime as often as it can. After the loop, a leftover `n > 1` is one prime factor with exponent 1.

The count and the sum follow from the list of pairs:

{{code: NT-01/countdiv.cpp region=count-by-formula}}

{{code: NT-01/countdiv.cpp region=sum-by-formula}}

The count uses `e + 1` for each prime. The sum multiplies the geometric sums. The formulas match plain counting for every `n` up to 5000, as the program checks.

For every number up to `N`, the divisor sieve:

{{code: NT-01/countdiv.cpp region=count-all}}

Or, if you need to factorise many numbers one at a time, store the **smallest prime factor** of each number up to `N`. Then any number is factorised by repeated lookups, in about `log n` steps:

{{code: NT-01/countdiv.cpp region=smallest-prime-factor}}

The trace shows the factorisation of eight numbers, including 720720, the smallest number with 240 divisors, and two large primes:

{{trace: NT-01/countdiv.trace.md}}

The last table of the trace answers a different question: how many divisors can a number up to some limit have at most? A search over exponent shapes finds it:

{{code: NT-01/countdiv.cpp region=max-divisors}}

The best numbers use the smallest primes, with exponents that never increase from one prime to the next. So the search tries only those shapes. For limits 10⁶, 10⁹, 10¹² and 10¹⁸, the maximum counts are 240, 1,344, 6,720 and 103,680.

### Example 1 · Counting with the formula

How many divisors does 84 have? `84 = 2² · 3 · 7`, so the count is `(2 + 1)(1 + 1)(1 + 1) = 12`. The sum is `(1 + 2 + 4)(1 + 3)(1 + 7) = 7 · 4 · 8 = 224`. The trace shows both.

What about a number near 10¹², such as 999,999,999,989? Trial division runs up to 10⁶ and finds no factor, so it is prime. A prime has 2 divisors, and its divisor sum is itself plus 1.

Compare the cost with listing. Factorising takes at most `√n` steps like listing did. But once you have the factorisation, you can answer more: the count, the sum, the number of divisors below a limit (by combining exponents), and the shape of the whole divisor set. Listing hands you only the divisors.

### Example 2 · Divisor counts of every number up to N

Suppose you need the divisor count of every number from 1 to 100, and then ask: how many numbers have exactly 4 divisors? The sieve gives all the counts in about 480 steps:

For `d = 1`, add 1 to every number. For `d = 2`, add 1 to every even number. For `d = 3`, add 1 to every multiple of 3. After all `d` up to 100 are done, `cnt[m]` is the number of divisors of `m`. The trace table groups the numbers up to 100 by count:

- 1 divisor: only the number 1.
- 2 divisors: the 25 primes.
- 3 divisors: 4, 9, 25, 49 (squares of primes).
- 4 divisors: 32 numbers such as 6, 8, 10, 14, 15, 21.
- 12 divisors: 60, 72, 84, 90, 96.

Notice the pattern in the 3-divisor row: squares of primes. The program checks for every `n` up to 20,000 that "exactly 3 divisors" always means the square of a prime and "exactly 4" always means `p · q` or `p³`.

The cost is the sum of `N / d`. For `N = 10⁶`, the trace in [[NT-01.02]] gave 13,970,034, about 14 million steps. For `N = 10⁷` it is about 160 million, which is near the limit of a one-second program.

### Example 3 · Ordered ways to split a number

A builder wants a box with volume 360, with integer sides `a`, `b`, `c` measured in order (length, width, height). How many different ordered triples multiply to 360?

For each prime, its exponent `e` is split among the three sides: the number of ways to write `e = x + y + z` with whole non-negative numbers is `(e + 2)(e + 1) / 2`. For `2³` it is `5 · 4 / 2 = 10`, for `3²` it is `4 · 3 / 2 = 6`, and for `5¹` it is `3 · 2 / 2 = 3`. The product is `10 · 6 · 3 = 180`. The trace confirms that counting directly gives 180 for 360. It gives 9 for 6 and 54 for 60.

The method generalises. For two ordered factors the count is `Π (e + 1)`, the divisor count. For `m` ordered factors it is `Π (e + m − 1 choose m − 1)`.

> [!why]
> **Why the product formula is correct.** Unique factorisation says that a divisor of `n` is determined by its exponents `(f₁, …, f_k)`, with `0 ≤ f_i ≤ e_i`, and that different exponent lists give different numbers. So the divisors are in one-to-one correspondence with the lists. The lists form a grid with `e₁ + 1` choices for the first entry, `e₂ + 1` for the second, and so on. The grid has `(e₁ + 1)…(e_k + 1)` cells. The same grid argument, with the sum of the values instead of their count, gives the product of geometric sums.

### What it costs

| Task | Steps | Memory |
|---|---|---|
| factorise one `n` | up to `√n` | a short list |
| divisor count from the factorisation | at most about 15 primes | none |
| counts for all numbers up to `N` by sieve | about `N ln N` | `N` integers |
| smallest prime factors up to `N` | about `N log log N` | `N` integers |
| factorise one number below `N` with those factors | about `log N` | none |

The count of divisors stays small. A number up to 10⁶ has at most 240, up to 10⁹ at most 1,344, and up to 10¹⁸ at most 103,680. So an algorithm that loops over all divisors of a number is cheap, even for huge `n`, once the divisors are known. The expensive part is finding them, and that is where factorising, with its `√n` cost, comes in.

Memory matters for the sieve: `N = 10⁷` integers take 40 MB.

### Where the picture breaks

- **A lock has one dial per prime.** Finding the primes is the real work, and it costs `√n`. The picture makes it look free.
- **All settings are allowed.** In many problems, only divisors with some property count, such as those below a limit, or squares. Then the dials have restricted positions, and the product changes.
- **A lock opens with one setting.** Here every setting is meaningful, and the count is the number of settings.
- **The picture shows one number.** For all numbers up to `N`, the sieve is a different idea: each divisor visits its multiples.
- **The number 1.** It has no dials and exactly one setting, so it has one divisor.

### Common mistakes

> [!watch]
> **Using** `e` **instead of** `e + 1`. Symptom: counts too small, for example 12 gives 4 instead of 6. Cause: the exponent 0 was forgotten. Fix: each dial has `e + 1` positions.

> [!watch]
> **Dropping the leftover prime.** Symptom: wrong counts for numbers like 14 or 91. Cause: after the loop, `n > 1` holds one more prime. Fix: push it as `(n, 1)`.

> [!watch]
> **Looping** `p` **up to** `n`. Symptom: time limit exceeded for large `n`. Cause: `n` steps. Fix: loop while `p * p <= n`, with `n` shrinking as factors are divided out.

> [!watch]
> **Starting the sieve inner loop at** `2d`. Symptom: every count is one too small. Cause: `d` itself is a divisor of `d`. Fix: start at `m = d`.

> [!watch]
> **Allocating a sieve for** `N = 10⁹`. Symptom: memory limit exceeded. Cause: one integer per number is 4 GB. Fix: use the factorisation instead, or process in segments.

> [!watch]
> **Mixing up the count and the sum.** Symptom: wrong output with correct-looking code. Cause: the sum multiplies `1 + p + … + p^e`, while the count multiplies `e + 1`. Fix: write them as two separate small functions and test both on 12 (count 6, sum 28).

> [!watch]
> **Multiplying the counts of numbers that share a prime.** Symptom: for `24 = 4 · 6` you calculate `3 · 4 = 12` divisors, but there are only 8. Cause: 4 and 6 both contain the prime 2, so the same divisor is built in several ways. Fix: multiply counts only for numbers without a common prime, `3 · 8` for example: `2 · 4 = 8`.

**Where does the extra choice come from?** In `72 = 2³ · 3²`, a divisor can use 0, 1, 2 or 3 twos and 0, 1 or 2 threes. That gives 12 choices. The pair of zero exponents builds 1. Forgetting zero would lose every divisor missing at least one of the primes, including 8 and 9.

### Check yourself

1. **Q1:** How many divisors does `2⁴ · 3² · 5` have?

<details class="answer">
<summary>Show answer</summary>

`(4 + 1)(2 + 1)(1 + 1) = 5 · 3 · 2 = 30`.

</details>

2. **Q2:** What is the smallest number with exactly 12 divisors?

<details class="answer">
<summary>Show answer</summary>

Use the smallest primes with exponents that do not increase. The options include `2⁵ · 3 = 96` (count 12), `2³ · 3² = 72` (12), `2² · 3 · 5 = 60` (12) and `2¹¹ = 2048`. The smallest is 60.

</details>

3. **Q3:** Which numbers below 50 have exactly 3 divisors?

<details class="answer">
<summary>Show answer</summary>

The squares of primes: 4, 9, 25 and 49.

</details>

4. **Q4:** What is the sum of the divisors of 12, and what is the sum of the divisors of 360?

<details class="answer">
<summary>Show answer</summary>

For 12 = 2² · 3: `(1 + 2 + 4)(1 + 3) = 28`. For 360 = 2³ · 3² · 5: `(1 + 2 + 4 + 8)(1 + 3 + 9)(1 + 5) = 15 · 13 · 6 = 1170`, which matches the trace.

</details>

5. **Q5:** About how many steps does the divisor sieve take for `N = 10⁶`?

<details class="answer">
<summary>Show answer</summary>

It is the sum of `⌊N/d⌋` over `d`, which is 13,970,034 for `N = 10⁶`, close to `N ln N ≈ 13.8 million`.

</details>

6. **Q6:** How many divisors of 36 are odd?

<details class="answer">
<summary>Answer</summary>

Three: 1, 3 and 9. In `36 = 2² · 3²` the exponent of 2 must be 0, and the one of 3 can be 0, 1 or 2.

</details>

### Variants and extensions

- **Sum of divisor counts.** The total `d(1) + … + d(N)` equals the sum of `⌊N/i⌋`, which the quotient blocks of the floors section compute in about `√N` steps.
- **Squarefree numbers.** A number is squarefree when every exponent is 1. Its divisor count is `2^k`.
- **Sums over multiples.** The sieve pattern "for each `d`, visit its multiples" also builds sums and counts grouped by divisor.
- **Sum over divisors.** Many totals become sums over `d | n`, and the prime-exponent grid computes them with products.
- **Larger numbers.** For `n` near 10¹⁸, trial division takes 10⁹ steps. Faster methods (Pollard's rho) exist and are taught later.
- **Divisors in a range.** Counting divisors between two bounds usually needs the full list.

### What to practise next

- **Drill 1:** by hand, factorise 540, then give its divisor count and divisor sum. Check by running the program.
- **Drill 2:** write `divisorCounts` and compare it with the formula for every `n` up to 5000 ([[CON-03.07]]).
- **Drill 3:** list how many numbers up to 1000 have exactly 2, 3, 4 and 6 divisors, then predict the second and third from the shapes.

### Quick recap

- Factorise as `p₁^e₁ … p_k^e_k`. Then the divisor count is `Π (e_i + 1)` and the divisor sum is `Π (1 + p + … + p^e)`.
- Trial division factorises in `√n` steps. A leftover above 1 is the last prime.
- For every number up to `N`, a sieve adds 1 to each multiple of each `d`, in about `N ln N` steps.
- Exactly 3 divisors means the square of a prime. Exactly 4 means `p·q` or `p³`.
- Divisor counts are small: at most 240 below 10⁶, 1,344 below 10⁹, 103,680 below 10¹⁸.
- Use `e + 1`, never `e`, and push the leftover prime.

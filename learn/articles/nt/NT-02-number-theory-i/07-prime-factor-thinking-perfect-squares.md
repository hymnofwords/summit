---
id: NT-02.07
title: "Prime-factor thinking (perfect squares)"
level: L3
hard: false
prereqs: [NT-02.02, NT-02.04]
cues: ["perfect square", "all exponents even", "square-free part", "product is a perfect square", "pairs whose product is a square", "make a product a square", "odd number of divisors", "integer square root", "isqrt with correction", "floor of sqrt for 10^18", "kernel of a number", "group numbers by square-free part", "toggling lockers", "squares in the prime factorisation", "sqrtl rounding error"]
---

> [!story] The shoe cupboard
> Lena sorts shoes at a dance school. Every pupil leaves a pile of shoes, one pile for each size, and the sizes are the prime numbers 2, 3, 5, and so on. A pile of size 2 can hold any number of shoes. Lena likes order, so she pairs up the shoes within each pile: two shoes of size 2 go into a box, two of size 3 go into a box, and so on. What cannot be paired stays on the shelf: at most one shoe per size. A pupil whose shelf is empty is called **tidy**. Lena wants to know when two pupils together are tidy, that is, when their shoes, thrown into one pile, pair up completely.

A pile with `e` shoes of size `p` is the prime power `p^e` in a factorisation. A number is a **perfect square** exactly when every pile can be paired up, which means every exponent is even. This way of looking, at the exponents' parity, turns questions about squares into questions about which primes are left over. It leads to the square-free part of a number, to a neat way of counting pairs whose product is a square, and to a classic puzzle about lockers.

### The picture: pairing up the shoes

> [!picture] Leftover shoes
> For each prime, pair the shoes in its pile. If the number of shoes is even, nothing is left. If it is odd, one shoe is left over. The set of primes that have a leftover shoe is the **square-free part** of the number: the product of those primes, each to the first power. A number is a square exactly when its leftover set is empty. Two numbers multiplied together make a square exactly when their leftover sets are the same: every prime that is left over in one is left over in the other, so the two leftovers pair up.
>
> | In the cupboard | In a program |
> |---|---|
> | a pile of shoes of one size | a prime `p` with its exponent `e` |
> | pairing up the shoes | taking `e mod 2` |
> | a shoe left on the shelf | an odd exponent |
> | the set of sizes on the shelf | the primes with odd exponent |
> | its product | the square-free part of `n` |
> | tidy: nothing on the shelf | `n` is a perfect square |
> | two pupils together are tidy | the product of the two numbers is a square |
> | the same shelf | equal square-free parts |

![Four numbers shown as piles of prime tokens. 18 is 2, 3, 3 and leaves a 2. 8 is 2, 2, 2 and leaves a 2. 50 is 2, 5, 5 and leaves a 2. 3 is 3 and leaves a 3. Numbers with the same leftover multiply to a square: 18 times 8 is 144, 18 times 50 is 900, 8 times 50 is 400.](img/pairs.svg)

The next table does the pairing for six numbers and counts the pairs that can be made.

{{trace: NT-02/squarefree.trace.md}}

The numbers 18, 8 and 50 all have the square-free part 2. Any two of them multiply to a square: `18 · 8 = 144 = 12²`, `18 · 50 = 900 = 30²`, `8 · 50 = 400 = 20²`. The numbers 3, 27 and 12 have the square-free part 3 and give three more pairs. In all there are 6 pairs.

### The idea in plain words

**A square has even exponents.** If `n = m²` and `m = Π p^a`, then `n = Π p^(2a)`. In the other direction, if all exponents of `n` are even, halve them to get `m`. So "`n` is a perfect square" and "every exponent in `n` is even" are the same statement.

**The square-free part.** Divide out the largest square that divides `n`. What remains is a number with no square factor, the **square-free part** (also called the kernel by some books): the product of the primes whose exponent is odd. For `n = 18 = 2 · 3²` it is 2, and for `n = 12 = 2² · 3` it is 3.

**Product of two numbers.** The exponent of `p` in `a · b` is the sum of its exponents in `a` and in `b`. A sum is even when both are even or both are odd. So `a · b` is a square exactly when, for every prime, the parities of the exponents in `a` and `b` agree. That is the same as saying the two numbers have the same square-free part.

**Counting pairs.** Group the numbers by square-free part. A group of `c` numbers gives `c(c - 1)/2` pairs, exactly as in [[DS-01.03]]. Pairs from different groups never work. The answer is the sum over the groups.

**How to find the square-free part.** With the badge table of [[NT-02.02]], read the primes and exponents and multiply the primes whose exponent is odd. Without a table, for numbers up to a few million, take out squares by trial: for each `p` while `p² ≤ x`, divide `x` by `p²` as long as it divides.

**Perfect square test for one number.** Take the floating-point square root, round it, and fix it by one step in each direction. The exact test is `r · r == x` after the repair, as in [[NT-02.01]] and the snippet below.

**Odd number of divisors.** Since `d(n) = Π(e + 1)`, the count is odd exactly when every `e` is even ([[NT-02.04]]). So the numbers with an odd number of divisors are exactly the squares. That is the key to the locker puzzle in E2.

### A tiny example by hand

Take the numbers 18, 8 and 50.

- `18 = 2 · 3²`. The exponent of 3 is even, the exponent of 2 is odd. Leftover: 2.
- `8 = 2³`. Odd exponent of 2. Leftover: 2.
- `50 = 2 · 5²`. Leftover: 2.

All three have the square-free part 2. The product `18 · 8 = 2⁴ · 3² = 144`: all exponents even. And `18 · 3 = 54 = 2 · 3³`: the exponents of 2 and 3 are both odd, so it is not a square. The numbers 18 and 3 have different leftovers (2 and 3), and the product is not a square, as predicted.

Now the lockers. Sixteen lockers are closed. Student `s` toggles every `s`-th locker. Locker 12 is touched by the students 1, 2, 3, 4, 6 and 12: six times, an even number, so it ends closed. Locker 16 is touched by 1, 2, 4, 8 and 16: five times, an odd number, so it ends open. The open lockers are 1, 4, 9 and 16.

{{trace: NT-02/lockers.trace.md}}

### The precise version

The test for a perfect square that works for any `long long`:

{{code: NT-02/snippets.cpp region=perfect-square}}

The floating-point root of a number near `10¹⁸` can be off by one or more, because a `long double` carries only 64 bits of mantissa and `double` only 53. The two `while` loops repair the answer: the first step down while the square is too big, the second step up while the next square still fits. After them `r` is the exact integer square root, and `r * r == x` is the exact test.

The pair counter with the square-free part:

{{code: NT-02/sqpairs.teach.cpp region=solve}}

`squareFreePart` reads the prime factorisation with the badge table, multiplies the primes whose exponent is odd, and returns the result. `squarePairs` keeps a count per part: for each new number it adds the number of earlier numbers with the same part, then counts itself.

### Why it works

**In one breath.** A product is a square exactly when the exponents of every prime add up to an even number, and that means the two numbers have the same parities, so the same square-free part.

**The full argument.** We prove three claims.

*Claim 1: `a · b` is a perfect square if and only if `a` and `b` have the same square-free part.* Write `a = s · u²` and `b = t · v²` where `s` and `t` are the square-free parts (every number can be written this way: pull out the largest square). Then `a · b = s t (u v)²`. This is a square exactly when `s t` is a square. Now `s` and `t` are square-free, so `s t` has exponent 2 on every prime that divides both and exponent 1 on every prime that divides only one. It is a square exactly when no prime divides only one of them, which means `s` and `t` have the same primes, so `s = t`.

*Claim 2: a number has an odd number of divisors if and only if it is a perfect square.* The divisors of `n` pair up as `(d, n / d)`. A pair has two different members unless `d = n / d`, that is `d² = n`. So the divisors come in pairs, plus at most one divisor that pairs with itself. The count is odd exactly when such a self-paired divisor exists, which means `n` is a perfect square. (The product formula `d(n) = Π(e + 1)` gives the same result.)

*Claim 3: the integer square root repair is correct.* Let `r₀ = ⌊√x⌋` computed in floating point, which is within a small distance of the true root `r`. The first loop decreases `r₀` until `r₀² ≤ x`. The second loop increases it while `(r₀ + 1)² ≤ x`. When both loops stop, `r₀² ≤ x < (r₀ + 1)²`, which is the definition of `⌊√x⌋`.

**Check on the tiny example.** For 18 and 8 the parts are 2 and 2, equal, and `18 · 8 = 144 = 12²`. For 18 and 3 the parts are 2 and 3, different, and `54` is not a square. The divisors of 16 are 1, 2, 4, 8, 16: five, an odd number, and 16 is a square.

### What it costs

For the pair counter: building the badge table is `O(M log log M)` with `M` the largest value; each number costs `O(log a)` to read; the map costs `O(n log n)`. The contest version with trial division by `p²` costs `O(√a)` per number, which is fine for a few thousand numbers of size `10⁷`.

For the lockers: the integer square root by binary search costs about 30 steps for a number near `10¹⁸`.

### Example problem E1: shoes that pair up

> **Problem.** You are given `n` integers `a_i`. Count the pairs `i < j` for which `a_i · a_j` is a perfect square.
>
> Limits: `1 <= n <= 10^5`, `1 <= a_i <= 10^7`.
>
> Sample input: `6` and `18 8 50 3 27 12`. Sample output: `6`.

**Plan.**
1. **Table.** Build the badge table up to the largest value.
2. **Parts.** For each number find its square-free part.
3. **Count.** For each new number add the number of earlier numbers with the same part.

{{code: NT-02/sqpairs.teach.cpp region=solve}}

The sample gives 6, as in the trace.

The program was compared with a brute-force program that multiplies every pair and tests the product with a repaired square root. The 1,000 random inputs have 1 to 10 numbers: a third are below 30, a third are a small base from 2, 3, 5, 6, 7, 10 times a square, and a third are built from a random base up to 90 times a square, kept below `10⁷`. The hand-made inputs include a single 1, the pair `1 1`, the pair `2 3`, the triple `2 8 18`, the sample, two copies of `10⁷`, the squares `1 4 9 16`, and three copies of 9,999,991 together with 1.

**Cost.** `O(M log log M + n log M + n log n)`.

**Contest version.** Remove the square divisors by trial division, then sort the remaining parts and count each run. There is no table, and for `a_i` up to `10⁷` each number needs at most about 3,000 steps.

{{code: NT-02/sqpairs.contest.cpp region=snippet}}

After the loop for `p`, the number has no divisor `p²`, so its exponent of `p` is 0 or 1. What stays is exactly the square-free part, since the exponents are reduced by 2 until they are 0 or 1.

### Example problem E2: the lockers

> **Problem.** A corridor has `n` lockers, all closed. For `s = 1, 2, ..., n`, student `s` toggles every `s`-th locker (opens it if closed, closes it if open). After all the students have gone, how many lockers are open?
>
> Limits: `1 <= q <= 10^5` queries, each with `1 <= n <= 10^18`.
>
> Sample input: `3`, then `16`, `99` and `100`. Sample output: `4`, `9` and `10`.

Locker `k` is toggled once for each divisor of `k`. It ends open exactly when `k` has an odd number of divisors, so exactly when `k` is a perfect square. The open lockers are `1, 4, 9, ..., ⌊√n⌋²`, and there are `⌊√n⌋` of them.

{{code: NT-02/lockers.teach.cpp region=solve}}

The teaching code uses binary search for the integer square root. The bounds are 0 and `10⁹ + 1`, so the squares stay below about `10¹⁸ + 2 · 10⁹`, which fits in a `long long`.

The program was compared with a brute-force program that carries out every student's toggles for `n` up to 3,000. The 1,000 random inputs have 1 to 6 numbers, below 20, below 120 or below 3,000. The hand-made inputs include `n = 1, 2, 3, 4`, `n = 16` and `n = 15` (right on either side of a square), the triple 99, 100, 101 and `n = 2500`. For `n = 10¹⁸` the answer is 1,000,000,000, and for `n = 10¹⁸ - 1` it is 999,999,999.

**Cost.** `O(q log n)`.

**Contest version.** Floating-point root with the two repair loops.

{{code: NT-02/lockers.contest.cpp region=snippet}}

The `long double` root is accurate to about 19 digits on most machines, so the repair loops run at most once or twice. Without them, a result like `999999999.9999` can truncate to `999999999` when the true root is the integer `10⁹`.

### Where the picture breaks

- **The picture shows small piles.** In a real number the exponents can be large, and the picture of single shoes hides how the parity is the only thing that counts. Remember that `2⁵` and `2¹` have the same leftover.
- **The shelf holds at most one shoe per size, never more.** If your program keeps the whole exponent and not its parity, it can confuse a number with exponent 3 and one with exponent 1, which look different but pair the same way.
- **Tidy means a perfect square, but a square is not always the whole number.** The picture suggests that a tidy pupil has no shoes. The number 1 is tidy and has no shoes at all, and 36 is tidy with plenty of boxes.
- **Pupils do not change.** The pairing of two numbers is the combination of their shelves. It does not show what happens with three numbers together; for that, add the parities as vectors over the primes, which is the idea behind a harder family of problems.

### Mistakes and misconceptions

> [!watch] Trusting `sqrt` for big numbers
> `(long long)sqrt((double)x)` can be off by one for `x` near `10¹⁸`, in either direction. Compute the root, then repair it with two `while` loops, or use binary search with exact integer products.

> [!watch] Overflow in `(r + 1) * (r + 1)`
> For `x` close to `9 · 10¹⁸` the product `(r + 1)²` passes the limit of `long long`. For `x ≤ 10¹⁸` it is safe, because `r` is at most `10⁹` and the square at most `10¹⁸ + 2 · 10⁹ + 1`. For larger limits use `unsigned long long` or `__int128`.

> [!watch] Using the whole exponent as the key
> Two numbers with the same primes but different exponents, like `2³` and `2¹`, have the same square-free part and pair up (`8 · 2 = 16`). A key made from the full exponents says they differ. Use the parity, or the square-free part.

> [!watch] Forgetting that 1 is a square
> The number 1 has no primes and a square-free part of 1. It pairs with every perfect square: `1 · 4 = 4`. A program that treats "no primes" as "no part" skips these pairs.

> [!watch] Pairing a position with itself
> The pair needs two **different** positions `i < j`. With a single 4 in the array there is no pair, even though `4 · 4 = 16` is a square. With the map approach, add the count of earlier numbers first and then increment it, as in [[DS-05.02]].

> [!watch] Multiplying the two numbers to test
> `a_i · a_j` can reach `10¹⁴` for `a_i` up to `10⁷`: fine for a brute force in `long long`, but too slow for all pairs when `n = 10⁵`. The part-comparison is the way to avoid the multiplication entirely.

> [!watch] Mixing up "odd divisors" and "odd number of divisors"
> A square has an **odd number of divisors**. It does not have only odd divisors: 36 has the divisor 2. Read the statement carefully before applying the square rule.

**What if zero is allowed?** The prime-exponent argument assumes positive inputs. In [0, 0, 2, 8] every pair touching a zero already has square product 0. That gives four mixed pairs and one pair of zeroes. The positive pair contributes one more because 2 times 8 is 16. Handle zeros separately before grouping positive values by their square-free parts.

### Check yourself

**1. Predict.**
What is the square-free part of 72, and is `72 · 2` a perfect square?

<details class="answer">
<summary>Show answer</summary>

`72 = 2³ · 3²`. The exponent of 2 is odd, the exponent of 3 is even, so the square-free part is 2. Then `72 · 2 = 144 = 12²` is a perfect square, since 2 has the same part as 72.

</details>

**2. Find the bug.**
A program groups numbers by their full factorisation (all primes and exponents) instead of by the square-free part. What does it print for `2 8`?

<details class="answer">
<summary>Show answer</summary>

It prints 0 pairs. The factorisations `2¹` and `2³` differ, so the numbers are in different groups. But `2 · 8 = 16 = 4²` is a square, so the right answer is 1. Only the parities of the exponents matter.

</details>

**3. Another bug.**
A program computes `(long long)sqrt(x)` for `x = 999999999999999999` and prints the count of open lockers. What can go wrong?

<details class="answer">
<summary>Show answer</summary>

The floating-point root of `10¹⁸ - 1` is `999999999.9999999995`, which `double` rounds to `10⁹`. The program prints 1,000,000,000, but the right answer is 999,999,999, because `10⁹` squared is larger than the input. The repair loop `while (r * r > n) --r` fixes it.

</details>

**4. Count by hand.**
How many pairs of the array `2 3 6 12 18` give a square product?

<details class="answer">
<summary>Show answer</summary>

The square-free parts are 2, 3, 6, 3 (`12 = 2² · 3`) and 2 (`18 = 2 · 3²`). The part 2 appears twice (2 and 18), the part 3 twice (3 and 12), and the part 6 once. The pairs are `(2, 18)` and `(3, 12)`: two pairs. Check: `2 · 18 = 36 = 6²` and `3 · 12 = 36 = 6²`.

</details>

**5. Divisor parity.**
Without listing them, how can you tell that 49 has an odd number of divisors and 50 an even number?

<details class="answer">
<summary>Show answer</summary>

`49 = 7²` has the exponent 2, which is even, so the count is `2 + 1 = 3`: odd. `50 = 2 · 5²` has the exponents 1 and 2, so the count is `2 · 3 = 6`: even. In general the count is odd exactly when the number is a perfect square.

</details>

**6. The lockers.**
For `n = 50`, which lockers are open at the end, and how many?

<details class="answer">
<summary>Show answer</summary>

The perfect squares up to 50: 1, 4, 9, 16, 25, 36 and 49. That is 7 lockers, and `⌊√50⌋ = 7`.

</details>

### Right triangles with whole sides

Which whole numbers satisfy `a² + b² = c²`? The square thinking of this lesson gives all of them. Take whole numbers `m > n ≥ 1`. Then

`a = m² − n²`, `b = 2·m·n`, `c = m² + n²`

always fits. Check it with `m = 2, n = 1`: 3, 4, 5. With `m = 3, n = 2`: 5, 12, 13.

If `m` and `n` have no common divisor and one of them is even, the three sides have no common divisor. Each such "basic" triple comes from exactly one pair `(m, n)`. All others are multiples: 6, 8, 10 is twice 3, 4, 5.

So to list every triple with `c ≤ N`, loop over `m ≤ √N` and `n < m`, and then over the multiples. For `N = 100` you find 16 basic triples and 52 in total. We checked both numbers by trying all sides.

One side given and the other two wanted? Write `a² = (c − b)(c + b)`. Split `a²` into two different factors that are both odd or both even. For `a = 7`: `49 = 1 · 49`, so `c − b = 1` and `c + b = 49`, which gives 7, 24, 25.

### Variants and extensions

- **Make a product a square.** The smallest positive integer `m` such that `a · m` is a perfect square is the square-free part of `a`.
- **Parity vectors.** Treat the exponents modulo 2 as a vector over the primes. A product is a square when the vectors add to zero. Groups of three or more numbers lead to linear algebra over two elements.
- **Counting squares in a range.** The number of squares in `[L, R]` is `⌊√R⌋ - ⌊√(L - 1)⌋`, using the exact integer root.
- **Cubes and higher powers.** Reduce exponents modulo 3 instead of 2: two numbers multiply to a cube when their exponents add to a multiple of 3.
- **Sums of squares.** Which numbers are sums of two squares? The answer depends on the prime factorisation, and is a story for a later chapter.
- **Square-free test.** A number is square-free exactly when no `p²` divides it: stop the trial division as soon as `p²` divides `x`.

### What to practise next

- **Drill 1:** write `squareFreePart` with the trial-division method and compare it with the badge method on every number up to 10,000.
- **Drill 2:** write the integer square root with binary search and test it on a few thousand random numbers up to `10¹⁸` against the repaired floating-point version.
- **Drill 3:** simulate the lockers for `n = 100` and compare the open lockers with the list of squares.

### Quick recap

- A number is a perfect square exactly when every exponent in its factorisation is even.
- The square-free part is the product of the primes with an odd exponent.
- A product `a · b` is a square exactly when `a` and `b` have the same square-free part.
- Count pairs by grouping on the part and adding `c(c - 1)/2` for each group.
- A number has an odd number of divisors exactly when it is a perfect square, so the lockers that stay open are the squares up to `n`: their number is `⌊√n⌋`.
- Compute integer square roots with a floating-point guess and two repair loops, using `long long`.

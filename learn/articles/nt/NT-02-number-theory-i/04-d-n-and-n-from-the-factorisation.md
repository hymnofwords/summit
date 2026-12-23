---
id: NT-02.04
title: "D(n) and σ(n) from the factorisation"
level: L3
hard: false
prereqs: [NT-02.02, NT-01.06]
cues: ["number of divisors from the factorisation", "sum of divisors", "d(n) and sigma(n)", "product of exponent plus one", "geometric sum for each prime", "multiplicative function", "highly composite number", "number with the most divisors up to N", "abundant numbers", "perfect numbers", "divisor function of many numbers", "choose exponents for many divisors", "search over non-increasing exponents", "sigma greater than 2n", "divisor count of a large number"]
---

> [!story] The tiled floor
> Ines lays tiles for a hotel lobby. The floor is a rectangle, and the tile on the crossing of row `i` and column `j` has the number `row label × column label` written on it. Her labels are the powers of two on one side (1, 2, 4) and the powers of three on the other (1, 3). The foreman asks two things. "How many tiles are there?" and "What do all the numbers on the tiles add up to?" Ines does not count tile by tile. She counts the rows and the columns, and she adds the labels of the rows and of the columns separately.

A floor with rows `1, 2, 4` and columns `1, 3` holds exactly the divisors of 12: each divisor is one choice of row and one choice of column. This is the key to the formulas for the number of divisors `d(n)` and the sum of divisors `σ(n)`. In [[NT-01.06]] we met the count. Here we add the sum, we build both from a factorisation that a program has found, and we use them in two search problems.

### The picture: a tiled floor

> [!picture] A floor of divisor tiles
> One row for each power of 2 that may divide the number, and one column for each power of 3. The tile at the crossing shows the product. With a third prime, 5, the floor becomes a box with layers, and with a fourth prime, a box in four dimensions: the picture stays the same, one direction for each prime. The **number of tiles** is the number of rows times the number of columns (times the number of layers). The **sum of the tiles** is the sum of the row labels times the sum of the column labels (times the sum of the layer labels).
>
> | On the floor | In a program |
> |---|---|
> | a direction (rows, columns, layers) | a prime `p` in the factorisation |
> | the number of positions in that direction | `e + 1`, the exponent plus one |
> | the labels in that direction | `1, p, p², ..., p^e` |
> | one tile | one divisor of `n` |
> | tiles in all | `d(n) = (e₁ + 1)(e₂ + 1)...` |
> | the sum of the labels in one direction | `1 + p + ... + p^e` |
> | the sum of all tiles | `σ(n) = (1 + p₁ + ...)(1 + p₂ + ...)...` |

![A floor of six tiles with rows labelled 1, 2, 4 and columns labelled 1, 3. The tiles are 1, 3, 2, 6, 4 and 12. The total is 28, which equals (1 + 2 + 4) times (1 + 3).](img/floor.svg)

For `n = 360 = 2³ · 3² · 5`, the floor has four rows, three columns and two layers. The next trace shows each prime's part of the count and of the sum, and then lists all 24 divisors.

{{trace: NT-02/divisors.trace.md}}

The counts multiply: `4 · 3 · 2 = 24`. The sums multiply too: `15 · 13 · 6 = 1170`. The list of 24 divisors adds up to exactly 1170, which is the check that the formula is right.

### The idea in plain words

**Every divisor is a choice of exponents.** A divisor of `n = p₁^e₁ · p₂^e₂ · ...` has the form `p₁^a₁ · p₂^a₂ · ...` with `0 ≤ a_i ≤ e_i`. Different choices give different divisors, because factorisation is unique. So a divisor is a choice of one exponent for each prime, independently.

**Counting.** There are `e₁ + 1` choices for `a₁`, `e₂ + 1` for `a₂`, and so on. The choices are independent, so the number of divisors is the product `d(n) = (e₁ + 1)(e₂ + 1)...`.

**Summing.** Expand the product `(1 + p₁ + ... + p₁^e₁)(1 + p₂ + ... + p₂^e₂)...`. Each term of the expansion picks one power from each bracket and multiplies them: that is exactly one divisor, and every divisor appears once. So the product of brackets is the sum of all divisors, `σ(n)`.

**Where the brackets come from.** Each bracket is a geometric series. It has the closed form `(p^(e+1) - 1) / (p - 1)`. In code, a loop that adds `1, p, p², ...` is as good and avoids a division.

**Where the factorisation comes from.** For many numbers up to `10⁷`, the badge table of [[NT-02.02]]. For big numbers, the ring of keys in [[NT-02.03]]. The formulas do not care.

**Multiplicative.** If `a` and `b` have no common prime factor, then `d(ab) = d(a) d(b)` and `σ(ab) = σ(a) σ(b)`. The product formulas are this fact applied to the prime powers. It is the first example of a **multiplicative function**; [[NT-04.06]] studies the whole family.

**Two problems that use the formulas.** The first is a search: which number up to `N` has the most divisors? The second is a classification: for how many `n` up to `N` is `σ(n) > 2n`, so that `n` is "abundant"?

### A tiny example by hand

Take `n = 12 = 2² · 3`.

- `d(12) = (2 + 1)(1 + 1) = 6`. The divisors are 1, 2, 3, 4, 6, 12.
- `σ(12) = (1 + 2 + 4)(1 + 3) = 7 · 4 = 28`. And `1 + 2 + 3 + 4 + 6 + 12 = 28`.

Take a number that is a prime power: `n = 81 = 3⁴`. Then `d = 4 + 1 = 5` and `σ = 1 + 3 + 9 + 27 + 81 = 121`.

Take a prime: `n = 7`. Then `d = 2` and `σ = 8`. For every prime `p`, `d(p) = 2` and `σ(p) = p + 1`.

Take a square: `n = 36 = 2² · 3²`. Then `d = 3 · 3 = 9`. All the exponents are even, so every factor `e + 1` is odd, and the product is odd. A number has an odd number of divisors exactly when it is a perfect square. [[NT-02.07]] uses that fact.

### The precise version

The two formulas as functions of a factorisation `{(p, e), ...}`:

{{code: NT-02/snippets.cpp region=divisor-formulas}}

`divisorCount` multiplies `e + 1`. `divisorSum` builds each bracket with a running power and multiplies the brackets. The result can be large: for `n` up to `10¹²`, `σ(n)` stays below about `6 · 10¹²`, which fits in a 64-bit integer. For `n` near `10¹⁸` the sum can pass `10¹⁹` and overflow; then use `__int128` or a modulus.

The record holders for the number of divisors show a pattern. Here are the numbers up to 1000 that set a new record.

{{trace: NT-02/records.trace.md}}

Every record holder has exponents that do not increase: `720 = 2⁴ · 3² · 5`, then `840 = 2³ · 3 · 5 · 7`. The big primes appear with exponent 1, the small primes with higher exponents. This is no accident, and it is the key to Example 1.

### Why it works

**In one breath.** Divisors are independent choices of one exponent per prime, so counts multiply and sums factor into brackets.

**The full argument.** We prove the product formulas and the shape of the record holders.

*Claim 1: `d(n) = Π(e_i + 1)` and `σ(n) = Π(1 + p_i + ... + p_i^{e_i})`.* The map that sends a choice `(a₁, a₂, ...)` with `0 ≤ a_i ≤ e_i` to the number `Π p_i^{a_i}` is a bijection onto the divisors of `n`. It is onto because every divisor of `n` has a factorisation whose primes are among the `p_i` with exponents at most `e_i`. It is one-to-one because factorisation is unique. So the number of divisors equals the number of choices. For the sum, expanding the product of brackets by the distributive law gives one term for every choice, the term `Π p_i^{a_i}`, so the expansion is the sum over all divisors.

*Claim 2: among numbers with the same number of divisors, the smallest uses exponents that never increase along the primes 2, 3, 5, ...* Suppose a number `n` has `e_i < e_j` for two primes `p_i < p_j`. Swap the exponents: the new number `n'` has `p_i^{e_j} p_j^{e_i}` in place of `p_i^{e_i} p_j^{e_j}`. The count of divisors is the same (the product of `e + 1` terms is unchanged by reordering), and `n' / n = (p_i / p_j)^{e_j - e_i} < 1`, so `n' < n`. So the smallest number with a given divisor count has non-increasing exponents. More: it uses the smallest primes in order, with no gaps, since replacing a prime by a smaller unused one lowers the number and keeps the count.

*Claim 3: the number with the most divisors up to `N` can be found by searching these shapes.* The best `n ≤ N` is the smallest number that reaches the maximum count among those up to `N`; by Claim 2 it has non-increasing exponents on consecutive primes starting at 2. The search tries every such shape that fits under `N`.

**Check on the tiny example.** The shape `2² · 3` for 12 has exponents `2, 1`: non-increasing. The shape `2 · 3²` = 18 has the same count 6 but is bigger. The records up to 1000 above all have non-increasing exponents.

### What it costs

Computing `d(n)` or `σ(n)` from a factorisation is `O(number of different primes)`, at most 11 for numbers below `10¹²`. The cost is in finding the factorisation, which is the cost of [[NT-02.02]] or [[NT-02.03]].

The search for the champion needs only a few thousand nodes, even for limits near `10¹⁸`. The table shows how the best divisor count grows and how small the search stays.

{{code: NT-02/highly.run.md}}

At `10¹⁸` the best number has 103,680 divisors, yet the search visits fewer than 33,000 nodes. The shapes are few because the exponents are forced to fall and the primes must be consecutive: the product of the first 15 primes is already above `6 · 10¹⁷`, so at most 15 primes ever occur.

For abundant numbers up to `N`, the cost is `O(N log log N)` for the badge table plus `O(log N)` per number.

### Example problem E1: the champion

> **Problem.** For each of `q` limits `N`, find the smallest integer `n` with `1 ≤ n ≤ N` that has the largest number of divisors among all integers up to `N`. Print `n` and its number of divisors.
>
> Limits: `1 <= q <= 100`, `1 <= N <= 10^15`.
>
> Sample input: `3`, then `12`, `100` and `1000`. Sample output: `12 6`, `60 12`, `840 32`.

**Plan.**
1. **Shapes.** Build numbers prime by prime: 2, then 3, then 5, up to 47 (the product of the first 15 primes passes `10¹⁵`).
2. **Exponent cap.** The exponent of the next prime never exceeds the exponent of the previous one.
3. **Bound.** Before multiplying by `p`, check `value <= N / p`, which avoids overflow.
4. **Record.** At every node, compare the divisor count with the best so far. On a tie keep the smaller number.

{{code: NT-02/highly.teach.cpp region=solve}}

Every node of the search is a valid number with non-increasing exponents. The recursion multiplies the divisor count by `e + 1` as it chooses the exponent `e` for the next prime.

The sample answers match the table: 12 has six divisors and is the smallest number up to 12 with six; 60 is the first with twelve; 840 is the first with 32.

The program was compared with a brute-force program that counts the divisors of every number up to `N` by trying all candidates. The 1,000 random inputs have 1 to 4 limits, below 20 in a third of the inputs, below 150 in another third and below 1,200 in the rest. The hand-made inputs include `N = 1` (the number 1 with one divisor), `N = 2`, `N = 12`, `N = 59` and `N = 60` (right before and at the jump), `N = 1000`, the pair 720 and 719 (the record number and the one before it), and `N = 1260`. For `N = 10¹⁵` the program prints `866421317361600 26880`.

**Cost.** A few thousand nodes per limit, each constant work.

**Contest version.** The same search with a recursive lambda and a static list of primes. It is the form you would type in a contest.

{{code: NT-02/highly.contest.cpp region=snippet}}

### Example problem E2: abundant numbers

> **Problem.** A number `n` is **abundant** if the sum of all its divisors, including `n`, is more than `2n`. Given `N`, count the abundant numbers `n` with `1 <= n <= N`.
>
> Limits: `1 <= N <= 10^7`.
>
> Sample input: `100`. Sample output: `22`.

The abundant numbers up to 100 begin 12, 18, 20, 24, 30, 36, 40, 42, 48, 54, 56, 60, and there are 22 of them. For `N = 1000` the answer is 246, and for `N = 10000` it is 2488.

**Plan.** `σ` is multiplicative, so build it with the smallest-prime-factor table. For `k` with badge `p`, write `k = p^e · rest` with `p` not dividing `rest`. Then `σ(k) = (1 + p + ... + p^e) · σ(rest)`, and `σ(rest)` is already known because `rest < k`.

{{code: NT-02/abundant.teach.cpp region=solve}}

The inner loop collects the full power `pk = p^e` in `pk` as it divides `rest`. The geometric sum is `(pk · p - 1) / (p - 1)`, an exact integer division, and it needs no loop.

The program was compared with a brute-force program that adds every divisor of every `n`. The 1,000 random inputs have `N` below 40, below 300 or below 2,500. The hand-made inputs include `N = 1`, `N = 11`, `N = 12` (the first abundant number), `N = 18`, `N = 20`, `N = 100`, `N = 945` (the first odd abundant number) and `N = 5000`.

**Cost.** `O(N log log N)` for the table, `O(log N)` per number, and `8N` bytes for the sums.

**Contest version.** Add each divisor `d` to all of its multiples, which is the harmonic loop of [[NT-02.06]]. It needs no badge table, and for `N = 10⁷` it takes about 160 million additions, a fraction of a second.

{{code: NT-02/abundant.contest.cpp region=snippet}}

### Where the picture breaks

- **A floor has rows and columns.** The picture suits two or three primes. A number with eight primes needs eight directions, which no floor shows. The formulas do not change, but the picture can mislead you into counting tiles in the plane.
- **Tiles never repeat.** On a floor, two tiles can have the same number if the labels are not chosen well. With primes the products are all different, because factorisation is unique. This is the reason the product formula for `σ` has no overlaps.
- **A floor stops at the edges.** A real floor has a first and a last row. The exponent range `0..e` is the same: the first row is `p⁰ = 1` and the last is `p^e`. Forgetting the row `p⁰` leaves out the divisor 1 and gives `σ` too small.
- **The picture counts only the divisors of one number.** It does not show how two numbers share primes. For numbers that share a prime, the formulas for the product need the shared exponents added first.

### Mistakes and misconceptions

> [!watch] Forgetting the divisor 1 and the number itself
> The brackets start at `p⁰ = 1`, and the last term is `p^e`. A loop that starts at `p` leaves the factor 1 out of every bracket, and the sum `σ(12)` comes out as `6 · 3 = 18` instead of 28.

> [!watch] `e` instead of `e + 1`
> The count is the product of `e + 1`, not of `e`. For `n = 12 = 2² · 3` the right count is `3 · 2 = 6`. Using `e` gives `2 · 1 = 2`. A prime would get 1 divisor instead of 2.

> [!watch] Multiplying the formulas for numbers that share a prime
> `d(ab) = d(a) d(b)` only when `a` and `b` have no prime in common. For `a = b = 2` the product gives 4, but `d(4) = 3`. If primes are shared, add the exponents first and then use the formula.

> [!watch] Overflow in `σ`
> The sum of divisors is larger than `n`, and can pass `2n` or much more. For `n` near `10¹⁸` it can be above `9.2 · 10¹⁸`, the limit of a signed 64-bit integer. Use `unsigned long long`, `__int128` or a modulus when `n` is large. The test `σ > 2n` must be done in a type that holds `2n`.

> [!watch] Searching exponents that increase
> Allowing the exponent of 3 to be higher than that of 2 wastes work and gives the same answers more slowly. The non-increasing rule cuts the search to a few thousand nodes. Without it, the search is much larger.

> [!watch] Letting the product overflow in the search
> When you multiply the current value by `p`, check `value <= N / p` first. If you multiply and then compare with `N`, the multiplication may already have overflowed, and the comparison passes by accident.

> [!watch] Breaking ties the wrong way
> Two numbers can have the same top count: 60 and 84 both have 12 divisors. The problem asks for the **smallest**. Keep `n` when the count is equal and the number is smaller, not only when the count is larger.

**Check the word “coprime”.** The numbers 4 and 6 have three and four divisors respectively. Their product 24 has only eight divisors. Why did multiplication predict twelve? The divisor 2 can come from 2 times 1 or 1 times 2. Shared primes let different choices describe the same divisor. For coprime factors, each prime belongs to only one side.

### Check yourself

**1. Predict.**
Compute `d(360)` and `σ(360)` from `360 = 2³ · 3² · 5`.

<details class="answer">
<summary>Show answer</summary>

`d = 4 · 3 · 2 = 24`. For the sum, the brackets are `1 + 2 + 4 + 8 = 15`, `1 + 3 + 9 = 13` and `1 + 5 = 6`, and `15 · 13 · 6 = 1170`.

</details>

**2. Find the bug.**
A program computes `σ(n)` by multiplying `p^e` for each prime. What does it print for 12?

<details class="answer">
<summary>Show answer</summary>

It multiplies `2² · 3 = 12`, which is `n` itself, not the sum of divisors. The right answer is `(1 + 2 + 4)(1 + 3) = 28`. Each factor must be the sum of all powers from `p⁰` to `p^e`, not only the largest one.

</details>

**3. Another bug.**
A program uses `d(ab) = d(a) · d(b)` to compute `d(12)` from `a = 4` and `b = 3`, and then to compute `d(36)` from `a = 12` and `b = 3`. Which answer is wrong?

<details class="answer">
<summary>Show answer</summary>

The first is right, `3 · 2 = 6`, because 4 and 3 have no common prime. The second is wrong: `d(12) · d(3) = 6 · 2 = 12`, but `36 = 2² · 3²` has 9 divisors. The numbers 12 and 3 share the prime 3, so the product rule does not apply.

</details>

**4. Smallest.**
Which is the smallest number with exactly 12 divisors, and what are its exponents?

<details class="answer">
<summary>Show answer</summary>

60, with `60 = 2² · 3 · 5`, so the exponents are `2, 1, 1` and `3 · 2 · 2 = 12`. The other shapes with 12 divisors are `2⁵ · 3 = 96`, `2³ · 3² = 72`, `2² · 3 · 5 = 60` and `2¹¹ = 2048`, and 60 is the smallest.

</details>

**5. Is it abundant?**
Show that 20 is abundant and 21 is not.

<details class="answer">
<summary>Show answer</summary>

`σ(20) = (1 + 2 + 4)(1 + 5) = 7 · 6 = 42`, which is more than 40. `σ(21) = (1 + 3)(1 + 7) = 4 · 8 = 32`, which is less than 42. So 20 is abundant and 21 is not.

</details>

**6. Why a square?**
Explain, using the formula, why a number has an odd number of divisors exactly when it is a perfect square.

<details class="answer">
<summary>Show answer</summary>

The count is the product of `e + 1`. A product of integers is odd only if every factor is odd, so every `e + 1` must be odd, and every exponent `e` must be even. A number with all exponents even is a perfect square, and every perfect square has all exponents even.

</details>

### Variants and extensions

- **Sum of proper divisors.** `σ(n) - n`. A perfect number has `σ(n) = 2n`, and a deficient one `σ(n) < 2n`.
- **Product of divisors.** The divisors pair up as `d` and `n / d`, so the product of all of them is `n^{d(n) / 2}`; compute it with a modulus.
- **Divisors in a range.** The number of divisors of `n` that lie in `[A, B]` needs the list of divisors, or a search over the exponent choices.
- **Counting** `n` **with a given count.** Counting the numbers up to `N` with exactly `k` divisors is a search over shapes, like E1.
- **A sieve of** `d` **and** `σ`. The badge table gives both for all `n ≤ N` in one pass ([[NT-04.06]] shows how the same idea covers every multiplicative function).
- **Large exponents.** For a prime near `10⁶` raised to a high power, the geometric sum should be computed by repeated multiplication with the modulus.

### What to practise next

- **Drill 1:** write `divisorSum` for a factorisation and test it against a loop for every `n` up to 500.
- **Drill 2:** list the numbers up to 100 with exactly 8 divisors and describe their shapes.
- **Drill 3:** change E1 to count the divisors only among the odd numbers, and find how the champion changes.

### Quick recap

- A divisor is one exponent for each prime; the choices are independent.
- `d(n) = Π(e + 1)` and `σ(n) = Π(1 + p + ... + p^e)`.
- Both are multiplicative: they multiply over parts with no shared prime.
- A number has an odd divisor count exactly when it is a perfect square.
- The smallest number with a given count has non-increasing exponents on the first primes, which makes the champion search tiny.
- Use `long long` for `d` products, 64 bits or more for `σ`, and check `value <= N / p` before multiplying.

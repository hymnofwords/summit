---
id: MTH-01.08
title: "Basic sum formulas"
level: L1
hard: false
prereqs: [MTH-01.01]
cues: ["sum formula", "1 + 2 + ... + n", "n(n+1)/2", "arithmetic progression", "geometric progression", "sum of squares", "sum of multiples", "harmonic sum", "Gauss", "closed form"]
---

### A loop you do not have to run

A task says: add up all the whole numbers from `1` to `n`, where `n` can be `10^9`. The obvious loop does a billion additions, which takes about a second on a good day and times out on a bad one. A second task: add up every number up to `n` that is divisible by `3` or `5`. A third: how many times does the inner loop of a double loop run?

All three have the same answer shape. Each is a sum with a pattern, and each pattern has a formula that gives the total in a handful of operations. The formulas are not tricks to memorise. Each one has a short proof you can redo in your head, which is why you can rebuild any of them when you have forgotten it.

This section collects the sums that appear in contests again and again: the first `n` numbers, their squares, arithmetic and geometric progressions, sums of multiples, and the harmonic sum. It also deals with the part textbooks skip, which is writing them in C++ without overflowing or losing a half to integer division.

> [!picture]
> **Everyday picture: two staircases make a rectangle.** Build a staircase from blocks: one block in the first column, two in the second, up to `n` in the last. That is `1 + 2 + ⋯ + n` blocks. Make a second staircase exactly the same and turn it upside down. Put it next to the first. Together they fill a rectangle that is `n` blocks tall and `n + 1` blocks wide.
>
> | The staircases | Maths and C++ |
> |---|---|
> | One staircase of `n` columns | The sum `1 + 2 + ⋯ + n` |
> | A second staircase, turned upside down | The same sum, written backwards |
> | Both fitted together | A rectangle of `n` by `n + 1` blocks |
> | Blocks in the rectangle | `n · (n + 1)` |
> | One staircase is half of it | `n · (n + 1) / 2` |
> | Columns of the rectangle, each of height `n + 1` | The pairs `1 + n`, `2 + (n − 1)`, … all equal `n + 1` |

![A staircase of one, two, three and four blocks and an upside-down copy fit into a rectangle of four rows and five columns, so the staircase holds ten blocks](img/sum-formulas.svg)

### Where the picture breaks

A staircase has a whole number of columns. A formula does not care. The expression `n · (n + 1) / 2` is exact because one of `n` and `n + 1` is even, but C++ has to be told in the right order what to divide. `n / 2 * (n + 1)` loses a half when `n` is odd, and the result is wrong without any warning.

The picture also does not show what happens when numbers get large. The rectangle has `n · (n + 1)` blocks, and for `n = 4 · 10^9` that is `1.6 · 10^19`, more than a `long long` holds, even though the staircase itself (half of that) still fits. The picture cannot tell you to divide before multiplying.

Finally, the staircase handles one specific pattern. Sums with a different shape, such as `1 + 2 + 4 + 8 + ⋯` (each step doubles), need another picture. You will meet it below as a geometric progression.

### The idea in plain words

If a sum has a regular shape, pair its terms from the two ends. The first and last add to some number. The second and second-last add to the same number. Every pair has the same total, so the sum is "number of pairs times pair total".

For `1 + 2 + ⋯ + 10`, the pairs are `1 + 10`, `2 + 9`, `3 + 8`, `4 + 7`, `5 + 6`. There are five pairs, each totalling `11`, so the sum is `55`.

### The precise version

For a positive integer `n`:

1. **First** `n` **numbers:** `1 + 2 + ⋯ + n = n(n + 1) / 2`.
2. **A range from** `a` **to** `b`: `a + (a + 1) + ⋯ + b = (a + b)(b − a + 1) / 2`.
3. **Squares:** `1² + 2² + ⋯ + n² = n(n + 1)(2n + 1) / 6`.
4. **Cubes:** `1³ + 2³ + ⋯ + n³ = (n(n + 1) / 2)²`.
5. **First** `k` **odd numbers:** `1 + 3 + 5 + ⋯ + (2k − 1) = k²`.
6. **Arithmetic progression** with first term `a`, common difference `d` and `m` terms: the sum is `m · (2a + (m − 1) d) / 2`. In words, `m` terms with average `(first + last) / 2`.
7. **Geometric progression** with first term `a`, ratio `r ≠ 1` and `m` terms: the sum is `a · (r^m − 1) / (r − 1)`. For `r = 2` and `a = 1` this is `2^m − 1`.
8. **Harmonic sum:** `1 + 1/2 + 1/3 + ⋯ + 1/n` is at most `log₂ n + 1`, and it is about `ln n`.

{{code: MTH-01/snippets.cpp region=sum-formulas}}

The arithmetic and geometric sums are in code too.

{{code: MTH-01/snippets.cpp region=sum-arith-geo}}

### A tiny example by hand

Here are the pairs for `n = 10`, produced by a program.

{{trace: MTH-01/gauss.trace.md}}

Five pairs, each worth `11`, give `55`. When `n` is odd the middle number has no partner, and the formula still works: for `n = 5` the pairs are `1 + 5` and `2 + 4`, and the lone `3` is the middle. The sum is `2 · 6 + 3 = 15`, and `5 · 6 / 2 = 15`.

> [!why]
> **Why the formulas are true.** Write the sum twice, once forwards and once backwards: `S = 1 + 2 + ⋯ + n` and `S = n + (n − 1) + ⋯ + 1`. Add the two lines column by column. Every column adds to `n + 1`, and there are `n` columns, so `2S = n(n + 1)`. That is the staircase picture in algebra. For the geometric sum, write `S = a + ar + ⋯ + ar^(m−1)`. Multiply by `r` to get `rS = ar + ar² + ⋯ + ar^m`. Subtract: all middle terms cancel, leaving `rS − S = ar^m − a`, so `S = a(r^m − 1) / (r − 1)`. Check on `3 + 6 + 12 + 24`: here `a = 3`, `r = 2`, `m = 4`, and `3 · 15 / 1 = 45`, which is right. For the squares formula, the cleanest proof is by induction, which [[MTH-02]] teaches. Test it for `n = 3`: `1 + 4 + 9 = 14` and `3 · 4 · 7 / 6 = 14`.

### Writing them without losing half or overflowing

Two things go wrong when you type these formulas in C++.

**Order of operations.** The product `n(n + 1)` is always even, so dividing by `2` at the end is exact. But dividing *before* multiplying, as in `n / 2 * (n + 1)`, rounds down when `n` is odd. For `n = 7` it gives `3 · 8 = 24` instead of `28`. Multiply first and divide last, or halve whichever of `n` and `n + 1` is even.

**Overflow.** For `n = 3 · 10^9`, `n(n + 1)` is about `9 · 10^18`, right at the limit of `long long`, and for slightly larger `n` it overflows although the final sum still fits. Halving the even factor first keeps the intermediate value at the size of the answer.

{{code: MTH-01/snippets.cpp region=sum-safe}}

The squares formula is more delicate. The product `n(n + 1)(2n + 1)` is about `2n³`, which passes `9.2 · 10^18` once `n` is above roughly `1.6 · 10^6`. For larger `n` multiply in `__int128`, as the helper above does. The tests check it against a loop for `n = 2 · 10^6`.

For a result *modulo* a prime, do not divide at the end. Halve the even factor first, then take the remainder, or multiply by the modular inverse of `2` (the topic of [[NT-03]]).

### Sums of multiples

The numbers `d, 2d, 3d, …, kd`, with `k = n / d`, are the multiples of `d` up to `n`. They form an arithmetic progression, and their sum is `d · (1 + 2 + ⋯ + k) = d · k(k + 1) / 2`.

{{code: MTH-01/snippets.cpp region=sum-multiples}}

This is the missing half of the counting formula from [[MTH-01.01]]: the count of multiples is `n / d`, and the sum of them is the code above.

### Worked example 1: the first hundred, and the first billion

The legend says the young Gauss added `1` to `100` in seconds. The pairs are `1 + 100`, `2 + 99`, …, `50 + 51`: fifty pairs of `101`, so `5050`.

For `n = 10^9` the same formula gives `10^9 · (10^9 + 1) / 2 = 500 000 000 500 000 000`, about `5 · 10^17`. This fits in `long long` with a factor of about eighteen to spare. The loop would need a billion steps. The formula needs one multiplication. The test file asserts this exact value.

### Worked example 2: three progressions

1. **Arithmetic:** `3 + 7 + 11 + 15`. Here `a = 3`, `d = 4`, `m = 4`. The sum is `4 · (6 + 12) / 2 = 36`. Check: `(3 + 15) · 4 / 2 = 36`, and by hand `3 + 7 = 10`, `10 + 11 = 21`, `21 + 15 = 36`.
2. **Geometric:** `3 + 6 + 12 + 24`, the same example as in the proof. The sum is `45`.
3. **Powers of two:** `1 + 2 + 4 + ⋯ + 512`. There are `10` terms, `a = 1`, `r = 2`, so the sum is `2^10 − 1 = 1023`. This one reappears constantly. It says that `1 + 2 + ⋯ + 2^(m−1) = 2^m − 1`: the sum of all the smaller powers of two is one less than the next.

### Example problem: numbers divisible by 3 or 5

Find the sum of all numbers below `1000` that are divisible by `3` or by `5`. That means the numbers up to `999`.

1. Multiples of `3` up to `999`: `k = 333`, sum `3 · 333 · 334 / 2 = 3 · 55 611 = 166 833`.
2. Multiples of `5` up to `999`: `k = 199`, sum `5 · 199 · 200 / 2 = 5 · 19 900 = 99 500`.
3. Numbers divisible by both `3` and `5` are the multiples of `15`, and they were counted twice. Up to `999`: `k = 66`, sum `15 · 66 · 67 / 2 = 15 · 2211 = 33 165`.
4. Add the first two and subtract the third: `166 833 + 99 500 − 33 165 = 233 168`.

A loop over `1 … 999` gives the same total, and the test file asserts it. For `n = 10^9` only the formula survives. The overlap step is the lcm from [[MTH-01.06]], and it is why the capped lcm of [[MTH-01.07]] matters: when `lcm(a, b) > n`, the overlap is zero and the third term vanishes.

### Where these sums hide in running time

Counting loop steps is summing. A double loop `for i in 1..n, for j in i+1..n` runs `(n − 1) + (n − 2) + ⋯ + 1 = n(n − 1) / 2` times. Every pair of distinct items is visited once, which is the handshake count of [[LNG-08]]. A loop `for i, for j = i; j <= n; j += i` runs `n/1 + n/2 + ⋯ + n/n` times, which is `n` times the harmonic sum, about `n ln n`. The bound `log₂ n + 1` for the harmonic sum has a one-line proof: replace each `1/k` by `1/2^j`, where `2^j` is the largest power of two at most `k`. Terms group into `log₂ n + 1` blocks of total at most `1` each.

### What it costs

Every formula in this section is `O(1)` time and memory. The cost that matters is the cost of *not* using them: an `O(n)` loop for `n = 10^9` is too slow, and an `O(n²)` double loop is slower still.

### Common mistakes

> [!watch]
> **Writing** `n / 2 * (n + 1)`. Symptom: answers are wrong for odd `n`. Cause: `n / 2` rounds down before the multiplication. Fix: multiply first, `n * (n + 1) / 2`, or halve the even factor.

> [!watch]
> **Letting** `n * (n + 1)` **overflow.** Symptom: negative or tiny sums for `n` above about `3 · 10^9`. Cause: the product passes `9.2 · 10^18`. Fix: halve the even factor first, or use `__int128`.

> [!watch]
> **Using** `int` **for** `n * n`. Symptom: wrong results from `n = 46 341` upwards. Cause: `int` overflows at `2.1 · 10^9`. Fix: use `long long` for the sum and its factors.

> [!watch]
> **Counting the terms wrongly in a range.** Symptom: the sum of `a … b` is off by one term. Cause: the count is `b − a + 1`, not `b − a`. Fix: draw the smallest case, `a = b`, which has one term.

> [!watch]
> **Using** `pow(2, m)` **for the geometric sum.** Symptom: the last digits are wrong for large `m`. Cause: `pow` returns a `double`, which holds only about 16 digits. Fix: use `1LL << m` for powers of two, and loops or fast powers for other bases.

> [!watch]
> **Using the geometric formula with ratio** `1`. Symptom: division by zero. Cause: `r − 1 = 0`. Fix: the sum of `m` terms equal to `a` is `m · a`; handle it before the formula.

> [!watch]
> **Choosing a type for powers of two.** With 64-bit `long long`, the largest positive power of two you can store is `1LL << 62`. Use `1ULL << 63` for the next power. Shifting either 64-bit type by 64 is undefined. Check the exponent before shifting.

### A bigger example: pairs of equal sum

You have the numbers `1 … n` and want to know whether they can be split into two groups of equal total. The total is `n(n + 1) / 2`, and each group needs half of it, so the total must be even. That happens exactly when `n(n + 1)` is divisible by `4`, which means `n` or `n + 1` is a multiple of `4`. For `n = 7` the total is `28` and the split works (`{7, 6, 1}` against `{5, 4, 3, 2}`). For `n = 5` the total is `15`, odd, so no split exists.

The whole feasibility test is one formula and one parity argument ([[MTH-01.03]]). The construction (pick the numbers from the top down greedily) is a separate step, but the answer to "is it possible" needed no search.

### Check yourself

1. **Q1:** What is `1 + 2 + ⋯ + 200`? What is `101 + 102 + ⋯ + 200`?

<details class="answer">
<summary>Show answer</summary>

The first is `200 · 201 / 2 = 20 100`. The second is the first minus `1 + ⋯ + 100`, so `20 100 − 5050 = 15 050`. By the range formula: `(101 + 200) · 100 / 2 = 15 050`.

</details>

2. **Q2:** What is `1² + 2² + ⋯ + 10²`?

<details class="answer">
<summary>Show answer</summary>

`10 · 11 · 21 / 6 = 2310 / 6 = 385`.

</details>

3. **Q3:** Add `5 + 10 + 15 + ⋯ + 500`.

<details class="answer">
<summary>Show answer</summary>

There are `100` terms, the multiples of `5` up to `500`. The sum is `5 · (100 · 101 / 2) = 5 · 5050 = 25 250`.

</details>

4. **Q4:** What is `1 + 3 + 9 + 27 + 81`?

<details class="answer">
<summary>Show answer</summary>

A geometric sum with `a = 1`, `r = 3`, `m = 5`: `(3^5 − 1) / (3 − 1) = 242 / 2 = 121`. Check: `1 + 3 + 9 + 27 + 81 = 121`.

</details>

5. **Q5:** For which `n` does `n * (n + 1)` overflow a `long long`? Roughly what is the safe limit for `n`?

<details class="answer">
<summary>Show answer</summary>

It overflows when `n(n + 1) > 9.22 · 10^18`, which happens at about `n > 3.04 · 10^9`. The final sum is half of the product, so with halving first you are safe up to about `4.3 · 10^9`.

</details>

6. **Q6:** A staircase of blocks has `1, 2, 3, …` blocks per row. You have `100` blocks. How many full rows can you build?

<details class="answer">
<summary>Answer</summary>

`13`. The sum `13 · 14 / 2 = 91` fits, and `14 · 15 / 2 = 105` does not. `9` blocks are left.

</details>

### Variants and extensions

- **Faulhaber's formula.** Each sum `1^k + 2^k + ⋯ + n^k` has a polynomial of degree `k + 1`. The Handbook mentions it and leaves the general form out. For contests, the cases `k = 1, 2, 3` are enough.
- **Prefix sums.** A formula sums a *pattern*. A prefix-sum array sums *arbitrary data*, so you can answer any range sum in `O(1)` after one pass ([[DS-02]]).
- **Telescoping.** If each term is a difference, such as `1/(k(k + 1)) = 1/k − 1/(k + 1)`, the middle terms cancel and the sum collapses to its two ends. More on that in [[MTH-03]].
- **Infinite geometric sums.** If `|r| < 1`, the terms shrink, and the sum of infinitely many is `a / (1 − r)`. Expected-value problems use it.
- **Sums under a modulus.** All the formulas still hold modulo a prime, as long as division is replaced by multiplying with a modular inverse.

### What to practise next

- **Drill 1:** read `n ≤ 10^18` and print `n(n + 1) / 2` using `__int128` and a custom printer.
- **Drill 2:** print the sum of all multiples of `d` up to `n`, for `n, d ≤ 10^9`.
- **Drill 3:** print the sum of all numbers up to `n` that are divisible by `a` or `b`, with the lcm capped.
- **Try online:** `AtCoder ARC 165 A — Sum equals LCM` and the other problems in the Practice panel.

### Quick recap

- `1 + ⋯ + n = n(n + 1) / 2`. Pair the ends, or fit two staircases into a rectangle.
- Squares: `n(n + 1)(2n + 1) / 6`. Cubes: the square of the first sum.
- Arithmetic: terms times average of first and last. Geometric: `a(r^m − 1) / (r − 1)`.
- Multiply first and divide last, or halve the even factor; use `__int128` for the squares formula.
- Sum of multiples of `d` up to `n`: `d · k(k + 1) / 2` with `k = n / d`; combine with the lcm for "or".

---
id: MTH-03.02
title: "Σi and Σi²"
level: L2
hard: false
prereqs: [MTH-03.01]
cues: ["sum of i", "sum of squares", "sum of cubes", "n(n+1)/2", "n(n+1)(2n+1)/6", "closed form", "nested loops", "count of pairs", "count of triples", "divide before multiplying", "overflow in the formula", "range sum of squares", "i squared", "cube of the triangle number", "pyramid of squares"]
---

### Sums that grow by a pattern

The sum `1 + 2 + … + n` is the first one everybody learns. Programs need it constantly, because a pair of nested loops adds up exactly this. The next sum in the family, `1² + 2² + … + n²`, appears when three loops are nested, or when you add the squares of the sizes of groups. Together with the sum of cubes, these are the **power sums**, and they have closed forms.

The closed forms are short:

- `1 + 2 + … + n = n(n + 1)/2`
- `1² + 2² + … + n² = n(n + 1)(2n + 1)/6`
- `1³ + 2³ + … + n³ = (n(n + 1)/2)²`

The third is a surprise: the sum of the first `n` cubes is the **square** of the sum of the first `n` numbers.

This section shows why the first two hold, how to evaluate them without overflow (this is where most programs fail), and how to use them to count pairs and triples.

> [!picture]
> **Everyday picture: a pyramid of square layers.** A market stall stacks blocks in square layers. The top layer is 1 by 1, the next 2 by 2, then 3 by 3, down to `n` by `n`. The number of blocks in layer `i` is `i²`. The whole pyramid holds `1² + 2² + … + n²` blocks. Three such pyramids, fitted together, nearly fill a box of size `n` by `n` by `n`, which is why the sum is close to `n³/3`.
>
> | At the stall | In the maths |
> |---|---|
> | layer number `i` from the top | the index `i` |
> | blocks in layer `i` | `i²` |
> | total blocks in `n` layers | the sum `1² + … + n²` |
> | a full cube of `n³` blocks | about three pyramids |
> | `n(n + 1)(2n + 1)/6` | the exact count, with an extra half-layer on each side |
> | removing the bottom layer | the sum for `n − 1` |

![Four square layers with sides 1, 2, 3 and 4, holding 1, 4, 9 and 16 blocks, 30 in total, which equals n times n plus 1 times 2n plus 1 over 6 for n equal to 4. A note says that for large n the total is close to n cubed over three.](img/pyramid.svg)

### The idea in plain words

**The sum of** `i`. Picture a staircase of blocks with columns of height 1, 2, …, `n`. Place a second staircase upside down next to it. Together they form a rectangle `n` tall and `n + 1` wide, with `n(n + 1)` blocks. One staircase is half: `n(n + 1)/2`. This is the pairing argument of [[MTH-03.01]] seen as area.

**The sum of** `i²`. A neat way to find the formula is to use the sum of `i` itself. Start from the identity

`(i + 1)³ − i³ = 3i² + 3i + 1`.

Add it for `i = 0, 1, …, n`. The left side telescopes: `(n + 1)³ − 0³`. The right side is `3 · (sum of i²) + 3 · (sum of i) + (n + 1)`. Solve for the sum of squares:

`3 · Σi² = (n + 1)³ − 3 · n(n + 1)/2 − (n + 1)`.

After some algebra, `Σi² = n(n + 1)(2n + 1)/6`. The same method, starting from `(i + 1)⁴ − i⁴`, gives the sum of cubes. This is the **perturbation method**: to sum a power, compare the sum of the next power with itself shifted by one.

You can also trust the formula without the algebra, because a polynomial of degree 3 is fixed by four values. The program checks the formula for every `n` up to 2000 against a loop.

Two properties help in practice:

- **Growth.** `Σi ≈ n²/2`, `Σi² ≈ n³/3`, `Σi³ ≈ n⁴/4`. In general the sum of the `k`-th powers is about `n^(k+1)/(k+1)`, like the area under a curve.
- **Divisibility.** The product `n(n + 1)(2n + 1)` is always divisible by 6, so the division is exact. One of `n` and `n + 1` is even, and one of `n`, `n + 1`, `2n + 1` is a multiple of 3.

### The precise version

The three sums in closed form:

{{code: MTH-03/squares.cpp region=power-sums}}

The sum of `i` halves the even one of `n` and `n + 1` first, so no intermediate value passes `n²`. The sum of squares uses `__int128` for the product. The sum of cubes squares the triangular number.

A range of squares is a difference of two prefix sums:

{{code: MTH-03/squares.cpp region=range-sums}}

The prefix form removes the layers below `l`. The sum of squares from `l` to `r` is `F(r) − F(l − 1)`.

The trap is overflow. The sum itself may fit in `long long` while the product `n(n + 1)(2n + 1)` does not:

{{code: MTH-03/squares.cpp region=naive-overflow}}

The safe version divides **before** it multiplies. It halves the even factor, then divides one factor by 3, and only then multiplies the three smaller numbers. The result never exceeds the answer.

Counting pairs and triples is the other use:

{{code: MTH-03/squares.cpp region=pair-counts}}

The count of pairs `i < j` among `n` items is `n(n − 1)/2`, and the count of triples `i < j < k` is `n(n − 1)(n − 2)/6`. These are the sums of `i` and a sum of those, explained below.

{{trace: MTH-03/squares.trace.md}}

The first table shows the three sums for small `n`. For `n = 100` they are 5050, 338350 and 25502500, and the last equals `5050²`. The next table finds the edge: the sum of squares fits in a signed 64-bit integer up to `n = 3,024,616`, but the naive product `n(n + 1)(2n + 1)` overflows already at `n = 1,664,511`. Between those two values, the naive code returns garbage while the answer is representable. The table shows a negative result where the correct value is 1,537,231,040,371,200,256.

### Example 1 · Counting pairs and triples

A coach has 10 players and wants to pick 2 to play a doubles match. How many ways? The number of pairs is `10 · 9/2 = 45`. Where does the sum of `i` come from? The first player can pair with 9 others, the second with the 8 remaining, and so on: `9 + 8 + … + 1 + 0 = 45`.

Triples give a sum of sums. Choose the smallest index `i`, then pairs from those after it. The number of triples is `Σ over i of (n − i choose 2)`, which equals `n(n − 1)(n − 2)/6`. For 10 players, `10 · 9 · 8/6 = 120`. The trace table checks this by running three nested loops: 10 gives 45 and 120, and 100 gives 4950 and 161700.

When a statement says "pairs `(i, j)` with `i < j`" and `n` is up to 2 · 10⁵, a double loop of `2 · 10¹⁰` steps is too slow. The count of **all** pairs is the formula. The skill is to count the pairs that **qualify** by grouping, as in the even-sum pairs of [[NT-01.01]].

### Example 2 · A range of squares

Find the sum of squares from 4 to 6: `16 + 25 + 36 = 77`. By the formula, `F(6) − F(3) = 91 − 14 = 77` ✓.

For a query like `l = 1`, `r = 2,000,000`, a loop takes two million steps. The formula answers in a few operations: 2,666,668,666,667,000,000. This value is a little below 2.67 · 10¹⁸, so it still fits in `long long`, even though the intermediate product `n(n + 1)(2n + 1)` would be about 1.6 · 10¹⁹, which does not.

The lesson is to divide early. Start from the three factors `n`, `n + 1`, `2n + 1`. If `n` is even, halve it, else halve `n + 1`. Then if the first factor is a multiple of 3, divide it by 3. Otherwise try the second, otherwise the third. One of them always works, because among `n`, `n + 1`, `2n + 1` at least one is a multiple of 3. (For `n ≡ 0` take `n`, for `n ≡ 2` take `n + 1`, for `n ≡ 1` take `2n + 1`.)

The final product has three factors each below about `2n`, but because their product is the answer, it fits whenever the answer fits.

### Example 3 · The cube of the triangle

The sum of cubes `1³ + 2³ + 3³ + 4³ = 1 + 8 + 27 + 64 = 100`, and the sum `1 + 2 + 3 + 4 = 10`, whose square is 100. This pattern holds for every `n`, and the trace checks it for `n` from 1 to 100.

A proof by induction is short. Suppose `Σi³ = (n(n + 1)/2)²`. Adding `(n + 1)³` gives `(n + 1)² · (n²/4 + n + 1) = (n + 1)² (n + 2)²/4 = ((n + 1)(n + 2)/2)²`, which is the claim for `n + 1`. For the base case `n = 1`: `1 = 1²`. See [[MTH-02.05]] for the method.

Why care? Some problems sum `i³` or ask for a sum of cubes over a range. A range of cubes is `F(r) − F(l − 1)` with `F(n) = (n(n + 1)/2)²`. This passes the `long long` limit once `n` reaches about 77,936: for `n = 10⁵`, `n(n + 1)/2` is about `5 · 10⁹` and its square is about `2.5 · 10¹⁹`. Use `__int128`, or work modulo a prime.

> [!why]
> **Why the perturbation method finds the formula.** The cube grows by `3i² + 3i + 1` each step. Summing the growth over all steps gives the total growth, `(n + 1)³`, because everything in between cancels, as in [[MTH-03.03]]. So the sum of squares, plus the sum of `i` which we know, plus the count `n + 1` of ones, must add up to `(n + 1)³`. That gives one equation with the unknown sum of squares in it. The same trick works for any power: the next power has an expansion whose top term is the power you are summing.

### What it costs

| Task | Time | Memory |
|---|---|---|
| `Σi`, `Σi²`, `Σi³` by formula | constant | none |
| the same by a loop | `n` | none |
| range of squares by prefix difference | constant | none |
| `q` queries on ranges | `q`, with no preparation | none |
| pairs and triples by formula | constant | none |

The danger is size, not time. Values: `Σi² ≈ n³/3` passes `9.2 · 10¹⁸` at `n ≈ 3.02 · 10⁶`, so up to about 3 million you can keep the answer in `long long` if you divide first. Beyond that, use `__int128` or a modulus. The sum of cubes, about `n⁴/4`, passes the limit at `n = 77,936`.

### Where the picture breaks

- **Layers are whole numbers.** The pyramid has `n` layers. The formula also works for `n = 0`, which gives 0.
- **The pyramid has only square layers.** Layers of other shapes give other sums, for example triangles for the sum of triangular numbers, which is `n(n + 1)(n + 2)/6`.
- **Three pyramids fill a cube only roughly.** The exact count has the extra factor `(n + 1)(2n + 1)/(2n²)`, which tends to 1 but is not exactly 1.
- **A pyramid starts at 1.** Sums that start at 0 add nothing, and sums from `l` need the prefix difference.
- **Pictures do not show overflow.** The pyramid never grows beyond the board, while the integer type does.

### Common mistakes

> [!watch]
> **Multiplying** `n * (n + 1) * (2 * n + 1)` **before dividing.** Symptom: negative or wrong sums for `n` above about 1.6 million. Cause: the product overflows `long long`. Fix: divide early, or use `__int128`.

> [!watch]
> **Dividing too early with integer division.** Symptom: results that are off by a few. Cause: `n / 2 * (n + 1)` is wrong when `n` is odd. Fix: halve the factor that is actually even.

> [!watch]
> **Using** `i` **from 0 and from 1 interchangeably.** Symptom: off-by-one errors in loops that match the formula. Cause: the formula sums from 1. Fix: write down the first and last index and adjust: `Σ from l to r = F(r) − F(l − 1)`.

> [!watch]
> **Using** `int` **for** `n * n`. Symptom: wrong counts for `n` near 50,000. Cause: `n * n` exceeds `2.1 · 10⁹`. Fix: cast to `long long` before multiplying.

> [!watch]
> **Believing the sum of squares is the square of the sum.** Symptom: a wrong formula. Cause: the true statement is about cubes. Fix: check with `n = 2`: `1 + 4 = 5`, while `(1 + 2)² = 9`.

> [!watch]
> **Counting ordered pairs when the problem wants unordered pairs.** Symptom: an answer twice as large. Cause: `n(n − 1)` counts both `(i, j)` and `(j, i)`. Fix: divide by 2.

> [!watch] **Shifting the range without correcting the formula.** Symptom: `5² + … + 10²` is taken as the sum up to 6, "because there are six terms". Cause: the formula always begins at 1. Fix: subtract: `S(10) − S(4) = 385 − 30 = 355`. Take away the sum up to 4, not up to 5.


### Check yourself

1. **Q1:** Find `1² + 2² + … + 12²`.

<details class="answer">
<summary>Show answer</summary>

Use the square-sum formula `F(n) = n(n + 1)(2n + 1)/6`. Substituting `n = 12` gives `12 · 13 · 25 / 6 = 2 · 13 · 25 = 650`.

</details>

2. **Q2:** How many triples `i < j < k` can be picked from 8 items?

<details class="answer">
<summary>Show answer</summary>

There are `8 · 7 · 6` ways to choose three distinct positions in order. Each set of three appears in six orders, and exactly one satisfies `i < j < k`. The count is `8 · 7 · 6 / 6 = 56`.

</details>

3. **Q3:** Find `5² + 6² + … + 10²`.

<details class="answer">
<summary>Show answer</summary>

The prefix `F(10)` includes the squares of 1 through 4 as well. Remove those four terms, keeping the square of 5. This gives `F(10) − F(4) = 385 − 30 = 355`.

</details>

4. **Q4:** What is `1³ + 2³ + … + 10³`?

<details class="answer">
<summary>Show answer</summary>

It is the square of `1 + 2 + … + 10 = 55`, so `55² = 3025`, which matches the trace.

</details>

5. **Q5:** Why does `n * (n + 1) * (2 * n + 1) / 6` give a wrong answer for `n = 2,000,000` in `long long`, even though the true sum fits?

<details class="answer">
<summary>Show answer</summary>

The product `n(n + 1)(2n + 1)` is about `1.6 · 10¹⁹`, above the `long long` limit of `9.2 · 10¹⁸`. It overflows before the division by 6 brings it back down. The sum itself is about `2.67 · 10¹⁸` and fits. Divide the factors first, or use `__int128`.

</details>

6. **Q6:** How many squares of any size are there on a 5 by 5 grid?

<details class="answer">
<summary>Answer</summary>

55. There are `5²` of side 1, `4²` of side 2, down to one of side 5: `25 + 16 + 9 + 4 + 1`.

</details>

### Variants and extensions

- **Sums of higher powers.** The sum of fourth powers has a degree 5 formula. For large powers use falling powers ([[MTH-03.05]]) or Bernoulli numbers.
- **Alternating sums.** `1 − 2 + 3 − 4 + …` is found by pairing neighbours.
- **Weighted sums.** `Σ i · a_i` over an array uses the same idea with prefix sums of `i · a_i`.
- **Sum of triangular numbers.** The sum of `i(i + 1)/2` is `n(n + 1)(n + 2)/6`, the number of triples with repetition allowed.
- **Modular answers.** Under a prime modulus, multiply by the inverse of 6 instead of dividing.
- **Counting by layers.** A triple loop `1 ≤ i ≤ j ≤ k ≤ n` runs `n(n + 1)(n + 2)/6` times.

### What to practise next

- **Drill 1:** by hand, find `1² + … + 9²` and `1³ + … + 9³`, then check with the formulas.
- **Drill 2:** write `rangeSquares(l, r)` and test it against a loop for 1,000 random ranges up to 10,000 ([[CON-03.07]]).
- **Drill 3:** find the largest `n` for which `Σi³` fits in a signed 64-bit integer, using `__int128` to test.

### Quick recap

- `Σi = n(n + 1)/2`, `Σi² = n(n + 1)(2n + 1)/6`, `Σi³ = (n(n + 1)/2)²`.
- The perturbation method gets them: sum `(i + 1)^(k+1) − i^(k+1)` over all `i` and solve for the unknown power sum.
- The sums grow like `n²/2`, `n³/3` and `n⁴/4`.
- Pairs `i < j` number `n(n − 1)/2`, and triples `i < j < k` number `n(n − 1)(n − 2)/6`.
- The product in the formula can overflow while the answer fits, so divide first or use `__int128`.
- A range is `F(r) − F(l − 1)`.

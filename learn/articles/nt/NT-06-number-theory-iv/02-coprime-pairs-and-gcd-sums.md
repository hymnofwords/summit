---
id: NT-06.02
title: "Coprime pairs and gcd sums"
level: L6
hard: false
prereqs: [NT-06.01]
cues: ["count coprime pairs", "gcd sum", "sum of gcd over pairs", "divisor blocks", "equal quotient grouping", "phi as divisor sum"]
---

> [!story] The orchard rows
> A surveyor stands at the corner of a square orchard with a tree at every grid point. Some trees are hidden: the tree at row 4, column 6 stands exactly behind the tree at row 2, column 3.
>
> How many trees can be seen from the corner? A tree is visible when its row and column numbers share no factor. With a hundred thousand rows there are ten billion trees, far too many to test one at a time.

Counting pairs with **gcd exactly 1** is the standard use of Mobius inversion, and summing gcds over all pairs is its standard companion. Both collapse from a double loop into a single sum over possible divisors.

### The picture: equal quotients form blocks

> [!picture] Count multiples, not pairs
> For each `d`, the pairs with both numbers divisible by `d` are counted by two divisions.
>
> | In the orchard | In the sum |
> |---|---|
> | a tree | a pair `(i, j)` |
> | a visible tree | gcd equal to 1 |
> | trees on the sparse grid of step `d` | `(n/d)·(m/d)` pairs |
> | correcting for double counts | the weight `mu(d)` |
> | steps giving equal counts | one block of the sum |

![The number of multiples of d up to n is n/d, rounded down.](img/coprime.svg)

### The idea in plain words

Do not ask each pair for its gcd. Ask each possible divisor `d` how many pairs it divides: exactly `(n/d)·(m/d)`. Then use `mu` to turn "divisible by `d`" into "gcd exactly 1", or use `phi` to add up the gcds.

### A tiny example by hand

All pairs with both numbers from 1 to 6.

> [!pause] Before the table: predict
> Which values of `d` contribute a positive term?

> [!pause] Predict the block
> For `n = 100`, how many different values can `100 // d` take?

<details class="answer">
<summary>Then check</summary>

About `2·sqrt(100) = 20`; here the exact number is 19. Many `d` share a quotient.

</details>

{{trace: NT-06/coprime.trace.md}}

`d = 1` (36 pairs) and `d = 6` (1 pair). `d = 2, 3, 5` subtract 9, 4 and 1, and `d = 4` has weight zero.

### The precise version

**Coprime pairs:** the answer is the sum over `d` from 1 to `min(n, m)` of `mu(d)·(n/d)·(m/d)`. With prefix sums `M` of `mu`, all `d` in a block `[d, last]` with the same two quotients are added at once, where `last = min(n/(n/d), m/(m/d))`. **Gcd sum:** every number `g` equals the sum of `phi(e)` over `e` dividing `g`, so the sum of `gcd(i, j)` is the sum over `e` of `phi(e)·(n/e)·(m/e)`.

{{code: NT-06/coprime.teach.cpp region=solve}}

Rules to remember:

1. **Block end** is `n/(n/d)`, the largest divisor with the same quotient.
2. **Take the smaller of the two ends** when there are two quotients.
3. **Multiply in 64 bits;** cast before the product.
4. **Use** `mu` **for gcd exactly 1,** `phi` for the sum of gcds.

### Why it works

**In one breath.** Swap the order of summation: instead of pairs then divisors, sum divisors then pairs.

**In more detail.** **Coprime.** By the key fact of the previous lesson, the indicator of `gcd(i, j) = 1` is the sum of `mu(d)` over `d` dividing the gcd, which means over `d` dividing both `i` and `j`. Summing over all pairs and swapping the sums, each `d` is counted once for every pair it divides: `(n/d)·(m/d)` times.

**Gcd sum.** Among the fractions `1/g, 2/g, ..., g/g`, the number with reduced denominator `e` is `phi(e)`, and every `e` dividing `g` occurs. So `g` is the sum of `phi(e)` over its divisors. Replace `gcd(i, j)` by that sum and swap as before.

**Blocks.** For a quotient `q = n/d`, the divisors with that quotient are the integers from `d` to `n/q`. So the loop jumps from one quotient to the next, and there are at most `2 sqrt(n)` of them.

**Check on the tiny example.** For `n = m = 6`: `36 - 9 - 4 - 1 + 1 = 23` visible trees. ✓

### What it costs

Sieving `mu` or `phi` up to `L` is `O(L)` once. Afterwards each coprime query with blocks is `O(sqrt n + sqrt m)`, so `10^4` queries with `n` up to `10^7` take about `10^8` simple steps. The gcd sum as written is `O(min(n, m))` per query; it can use blocks too with prefix sums of `phi`.

| quantity | largest size for `n = m = 10^6` |
|:---|:---|
| pairs | `10^12`, needs 64 bits |
| coprime pairs | about `0.61·10^12` |
| gcd sum | around `10^13` |

A direct double loop at this size would be `10^12` gcd computations.

### Example problem E1: visible trees and total gcd

> **Problem.** For given `n` and `m`, print the number of coprime pairs `(i, j)` with `i ≤ n`, `j ≤ m`, and the sum of `gcd(i, j)` over all such pairs.
>
> Limits: `n, m ≤ 60` in the tests; `10^6` and beyond in contests.
>
> Example: `n = m = 2`: pairs `(1,1), (1,2), (2,1)` are coprime, so 3, and the gcd sum is 5.

**Plan.** Prefix sums of `mu` with blocks for the first, a loop over `phi` for the second.

**Testing.** Both numbers were compared with the double loop for every test.

**Contest version.**

{{code: NT-06/coprime.contest.cpp region=snippet}}

### Why the block end formula is right

Let `q = n // d`. We want the largest `x` with `n // x = q`, which is the largest `x` with `x·q ≤ n`, that is `n // q`. Since `q ≥ 1` inside the loop (`d ≤ n`), there is no division by zero. With two quotients `n // d` and `m // d`, the pair stays constant up to the earlier of the two block ends. The number of blocks is then at most about `2(sqrt n + sqrt m)`.

### Density

The share of coprime pairs tends to `6/π²`, about 0.6079. It is a quick sanity check for large answers: for `n = m = 1000` expect about 608,000. The reason is that the chance both numbers avoid a common prime `p` is `1 - 1/p²`, and the product over all primes is `6/π²`.

### Gcd exactly k

Pairs with gcd exactly `k` are coprime pairs after dividing everything by `k`: call `pairs(n/k, m/k)`. For a range `a ≤ i ≤ b`, combine four such calls by inclusion–exclusion. This single reduction solves a large family of problems.

### Sum of lcm

The sum of `lcm(i, j)` uses `lcm = i·j/g`. Fixing `g` and writing `i = g·x`, `j = g·y` with `x, y` coprime gives the sum of `g·x·y`. Applying Mobius to the coprimality leaves a sum of `mu(d)·d²` times products of triangular numbers. The structure is the same: swap sums until every inner part is a closed form.

### Pairs from a given list

If the numbers come from an array rather than `1..n`, `(n/d)` is replaced by `cnt[d]`, the count of array values divisible by `d`, obtained by looping over multiples of `d`. The coprime pairs are then the sum of `mu(d)` times `cnt[d]·(cnt[d] - 1)/2`, in `O(L log L)` where `L` is the largest value.

### Worked example on a list

The list `2, 3, 4, 9`: counts of multiples of 1, 2, 3 are 4, 2, 2, and 0 or 1 for the rest. Pairs: `6·1 - 1 - 1 = 4`, the pairs `(2,3), (2,9), (3,4), (4,9)`, and `d = 6` contributes nothing. ✓

### Worked example: the sum of all least common multiples

Take all ordered pairs from 1 to 4. What do their lcms add up to?

**First way: by gcd.** Write `i = g·x`, `j = g·y` with coprime `x, y`. Then the lcm is `g·x·y`.

- `g = 1`: the sum of `x·y` over coprime pairs up to 4. All pairs give `10 · 10 = 100`. Pairs with both even give `6 · 6 = 36`, the pair `(3, 3)` gives 9. So `100 - 36 - 9 = 55`.
- `g = 2`: coprime pairs up to 2 give `9 - 4 = 5`. Times 2 is 10.
- `g = 3` and `g = 4`: only the pair `(1, 1)`. That gives 3 and 4.

Total `55 + 10 + 3 + 4 = 72`.

**Second way: collect by one number.** Every subtraction above also has a block form. Let `S(k) = 1 + … + k`, and put `T = g·d`. The answer becomes `sum of h(T) · S(n/T) · S(m/T)`, where `h(T) = T` times the product of `(1 - p)` over the primes `p` of `T`.

| `T` | 1 | 2 | 3 | 4 |
|:---|:---:|:---:|:---:|:---:|
| `h(T)` | 1 | -2 | -6 | -4 |
| `S(4/T)²` | 100 | 9 | 1 | 1 |

`100 - 18 - 6 - 4 = 72`. ✓ The function `h` is multiplicative, so the linear sieve delivers it, and with its prefix sums each question costs only `O(√n)`.

**The lesson.** Two nested sums over `g` and `d` that depend only on `n/(g·d)` can always be joined into one sum over `T = g·d`. That is the step which turns a solution with `n` steps per question into one with `√n`.

### Which blocks does a question have?

For `n = 10` and `m = 7` the pairs of quotients change at `d = 1, 2, 3, 4, 6`, and from 8 on the second quotient is 0:

`d = 1: (10, 7)`, `2: (5, 3)`, `3: (3, 2)`, `4 to 5: (2, 1)`, `6 to 7: (1, 1)`.

With `M(1), M(2), …, M(7) = 1, 0, -1, -1, -2, -1, -2`, the block sums of `mu` are `1, -1, -1, -1, 0`. So the number of coprime pairs is `70 - 15 - 6 - 2 + 0 = 47`. There are at most `2√n + 2√m` blocks, since each quotient changes at most `2√` times.

### Where the picture breaks

> [!picture] Where the orchard differs
> The grid is only a picture.
>
> | The picture says | What to remember |
> |---|---|
> | look along each sight line | count multiples instead |
> | a square orchard | `n` and `m` may differ |
> | trees are visible or not | the gcd sum weighs every pair |
> | the corner tree | pairs start at 1, not 0 |

### Mistakes and misconceptions

> [!watch] Multiplying the quotients in `int`
> For `n = m = 100,000` the first term is 10^10. The product is computed in `int` and overflows, even if the total is `long long`. Convert one factor first.

> [!watch] Using only `n` for the end of the block
> For `n = 6`, `m = 10` and `d = 4`, `6 / 4 = 1` stays the same up to 6. But `10 / 4 = 2` falls to 1 at `d = 6`. A block up to 6 counts too many pairs. The end is the smaller of the two: 5.

> [!watch] Going up to the larger bound
> With `n = 6` and `d = 7` the quotient is 0. It adds nothing, but the end of the block is `n / 0`, and the program crashes. Stop at `min(n, m)`.

> [!watch] Using one `mu` value for a whole block
> In the block 4 to 5, `mu` is 0 and -1. If you multiply the count by `mu[5]` or by `mu[4]`, the other is lost. The block needs the sum `M[5] - M[3]`. Build the prefix sums once.

> [!watch] Counting pairs without order
> For 1 to 3 there are 7 ordered coprime pairs, but 4 unordered ones. Half of 7 is not whole, because (1,1) is its own mirror. For coprime pairs use `(x + 1) / 2`. For a gcd sum over `i < j`, remove the diagonal `1 + … + n` first, then halve.

> [!watch] Using `mu` for the sum of the gcds
> For numbers up to 2 the gcds are 1, 1, 1, 2, with sum 5. The weights `phi` give `1 · 4 + 1 · 1 = 5`. The weights `mu` give `4 - 1 = 3`, which is the number of coprime pairs. The weight decides which question you answer.

> [!watch] A sieve that is too short or too long
> For pairs with `a ≤ 10^6` and `b ≤ 10^3` only common divisors up to 10^3 occur, so a table up to the smaller limit is enough. But if another question has both limits at 10^6, it reads outside. Take the largest **smaller limit** of all questions.

### Check yourself

**1. Predict.** Coprime pairs with `n = 1`, `m = 10`.

<details class="answer">
<summary>gcd with 1</summary>

10. The number 1 is coprime to everything.

</details>

**2. Compute by hand.** Coprime pairs with `n = m = 3`.

<details class="answer">
<summary>Terms d = 1, 2, 3</summary>

9 - 1 - 1 = 7.

</details>

**3. True or false.** There are about `2·sqrt(n)` distinct values of `n // d`.

<details class="answer">
<summary>Small d or small quotient</summary>

True. For `d` up to `√n` there are at most `√n` values, and beyond that the quotient itself is below `√n`.

</details>

**4. Find the bug.** `last = n / (n / d); total += mu[d] * (n/d) * (m/d);`

<details class="answer">
<summary>What is added?</summary>

Within a block `mu[d]` changes, so the prefix sum over the whole block is needed, not a single value. And the block ends where `n/d` **or** `m/d` changes, whichever is earlier.

</details>

**5. What changes if....** you want gcd exactly 5?

<details class="answer">
<summary>Divide</summary>

Both numbers are multiples of 5. Divide by 5 and count coprime pairs: `pairs(n / 5, m / 5)`.

</details>

**6. Explain it back.** Why is `g` the sum of `phi` over its divisors?

<details class="answer">
<summary>Fractions</summary>

Reduce the fractions `1/g, 2/g, …, g/g`. Each one gets a denominator `d` that divides `g`, and exactly `phi(d)` of them get this one. All together there are `g`.

</details>

**7. Estimate.** Coprime pairs for `n = m = 100`, roughly?

<details class="answer">
<summary>Density</summary>

About `6/π² · 10,000 ≈ 6,079`. The exact value is 6,087, so the estimate is already good for small limits.

</details>

### Change one thing

Count coprime **triples** up to `n`. Predict. The same argument gives the sum of `mu(d)·(n/d)³`, and blocks still apply.

### Variants and extensions

- **Gcd exactly `k`.** Divide both limits by `k` and count coprime pairs.
- **Any rectangle.** Four counts from 1 with signs +, −, −, +, as with prefix sums ([[DS-05.01]]).
- **Pairs from an array.** Let `c(d)` be the number of multiples of `d` in the array. Then use `c(d)²` or `C(c(d), 2)` in place of `⌊n/d⌋²`.
- **Sum of lcm.** Swap the sums once more, so that a sum over `d·μ(d)` stays inside ([[NT-08.01]]).

### What to practise next

- Compute the 10 by 10 case by hand with blocks.
- Add prefix sums of `phi` to make the gcd sum `O(sqrt n)`.
- Continue with the `phi` sieve.

### Quick recap

- Ask each divisor, not each pair.
- `mu` for coprime, `phi` for gcd sum.
- Equal quotients form blocks.
- 64-bit products.

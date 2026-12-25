---
id: NT-08.01
title: "Möbius inversion and sums of multiplicative functions"
level: L8
hard: false
prereqs: [ALG-04]
cues: ["Mobius inversion", "sum of gcd", "coprime pairs", "multiplicative function prefix sum", "divisor switching", "sum of totient"]
---

> [!story] The tiled courtyard
> A surveyor stands at the corner of a square courtyard laid with posts at every whole step. From the corner, a post is visible only when no nearer post lies on the same line. The surveyor wants to know how many posts are visible, and also the total number of posts that each line of sight passes through.
>
> Walking every line takes all week. Instead the surveyor counts the posts on the coarse grids: every second step, every third step, and so on, and combines those easy square counts with a sign.

Many questions about pairs of numbers turn into sums over a **common divisor**. Counting pairs divisible by `d` is easy; **Mobius inversion** and **totients** turn those easy counts into the counts we want.

### The picture: coarse grids inside a fine one

> [!picture] Count by the common divisor
> Pairs divisible by d form a smaller square of side n divided by d.
>
> | In the courtyard | In the program |
> |---|---|
> | a post | a pair (i, j) |
> | visible post | coprime pair |
> | every d-th step | pairs divisible by d |
> | adding and removing grids | the Mobius sign |
> | posts on one line | the gcd |

![Easy counts first, then a weighted combination.](img/gcdsum.svg)

### The idea in plain words

The number of pairs with both entries divisible by `d` is `(n/d)^2` with integer division. A condition on the gcd is rewritten as a sum over its divisors, then the two sums are exchanged.

### A tiny example by hand

`n = 4`: pairs with entries from 1 to 4.

> [!pause] Before the table: predict
> How many are coprime?

> [!pause] Predict first
> Why is there no correction for `d = 4`?

<details class="answer">
<summary>Then check</summary>

Pairs divisible by 4 were already removed with those divisible by 2; the sign for 4 is zero.

</details>

{{trace: NT-08/gcdsum.trace.md}}

`16·1 - 4 - 1 + 0 = 11`: all pairs, minus those divisible by 2, minus those divisible by 3.

### The precise version

`mu(d)` is 0 when a square divides `d`, else `(-1)` to the number of primes. `sum of mu(d) over d dividing g` is 1 when `g = 1` and 0 otherwise. `sum of phi(d) over d dividing g` equals `g`. So coprime pairs are `sum mu(d) (n/d)^2` and the gcd total is `sum phi(d) (n/d)^2`.

{{code: NT-08/gcdsum.teach.cpp region=solve}}

Rules to remember:

1. **Write the condition as a divisor sum.**
2. **Swap the order of summation.**
3. **Sieve once** for all `d`.
4. **Use 64-bit** for squares.

### Why it works

**In one breath.** A pair is counted once for every common divisor, so weights on divisors decide exactly what each pair contributes.

**In more detail.** Take the coprime count. It is the sum over pairs of `[gcd = 1]`. Replace the bracket by the sum of `mu(d)` over divisors `d` of the gcd. A divisor of the gcd is exactly a number dividing both entries. Swapping sums gives, for each `d`, `mu(d)` times the number of pairs with both entries divisible by `d`, which is `(n/d)^2`. The gcd total follows the same way from the identity that `phi` summed over the divisors of `g` gives `g`.

**Check on the tiny example.** For `n = 4` the totient sum is `16 + 4 + 2·1 + 2·1 = 24`, and adding the gcds of all sixteen pairs gives 24. ✓

### What it costs

A sieve in `O(n log log n)` and one linear pass.

| n | work |
|:---|:---|
| 10^7 | under a second |
| 10^11 | needs sublinear prefix sums |

### Example problem E1: visible posts

> **Problem.** For `1 ≤ i, j ≤ n` print the number of coprime pairs and the sum of `gcd(i, j)`.
>
> Limits: `n ≤ 150` in the tests, `10^7` with the sieve.
>
> Example: `n = 1` gives `1 1`.

**Plan.** One sieve for both functions, then two sums.

**Testing.** Compared with the double loop over all pairs.

**Contest version.**

{{code: NT-08/gcdsum.contest.cpp region=snippet}}

### Grouping equal quotients

The value `n/d` takes only about `2·sqrt(n)` different values. For all `d` from `l` to `r = n / (n / l)` it is the same, so the sum becomes `(n/l)^2` times the sum of `mu` or `phi` over the block. With prefix sums one query costs `O(sqrt(n))`, which matters when there are many queries: sieve once, then answer each `n` in a few thousand steps.

### When the sieve is too small

If `n` is `10^11`, a sieve is impossible. The prefix sums of `mu` and `phi` have their own recursion. Because `phi` summed over divisors gives the identity function, the sum of `Phi(n/d)` over `d` equals `n(n+1)/2`, so `Phi(n) = n(n+1)/2 - sum over d ≥ 2 of Phi(n/d)`. Sieve up to about `n^(2/3)`, memoise the rest, and the total work is about `n^(2/3)`.

### A second worked example

Sum of `lcm(i, n)` for `i` from 1 to `n`. Write `lcm = i·n / gcd`. Group by `g = gcd(i, n)`: the indices with that gcd are `g·k` with `k` coprime to `n/g`. The sum of numbers up to `m` coprime to `m` is `m·phi(m)/2` for `m > 1`, and 1 for `m = 1`. So the answer is `n/2` times the sum over divisors `m` of `n` of `m·phi(m)`, plus `n/2`. For `n = 6` the divisors give `1·1 + 2·1 + 3·2 + 6·2 = 21`, so the sum is `3·(21 + 1) = 66`, and directly `6 + 6 + 6 + 12 + 30 + 6 = 66`.

### The harmonic bound

Looping over every `d` and then over its multiples costs `n/1 + n/2 + ...`, about `n ln n`. That is often enough. To count subsequences or array elements with gcd exactly `g`, count those divisible by `g`, then subtract the exact counts of `2g`, `3g` and so on, going from large `g` to small. This is Mobius inversion without ever naming the function, and it works for any quantity that can be counted for "divisible by g".

### Recognising the pattern

Look for the words coprime, gcd equal to, or a sum over all pairs of some function of the gcd. Also look for a value bound around `10^6` while the array length is similar: that bound is there so that loops over multiples fit. Write the answer as a sum over the gcd value, replace the awkward part by a divisor sum, swap, and check the new formula against the brute force for `n` up to 100.

### Dirichlet convolution

The operation `(f * g)(n) = sum of f(d) g(n/d)` is what hides behind all of this. `mu` is the inverse of the constant 1, and `phi` is `mu` convolved with the identity. For a multiplicative function the values are fixed by the values at prime powers, so a linear sieve can compute any of them. When a new function appears, compute it on prime powers by hand and let the sieve extend it.

### Choosing between the two weights

For a test on the gcd, such as equal to 1 or equal to `k`, reach for `mu`. For the value of the gcd itself summed up, reach for `phi`. For a power of the gcd, convolve that power with `mu` once and use the result as the weight; the rest of the program does not change.

### Where the picture breaks

> [!picture] Where the courtyard differs
> Posts are only in one quadrant.
>
> | The picture says | What to remember |
> |---|---|
> | a visible post | the pair (1, 1) and both axes need care |
> | square courtyard | two bounds use two quotients |
> | counting grids once | signs can be negative |
> | any line | only whole points |

### Mistakes and misconceptions

> [!watch] Giving 4 or 12 a sign of its own
> For `n = 4` the pair (4, 4) was already removed with the pairs divisible by 2. With `mu(4) = 1` you add it back and get 12 instead of 11 coprime pairs. A square factor means `mu = 0`: these pairs have been dealt with.

> [!watch] Mixing up ordered and unordered pairs
> For `n = 2` the ordered coprime pairs are (1,1), (1,2), (2,1): three. The unordered ones are two, and `3 / 2` gives 1. The pair (1,1) is its own mirror. So the unordered count is `(ordered + 1) / 2`.

> [!watch] Squaring the quotient in `int`
> For `n = 100,000` and `d = 1` the square is 10^10, but an `int` ends near 2·10^9. The sum then turns negative, or worse, looks plausible. Store the quotient in `long long` before you multiply.

> [!watch] Using one bound for two ranges
> With `i` up to 6 and `j` up to 2, multiples of 3 give `2 · 0 = 0` pairs. Squaring `6/3` would count 4 pairs that do not exist. Multiply `(n/d) · (m/d)`, and let `d` run to the smaller bound.

> [!watch] A wrong end for the block of equal quotients
> For `n = 10` and `l = 4` the quotient is 2, and it stays 2 up to 5. The end is `n / (n / l) = 10 / 2 = 5`. Writing `n / l = 2` gives an end before the start, and the loop never ends.

> [!watch] Running the sieve for every query
> A sieve up to 10^6 takes about 10 ms. For 10^4 queries that is 100 seconds. The table `mu` does not depend on the query: build it once for the largest `n`, with prefix sums, and only read afterwards.

> [!watch] Starting the totients at 0
> The sieve multiplies each entry by `(1 - 1/p)`. From 0 everything stays 0. From 1, integer division `1 / 2 · 1` also destroys the value. Start with `phi[i] = i`, then `phi[i] -= phi[i] / p` for each prime `p`.

### Check yourself

**1. Predict.** mu of 30.

<details class="answer">
<summary>Three primes</summary>

`-1`. The number `30 = 2 · 3 · 5` has three different primes, and three is odd.

</details>

**2. True or false.** mu of 12 is 0.

<details class="answer">
<summary>A square divides it</summary>

True. `12 = 4 · 3` contains the square 4.

</details>

**3. Find the bug.** coprime += mu[d] * (n / d).

<details class="answer">
<summary>Pairs</summary>

Pairs have two numbers, and both must be multiples of `d`. That gives `(n/d) · (n/d)` pairs, so the quotient must be squared.

</details>

**4. What changes if....** i from 1 to n and j from 1 to m?

<details class="answer">
<summary>Two sides</summary>

Multiply `n/d` by `m/d`, since `i` and `j` have different limits. The sum ends at the smaller one, because after it one factor is 0.

</details>

**5. Compute by hand.** Coprime pairs for n = 3.

<details class="answer">
<summary>All minus multiples</summary>

9 - 1 - 1 = 7.

</details>

**6. Explain it back.** Why can sums be swapped?

<details class="answer">
<summary>Finite</summary>

Each pair and divisor is counted once either way.

</details>

**7. Cost.** n = 10^6 with 10^4 queries?

<details class="answer">
<summary>Blocks</summary>

Sieve once up to 10^6 and add up the prefix sums. Each question then has about `2 · √(10^6) = 2,000` blocks, together 20 million steps.

</details>

### A contest walk-through

Suppose an array holds `10^5` values up to `10^6` and the question is how many pairs are coprime. Let `cnt[v]` be how often each value occurs. For every `d`, add the counts of its multiples to get `c(d)`, the number of elements divisible by `d`. Then the number of unordered coprime pairs is the sum over `d` of `mu(d) · c(d)(c(d) - 1)/2`. The harmonic loop costs about fourteen million steps. Ones are handled automatically: a value 1 is only a multiple of `d = 1`, so it pairs with everything. To ask instead for triples with gcd one, replace the pair count by `C(c(d), 3)`; nothing else changes. That single line of difference is the reason to learn the method in this general form rather than memorise one formula.

### Reading the program line by line

The first loop runs over candidates `p` and skips those already marked composite, so its body runs once per prime. Inside, every multiple of `p` is marked, has its `mu` sign flipped and has its totient reduced by the fraction `1/p`. A number with three different primes is therefore flipped three times and ends at `-1`. The second inner loop sets `mu` to zero for multiples of `p^2`, and that zero is never undone, because flipping zero leaves zero. The totient line divides before nothing is lost: `phi[m]` still carries the factor `p` at that moment, so `phi[m] / p` is exact.

The last loop is the whole answer. For each `d` it takes `q = n/d`, the number of multiples of `d` up to `n`, and adds the weighted square. Nothing else about pairs is ever touched, which is why the running time does not depend on the number of pairs.

### Checking your own formula

Before trusting a derived sum, print both sides for `n` from 1 to 30. A wrong sign shows at `n = 2`, a missing square factor at `n = 4`, and a bad treatment of three primes only at `n = 30`. This is why the random tests above go well past 30. When the two disagree, find the smallest `n` that fails and list which pairs each `d` claims; the bug is usually a diagonal pair counted twice or a bound that should have used the second limit.

### What the densities say

For large `n` the fraction of coprime pairs tends to `6 / pi^2`, about `0.608`. It is a cheap sanity check: if the program prints half the square or nine tenths of it, the weights are wrong. The gcd total grows like a constant times `n^2 log n`, so for `n = 10^7` it is near `10^15`, far beyond 32 bits but safe in 64.

### Change one thing

Count pairs whose gcd is exactly `k`. Predict. Replace `n` by `n/k` in the coprime formula.

### Variants and extensions

- **Sum of lcm.** `Σ lcm(i, j) = Σ_d d · Σ (i'·j')` over coprime `i', j' ≤ n/d`. The coprime sum comes from `μ`.
- **Triples.** For `gcd(a, b, c)` use `⌊n/d⌋³` in place of the square.
- **Exact gcd over an array.** Count the multiples of `d` in the array first, then subtract from large `d` to small ([[NT-05.05]]).
- **Beyond the sieve.** Prefix sums of `φ` and `μ` need only about `N^(2/3)` steps ([[NT-07.05]]).

### What to practise next

- Derive the sum of lcm on paper.
- Code the block version.
- Continue with logarithms and remainders.

### Quick recap

- Condition becomes divisor sum.
- Swap the sums.
- mu for tests, phi for values.
- Blocks for many queries.

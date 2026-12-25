---
id: NT-05.04
title: "The Möbius function and counting coprime pairs (intro)"
level: L5
hard: false
prereqs: [NT-05.03]
cues: ["count coprime pairs", "gcd equals 1", "Mobius inversion", "mu function", "visible lattice points", "inclusion exclusion over primes", "count pairs with gcd k"]
---

> [!story] The orchard
> Trees stand at every whole-number point of a square field. From the corner, a tree is visible only if no other tree stands directly between. The gardener wants the number of visible trees among the first million columns and rows.
>
> A tree at `(4, 6)` hides behind the tree at `(2, 3)`. Visible trees are exactly the points whose coordinates share no factor.

Counting coprime pairs directly takes `n^2` gcd computations. Inclusion–exclusion over primes does it in `O(n)`, and the **Möbius function** `mu` is the bookkeeper that holds the signs.

### The picture: removing shaded grids

> [!picture] Sieving a chessboard
> Start with all cells. Shade those where both coordinates are even, both multiples of 3, both multiples of 5. Cells shaded twice, such as multiples of 6, were removed twice, so add them back once.
>
> | On the board | In the formula |
> |---|---|
> | all cells | `d = 1`, sign `+1` |
> | cells both divisible by `p` | `d = p`, sign `-1` |
> | by two primes | `d = p q`, sign `+1` |
> | by a repeated prime | already counted, sign `0` |
> | visible cells | the alternating total |

![A four by four grid showing each cell's gcd; cells with gcd 1 are highlighted.](img/coprime.svg)

### The idea in plain words

**Count pairs divisible by** `d`**.** In `1..n` by `1..m`, there are `(n/d)(m/d)` pairs both divisible by `d` (integer division). Combine these counts with signs so that only pairs with gcd exactly 1 remain.

**The signs are** `mu(d)`**:** `+1` for `d` with an even number of distinct primes, `-1` for odd, `0` if a square divides `d`.

### A tiny example by hand

All pairs with both sides from 1 to 4.

> [!pause] Before the table: predict
> How many of the 16 pairs have both numbers even?

{{trace: NT-05/coprime.trace.md}}

The four pairs with both even are removed, the one pair `(3,3)` too. The pair `(4,4)` was removed once by the prime 2; `mu(4) = 0` so it is not removed again. Total `11`.

### The precise version

**The key identity.** `sum of mu(d)` over divisors `d` of `x` is `1` if `x = 1` and `0` otherwise.

**Count.**
`#{gcd = 1} = sum over pairs of [gcd = 1] = sum over pairs of sum over d dividing gcd of mu(d)`
`= sum over d of mu(d) * (n/d) * (m/d)`.

**Computing** `mu`**.** Either the linear sieve of [[NT-05.03]], or the loop that subtracts: start with `mu[1] = 1`, and for each `d`, subtract `mu[d]` from every proper multiple.

{{code: NT-05/coprime.teach.cpp region=solve}}

Rules to remember:

1. `d` **runs up to** `min(n, m)`**.**
2. **Use 64-bit totals:** `10^6 * 10^6 = 10^12`.
3. `(n/d)` **is integer division.**
4. `mu(d) = 0` terms can be skipped.

### Why it works

**In one breath.** Each pair is counted with total weight `sum of mu(d)` over divisors of its gcd, which is 1 for gcd 1 and 0 otherwise.

**Proof of the identity.** Let `x > 1` have distinct primes `p_1 .. p_t`. Only squarefree divisors have non-zero `mu`, and they correspond to subsets of the primes. A subset of size `s` gives `(-1)^s`. The number of such subsets is `C(t, s)`, so the sum is `sum of C(t,s)(-1)^s = (1 - 1)^t = 0`. For `x = 1`, the only divisor is 1.

**Swapping the sums.** A pair contributes `sum_{d | gcd} mu(d)`. Summing over pairs first and over `d` afterwards: for a fixed `d`, the pairs with `d` dividing both number `(n/d)(m/d)`.

**Check on the tiny example.** `16 - 4 - 1 = 11`. ✓

### What it costs

The loop version takes `O(N log N)` to build `mu` and `O(min(n,m))` per query. For many queries, note that `n/d` takes only about `2 sqrt(n)` different values, so prefix sums of `mu` give `O(sqrt n)` per query.

| method | per query | precompute |
|:---|:---|:---|
| gcd every pair | `O(n m log)` | none |
| Möbius sum | `O(min(n,m))` | `O(N log N)` |
| with block grouping | `O(sqrt n)` | prefix sums of `mu` |

### Example problem E1: the gardener

> **Problem.** Count pairs `(i, j)` with `1 ≤ i ≤ n`, `1 ≤ j ≤ m` and `gcd(i, j) = 1`.
>
> Limits: `1 ≤ n, m ≤ 10^6`.
>
> Example: `4 4` gives `11`.

**Plan.** Build `mu`, then the sum.

**Testing.** The program was compared with a double loop using `gcd` up to 120.

**Contest version.**

{{code: NT-05/coprime.contest.cpp region=snippet}}

### Variations from the same formula

**gcd exactly** `g`**.** Divide both ranges by `g` and count coprime pairs: `sum_d mu(d) (n/(g d)) (m/(g d))`.

**Unordered pairs** with `i < j` from `1..n`: take `(coprime(n,n) - 1) / 2`, since only `(1,1)` lies on the diagonal. For `n = 4` that is `5`: `(1,2),(1,3),(1,4),(2,3),(3,4)`.

**Triples** with `gcd = 1`: replace the product of two floors by three.

**Numbers in** `[1, x]` **coprime to a given** `k`**:** sum `mu(d) * (x/d)` over divisors `d` of `k`. For `k = 6, x = 10`: `10 - 5 - 3 + 1 = 3`: the numbers `1, 5, 7`.

### Möbius inversion in one line

If `F(d) = sum of f over multiples of d`, then `f(d) = sum over multiples m of d of mu(m/d) F(m)`. Here `F(d)` is easy to count, "divisible by `d`", while `f(d)`, "gcd exactly `d`", is wanted. The next section shows a way to do the same subtraction without naming `mu` at all.

### Worked example: visible points and density

For large `n`, the fraction of coprime pairs tends to `6/π^2`, about `0.6079`. For `n = 4` it is `11/16 = 0.69`; for `n = 100` it is `6087/10000`. If your program returns something far from `0.608` for large `n`, something is wrong.

### Worked example: three questions with small numbers

**How many numbers up to 100 are coprime to 30?** The divisors of 30 with `mu` not zero are all eight:

`100 - 50 - 33 - 20 + 16 + 10 + 6 - 3 = 26`.

The signs belong to `1; 2, 3, 5; 6, 10, 15; 30`. In every block of 30 there are `phi(30) = 8` such numbers. Three blocks give 24, and up to 100 come 91 and 97. Together 26. ✓

**How many ordered pairs from 1 to 10 have gcd exactly 3?** Divide by 3: pairs from 1 to 3 with gcd 1. That is `9 - 1 - 1 = 7`. They are `(3,3), (3,6), (3,9), (6,3), (6,9), (9,3), (9,6)`. ✓

**What is the sum of all gcds of pairs from 1 to 4?** One could count each gcd by itself. It is shorter with `phi`. Since `g = sum of phi(d)` over the divisors of `g`, each `d` counts for every pair in which it divides both:

`sum of phi(d) · (4/d)²`, rounded down, is `1·16 + 1·4 + 2·1 + 2·1 = 24`.

Check: 11 pairs with gcd 1, three with 2, one with 3, one with 4: `11 + 6 + 3 + 4 = 24`. ✓

### Sums of mu without a sieve

For block grouping you need `M(n) = mu(1) + … + mu(n)`. For `n = 10^10` no sieve goes that far. But there is a recurrence. The number 1 is the only one whose divisors have the `mu`-sum 1, all others have 0. Add this over all numbers up to `n` and group by the cofactor:

`M(n) = 1 - (M(n/2) + M(n/3) + … + M(n/n))`, with rounding down.

**By hand for** `n = 10`. The quotients are 5, 3, 2, 2, 1, 1, 1, 1, 1. With `M(5) = -2`, `M(3) = -1`, `M(2) = 0`, `M(1) = 1`:

`M(10) = 1 - (-2 - 1 + 0 + 0 + 5) = -1`. ✓ It matches the table.

Equal quotients are handled as a block, and results are stored. If you sieve the values up to about `n^(2/3)` and use the recurrence only above that, the work is about `n^(2/3)`. For `10^10` that means some 5 million numbers in the sieve. The same trick works for sums of `phi`, with `n(n+1)/2` in place of the 1.

### How to find such a formula yourself

1. Write the condition "gcd = 1" as a sum: `sum of mu(d)` over all `d` that divide both numbers.
2. Swap the sums: first `d`, then the numbers divisible by `d`.
3. The inner sum is now without condition. Usually it is a product of simple counts.

If you get stuck in step 3, the condition was replaced too early or too late. Write it down for `n = 4` and compare with a list.

### Where the picture breaks

> [!picture] Where the shading stops working
> The method counts over all pairs in ranges.
>
> | The picture says | What to remember |
> |---|---|
> | ranges start at 1 | a window `[l, r]` needs differences of floors |
> | every point counts once | pairs drawn from a list of values need frequency counts, next section |
> | the board is finite | for `n = 10^10`, sieving up to `n` is impossible |
> | primes shade independently | with a condition like lcm, a different function appears |

### Mistakes and misconceptions

> [!watch] Taking −1 for all numbers that are not prime
> `μ(6) = +1`, because 6 has two different primes. `μ(12) = 0`, because 4 divides it. `μ(30) = −1`, for three primes. Count the different primes for the sign, and test for squares first.

> [!watch] Overflow in `(n/d) · (m/d)`
> For `n = m = 100,000` the term for `d = 1` is 10^10. If both quotients are `int`, the product overflows before it is added to a 64-bit total. Write `1LL * (n / d) * (m / d)`.

> [!watch] Looping d to max(n,m)
> Beyond `min` the product is 0; it is harmless but `mu` may be too small.

> [!watch] Counting (i, j) and (j, i) as one pair
> For 1 to 2 the formula gives 3: (1,1), (1,2), (2,1). If the statement means unordered pairs, the answer is 2. The formula always counts ordered pairs. Convert with `(count + 1) / 2`, because only (1,1) is its own mirror.

> [!watch] Building `mu` again for each query
> 10^4 queries times a sieve of 10^6 is 10^10 steps. The table is the same for all. Build it once up to the largest bound; each query then only sums.

> [!watch] Believing that coprime means "both prime"
> 8 and 9 are coprime, although neither is prime. 3 and 3 are both prime and not coprime. The question is only whether a prime divides **both** numbers. Test with `gcd(a, b) == 1`.

> [!watch] Starting again from zero for "gcd exactly g"
> For pairs up to 4 with gcd 2, you may try to change the signs. Simpler: divide both numbers by 2. Then you count coprime pairs up to `4 / 2 = 2`, and there are 3: (2,2), (2,4), (4,2). Replace `n` by `n / g` and use the same formula.

### Check yourself

**1. Predict.** Coprime ordered pairs in `1..2`.

<details class="answer">
<summary>All but (2,2)</summary>

`3`: all four pairs except (2, 2).

</details>

**2. True or false.** `mu(12) = 1`.

<details class="answer">
<summary>Square</summary>

False: `4` divides `12`, so `0`.

</details>

**3. Find the bug.** `total += mu[d] * (n / d) * (m / d);` with `int` types.

<details class="answer">
<summary>Width</summary>

The product overflows in 32 bits, since all factors are `int`. Write `1LL * mu[d] * (n / d) * (m / d)`.

</details>

**4. What changes if...** `i` ranges over `[1, n]` and `j` must be coprime to `i` and at most `i`?

<details class="answer">
<summary>Totient</summary>

For each `i` exactly `phi(i)` numbers up to `i` are coprime to it. So the answer is the sum of `phi(i)` for `i = 1` to `n`, and no Möbius sum is needed.

</details>

**5. Compute by hand.** Coprime pairs in `1..3`.

<details class="answer">
<summary>9 - 1 - 1</summary>

`7`. Of nine pairs, (2, 2) and (3, 3) have a common factor.

</details>

**6. Explain it back.** Why does `mu` vanish on squares?

<details class="answer">
<summary>Already counted</summary>

Whoever is divisible by `p²` was already removed with the multiples of `p`. The condition `p²` says nothing new, so it gets the weight 0.

</details>

### Worked example: block grouping

Take `n = m = 10`. The values of `10 / d` are `10, 5, 3, 2, 2, 1, 1, 1, 1, 1` for `d = 1..10`. So `d = 4, 5` share the value 2 and `d = 6..10` share the value 1. Each block needs one multiplication: `(M(last) - M(first - 1)) * (n/d) * (m/d)`, where `M` is the prefix sum of `mu`.

With `M(1..10) = 1, 0, -1, -1, -2, -1, -2, -2, -2, -1`, the blocks give `1*100 + (-1)*25 + (-1)*9 + (-2 - (-1))*4 + (-1 - (-2))*1 = 100 - 25 - 9 - 4 + 1 = 63`. A direct count of coprime pairs in `1..10` gives `63`. ✓

The next block end after `d` is `min(n / (n/d), m / (m/d))`. That single line is the whole technique.

### Another question with the same tool

"How many pairs `(i, j)` have `gcd(i, j)` squarefree?" Write the indicator of squarefree gcd as `sum of h(d)` over divisors `d` of the gcd, sieve `h` by the subtracting loop, and apply the same floor formula. The method is: express the property as a sum over divisors, then swap the sums.

### Common numbers to test

`n = 1`: 1 pair. `n = 2`: 3. `n = 3`: 7. `n = 4`: 11. `n = 5`: 19. `n = 10`: 63. `n = 100`: 6087. Keep them as assertions.

### Change one thing

Count pairs with `gcd` prime. Predict the sum. Add the gcd-exactly formula over all primes `p`: `sum over p of coprime(n/p, m/p)`.

### Variants and extensions

- **Many queries.** With prefix sums of `μ`, equal values of `⌊n/d⌋` form blocks. A query costs about `√n` ([[NT-04.07]]).
- **Sums of lcm.** Use `lcm = a·b/gcd`, split by the gcd, and the same blocks appear ([[NT-08.01]]).
- **Three or more numbers.** For coprime triples, sum `μ(d)·⌊n/d⌋³`. Each further number adds one factor.
- **Behind it.** `μ` is the inverse of the constant function 1 under Dirichlet convolution ([[NT-06.04]]).

### What to practise next

- Extend the table to `n = 6`.
- Code the gcd-exactly version.
- Continue with counting by divisors.

### Quick recap

- `mu`: signs of inclusion–exclusion over primes.
- `sum_{d|x} mu(d) = [x = 1]`.
- Coprime pairs `= sum mu(d)(n/d)(m/d)`.
- Use 64 bits.


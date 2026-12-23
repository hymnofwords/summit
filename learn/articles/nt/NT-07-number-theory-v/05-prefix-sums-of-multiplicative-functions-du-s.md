---
id: NT-07.05
title: "Prefix sums of multiplicative functions (Du's sieve, Min_25 and Lucy overview)"
level: L7
hard: false
prereqs: [NT-07.04]
cues: ["Du's sieve", "Min_25 sieve", "Lucy DP", "prefix sum of multiplicative function", "sum of phi up to 10^11", "quotient blocks"]
---

> [!story] The accountant and the thick ledger
> An accountant is to add up a value for each number from 1 to 10^11. Writing down all values is out of the question: a hundred billion lines. But the values have a structure. They are built from the prime factors. And the accountant knows some **sums** that are very easy, such as `1 + 2 + … + n`.
>
> The idea: relate the difficult sum to an easy one. In the relation the same difficult sum appears again, but only for much smaller limits. And there are surprisingly few of these limits.

### The picture: few different shelves

> [!picture] n divided by d takes few values
> The numbers `n/d`, rounded down, for `d = 1, 2, 3, …`: at first they fall quickly, and then the same value appears again and again.
>
> | In the office | In the program |
> |---|---|
> | the thick ledger up to `n` | the prefix sum `Φ(n)` |
> | smaller ledgers | `Φ(⌊n/d⌋)` |
> | the shelf with the ledgers done so far | `memo` |
> | the small ledgers, written in full | the sieve up to `limit` |
> | all `d` that need the same ledger | the block from `l` to `r` |

![Small values come from a normal sieve, large ones from the recursion](img/dusieve.svg)

### The idea in plain words

Every number `m` is the sum of `φ(t)` over its divisors `t`. Add this up over all `m ≤ n`: on one side stands `1 + 2 + … + n`. On the other side stands the sum of `Φ(⌊n/d⌋)` over all `d`. The term for `d = 1` is what we want. All the others have smaller limits.

### A tiny example by hand

Let `Φ(n) = φ(1) + … + φ(n)`. For `n = 6`:

{{trace: NT-07/dusieve.trace.md}}

Check: `φ = 1, 1, 2, 2, 4, 2`, with the sum 12. ✓

> [!pause] Predict first
> Which smaller values are needed for `Φ(10)`?
>
> <details class="answer">
> <summary>Answer</summary>
>
> `⌊10/d⌋` for `d = 2 … 10`: 5, 3, 2, 2, 1, 1, 1, 1, 1. So `Φ(5), Φ(3), Φ(2), Φ(1)`.
>
> </details>

Where does the 21 come from? For every `m`, the values `φ(d)` over all divisors `d` of `m` add up to `m`. So `Φ(6/1) + Φ(6/2) + … + Φ(6/6)`, each quotient rounded down, equals `1 + 2 + … + 6 = 21`. The first term is `Φ(6)`, the one we want. All others are known already, so take them away: `21 − 4 − 2 − 3 = 12`.

### The precise version

`Φ(n) = n(n + 1)/2 − Σ for d = 2 … n of Φ(⌊n/d⌋)`.

1. Compute `φ` up to a limit with a sieve, and its prefix sums.
2. For larger `n` use the formula. Group all `d` with the same quotient: from `l` the block reaches to `r = n / (n / l)`.
3. Store each result.

{{code: NT-07/dusieve.teach.cpp region=solve}}

### Why it works

**The sum over divisors.** `Σ over t | m of φ(t) = m`. Reason: divide the fractions `1/m, 2/m, …, m/m` into groups by their reduced denominator `t`. Each group has `φ(t)` fractions.

**Adding up.** `n(n + 1)/2 = Σ for m ≤ n of Σ over t | m of φ(t)`. Write `m = t·d`. For a fixed `d`, `t` runs from 1 to `⌊n/d⌋`. That gives `Φ(⌊n/d⌋)`.

**Few different arguments.** `⌊n/d⌋` has at most `2√n` different values. And `⌊⌊n/a⌋/b⌋ = ⌊n/(ab)⌋`. So the recursion never leaves this set, however deep it goes.

**In one breath.** An easy sum is spread over all quotients, and the largest one is solved for.

**Check on the tiny example.** `21 − 4 − 2 − 3 = 12`. ✓

### What it costs

A value `Φ(m)` costs about `2√m` steps. Without a sieve, all of them together cost `O(n^(3/4))`. With a sieve up to about `n^(2/3)`, only arguments `n/d` with `d ≤ n^(1/3)` remain, and the total is `O(n^(2/3))`. For `n = 10^11`: a sieve up to about `2·10^7` and some `10^7` steps for the rest. That takes about a second.

### Example problem E1: the ledger

> **Problem.** Print `φ(1) + … + φ(n)`. A limit for the sieve is given as well.
>
> Limits in the local tests: `n ≤ 3000`. In real problems up to `10^11`.
>
> Example: `n = 6` gives 12, with any sieve limit.

**From first reading to a plan.** `n = 10^7`: linear sieve. `n = 10^11`: too large for a sieve, too small for a formula. This gap between `10^9` and `10^12` is typical for methods with `n^(2/3)`.

**Testing.** All `φ` values by factoring. The sieve limit varies between 1 and more than `n`, so that both paths of the program are used.

{{code: NT-07/dusieve.contest.cpp region=snippet}}

**Take care for real sizes:** for `n = 10^11` the product `n·(n + 1)` is about `10^22` and does not fit into 64 bits. There the statement asks for a result modulo a prime. Then divide the even one of the two factors by 2 first, reduce both, and multiply.

### The general recipe

Du's sieve needs, for a function `f`, a second function `g` such that the sums of `g` and of `f * g` are easy. Here `(f * g)(m) = Σ over d | m of f(m/d)·g(d)` is the Dirichlet convolution ([[NT-06.04]]). Then

`g(1)·F(n) = Σ for m ≤ n of (f * g)(m) − Σ for d = 2 … n of g(d)·F(⌊n/d⌋)`.

| `f` | `g` | `f * g` | sum of `f * g` |
|---|---|---|---|
| `φ` | 1 | `m` | `n(n + 1)/2` |
| `μ` | 1 | 1 for `m = 1`, otherwise 0 | 1 |
| `m·φ(m)` | `m` | `m²` | `n(n + 1)(2n + 1)/6` |
| number of divisors | — | not needed: `Σ ⌊n/d⌋` directly | |

For `μ`: `M(n) = 1 − Σ for d ≥ 2 of M(⌊n/d⌋)`. With it one counts pairs without a common factor and square-free numbers: there are `Σ for d ≤ √n of μ(d)·⌊n/d²⌋` square-free numbers up to `n`.

> [!pause] Quick check
> Compute `M(4)` with this formula. `μ = 1, −1, −1, 0`.
>
> <details class="answer">
> <summary>Answer</summary>
>
> `M(1) = 1`, `M(2) = 1 − 1 = 0`. `M(4) = 1 − M(2) − M(1) − M(1) = 1 − 0 − 1 − 1 = −1`. ✓ (`1 − 1 − 1 + 0`)
>
> </details>

### Counting primes without listing them (Lucy's method)

How many primes are there up to `n = 10^11`? Imagine the sieve of Eratosthenes, but only its **counts**. Let `S(v)` be the number of integers from 2 to `v` that are still left. At the start `S(v) = v − 1`. Now remove, prime by prime, the numbers with smallest prime factor `p`:

`S(v) = S(v) − (S(⌊v/p⌋) − S(p − 1))` for all `v ≥ p²`.

The bracket counts the cofactors that have no prime factor below `p`. Again only the `2√n` values `⌊n/d⌋` are needed. Go through `v` from large to small, since `S(⌊v/p⌋)` must still be the old value.

**By hand for n = 10.** The values: `v = 10, 5, 3, 2, 1`.

| step | `S(10)` | `S(5)` | `S(3)` | `S(2)` | `S(1)` |
|---|:---:|:---:|:---:|:---:|:---:|
| start | 9 | 4 | 2 | 1 | 0 |
| `p = 2` | `9 − (4 − 0) = 5` | `4 − (1 − 0) = 3` | 2 | 1 | 0 |
| `p = 3` | `5 − (2 − 1) = 4` | 3 | 2 | 1 | 0 |

4 primes: 2, 3, 5, 7. ✓ The cost is `O(n^(3/4)/log n)`, for `10^11` well under a second, with about ten lines of code. With `Σ v` in place of the count, the same method gives the **sum** of the primes.

**How to store the values.** Two arrays of length `√n` are enough. The first holds `S(v)` for `v ≤ √n` at the index `v`. The second holds `S(⌊n/d⌋)` at the index `d`. To find `S(⌊v/p⌋)` for `v = ⌊n/d⌋`, use `⌊n/(d·p)⌋`: if `d·p ≤ √n`, look into the second array at `d·p`, otherwise into the first one. No map, no division more than necessary. The same storage makes Du's sieve several times faster.

### Min_25: sums of any multiplicative function

Suppose `f(p)` is a simple polynomial in `p` for primes, and `f(p^k)` can be computed quickly. First compute the sum of `f` over the **primes** up to each `⌊n/d⌋` with Lucy's method, one power of `p` at a time. Then build the sum over all numbers recursively by the smallest prime factor. For `n` up to about `10^11`, this is fast enough. It works even if no suitable `g` for Du's method is known. It is a tool for rare problems. Know that it exists, and look it up when you need it.

### Where the picture breaks

> [!picture] Where the ledger differs
> The method lives from an easy partner sum.
>
> | The picture suggests | What is true |
> |---|---|
> | any list of values can be summed like this | only functions with a suitable structure on divisors |
> | a larger sieve is always better | memory: 10^8 numbers with 8 bytes are 800 MB |
> | each ledger is needed once | the same one is asked for many times; without `memo` the time explodes |
> | the limits can be anything | only quotients `⌊n/d⌋` of **one** `n`; for many different `n` the work begins anew |

### Mistakes and misconceptions

> [!watch] Overflow in `n(n + 1)/2`
> For `n = 10^10`, `n² = 10^20` is above the 64-bit limit of about `9.2·10^18`. The code here is right up to about `3·10^9`. For larger `n`, compute modulo a prime or in 128 bits.

> [!watch] One step per d
> Without blocks, `Φ(n)` alone costs `n` steps. The jump `r = n / (n / l)` is the heart of the method.

> [!watch] No memory for results
> The recursion then computes `Φ(⌊n/6⌋)` once from `n`, once from `n/2` and once from `n/3`. The number of calls grows enormously.

> [!watch] A sieve limit of √n
> It gives right results, but `n^(3/4)`: for `10^11` that is about `1.8·10^8` in place of `2·10^7`.

> [!watch] A slow map
> `std::map` for some thousand keys is fine. In the hot loop, replace it by an array: index `v` for `v ≤ √n`, and `n/v` for the others.

> [!watch] Going upwards through the values
> In Lucy's method `S(v)` needs the **old** `S(⌊v/p⌋)`. If you go from small to large, this entry has already lost its multiples of `p`. Then too little is subtracted, and numbers such as 8 or 16 stay in. The count of "primes" comes out too large. Go from large to small.

> [!watch] Beginning the sum at `d = 1`
> The term for `d = 1` is `Φ(⌊n/1⌋) = Φ(n)`, the very value you want to compute. The function calls itself with the same number until the stack is full. Move this term to the left side, and begin at `d = 2`.

### Check yourself

**1. Compute by hand.** `Φ(5)` with the recursion.

<details class="answer">
<summary>Answer</summary>

`15 − Φ(2) − 3·Φ(1) = 15 − 2 − 3 = 10`. Direct: `1 + 1 + 2 + 2 + 4 = 10` ✓.

</details>

**2. Predict.** How many different values has `⌊100/d⌋`?

<details class="answer">
<summary>Answer</summary>

19. For `d ≤ 10` ten different ones, and the values 1 to 9 for larger `d`.

</details>

**3. True or false.** The number of pairs `(a, b)` with `1 ≤ a, b ≤ n` and no common factor is `2Φ(n) − 1`.

<details class="answer">
<summary>Answer</summary>

True. Pairs with `a ≤ b`: `Φ(n)`. The same for `a ≥ b`. The pair (1, 1) was counted twice.

</details>

**4. Compute by hand.** The number of square-free integers up to 20.

<details class="answer">
<summary>Answer</summary>

`20 − 5 − 2 = 13`: `d = 2` removes 5, `d = 3` removes 2; `d = 4` has `μ = 0`.

</details>

**5. Find the bug.** For the sum of `μ`, a learner uses `n(n + 1)/2` as the easy sum.

<details class="answer">
<summary>Answer</summary>

That belongs to `φ`. For `μ` the easy sum is 1, since `Σ over t | m of μ(t)` is 0 for `m > 1`.

</details>

**6. What changes if.** there are 1,000 different `n` up to 10^7?

<details class="answer">
<summary>Answer</summary>

A single linear sieve with prefix sums answers all of them. Du's method is for few, very large `n`.

</details>

**7. Explain it back.** Why does the recursion stay inside `2√n` values?

<details class="answer">
<summary>Answer</summary>

Dividing twice with rounding is the same as dividing once by the product. So each argument is `⌊n/k⌋` for some `k`.

</details>

### Change one thing

You want the sum of `φ` only over the **odd** numbers up to `n`. Predict a way.

Let `O(n)` be this sum. Even numbers are `2m`: `φ(2m) = φ(m)` for odd `m` and `2φ(m)` for even `m`. So `Φ(n) = O(n) + O(n/2) + 2·(Φ(n/2) − O(n/2))`. Solve for `O(n)`: `O(n) = Φ(n) − 2Φ(n/2) + O(n/2)`. That is a short recursion over `n, n/2, n/4, …`, and all needed values of `Φ` are in the memory anyway.

### Quick recap

- Find a partner function whose sums are easy.
- Large sum = easy sum − the same sum for all smaller quotients.
- `2√n` different arguments, blocks of equal quotients, a sieve up to `n^(2/3)`.
- Lucy: counts of the sieve for all quotients give the number and the sum of the primes.
- Min_25 extends this to other multiplicative functions.

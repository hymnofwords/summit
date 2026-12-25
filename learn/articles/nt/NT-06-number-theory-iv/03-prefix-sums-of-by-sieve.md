---
id: NT-06.03
title: "Prefix sums of φ by sieve"
level: L6
hard: false
prereqs: [NT-06.02]
cues: ["sum of Euler phi up to n", "linear sieve for multiplicative function", "prefix sums of phi", "count reduced fractions", "Farey sequence length"]
---

> [!story] The fraction cabinet
> A collector files every fraction between 0 and 1 whose denominator is at most `n`, each exactly once in lowest terms. `2/4` is not filed because `1/2` is already there.
>
> How large must the cabinet be for `n` up to a million? Writing every pair and testing its gcd means half a trillion tests. Yet the number of new fractions with denominator `i` is exactly Euler's `phi(i)`, so the cabinet size is a running total of `phi`.

Many problems need `phi(i)` for **every** `i` up to `n`, and then sums over ranges. A **linear sieve** computes all values in one pass, writing each number exactly once.

### The picture: each number written once

> [!picture] One writer per number
> Every composite is produced by its smallest prime times what remains.
>
> | In the cabinet | In the sieve |
> |---|---|
> | a drawer for denominator `i` | `phi(i)` |
> | the running count of folders | `prefix[i]` |
> | making a new drawer from an old one | setting `phi[i*p]` from `phi[i]` |
> | one clerk per drawer | the smallest prime of `i*p` |
> | a drawer nobody made | a prime |

![Stopping at the smallest prime of i guarantees one writer per composite.](img/phi.svg)

### The idea in plain words

`phi` is **multiplicative**, so the value at `i·p` follows from the value at `i`. If `p` already divides `i`, the new factor scales the value by `p`; if `p` is new to `i`, it scales by `p - 1`. Visit every `i` once and extend it by every prime up to its smallest prime factor.

### A tiny example by hand

The sieve from 1 to 10.

> [!pause] Before the table: predict
> Which entries are filled when `i = 5` is processed?

> [!pause] Predict the rule
> For `i = 6` and `p = 3`, is the pair used?

<details class="answer">
<summary>Then check</summary>

No. The loop for `i = 6` stops after `p = 2`, because 2 divides 6. The number 18 is made later from `i = 9` and `p = 2`.

</details>

{{trace: NT-06/phi.trace.md}}

`phi(10)`, from `5·2`. `phi(15)` and `phi(25)` are beyond the limit.

### The precise version

`phi[i] == 0` when `i` is reached means nothing wrote it, so `i` is prime and `phi[i] = i - 1`. Then for primes `p` in increasing order with `i·p ≤ n`: if `p` divides `i`, set `phi[i·p] = phi[i]·p` and stop; otherwise set `phi[i·p] = phi[i]·(p - 1)`. The running sum is accumulated as soon as `phi[i]` is final.

{{code: NT-06/phi.teach.cpp region=solve}}

Rules to remember:

1. **Break right after the prime that divides** `i`**.**
2. **Scale by** `p` for a repeated prime, **by** `p - 1` for a new one.
3. **Prefix sums need 64 bits** from `n` near 100,000 on.
4. `phi(1) = 1`**.**

### Why it works

**In one breath.** Every composite `c` is written exactly once, when `p` is its smallest prime and `i = c/p`.

**In more detail.** **One writer.** Let `c` be composite with smallest prime `p`, and `i = c/p`. All primes of `i` are at least `p`, so the loop for `i` reaches `p` before it breaks. Any other split `c = i'·q` with a larger prime `q` has `p` dividing `i'`, so that loop breaks at `p` before reaching `q`. So exactly one pair writes `c`, and since `i < c`, `phi[i]` is already final.

**The values.** `phi(c) = c` times the product of `(1 - 1/q)` over distinct primes `q` of `c`. If `p` divides `i`, the set of primes is unchanged and `c` is `p` times `i`, so the value scales by `p`. If not, one more factor `(1 - 1/p)` appears, and `p(1 - 1/p) = p - 1`.

**Check on the tiny example.** The prefix sum reaches 32 at 10: `1+1+2+2+4+2+6+4+6+4`. ✓

### What it costs

`O(n)` time, because each composite is written once and each `i` breaks at its smallest prime. Memory: one `int` array, one list of primes and the 64-bit prefix array, about 16 bytes per number, so 160 MB at `n = 10^7`.

| `n` | primes below | prefix sum, about |
|---:|---:|---:|
| 1,000 | 168 | 304,000 |
| 1,000,000 | 78,498 | `3.04·10^11` |
| 10,000,000 | 664,579 | `3.04·10^13` |

The prefix sum grows like `3n²/π²`.

### Example problem E1: cabinet sizes

> **Problem.** Answer `q` questions: the value of `phi(1) + ... + phi(n)`.
>
> Limits: `q ≤ 6` and `n ≤ 200` in the tests; `n` up to `10^7` in practice.
>
> Example: `n = 4` gives `1 + 1 + 2 + 2 = 6`.

**Plan.** Sieve once up to the largest question, then look up.

**Testing.** Each value was compared with counting coprime pairs `j ≤ i` directly.

**Contest version.**

{{code: NT-06/phi.contest.cpp region=snippet}}

### The Farey cabinet

The number of reduced fractions in the closed interval from 0 to 1 with denominator at most `n` is one plus the prefix sum: the extra one is for `0/1`. The same total counts coprime ordered pairs: there are `2·Φ(n) - 1` pairs in an `n × n` square, because each pair below the diagonal has a mirror above it and `(1,1)` sits on it. This links the sieve to the previous lesson and gives a check between the two programs.

### Any multiplicative function

The same sieve computes `mu`, the number of divisors, the sum of divisors and many more. Keep, for each `i`, the power of its smallest prime, `low[i]`. When `p` is new, `f(i·p) = f(i)·f(p)`. When `p` repeats, split `i·p` into `low[i]·p` and the rest, which are coprime, so the value is their product. Only the values at prime powers have to be supplied by hand.

### Beyond the sieve

For `n` around `10^10` an array is impossible. Since the sum of `Φ(n/d)` over all `d` from 1 to `n` equals `n(n+1)/2` (it counts all pairs `j ≤ i` by their gcd), we get `Φ(n) = n(n+1)/2` minus the sum of `Φ(n/d)` for `d` from 2 to `n`. The quotients `n/d` take few distinct values, so group them into blocks, recurse, and remember results in a hash map. With a sieve up to about `n^(2/3)` for the small arguments the total is near `O(n^(2/3))`. This technique is described here and not coded or tested in this topic.

### Worked example of the recursion

`Φ(4) = 10 - Φ(2) - Φ(1) - Φ(1)`, where the terms are for `d = 2, 3, 4`. With `Φ(2) = 2` and `Φ(1) = 1` this gives `10 - 4 = 6`. ✓

### Range sums

Once the prefix array exists, the sum of `phi(i)` for `a ≤ i ≤ b` is `prefix[b] - prefix[a-1]`. Prefix sums of `mu`, called the Mertens function, are what made the block method of the previous lesson work, and they are built the same way from the same sieve. When you meet a sum over `d` whose other factor depends on `n/d`, the two ingredients are always: a sieve for the multiplicative part, and its prefix sums for the blocks.

### Worked example: the sublinear sum with blocks

Let us compute `Φ(10)` without a sieve. The formula is

`Φ(n) = n(n+1)/2 - (Φ(n/2) + Φ(n/3) + … + Φ(n/n))`.

For `n = 10` the quotients for `d = 2` to `10` are `5, 3, 2, 2, 1, 1, 1, 1, 1`. Equal ones form blocks: `5` once, `3` once, `2` twice, `1` five times.

- `Φ(1) = 1`, `Φ(2) = 3 - 1 = 2`, `Φ(3) = 6 - 1 - 1 = 4`.
- `Φ(5) = 15 - (Φ(2) + 3·Φ(1)) = 15 - 5 = 10`.
- `Φ(10) = 55 - (10 + 4 + 2·2 + 5·1) = 55 - 23 = 32`. ✓

Only the values `n/d` ever appear, and there are at most `2√n` of them. Store them in two arrays: one for arguments up to `√n`, one for `n/d` with `d ≤ √n`. That is quicker than a hash table.

Without a sieve the work is about `n^(3/4)`. If you sieve the first `n^(2/3)` values and use the formula only for the larger ones, it falls to about `n^(2/3)`. For `n = 10^10` this means some 5 million sieve entries and a few million steps more: well under a second.

### Walking through the Farey fractions

The reduced fractions from 0 to 1 with denominators up to 5, in order:

`0/1, 1/5, 1/4, 1/3, 2/5, 1/2, 3/5, 2/3, 3/4, 4/5, 1/1`.

There are 11, that is `1 + Φ(5)`. ✓ You can produce the next one from the last two **without sorting**. If `a/b` and `c/d` are neighbours, let `k = (n + b) / d`, rounded down. The next fraction is `(k·c - a) / (k·d - b)`.

From `1/4` and `1/3`: `k = (5 + 4) / 3 = 3`, next `(3 - 1) / (9 - 4) = 2/5`. ✓ From `1/3` and `2/5`: `k = (5 + 3) / 5 = 1`, next `(2 - 1) / (5 - 3) = 1/2`. ✓

Two neighbours always satisfy `b·c - a·d = 1`. For `1/3` and `2/5`: `3·2 - 1·5 = 1`. That is a good test of your code.

For the `k`-th fraction with `n` up to `10^5` and huge `k`, listing takes too long. Then count: how many reduced fractions are at most `x`? Let `A(d)` be `floor(x·d)` minus all `A` of the proper divisors of `d`. That is the same "subtract the multiples" as with the shelves in [[NT-05.05]]. With this count, search for `x`.

### Storage for large sieves

A sieve up to `10^7` with `phi` as `int` and the prefix sums as `long long` takes 120 MB. Often the memory limit is 256 MB, so it fits. If not, do not store `phi` separately: write the prefix sums over it, and get a single value back by subtraction. The largest prefix sum for `10^7` is about `3n²/π²`, so `3·10^13`. An `int` would overflow long before.

### Where the picture breaks

> [!picture] Where the cabinet differs
> Drawers are filled out of order.
>
> | The picture says | What to remember |
> |---|---|
> | file fractions one by one | only their counts are computed |
> | one clerk per drawer | the smallest prime decides the writer |
> | drawers are filled in order | `phi[i*p]` is written long before `i*p` is reached |
> | a finite cabinet | memory limits `n` to about `10^7` or `10^8` |

### Mistakes and misconceptions

> [!watch] Leaving out the `break`
> Then 12 is written from `i = 6` and again from `i = 4` with `p = 3`. The values of `phi` stay right, because the rule asks only whether `p` divides `i`. But the work is no longer linear, and a table of smallest primes would be overwritten. Stop after the first `p` that divides `i`.

> [!watch] Using `p - 1` when `p` already divides `i`
> From 2 to 4: 2 divides 2, so the factor is 2 and `phi(4) = 2`. With `p - 1 = 1` you get 1, although both 1 and 3 are coprime to 4. Only a **new** prime brings `p - 1`.

> [!watch] Starting the loop at 1
> "`phi[i] == 0` means prime" is true for 1 at the start as well. Then 1 enters the list of primes, every number is divisible by it, and the inner loop stops at once. All composites look like primes. Set `phi[1] = 1` and begin at 2.

> [!watch] `i * p` close to the limit of `int`
> The first product beyond the bound may be nearly twice as large as `N`. For `N` above about 10^9, or for the test `i * i`, `int` wraps to a negative number, and `<= N` is true. Multiply as `long long`.

> [!watch] 32-bit prefix sums
> The sum of `phi` up to `n` is about `0.304 · n²`. It passes 2^31 near `n = 84,000`. The first entries are right, so small tests do not show it. Store the sums in `long long`.

> [!watch] Sieving for each query
> A sieve to 10^6 costs about 10 ms. For 10^5 queries that is a quarter of an hour. Read all queries first, sieve once up to the largest one, and answer each from the prefix array.

> [!watch] An array of size `n`
> The index `n` itself is used, so `n + 1` places are needed. With size `n` the last value lands in foreign memory. Often nothing happens for years, and then one test crashes.

### Check yourself

**1. Predict.** `phi(9)` from `phi(3)`.

<details class="answer">
<summary>Repeated prime</summary>

`phi(3)·3 = 6`.

</details>

**2. Predict.** `phi(15)` from `phi(5)`.

<details class="answer">
<summary>New prime 3</summary>

`phi(5)·2 = 8`; the writer is `i = 5`, `p = 3`.

</details>

**3. True or false.** The sieve writes `phi(12)` from `i = 4`, `p = 3`.

<details class="answer">
<summary>Smallest prime of 12</summary>

False, from `i = 6`, `p = 2`.

</details>

**4. Find the bug.** `if (i % p == 0) phi[i*p] = phi[i]*p;` with no break

<details class="answer">
<summary>Uniqueness</summary>

Without the `break`, 12 is written from `i = 6` and again from `i = 4`. The values stay right, but the time is no longer linear.

</details>

**5. Compute by hand.** Fractions strictly between 0 and 1 with denominator at most 5.

<details class="answer">
<summary>Prefix minus one</summary>

10 - 1 = 9.

</details>

**6. What changes if....** you need the number of divisors?

<details class="answer">
<summary>Track exponents</summary>

Store for each number the exponent `e` of its smallest prime. If the same prime is multiplied on, the number of divisors changes from the factor `e + 1` to `e + 2`.

</details>

**7. Explain it back.** Why is the sieve linear?

<details class="answer">
<summary>Writes</summary>

Each composite is written once, by its smallest prime. So the inner loop runs at most `n` times in total, plus one stop per `i`.

</details>

### Change one thing

You need `phi` only for numbers in `[L, L + 10^5]` with `L` near `10^12`. Predict. Use a segmented sieve: take primes up to `10^6`, divide them out of each number in the window, and apply the factor for any large prime left over.

### Variants and extensions

- `mu` **and divisor functions** in the same loop.
- **A window far up.** Start with `φ(n) = n` and apply the factor `1 − 1/p` for each prime up to `√R`, then for the prime that is left over.
- **Without a full table.** The recursion above needs only about `N^(2/3)` steps ([[NT-07.05]]).
- **Sums with `⌊N/d⌋`.** Equal values form blocks, and each block needs one difference of prefix sums ([[NT-04.07]]).

### What to practise next

- Run the sieve on paper to 20 and mark who wrote each number.
- Add `mu` to the same loop.
- Continue with Dirichlet convolution.

### Quick recap

- One writer per composite.
- Factor `p` if repeated, `p - 1` if new.
- Prefix sums in 64 bits.
- Linear time.

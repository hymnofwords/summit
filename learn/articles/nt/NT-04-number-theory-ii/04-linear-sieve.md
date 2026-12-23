---
id: NT-04.04
title: "Linear sieve"
level: L4
hard: false
prereqs: [NT-02]
cues: ["linear sieve", "smallest prime factor for all numbers", "Euler sieve", "each composite once", "factorise many numbers", "primes up to 10^7", "multiplicative function for all n"]
---

> [!story] The double-crossing clerk
> The sieve of Eratosthenes crosses out multiples of each prime. It crosses `12` twice, once for `2` and once for `3`. It crosses `30` three times. The waste is small, but it has a second cost: after the sieve you know which numbers are prime, and little else.
>
> There is a version that writes each composite **exactly once**, always with its smallest prime attached. That one detail turns a primality list into a factory for factorisations and for whole families of functions.

[[NT-02]] built the sieve and the smallest-prime-factor table. This section rebuilds that table so every composite is written once. The time falls from about `n ln ln n` to `n`, and more importantly each number is built from a smaller one whose facts you already know.

### The picture: a library with one shelf rule

> [!picture] Each book has one catalogue path
> A librarian files book number `v` under a rule: take its smallest prime `p`, and file it as `p` times a smaller number `i`. Every number has one such description, so no book is filed twice.
>
> | In the library | In the program |
> |---|---|
> | the book `v` | the composite number |
> | its catalogue path `p x i` | `v = p * i` |
> | the smallest prime on the spine | `p` |
> | the rest of the path | `i`, whose smallest prime is at least `p` |
> | the list of primes seen so far | `primes` |
> | the point where you stop filing from `i` | `p > spf[i]` |

![Columns for i from 2 to 8. Each writes the numbers p times i with p no larger than the smallest prime of i: 4, then 6 and 9, then 8, then 10 and 15, 12, 14 and 16. No number appears twice.](img/sieve.svg)

### The idea in plain words

**Loop over the other factor.** Instead of "for each prime, cross its multiples", loop over every `i` from `2` to `n`, and write `p * i` for the primes `p` up to the smallest prime of `i`.

**Why that writes each composite once.** A composite `v` has one smallest prime `p`, and `v = p * i` with `i = v / p`. The smallest prime of `i` is at least `p`, so when the loop reaches `i`, the prime `p` is allowed. No other pair `(p', i')` produces `v` under the rule, because `p'` would have to be `v`'s smallest prime too.

### A tiny example by hand

Run the sieve up to `16`.

> [!pause] Before the table: predict
> When the loop reaches `i = 6`, which primes may be multiplied? Which numbers get written?

{{trace: NT-04/sieve.trace.md}}

At `i = 6` the smallest prime is `2`, so only `p = 2` is used and only `12` is written. `18 = 2 x 9` is written at `i = 9`, never as `3 x 6`. Each composite in the table has one row.

### The precise version

**Linear sieve.**
1. Keep `spf[v]`, the smallest prime of `v`, initially `0`, and an empty list of primes.
2. For `i = 2..n`: if `spf[i] == 0`, set `spf[i] = i` and append `i` to the primes.
3. For each prime `p` in the list, in increasing order: stop if `p > spf[i]` or `p*i > n`; otherwise set `spf[p*i] = p`.

{{code: NT-04/sieve.teach.cpp region=solve}}

Rules to remember:

1. **The two stop conditions are both needed.** Removing `p > spf[i]` writes composites many times.
2. **Compare in a wide type** or divide: `p*i` overflows `int` for large `n`.
3. `spf` **also tells primality:** `spf[v] == v`.
4. **Memory dominates.** `n = 10^7` needs about 40 MB for `int`.

### Why it works

**In one breath.** Every composite has exactly one pair `(smallest prime, rest)`, and the loop visits exactly the legal pairs.

**Proof that every composite is written.** Let `v` be composite with smallest prime `p` and `i = v/p`. Then `i >= p >= 2`, and every prime of `i` divides `v`, so `spf[i] >= p`. When the outer loop reaches `i`, `p` is already in the list because `p <= i`, and `p <= spf[i]` holds, so `v` is written with value `p`.

**Proof that it is written once.** Each write stores `spf[p*i] = p` with `p <= spf[i]`, so `p` is indeed the smallest prime of `p*i`. So two writes of the same `v` use the same `p`, hence the same `i = v/p`.

**Proof that the primes are right.** A number with `spf[i] == 0` when reached was not written by any smaller `i`. By the first proof every composite is written by the time the loop reaches it, so `i` is prime.

**Cost.** The inner loop does one write per composite plus one failing test per `i`, so at most about `2n` steps.

**Check on the tiny example.** Sixteen numbers, nine composites, nine writes. ✓

### What it costs

Time `O(n)`, memory `O(n)`. In practice an odd-only Eratosthenes can be faster for plain primality, because it touches memory in order. Use the linear sieve when you want `spf` or a function built along the way.

### Example problem E1: the audit of factors

> **Problem.** Given `n`, report how many primes are at most `n`, and the sum of the smallest prime factors of all `v` from `2` to `n`.
>
> Limits: `1 ≤ n ≤ 10^7`.
>
> Example: `n = 10` gives `4` primes and sum `2+3+2+5+2+7+2+3+2 = 28`.

**Plan.** One sieve, one pass over `spf`. Use `long long` for the sum.

**Testing.** The program was compared with a brute force that finds the smallest divisor of each number by trying `2, 3, ...`, for `n` up to `1500`.

**Contest version.**

{{code: NT-04/sieve.contest.cpp region=snippet}}

**Cost.** `O(n)` time and memory.

**Factorising with the table.** To factorise `v <= n`, repeat: take `p = spf[v]`, divide `v` by `p` until it stops dividing, record `p`. Each divide at least halves `v`, so it takes at most `log2 v` steps. For `10^5` queries this is far faster than trial division.

### How long does a factorisation take?

With the table, each step divides by at least 2. So a number up to `10^7` has at most 23 prime factors, because `2^24` is already larger. Most numbers have only three or four. For a million numbers that makes a few million look-ups, while trial division would need up to 3,000 steps for each prime among them.

If only some numbers up to `10^12` have to be factorised, the table is of no use. Then sieve the primes up to `10^6` and divide by them.

### Where the picture breaks

> [!picture] Where the catalogue rule stops
> The library files one number at a time. Some questions are not about single numbers.
>
> | The picture says | What to remember |
> |---|---|
> | each book has a path from smaller books | only up to `n`; larger numbers need trial division or another method |
> | the shelf fits in the room | a sieve to `10^9` needs too much memory; use a segmented sieve |
> | one librarian files in order | the sieve reads and writes far apart, so cache misses slow large `n` |
> | the path records one prime | a function of the whole factorisation needs more notes, see [[NT-04.06]] |

### Mistakes and misconceptions

> [!watch] Dropping the spf test
> If the inner loop runs over all primes with `p*i <= n`, `12` is written twice, as `3 x 4` and later as `2 x 6`. The last write happens to hold the smallest prime, so the table still looks right. The work is no longer linear, and any value built from `i` in that loop is built from the wrong pair.

> [!watch] Testing i % p after writing and breaking before
> Some versions use `if (i % p == 0) break;` after the write. Breaking before the write leaves `4` unwritten and calls it prime.

> [!watch] Looking for the overflow in the wrong sieve
> Here the product stays below `2n`, because the next prime is less than twice the last one. For `n` up to 10^9 an `int` is enough. In the older sieve the inner loop starts at `i * i`: for `i = 50,000` that is 2.5 · 10^9, it becomes negative, and the program writes in front of the array. There use `long long`, or stop at `i * i <= n`.

> [!watch] Starting at 1
> `1` is neither prime nor composite. Treating it as a prime multiplies every number by `1` forever.

> [!watch] Allocating `vector<int>` for huge n
> `10^8` ints are `400` MB. Check the memory limit, or store only odd numbers.

> [!watch] Leaving the loop before the last write
> For `i = 6` the prime 2 divides `i`. The number `2 · 6 = 12` must still be written, and then the loop ends. If you test first and leave at once, 12 never gets a smallest prime factor and is reported as prime later. First write, then test.

> [!watch] Reading the smallest prime factor as the only one
> `spf[12] = 2`, but 12 has the prime 3 as well. To get all of them, divide again and again: 12, 6, 3, 1 gives 2, 2, 3. If you read `spf` once, you find a single factor, and sums over primes come out too small.

### Check yourself

**1. Predict.** At `i = 9`, which numbers are written for `n = 30`?

<details class="answer">
<summary>Which primes are at most 3?</summary>

`2 x 9 = 18` and `3 x 9 = 27`. Stop at `5`, because `5 > spf[9] = 3`.

</details>

**2. True or false.** Every composite is written by a smaller outer `i` before the loop reaches it.

<details class="answer">
<summary>How does i compare with v/p?</summary>

True. `v` is written at `i = v / p`, and that is smaller than `v`.

</details>

**3. Find the bug.** `for (int p : primes) { if (p*i > n) break; spf[p*i] = p; }`

<details class="answer">
<summary>Trace i = 4 and i = 6</summary>

`12` is written at `i = 4` with `p = 3`, and again at `i = 6` with `p = 2`. The final `spf` values are still right, because the later write has the smaller prime. But composites are written more than once, so the sieve is not linear. Add `p > spf[i]` to the stop test.

</details>

**4. What changes if...** you also want the number of distinct primes of every `v`?

<details class="answer">
<summary>Look at how v is built</summary>

`omega[p*i] = omega[i]` when `p == spf[i]`, otherwise `omega[i] + 1`. Fill it in the same inner loop.

</details>

**5. Compute by hand.** How many writes happen for `n = 16`?

<details class="answer">
<summary>Count composites</summary>

The composites up to `16` are `4, 6, 8, 9, 10, 12, 14, 15, 16`: nine writes.

</details>

**6. Explain it back.** Why is the stop rule `p > spf[i]` and not `p > i`?

<details class="answer">
<summary>Which prime must be the smallest of p*i?</summary>

The number `p*i` must have `p` as smallest prime. If `p` exceeds the smallest prime of `i`, the smaller prime of `i` would be the smallest instead.

</details>

### Worked example: factorising with the table

With the table up to `16` above, factorise `12`. `spf[12] = 2`, so divide: `12 / 2 = 6`, then `6 / 2 = 3`. Now `spf[3] = 3`, and `3 / 3 = 1`. The result is `2^2 x 3`, found with three divisions and no trial.

The same walk gives the number of divisors: collect the exponents `2` and `1`, and multiply `(2+1)(1+1) = 6`. For many queries the walk is very fast, because every step at least halves the number.

### A comparison with the multiples sieve

There is a second style of modified sieve. Loop over every `i`; if nothing has touched it, it is prime, and then visit all its multiples to update a count. For the number of distinct primes it reads:

| step | multiples sieve | linear sieve |
|:---|:---|:---|
| work | about `n ln ln n` | about `n` |
| memory | one array | array plus list of primes |
| composite visits | once per distinct prime | exactly once |
| needs `spf`? | no | gets it for free |

For `n = 10^7` both are fine. The multiples version is shorter, and its memory access is friendlier in long inner loops. The linear one is the right choice when the value of `v` depends on exactly how `v = p*i` was built.

### Memory in numbers

An `int` array of `10^7` entries is 40 MB, and a list of `664579` primes is under 3 MB. A `vector<bool>` marks composites in 1.25 MB. At `n = 10^8` the `int` table is 400 MB, which is usually over the limit. Then keep only the bit array, or store `spf` for odd numbers only and treat `2` by hand.

### Change one thing

Loop over `i` but write `i * p` for every prime `p <= i`, not only those at most `spf[i]`. Predict which composites are written twice. `12` is, as `4 x 3` and `6 x 2`, and so is every number with two different primes and a large enough cofactor. The total work climbs back to the size of the ordinary sieve, so the linear bound is lost.

### Variants and extensions

- **Functions along the sieve.** Totient, divisor count and Mobius all fit in the same loop, as [[NT-04.05]] and [[NT-04.06]] show.
- **Bitset primes.** Use `vector<bool>` when only primality matters.
- **Segmented sieve.** Primes in `[L, R]` for large `R`, taught elsewhere.
- **Odd-only sieve.** Half the memory and time when only primes matter.

### What to practise next

- Write the sieve from memory and check `spf` against trial division for all `v <= 10^5`.
- Add `omega` and test it.
- Continue with Euler's totient.

### Quick recap

- Write each composite once as `p * i` with `p <= spf[i]`.
- `O(n)` time and `spf` for free.
- Factorise any `v <= n` in `O(log v)`.
- Compare `i <= n / p` to avoid overflow.

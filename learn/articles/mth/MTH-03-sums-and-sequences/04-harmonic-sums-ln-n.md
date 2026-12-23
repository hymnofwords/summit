---
id: MTH-03.04
title: "Harmonic sums ≈ ln n"
level: L2
hard: false
prereqs: [MTH-03.03]
cues: ["harmonic sum", "harmonic number", "H_n", "ln n", "n log n", "sieve complexity", "multiples loop", "for each d visit multiples", "sum of n / i", "average number of divisors", "Euler constant", "integral bound", "coupon collector", "sum of 1/p over primes", "why a sieve is fast", "slowly growing"]
---

### A loop that looks quadratic and is not

Consider this loop. For each `d` from 1 to `n`, visit every multiple of `d` up to `n`:

`for d = 1..n: for m = d, 2d, 3d, … ≤ n: do something`

How many times does the inner body run? For `d = 1` it runs `n` times, for `d = 2` about `n/2` times, for `d = 3` about `n/3`, and so on. The total is

`n/1 + n/2 + n/3 + … + n/n = n · (1 + 1/2 + 1/3 + … + 1/n)`.

The bracket is the **harmonic number** `H_n`. It looks harmless, but it has no closed form. What it does have is a very good approximation: `H_n ≈ ln n + 0.577`. So the loop runs about `n ln n` steps, not `n²`. For `n = 10⁷`, that is about 1.6 · 10⁸ steps, which fits in a second, while `n²` would be 10¹⁴.

You meet this pattern when counting divisors for all numbers up to `n` ([[NT-01.06]]) and when estimating the time to collect a full set of random coupons. This section shows why `H_n` grows like `ln n` and how to tell an exact count from an estimate.

> [!picture]
> **Everyday picture: books stacked over the edge of a table.** You stack identical books of length 1 so that they hang over the table edge. The top book can stick out half a length beyond the one below before it falls. Put it on a second book: the pair can stick out a further quarter. The third book from the top adds a sixth, the fourth an eighth. In general, the `k`-th book from the top adds `1/(2k)`. The total overhang with `n` books is `½ · (1 + 1/2 + … + 1/n) = H_n / 2`. The sum has no limit, so the stack can reach as far as you like, but very slowly: reaching three book lengths needs 227 books.
>
> | At the table | In the maths |
> |---|---|
> | the `k`-th book from the top | the term `1/(2k)` |
> | extra overhang from that book | `1/(2k)` of a book length |
> | total overhang of `n` books | `H_n / 2` |
> | overhang of one book length | `n = 4` books (`H_4 / 2 = 1.04`) |
> | doubling the overhang | multiplying the books by about 7.4 |
> | a very tall stack | `ln n` growth, which is slow |

![Four books stacked over a table edge, each sticking out one half, one quarter, one sixth and one eighth further than the one below. A note says four books reach one half times the sum of 1, one half, one third and one quarter, which is 1.04 book lengths past the edge.](img/books.svg)

### The idea in plain words

The harmonic number is `H_n = 1 + 1/2 + 1/3 + … + 1/n`. Its terms shrink to 0, yet the sum grows without limit. How fast? Compare it with the area under the curve `y = 1/x`.

Draw rectangles of width 1 and height `1/k` over each interval `[k, k + 1]`. Each rectangle sticks out **above** the curve, because the curve falls from left to right and the rectangle takes the left height. So the sum of the rectangles is more than the area under the curve:

`1 + 1/2 + … + 1/n ≥ ∫ from 1 to n+1 of dx/x = ln(n + 1)`.

Now draw rectangles of height `1/(k + 1)` over `[k, k + 1]`. They sit **below** the curve. Their total, `1/2 + … + 1/n`, is less than `∫ from 1 to n of dx/x = ln n`. Adding the first term 1 back:

`H_n ≤ 1 + ln n`.

So `ln(n + 1) ≤ H_n ≤ 1 + ln n`. That is already enough for running times. A finer fact: the difference `H_n − ln n` settles down to the **Euler constant** `γ = 0.5772156649…`. The trace shows it: for `n = 10⁶` the difference is 0.577216.

What does this tell you? The growth is **logarithmic**. Each time `n` is multiplied by 10, `H_n` rises by only about 2.3. It is 2.9 at `n = 10`, 7.5 at 1,000, 14.4 at a million and 19.0 at a hundred million.

Where else does `H_n` show up?

- **Multiples loops.** For each `d`, there are `⌊n/d⌋` positive multiples at most `n`. Adding those counts gives the exact number of visits. Replacing each floor by `n/d` gives the upper bound `n H_n`.
- **Average number of divisors.** Each visit records one divisor of one number. Divide the total visits by `n` to get the average divisor count over `1 … n`. Each floor discards less than one, so this average lies above `H_n − 1` and at most `H_n`.
- **Primes.** The sum of `1/p` over primes up to `n` grows like `ln ln n`, much slower still. That is why the sieve of Eratosthenes costs about `n ln ln n`.
- **Random processes.** When each draw is independent and all `n` coupon types are equally likely, the expected number of draws to collect them all is exactly `n H_n`.

### The precise version

A harmonic number in floating point. Adding the small terms first reduces the rounding error:

{{code: MTH-03/harmonic.cpp region=harmonic-number}}

The bounds and the constant:

{{code: MTH-03/harmonic.cpp region=log-bounds}}

The first table of the trace lists `H_n` and `ln n` side by side, and the difference approaches `γ`.

The multiples loop, run and counted:

{{code: MTH-03/harmonic.cpp region=sieve-steps}}

The second function adds `⌊n/d⌋` for each `d` without visiting the multiples. The program checks that both methods agree. It also compares the measured visits per number with logarithmic bounds on the tested inputs. For `n = 10⁷` it counts 162,725,364 visits, about 16.27 per number.

The book stack:

{{code: MTH-03/harmonic.cpp region=book-stack}}

{{trace: MTH-03/harmonic.trace.md}}

The overhang table shows that 4 books give one book length, 31 books give two, and 227 give three. Each extra book length multiplies the number of books by about `e² ≈ 7.4`. The last line adds `1/p` over the primes up to 10⁶ and gets 2.887, matching `ln ln 10⁶ + 0.2615 = 2.887`.

### Example 1 · Counting the steps of a multiples loop

A program stores, for every number up to `N`, a list of its divisors. It does this by looping `d` from 1 to `N` and appending `d` to each multiple `m = d, 2d, …`. How long does it take for `N = 10⁶`?

At `N = 10⁶` the exact sum of the floors gives 13,970,034 appends. With four bytes per integer, the entries alone need 55,880,136 bytes. At `N = 10⁷` the entries take 650,901,456 bytes. Add the space for the list objects and unused capacity before comparing with the memory limit. If you only need the number of divisors, keep one counter per number instead.

Compare the two loops:

- `for i in 1..n: for j in 1..n` runs `n²` steps.
- `for i in 1..n: for j in i, 2i, …` runs about `n ln n` steps.
- `for i in 1..n: for j in 1..i` runs `n²/2` steps, an arithmetic series ([[MTH-03.01]]).

The second is far smaller than the others: it is close to linear. For `n = 10⁵`, it is about 1.2 million steps, while the others are 10¹⁰ and 5 · 10⁹.

If the outer loop visits only primes and the inner loop starts at each prime `p`, the exact count is `Σ ⌊n/p⌋`. Dropping the floors gives `n · Σ 1/p`, whose growth is of order `n ln ln n`. Starting at `p²` instead skips the earlier multiples and changes the count.

### Example 2 · How far can a stack of books reach?

The overhang of `n` books is `H_n / 2`. To reach `L` book lengths you need `H_n ≥ 2L`, which means `ln n + 0.577 ≥ 2L`, so `n ≈ e^(2L − 0.577)`. For `L = 1`: `e^1.42 ≈ 4.1`, so 4 books. For `L = 3`: `e^5.42 ≈ 226`, matching the 227 from the program. For `L = 10`: `e^19.4 ≈ 2.7 · 10⁸` books.

The lesson is that a sum which diverges can still be very small for any realistic input. The program checks the table by direct addition: 4 books for 1, 31 for 2, 227 for 3.

In the language of running times, `ln n` is "nearly constant". For `n = 10⁹` it is 20.7. This is why algorithms with a `log n` factor are treated as fast, and why a harmonic loop costs only a small multiple of its first term `n`.

### Example 3 · Collecting all the coupons

A cereal brand puts one of 6 different toys in each box, chosen at random. How many boxes do you expect to buy to get all 6?

The first toy is new, so it takes 1 box. With one toy already, a new toy appears with probability `5/6`, so it takes `6/5` boxes on average to get the second. For the third, the chance is `4/6`, so `6/4` boxes, and so on. The total is

`6/6 + 6/5 + 6/4 + 6/3 + 6/2 + 6/1 = 6 · (1 + 1/2 + … + 1/6) = 6 · H_6 = 6 · 2.45 = 14.7`.

For `n` coupons the expected number of draws is `n · H_n`, about `n ln n`. With `n = 100` it is about 519. A simulation of random draws is a good check on such a claim: it needs only a loop and a random number generator ([[LNG-19.09]]).

> [!why]
> **Why** `H_n` **is close to** `ln n`. The area under `1/x` between `k` and `k + 1` is `ln((k + 1)/k)`. It is squeezed between the two rectangle heights `1/(k + 1)` and `1/k`, because `1/x` is decreasing. Adding all these areas gives `ln(n + 1)` on one side (a telescoping sum of logarithms: `ln 2/1 + ln 3/2 + … = ln(n + 1)`, see [[MTH-03.03]]) and the harmonic number on the other. The upper and lower bounds differ by at most the first term, 1. So `H_n` is within 1 of `ln n` for every `n`, and a finer argument shows the gap tends to `γ`.

### What it costs

| Loop shape | Steps | For `n = 10⁷` |
|---|---|---|
| all multiples of every `d ≤ n` | `n ln n` | about `1.6 · 10⁸` |
| multiples of primes only | `n ln ln n` | about `3 · 10⁷` |
| all pairs `i, j ≤ n` | `n²` | `10¹⁴` |
| `H_n` itself, by a loop | `n` | `10⁷` |
| `H_n` approximated by `ln n + γ` | constant | exact to about 8 digits |

The accuracy of `ln n + γ + 1/(2n)` is excellent, with error about `1/(12n²)`. When you need `H_n` itself for large `n`, use the approximation. When you need an exact fraction, no closed form exists, and you add the terms.

On memory: if the loop stores every visit (such as a divisor list for every number), the memory is also `n ln n`, which is much more than the `n` of an array.

### Where the picture breaks

- **Books have friction and width.** The stack with `H_n / 2` overhang assumes perfectly balanced rigid books, and that is its upper limit for the simple stacking.
- **The books never fall.** In a program, the "stack" is a sum in floating point, which stops growing when the terms fall below the rounding error.
- **Slow does not mean small.** `H_n` is below 20 for any `n` up to 10⁸, but `n H_n` is still a large number of steps.
- **The bounds are loose by up to 1.** For an exact answer to a counting problem, use the integer sum, such as `Σ ⌊n/d⌋`, not `n ln n`.
- **Primes are not all numbers.** The harmonic sum over primes is a different, slower series.

### Common mistakes

> [!watch]
> **Calling the multiples loop quadratic.** Symptom: a correct solution is rejected as "too slow" and rewritten. Cause: reading `for d … for m = d; …; m += d` as two full loops. Fix: count `n/d` for each `d` and add: `n ln n`.

> [!watch]
> **Using the integer sum when the real sum is needed.** Symptom: `Σ n/d` in integer division gives a different result from `n H_n`. Cause: floors drop fractions. Fix: use `Σ ⌊n/d⌋` for counts, and `n H_n` only as an estimate.

> [!watch]
> **Adding** `H_n` **in single precision.** Symptom: results that stop growing. Cause: `float` has 7 digits. Fix: use `long double`, and add small terms first.

> [!watch]
> **Forgetting the memory of the stored visits.** Symptom: a memory limit error for a loop that runs fast. Cause: `n ln n` stored items. Fix: process each visit on the fly or reduce what you store.

> [!watch]
> **Treating** `ln n` **as** `log₂ n`. Symptom: estimates off by a factor of 1.44. Cause: different bases. Fix: `log₂ n = ln n / ln 2`, which matters only for exact constants.

> [!watch]
> **Using** `H_n ≈ ln n` **for small** `n`. Symptom: noticeable error. Cause: the constant 0.577 is missing. Fix: use `ln n + 0.5772`, or the exact sum.

> [!watch] **Counting only primes and still using** `ln n`. Symptom: the running time of the prime sieve is overestimated. Cause: the sum over **all** `1/d` is about `ln n`, for `n = 10⁷` about 16.7. Over the primes only it is about `ln ln n`, close to 3. Fix: ask which `d` the loop really visits.


### Check yourself

1. **Q1:** About how many steps does the multiples loop make for `n = 10⁶`?

<details class="answer">
<summary>Show answer</summary>

For each divisor `d`, the inner loop visits `⌊n/d⌋` multiples. Dropping the floors gives the upper estimate `n H_n ≈ 14.39` million visits. The exact count is 13,970,034, so about 14 million is a good estimate.

</details>

2. **Q2:** Is `H_100` closer to 5 or to 6?

<details class="answer">
<summary>Show answer</summary>

`H_100 ≈ ln 100 + 0.577 = 4.605 + 0.577 = 5.18`, so closer to 5 (the table gives 5.1874).

</details>

3. **Q3:** About how many boxes do you expect to buy to collect all 10 toys in a set?

<details class="answer">
<summary>Show answer</summary>

Assume each box independently contains one of the ten toys with equal probability. With `r` toys still missing, the chance of a new toy is `r/10`, so the expected wait is `10/r` boxes. Summing from ten missing down to one gives `10 H_10 ≈ 29.3` boxes. The last toy alone takes ten boxes on average.

</details>

4. **Q4:** Why does the sum `1 + 1/2 + 1/3 + …` have no limit even though its terms go to 0?

<details class="answer">
<summary>Show answer</summary>

It is at least `ln(n + 1)`, and `ln(n + 1)` grows without bound. Group the terms: `1/3 + 1/4 ≥ 1/2`, `1/5 + … + 1/8 ≥ 1/2`, and so on, so each group of doubling length adds at least `1/2`.

</details>

5. **Q5:** A sieve visits the multiples of each prime up to `n = 10⁷`. About how many visits?

<details class="answer">
<summary>Show answer</summary>

`n` times the sum of `1/p` over primes up to `n`, which is about `ln ln n + 0.26`. For `n = 10⁷`: `ln 10⁷ = 16.1`, `ln 16.1 = 2.78`, plus 0.26 gives about 3.04. So about `3 · 10⁷` visits.

</details>

6. **Q6:** For each `d` from 1 to `n` a loop visits the multiples of `d`. Why is the total also the sum of the numbers of divisors of 1 to `n`?

<details class="answer">
<summary>Answer</summary>

Each visit is a pair (d, m) with `d | m`. Counted by `d` you get `n/1 + n/2 + …`. Counted by `m` you get the number of divisors of each `m`. Both count the same pairs.

</details>

### Variants and extensions

- **Weighted harmonic sums.** `Σ 1/k²` converges to `π²/6`, so squares behave very differently from the first powers.
- **Quicksort.** With `n` distinct values and uniformly random pivots, quicksort makes about `2 n ln n` comparisons on average ([[SRT-01.04]]).
- **Block sums.** The sum `Σ ⌊n/i⌋` can be computed in `√n` steps by grouping equal quotients ([[NT-01.02]]).
- **Euler–Maclaurin.** A refinement of the integral bound gives `H_n = ln n + γ + 1/(2n) − 1/(12n²) + …`.
- **Harmonic series with a skip.** The sum of `1/k` over `k` not divisible by a given prime still diverges.
- **Counting inversions of a random list.** Related sums have the same logarithmic growth.

### What to practise next

- **Drill 1:** by hand, estimate `H_1000` from `ln 1000`, then check with a program.
- **Drill 2:** write `sieveSteps` and compare it with `n H_n` for `n = 10²` to `10⁷` ([[CON-03.07]] for how to test an estimate).
- **Drill 3:** find the smallest `n` for which `H_n ≥ 10`, first by the approximation, then by exact summation.

### Quick recap

- `H_n = 1 + 1/2 + … + 1/n` satisfies `ln(n + 1) ≤ H_n ≤ 1 + ln n`, and `H_n − ln n → 0.5772`.
- Visiting all positive multiples of every `d ≤ n` takes exactly `Σ ⌊n/d⌋` visits. The upper bound `n H_n` and lower bound `n H_n − n` give growth of order `n log n`.
- Over primes only the cost is `n ln ln n`.
- The harmonic sum has no limit but grows very slowly: about 19 at `n = 10⁸`.
- For independent uniform draws, collecting all `n` coupon types takes exactly `n H_n` draws in expectation.
- Always check the memory of what the loop stores, not only its time.

---
id: MTH-01.04
title: "Prime test in O(√n)"
level: L1
hard: false
prereqs: [MTH-01.01]
cues: ["prime", "composite", "primality test", "trial division", "x * x <= n", "square root bound", "factorisation", "smallest prime factor", "6k plus or minus 1"]
---

### One number, a trillion candidates

You are given a single number `n`, as large as `10^12`, and asked whether it is prime. The first idea that comes to mind is to try every divisor from `2` up to `n − 1`. For `n = 10^12` that is a trillion remainders. At about a hundred million simple operations per second, the program needs close to three hours. The time limit is one second.

The fix is one observation, small enough to say in a sentence. If `n` has a divisor, it has one that is no bigger than `√n`. For `n = 10^12` that is `10^6`, so the test costs a million steps. It runs in a few milliseconds.

This section proves the observation, turns it into a short loop, and shows what else the same loop can do: find the smallest prime factor and break a number into primes. It also lists the traps that catch even experienced programmers, such as `int` overflow in `x * x` and a floating-point `sqrt` that is off by one.

> [!picture]
> **Everyday picture: arranging tiles into rectangles.** You have `n` square tiles and want to lay them out in a full rectangle, with no gaps and no spare tiles. A one-row strip of `n` tiles always works. The number is *composite* if you can also build a proper rectangle with at least two rows and at least two columns. It is *prime* if the only rectangle is the thin strip.
>
> | Tiles | Maths and C++ |
> |---|---|
> | `n` tiles | The number `n` |
> | A rectangle with `a` rows and `b` columns | A factor pair: `n = a · b` |
> | The thin strip, `1 × n` | The trivial pair `(1, n)`, which every `n` has |
> | A proper rectangle exists | `n` is composite |
> | Only the strip works | `n` is prime |
> | The shorter side of a rectangle | Never more than `√n` |
> | A single tile | `n = 1`: neither prime nor composite |

![Twelve tiles can form a 3 by 4 rectangle, so 12 is composite; seven tiles can only form a strip, so 7 is prime](img/prime-test.svg)

### Where the picture breaks

Tiles make the number `1` awkward. One tile is a rectangle of `1 × 1`, and it has no proper rectangle either, yet it is not prime. By convention a prime must have exactly two positive divisors, and `1` has only one. The picture cannot tell you this, so you must remember: `1` is neither prime nor composite, and `0` and the negative numbers are not prime either.

The picture also suggests that you look for a rectangle by trying arrangements. A program does not try arrangements. It tries *row counts*, one at a time, and the observation about the shorter side is what limits that search. If the picture is read literally ("try all sides up to `n`"), the program is a trillion steps long.

Finally, rectangles of tiles always have integer sides. In code, the bound `√n` is usually not an integer, and *how* you compare against it is where programs go wrong. We handle that carefully below.

### The idea in plain words

Suppose `n` splits as `a · b` with both `a` and `b` bigger than `1`. One of the two is the smaller. That smaller one cannot be bigger than `√n`, because if both were bigger than `√n`, their product would be bigger than `n`. So if a proper split exists, a divisor in `2 … √n` exists too, and you find it by trying `2, 3, 4, …` while the square of the candidate is at most `n`.

If you try them all and none divides `n`, then no split exists and `n` is prime.

### The precise version

A **prime** is an integer `n > 1` whose only positive divisors are `1` and `n`. A **composite** is an integer `n > 1` that is not prime. The number `1` is neither.

1. If `n < 2`, answer *not prime*.
2. For `x = 2, 3, 4, …` while `x · x ≤ n`: if `n % x == 0`, answer *not prime*.
3. If the loop ends without finding a divisor, answer *prime*.

The test uses `x * x <= n`, not `x <= sqrt(n)`, so no floating-point number is involved at all.

{{code: MTH-01/snippets.cpp region=is-prime}}

### A tiny example by hand

Test `n = 91` and `n = 97`. The tables come from a program, not from typing.

{{trace: MTH-01/prime.trace.md}}

`91` is caught at `x = 7`, because `91 = 7 · 13`. It did not look composite at a glance. It is not divisible by `2`, `3`, or `5`, which is why people often take it for a prime. `97` survives every candidate up to `9`. The next candidate, `10`, would give `100`, which is already more than `97`, so the loop stops. No divisor means `97` is prime.

> [!why]
> **Why the square root is enough.** Suppose `n = a · b` with `1 < a ≤ b`. If `a > √n`, then `b ≥ a > √n`, and so `a · b > √n · √n = n`, which contradicts `a · b = n`. So `a ≤ √n`. In words: the smaller factor of any split is at most `√n`. This means a composite `n` always has a divisor `x` with `2 ≤ x ≤ √n`, and the loop above will find it, stopping at the *smallest* such `x`. Check on `91`: `√91 ≈ 9.5`, and the smaller factor of `7 · 13` is `7`, which is in range. The smallest divisor found by the loop is always a prime. If it were composite, its own smaller factors would divide `n` and would have been found first.

### What it costs

For `n >= 2`, testing every integer from 2 through `floor(sqrt(n))` takes at most `floor(sqrt(n)) - 1` trials. A small factor ends the search early. Use the input limit to budget for hard cases such as primes near that limit.

| Input limit | At most this many trials per number | Upper bound for 100 numbers |
|---:|---:|---|
| `10^6` | 999 | 99,900 |
| `10^9` | 31,621 | 3,162,100 |
| `10^12` | 999,999 | 99,999,900 |
| `10^14` | 9,999,999 | 999,999,900 |
| `10^18` | 999,999,999 | 99,999,999,900 |

One number near `10^12` may need about a million divisions. A hundred such numbers can push that budget close to a hundred million. For many queries in a small range, build a sieve once ([[NT-02]]). For large candidates near `10^18`, see the faster primality test in [[NT-07]].

### Making it twice as fast

The loop tries every integer, including even ones. After `2` is ruled out, no even number can divide `n`, so trying `4, 6, 8, …` is wasted work. Going further, after `2` and `3` are ruled out, the only remaining candidates are numbers of the form `6k − 1` and `6k + 1`, because every other number is a multiple of `2` or `3`.

{{code: MTH-01/snippets.cpp region=is-prime-fast}}

This does about a third of the remainder operations of the plain version. It matters for tight time limits and rarely changes the verdict. Choose the plain version when you are unsure; it is hard to get wrong. The test file checks that both versions agree for every `n` up to `3000`.

### Finding the smallest prime factor

The same loop tells you more than yes or no. The first `x` that divides `n` is its smallest prime factor, and if the loop ends without a hit, `n` is its own smallest factor.

{{code: MTH-01/snippets.cpp region=smallest-factor}}

### Breaking a number into primes

To factorise `n`, divide out each prime as often as it fits, then move on. After the loop, any leftover number bigger than `1` must be a single prime.

{{code: MTH-01/snippets.cpp region=factorise}}

For `n = 84`, the loop finds `2` twice (`84 → 42 → 21`), then `3` once (`21 → 7`). At that point `x = 4` gives `16 > 7`, so the loop ends with `n = 7`. The leftover `7` is prime and becomes the last factor. The result is `84 = 2² · 3 · 7`, matching the example in the Competitive Programmer's Handbook.

Why is the leftover prime? Every prime up to `√(current n)` has been removed. If the leftover were composite, it would have a prime factor at most its own square root, which the loop already stripped. So it has none, and it is prime. The loop condition uses the *shrinking* `n`, which is why it stops early on numbers with many small factors.

### How many primes are there?

Primes never run out. If there were only finitely many, `p₁, …, p_k`, then `p₁ · p₂ ⋯ p_k + 1` would leave remainder `1` when divided by any of them. So its prime factors would be new primes, which is a contradiction. They also thin out slowly: the number of primes up to `n` is close to `n / ln n`. There are `4` primes up to `10`, `1229` up to `10^4`, `9592` up to `10^5`, and `78498` up to `10^6`.

{{code: MTH-01/snippets.cpp region=count-primes}}

The assertions in the test file confirm the three small counts above. Two facts follow. First, a random number near `10^9` is prime about once in `21` tries, so searching upwards for the next prime is quick. Second, famous questions such as "every even number above `2` is a sum of two primes" are still open, so do not assume they hold in a proof. They do hold in every range a contest will test, but that is a different thing.

### Worked example 1: is 221 prime?

`√221` is between `14` and `15`, since `14² = 196` and `15² = 225`. Test `x = 2 … 14`.

- `2`: `221` is odd, no.
- `3`: digit sum `5`, no.
- `5`: ends in `1`, no.
- `7`: `7 · 31 = 217`, remainder `4`, no.
- `11`: `11 · 20 = 220`, remainder `1`, no.
- `13`: `13 · 17 = 221`, remainder `0`. Divides.

So `221 = 13 · 17` is composite. The smallest factor `13` is below `√221`, as the proof promised, and the partner `17` is above it.

### Worked example 2: factorising 360 360

Divide `360 360` by `2`: `180 180`, `90 090`, `45 045`. Three twos. Then `3`: `15 015`, `5 005`. Two threes. Then `x = 4` fails, `x = 5` gives `1 001`. One five. Next `x = 6, 7`: `1 001 / 7 = 143`. One seven. Then `x = 8, 9, 10` fail, `x = 11` gives `143 / 11 = 13`. One eleven. Now `x = 12` gives `144 > 13`, so the loop stops, and the leftover `13` is prime.

The result is `360 360 = 2³ · 3² · 5 · 7 · 11 · 13`. Check by multiplying: `8 · 9 = 72`, `72 · 5 = 360`, `360 · 7 = 2520`, `2520 · 11 = 27 720`, `27 720 · 13 = 360 360`.

### Example problem: the next prime

Given `n ≤ 10^9`, print the smallest prime that is at least `n`. Test `n, n + 1, n + 2, …` until `isPrime` says yes. The gaps between primes near `10^9` are at most a few hundred, so the loop runs a few hundred times, each costing about `3 · 10^4` steps. That is well under a second.

Edge cases to test: `n = 1` should print `2`, `n = 2` should print `2` (the number itself counts), and `n = 10^9` has a prime a few steps above it. Notice that this uses only the boundary rule `n < 2 → not prime` and the loop, so one correct `isPrime` solves the whole task.

### Traps in the loop condition

Two traps remain, and they are shown on real runs.

The first is overflow. If `x` and `n` are `int`, then for `n` near `2 · 10^9`, `x * x` passes the `int` limit when `x` reaches `46341`. Overflow of a signed `int` is undefined behaviour. The program may loop for a very long time or return nonsense. Write `long long x` so the product is computed in a wide type. The file below compiles and is used only to show the shape of the bug.

{{code: MTH-01/prime-int-bug.cpp}}

The second is floating point. People often write `for (i = 2; i <= sqrt(n); ++i)`. For numbers up to a few million it works. For large `n`, `sqrt` returns a `double`, which holds only about 15 to 16 digits. The result may land slightly above or slightly below the true integer square root, so the loop stops one step early or one step late. A real run shows the off-by-one:

{{code: MTH-01/sqrt-trap.run.md}}

The `double` square root of `10^18 − 1` is `10^9`, but `10^9` squared is already too big. The comparison `x * x <= n` never goes through floating point, so it is exact. If you really need an integer square root, compute `sqrt`, then nudge the result up or down until `r * r <= n < (r + 1) * (r + 1)`.

### Common mistakes

> [!watch]
> **Forgetting that** `1` **is not prime.** Symptom: `isPrime(1)` returns `true`, and the next-prime or counting answers are off by one. Cause: the loop body never runs for `n = 1`, so it falls through to "prime". Fix: return `false` for `n < 2` before the loop.

> [!watch]
> **Using** `x < sqrt(n)` **instead of** `x * x <= n`. Symptom: perfect squares such as `49` are called prime. Cause: `7 < 7` is false, so `7` is never tried. Fix: use `<=` with the square, `x * x <= n`.

> [!watch]
> **Computing** `x * x` **in** `int`. Symptom: a crash or a very long run for `n` near `2 · 10^9`. Cause: signed overflow at `x = 46341`. Fix: declare `x` as `long long`.

> [!watch]
> **Trusting** `sqrt` **for large** `n`. Symptom: the loop misses the last candidate for some `n` above `10^14`. Cause: `double` rounding. Fix: avoid `sqrt`, or correct it by checking the neighbours.

> [!watch]
> **Testing a million numbers one by one when a sieve would do.** Symptom: time limit exceeded for `10^6` queries on numbers up to `10^7`. Cause: each call costs `O(√n)`. Fix: precompute with a sieve ([[NT-02]]).

> [!watch]
> **Forgetting the leftover prime in factorisation.** Symptom: `factorise(14)` returns only `[2]`. Cause: after dividing out `2`, `n = 7` is left, and the loop ends because `3 · 3 > 7`. Fix: after the loop, `if (n > 1)` add `n` as a factor.

> [!watch] **Leaving the function too early.** Symptom: `isPrime(9)` returns `true`. Cause: the loop has `if (n % x != 0) return true;`, and `9` is not divisible by `2`, so the first round already answers. Fix: one divisor proves "not prime" at once, but "prime" is known only **after** the loop. Put `return true` behind it.


### A bigger example: how many primes under a limit

Count the primes up to `N = 10^5` by calling `isPrime` on every number. Each call costs up to about `316` steps, and most numbers are rejected after only a few, so the total is a few million operations. The answer is `9592`. The same code at `N = 10^7` would take around ten seconds, because the cost per call grows to thousands. That is exactly the point where a sieve (one pass that crosses out multiples) takes over.

The lesson is about choosing tools by size. One number: trial division. A few hundred numbers: trial division. Millions of numbers: a sieve. Numbers beyond `10^14`: a probabilistic test. Learning the boundary between them is worth more than learning any single code.

### Check yourself

1. **Q1:** Is `1` prime? Is `2` prime? What does `isPrime(0)` return?

<details class="answer">
<summary>Show answer</summary>

`1` is not prime. `2` is prime, and it is the only even prime. `isPrime(0)` returns `false`, since `0 < 2`.

</details>

2. **Q2:** How many loop iterations does `isPrime(1000003)` need in the worst case? (`1000003` is prime.)

<details class="answer">
<summary>Show answer</summary>

`x` runs from `2` up to `1000`, since `1000² = 10^6 ≤ 1000003` and `1001² = 1002001 > 1000003`. That is `999` iterations.

</details>

3. **Q3:** Factorise `210` and `97` by hand using the loop.

<details class="answer">
<summary>Show answer</summary>

`210 = 2 · 3 · 5 · 7`. The loop removes `2`, `3`, `5`, and the leftover `7` is prime. `97` has no factor up to `9`, so `97` is its own single factor.

</details>

4. **Q4:** If `isPrime` used `x * x < n`, what would it say about `25`? What about `49`?

<details class="answer">
<summary>Show answer</summary>

It would say prime for both, because `5 · 5 < 25` is false and `7 · 7 < 49` is false, so the loop never tries `5` or `7`.

</details>

5. **Q5:** Why does the 6k ± 1 version need the special cases `n < 4`, `n % 2 == 0` and `n % 3 == 0` first?

<details class="answer">
<summary>Show answer</summary>

The loop starts at `5` and never tests `2` or `3`. Without the first checks, `4` or `9` would not be caught, and `2` and `3` themselves would be called composite or skipped wrongly.

</details>

6. **Q6:** `isPrime` has found no divisor of `n = 113` up to `10`. Why is that enough?

<details class="answer">
<summary>Answer</summary>

Because `11 · 11 = 121 > 113`. If `113 = a · b` with both factors above `1`, the smaller one would be at most `10`. None of these numbers divides, so `113` is prime.

</details>

### Variants and extensions

- **Perfect squares.** A number is a perfect square exactly when its integer square root squared equals it. Combined with [[MTH-01.05]], the square test also tells you whether the number of divisors is odd.
- **Smallest factor for many numbers.** A smallest-prime-factor sieve gives the factorisation of any number up to a limit in `O(log n)` per number ([[NT-02]]).
- **Coprime.** Two numbers are coprime if they share no prime factor, which is the same as `gcd(a, b) = 1`. See [[MTH-01.06]].
- **Wilson's theorem.** A number `n` is prime exactly when `(n − 1)! mod n = n − 1`. It is elegant and completely impractical for large `n`, because the factorial is expensive.
- **Probabilistic tests.** Miller–Rabin answers the question for numbers near `10^18` in microseconds, with a certainty that is as high as you like ([[NT-07]]).

### What to practise next

- **Drill 1:** read `t` numbers up to `10^12` and print `prime` or `composite` for each.
- **Drill 2:** print the prime factorisation of `n ≤ 10^12` in the form `2^3 * 3^2 * 5`.
- **Drill 3:** find the smallest prime at least `n`, for `n ≤ 10^9`.
- **Try online:** `AtCoder ABC 149 C — Next Prime` (linked in the Practice panel).

### Quick recap

- A prime has exactly two positive divisors. `1`, `0` and negatives are not prime.
- A composite `n` always has a divisor in `2 … √n`. Loop `x = 2, 3, …` while `x <= n / x`.
- Use `long long` for `x`, and never `sqrt` for the bound.
- Cost is `O(√n)`: fine for one number up to `10^12`, too slow for `10^6` queries or `10^18`.
- Factorise by dividing out each `x` fully; a leftover `n > 1` is a prime.

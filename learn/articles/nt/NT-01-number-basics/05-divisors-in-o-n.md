---
id: NT-01.05
title: "Divisors in O(√n)"
level: L2
hard: false
prereqs: [NT-01.04]
cues: ["divisors", "list divisors", "divisor pairs", "d and n / d", "sqrt(n) loop", "perfect square", "odd number of divisors", "closest factor pair", "largest divisor at most k", "sum of divisors", "perfect number", "d * d <= n", "factor pair", "rectangle with area n", "lockers puzzle", "10^12 divisors"]
---

### A hundred lockers

A corridor has 100 lockers, all shut. One hundred students walk down it. The first student opens every locker. The second changes the state of every second locker (shutting those that are open, opening those that are shut). The third changes every third locker, and so on, until the hundredth student changes only locker 100. Which lockers are open at the end?

Locker `k` is touched by student `d` exactly when `d` divides `k`. So locker `k` is touched once for each of its divisors. It ends open when the number of divisors is **odd**. Which numbers have an odd number of divisors? The answer, a surprise to most people who meet this puzzle, is: exactly the perfect squares. The open lockers are 1, 4, 9, 16, 25, 36, 49, 64, 81, 100.

This section is about finding all divisors of a number quickly, and about reading the structure that the list has. The key observation is short: **divisors come in pairs**. If `d` divides `n`, so does `n / d`. One of the two is at most `√n`. So a loop that goes only up to `√n` sees every divisor, and a number like 10¹² needs a million steps instead of a trillion.

> [!picture]
> **Everyday picture: a zip closing from both ends.** Imagine a long zip whose two sides are labelled with the divisors of 36. The left side counts up from 1: 1, 2, 3, 4, 6. The right side counts down from 36: 36, 18, 12, 9, 6. Each tooth on the left locks with its partner on the right, and their product is always 36. The two sides meet in the middle at 6, the square root. When the number is a perfect square the zip ends on a single tooth that has no separate partner.
>
> | At the zip | In the program |
> |---|---|
> | left tooth | a divisor `d` with `d · d ≤ n` |
> | right tooth locked to it | the partner `n / d` |
> | the zip is closed in the middle | the loop stops at `d · d > n` |
> | one tooth in the centre | `d = n / d`, a perfect square |
> | each pair counts as two teeth | two divisors per successful test |
> | a tooth that does not lock | `n % d != 0`, not a divisor |

![A zip of divisor pairs for 36. Five rows pair 1 with 36, 2 with 18, 3 with 12, 4 with 9 and 6 with 6. An arrow on the left points down labelled d goes up, and an arrow on the right points up labelled partner goes down. A note says stop when d times d is larger than n.](img/zipper.svg)

### The idea in plain words

If `n = a · b` with `a ≤ b`, then `a · a ≤ a · b = n`, so `a ≤ √n`. Every pair has a small member, at most `√n`. So to find all divisors, test each `d` from 1 while `d · d ≤ n`. For each hit, record `d` and its partner `n / d`.

When `d · d = n`, the partner is `d` itself. It must be recorded once, not twice. This single case explains the locker puzzle: divisors pair up into couples, so the total is even, unless there is a lone divisor in the middle, which happens exactly for squares.

Once you have the pairs, many questions have a quick answer:

- **The count** of divisors is twice the number of hits, minus one if `n` is a square.
- **The sum** is the total of both members of every pair.
- **The best rectangle.** Writing `n = a · b` as the sides of a rectangle, the closest to a square is the pair with the largest `a ≤ √n`.
- **The largest divisor not above** `k`. Test both members of each pair against `k`.
- **Primality.** `n > 1` is prime when the loop from 2 finds no hit.

The loop runs `√n` times, which is 10⁶ steps for `n = 10¹²` and 10⁹ steps for `n = 10¹⁸`. The first is fast for a few queries. The second is too slow for many queries, and then you need the methods of the next section and of later articles.

### The precise version

Listing all divisors in increasing order:

{{code: NT-01/divisors.cpp region=divisor-list}}

The small divisors go in one list in the order found. The partners go in another list, which is reversed at the end and appended, so the whole list is sorted. The check `d != n / d` records a square root once. Note `d * d <= n` with `long long`. For `n` up to 10¹⁸ this is safe, since the loop stops near `d = 10⁹` and `d · d` is about 10¹⁸. With `int`, though, `d * d` overflows when `n` is near 2³¹, because 46341² is already more than 2³¹. Make `d` a `long long`.

The closest pair of factors, the best rectangle:

{{code: NT-01/divisors.cpp region=closest-pair}}

The loop keeps overwriting `best` with larger divisors, so on exit it holds the largest divisor that is at most `√n`.

The largest divisor not above `k`, using both members of each pair:

{{code: NT-01/divisors.cpp region=largest-at-most}}

The sum of the divisors smaller than `n`, needed for the classification of perfect, abundant and deficient numbers:

{{code: NT-01/divisors.cpp region=sum-class}}

And the locker puzzle as a program, for checking the claim about squares:

{{code: NT-01/divisors.cpp region=lockers}}

The trace table follows 360 pair by pair, then checks the square rule, the lockers and the loop sizes:

{{trace: NT-01/divisors.trace.md}}

Notice the table of steps: for `n = 10¹²` the pair method takes 10⁶ steps, while the plain loop from 1 to `n` takes 10¹².

### Example 1 · Listing the divisors of 360

Test `d = 1, 2, 3, …` while `d · d ≤ 360`, so up to 18. The hits are 1, 2, 3, 4, 5, 6, 8, 9, 10, 12, 15, 18. Their partners are 360, 180, 120, 90, 72, 60, 45, 40, 36, 30, 24, 20. That is 24 divisors. In order: 1, 2, 3, 4, 5, 6, 8, 9, 10, 12, 15, 18, 20, 24, 30, 36, 40, 45, 60, 72, 90, 120, 180, 360.

The loop made 18 tests. A plain scan would make 360. The saving grows with `n`: for `n = 10¹²`, 10⁶ tests instead of 10¹².

Now try 36. The hits up to 6 are 1, 2, 3, 4, 6. The partner of 6 is 6, so it is recorded once. That gives 9 divisors, an odd number, and 36 is a perfect square.

### Example 2 · The best rectangle

You have `n = 360` square tiles and want to lay them as a full rectangle with the sides as close to equal as possible. The sides `a ≤ b` must satisfy `a · b = 360`. The largest divisor at most `√360 ≈ 18.97` is 18, so the sides are 18 and 20. The perimeter is `2 · (18 + 20) = 76`, the smallest of all rectangles.

**Why does the closest pair win?** For sides a and b with area 360, expand `(a + b)² = (a - b)² + 4ab`. The last term stays at 1440. The smaller the gap between the sides, the smaller their sum and therefore the perimeter. The pair 18 and 20 gives perimeter 76. A strip of 1 by 360 needs 722 units of boundary.

For a prime number of tiles, say 13, the only rectangle is 1 × 13. The code returns `best = 1` and partner 13.

The same loop answers "largest divisor not above `k`": for 360 and `k = 25`, the candidates are 24 (the partner of 15) and 20. The largest is 24.

### Example 3 · Why squares have an odd number of divisors

Group the divisors of `n` into pairs `(d, n/d)`. If `d ≠ n/d`, the pair has two different numbers. The only pair that can have equal members is `d = n/d`, meaning `d² = n`. So the number of divisors is `2 × (number of true pairs) + (1 if n is a square, else 0)`. It is odd exactly when `n` is a perfect square.

The program checks this for every `n` up to 20,000 and lists a few cases in the trace: 16 has 5 divisors, 36 has 9, 49 has 3, and 12 and 50 have 6 each.

The same pairing idea gives a quick test for a perfect number. A number is **perfect** when it equals the sum of its divisors smaller than itself. The first four are 6, 28, 496 and 8128, and the program finds exactly these below 10,000. A number is **abundant** if that sum is larger than the number (12 is: 1 + 2 + 3 + 4 + 6 = 16) and **deficient** if it is smaller. Below 10,000 the program counts 2,488 abundant, 7,508 deficient and 4 perfect numbers.

Finally, the loop also works for very large `n`. The trace ends with two numbers that have many divisors: 735,134,400 has 1,344 and 963,761,198,400 has 6,720. The pair method finds them with about 27,000 and 982,000 tests.

> [!why]
> **Why testing up to** `√n` **is enough.** Suppose `d` divides `n` and `d > √n`. Then the partner `e = n / d` satisfies `e < √n`, since `e · d = n` and `d` is large. So `e` is a divisor at most `√n`. The loop meets `e` and records `n / e = d`. Every large divisor is found as the partner of a small one. No divisor is missed, and none is counted twice unless `d = e`, which the check `d != n / d` handles.

### What it costs

| Task | Steps | Example |
|---|---|---|
| list divisors of one `n` | `√n` plus sorting the list | 10⁶ for `n = 10¹²` |
| count or sum divisors | `√n` | the same |
| test primality | up to `√n` | the same |
| divisors of `q` numbers | `q · √n` | 100 numbers near 10¹²: 10⁸ |
| all divisors of every number up to `N` | `N log N` by a sieve | see the next section |

The list itself is small: a number up to 10¹⁸ has at most 103,680 divisors. The sort inside `divisorsOf` is cheap compared with the loop. For `q = 10⁵` queries with `n ≤ 10⁶`, the loop approach costs 10⁸ steps, which is acceptable; for `n ≤ 10¹²` it would be 10¹¹, which is too slow. Then you factor with primes, as the next section shows.

### Where the picture breaks

- **A zip has two straight sides.** The partners `n / d` are not evenly spaced. They come down faster at first and slower later.
- **The zip can be shut early.** If you only want to know whether `n` has any divisor above 1, you can stop at the first hit. The picture shows the full zip.
- **The picture has no zero.** Divisors of 0 make no sense for this loop. The code assumes `n ≥ 1`.
- **Negative numbers.** The divisors of −12 are those of 12 and their negatives. Take the absolute value.
- **A zip with a lone tooth.** Only perfect squares have one. The code must treat that tooth once.

### Common mistakes

> [!watch]
> **Looping** `d` **from 1 to** `n`. Symptom: time limit exceeded for `n = 10¹²`. Cause: `n` steps. Fix: stop at `d * d > n` and take the partner.

> [!watch]
> **Recording the middle divisor twice.** Symptom: a perfect square has an even divisor count, or a repeated entry. Cause: `d` and `n / d` are the same. Fix: add the partner only if `d != n / d`.

> [!watch]
> **Using** `int` **for** `d` **when** `n` **is near 2³¹.** Symptom: wrong results or an endless loop. Cause: `d * d` overflows. Fix: declare `d` as `long long`.

> [!watch]
> **Calling** `sqrt(n)` **for the loop bound.** Symptom: off-by-one errors for perfect squares near 10¹⁸. Cause: floating-point rounding. Fix: compare `d * d <= n` with integers.

> [!watch]
> **Forgetting that the partners come out in decreasing order.** Symptom: a list that is not sorted. Cause: the large divisors were appended as found. Fix: reverse the second list, or sort at the end.

> [!watch]
> **Counting 1 and** `n` **for the sum of proper divisors.** Symptom: perfect numbers not detected. Cause: the sum of proper divisors excludes `n` itself. Fix: stop short of `n`, and treat `n = 1` as a special case with sum 0.

> [!watch]
> **Running the loop for each of many numbers.** Symptom: one number up to 10¹² is fast, 10⁵ of them are not. Cause: each needs up to 10⁶ tests, together 10¹¹. Fix: if the numbers are small, go up to 10⁶ for example, prepare all counts with a sieve ([[NT-01.06]]). Otherwise look for a common structure.

### Check yourself

1. **Q1:** How many tests does the pair method make for `n = 10¹⁰`, and what does the plain loop need?

<details class="answer">
<summary>Show answer</summary>

The pair method tests `d` from 1 to `10⁵`, so 100,000 tests. The plain loop would need `10¹⁰` tests.

</details>

2. **Q2:** List the divisors of 48 and say whether the count is odd or even.

<details class="answer">
<summary>Show answer</summary>

The hits up to 6 are 1, 2, 3, 4, 6, with partners 48, 24, 16, 12, 8. The list is 1, 2, 3, 4, 6, 8, 12, 16, 24, 48, which has 10 divisors. The count is even because 48 is not a perfect square.

</details>

3. **Q3:** What are the sides of the most square rectangle with area 90?

<details class="answer">
<summary>Show answer</summary>

`√90 ≈ 9.49`. The largest divisor of 90 up to 9 is 9, and its partner is 10. The sides are 9 and 10.

</details>

4. **Q4:** What is the largest divisor of 360 not above 17?

<details class="answer">
<summary>Show answer</summary>

The divisors of 360 in order are 1, 2, 3, 4, 5, 6, 8, 9, 10, 12, 15, 18, 20 and so on. The last one not above 17 is 15.

</details>

5. **Q5:** Is 28 perfect, abundant or deficient?

<details class="answer">
<summary>Show answer</summary>

Its smaller divisors are 1, 2, 4, 7 and 14, which add to 28. So 28 is perfect.

</details>

6. **Q6:** How many rectangles with whole sides have the area 36, if `4 × 9` and `9 × 4` count as one?

<details class="answer">
<summary>Answer</summary>

Five: `1 × 36`, `2 × 18`, `3 × 12`, `4 × 9` and `6 × 6`. The nine divisors form four pairs, and the 6 is its own partner.

</details>

### Variants and extensions

- **Divisors in a range.** To find those between `lo` and `hi`, test both members of each pair against the range.
- **Many queries on small numbers.** If all numbers are at most `N`, a sieve that stores the divisors or smallest prime factors of every number is faster. It comes in the next section.
- **Divisor-based loops.** Problems that range over all divisors `d` of `n` and then over divisors of `n / d` often have a few thousand steps in total.
- **Common divisors.** The common divisors of `a` and `b` are the divisors of `gcd(a, b)`, so list the divisors of the gcd, not of both numbers.
- **Largest divisor with a property.** Walk the sorted list from the top and stop at the first that fits.
- **Primality.** The loop with no hit is a primality test. The sieve in later articles handles many numbers at once.

### What to practise next

- **Drill 1:** by hand, list the divisors of 100 with their partners. Say how many tests the loop makes and whether the count is odd.
- **Drill 2:** write `divisorsOf` and test it against the plain loop `1..n` for every `n` up to 3000 ([[CON-03.07]]).
- **Drill 3:** simulate the lockers for 200 doors and check that the open ones are exactly the squares, using your `divisorsOf` count.

### Quick recap

- Divisors come in pairs `(d, n / d)`, and one member is at most `√n`.
- Loop `d` from 1 while `d <= n / d`, record `d` and `n / d`, and record a square root once.
- A number has an odd count of divisors exactly when it is a perfect square.
- The closest factor pair uses the largest divisor not above `√n`. The same loop answers "largest divisor at most `k`".
- Use `long long` for `d` and compare `d <= n / d`, never a floating-point square root.
- The loop costs `√n` steps: 10⁶ for 10¹², but too slow for 10¹⁸ with many queries.

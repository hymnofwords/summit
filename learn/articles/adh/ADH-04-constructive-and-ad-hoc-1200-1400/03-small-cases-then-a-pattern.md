---
id: ADH-04.03
title: "Small cases then a pattern"
level: L3
hard: false
prereqs: [ADH-04.02]
cues: ["small cases then a pattern", "find the pattern", "brute force first", "write a table of small answers", "guess a formula and prove it", "n up to 10^18", "integer square root", "floor of n over k", "distinct values of n / k", "perfect squares", "divisors come in pairs", "first differences", "pattern breaks later", "check the boundary", "verify against brute force", "answer depends on n mod something"]
---

> [!story] The baker's test tin
> A baker is asked to make a wedding cake for four hundred guests. She does not mix four hundred portions at once on her first try. She bakes a tiny cake in a small tin and tastes it. Then a slightly bigger one. She writes down how much flour, sugar and butter each size needs, and soon she sees that sugar grows in step with flour, while butter grows in steps of two. By the fifth tin she knows the rule. She still bakes one more cake of a size she has not tried, to see that the rule holds, and only then she mixes the big batch. A competitive programmer meets the same situation when a statement gives `n` up to `10^18`: a plain count is out of reach, yet the answer for `n = 1, 2, 3, ...` is easy to compute by the definition. The small tins are the way in.

Section 01 started from an argument and let a formula follow. This section goes the other way: it starts from *numbers* and works towards an argument. That is how most people find a formula in practice, and it is a legitimate method. It only becomes dangerous when the guess is trusted without a reason. The recipe has five steps: write a slow program that follows the definition, tabulate it for small inputs, look at the table until a rule appears, explain *why* the rule holds, and test it on inputs that you did not use to find it.

### The picture: the baker's tins

> [!picture] A table of small cakes
> The baker keeps a notebook with one line per tin size. The notebook is the whole method.
>
> | In the bakery | In the problem |
> |---|---|
> | a tin of a given size | an input of a given small size `n` |
> | baking and tasting | running the slow program that follows the definition |
> | the notebook line for that size | one row of the table of small answers |
> | noticing "butter grows in steps of two" | spotting a pattern in the differences |
> | the written rule | the guessed formula |
> | asking why butter must grow that way | the proof or reason behind the formula |
> | a tin size she has not baked yet | a fresh test input, chosen where the rule is most likely to break |
> | the wedding cake | the large input, answered in a moment by the formula |

![A grid of sixteen boxes numbered one to sixteen in four rows. Under each box is the number of times that door is flipped, which is its number of divisors. Boxes one, four, nine and sixteen have an odd count and are highlighted.](img/doors.svg)

The picture of the doors above belongs to the second example below, but it shows the method well. If you simulate a corridor of sixteen doors by hand, you obtain the number of flips for every door. The table has a clear mark: the doors with an odd number of flips are 1, 4, 9 and 16. That is the observation. The reason follows from the table too, once you ask why a number would have an odd number of divisors.

The trace gives the table for the first problem: the number of different values of `n / k` (rounded down) for `n` from 1 to 12, together with the integer square root of `n`, the product `s(s + 1)` and the value of the formula we shall derive.

{{trace: ADH-04/quotients.trace.md}}

### The idea in plain words

**Write the slow program first.** It follows the definition word for word, with no cleverness. It may be quadratic or exponential. Its only job is to be right on tiny inputs. It will also be your *test oracle* later, the program you compare the fast one against.

**Make a table, not a list.** Print the answer for `n = 1, 2, ..., 15` in a column next to some natural companions: `n` itself, `n` modulo small numbers, the square root, the number of bits. A table lets the eye compare rows.

**Look for a few common shapes.**
- *Constant after some point.* The answer stops changing.
- *Linear or quadratic.* The *differences* between neighbouring answers are constant (linear) or themselves form a simple pattern (quadratic).
- *Periodic.* The answer repeats with some period; look at `n mod 2`, `n mod 3`, `n mod 4`.
- *Steps.* The answer stays flat and then jumps. Write down *where* it jumps. Here the jumps were at `n = 1, 2, 4, 6, 9, 12`, which are the numbers `1*1, 1*2, 2*2, 2*3, 3*3, 3*4`.
- *Powers or Fibonacci.* Ratios close to a constant suggest powers; each term equal to the sum of the two before suggests Fibonacci.

**Explain the pattern before you trust it.** A formula with no reason is a guess. Ask: what is special about the places where the answer changes? Why would the answer change by exactly this amount? A pattern you can explain is almost always right; a pattern you cannot explain needs more tests, and often fails.

**Test where it is likely to break.** Do not test only on random numbers. Test at the *boundaries* the pattern talks about: next to perfect squares if a square root appears, next to powers of two if bits appear, at multiples of the period if a modulus appears.

**Small tables can lie.** The number of regions into which `n` points on a circle cut a disk (joining all pairs) goes `1, 2, 4, 8, 16` for `n = 1..5` and then `31`. A pattern that fits five terms is still a guess. A reason, or a larger table, is the cure.

### A tiny example by hand

**Distinct quotients.** For `n = 6` compute `6 / k` rounded down for `k = 1..6`: `6, 3, 2, 1, 1, 1`. The different values are `6, 3, 2, 1`, four of them. For `n = 7`: `7, 3, 2, 1, 1, 1, 1`, again four. For `n = 8`: `8, 4, 2, 2, 1, 1, 1, 1`: values `8, 4, 2, 1`, four. For `n = 9`: `9, 4, 3, 2, 1, 1, 1, 1, 1`, five. For `n = 10` and `11` also five; for `n = 12`, six.

The counts are `1, 2, 2, 3, 3, 4, 4, 4, 5, 5, 5, 6`. The answer rises at `n = 1, 2, 4, 6, 9, 12`. Those are the *products of two neighbouring or equal numbers*: `1*1`, `1*2`, `2*2`, `2*3`, `3*3`, `3*4`. With `s` the integer square root of `n` (the largest `s` with `s*s <= n`), the guess is: the answer is `2s` when `n >= s(s + 1)` and `2s - 1` otherwise. Test: `n = 5`, `s = 2`, `s(s+1) = 6 > 5`, so `2*2 - 1 = 3`: correct. `n = 12`, `s = 3`, `12 >= 12`, so `6`: correct.

**Doors.** A corridor has sixteen closed doors. Pass 1 flips every door, pass 2 flips every second door, and so on up to pass 16. After the passes, which doors are open? Count the flips for door `d`: one for every pass `p` that divides `d`. Door 12 is flipped by passes 1, 2, 3, 4, 6 and 12: six times, an even number, so it ends closed. Door 9 is flipped by 1, 3 and 9: three times, so it ends open. The doors with an odd count in the picture are 1, 4, 9, 16: the perfect squares.

### The precise version

**Step 1: the slow program.**

{{code: ADH-04/snippets.cpp region=small-table}}

**Step 2: the table and the guess.** For distinct quotients the table is above. With `s` the integer square root, the guess is `2s` if `n >= s(s+1)`, else `2s - 1`.

{{code: ADH-04/snippets.cpp region=distinct-quotients}}

The integer square root is computed with `sqrtl` and then repaired: the loops move `s` down or up until `s*s <= n < (s+1)*(s+1)`. A floating-point root can be off by one near a perfect square when `n` is near `10^18`.

**Step 3: the second example.** The slow program is a direct simulation of the passes.

{{code: ADH-04/snippets.cpp region=doors-by-hand}}

The table shows that the open doors are the squares. The reason is the pairing of divisors, and the fast version only counts squares.

{{code: ADH-04/snippets.cpp region=open-doors}}

Rules to remember:

1. **Always have the slow program.** It produces the table and later checks the formula.
2. **Tabulate with companions** (`n mod 2`, `sqrt n`, differences).
3. **Write down where the answer changes.** The jump positions often carry the formula.
4. **Find the reason** before you trust the rule.
5. **Test at the edges** the pattern mentions, with numbers far from those you used to build it.
6. **Keep the slow program in the repository.** You will want it again the day the problem changes slightly.

### Why it works

**In one breath.** A pattern read from a table is only a conjecture; it becomes a solution when a short argument explains why the table has to look that way, and when a brute-force comparison over many inputs agrees.

**The full argument for the quotients.** Let `s` be the integer square root of `n`, so `s² <= n < (s+1)²`. Split `k` into two groups.

*Small `k` (from 1 to `s`).* Take `k < k'` both at most `s`. Then `n/k - n/k' = n(k' - k) / (k k') >= n / (k k')`. Since `k k' < s² <= n`, this is greater than 1. Two real numbers that differ by more than 1 have different integer parts, so all `s` values `floor(n/k)` for `k = 1..s` are different. Each is at least `floor(n/s) >= s`.

*Large `k` (above `s`).* Here `n/k <= n/(s+1) < s + 1`, so every value is at most `m = floor(n/(s+1))`. Because `s² <= n < (s+1)²`, the fraction `n/(s+1)` is at least `s²/(s+1) > s - 1`, so `m` is `s - 1` or `s`, and `m = s` exactly when `n >= s(s+1)`. In both cases `m(m+1) <= n`. Every value `v` from 1 to `m` does occur. Take `k = floor(n/v)`. Then `k >= s + 1`, because `v <= n/(s+1)`, so this `k` belongs to the large group. From `k <= n/v < k + 1` we get `n/(k+1) < v <= n/k`, so `floor(n/k) >= v`. From `k > n/v - 1` we get `n/k < nv/(n - v)`, and `nv/(n - v) <= v + 1` exactly when `v(v+1) <= n`, which holds. So `floor(n/k) = v`, and the large group produces exactly the values `1..m`.

*Overlap and total.* If `n >= s(s+1)` then `m = s`, while the smallest value of the small group is `floor(n/s) >= s + 1`. The groups do not overlap and the total is `s + s = 2s`. If `n < s(s+1)` then `m = s - 1`, while the small group starts at `floor(n/s) = s` (because `s² <= n < s² + s`). No overlap again, and the total is `s + (s - 1) = 2s - 1`. That is the formula from the table.

**The full argument for the doors.** Door `d` is flipped once for each divisor `p` of `d`. Divisors come in pairs `(p, d/p)` with `p != d/p`, unless `p = d/p`, that is `d = p²`. So the count of divisors is even for a non-square (all divisors pair up) and odd for a square (one divisor, the root, pairs with itself). An odd number of flips leaves a door open. The open doors are the squares not larger than `n`, and there are `floor(sqrt n)` of them.

**Check on the tiny examples.** The table for `n = 1..12` agrees with the formula in every row; the run below checks the formula for all `n` up to 20000 and for a few big values. The doors picture agrees with the flip counts computed by the simulation: 1, 4, 9 and 16 have odd counts.

### What it costs

The slow programs are quadratic or worse: the quotient search takes `n` steps, the door simulation takes about `n ln n` steps. They are fine for `n` up to a few thousand and hopeless for `10^18`. The fast versions take `O(1)` after computing a square root. The square-root repair loops run at most a couple of times.

Size of numbers: `n` up to `10^18`, `s` up to `10^9`, and `s * (s + 1)` up to about `10^18 + 10^9`, which fits into a signed 64-bit integer (limit about `9.2 * 10^18`). Computing `(s + 1) * (s + 1)` during the repair is also safe.

The run compares the formula with the definition for a list of values, including `10^6`, and then for every `n` up to 20000.

{{code: ADH-04/quotients.run.md}}

### Example problem E1: distinct quotients

> **Problem.** Given `n`, count the different values of `floor(n / k)` over all `k = 1, 2, ..., n`.
>
> Limits: `1 <= n <= 10^18`.
>
> Sample input: `12`. Sample output: `6`.

For `n = 12` the quotients are `12, 6, 4, 3, 2, 2, 1, 1, 1, 1, 1, 1`, and the distinct ones are `12, 6, 4, 3, 2, 1`.

**Plan.**
1. **Slow program.** A set of the quotients, `n` steps.
2. **Table and guess.** `2s` or `2s - 1`, where the break is at `s(s + 1)`.
3. **Proof.** The two groups above.
4. **Fast program.** Compute `s` by square root with repair, then compare `n` with `s(s + 1)`.

{{code: ADH-04/quotients.teach.cpp region=solve}}

The program was compared with the slow one on numbers from 1 to about 3000, with many inputs placed right at, one below and one above perfect squares and numbers of the form `s(s + 1)`. The hand-made inputs include every `n` from 1 to 9, then `12`, `15`, `16`, `20`, `24`, `25`, `99`, `100`, `110` and `3000`.

**Cost.** `O(1)` time.

**Contest version.**

{{code: ADH-04/quotients.contest.cpp region=snippet}}

### Example problem E2: doors in a corridor

> **Problem.** A corridor has `n` closed doors. Pass number `p` flips every `p`-th door, for `p = 1, 2, ..., n`. Print the number of doors that are open at the end.
>
> Limits: `1 <= n <= 10^18`.
>
> Sample input: `16`. Sample output: `4`.

The open doors in the sample are 1, 4, 9 and 16.

**Plan.**
1. **Slow program.** The simulation above.
2. **Table.** Open doors are the perfect squares.
3. **Reason.** Divisors come in pairs, except the square root.
4. **Answer.** `floor(sqrt n)`, computed with a repaired square root.

{{code: ADH-04/doors.teach.cpp region=solve}}

The program was compared with the simulation for `n` up to about 4000, including many values at and one below perfect squares. The hand-made inputs include `1`, `2`, `3`, `4`, `8`, `9`, `10`, `15`, `16`, `24`, `25`, `100` and `3999`.

**Cost.** `O(1)` time.

**Contest version.**

{{code: ADH-04/doors.contest.cpp region=snippet}}

### Where the picture breaks

> [!picture] Where the test tins stop helping
> The baker's notebook is a good model of "learn from small cases". It misses several things.
>
> | The baker says | What to remember |
> |---|---|
> | small tins show the rule | small cases can show a rule that fails later: the circle-cutting numbers 1, 2, 4, 8, 16 are followed by 31. A reason is a safeguard |
> | the notebook has one line per size | many problems have more than one input (`n` and `k`, a grid of `r` by `c`). Then the table is two-dimensional, and you must look along rows and columns |
> | she can bake any size | in a problem with a constraint like `n <= 10^18` you cannot even write the answer for the big size, so your slow program must be your only oracle at small sizes |
> | the rule is exact | in code, "exact" includes rounding: a square root in floating point can be wrong by one near a perfect square |

### Mistakes and misconceptions

> [!watch] Fitting a rule to too few rows
> A formula chosen to match five rows can match one thousand rows of a different rule too. Get more rows, and find the reason.

> [!watch] Testing only on random inputs
> A rule with a break at perfect squares is almost never tested by random numbers. Test the values `s²`, `s² - 1`, `s(s+1)` and `s(s+1) - 1` directly.

> [!watch] Trusting `sqrt` for large numbers
> `sqrt` on a `double` has 53 bits of precision; `10^18` needs 60. The result can be off by one, and the answer with it. Compute the root, then repair it with two loops, as in the code.

> [!watch] Mixing up integer and real division in the formula
> `floor(n / k)` for positive integers is the integer division `n / k` in C++. A cast to `double` before dividing changes the answer for large values.

> [!watch] Skipping the slow program because "it is too easy"
> The table and the final test both need it. It takes five minutes to write, and it finds mistakes that an hour of staring will not.

> [!watch] Guessing a pattern that depends on the table's range
> If the table runs only to `n = 12`, a rule such as "grows by one every three steps" cannot tell `n mod 3` from a slow square root. Extend the table until two different rules disagree, then decide.

> [!watch] Believing a table without knowing how it was made
> The answers for 1 to 6 come from a program that reads its input wrongly and always answers for `n + 1`. The pattern found is beautiful and shifted by one. Check at least two rows of the table by hand before you look for a rule.

### Check yourself

**1. Table.** What is the answer of the distinct-quotient problem for `n = 20`? Use the formula.

<details class="answer">
<summary>Show answer</summary>

The integer square root is `s = 4` because `16 <= 20 < 25`. The break is at `s(s + 1) = 20`. Since `20 >= 20`, the answer is `2s = 8`. The quotients `20, 10, 6, 5, 4, 3, 2, 2, 2, 2, 1, ...` give the distinct values `20, 10, 6, 5, 4, 3, 2, 1`: eight.

</details>

**2. Doors.** How many doors are open when `n = 50`?

<details class="answer">
<summary>Show answer</summary>

The squares up to 50 are `1, 4, 9, 16, 25, 36, 49`: seven doors.

</details>

**3. Why a square?** Door 36 has divisors `1, 2, 3, 4, 6, 9, 12, 18, 36`. Pair them up and say what is left.

<details class="answer">
<summary>Show answer</summary>

The pairs are `(1, 36)`, `(2, 18)`, `(3, 12)`, `(4, 9)`, and the divisor 6 pairs with itself. There are nine divisors, an odd number, so the door ends open.

</details>

**4. The break.** For which `n` between 1 and 30 does the distinct-quotient count go up compared with `n - 1`?

<details class="answer">
<summary>Show answer</summary>

At `n = 1, 2, 4, 6, 9, 12, 16, 20, 25, 30`: the numbers of the form `s²` and `s(s + 1)`.

</details>

**5. Precision.** Why is the repair loop in `distinctQuotients` needed?

<details class="answer">
<summary>Show answer</summary>

A floating-point square root of a number near `10^18` can be one too large or one too small, because `double` carries only 53 bits. The loops move `s` until `s*s <= n < (s+1)*(s+1)` holds exactly, in integer arithmetic.

</details>

**6. Spot the bug.** A student sees the counts `1, 2, 4, 8, 16` for `n = 1..5` in some problem and submits `2^(n-1)`. What is the lesson?

<details class="answer">
<summary>Show answer</summary>

A pattern that fits five rows is only a conjecture. For the circle-cutting count the next term is 31, not 32. The student should have computed more rows with the slow program, or found the reason for the doubling, before trusting it.

</details>

### Variants and extensions

- **Sums of quotients.** The same two-group split computes the sum of `floor(n / k)` over all `k` in about `sqrt(n)` steps: the large values come in blocks of equal quotients. The idea is also behind many number-theory tricks (see [[NT-06]] for the same trick inside sums over divisors).
- **Other flip rules.** If pass `p` flips doors `p, 2p, 3p, ...` only up to a limit, or only odd passes run, the table changes but the method does not.
- **Two parameters.** Tabulate a grid of answers for small `n` and `k` and read rows, columns and diagonals.
- **Eventually periodic.** If the table repeats after some point, find the period and the start, and reduce `n` modulo the period.
- **Recurrences.** If each row looks like a combination of earlier rows, you may be looking at a linear recurrence; fast evaluation of such recurrences is a topic of its own.

### What to practise next

- Go on to [[ADH-04.04]] for answers built from a repeating piece and a tail.
- Write the slow program for the sum of `floor(n / k)` and look for a rule in the table up to 30.
- Change the doors problem so that pass `p` flips every `p`-th door *only when* `p` is odd. Tabulate and look for the pattern.

### Quick recap

- Write the slow, plainly correct program first; it makes the table and later checks the rule.
- Look at differences, remainders, square roots and *where* the answer jumps.
- Explain the pattern. A reason turns a guess into a solution.
- Test at the boundaries the rule mentions, not on random numbers.
- Repair floating-point square roots with integer loops.
- Five matching rows are never enough on their own; the circle-cutting numbers show why.

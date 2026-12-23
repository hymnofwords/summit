---
id: NT-01.02
title: "Floor and ceiling with integers"
level: L2
hard: false
prereqs: [NT-01.01]
cues: ["floor", "ceiling", "round up", "round down", "ceil division", "integer division", "how many boxes", "how many trips", "at least k", "smallest k with k * b >= a", "multiples in a range", "round up to a multiple", "negative division", "a / b truncates", "sum of floor(n / i)", "integer square root", "quotient blocks"]
---

### How many boxes?

A shop packs eggs in boxes of six. You have 14 eggs. How many boxes can you fill completely? How many boxes do you need to hold all of them?

The first answer is 2. The second is 3. Both come from the same division, 14 ÷ 6 = 2.33…, but one rounds **down** and the other rounds **up**. These two roundings are the **floor** and the **ceiling**, written ⌊14/6⌋ = 2 and ⌈14/6⌉ = 3.

Contest statements are full of this question in disguise. "How many trips does the lift need?" "How many pages does the report fill?" "How many multiples of 7 are there between 20 and 200?" "In which row does cell number 37 sit?" Each is a floor or a ceiling of a quotient.

C++ integer division truncates towards zero. For `-6 / 3` that already gives the exact answer, −2. For `-7 / 3` it still gives −2, although the floor is now −3. The remainder tells you which of these two situations you are in. Throughout this section the divisor is positive.

> [!picture]
> **Everyday picture: eggs and egg boxes.** You have `a` eggs and boxes that hold `b`. Filling boxes one after another, you end with some full boxes and one box that holds the leftovers. The number of full boxes is the floor. The leftovers are the remainder. If there are any leftovers, you need one more box, and that count is the ceiling.
>
> | With the eggs | In the program |
> |---|---|
> | `a` eggs | the number `a` |
> | a box holds `b` | the divisor `b` |
> | full boxes | `a / b` for non-negative `a` (the floor) |
> | eggs left in the last box | `a % b` (the remainder) |
> | boxes needed for everything | the ceiling: floor plus one if the remainder is not 0 |
> | an empty last box is not needed | when the remainder is 0, floor and ceiling agree |

![Fourteen eggs in boxes of six. Two boxes are full and a dashed third box holds two eggs. Labels say floor of 14 over 6 is 2 full boxes with remainder 2, and the ceiling is 3 boxes needed, one more whenever something is left over.](img/eggs.svg)

### The idea in plain words

For a real number `x`, the **floor** ⌊x⌋ is the largest integer not above `x`, and the **ceiling** ⌈x⌉ is the smallest integer not below `x`. On the number line, the floor is the nearest whole mark to the left (or on `x`) and the ceiling is the nearest mark to the right (or on `x`). For an integer, both equal the number itself.

For whole numbers `a` and `b > 0`, the quotient `a / b` is a real number, and its floor and ceiling are what problems need. Every whole number `a` can be written in exactly one way as

`a = q · b + r`, with `0 ≤ r < b`.

Here `q` is the **floor** of `a/b` and `r` is the **floor remainder**. When `r = 0`, the ceiling is `q`. When `r > 0`, the ceiling is `q + 1`.

Two questions come up all the time, and each has a one-line answer:

- **What is the largest** `k` **with** `k · b ≤ a`**?** The floor, `⌊a/b⌋`. This counts how many whole boxes fit.
- **What is the smallest** `k` **with** `k · b ≥ a`**?** The ceiling, `⌈a/b⌉`. This counts how many boxes are needed to cover.

For `a ≥ 0`, a very common formula for the ceiling is `(a + b − 1) / b`. Adding `b − 1` pushes any leftover over the next multiple of `b` and leaves exact multiples alone.

### The precise version

Floor and ceiling of `a / b`, for any `a` (positive, zero or negative) and `b > 0`:

{{code: NT-01/floors.cpp region=floor-ceil}}

A positive remainder means the exact answer is a little above the truncated quotient, so increase it by one to get the ceiling. A negative remainder means the exact answer is a little below the quotient, so decrease it by one to get the floor. With zero remainder both answers equal the quotient. The identity `ceil(x) = -floor(-x)` is true mathematically, but negating the smallest signed integer in its own type would overflow.

For the floor remainder, calculate `a % b` first. Only a negative value needs b added to it. Adding b unconditionally can overflow. For example, if b is the largest signed 64-bit integer and a is 1, the answer is already 1.

{{code: NT-01/floors.cpp region=floor-mod}}

The trace shows division by 3 for every `a` from −7 to 7. Look at the row for `a = −7`. C++ gives quotient −2 and remainder −1. The floor is −3 and the floor remainder is 2, since −3 · 3 + 2 = −7.

{{trace: NT-01/floors.trace.md}}

For non-negative `a` there are two ways to write the ceiling:

{{code: NT-01/floors.cpp region=ceil-positive}}

The first, `(a + b − 1) / b`, is short. It fails when `a` is close to the largest `long long`, because the sum overflows. The second form takes `a / b` and adds one if there is a remainder. It never builds a number larger than `a`. The trace shows the problem: for `a = 9223372036854775802` and `b = 10`, the sum `a + 9` exceeds the largest `long long`.

Counting multiples and rounding up use the same tools:

{{code: NT-01/floors.cpp region=count-multiples}}

The multiples of `d` in `l..r` are those up to `r` minus those up to `l − 1`, so the count is `⌊r/d⌋ − ⌊(l−1)/d⌋`. Rounding `a` up to the next multiple of `d` is `⌈a/d⌉ · d`.

The same quotient and remainder split values into **places**. Seconds into hours, minutes and seconds is one division and one remainder at each level. A cell number in a grid with `w` columns becomes a row `i / w` and a column `i % w`:

{{code: NT-01/snippets.cpp region=seconds-split}}

{{code: NT-01/snippets.cpp region=index-to-cell}}

### Example 1 · Buses for a school trip

A school sends `n = 130` students on a trip. Each bus has 40 seats. How many buses are needed, and how many seats are empty?

The number of buses is `⌈130/40⌉ = 4`, because 3 buses hold only 120. The code is `130 / 40 + (130 % 40 != 0)`, which is 3 + 1. The empty seats are `4 · 40 − 130 = 30`.

Suppose instead there are 120 students. Then `120 / 40 = 3` and the remainder is 0, so 3 buses and no empty seats. The "plus one" only appears when the remainder is positive.

Now ask the reverse question. Each bus costs 50. The budget allows at most 180. How many buses can you afford? That is `⌊180/50⌋ = 3`. The first question wants "enough to cover" and uses the ceiling. The second wants "as many as fit" and uses the floor. If a statement says "at least", look for a ceiling. If it says "at most", look for a floor.

### Example 2 · Multiples in a range, and rounding up

How many multiples of 7 lie between 20 and 200, inclusive? The multiples up to 200 are `⌊200/7⌋ = 28`. The multiples up to 19 are `⌊19/7⌋ = 2` (namely 7 and 14). So there are `28 − 2 = 26`.

The formula `⌊r/d⌋ − ⌊(l−1)/d⌋` is easy to check by hand on a small range. For `l = 8`, `r = 13`, `d = 7`: `⌊13/7⌋ − ⌊7/7⌋ = 1 − 1 = 0`, and indeed no multiple of 7 lies in 8 to 13.

Rounding up works the same way. A parking meter sells time in blocks of 15 minutes. You park for 47 minutes. How many minutes do you pay for? `⌈47/15⌉ · 15 = 4 · 15 = 60`. For exactly 45 minutes, `⌈45/15⌉ · 15 = 45`: nothing is wasted.

The code is `roundUp(a, d) = ceilSafe(a, d) * d`. The demo program asserts that `roundUp(17, 8)` is 24, and that the same function gives 16 for 16, 8 for 1 and 0 for 0.

### Example 3 · The sum of floor(n / i)

Compute `S(n) = ⌊n/1⌋ + ⌊n/2⌋ + ⌊n/3⌋ + … + ⌊n/n⌋`. A loop over `i` takes `n` steps, fine up to about 10⁸. For `n = 10¹²`, it is hopeless. But the values `⌊n/i⌋` repeat a lot. For `n = 100`, the values for `i = 51` to `100` are all 1, and for `i = 34` to `50` they are all 2.

Here is the key fact. If `q = ⌊n/i⌋`, the largest `i` that gives the same quotient is `⌊n/q⌋`. So a loop can jump straight from the start of a block to its end:

{{code: NT-01/floors.cpp region=quotient-blocks}}

Each block adds `q` times its length. The number of blocks is at most about `2√n`. For `i ≤ √n` there are at most `√n` distinct `i`. For `i > √n` the quotient is below `√n`, so there are at most `√n` distinct values. The trace table checks this: for `n = 1,000,000`, there are 1999 blocks against a bound of 2000, and the sum is 13,970,034.

This is also the number of pairs `(i, j)` with `i · j ≤ n`: each `i` pairs with `⌊n/i⌋` values of `j`. Counting pairs this way is a first taste of how floors turn a double loop into one.

One more floor you will want is the integer square root, the largest `r` with `r² ≤ n`. A call to `sqrt` on a double can be off by one for large `n`, so correct the result:

{{code: NT-01/floors.cpp region=isqrt}}

> [!why]
> **Why the ceiling formula works.** Write `a = q·b + r` with `0 ≤ r < b`. If `r = 0`, then `(a + b − 1) / b = (q·b + b − 1) / b = q + (b−1)/b`, and since `(b−1)/b < 1`, the floor is `q`, correct. If `r ≥ 1`, then `a + b − 1 = q·b + (b + r − 1)` with `b ≤ b + r − 1 < 2b`, so the floor is `q + 1`, correct. The block jump has a similar proof. If `⌊n/i⌋ = q`, then `i ≤ n/q`, and the largest integer `i` still obeying `i·q ≤ n` is `⌊n/q⌋`. Every `i` between gives the same quotient, because the quotient cannot rise as `i` grows and cannot fall below `q` while `i·q ≤ n`.

### What it costs

| Task | Time | Watch out for |
|---|---|---|
| floor, ceiling, remainder of one pair | constant | negative `a`, sign of `%` |
| multiples in a range | constant | the `l − 1` end |
| sum of `⌊n/i⌋` by plain loop | `n` | too slow for large `n` |
| the same by quotient blocks | about `2√n` | the jump to `n / q` |
| integer square root | constant | doubles near the edge |

Every formula here uses two or three arithmetic operations. The loops cost only when you ask them to scan values. In 64-bit code, the real risk is overflow: `a + b − 1`, `q * b`, and `(r + 1) * (r + 1)` in `isqrt` all grow past the data. Keep operands below about 4 · 10¹⁸ when you multiply two of them.

### Where the picture breaks

- **Eggs are never negative.** The egg-box picture covers `a ≥ 0`. For negative `a`, C++ division rounds towards zero, and you must repair it.
- **A box holds a fixed number.** The picture does not say what happens when the box size is zero. Division by zero is undefined, so check `b > 0`.
- **Eggs come whole.** The ceiling of a fraction with integers is exact. With real numbers, `ceil(a / b)` on doubles can be wrong for values past 2⁵³.
- **One question at a time.** The picture covers "how many boxes". Problems often chain several divisions, like seconds into hours, minutes and seconds.
- **Floors do not distribute.** In general `⌊x + y⌋ ≠ ⌊x⌋ + ⌊y⌋`. For integers added inside, `⌊(a + k·b)/b⌋ = ⌊a/b⌋ + k` does hold.

### Common mistakes

> [!watch]
> **Using** `a / b` **as a floor for negative** `a`. Symptom: an answer one too large for negative inputs. Cause: C++ truncates towards zero. Fix: use a `floorDiv` that steps down when the division is inexact and `a < 0`.

> [!watch]
> **Writing** `ceil(a / b)` **with integers.** Symptom: no rounding up at all. Cause: `a / b` is already integer division, and `ceil` receives a whole number. Fix: write `(a + b − 1) / b`, or use the remainder test.

> [!watch]
> **Using** `(a + b − 1) / b` **near the top of** `long long`. Symptom: negative or small answers for huge `a`. Cause: the sum overflows. Fix: use `a / b + (a % b != 0)`.

> [!watch]
> **Using** `(a + b − 1) / b` **for negative** `a`. Symptom: a wrong ceiling on negative numbers. Cause: the formula assumes `a ≥ 0` and truncation equals floor. Fix: use `−floorDiv(−a, b)`.

> [!watch]
> **Counting multiples with** `r / d − l / d`. Symptom: an answer one too small when `l` is itself a multiple. Cause: the multiples up to `l`, not up to `l − 1`, were removed. Fix: use `(l − 1) / d`.

> [!watch]
> **Looping** `i` **from 1 to** `n` **for a sum of quotients with** `n = 10¹²`. Symptom: time limit exceeded. Cause: `n` steps. Fix: jump over blocks with `last = n / (n / i)`.

> [!watch]
> **Losing one element when splitting in halves.** Symptom: 7 people form two groups of `7 / 2`, and one person is in no group. Cause: both halves were rounded down. Fix: give the second group the rest, `n - n / 2`, which is the same as `(n + 1) / 2`. The two always add up to `n`.

### Check yourself

**Round a debt** A balance of −7 is divided into groups of 3. Which two consecutive multiples of 3 surround −7? Use them to find the floor and ceiling without a formula.

<details class="answer">
<summary>Show the reasoning</summary>

Write −9 ≤ −7 < −6. Dividing by positive 3 puts the answer between −3 and −2. C++ integer division gives −2 here, the ceiling. For positive 7 it gives 2, the floor. A nonzero remainder tells you that rounding matters. The sign tells you which direction truncation went.

</details>

1. **Q1:** What are `⌊−7/3⌋`, `⌈−7/3⌉` and the floor remainder of −7 divided by 3?

<details class="answer">
<summary>Show answer</summary>

−7/3 is −2.33…, so the floor is −3 and the ceiling is −2. The floor remainder is `−7 − (−3)(3) = 2`.

</details>

2. **Q2:** How many multiples of 12 are there from 100 to 1000?

<details class="answer">
<summary>Show answer</summary>

`⌊1000/12⌋ = 83` and `⌊99/12⌋ = 8`. The count is `83 − 8 = 75`. As a check, the first multiple is 108 and the last is 996, and `(996 − 108)/12 + 1 = 75`.

</details>

3. **Q3:** A file of 1,000,001 bytes is stored in blocks of 4096 bytes. How many blocks does it use?

<details class="answer">
<summary>Show answer</summary>

`⌈1000001/4096⌉`. Since `4096 · 244 = 999,424` and `4096 · 245 = 1,003,520`, the quotient is 244 with a remainder, so 245 blocks are needed.

</details>

4. **Q4:** For `n = 10`, list the blocks of equal `⌊10/i⌋` and find the sum.

<details class="answer">
<summary>Show answer</summary>

The quotients for `i = 1..10` are 10, 5, 3, 2, 2, 1, 1, 1, 1, 1. The blocks are `{1}` (10), `{2}` (5), `{3}` (3), `{4, 5}` (2) and `{6..10}` (1). That is five blocks. The sum is `10 + 5 + 3 + 4 + 5 = 27`, which matches the trace table.

</details>

5. **Q5:** Why does `(a + b − 1) / b` fail for `a = −4`, `b = 3`?

<details class="answer">
<summary>Show answer</summary>

`(−4 + 2) / 3 = −2 / 3`, which C++ truncates to 0. The true ceiling of −1.33 is −1. The formula relies on truncation acting as a floor, and that holds only for non-negative values. For `a = −5` it happens to give the right answer, −1, which is why testing a single negative value can mislead.

</details>

### Variants and extensions

- **Rounding to the nearest.** For `a ≥ 0`, `(2a + b) / (2b)` rounds `a/b` to the closest whole number, with halves going up.
- **Mixed radix.** Time, dates and grids are chains of quotient and remainder, one per unit.
- **Nested floors.** `⌊⌊n/a⌋/b⌋ = ⌊n/(ab)⌋`, so repeated halving needs no intermediate rounding worries.
- **Weighted block sums.** The same block jump handles `Σ i · ⌊n/i⌋` and many similar sums.
- **Inequalities.** To solve `k · b ≥ a`, take `k = ⌈a/b⌉`. To solve `k · b ≤ a`, take `k = ⌊a/b⌋`.
- **Real numbers.** On doubles, prefer an integer form of the condition; the floor of a double near 10¹⁶ is not reliable.

### What to practise next

- **Drill 1:** by hand, fill the table of `a / 4`, `a % 4`, floor, floor remainder and ceiling for `a` from −6 to 6, then check with a small program.
- **Drill 2:** write `multiplesIn` and test it against a plain loop for 1,000 random `l`, `r`, `d` ([[CON-03.07]]).
- **Drill 3:** compute `Σ ⌊n/i⌋` for `n = 10¹²` in under a second, then check your function against the plain loop for `n ≤ 3000`.

### Quick recap

- The floor counts "how many fit", the ceiling counts "how many are needed".
- `a = q·b + r` with `0 ≤ r < b` defines the floor `q` and the remainder `r`. The ceiling is `q`, or `q + 1` if `r > 0`.
- With a positive divisor, adjust the truncated quotient down for a negative remainder when finding the floor, or up for a positive remainder when finding the ceiling.
- Use `a / b + (a % b != 0)` for the ceiling of a non-negative `a`, which cannot overflow.
- Multiples in `l..r` number `⌊r/d⌋ − ⌊(l−1)/d⌋`.
- Quotients `⌊n/i⌋` come in about `2√n` blocks, and a jump to `n / (n / i)` visits each block once.

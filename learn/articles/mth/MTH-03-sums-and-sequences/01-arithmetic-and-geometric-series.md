---
id: MTH-03.01
title: "Arithmetic and geometric series"
level: L2
hard: false
prereqs: [LNG-03]
cues: ["arithmetic series", "geometric series", "common difference", "common ratio", "sum of a progression", "first plus last times n over 2", "1 + 2 + 4 + ... + 2^n", "sum of powers of two", "halving loop", "doubling array", "geometric sum modulo m", "infinite geometric series", "number of terms", "n(n-1)/2", "nested loop count", "closed form"]
---

### Two shapes of growth

Most sums that appear in programs come in two shapes. In the first, each term is the previous one **plus** a fixed amount: 3, 7, 11, 15, 19. In the second, each term is the previous one **times** a fixed amount: 1, 2, 4, 8, 16. The first is an **arithmetic series**, the second a **geometric series**.

You meet them whenever you count the steps of a loop. A loop that runs `i` from 1 to `n` and does `i` units of work inside adds up an arithmetic series. A loop that halves its problem each time and does work proportional to the size adds up a geometric series. If you can sum both in one line, you can read a running time straight off the code, and you can replace a loop of a billion steps by a formula.

In [[MTH-01.08]] you saw the formulas as tools. This section shows where they come from, so that you can rebuild them when you forget them, and uses them for three jobs that appear again and again: counting the terms, bounding a running time, and summing a geometric series modulo a number that is not a prime.

> [!picture]
> **Everyday picture: theatre rows and a ribbon cut in halves.** In a theatre, each row has two seats more than the one in front. In a different room, a ribbon of length 1 is cut in half, then the remaining half is cut in half again, and so on. The theatre is the arithmetic case: the rows grow by a fixed **step**. The ribbon is the geometric case: each piece is a fixed **fraction** of the last.
>
> | In the room | In the maths |
> |---|---|
> | the number of rows | `n`, the number of terms |
> | seats in the first row | `a`, the first term |
> | two more seats per row | `d`, the common difference |
> | the back row | `a + (n − 1)d`, the last term |
> | pairing the front row with the back row | pairs of equal total, `a + last` |
> | the first piece of ribbon | `1/2`, the first term |
> | each piece is half the last | `r = 1/2`, the common ratio |
> | the gap still uncovered | `r^n`, the part not yet cut off |

![Left: five theatre rows with 3, 5, 7, 9 and 11 seats, with the note first plus last equals 14, and five rows make 35. Right: a ribbon cut into pieces of one half, one quarter, one eighth and so on, with the note that the pieces add to one minus one over two to the n.](img/theatre.svg)

### The idea in plain words

**Arithmetic.** Write the terms of the series twice, once forwards and once backwards, and add them column by column:

| row | column 1 | column 2 | column 3 | column 4 | column 5 |
|---|---:|---:|---:|---:|---:|
| forwards | 3 | 7 | 11 | 15 | 19 |
| backwards | 19 | 15 | 11 | 7 | 3 |
| column sum | 22 | 22 | 22 | 22 | 22 |

Every column adds to the same amount, first plus last. There are `n` columns, so twice the sum is `n · (first + last)`. The sum is

`n · (first + last) / 2`.

The count of terms comes from the first and last values: `n = (last − first) / d + 1`. From 3 to 19 in steps of 4, that is `(19 − 3)/4 + 1 = 5` terms.

**Geometric.** Call the sum `S = 1 + r + r² + … + r^(n−1)`. Multiply by `r`: `rS = r + r² + … + r^n`. Subtract the second line from the first. Nearly every term cancels, and what is left is `S − rS = 1 − r^n`. So for `r ≠ 1`:

`S = (r^n − 1) / (r − 1)`.

For `r = 1` every term is 1 and the sum is `n`. If `|r| < 1`, then `r^n` shrinks towards 0 and the sum of infinitely many terms is `1 / (1 − r)`. For the ribbon, `r = 1/2` gives 2, and the pieces `1/2 + 1/4 + …` give 1.

Two consequences for programs are worth remembering. First, when `r ≥ 2`, the **last term is larger than all earlier terms together**: `1 + 2 + 4 + … + 2^(n−1) = 2^n − 1`, which is one less than the next power of two. Second, when `r < 1`, the whole infinite sum is only a constant times the first term. A loop that halves its work each round does about twice its first round, not `log n` times as much.

### The precise version

The arithmetic sum, with a first term `a`, a step `d` and `n` terms:

{{code: MTH-03/series.cpp region=arithmetic-sum}}

The product `n · (2a + (n − 1)d)` is always even, because either `n` is even or `n − 1` is even and the step multiplies it. So dividing by 2 at the end is exact. The values can pass 10¹⁸, so the function works in `__int128`.

The geometric sum for small cases, straight from the formula:

{{code: MTH-03/series.cpp region=geometric-sum}}

For large `n`, a problem may ask for the sum modulo `m`. When `m > 1`, dividing by `r − 1` via a modular inverse works exactly when `gcd(r − 1, m) = 1`. For example, 3 has inverse 3 modulo 8, while 2 has no inverse modulo 8. To handle every positive modulus, split the sum in halves and avoid division altogether.

`S(2k) = S(k) · (1 + r^k)` and `S(2k + 1) = 1 + r · S(2k)`.

{{code: MTH-03/series.cpp region=geometric-mod}}

Each call returns the sum and `r^n`, both modulo `m`. The code subtracts one for each set bit of `n` and halves once for each bit position below the highest. For positive `n`, including the base case, that makes `⌊log₂ n⌋ + popcount(n) + 1` calls. At `10¹⁸` there are 60 binary digits and 24 set bits, hence 84 calls.

How much work does a halving loop do? If each round scans the remaining items, the costs are `n, n/2, n/4, …`. Here is a function that adds those costs.

{{code: MTH-03/series.cpp region=halving-cost}}

The trace shows the formulas on small cases, then the large modular sums and the halving loop:

{{trace: MTH-03/series.trace.md}}

The first table lists five arithmetic series: `3, 7, 11, 15, 19` sums to 55, and `1 … 100` gives 5050. The second table shows geometric series: `1, 2, 4, …` for 10 terms gives 1023, and the ratio −2 gives 11. The modular line computes the sum of 10¹⁸ powers of two modulo 10⁹ + 7 in a few steps. The halving table shows that for `n = 10⁶` the loop does 1,999,993 units, below `2n`.

### Example 1 · A staircase of bricks

A mason builds a staircase. The first step uses 4 bricks, and each next step uses 3 bricks more than the one before. The top step uses 52 bricks. How many bricks in total?

The count of steps is `(52 − 4)/3 + 1 = 17`. The sum is `17 · (4 + 52) / 2 = 17 · 28 = 476`. Check with the pairing: 4 + 52 = 56, and there are 8.5 pairs, so `8.5 · 56 = 476`.

A common slip is to forget the `+ 1` in the term count. The number of terms is always one more than the number of gaps between them. Write out a tiny case to check: for 4, 7, 10 there are two gaps of 3 and three terms, and `(10 − 4)/3 + 1 = 3`.

The same argument gives nested loop counts. A loop for `i` from 1 to `n`, with an inner loop for `j` from 1 to `i`, runs `1 + 2 + … + n = n(n + 1)/2` inner steps. With `j` from `i + 1` to `n`, it runs `(n − 1) + (n − 2) + … + 0 = n(n − 1)/2`, which is the number of pairs.

### Example 2 · Doubling and halving

A program stores numbers in an array that **doubles** its capacity when full. Pushing `n` elements one by one copies the old contents at each doubling: 1, 2, 4, …, up to about `n`. The total copying is a geometric series, `1 + 2 + 4 + … + 2^k`, where `2^k ≤ n`. That sum is `2^(k+1) − 1 < 2n`. So the copying costs less than `2n` in total, and each push costs a constant amount on average.

A halving loop mirrors this. Suppose a procedure does `n` units of work, then calls itself on half the data, and so on until the size is 1. The total is `n + n/2 + n/4 + … + 1 < 2n`. The trace shows 1,999,993 units for `n = 10⁶` and 1,999,999,999,987 for `n = 10¹²`. The cost is linear, not `n log n`, because the work shrinks at every level.

Compare this with a loop that does `n` units of work at every one of `log₂ n` levels. That is `n log n`. Merge sort does that, because each level handles all `n` elements. Whether the work per level **shrinks** or stays the same decides the answer. A geometric series with `r < 1` adds up to a constant multiple of its first term. A constant series adds up to the number of terms times the term.

Powers of two have one more fact. `1 + 2 + 4 + … + 2^(n−1) = 2^n − 1`. In binary, the left side is the number with `n` one-bits, and adding 1 gives a single one-bit followed by `n` zeros. This is why a mask with the lowest `n` bits set is written `(1 << n) − 1`.

### Example 3 · A geometric sum modulo a composite

Compute `1 + 10 + 100 + … + 10^(n−1)` modulo `10⁶` for `n = 10¹⁸`. Here 9 does have an inverse because it is coprime to `10⁶`. The formula `(10^n − 1)/9` could therefore use modular division. But if the modulus changes to 9, the denominator becomes zero modulo 9. A single recurrence handles both cases.

The halving recurrence does not divide. For `r = 10`, `m = 10⁶` and `n = 10¹⁸`, the program finds `111111`: the number made of ones, cut to six digits. Indeed `1 + 10 + … + 10^5 = 111111`, and every further term ends in at least six zeros, so it adds nothing modulo 10⁶.

How does the recurrence work on a small case? Take `r = 2`, `n = 6`, no modulus. `S(6) = S(3) · (1 + 2³)`. And `S(3) = 1 + 2 + 4 = 7`, so `S(6) = 7 · 9 = 63 = 2⁶ − 1` ✓. For odd `n`, use `S(2k + 1) = 1 + r · S(2k)`: `S(7) = 1 + 2 · 63 = 127` ✓.

The code carries `r^k` along with the sum, because the doubling step multiplies by `(1 + r^k)`. Products use `__int128` so that two numbers below 10⁹ multiply without overflow. The program checks the recurrence against a plain loop on 2000 random cases with moduli up to 100 and compares the doubling run for `r = 2` with `2^n − 1`.

> [!why]
> **Why the subtraction trick works.** The sum `S` and the shifted sum `rS` share almost all their terms. In `S` the terms are `1, r, …, r^(n−1)`. In `rS` they are `r, …, r^n`. Everything from `r` to `r^(n−1)` appears in both, so it cancels in `S − rS`. The first term `1` of `S` and the last term `r^n` of `rS` are left over. That is why a whole series collapses to two terms. The halving recurrence is the same idea read the other way: the first `2k` terms are the first `k` terms plus the next `k`, and each of the next `k` is `r^k` times one of the first `k`.

### What it costs

| Task | Time | Notes |
|---|---|---|
| arithmetic sum from the formula | constant | use `__int128` when `n` is near 10⁹ or more |
| geometric sum from the formula | constant, plus a power | needs `r − 1` to be safe to divide by |
| geometric sum modulo `m` by halving | about `log n` steps | any `m`, any `r` |
| the same sum by a plain loop | `n` steps | fine for `n` below about 10⁸ |
| scan the remaining items before each halving | less than `2n` visits | `O(log n)` rounds |

Powers grow fast: `2⁶³` already passes the range of a signed 64-bit integer. A sum of 64 powers of two cannot be stored in `long long`. In modular arithmetic the risk is different: the product of two residues below `m` needs up to twice as many bits as `m`. For `m` near 10⁹ the product is near 10¹⁸ and fits, and for `m` near 10¹⁸ you need `__int128`.

### Where the picture breaks

- **A theatre has finite rows.** The arithmetic formula needs a definite count. With `d < 0` the terms eventually go negative, which no theatre does.
- **A ribbon never runs out.** The infinite sum `1/2 + 1/4 + …` equals 1 in mathematics. In a program there are only finitely many terms, and `double` stops adding anything once the pieces fall below its precision.
- **A ribbon is halved.** A ratio `r ≥ 1` has no ribbon: the pieces grow, and the sum has no limit.
- **Rows have whole seats.** Terms of an arithmetic series can be fractions or negatives. The pairing argument still works.
- **A single ratio.** Real growth often changes the ratio over time. Then the series is not geometric, and the formula does not apply.

### Common mistakes

> [!watch]
> **Counting** `n` **terms as** `last − first`. Symptom: every answer is off by one step. Cause: the count of terms is one more than the count of gaps. Fix: `n = (last − first) / d + 1`.

> [!watch]
> **Using** `(r^n − 1) / (r − 1)` **with** `r = 1`. Symptom: a division by zero. Cause: the formula assumes `r ≠ 1`. Fix: return `n` when `r = 1`.

> [!watch]
> **Dividing by** `r − 1` **modulo a composite.** Symptom: wrong answers for some moduli, or a crash on a missing inverse. Cause: `r − 1` may share a factor with `m`. Fix: use the halving recurrence, which has no division.

> [!watch]
> **Storing powers.** For signed 64-bit integers, `2^62` fits but `2^63` overflows. For base 10 the first failure is already `10^19`. Signed overflow has undefined behaviour. For an exact answer, check that every intermediate value fits. For a modular answer, widen each product before reducing it.

> [!watch]
> **Even a small final sum can hide an overflow.** With one term equal to `LLONG_MAX`, computing `first + last` already overflows. Widen before addition and check that the wider product fits. Alternatively, divide an even factor by 2 before multiplying if both factors can be formed safely.

> [!watch]
> **Claiming a halving loop costs** `n log n`. Symptom: a wrong running time and an unnecessary optimisation. Cause: counting `log n` levels at full cost. Fix: add the level costs as a geometric series.

> [!watch] **Forgetting the start of a geometric sum.** Symptom: `6 + 12 + 24 + 48` is computed as `2⁴ − 1 = 15`. Cause: this formula begins with 1. Fix: take out the first term: `6 · (1 + 2 + 4 + 8) = 6 · 15 = 90`. Check with the rule "twice the last minus the first": `96 − 6 = 90`.


### Check yourself

1. **Q1:** What is `7 + 10 + 13 + … + 52`?

<details class="answer">
<summary>Show answer</summary>

The number of terms is `(52 − 7)/3 + 1 = 16`. The sum is `16 · (7 + 52)/2 = 8 · 59 = 472`.

</details>

2. **Q2:** What is `3 + 6 + 12 + … + 768`?

<details class="answer">
<summary>Show answer</summary>

The ratio is 2 and the terms are `3 · 2^k`. Since `768 = 3 · 256 = 3 · 2⁸`, there are 9 terms. The sum is `3 · (2⁹ − 1) = 3 · 511 = 1533`.

</details>

3. **Q3:** An inner loop runs `j` from `i + 1` to `n` for every `i` from 1 to `n`. How many inner steps are there in total?

<details class="answer">
<summary>Show answer</summary>

For each `i` the loop makes `n − i` steps, so the total is `(n − 1) + (n − 2) + … + 0 = n(n − 1)/2`.

</details>

4. **Q4:** What does `1 + 1/3 + 1/9 + 1/27 + …` approach?

<details class="answer">
<summary>Show answer</summary>

The ratio is 1/3, so the infinite sum is `1/(1 − 1/3) = 3/2`.

</details>

5. **Q5:** What is the sum of `n = 10¹⁸` terms `1 + 1 + 1 + …`, taken as a geometric series with `r = 1`, modulo 7?

<details class="answer">
<summary>Show answer</summary>

With `r = 1` every term is 1, so the sum is `n`. Modulo 7 this is `10¹⁸ mod 7`. Since `10 ≡ 3 (mod 7)` and `3⁶ ≡ 1`, we get `10¹⁸ = (10⁶)³ ≡ 1`. The answer is 1. The halving recurrence also handles `r = 1`.

</details>

6. **Q6:** A rumour starts with 1 person. Each day everybody who knows it tells 2 new people. How many know it after 4 days?

<details class="answer">
<summary>Answer</summary>

`3⁴ = 81`. Each day the number triples, because everybody stays and brings two others. It is a single power and not a sum, since nobody is counted anew.

</details>

### Variants and extensions

- **Arithmetic-geometric series.** Terms like `i · 2^i` mix both shapes. They are solved by the same shifting trick, or by summation by parts in [[MTH-03.05]].
- **Sums of squares.** The terms grow in a pattern that is not arithmetic, but the sum has a closed form ([[MTH-03.02]]).
- **Sums over a range of terms.** The sum from term `p` to term `q` is the difference of two prefix sums.
- **Matrix form.** The pair `(S, r^n)` is advanced by a 2 by 2 matrix, which gives another way to do the modular sum.
- **Binary representation.** Sums of distinct powers of two are exactly the numbers written in binary.
- **Binary search on the sum.** When the question is "how many terms are needed to reach a total", the sum is increasing, and binary search finds the answer ([[SRC-03]]).

### What to practise next

- **Drill 1:** by hand, find the number of terms and the sum of `5, 9, 13, …, 101`. Check with a short program.
- **Drill 2:** write `geometricMod` and test it against a plain loop for 1,000 random `r`, `n` and `m` ([[CON-03.07]]).
- **Drill 3:** find the total work of a procedure that does `n` units, then three recursive calls on `n/3` of the data each, down to size 1. Is it `n`, `n log n` or something else?

### Quick recap

- An arithmetic series adds a fixed step. Its sum is the number of terms times the average of the first and last term.
- The number of terms is `(last − first)/d + 1`.
- A geometric series multiplies by a fixed ratio. Its sum is `(r^n − 1)/(r − 1)`, found by subtracting `rS` from `S`.
- For `|r| < 1`, the infinite sum is `1/(1 − r)`. For `r = 2`, the total is one less than the next power.
- Halving the size takes `O(log n)` rounds. Scanning the remaining items each round costs fewer than `2n` visits in total. With constant work per round, the total is `O(log n)`.
- Modulo any `m`, split the sum in halves: `S(2k) = S(k)(1 + r^k)`. It never divides.

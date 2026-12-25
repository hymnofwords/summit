---
id: DS-02.01
title: "O(1) range sums"
level: L2
hard: false
prereqs: [LNG-03]
cues: ["prefix sum", "prefix sums", "range sum", "sum of a subarray", "P[r] - P[l]", "half-open range", "O(1) query", "static array queries", "build in O(n)", "q queries on n values", "running total", "cumulative sum", "partial_sum", "prefix xor", "invertible operation", "equal split point", "long long prefix"]
---

### Why recomputing hurts

A shop records its takings for each of 200,000 days. The owner asks 200,000 questions of the form "what were the total takings from day `l` to day `r`?". The direct answer is a loop from `l` to `r`. A question about a long stretch costs up to 200,000 steps, and 200,000 such questions cost about 4 · 10¹⁰ steps. That is too slow for a one-second limit by a factor of a few hundred.

Notice how much work is repeated. Two questions that overlap add up many of the same days. What if we did the adding **once**, up front, and kept the running totals? Then the total for any stretch would come from two stored numbers.

That is the **prefix sum**. Define `P[i]` as the sum of the first `i` values. After one pass of `n` steps, `P` is ready, and the sum of any stretch is a single subtraction. The cost of `q` questions on `n` values drops from `O(n · q)` to `O(n + q)`.

The idea looks small, but it is one of the most reused tricks in the whole subject. Later topics rest on it: counting with prefix tables ([[DS-02.02]]), difference arrays ([[DS-02.03]]), the best stretch of an array ([[DS-02.04]]), and range queries on updated data ([[DS-07]]).

> [!picture]
> **Everyday picture: a water meter read at the end of each month.** A house has a water meter that only counts up. Each month's use is a small number, but the meter shows **everything used so far**. To know how much water the house used between the start of month 3 and the end of month 6, you do not add four monthly bills. You look at the meter at the end of month 6, look at the meter before month 3, and subtract.
>
> | At the house | In the program |
> |---|---|
> | the use in month `i` | the value `a[i]` |
> | the meter reading after month `i` | the prefix sum `P[i + 1]` |
> | the reading before the first month | `P[0] = 0` |
> | use from month `l` to month `r − 1` | `P[r] − P[l]` |
> | one reading costs one glance | one array read, `O(1)` |
> | writing down every reading once | building `P`, `O(n)` |

![Eight months of water use 2, 5, 1, 7, 3, 4, 6 and 2, with meter readings 0, 2, 7, 8, 15, 18, 22, 28 and 30. The use in months 3 to 6 is the reading 28 minus the reading 8, which is 20.](img/meter.svg)

### The idea in plain words

**The table.** Let `a` hold `n` values, numbered from 0. Make an array `P` of `n + 1` numbers with

`P[0] = 0` and `P[i + 1] = P[i] + a[i]`.

So `P[i]` is the sum of the first `i` values, `a[0] + … + a[i − 1]`. The extra slot at the front, `P[0] = 0`, stands for "the sum of nothing" and removes every special case at the start of an array.

**The query.** The sum of the values from position `l` up to but not including position `r` is

`P[r] − P[l]`.

Why? `P[r]` holds `a[0] + … + a[r − 1]`, and `P[l]` holds `a[0] + … + a[l − 1]`. Subtract, and the first `l` values cancel, leaving `a[l] + … + a[r − 1]`. This is the telescoping idea of [[MTH-03.03]]: the sum of a stretch is the difference of two prefix totals.

**Half-open ranges.** This book writes ranges as `[l, r)`: the left end is included and the right end is not. Then the number of values is `r − l`, an empty range has `l = r`, and two neighbouring ranges `[l, m)` and `[m, r)` join without a gap or an overlap. When the statement gives **inclusive** 1-based ends `l … r`, convert: with `P` as above and 1-based positions, the sum is `P[r] − P[l − 1]`. With 0-based inclusive ends it is `P[r + 1] − P[l]`. Pick one convention and write it as a comment.

**What operations work.** Subtraction undoes addition, and that is what made the formula possible. Any operation that can be **undone** has a prefix table:

- *Sums* are undone by subtraction.
- *Xor* is undone by xor: `X[r] ^ X[l]` is the xor of the stretch.
- *Counts* (a sum of 0s and 1s) are undone by subtraction ([[DS-02.02]]).
- *Products modulo a prime* are undone by multiplying with an inverse.

A running **maximum** cannot be undone. Knowing the largest value among the first `r` and among the first `l` does not tell you the largest value between them. Maximum and minimum queries need other tools ([[DS-07]]).

**It is static.** The table is built once. If a value changes, every prefix after it changes, and the table must be rebuilt. For questions mixed with updates, use a Fenwick tree or a segment tree ([[DS-08]]).

**Size of the numbers.** The prefix sums can be much larger than any single value. With 2 · 10⁵ values of size up to 10⁹, the total reaches 2 · 10¹⁴. Store `P` as `long long`, even when `a` fits in `int`.

### The precise version

Building the table:

{{code: DS-02/prefix.cpp region=build-prefix}}

Answering a range:

{{code: DS-02/prefix.cpp region=range-sum}}

A second use of the same table: the places where the sum on the left equals the sum on the right.

{{code: DS-02/prefix.cpp region=split-points}}

For a split after the first `k` values, the left sum is `P[k]` and the right sum is `P[n] − P[k]`. So you test each `k` in one step instead of two loops.

And the operations that can be undone:

{{code: DS-02/prefix.cpp region=invertible-ops}}

{{trace: DS-02/prefix.trace.md}}

The first table lists the eight values `2 5 1 7 3 4 6 2` and their prefix sums `0 2 7 8 15 18 22 28 30`. The second table compares loops with subtractions: the range `[3, 7)` sums to `28 − 8 = 20`, and the empty range `[5, 5)` gives `18 − 18 = 0`. The program checked every range of 1,000 random arrays. The line about splits shows the array `2 1 3 0 0 3 1 2`, whose total is 12, with equal halves after the first 3, 4 or 5 values. The xor table repeats the idea with `^` instead of `−`. The last line shows 2 · 10⁵ values of 10⁹ adding up to 2 · 10¹⁴.

### Example 1 · Water use between two months

The use in months 0 to 7 is `2 5 1 7 3 4 6 2` litres. How much did the house use from month 3 to month 6, inclusive?

With `P = 0 2 7 8 15 18 22 28 30`, the months 3 to 6 form the half-open range `[3, 7)`. Then `P[7] − P[3] = 28 − 8 = 20`. Check by adding: `7 + 3 + 4 + 6 = 20` ✓.

Now ten thousand such questions. Each costs two reads and one subtraction. The table costs eight additions once. For `n = 2 · 10⁵` and `q = 2 · 10⁵`, the total is about `4 · 10⁵` steps, instead of up to `4 · 10¹⁰`.

An easy mistake is to subtract `P[l − 1]` when `P` is shifted the other way. The check is to test the smallest cases: a range with one value (`r = l + 1`) must give exactly `a[l]`, and the whole array (`l = 0`, `r = n`) must give the total.

### Example 2 · Where can the line be cut in two equal halves?

An array is `2 1 3 0 0 3 1 2`. At which cut points `k` (between 1 and 7 values on the left) do both sides have the same sum?

The total is 12, so each side must be 6. The prefix sums are `0 2 3 6 6 6 9 10 12`. The prefix equals 6 at `k = 3, 4, 5`. So there are three cut points. The zeros in the middle are what make three of them.

The rule is `P[k] = P[n] − P[k]`, which says `2 · P[k] = P[n]`. For a loop of `n` steps, no inner loop is needed. This also tells you at once that if the total is odd, no cut exists when all values are integers.

The same idea answers "is there a position where the left sum equals the right sum with that element removed?": test `P[i] == P[n] − P[i + 1]`. When a problem asks about a balance point, think of prefix sums first.

### Example 3 · Why xor works and maximum does not

An array of numbers is `5 9 12 3 7 7 1`. What is the xor of the elements in positions 1 to 3?

Build `X` with `X[i + 1] = X[i] ^ a[i]`. The xor of `[1, 4)` is `X[4] ^ X[1]`. In the trace this is `3 ^ 5 = 6`, and the loop `9 ^ 12 ^ 3 = 6` agrees. The prefix `X[1]` cancels because `x ^ x = 0`: xor undoes itself.

Now try the largest value in positions 1 to 3 with a prefix maximum. Take the array `12 9 5 3`. Every prefix maximum is 12, because the first value is the largest, yet the largest value in positions 1 to 3 is 9. The stored numbers say nothing about the middle. There is no subtraction for maximum, so a prefix table cannot answer maximum queries.

The checklist is short. Ask: "if I know the answer for the first `r` values and for the first `l` values, can I get the answer for the values between?" For sums, xor and counts, yes. For maximum, minimum and gcd, no.

> [!why]
> **Why the table works for every pair of ends.** The identity `P[r] − P[l] = a[l] + … + a[r − 1]` holds for any `l ≤ r`, because both prefixes contain `a[0] … a[l − 1]` and only the larger one contains the rest. So one stored number per position carries the information of all `n(n + 1)/2` stretches at once. The table replaces `O(n²)` pre-computed answers by `O(n)` numbers, because every stretch is a **difference** of two of them.

### What it costs

| Task | Time | Extra memory |
|---|---|---|
| build `P` for `n` values | `O(n)` | `n + 1` numbers |
| one range sum | `O(1)` | none |
| `q` range sums | `O(n + q)` | `n + 1` numbers |
| the same by looping | `O(n · q)` | none |
| one value changes | `O(n)` to rebuild | — |

Compare `O(n + q)` with `O(n · q)`. For `n = q = 2 · 10⁵`, that is `4 · 10⁵` against `4 · 10¹⁰`. The table pays for itself after only a few queries.

The `P` array of `long long` takes 8 bytes per entry, about 1.6 MB for 2 · 10⁵ values. Even for 10⁷ values it is 80 MB, which is the largest size most limits allow.

If you have only a single query, do not build the table: one loop costs `O(n)`, the same as the build.

### Where the picture breaks

- **A meter only goes up.** Real meters have non-negative use. A prefix sum may go down when values are negative, and the subtraction still works.
- **A meter is read once per month.** Here the table has a reading for every position, even where nothing was recorded.
- **Meters cannot be reset.** Changing one month's use would change every later reading. A program must rebuild the table, or use a different structure.
- **A meter reads sums.** It cannot read the largest month. Operations without an undo have no meter.
- **Readings fit on the dial.** A real dial has a limit and rolls over. A 32-bit `int` rolls over silently (or traps in a checked build). Use `long long`.

### Common mistakes

> [!watch]
> **A prefix array of size** `n` **instead of** `n + 1`. Symptom: the first range gets a wrong answer, or code reads `P[-1]`. Cause: no slot for "nothing". Fix: `P[0] = 0`, and `n + 1` entries.

> [!watch]
> **Mixing inclusive and half-open ends.** Symptom: every answer is off by one value. Cause: using `P[r] − P[l]` for an inclusive range. Fix: write the convention in a comment, and test a range of one value.

> [!watch]
> **Storing prefix sums in** `int`. Symptom: negative or wrong sums for large inputs. Cause: the total passes 2 · 10⁹. Fix: `long long`, and cast before adding.

> [!watch]
> **Using a prefix table for a maximum.** Symptom: wrong answers that look random. Cause: the operation has no inverse. Fix: use a sparse table or a segment tree ([[DS-07]]).

> [!watch]
> **Rebuilding the table inside the query loop.** Symptom: the answers are right, but the time limit is exceeded. Cause: for each of 10^5 queries, the loop adds up all 10^5 values again: 10^10 steps. Fix: build the table once, after reading the numbers and before the first query. Each query is then one subtraction.

> [!watch]
> **Using a table when values change.** Symptom: stale answers after an update. Cause: the table is static. Fix: rebuild if updates are rare, or use a Fenwick tree ([[DS-08]]).

> [!watch]
> **Taking** `r − l` **as the number of values in an inclusive range.** Symptom: averages that are too large. Cause: from 2 to 5, both included, there are four positions and not three. Fix: divide by `r − l + 1`. With a half-open range `[l, r)`, the number is `r − l`.

### Check yourself

1. **Q1:** For `a = 4 1 6 2 5`, what is `P`, and what is the sum of positions 1 to 3 (0-based, inclusive)?

<details class="answer">
<summary>Show answer</summary>

`P = 0 4 5 11 13 18`. Positions 1 to 3 form `[1, 4)`, and the sum is `P[4] − P[1] = 13 − 4 = 9`. Check: `1 + 6 + 2 = 9`.

</details>

2. **Q2:** With 1-based positions and `P[0] = 0`, what is the sum from `l` to `r` inclusive?

<details class="answer">
<summary>Show answer</summary>

Use `P[r] − P[l − 1]`. The first prefix includes all positions through `r`. Remove the first `l − 1` positions so that `l` stays in the sum. When `l = 1`, subtracting `P[0] = 0` keeps the whole prefix.

</details>

3. **Q3:** An array has 10⁶ values, each up to 10⁹ in size. How large can a prefix sum be, and which type holds it?

<details class="answer">
<summary>Show answer</summary>

Up to `10⁶ · 10⁹ = 10¹⁵`. That is far over the `int` limit of about 2.1 · 10⁹, and within `long long`.

</details>

4. **Q4:** An array of integers has a total of 17. Can it be cut into two parts of equal sum?

<details class="answer">
<summary>Show answer</summary>

No. Equal halves would each sum to 8.5, which is not an integer, so no cut point works.

</details>

5. **Q5:** Why can we build a prefix table for xor but not for the minimum?

<details class="answer">
<summary>Show answer</summary>

Xor can be undone: `x ^ x = 0`, so `X[r] ^ X[l]` removes the first `l` values. A minimum cannot be undone: the minimum of the first `r` values and of the first `l` values do not determine the minimum of the values in between.

</details>

6. **Q6:** Write the prefix array of `3 −1 2`, and use it for the sum of the last two values.

<details class="answer">
<summary>Answer</summary>

`P = 0 3 2 4`. The last two values are the range `[1, 3)`, so the sum is `P[3] − P[1] = 4 − 3 = 1`.

</details>

### Variants and extensions

- **Two dimensions.** A table `P[i][j]` of sums over the rectangle from the corner makes any rectangle sum cost four reads ([[DS-05]]).
- **Prefix sums with a modulus.** Store `P[i] mod m`, and add `m` before the final `% m` when subtracting.
- **Weighted prefix sums.** Keep both `P` and `Q[i] = Σ j · a[j]` to answer "sum of `j · a[j]` over a range" and "centre of mass" questions.
- **Counting, not summing.** Replace `a[i]` by 1 if the element has some property, else 0, and the table counts ([[DS-02.02]]).
- **Binary search on the table.** For non-negative values, `P` is sorted, so "the first position where the total reaches `T`" is a binary search ([[SRC-03]]).
- **Library function.** `std::partial_sum` builds the table in one call, but the explicit loop is clearer and has no surprises with types.

### What to practise next

- **Drill 1:** by hand, build the prefix sums of `3 8 1 9 4 2` and answer three range sums. Check with loops.
- **Drill 2:** write `rangeSum` for 1-based inclusive ends, then test it against a loop on 1,000 random arrays and every range ([[CON-03.07]]).
- **Drill 3:** build a xor table and test it on a handful of ranges. Then try the same for a maximum, and find the smallest array where it fails.

### Quick recap

- `P[0] = 0` and `P[i + 1] = P[i] + a[i]`. Build it once in `O(n)`.
- The sum of `a[l] … a[r − 1]` is `P[r] − P[l]`: two reads, one subtraction.
- It works for any operation that can be undone: sum, xor, counts.
- It does not work for maximum, minimum or gcd.
- It is static: an update forces a rebuild, or another structure.
- Use `long long` for the table.
- For one query, a loop costs the same as building the table.

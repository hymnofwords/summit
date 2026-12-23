---
id: DS-05.06
title: "Maximum-sum submatrix"
level: L3
hard: false
prereqs: [DS-05.01, DS-05.02, DS-02.04]
cues: ["maximum-sum submatrix", "maximum sum rectangle", "best rectangle in a grid", "fix two rows", "compress rows into column sums", "reduce 2D to 1D", "O(n squared m)", "count rectangles with sum zero", "pair of rows plus a stretch of columns", "transpose to make the smaller side the pair", "all rectangles of a grid", "rectangle with a given property", "column sums for a band of rows", "Kadane on column sums", "zero-sum submatrix count"]
---

> [!story] The rooftop plots
> Tara rents out space on a flat roof. The roof is divided into a grid of plots. Each plot makes money in a good month and costs money in a bad one, so each plot has a number: positive for profit, negative for loss. A tenant can rent any **rectangle** of neighbouring plots, and Tara wants to know which rectangle gives the biggest total. The roof has hundreds of rows and columns, so there are billions of rectangles. She cannot try them all.

A rectangle in a grid is fixed by four numbers: a top row, a bottom row, a left column and a right column. The trick of this article is to fix only the **two rows**, and let the columns take care of themselves. For a fixed top and bottom row, every column has one number, the total of the column between those two rows, and a rectangle with those rows is a **stretch** of those column totals. A hard 2D question becomes an easy 1D question, repeated for every pair of rows.

### The picture: pressing a band of rows flat

> [!picture] A rolling pin over a band of tracing paper
> Each row of the roof is a strip of tracing paper with numbers written on it. Pick a band of neighbouring strips and lay them on top of each other. Press a rolling pin over the stack, so that all the numbers in each column merge into one number, their sum. The band is now one single strip of column totals. Any rectangle that uses exactly this band of rows is a stretch of this one strip. To find the best rectangle, try every band, press it, and read off the best stretch.
>
> | On the roof and the paper | In a program |
> |---|---|
> | a strip of tracing paper | a row of the grid |
> | a band from strip `top` to strip `bottom` | a pair of rows `(top, bottom)` |
> | pressing the band flat | the column totals `col[c] = g[top][c] + ... + g[bottom][c]` |
> | adding one more strip to the band | `col[c] += g[bottom + 1][c]` for every `c`, in `O(m)` |
> | a stretch of the pressed strip | a rectangle with these rows and the columns `l..r` |
> | the best stretch of one strip | a 1D problem, solved in `O(m)` |
> | trying every band | the loop over `top` and `bottom`, `n(n + 1) / 2` pairs |

![A three by four grid with the rows 1, -2, 3, -1 and -4, 5, -6, 2 and 2, 2, -1, 3. Rows 1 and 2 are highlighted and an arrow from each column points to a row of column sums -2, 7, -7 and 5. The best stretch of that row is the single column 1 with sum 7.](img/squash.svg)

Here is every band of a small grid, pressed flat and searched for its best stretch.

{{trace: DS-05/compress.trace.md}}

The largest value in the last column is 7, from the band of rows 1 and 2 and the single column 1. The best rectangle (sum 7) is not the biggest single cell, which is 5. It comes from squeezing a **pair of rows**, which no search over single cells would find.

### The idea in plain words

**Every rectangle is a pair of rows and a stretch of columns.** For the rectangle with rows `top..bottom` and columns `l..r`, its sum is the sum over the columns `l..r` of `col[c]`, where `col[c]` is the total of column `c` over the rows `top..bottom`. So, for a fixed pair of rows, the best rectangle is the best stretch of `col`.

**The 1D problem.** "Find the stretch with the largest sum" is solved in one pass, by the scan of [[DS-02.04]]. For each column keep the best stretch that **ends** there. It is either the column alone, or the column added to the best stretch that ended at the column before. The answer is the largest of these.

**Fast column totals.** For a fixed `top`, start with all totals at 0 and let `bottom` grow from `top` to `n - 1`. When `bottom` grows by one, add that row to the totals. This costs `O(m)` for each new pair of rows and never rescans the band.

**The cost.** There are `n(n + 1) / 2` pairs of rows. Each costs `O(m)` for the update and `O(m)` for the scan. The total is `O(n² m)`. If the grid is tall and thin (`n` much bigger than `m`), swap the roles: transpose the grid first, so that pairs are chosen from the shorter side. Then the cost is `O(min(n, m)² · max(n, m))`.

**More than "maximum".** After the pressing, any 1D question about stretches can be asked. The trace uses the best sum. In E2 below, the question is "how many stretches have sum zero", answered by the map of [[DS-05.02]].

### A tiny example by hand

Take the grid with rows `1 -2 3 -1`, `-4 5 -6 2` and `2 2 -1 3`.

- Rows 0 to 0: the totals are the row itself, `1 -2 3 -1`. The best stretch is the single `3`.
- Rows 0 to 1: the totals are `-3 3 -3 1`. The best stretch is `3` (column 1).
- Rows 0 to 2: the totals are `-1 5 -4 4`. The best stretch is `5`. The stretch `5 -4 4` has sum 5 too.
- Rows 1 to 1: `-4 5 -6 2`, best `5`.
- Rows 1 to 2: `-2 7 -7 5`, best `7`.
- Rows 2 to 2: `2 2 -1 3`, best `6` (the whole row).

The answer is the largest of these: 7, the rectangle that is the single cell `(1, 1)` plus the cell `(2, 1)` below it: `5 + 2`.

### The precise version

The program has a loop over the top row, an inner loop over the bottom row that updates the column totals, and the 1D scan:

{{code: DS-05/submax.teach.cpp region=solve}}

Two details:

1. **The totals must be reset for every top row.** The line `vector<long long> col(m, 0)` sits inside the loop over `top`.
2. **The best starts at the smallest** `long long`**, not 0.** A rectangle must have at least one cell. If every plot loses money, the answer is a negative number.

How much work is it? The table shows the number of pairs of rows and the steps that the row-pair method takes for square grids, next to the number of rectangles in them (each of which would need its own sum).

{{code: DS-05/rowpairs.run.md}}

For a 400 by 400 grid, the method makes about thirty-two million steps. Looking at all rectangles one by one would mean six billion, even with prefix sums for each.

### Why it works

**In one breath.** Every rectangle has exactly one pair of rows and one stretch of columns, so searching all pairs of rows and, for each, all stretches, searches all rectangles, and each stretch has the sum that the rectangle has.

**The full argument.** We prove two things.

*Claim 1: the sum of the rectangle with rows `top..bottom` and columns `l..r` equals the sum of `col[l..r]`, where `col[c]` is the total of column `c` over those rows.* Add the cells of the rectangle column by column. The cells of column `c` in the rectangle add up to `col[c]`, and the rectangle's sum is the sum of those column sums over `c = l..r`.

*Claim 2: the program finds the best rectangle.* The rectangles correspond one to one to triples `(top, bottom, stretch)` with `top <= bottom`. For a fixed pair `(top, bottom)`, the 1D scan returns the best stretch of `col`, which by Claim 1 is the best rectangle with exactly those rows. Taking the maximum over all pairs gives the best rectangle.

*The 1D scan.* The best stretch that ends at column `c` has sum `col[c]` plus the best stretch ending at `c - 1` if that one is positive, and `col[c]` alone otherwise. So `cur = max(col[c], cur + col[c])`. [[DS-02.04]] proves it.

**Check on the tiny example.** For the pair of rows 1 and 2 the totals are `-2 7 -7 5`. The scan goes `cur = -2`, then `max(7, -2 + 7) = 7`, then `max(-7, 0) = 0`, then `max(5, 5) = 5`. The largest value of `cur` is 7. The best stretch is column 1 alone.

### What it costs

`O(n² m)` time and `O(m)` extra memory for the column totals. With the transpose trick the cost is `O(min(n, m)² · max(n, m))`. For a 400 by 400 grid that is about thirty million steps. For a 1000 by 1000 grid it is five hundred million, which is near the limit for one second in C++.

An alternative route uses the prefix sums of [[DS-05.01]]: the column totals for rows `top..bottom` are two lookups in a table of prefix sums **down** the columns. The cost is the same, but the loop avoids the repeated adding. The contest version below uses it.

### Example problem E1: the richest plot

> **Problem.** You are given a grid of `n` rows and `m` columns of integers. Print the largest sum of any rectangle of neighbouring cells (at least one cell).
>
> Limits: `1 <= n, m <= 400`, each cell between `-10^9` and `10^9`.
>
> Sample input: `3 4`, then the rows `1 -2 3 -1`, `-4 5 -6 2` and `2 2 -1 3`. Sample output: `7`.

**Plan.**
1. **Pairs.** A loop over `top` and over `bottom >= top`.
2. **Totals.** `col[c]` updated by adding row `bottom`.
3. **Scan.** The 1D scan of the column totals, with the best sum kept in a variable that starts at the smallest `long long`.
4. **Types.** A sum can reach `400 · 400 · 10^9 = 1.6 · 10^14`: `long long`.

{{code: DS-05/submax.teach.cpp region=solve}}

The sample gives 7, as in the trace.

The program was compared with a brute-force program that tries every rectangle and adds its cells. The 1,000 random inputs have up to 5 rows and 5 columns, with values between -3 and 3, between -15 and 15, and around `10^9` (with many cells at `-10^9`). The hand-made inputs include one negative cell, one positive cell, a grid where every cell is negative (the answer is the largest single cell), a grid of `10^9` and `-10^9` alternating, a 3 by 3 grid with alternating signs, a single column, a single row, and a grid of four cells all equal to `-10^9`.

**Cost.** `O(n² m)` time and `O(m)` extra memory.

**Contest version.** Prefix sums down the columns give the column totals of any band in one subtraction. The 1D scan is written as "prefix minus the smallest earlier prefix", which is the same as the scan above. It passed the same tests.

{{code: DS-05/submax.contest.cpp region=snippet}}

### Example problem E2: the quiet plots

> **Problem.** You are given a grid of `n` rows and `m` columns of integers. Print the number of rectangles of neighbouring cells (at least one cell) whose total is exactly zero. Two rectangles are different if their corners differ.
>
> Limits: `1 <= n, m <= 200`, each cell between `-10^9` and `10^9`.
>
> Sample input: `2 3`, then the rows `1 -1 0` and `-1 1 0`. Sample output: `12`.

For each pair of rows, press the band flat and count the stretches of `col` with sum zero, using the map of [[DS-05.02]]. In the sample, the band of row 0 alone gives `1 -1 0` with 3 quiet stretches, the band of row 1 alone gives `-1 1 0` with 3, and the band of both rows gives `0 0 0` with 6.

{{code: DS-05/zerorect.teach.cpp region=solve}}

The program was compared with a brute-force program that adds up every rectangle cell by cell. The 1,000 random inputs have up to 5 rows and columns, with values in `{-1, 0, 1}`, between -3 and 3, and around `10^9` with a checkerboard of signs. The hand-made inputs include one zero, one non-zero cell, a 2 by 2 grid of zeros (answer 9), a grid `1 -1 / -1 1`, a 3 by 3 grid with a row of zeros, a 2 by 3 grid of `10^9` and `-10^9`, a single row `1 -1 1 -1 1`, and a single column `2 -2 3 -3`.

**Cost.** `O(n² m log m)` with a map, `O(n² m)` with a hash table.

**Contest version.** For each band, sort the prefix sums of the column totals and add `c(c - 1)/2` for every group of `c` equal values. It passed the same tests.

{{code: DS-05/zerorect.contest.cpp region=snippet}}

### Where the picture breaks

- **A rolling pin presses all strips together.** In the program the band is built one strip at a time, adding the next row to the totals. The picture hides that this is why the cost is `O(m)` per pair and not `O(nm)`.
- **A band is a real stack of paper; a pair of rows is two numbers.** The program only stores the totals. It never needs the band itself.
- **The picture suggests a symmetric problem.** The rows and the columns play different roles in the method: pairs of rows, stretches of columns. That asymmetry is a free choice, and the smaller side is the better one for the pairs.
- **Pressing loses the cells.** Once the band is flat, the individual cells are gone. That is fine for sums and counts of zeros. If the question needs the largest cell in each rectangle, pressing does not help.

### Mistakes and misconceptions

> [!watch] Starting the best at 0
> If every cell is negative, the best rectangle is the largest single cell, which is negative. A program that starts with `best = 0` prints 0, which would mean an empty rectangle. Start from the smallest `long long`, and let the first stretch replace it.

> [!watch] Not resetting the column totals
> The array `col` must be zero for every new top row. If it still holds the totals from the last top row, every later band is wrong, and often only slightly, so it is easy to miss on small tests.

> [!watch] Letting the scan carry over a negative `cur`
> The scan is `cur = max(col[c], cur + col[c])`. Writing `cur = max(0, cur + col[c])` allows an empty stretch, which is the same mistake as starting the best at 0.

> [!watch] The wrong side for the pairs
> For 1,000 rows and 10 columns, choosing a top and bottom row gives `1,000 · 1,001 / 2 = 500,500` bands. Scanning 10 columns per band visits 5,005,000 entries. Choosing column pairs gives just `55 · 1,000 = 55,000` visits. Both counts exclude updating the running totals. Pair the shorter dimension.

> [!watch] Overflow in the totals
> A column total can reach `n · 10^9` and a rectangle `n · m · 10^9`. For `400 × 400` that is `1.6 · 10^14`. Use `long long` for `col` and for the sums.

> [!watch] Counting the same rectangle twice
> In the counting version, each pair `(top, bottom)` is visited once with `top <= bottom`, and each pair of prefix values `(j, i)` once with `j < i`. A loop over all `(top, bottom)` without `top <= bottom` counts rectangles twice (and some that are upside down).

> [!watch] A map that is not cleared
> The counting program starts a new map for every pair of rows, with `seen[0] = 1` in it. A map that survives from the last pair mixes the prefix values of different bands.

### Check yourself

**1. Predict.**
For the band of rows 1 and 2 in the trace, what are the column totals and the best stretch?

<details class="answer">
<summary>Show answer</summary>

The rows are `-4 5 -6 2` and `2 2 -1 3`. The column totals are `-2 7 -7 5`. The best stretch is the single column 1, with sum 7. (The stretch of the columns 1 to 3 would be `7 - 7 + 5 = 5`, which is smaller.)

</details>

**2. Find the bug.**
A student starts with `best = 0`. What does the program print for the grid `-1 -2` / `-3 -4`, and what is the right answer?

<details class="answer">
<summary>Show answer</summary>

It prints 0. Every rectangle has a negative sum, and the best one is the single cell `-1`. The right answer is -1. The fix is to start `best` at the smallest `long long`.

</details>

**3. Count the work.**
For `n = m = 400`, how many pairs of rows are there, and how many scan steps does the method make?

<details class="answer">
<summary>Show answer</summary>

There are `400 · 401 / 2 = 80,200` pairs of rows, and each costs about `m = 400` steps for the scan: `32,080,000` steps. Adding the new row to the totals costs the same again, so the whole program makes about sixty million simple steps.

</details>

**4. Which side?**
The grid has `n = 1000` rows and `m = 10` columns. What is the cost of choosing the pairs from the rows, and from the columns?

<details class="answer">
<summary>Show answer</summary>

Pairs of rows: about `500,000` pairs times 10 columns, which is `5 · 10^6` steps. Pairs of columns: 55 pairs times 1000 rows, which is `55,000` steps. The pairs should come from the shorter side, so transpose the grid, or write the loops with the columns outside.

</details>

**5. The same scan with prefix sums.**
For the totals `-2 7 -7 5`, compute the best stretch as "prefix minus the smallest earlier prefix".

<details class="answer">
<summary>Show answer</summary>

The prefix sums, starting with 0, are `0, -2, 5, -2, 3`. For each position the value minus the smallest earlier prefix is: `-2 - 0 = -2`, `5 - (-2) = 7`, `-2 - (-2) = 0` and `3 - (-2) = 5`. The largest is 7. It is the same answer as the scan, because "the best stretch ending here" is "this prefix minus the smallest earlier prefix".

</details>

**6. Counting zero rectangles.**
For the grid with one row `0 0`, how many rectangles have sum zero, and how does the method count them?

<details class="answer">
<summary>Show answer</summary>

There are three: the two single cells and the pair. The method takes the one band (row 0 alone), whose totals are `0 0`. The prefix sums are `0, 0, 0`, and the three equal values form `3 · 2 / 2 = 3` pairs, one per rectangle.

</details>

### Variants and extensions

- **Rectangles with a given sum or property.** Any stretch question can be asked of the pressed row: how many stretches have sum zero (E2), the longest stretch with sum zero, the smallest stretch with sum at least `S` (two pointers on non-negative totals).
- **The best rectangle of a fixed height or width.** The pairs of rows reduce to a single choice and the scan becomes a sliding window.
- **Rectangles that must contain a given cell.** Press the bands that contain the cell's row, and take the stretches that contain its column.
- **Three dimensions.** Fix two layers and two rows, and the problem is 1D again, at a cost of `O(n² m² p)`.
- **Faster methods.** There are `O(nm · min(n, m))` solutions for some variants, and subcubic ideas for others. The row-pair method is the standard tool for grids up to a few hundred.
- **Largest rectangle of ones, or of equal cells.** These are different problems that use stacks, not sums; the pressing idea does not help there.

### What to practise next

- **Drill 1:** write `bestRectangle` and test it against four nested loops on 200 random small grids.
- **Drill 2:** change E1 to print the rectangle's corners too (the smallest `top`, then `bottom`, `l`, `r` on ties).
- **Drill 3:** write the counting program with a sort instead of a map, and compare it with the map version on 100 random grids.

### Quick recap

- A rectangle is a pair of rows and a stretch of columns.
- For a fixed pair of rows, press the band into one row of column totals and solve a 1D problem on it.
- For a fixed top row, add the next row to the totals: `O(m)` per pair, so `O(n² m)` in all.
- Maximum sum: the scan `cur = max(col[c], cur + col[c])`, with the best starting at the smallest `long long`.
- Counting zero-sum rectangles: the map of [[DS-05.02]] on each pressed row.
- Choose the pairs from the shorter side, and use `long long`.

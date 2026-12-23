---
id: DS-05.01
title: "2D prefix sums"
level: L3
hard: false
prereqs: [DS-02.01]
cues: ["2D prefix sums", "rectangle sum in O(1)", "sum over a sub-rectangle", "prefix sums on a grid", "inclusion-exclusion on rectangles", "summed-area table", "cumulative sum table", "sum of a block of cells", "static grid queries", "four lookups per rectangle", "count cells with a property in a rectangle", "best k by k block", "sliding window on a grid", "build the table in one pass", "zero border row and column"]
---

> [!story] The solar field
> Mina looks after a solar field: a rectangle of panels arranged in rows and columns. Each night a logger writes down how much energy each panel made that day, in kilowatt-hours. A few broken panels drain a little power, so their number is negative. The manager keeps sending questions of one kind: "How much did the block from row 3 to row 8 and from column 2 to column 6 make?" Mina could add up the panels in each block, but the manager asks thousands of questions, and some blocks hold half the field.

This is the grid version of the range-sum problem from [[DS-02.01]]. On a line, one table of running totals answers any question with two lookups. On a grid, one table of running totals answers any rectangle with **four** lookups. The table takes one pass to build, and every question after that costs the same, however big the rectangle is.

### The picture: a carpet in four pieces

> [!picture] A carpet that is cut with one straight edge at a time
> Picture the field as a carpet laid on the floor, with the corner at the top left. A carpet fitter has measured every piece that starts at that corner: for each spot, the weight of the carpet from the corner to that spot. A customer wants the weight of a smaller rectangle somewhere in the middle. The fitter takes the big piece that reaches the bottom-right corner of the target. That piece is too heavy, because it also holds a strip above the target and a strip at its left. So the fitter takes those two strips away. The small corner, where the two strips overlap, has now been removed twice, so it goes back once.
>
> | On the carpet | In a program |
> |---|---|
> | the corner of the carpet | the cell `(0, 0)` and the zero border of the table |
> | a piece from the corner to a spot | the table entry `pre[i][j]` |
> | the big piece that reaches the target's bottom-right | `pre[r2 + 1][c2 + 1]` |
> | the strip above the target | `pre[r1][c2 + 1]` |
> | the strip at the left of the target | `pre[r2 + 1][c1]` |
> | the corner removed twice and put back once | `pre[r1][c1]` |
> | the weight of the target | the sum of the four terms, with signs `+ - - +` |

![A grid of three rows and four columns with the numbers 3 1 4 1 / 5 9 2 6 / 5 3 5 8. The rectangle in rows 1 to 2 and columns 1 to 3 is highlighted. On the right the big corner is 52, the strip above is 9, the strip at the left is 13 and the corner counted twice is 3, so the target is 52 minus 9 minus 13 plus 3, which is 33.](img/carpet.svg)

Here are the table and one query on a small grid, printed by a program.

{{trace: DS-05/prefix2d.trace.md}}

The numbers in the table grow towards the bottom right, because each entry holds everything above and to the left of it. The last line of the trace shows the point of the whole article: four numbers from the table give the same answer as adding six cells by hand.

### The idea in plain words

**Define the table.** For a grid `g` with `n` rows and `m` columns, let `pre[i][j]` be the sum of all cells in the first `i` rows and the first `j` columns. That is the rectangle from the top-left corner to right before row `i` and column `j`. Make the table one row and one column bigger than the grid, and fill row 0 and column 0 with zeros. The zeros are not decoration: they stand for "no rows" and "no columns", and they make the formulas work at the edges.

**Build it in one pass.** To get `pre[i][j]`, take what is above (`pre[i-1][j]`) and what is at the left (`pre[i][j-1]`). Both contain the rectangle that touches the corner and ends at `(i-1, j-1)`, so that overlap has been counted twice. Subtract it once (`pre[i-1][j-1]`). Then add the new cell `g[i-1][j-1]`.

**Ask any rectangle with four lookups.** For the cells with rows `r1..r2` and columns `c1..c2` (inclusive, 0-based):

> `sum = pre[r2+1][c2+1] - pre[r1][c2+1] - pre[r2+1][c1] + pre[r1][c1]`

**Why four?** A rectangle has four corners, and each lookup is the big piece that ends at one of them. The pattern plus, minus, minus, plus is the rule of **inclusion and exclusion**: take the whole, remove the two overlapping parts, add back what both removals took away.

**Where this is used.** Any question of the form "the total of something over a rectangle", asked many times about a grid that does not change. Counting works too: put a 1 in every cell that has the property and a 0 in every cell that does not. Then the rectangle sum is the number of cells with the property.

### A tiny example by hand

Take the grid in the trace: rows `3 1 4 1`, `5 9 2 6`, `5 3 5 8`. We want the rectangle in rows 1 and 2 and columns 1 to 3. The cells are 9, 2, 6, 3, 5 and 8.

- The big piece `pre[3][4]` holds all twelve cells and equals 52.
- The strip above is row 0 over columns 0 to 3. That is `pre[1][4] = 9`.
- The strip at the left is column 0 over all rows. That is `pre[3][1] = 13`.
- The corner `pre[1][1] = 3` is cell `(0, 0)`. It lies in both strips.

Then `52 - 9 - 13 + 3 = 33`. And the six cells do add up to `9 + 2 + 6 + 3 + 5 + 8 = 33`.

### The precise version

Here is the table as a small type with a query function. The query takes inclusive 0-based corners, which is the easiest way to avoid off-by-one mistakes: the table is the only place where we use "one past the end".

{{code: DS-05/snippets.cpp region=prefix2d}}

Counting cells that have a property uses the same type. Build a grid of marks first and feed that grid to the table.

{{code: DS-05/snippets.cpp region=marks2d}}

Two conventions are worth fixing in your head before you write any contest code:

1. **The table has size** `(n + 1) × (m + 1)`. Row 0 and column 0 are zeros. A grid cell `(i, j)` lives at table position `(i + 1, j + 1)`.
2. **Queries are inclusive on the grid, and the lookups are shifted by one.** `r2 + 1` and `c2 + 1` for the far corner, `r1` and `c1` for the near one.

### Why it works

**In one breath.** Every entry is the total of a rectangle from the corner, and a rectangle in the middle is a big corner piece minus two strips plus the part that both strips share.

**The full argument.** We prove two statements.

*Claim 1: the build formula gives the right entry.* Let `S(i, j)` be the true sum of the cells in the first `i` rows and `j` columns. Split that rectangle into four pieces: the rectangle of the first `i-1` rows and `j-1` columns, the strip of row `i-1` over the first `j-1` columns, the strip of column `j-1` over the first `i-1` rows, and the single cell `(i-1, j-1)`. Now `S(i-1, j)` holds the first piece and the strip of column `j-1`. And `S(i, j-1)` holds the first piece and the strip of row `i-1`. Adding the two counts the first piece twice and leaves out the single cell. So `S(i, j) = S(i-1, j) + S(i, j-1) - S(i-1, j-1) + g[i-1][j-1]`, which is the formula in the code. The base cases `S(0, j) = S(i, 0) = 0` are the border.

*Claim 2: the query formula gives the right rectangle.* The big piece `S(r2+1, c2+1)` is the target plus the rows above it plus the columns at its left plus the corner that is above and at the left of the target. Subtracting `S(r1, c2+1)` removes all rows above the target, including the corner. Subtracting `S(r2+1, c1)` removes all columns at the left, including the corner again. The corner is now removed twice but was only there once, so adding `S(r1, c1)` puts one copy back. What remains is the target.

**Check on the tiny example.** The corner piece `pre[1][1] = 3` is the single cell `(0, 0)`. It is part of the strip above (`pre[1][4] = 9` holds cells `3 1 4 1`) and of the strip at the left (`pre[3][1] = 13` holds cells `3 5 5`). So it was taken away twice, and adding it back once fixes the count.

### What it costs

Building the table touches every cell once, so it costs `O(nm)` time and `O(nm)` memory. Each query reads four entries, so it costs `O(1)`.

The program below answers random rectangle queries on a grid with a million cells in two ways: by adding the cells and by reading the table. It counts how many cells the first way reads and how many lookups the second way makes.

{{code: DS-05/queries.run.md}}

For a thousand queries the plain method reads over a hundred million cells, and the table makes four thousand lookups after one pass over the grid. The table has paid for itself after the first few queries.

Memory is the other cost. A table of `long long` for a 5,000 by 5,000 grid takes 200 megabytes. If the sums fit in an `int` (the largest possible total is under 2·10^9), use `int`. If the memory limit is tight and the questions can be sorted, a rolling table that keeps one row at a time is another option.

### Example problem E1: the best block

> **Problem.** You are given a grid of `n` rows and `m` columns of integers and a number `k`. A *block* is a square of `k` rows by `k` columns of neighbouring cells. Print the largest sum of the cells of any block.
>
> Limits: `1 <= n, m <= 1000`, `1 <= k <= min(n, m)`, each cell between `-10^9` and `10^9`.
>
> Sample input: `4 5 2`, then the rows `3 -1 4 1 -5`, `-9 2 6 5 3`, `5 -8 9 -7 9` and `3 2 -3 8 4`. Sample output: `16`.

**Plan.**
1. **Table.** Build `pre` once, in `O(nm)`.
2. **Every block.** The block whose top-left cell is `(i, j)` has its far corner at table position `(i + k, j + k)`. Four lookups give its sum.
3. **Maximum.** Keep the largest sum. Start from the smallest `long long`, because every sum can be negative.
4. **Overflow.** The biggest sum is `10^6` cells of `10^9`, which is `10^15`. That fits in a `long long` and does not fit in an `int`.

{{code: DS-05/block.teach.cpp region=solve}}

The sample: the table gives 12 block sums, shown below. The best block starts at row 0 and column 2, and its cells are `4`, `1`, `6` and `5`.

{{trace: DS-05/block.trace.md}}

The program was compared with a brute-force program that adds up the cells of every block one by one. The 1,000 random inputs have 1 to 7 rows and columns, a block size from 1 up to the smaller side, and values in three ranges: between -3 and 3, between -20 and 20, and between -10^9 and 10^9. The hand-made inputs include a single cell, a block as big as the whole grid, a grid where every cell is negative, a grid of `10^9` and `-10^9` where `int` would overflow, a single row, a single column, and a grid with `-10^9` everywhere.

**Cost.** `O(nm)` time and `O(nm)` memory.

**Contest version.** A second route avoids the table. For every top row, add up the `k` rows below it column by column, then slide a window of width `k` along the column sums. It does `O(n k m)` work, which is too slow when `k` is large, but it is a useful cross-check and it needs only one extra row of memory. It passed the same tests.

{{code: DS-05/block.contest.cpp region=snippet}}

### Where the picture breaks

- **A carpet has no negative weight.** A real carpet cannot weigh less than nothing, so the picture suggests that bigger pieces are heavier. In the table, an entry can be smaller than the entry above it. Never use the table to find "the first spot where the sum passes a target" with binary search unless every cell is at least zero.
- **A carpet is cut once; a table answers every question.** The fitter measures the pieces at the start, and the table is built once for the same reason. If a cell changes later, the table is out of date from that cell to the corner, and one change can touch `nm` entries. A changing grid needs a different tool (a tree over the grid).
- **A carpet is flat.** The picture shows two dimensions. In three dimensions the same idea works with eight lookups and the signs follow the parity of the corners. Four lookups is special to two.
- **A fitter sees the corners.** The picture does not tell you that the table is shifted by one: the zero border that makes the edges easy is not in the carpet.

### Mistakes and misconceptions

> [!watch] No zero border
> If the table is the same size as the grid, the formula reads `pre[-1][...]` for any rectangle that touches the top or the left edge. The cure is to make the table one bigger and keep row 0 and column 0 at zero. Without it you need special cases that are easy to get wrong.

> [!watch] Forgetting to subtract the overlap when building
> Writing `pre[i][j] = pre[i-1][j] + pre[i][j-1] + g[i-1][j-1]` counts the overlap twice. On a 2 by 2 grid of ones the last entry comes out as 5 instead of 4. Test the build on a grid of ones: every entry must be `i * j`.

> [!watch] Mixing inclusive and exclusive ends
> The table entries use "the first `i` rows" (exclusive). The query takes the cells `r1..r2` (inclusive). The lookups are `r2 + 1` and `c2 + 1` for the far corner and `r1` and `c1` for the near one. Writing `r2` instead of `r2 + 1` gives a rectangle that is one row too short. Decide on one convention for the query function and write it down.

> [!watch] Overflowing the table
> **Check intermediate sums too.** A row containing `10^9, 10^9, 10^9, −10^9` totals two billion, yet its third prefix is three billion. A 32-bit signed table already fails there. Use `long long` for the table and the additions and subtractions in each query.

> [!watch] Building the table inside the loop over queries
> A student sometimes writes the build code inside the function that answers one query. Then each query costs `O(nm)` again and the saving is gone. Build once, before the queries, and pass the table in.

> [!watch] Using the table on a grid that changes
> The table is for a **static** grid. If cells change between questions, the entries from that cell to the corner are wrong. Rebuild only if the changes are rare, or switch to a structure that supports updates.

> [!watch] Asking for a maximum or minimum
> Sums can be subtracted, so the table works. A maximum cannot be subtracted: knowing the maximum of the big piece tells you nothing about the maximum of the target. Maximum and minimum questions need other tools, such as sparse tables.

### Check yourself

**1. Predict.**
Using the table in the trace, what is the sum of the rectangle in rows 0 and 1 and in all four columns?

<details class="answer">
<summary>Show answer</summary>

The rectangle starts at the corner, so no strip has to be removed: the answer is `pre[2][4] = 31`. The cells are `3 + 1 + 4 + 1 + 5 + 9 + 2 + 6 = 31`. When `r1 = 0` and `c1 = 0`, the three other lookups hit the zero border and give 0.

</details>

**2. Find the bug.**
A student builds the table with `pre[i][j] = pre[i-1][j] + pre[i][j-1] + g[i-1][j-1]`. For a 2 by 2 grid of ones, what is `pre[2][2]`, and what should it be?

<details class="answer">
<summary>Show answer</summary>

The student's table gives `pre[1][1] = 1`, `pre[1][2] = 0 + 1 + 1 = 2` and `pre[2][1] = 2`. Then `pre[2][2] = 2 + 2 + 1 = 5`. It should be 4, because there are four cells. The cell `(0, 0)` was counted in both `pre[1][2]` and `pre[2][1]`, and the missing `- pre[i-1][j-1]` should have removed one of the copies.

</details>

**3. One cell.**
Show that the query formula returns the value of a single cell, and check it for the cell `(1, 1)` of the trace grid.

<details class="answer">
<summary>Show answer</summary>

For one cell, `r1 = r2 = r` and `c1 = c2 = c`. The formula is `pre[r+1][c+1] - pre[r][c+1] - pre[r+1][c] + pre[r][c]`. By the build rule, `pre[r+1][c+1] = pre[r][c+1] + pre[r+1][c] - pre[r][c] + g[r][c]`. Substituting, everything cancels except `g[r][c]`. For the cell `(1, 1)` the entries are `18 - 4 - 8 + 3 = 9`, and the grid cell is 9.

</details>

**4. Count the work.**
For `n = m = 1000` and `k = 100`, how many table lookups does E1 make, and how many cell reads does adding every block by hand need?

<details class="answer">
<summary>Show answer</summary>

There are `901 × 901 = 811,801` blocks. With the table, each costs four lookups: `3,247,204` in all. By hand, each block has `100 × 100 = 10,000` cells: `8,118,010,000` reads. The table makes the work about two thousand times smaller, and the build adds one more pass over the million cells.

</details>

**5. Which type?**
Each cell is at most `10^9` in absolute value and the grid is `1000 × 1000`. Does the table fit in an `int`?

<details class="answer">
<summary>Show answer</summary>

No. A single entry can be as large as `10^6 · 10^9 = 10^15`. Even three cells of `10^9` already exceed the `int` limit of about `2.1 · 10^9`. Use `long long`. For a grid of values from 0 to 1 the total is at most a million, and `int` is fine.

</details>

**6. Counting.**
How would you count the cells greater than 5 in the rectangle of rows 1 and 2 and columns 1 to 3 of the trace grid, using the table? What is the answer?

<details class="answer">
<summary>Show answer</summary>

Make a new grid of marks: 1 where the cell is greater than 5, otherwise 0. Build the table from the marks and query the same rectangle. The cells of the rectangle are 9, 2, 6, 3, 5 and 8, and the ones greater than 5 are 9, 6 and 8. The answer is 3.

</details>

### Variants and extensions

- **All blocks of a fixed size.** This is E1. Every block costs four lookups, so the whole grid costs `O(nm)`.
- **Counting by marks.** One table per property. For several properties (say, the grid holds letters), build a table for each letter and answer "how many of letter `x`" in `O(1)`.
- **Sums in three dimensions.** A cube is a box of eight corners, with signs given by the parity of how many lower corners are used. The table has `n·m·p` entries.
- **Range updates, then one read.** If the task is "add to many rectangles, then read the grid", use a **difference array** ([[DS-05.04]]) instead: it is the inverse of this table.
- **A rectangle whose sum is zero or a given value.** Fix the top and bottom rows and the problem turns into a line problem; see [[DS-05.06]].
- **Row and column prefix sums on their own.** When the questions are only rows or only columns, a table for each row is enough and uses less memory.

### What to practise next

- **Drill 1:** write `Prefix2D` from memory and test it on 100 random grids against four nested loops.
- **Drill 2:** change E1 so that it prints the top-left corner of the best block as well, with the smallest row and then the smallest column on ties.
- **Drill 3:** count the cells that are equal to their left neighbour in every rectangle query, using a mark grid.

### Quick recap

- `pre[i][j]` is the sum of the first `i` rows and the first `j` columns, with a zero border.
- Build: `pre[i][j] = pre[i-1][j] + pre[i][j-1] - pre[i-1][j-1] + g[i-1][j-1]`.
- Query for rows `r1..r2` and columns `c1..c2`: `pre[r2+1][c2+1] - pre[r1][c2+1] - pre[r2+1][c1] + pre[r1][c1]`.
- The signs come from inclusion and exclusion: whole, minus two strips, plus the corner that both strips removed.
- Build is `O(nm)`, every query is `O(1)`, and the sums need `long long`.
- Counting is summing marks: put 1 where the property holds.
- The table is for a grid that does not change; it does not work for maximum or minimum.

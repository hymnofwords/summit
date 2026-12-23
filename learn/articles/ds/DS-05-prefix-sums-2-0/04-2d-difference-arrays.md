---
id: DS-05.04
title: "2D difference arrays"
level: L3
hard: false
prereqs: [DS-05.01, DS-02.03]
cues: ["2D difference array", "add to a rectangle in O(1)", "many rectangle updates then one read", "four corner writes", "plus minus minus plus", "offline rectangle updates", "layers of overlapping rectangles", "count cells covered at least t times", "inverse of the 2D prefix sum", "spare row and column", "paint rectangles on a grid", "coverage count on a grid", "difference table then running total", "range add in two dimensions", "stack of sheets"]
---

> [!story] The film on the window
> Leo decorates shop windows. He sticks sheets of tinted film on a glass wall that is divided into a grid of squares. Every sheet covers a rectangle of squares, and sheets may overlap. One layer lets some light through, two layers let less, and so on. A customer asks: "How many squares have at least two layers?" Leo has two hundred thousand sheets and a wall with a million squares. If he paints each sheet square by square, a few big sheets will take forever.

In [[DS-02.03]] we added a value to a whole range of a row by writing at its two ends and taking one running total at the end. This article does the same in two dimensions: each rectangle costs **four** writes, whatever its size, and one 2D running total at the very end turns the table into the real grid. It is the exact reverse of the table in [[DS-05.01]].

### The picture: sheets of tinted film

> [!picture] Marking the corners of every sheet
> Instead of cutting and sticking a sheet, Leo marks only its four corners on a plan of the wall. A **plus** mark at the top-left corner means "from here on, one more layer, to the right and downwards". A **minus** mark right of the top-right corner means "stop here on this side". A **minus** mark right below the bottom-left corner means "stop here at the bottom". A **plus** mark at the diagonal corner puts back the part that both stops removed. At the end, one pass over the plan, adding up what he has passed on the left and above, tells him the layers of every square.
>
> | On the window | In a program |
> |---|---|
> | the plan with marks | the difference table `d` |
> | a sheet from `(r1, c1)` to `(r2, c2)` | one rectangle update |
> | a plus at the top-left corner | `d[r1][c1] += 1` |
> | a minus right past the right edge | `d[r1][c2 + 1] -= 1` |
> | a minus right below the bottom edge | `d[r2 + 1][c1] -= 1` |
> | a plus at the diagonal corner | `d[r2 + 1][c2 + 1] += 1` |
> | adding up what has been passed on the left and above | the 2D running total, as in [[DS-05.01]] |
> | the layers at a square | the value left in the table after the running total |

![On the left, a five by six table of corner marks: plus one, minus one, minus one and plus one for each of three sheets. On the right, the four by five board of layer counts after the running total, with the cells that have at least two layers highlighted.](img/sheets.svg)

Here is a small board with three sheets. The program prints the table of marks first and then the layers that the running total gives.

{{trace: DS-05/diff2d.trace.md}}

The table has twelve marks and looks like nothing. After one pass it becomes a clean picture of the layers, and eight squares have at least two of them.

### The idea in plain words

**Warm-up in one dimension.** To add `v` to the cells `l..r` of a line, write `d[l] += v` and `d[r + 1] -= v`. A running total of `d` then gives the line: from `l` on every total is `v` higher, and from `r + 1` on the minus cancels it. In the trace below, three additions on eight beds become six writes.

{{trace: DS-05/diff1d.trace.md}}

**The same trick in two dimensions.** A running total in two dimensions adds up everything above and to the left. A single `+1` at `(r1, c1)` so paints the whole quarter plane from `(r1, c1)` to the bottom-right corner of the table. To keep only the rectangle we have to cut off two strips. A `-1` at `(r1, c2 + 1)` removes the part to the right of the rectangle, in the rows from `r1` down. A `-1` at `(r2 + 1, c1)` removes the part below. These two cuts both removed the quarter plane that starts at `(r2 + 1, c2 + 1)`, so a `+1` there puts it back.

**Why the plus and minus signs look like the query formula.** The query in [[DS-05.01]] is "plus, minus, minus, plus" on four corners of the **prefix table**. The update here is "plus, minus, minus, plus" on four corners of the **difference table**. They are inverse operations: one builds the running total, the other undoes it.

**The workflow.** Make a table of zeros, one row and one column larger than the grid. For each rectangle make the four writes. When all updates are done, make one 2D running total in place. Then read the grid.

**When to use it.** The pattern is: *many rectangle updates first, questions about the final grid afterwards.* If the questions are mixed with the updates (update, ask, update, ask), this tool is too slow, because every question needs a fresh running total.

### A tiny example by hand

Three sheets on a board with 4 rows and 5 columns (rows and columns counted from 1): rows 1 to 3 and columns 1 to 4; rows 2 to 4 and columns 2 to 5; rows 3 to 4 and columns 1 to 2.

- The first sheet writes `+1` at `(1, 1)`, `-1` at `(1, 5)`, `-1` at `(4, 1)` and `+1` at `(4, 5)`.
- The second writes `+1` at `(2, 2)`, `-1` at `(2, 6)`, `-1` at `(5, 2)` and `+1` at `(5, 6)`.
- The third writes `+1` at `(3, 1)`, `-1` at `(3, 3)`, `-1` at `(5, 1)` and `+1` at `(5, 3)`.

The writes at row 5 and column 6 would fall off the board, which is why the table has a spare row and column. After the running total, the square `(3, 2)` holds 3: all three sheets cover it. The corner `(1, 5)` holds 0, because the first sheet stopped at column 4.

### The precise version

The 1D version as a function, and the 2D version as a small type:

{{code: DS-05/snippets.cpp region=diff1d}}

{{code: DS-05/snippets.cpp region=diff2d}}

The type has two methods. `add` makes the four writes for a rectangle with inclusive 0-based corners. `finish` makes the 2D running total and returns the grid. The spare row and column (`n + 2` by `m + 2` entries) absorb the writes that fall right outside the board.

Two details to keep straight:

1. **The writes use** `r2 + 1` **and** `c2 + 1`. They are the first row and column that the rectangle does **not** cover.
2. **The running total reads** `d` **and writes a new grid.** The formula is the build rule of [[DS-05.01]]: `a[i][j] = d[i][j] + a[i-1][j] + a[i][j-1] - a[i-1][j-1]`.

### Why it works

**In one breath.** The running total of a table that holds one `+1` is a quarter plane of ones, and four such quarter planes combine, by inclusion and exclusion, to one rectangle.

**The full argument.** Let `Q(r, c)` be the grid whose cell `(i, j)` is 1 when `i >= r` and `j >= c`, and 0 otherwise. That is the grid we get from a table that has a single `+1` at `(r, c)`, because the running total adds that 1 to every cell below and to the right of it.

*Claim: the rectangle with rows `r1..r2` and columns `c1..c2` equals `Q(r1, c1) - Q(r1, c2+1) - Q(r2+1, c1) + Q(r2+1, c2+1)`.* Take a cell `(i, j)` and check the four cases. If `i < r1` or `j < c1`, all four terms are 0 and the cell is not in the rectangle: correct. If `r1 <= i <= r2` and `c1 <= j <= c2`, the first term is 1 and the other three are 0: the cell is in. If `i > r2` and `c1 <= j <= c2`, the first and third terms are 1 and the others are 0, which gives `1 - 1 = 0`: correct. If `j > c2` and `r1 <= i <= r2`, the first and second terms are 1: `1 - 1 = 0`. If both `i > r2` and `j > c2`, all four terms are 1 and `1 - 1 - 1 + 1 = 0`. So the four quarter planes give exactly the rectangle.

Since the running total is linear (the total of a sum of tables is the sum of the totals), many rectangles can share one table and one pass.

**Check on the tiny example.** The first sheet's quarter plane starts at `(1, 1)`. The cut at `(1, 5)` removes the right-hand part, the cut at `(4, 1)` removes the bottom part, and the mark at `(4, 5)` puts back the corner that both cuts removed. After the pass, the first sheet's contribution is 1 on rows 1 to 3 and columns 1 to 4, and 0 elsewhere.

### What it costs

Making the writes costs `4q` for `q` rectangles. The running total costs `O(nm)`. The total is `O(q + nm)`, which for a million squares and two hundred thousand sheets is about two million steps. Painting every square of every sheet costs the total area of the sheets, which can be `q · n · m`, hundreds of billions.

The table needs `(n + 2)(m + 2)` entries. Under the limits below, at most 200,000 unit updates affect a cell. A 32-bit signed `int` handles those counts and the signed corner changes. With updates as large as `10^9`, a cell can reach `2 · 10^14`, so use `long long` throughout.

### Example problem E1: the sheets of glass

> **Problem.** A wall is a grid of `n` rows and `m` columns of squares. You stick `q` sheets of film on it. Each sheet covers all squares from row `r1` to row `r2` and from column `c1` to column `c2` (inclusive, 1-based). Print the number of squares that are covered by at least `t` sheets.
>
> Limits: `1 <= n, m <= 1000`, `0 <= q <= 2 · 10^5`, `1 <= t <= 2 · 10^5`.
>
> Sample input: `4 5 3 2`, then the sheets `1 1 3 4`, `2 2 4 5` and `3 1 4 2`. Sample output: `8`.

If `t` is larger than `q`, no square can have `t` layers, and the answer is 0.

**Plan.**
1. **Table.** Zeros of size `(n + 2) × (m + 2)`.
2. **Writes.** Four per sheet.
3. **Pass.** The 2D running total in place.
4. **Count.** After the pass, count the squares with a value of at least `t`.

{{code: DS-05/sheets.teach.cpp region=solve}}

The sample gives 8, as in the trace.

The program was compared with a brute-force program that adds one to every square of every sheet. The 1,000 random inputs have boards of up to 8 rows and columns, up to 8 sheets (sometimes none) and `t` from 1 up to 6, and some sheets cover whole rows. The hand-made inputs include no sheets at all, one sheet on a one-square board, two sheets on one square with `t = 2`, a sheet that covers a whole 3 by 3 board, two 2 by 2 sheets that overlap in one square, three overlapping sheets on a 4 by 5 board with `t = 2`, two sheets that each cover a full row, and a 5 by 5 board with two full sheets and one single square where only that square has three layers.

**Cost.** `O(q + nm)` time and `O(nm)` memory.

**Contest version.** A second route sweeps the rows. Each sheet is an event on its first row (start adding) and on the row after its last (stop adding). A 1D difference array over the columns holds the sheets that are active now, and one pass over it per row gives the layers of that row. It costs `O(nm + q)` as well, and it uses a different mechanism, which makes it a good cross-check. It passed the same tests.

{{code: DS-05/sheets.contest.cpp region=snippet}}

### Where the picture breaks

- **Film sheets are stuck on in a moment; marks are made one by one.** The picture suggests that after each sheet you can look at the wall. You cannot: the marks mean nothing until the final pass.
- **A wall has edges.** The sheet's plus mark at the diagonal corner can land outside the wall. The picture does not tell you that the table needs a spare row and a spare column for it.
- **Light is a physical quantity.** In the picture, more layers are darker, and two layers are never "negative". In a program, the updates can be negative or large, and the final values can be anything. The method does not care.
- **A plan with marks is easy to read at a glance.** To read one square of a **mixed** sequence of updates and questions, the program needs a tree over the grid ([[DS-05.01]] explains why a static table is not enough).

### Mistakes and misconceptions

> [!watch] No spare row and column
> With one-based inclusive endpoints, a rectangle reaching the bottom or right edge writes a cancellation at row `n + 1` or column `m + 1`. Allocate `(n + 2) × (m + 2)` to include those positions and index zero. Out-of-range `operator[]` access is undefined in the contest build. Use `at()` for a bounds check that throws.

> [!watch] One wrong sign
> The pattern is `+`, `-`, `-`, `+` in the order top-left, top-right-plus-one, bottom-left-plus-one, bottom-right-plus-one. A wrong sign makes a streak of the wrong value run to the edge of the board. Test with one sheet on a small board and print the result.

> [!watch] Forgetting the final running total
> The table of marks is not the grid. Reading cells straight from the table gives the marks (mostly zeros) and a count of "at least one layer" that is nearly zero. The 2D running total is the step that makes the grid.

> [!watch] Using `r2` and `c2` for the minus marks
> The minus marks go exactly **past** the rectangle, at `c2 + 1` and `r2 + 1`. With `c2` the rectangle loses its last column; with `r2` it loses its last row.

> [!watch] Mixing 0-based and 1-based corners
> The input is 1-based and many solutions are 0-based. Convert once, in one place. A sheet that is off by one gives an answer that is off by a row or a column, which is hard to see in a sample.

> [!watch] Asking a question between the updates
> This method is for "all updates, then all questions". If a question is asked after only some of the updates, the running total must be done again, and the time is back at `O(nm)` per question.

> [!watch] Too small a type for large updates
> If the updates add numbers up to `10^9`, the total over a cell can reach `q · 10^9`. Use `long long`. For plain counting of layers, `int` is enough.

### Check yourself

**1. Predict.**
In the trace of the three sheets, what value does the square in row 3 and column 2 hold, and why?

<details class="answer">
<summary>Show answer</summary>

It holds 3. The first sheet covers rows 1 to 3 and columns 1 to 4, the second covers rows 2 to 4 and columns 2 to 5, and the third covers rows 3 to 4 and columns 1 to 2. The square `(3, 2)` is inside all three.

</details>

**2. Find the bug.**
A program makes only the first write, `d[r1][c1] += 1`, for each sheet. What does it print for a 2 by 2 wall with one sheet that covers only the square `(1, 1)` and `t = 1`?

<details class="answer">
<summary>Show answer</summary>

It prints 4, but the answer is 1. The running total spreads the single `+1` over the whole quarter plane that starts at `(1, 1)`, which is all four squares. The other three writes are the ones that cut the quarter plane down to the sheet.

</details>

**3. One dimension first.**
In the 1D trace with the three watering rounds, what is the value of bed 5, and which entries of the table does it add up?

<details class="answer">
<summary>Show answer</summary>

Bed 5 holds 1. The table has `d[1] = 3`, `d[3] = 2` and `d[5] = -4`, so the running total up to index 5 is `3 + 2 - 4 = 1`. In words: the `+3` round ended at bed 4 (its `-3` sits at index 5), the `+2` round is still going, and the `-1` round starts at bed 5. The entry at index 5 is `-3 - 1 = -4`, and the bed's value is `3 + 2 - 4 = 1`.

</details>

**4. Work.**
For `q = 2 · 10^5` sheets on a 1000 by 1000 wall, how many table writes does the method make, and how many does painting every square make in the worst case?

<details class="answer">
<summary>Show answer</summary>

The method makes `4 · 2 · 10^5 = 8 · 10^5` writes plus one pass over about `10^6` squares. Painting every square makes up to `2 · 10^5 · 10^6 = 2 · 10^11` writes if every sheet covers the whole wall. The table method is about a hundred thousand times less work in that case.

</details>

**5. The spare row.**
A sheet ends at row `n`. Which table row does it write to, and why is the table `n + 2` rows high?

<details class="answer">
<summary>Show answer</summary>

It writes the minus marks at row `r2 + 1 = n + 1`. With 1-based rows the table needs rows 0 to `n + 1`, which is `n + 2` rows (row 0 stays empty but keeps the index arithmetic simple). The spare row holds the marks that would otherwise be lost, and it is never read after the running total.

</details>

**6. Online or offline?**
The updates and the questions come mixed: add to a rectangle, then ask the value of one square, again and again. Can the difference table answer them?

<details class="answer">
<summary>Show answer</summary>

Not efficiently. The value of one square needs the running total of the whole table up to that square, which costs `O(nm)` if done from scratch. A structure with updates, such as a 2D binary indexed tree, handles mixed sequences in `O(log n · log m)` for each step. The difference table is the right tool when all updates come first.

</details>

### Variants and extensions

- **Add a value** `v` **instead of 1.** Replace `+1` and `-1` by `+v` and `-v`.
- **Update then query rectangle sums.** After the pass, build the 2D prefix table of the final grid ([[DS-05.01]]). The two tables are inverse operations, so this pair is a common combination.
- **Coverage by the row sweep.** For very long and thin walls, the row-event version keeps the memory small.
- **One dimension.** [[DS-02.03]] covers it. Intervals on a line (meetings, strokes on a fence) are the one-dimensional case.
- **Three dimensions.** A box has eight corners with signs by parity; the running total is taken along each axis.
- **Parity or XOR updates.** If each sheet flips a state, the marks can be XORs instead of sums ([[DS-05.05]]).

### What to practise next

- **Drill 1:** write `Diff2D` from memory, run 200 random rectangle sets and compare with painting square by square.
- **Drill 2:** find the largest number of layers at any square and how many squares reach it.
- **Drill 3:** after the sheets, answer many "how many layers in total over this rectangle" questions by building the 2D prefix table of the result.

### Quick recap

- A rectangle update is four writes: `+v` at `(r1, c1)`, `-v` at `(r1, c2+1)`, `-v` at `(r2+1, c1)` and `+v` at `(r2+1, c2+1)`.
- One 2D running total, `a[i][j] = d[i][j] + a[i-1][j] + a[i][j-1] - a[i-1][j-1]`, turns the marks into the grid.
- The table has a spare row and column, because the far corner can fall right outside the board.
- Cost is `O(q + nm)` instead of the total area of the rectangles.
- Use it when all updates come before the questions; mixed sequences need a tree.
- It is the inverse of the 2D prefix table of [[DS-05.01]].

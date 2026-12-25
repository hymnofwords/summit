---
id: DP-01.07
title: "Grid DP"
level: L3
hard: false
prereqs: [DP-01.01, DP-01.04]
cues: ["grid dp", "dp on a grid", "two coordinates", "state is a cell", "move right or down", "best sum of a route across a grid", "path with negative cells", "largest square of free cells", "bottom-right corner of a square", "min of three neighbours plus one", "fill row by row", "rolling row", "border cells", "table for a rectangle", "maximal square", "route across a floor", "answer at the opposite corner"]
---

> [!story] The cleaning robot
> A cleaning robot starts in the top-left corner of a warehouse floor made of square tiles. Some tiles have a gold piece dropped on them (a gain) and some have a puddle (a cost). The robot can only move one tile to the right or one tile down, and it must end in the bottom-right corner. The manager wants the route with the best total. At every tile the robot arrives from one of two places: from above or from the left. So whatever the best route to this tile is, it is the best route to the tile above, or to the tile on the left, plus the tile itself. The manager writes the best total on every tile with chalk, row by row from the top-left, and when the chalk reaches the bottom-right corner the number there is the answer.

Many dynamic programming problems live on a grid. The state is a cell, written with two coordinates, and the transitions come from the neighbouring cells. This section builds two of them. In the first, a route moves right or down and collects numbers. In the second, the state is the corner of a square, and the transition looks at three neighbours. Both fill the table row by row.

### The picture: chalk on the floor

> [!picture] A number on every tile
> The robot's floor is the dynamic programming table.
>
> | On the warehouse floor | In the program |
> |---|---|
> | a tile | a **state**: the cell `(r, c)` |
> | the chalk number on the tile | the stored value `best[r][c]` |
> | the amount on the tile (gold piece or puddle) | the input value `a[r][c]` |
> | arriving from above or from the left | the two **predecessors** `(r - 1, c)` and `(r, c - 1)` |
> | choosing the better of the two | the `max` in the transition |
> | the top row and the left column, which have only one way in | the **border**, where one of the predecessors does not exist |
> | the start tile | the **base case** `best[0][0] = a[0][0]` |
> | the bottom-right tile | the cell that holds the **answer** |
> | the row of chalk numbers directly above the one you are writing | the only part of the table you need to remember (the rolling row) |

![A grid with three rows and four columns. The tile values are 1, 2, minus 3, 4 in the first row, minus 5, 6, 1, minus 2 in the second, and 2, minus 1, 5, 3 in the third. Each tile also shows its best total, and the best route, which goes 1, 2, 6, 1, 5, 3 and totals 18, is highlighted.](img/grid.svg)

The trace shows the same grid. First the tile values, then the table of best totals, and finally the route found by walking back from the corner.

{{trace: DP-01/route.trace.md}}

Look at the second row. The tile with value 6 has best total 9: arriving from above gives `6 + 3 = 9` (the tile above has best total 3), while arriving from the left gives `6 + (-4) = 2`. The better one is from above. Look at the tile with value 5 in the third row: from above `10`, from the left `8`, so it takes the one from above, `5 + 10 = 15`. In the end the corner holds 18, and walking back along the better predecessor at each tile gives the route.

### The idea in plain words

**Two coordinates, one state.** A cell of the grid is a state, and the question is: "what is the best total of a route that ends here?" For a grid with `h` rows and `w` columns there are `h · w` states.

**The last move tells you where you came from.** The route enters the cell either from above or from the left, so the best total is the cell's own value plus the larger of the two totals of the cells it can come from. On the first row there is nothing above and on the first column nothing to the left, so those cells have only one predecessor.

**Order of filling.** Both predecessors are earlier in row-by-row order, so the loops `for r` then `for c` fill the table correctly. Any order in which the cell above and the cell to the left come first would do, for example column by column.

**Negative values are no problem.** The method does not need the numbers to be positive. The route may not skip a tile, because it moves one step at a time, so negative tiles must be paid for if they are on the only way. This is the difference from the first section, where skipping a number was allowed.

**The state can be a corner.** For the second problem, the largest square of free cells, the state is a cell `(r, c)` seen as the bottom-right corner of a square. The value `side[r][c]` is the side of the largest all-free square whose bottom-right corner is that cell. The transition looks at three neighbours: above, left, and above-left. A square of side `s` ending at `(r, c)` contains a square of side `s - 1` ending at each of those three, so `side[r][c]` is one more than the smallest of the three values (and 0 if the cell is rock).

**Memory.** Row `r` needs only row `r - 1`. If the grid is large, keep two rows (or one row, updated in place) instead of the whole table.

### A tiny example by hand

**The route.** The grid has three rows and four columns. In row-by-column numbering from 1:

| row \ column | 1 | 2 | 3 | 4 |
|---|---:|---:|---:|---:|
| 1 | 1 | 2 | -3 | 4 |
| 2 | -5 | 6 | 1 | -2 |
| 3 | 2 | -1 | 5 | 3 |

The first row of `best` can only be entered from the left: `1`, then `1 + 2 = 3`, then `3 + (-3) = 0`, then `0 + 4 = 4`. The first column can only be entered from above: `1`, then `1 + (-5) = -4`, then `-4 + 2 = -2`. Now the inner cells:
- `(2, 2)` value 6: above 3, left -4. `6 + 3 = 9`.
- `(2, 3)` value 1: above 0, left 9. `1 + 9 = 10`.
- `(2, 4)` value -2: above 4, left 10. `-2 + 10 = 8`.
- `(3, 2)` value -1: above 9, left -2. `-1 + 9 = 8`.
- `(3, 3)` value 5: above 10, left 8. `5 + 10 = 15`.
- `(3, 4)` value 3: above 8, left 15. `3 + 15 = 18`.

The answer is 18, along the route `1, 2, 6, 1, 5, 3`.

**The square.** The grid (`.` is free, `#` is rock) has these rows: `..#.`, `....`, `.#..`. The table `side` is:

| row \ column | 1 | 2 | 3 | 4 |
|---|---:|---:|---:|---:|
| 1 | 1 | 1 | 0 | 1 |
| 2 | 1 | 2 | 1 | 1 |
| 3 | 1 | 0 | 1 | 2 |

Cell `(2, 2)` has the three neighbours 1, 1, 1, so `1 + 1 = 2`. Cell `(2, 3)` has above 0 (rock), so its side is 1. Cell `(2, 4)` has above 1, left 1 and above-left 0, so 1. Cell `(3, 3)` has above 1, left 0 (rock) and above-left 2, so `0 + 1 = 1`. Cell `(3, 4)` has above 1, left 1 and above-left 1, so 2. The largest value is 2.

### The precise version

The richest route. The first row and the first column are handled in the same loop by using 0 when a predecessor does not exist and the cell is not the start.

{{code: DP-01/snippets.cpp region=grid-route}}

The largest free square.

{{code: DP-01/snippets.cpp region=free-square}}

Rules to remember:

1. **State: one cell, two coordinates.** Say what `best[r][c]` means, including whether the cell itself is counted.
2. **List the predecessors.** The cells from which one move leads here. Remove those that fall outside the grid.
3. **Handle the borders in the loop,** not by writing the first row and column by hand, if you can. A single check `r > 0` and `c > 0` is enough.
4. **Fill in an order in which the predecessors come first.** Row by row fits "above" and "left".
5. **The answer is the cell that means "the whole problem".** The bottom-right corner for a route; the maximum over all cells for the square.
6. **Use** `long long` when sums can pass `2 · 10^9`: a route across a `1000 × 1000` grid collects up to 2000 values.

### Why it works

**In one breath.** A route to a cell is a route to a neighbour followed by one move, and the part before the last move must be a best route to that neighbour; for a square the same happens with smaller squares at three corners.

**The full argument.**

*The route.* Let `OPT(r, c)` be the largest total of a route from the top-left to `(r, c)` moving right or down. A route to `(r, c)` has a last move, from above or from the left, so it is a route to one of those cells, followed by `(r, c)`. If the route is a best one, the part before the last move must be a best route to its end, or we could swap in a better part and gain. So `OPT(r, c)` is the cell's value plus the larger of `OPT(r - 1, c)` and `OPT(r, c - 1)`, using only the neighbours that exist. Each of the two options is a valid route to `(r, c)`, so no larger value is possible. So the table is right by induction on `r + c`.

*The square.* Let `S(r, c)` be the side of the largest free square with bottom-right corner at `(r, c)`.

First, `S(r, c) <= 1 + min(S(r-1, c), S(r, c-1), S(r-1, c-1))` for a free cell. A free square of side `s >= 2` with bottom-right corner `(r, c)` contains three squares of side `s - 1`, with bottom-right corners at `(r - 1, c)`, `(r, c - 1)` and `(r - 1, c - 1)`. They are free because they lie inside the big one. So each of the three neighbours has `S >= s - 1`, which gives `s - 1 <= min(...)`.

Second, `S(r, c) >= 1 + min(...)`. Let `m` be the smallest of the three values. The three squares of side `m` at the neighbours together with the cell `(r, c)` cover a square of side `m + 1` ending at `(r, c)`: the top-left `m × m` part is the square at `(r - 1, c - 1)`, the top-right strip is covered by the square at `(r - 1, c)`, the bottom-left strip by the square at `(r, c - 1)`, and the corner cell is the cell itself. All of these are free, so the big square is free.

Together, `S(r, c) = 1 + min(...)` for a free cell and `S(r, c) = 0` for rock. On the first row and column, a square can only have side 1, and the formula gives that when the missing neighbours count as 0. The answer is the maximum of `S` over all cells, since every free square has a bottom-right corner.

**Check on the tiny example.** The route grid gave 18, and the trace lists the route `1, 2, 6, 1, 5, 3` whose sum is `1 + 2 + 6 + 1 + 5 + 3 = 18`. The square grid gave a maximum of 2, which is the 2×2 free block in rows 1 to 2 and columns 1 to 2, or the one at rows 2 to 3, columns 3 to 4. There is no 3×3 free square, because both 3×3 blocks of this grid (columns 1 to 3 and columns 2 to 4) contain a rock.

### What it costs

The route table has `h · w` cells and each costs a constant: `O(h w)` time, and `O(h w)` memory, or `O(w)` with one row. The square table is the same.

The run builds random `400 × 400` grids with an increasing share of rock and finds the largest free square in each.

{{code: DP-01/squares.run.md}}

With 1% rock, a free square of side 33 still exists in the 160 000 cells, while at 50% the side is only 3. The table takes the same 160 000 steps for every row of the run, no matter how the rock is spread.

A full table for a grid of `10^6 · 10^6` is impossible, but a grid of `3000 × 3000` has 9 million cells and fits easily with `int` and in half a second.

### Example problem E1: the richest route

> **Problem.** A grid has `h` rows and `w` columns of integers (they may be negative). Start in the top-left cell and finish in the bottom-right cell, moving one step right or one step down at a time. The score of a route is the sum of the cells it visits, both ends included. Print the largest score.
>
> Limits: `1 <= h, w <= 1000`, `|a| <= 10^6`.
>
> Sample input: `3 3` and the rows `1 -9 1`, `1 -9 1`, `1 1 1`. Sample output: `5`.

In the sample the best route goes down twice and then right twice, collecting `1 + 1 + 1 + 1 + 1 = 5` and avoiding both -9 cells.

**Plan.**
1. **State.** `best[r][c]` is the largest sum of a route from the top-left cell to `(r, c)`.
2. **Transition.** The cell's value plus the larger of the best of the cell above and the best of the cell to the left (whichever exist).
3. **Base.** `best[0][0] = a[0][0]`. **Answer.** `best[h - 1][w - 1]`.

{{code: DP-01/richpath.teach.cpp region=solve}}

On a single row or column there is only one route. The code starts from 0 only for the start cell and otherwise uses the one predecessor that exists. Using 0 for a missing neighbour inside a `max` would be wrong when the values are negative, which is why the code tests `r > 0` and `c > 0` separately.

The program was compared with a slow one that follows every route by plain recursion, going right or down until it reaches the corner, and keeps the best sum. The random grids have 1 to 5 rows and 1 to 5 columns with values from -9 to 9 in three modes: non-negative, non-positive and mixed. The hand-made inputs include a single cell, positive or negative, a single row of four, a single column of four, a 2×2 grid of positive and one of negative values, the sample, a 3×3 grid with a -100 in the middle and a ring of 5s around it, a 3×4 grid with a negative second row and a 2×3 grid of zeros.

**Cost.** `O(h w)` time and memory.

**Contest version.** Uses a large negative number for missing predecessors, so one `max` handles every cell.

{{code: DP-01/richpath.contest.cpp region=snippet}}

### Example problem E2: the largest free square

> **Problem.** A grid has `h` rows and `w` columns; each cell is `.` (free) or `#` (rock). Find the largest square made only of free cells and print its side length (0 if there is no free cell).
>
> Limits: `1 <= h, w <= 1000`.
>
> Sample input: `3 4` and the rows `..#.`, `....`, `.#..`. Sample output: `2`.

In the sample there are 2×2 free squares, for example the top-left one, and no 3×3 square.

**Plan.**
1. **State.** `side[r][c]` is the side of the largest free square whose bottom-right corner is `(r, c)`.
2. **Transition.** 0 for rock. For a free cell on the first row or column, 1. Otherwise one plus the smallest of the three neighbours above, left and above-left.
3. **Answer.** The largest value in the table.

{{code: DP-01/square.teach.cpp region=solve}}

The answer is not in the last cell: a big square may sit in a corner of the grid, so the program keeps the maximum while it fills.

The program was compared with a slow one that tries every top-left corner and every side length and checks all the cells of the square. The random grids have 1 to 7 rows and columns, and a rock share chosen between 5% and 44%. The hand-made inputs include one free cell, one rock cell, a row of five with a rock in the second position, a 3×3 grid of rock, a 3×3 grid of free cells, the sample, a 4×4 grid with a 2×2 rock block in the middle, a 5×5 grid cut by a full row of rock, a 4×6 grid with a rock column on the right and a rock row at the bottom, and a 2×7 chessboard.

**Cost.** `O(h w)` time and memory. The contest version can keep two rows.

**Contest version.** The same table with the rock test inside the loop.

{{code: DP-01/square.contest.cpp region=snippet}}

### Where the picture breaks

> [!picture] Where chalk on the floor stops helping
> The robot's floor shows a clean case. Real grid problems differ in several ways.
>
> | The floor says | What the program must also handle |
> |---|---|
> | the robot moves only right and down | if moves in other directions are allowed (up, left), a cell can be reached from many sides and the row-by-row order no longer works; this is a shortest-path problem on a graph ([[GR-03]], [[GR-04]]) |
> | every tile can be walked on | cells may be blocked; a blocked cell gets "no route" (a very small value for a maximum) so it can never be chosen |
> | the chalk shows only the best total | for the route itself you must store the choice made at each tile, or recompute it by walking back |
> | the grid is small | a `10^4 × 10^4` table is 100 million cells and does not fit as `long long`; keep two rows |
> | the answer is at the far corner | for the square the answer is the maximum over all cells, and for other problems it may be the best over the last row |

### Mistakes and misconceptions

> [!watch] Using 0 for a missing neighbour in a maximum
> On the first row there is no cell above. If you read `best[-1][c]` as 0 in a `max`, a negative route on the first row can be replaced by 0, which is wrong. Treat a missing predecessor as "not allowed".

> [!watch] Index out of range at the border
> `best[r - 1][c]` for `r = 0` reads outside the table. Test the index before the read.

> [!watch] Mixing row and column order
> The table has `h` rows and `w` columns, and the input may give `w` first. Write the sizes in the same order everywhere, and check on a non-square sample.

> [!watch] Taking the corner as the answer for the square
> If only the last cell is a rock, `side` in the corner is 0, although a large free square may lie at the top left. The cell knows only about squares that **end** there. Keep a running maximum over all cells and print that.

> [!watch] Writing the transition as `max` for the square
> The side of a square is limited by the weakest of the three neighbours, so the transition takes the smallest. A maximum would claim squares that contain rock.

> [!watch] Forgetting that the route must visit every cell it passes
> The floor has a single row: `1 −9 1`. The robot must cross the puddle, so the answer is −7. A solution that takes "the best values" and skips the −9 reports 2. The first problems of this topic allowed skipping, this one does not. Add each cell's own value in every step.

> [!watch] One row for the square table
> If you keep a single row, `side[c - 1]` is already new, and `side[c]` is still old. That is right for the neighbours on the left and above. But the diagonal value has just been overwritten. Save it in a variable before each write.

### Check yourself

**1. The state.** In the richest-route problem, what does `best[r][c]` mean, and is the value of cell `(r, c)` included in it?

<details class="answer">
<summary>Show answer</summary>

It is the largest sum of a route from the top-left cell to `(r, c)`, and yes, the cell's own value is included.

</details>

**2. Border.** What does the first row of the table look like for the values `3 -1 4`?

<details class="answer">
<summary>Show answer</summary>

`3, 2, 6`: each cell can only be entered from the left, so the table is the running sum.

</details>

**3. Hand run.** Fill the table for the grid `1 2` over `3 4`.

<details class="answer">
<summary>Show answer</summary>

Row 1: `1, 3`. Row 2: `1 + 3 = 4`, then `4 + max(3, 4) = 8`. The answer is 8, along `1, 3, 4`.

</details>

**4. The square.** What is the table `side` for the grid with rows `...` and `.#.`?

<details class="answer">
<summary>Show answer</summary>

Row 1: `1 1 1`. Row 2: `1 0 1`. The middle cell is rock. The right cell of row 2 has above 1, left 0 and above-left 1, so its side is `0 + 1 = 1`. The largest value is 1.

</details>

**5. Rolling.** How many values must be kept to compute the richest route on a `10^4 × 10^4` grid when the rows are given one by one?

<details class="answer">
<summary>Show answer</summary>

One row of `10^4` values: each cell reads its left neighbour in the same row and the cell above, which is the old value at the same position. The full table would hold `10^8` values, about 800 MB as `long long`.

</details>

**6. Spot the bug.** A student computes the square table with `side[r][c] = 1 + max(...)`. For which small grid does it give a wrong answer?

<details class="answer">
<summary>Show answer</summary>

The two rows `.#` and `..`. For the bottom-right cell the neighbours are above 0 (rock), left 1 and above-left 1, so the true side is `1 + min = 1`. With `max` the program claims `1 + 1 = 2`, a square that contains the rock.

</details>

### Variants and extensions

- **Counting routes.** Replace `max` by a sum, as in the counting section, and the table gives the number of routes. Blocked cells get the value 0.
- **A third direction.** If the robot can also move diagonally, add the third predecessor, `(r - 1, c - 1)`.
- **Skip at most one bad tile.** Add a coordinate to the state: `best[r][c][used]`, where `used` is 0 or 1. The Practice pack has such a problem.
- **Two robots.** Two routes at the same time need a state with both positions; the standard trick is to move them in step so that one extra coordinate is enough.
- **Largest rectangle.** The largest all-free rectangle needs a different tool (heights and a stack), but the table of the heights above each cell is a dynamic programming idea ([[DS-12]]).

### What to practise next

- Go on to [[DP-01.08]], where the state needs more than one number per position.
- Compute the richest route by hand on a 4×4 grid with some negative cells, then recover the route.
- Change E2 to print the top-left corner of one largest square, and decide what to store.

### Quick recap

- A grid problem uses a cell `(r, c)` as the state, and the transition looks at the cells from which a move can arrive.
- For moves right and down, the order of row-by-row filling puts both predecessors first.
- Borders have fewer predecessors; handle them with an index test, and never treat a missing cell as a 0 in a maximum.
- For squares, the state is a bottom-right corner, and the side is one more than the smallest of three neighbours.
- The answer is the corner cell for a route and the maximum over all cells for the largest square.
- A row of memory is enough when each cell reads only the row above and its left neighbour.

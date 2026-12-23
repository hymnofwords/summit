---
id: DS-16.04
title: "Bitsets for grid patterns"
level: L6
hard: true
prereqs: [DS-16.03]
cues: ["bitsets for grid patterns", "find a small pattern in a grid", "squares with black corners", "shift and AND on rows"]
---

> [!story] Looking for a crop mark
> An aerial photo is a grid of 2,000 by 2,000 pixels, each dark or light. A surveyor has a small stamp, say 3 by 3, with some cells required dark, some required light and some free. How many places does it fit?
>
> Testing each of 4·10^6 positions against 9 cells costs 3.6·10^7 checks, which is fine. With a 30 by 30 stamp it becomes 3.6·10^9, which is not.

A grid row is a row of yes-or-no values, so it is a bitset. The key move is **shifting**: it brings a cell that is `j` columns to the right into the same position as the starting column. Then one AND asks 64 positions the same question.

### The picture: sliding transparencies

> [!picture] Overlaying sheets on a light table
> Draw one grid row on a transparent strip, dark where the cell is black. To ask "is the cell `j` to the right black?" slide a copy `j` steps left and lay it over the first strip. Light passes only where every sheet allows it.
>
> | On the table | In the program |
> |---|---|
> | a strip | `bitset<WIDTH>` of one row |
> | sliding a strip `j` steps | `row >> j` |
> | stacking sheets | `&=` |
> | a spot where light still shows | a surviving start column |
> | a sheet for "must be light" | `~row >> j` |

**Where the picture breaks.** A real strip ends. A bitset also ends at `WIDTH`, but `~row` is dark beyond the grid's edge too. You must remove starts that fall past the edge yourself.

![Two rows, their AND, and that AND shifted by two reveal one square.](img/04.svg)

### The idea in plain words

For each top row, keep a row of candidates: every start column where the stamp could still fit. For each stamp cell, shift the matching grid row and AND it into the candidates. What survives are the fitting places.

### Counting the direction of the shift

In this lesson **bit** `c` **is column** `c`. Shifting right, `>>`, moves bit `c + j` to position `c`. So `(row >> j)[c]` asks about column `c + j`. That is the direction you need.

Note that a `std::bitset` built from a string would give bit 0 to the **last** character. The code fills bits one at a time to avoid that.

{{code: DS-16/grid.hpp region=rows}}

### A first worked example

The grid rows are `##.##.`, `#.##..` and `.#.###`. The stamp is two rows, `##` over `#.`. Only the first two grid rows matter for a stamp at the top.

> [!pause] Predict the first step
> Which start columns can the stamp's top-left cell `#` use?
>
> <details class="answer">
> <summary>Black cells of row 0</summary>
>
> Columns 0, 1, 3 and 4, from the first row `##.##.`. Column 5 cannot start a two-wide stamp at all.
>
> </details>

{{trace: DS-16/04.trace.md}}

Each stamp cell removes candidates, never adds. The stamp fits at top row 0 in two places.

### The precise version

The mask `starts` keeps only columns where a stamp of width `w` stays inside the grid: columns `0` to `C - w`.

{{code: DS-16/grid.hpp region=stamp}}

The code shifts `WIDTH` bits of ones right until only `C - w + 1` remain at the low end. `#` means "must be black", `.` means "must be white" and `?` is free.

### Why it works

> [!why] One sentence
> Bit `c` survives exactly when every stamp cell agrees with the grid at offset `c`.

**What is being proved.** After processing all stamp cells for one top row, `alive[c]` is 1 exactly when the stamp fits with its top-left corner at column `c`.

**Start.** `alive` holds every column with `c + w <= C`.

**Each cell.** For a `#` cell at offset `(i, j)`, bit `c` of `black[top + i] >> j` is 1 exactly when the cell at row `top + i`, column `c + j` is black. For a `.` cell, `~black` flips this. The AND keeps only the columns that agree. Because `c + j <= c + w - 1 <= C - 1`, the column is inside the grid for every surviving `c`.

**End.** A surviving bit passed every cell's test, so the stamp fits there. A failed test removes the bit forever. Count the bits.

### What it costs

The work is `O(R · h · w · C / 64)`. The dependence on the stamp width stays, but each cell costs `C / 64` words instead of `C` positions. The 30 by 30 case on a 2,000 by 2,000 grid costs about `2,000 · 900 · 32 = 5.8·10^7` word operations. The naive method costs 3.6·10^9.

For stamps that are mostly `?` you skip the free cells, so only the fixed cells cost anything.

### A check by hand

Look at the first trace again, at start column 3. The stamp's cells ask for black at row 0 columns 3 and 4, black at row 1 column 3, and white at row 1 column 4. Row 0 is `##.##.`, so columns 3 and 4 are black. Row 1 is `#.##..`, so column 3 is black and column 4 is white. All four agree, so bit 3 survives.

Now try column 1. Row 0 has black at column 1 but white at column 2, so the second cell kills it. That is what the second line of the trace shows: bit 1 disappears.

### Rows or columns

A word holds 64 cells of one row. If the grid is very wide, the words do the most work along the rows. If the grid is very tall and narrow, rotate the problem: treat columns as rows and swap the stamp. The counts do not change. The squares count stays the same too, because a square's sides are equal.

The same idea helps in the squares loop. There are `R²/2` row pairs, so make the short side the rows. A grid with 100 rows and 2,000 columns has about 5,000 pairs of rows. The other way round it has about 2·10^6.

### Testing against the slow count

The slow program checks each top-left corner cell by cell, and each square by its four corners. Use random grids with different densities. Dense grids make many matches, so overcounting shows. Sparse grids make few, so a missed row shows. Also test grids wider than 64 columns, so that shifts cross word boundaries.

### A second pattern: squares

> [!picture] Comparing two rows, then comparing the result with itself
> Take rows `a` and `b`, a distance `d = b - a` apart. A square with side `d` needs black corners at columns `c` and `c + d` in both rows.
>
> | On the table | In the program |
> |---|---|
> | columns black in both rows | `both = row[a] & row[b]` |
> | the same, shifted by `d` | `both >> d` |
> | a lit spot after stacking | a square with left column `c` |

**Where the picture breaks.** This finds squares whose sides are parallel to the grid. Tilted squares are not covered by a single shift.

{{code: DS-16/grid.hpp region=squares}}

The loop visits every pair of rows once and each pair costs `C / 64` words: `O(R² C / 64)`. For `R = C = 2,000` that is about `2·10^6` pairs times 32 words, `6·10^7`.

Compare with the rectangle count in [[BITS-03.04]], which counted every width. There you took `k(k-1)/2` from the count of common columns. A square fixes the width to the row distance, so the shift replaces that formula.

> [!pause] Why does the distance equal the row gap?
> <details class="answer">
> <summary>Equal sides</summary>
>
> A square's height is `b - a` and its width must equal its height.
>
> </details>

### A third example: the diagonal of a plus

A plus of arm 1 has five black cells: centre, up, down, left, right. For a centre row `r`, the answer is `popcount(mid & (mid >> 1) & (mid >> 2) & (up >> 1) & (down >> 1))`. Here `mid`, `up` and `down` are the three rows, and bit `c` names the left arm column. The same shifts would follow for any small shape.

### Example problem E1: the guard posts

> A grid has black cells. Count triples of black cells forming a right angle: a corner `(r, c)`, another at `(r, c + d)` and another at `(r + d, c)`, for some `d >= 1`.

**First attempt.** Try every corner and every `d`: about `R · C · min(R, C)` checks, 8·10^9 at 2,000.

**The observation.** Fix the two rows `a = r` and `b = r + d`. Column `c` is a corner when row `a` has black at `c` and `c + d`, and row `b` has black at `c`. So take `row[a] & row[b] & (row[a] >> d)` and count the ones.

**Cost.** About `2·10^6` row pairs times 32 words times a few operations. The task 5 reference uses exactly this.

### Choosing a width

`std::bitset` needs its width at compile time. Choose the maximum of the problem. A smaller grid wastes a little work, since operations always cover `WIDTH` bits. When the grid is wider than it is tall, you can swap rows and columns to make the words hold the longer side.

### Where the picture breaks

Shifts handle **translations** of a fixed shape. A rotated or scaled stamp needs its own loop. Patterns with many black and white cells and large size may need a hashing method instead, since the work grows with the stamp area.

### Mistakes and misconceptions

> [!watch] Building the bitset from a string
> A bitset from a string puts the last character at bit 0, so columns mirror. Filling the bits in the opposite order made a stamp that fits once report 0.

> [!watch] Shifting left
> `<<` asks about column `c - j`. On row `.##` with stamp `##` the fit is 1, but the left shift reported 0.

> [!watch] No mask for the right edge
> On `...` with stamp `..` there are 2 fits. Without the mask the program counted 2,047, because `~row` is all ones beyond the grid.

> [!watch] Allowing `d = 0`
> Including `a = b` counts "squares" of side 0. A 1 by 2 grid has none, but it reported 2.

> [!watch] Shifting by 1 instead of `b - a`
> The square with side 2 is missed. A 3 by 3 grid with black corners gives 0 instead of 1.

> [!watch] Stopping one row early
> `top + h < height` skips the last placement. A 2 by 1 grid lost its only fit.

> [!watch] Not resetting the candidates
> After the first starting row only column 3 is left. If `alive` is not filled with ones again for the next row, only column 3 can match there as well. The first count is right, all others are too small. Create it inside the loop.

### Check yourself

**1. Compute.** How many words hold a row of 2,048 cells?

<details class="answer">
<summary>Divide by 64</summary>

`2048 / 64 = 32` words.

</details>

**2. Predict.** If `row` has bits 2 and 5 set, which bits does `row >> 2` have?

<details class="answer">
<summary>Subtract two</summary>

Bits 0 and 3: everything moves down by 2.

</details>

**3. True or false.** `?` cells cost nothing.

<details class="answer">
<summary>No test</summary>

True for the word work: the loop applies no AND for such a cell, because every colour fits. A pattern with many `?` is faster than a full one.

</details>

**4. What changes if** you need tilted squares?

<details class="answer">
<summary>Not one shift</summary>

A single pair of rows is not enough. Use a different method, such as checking each pair of black cells against a set.

</details>

**5. Find the bug.** A solver ANDs `row[b] >> j` for the stamp's row 0.

<details class="answer">
<summary>Row offset</summary>

It must be `row[top + i]`. The pattern's row `i` lies on the grid row `top + i`. With the fixed row 0, all start rows are compared with the same part of the grid.

</details>

**6. Which technique?** A grid of 2,000 by 2,000, count squares with black corners.

<details class="answer">
<summary>Pairs of rows</summary>

For each pair AND the rows, then AND with the shift by the row gap.

</details>

**7. Explain it back.** Why does shifting test a whole row at once?

<details class="answer">
<summary>Alignment</summary>

After the shift, the cell for every start column sits at that column, so one AND compares them all.

</details>

**Change one thing.** Count places where the stamp has **at most one** wrong cell. Keep two rows of candidates: `ok` with no mistake and `one` with exactly one. For each cell with match row `m`, set `one = (one & m) | (ok & ~m)` and then `ok &= m`. The order matters. The program here does not include this variant, so test it against a naive count before using it.

### Book shelf for this lesson

[[book:GCP:128|GCP §8.1.2 (pp. 116–118)]] counts grid patterns with bitset rows. The stamp search and the shifted squares are this lesson's extension, checked against a cell-by-cell count.

---
id: ADH-08.07
title: "Grids"
level: L5
hard: false
prereqs: [ADH-08.06]
cues: ["cover the board with straight pieces", "one cell removed, tile the rest", "which cell can be the hole", "row products and column products"]
---

> [!story] The floor with one drain
> A square room of `n × n` tiles has a drain that must stay uncovered. You have long planks, each covering three tiles in a straight line. For which drain positions can the rest be covered exactly?
>
> On 8 × 8 there are 64 candidate positions. Trying to plank each one by hand takes all afternoon, and the answer turns out to be only four.

Grid problems combine the two halves of construction. A **colouring** shows most cells are impossible. A **pattern** builds the rest.

### The picture

> [!picture] Striped wallpaper in two directions
> Paint the floor in three colours in diagonal stripes. Any straight plank, horizontal or vertical, touches one stripe of each colour. So planks always use the colours equally. Then paint again with stripes leaning the other way.
>
> | On the wall | On the grid |
> |---|---|
> | stripes leaning one way | colour (row + column) mod 3 |
> | stripes leaning the other way | colour (row − column) mod 3 |
> | a plank covering one of each | every 1 × 3 piece |
> | the drain's two colours | a test on the hole |
> | both tests passing | the only candidates |
>
> **Where the picture breaks:** stripes can only reject a drain. A drain that passes still needs an actual floor plan.

### The idea in plain words

The planks cover each colour equally. So the colour with one extra cell must be the drain's colour. That must be true for both stripe directions. Together they pin the drain to row and column numbers with a fixed remainder mod 3.

### A tiny example by hand

For `n = 5` with rows and columns numbered from 0, only the centre `(2, 2)` passes both tests. Here is a tiling around it.

{{trace: ADH-08/07.trace.md}}

![An eight by eight board with four rectangles wrapped around one hole like a pinwheel.](img/07.svg)

*On 8 × 8 with the hole at (2, 2), the four rectangles are 2 × 3, 3 × 5, 5 × 6 and 6 × 2.*

### The precise version

**Theorem.** On an $n \times n$ board with one cell removed, straight trominoes tile the rest exactly when:

- $n = 3k + 1$ and the hole's row and column are both $\equiv 0 \pmod 3$; or
- $n = 3k + 2$ and both are $\equiv 2 \pmod 3$.

If $n$ is a multiple of 3, then $n^2 - 1$ is not, and no tiling exists. Smaller cases agree: $n = 2$ has no allowed cell, and $n = 1$ has the single cell, covered by zero pieces.

### Why it works

> [!why] Necessary: two colourings
> Each piece covers one cell of each colour. After removing the hole, the three colour counts must be equal. For both colourings this happens only for the cells listed. You can confirm the counts on 4 × 4: the first colouring alone allows six cells, and the second removes (1, 2) and (2, 1).

> [!why] Sufficient: the pinwheel
> Let the hole be at `(r, c)`. Cut the rest into four rectangles:
>
> | Rectangle | Rows | Columns |
> |---|---|---|
> | top left | 0 to r − 1 | 0 to c |
> | top right | 0 to r | c + 1 to n − 1 |
> | bottom right | r + 1 to n − 1 | c to n − 1 |
> | bottom left | r to n − 1 | 0 to c − 1 |
>
> For `n = 3k + 2` with `r, c ≡ 2`, the sides `c + 1`, `r + 1`, `n − c` and `n − r` are divisible by 3, one in each rectangle. For `3k + 1` with `r, c ≡ 0`, the sides `r`, `n − c − 1`, `n − r − 1` and `c` are. A rectangle with a side divisible by 3 fills with parallel planks. An empty rectangle needs nothing.

The pinwheel is worth remembering on its own. It cuts a square minus one cell into four rectangles for **any** hole.

### The proof, walked through the example

On 5 × 5 with the drain at (2, 2), the four rectangles are these.

| Rectangle | Rows | Columns | Size | Plank direction |
|---|---|---|---|---|
| top left | 0 to 1 | 0 to 2 | 2 × 3 | across |
| top right | 0 to 2 | 3 to 4 | 3 × 2 | down |
| bottom right | 3 to 4 | 2 to 4 | 2 × 3 | across |
| bottom left | 2 to 4 | 0 to 1 | 3 × 2 | down |

That is 6 + 6 + 6 + 6 = 24 cells, which with the drain makes 25. Compare the letters in the trace: A and B are the top left rectangle, C and D the top right, E and F the bottom right, G and H the bottom left.

When you check such a cut in your own problem, check two things. The areas must add up. No two rectangles may share a cell. Areas alone are not enough, since an overlap and a gap can cancel. A verifier that marks each covered cell and demands exactly one mark catches both, and it is ten lines.

### What it costs

The test is $O(1)$. Printing the pieces is $O(n^2)$, the size of the answer.

### The code

{{code: ADH-08/tromino.hpp region=rule}}

{{code: ADH-08/tromino.hpp region=build}}

The line `if (want == 1) want = 2` turns `(n − 1) mod 3` into the needed remainder: 0 stays 0, and 1 becomes 2.

### Example problem E1: a table of signs

> **Problem.** Fill an `n × m` table with +1 and −1 so that row `i` multiplies to `R[i]` and column `j` multiplies to `C[j]`. Print whether it can be done, and how many tables there are.

**Necessary.** Multiply all row products. You get the product of the whole table. Multiply all column products and you get the same. So the two must be equal.

**Sufficient and counted.** Choose every cell outside the last row and last column freely: `(n − 1)(m − 1)` choices of sign. Each other cell in the last column is now forced by its row. Each cell in the last row is forced by its column. The corner is forced by its row, and the product test makes its column agree. So there are exactly `2^((n−1)(m−1))` tables when the test passes.

{{code: ADH-08/products.hpp region=solve}}

Building takes $O(nm)$. For counting on large boards, take the power of two modulo the given prime.

This is **parity** with one bit per cell: −1 is a lit lamp, and a product of −1 means an odd number lit. The same "free block, forced border" idea solves many grid conditions.

### A checklist for grid constructions

- Try colourings mod 2, mod 3, by rows, by columns, by diagonals.
- Find the cells that are free and the cells that are forced.
- Build large boards from rectangles you already know how to fill.
- Handle width 1 and height 1 separately.
- Run a brute force on boards up to about 7 × 7.

### Discovering the answer before proving it

You would not guess the theorem cold. A brute force that always fills the first empty square settles sizes up to 8 quickly. It reports these allowed drains:

| n | Allowed positions | Count |
|---|---|---:|
| 4 | rows and columns in {0, 3} | 4 |
| 5 | (2, 2) | 1 |
| 7 | rows and columns in {0, 3, 6} | 9 |
| 8 | rows and columns in {2, 5} | 4 |

Now read the pattern: every allowed cell has row and column with the same remainder mod 3. The remainder is 0 for sizes 4 and 7, and 2 for sizes 5 and 8.

**Then explain it.** Take 5 × 5 and count the first colouring, `(row + column) mod 3`. The three colours cover 8, 9 and 8 cells. Eight planks cover 8 of each. So the drain must have colour 1. Nine cells have colour 1. The second colouring allows another set of nine. Only the centre lies in both.

This order, **experiment, conjecture, prove, build**, is worth more than the theorem itself.

### Why a colouring proof is safe to trust

A colouring argument never depends on how cleverly pieces are placed. It uses one fact about a single piece: it covers one cell of each colour. Add that fact over all pieces. If the totals disagree with the board, no arrangement can exist, however irregular. That is an invariant from [[ADH-08.01]], with "number of pieces placed" playing the role of the move.

### Worked example: a round trip through all squares

A robot moves between squares that share a side. Is there a closed tour that visits every square of an `n × m` board exactly once?

**Necessary.** Colour the board like a chessboard. Every step changes the colour, so a closed tour has equally many squares of both. On 5 × 5 there are 13 and 12. So it is impossible, and the same holds whenever both sides are odd. A board with a single row fails too, except in trivial cases.

**Sufficient.** Let the number of rows be even, and both sides at least 2. Keep the first column free as the way home. In the other columns run like a snake: right along row 1, left along row 2, and so on. With an even number of rows the last run ends next to the free column. Go up through it to the start.

For an **open** path between two given squares, the colours again give a condition. With both sides odd, start and end must both have the more frequent colour. With an even number of squares they must have different colours.

### Worked example: guards in a knight's pattern

A guard watches its own square and the four neighbours. How few guards watch a large board? Each watches at most 5 squares, so at least `n · m / 5` are needed.

Can one come close to that? Number the squares by `(x + 2y) mod 5` and put guards on all squares with the value 0. Look at the five squares of one cross: the centre has a value `v`, left and right have `v − 1` and `v + 1`, up and down `v − 2` and `v + 2`. Those are all five remainders, each **once**. So every inner square is watched by exactly one guard. Only at the border are additional guards needed.

The guards stand a knight's move apart. The search for such a pattern follows a rule: assign the remainder of `a · x + b · y`, and choose `a` and `b` so that a piece covers each remainder once.

### Where the picture breaks

With L-shaped pieces the diagonal stripes no longer balance, because a piece can touch two cells of one colour. A colouring is only an argument for the piece shapes it was designed for. Check the property against **every** orientation.

### Mistakes and misconceptions

> [!watch] Testing only the area
> On 4 × 4 the cell (1, 1) leaves 15 cells, a multiple of 3, but no tiling exists.

> [!watch] Using a single colouring
> On the 5 × 5 board one direction of stripes allows nine cells for the drain. You might answer 9. The other direction rules out most of them, and only (2, 2) passes both. Every necessary condition you find must be applied.

> [!watch] Generalising the remainder from one board
> For 5 × 5 the drain lies in row and column 2. It is tempting to demand remainder 2 always. On 4 × 4 the possible places are the four corners, with remainder 0. Compute it for each `n mod 3`: which colour has one cell more?

> [!watch] Shifting a rectangle boundary by one
> Giving the top left rectangle columns 0 to c − 1 leaves column c uncovered above the hole.

> [!watch] Laying the planks along the wrong side
> In a rectangle of 2 × 3 a plank of length 3 fits only along the side of length 3. If your program always lays them along the rows, a 3 × 2 rectangle gets planks that stick out. Choose the direction by which side is divisible by 3.

> [!watch] Forgetting the product test
> Take a 1 × 1 table with row product 1 and column product -1. The single cell would have to be both. In general, the product of all row values and that of all column values are both the product of the complete table. If they differ, the answer is 0.

> [!watch] Counting all cells as free
> In an `n × m` sign table, the last cell of each row is fixed by the row product, and the last row by the column products. Only `(n-1)(m-1)` cells are free. For 3 × 4 that gives `2^6 = 64`, not `2^12`.

### Check yourself

**1. How many** drain positions work on 7 × 7?

<details class="answer">
<summary>7 = 3 × 2 + 1</summary>

Nine: rows and columns must both be in {0, 3, 6}.

</details>

**2. Why** can no tiling of 9 × 9 with one hole exist?

<details class="answer">
<summary>Count the cells</summary>

80 cells remain, and each plank covers 3. But 80 is not a multiple of 3.

</details>

**3. Count** sign tables for 3 × 4 when the test passes.

<details class="answer">
<summary>The free block</summary>

64. The block of 2 × 3 cells outside the last row and column is free, and `2^6 = 64`.

</details>

**4. Explain** why a straight piece meets three colours.

<details class="answer">
<summary>Follow the sum</summary>

Along it, row plus column goes up by one at each cell.

</details>

**5. True or false:** passing both colour tests always means a tiling exists.

<details class="answer">
<summary>For which shape of board?</summary>

True for the square board here, because the pinwheel builds one. In general a colouring proves nothing positive.

</details>

**6. What happens** to the pinwheel when the hole is in a corner?

<details class="answer">
<summary>Some rectangles vanish</summary>

Two have zero width or height. The other two fill everything.

</details>

### Change one thing

Make the board `n × m` with both sides at least 3. Which part of the proof still works? The colouring tests need redoing, but the pinwheel cut is unchanged.

**Book shelf.** [[book:ENG:39|Engel, chapter 2]] is devoted to colouring, including straight pieces and bricks in boxes. [[ADH-06.02]] did the two-colour domino case.

> [!pause] Before moving on
> Colour to rule out, cut to build. Next, you will describe **all** valid answers before choosing one.

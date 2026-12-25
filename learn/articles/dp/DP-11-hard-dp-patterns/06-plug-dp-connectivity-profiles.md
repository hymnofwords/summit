---
id: DP-11.06
title: "Plug DP (connectivity profiles)"
level: L8
hard: true
prereqs: [DP-11.05]
cues: ["plug DP", "broken profile", "connectivity profile", "domino tiling count", "Hamiltonian cycle on grid", "minimal representation"]
---

> [!story] The garden path
> A gardener wants one closed path that passes through every square of a small garden exactly once, and asks how many such paths exist. Walking every possible route explodes after a few dozen squares.
>
> The gardener instead fills the garden one square at a time and remembers only the loose ends sticking out of the finished part, and which of them belong to the same piece of path.

**Broken profile** DP processes a grid cell by cell, remembering only the boundary. **Plug DP** adds which boundary pieces are already connected.

### Part 1: broken profile for dominoes

Count the ways to cover the free cells of a grid with dominoes.

### The picture: a ragged edge

> [!picture] A ragged edge
> The finished part and the unfinished part are separated by a ragged edge one cell at a time.
>
> | In the picture | In the program |
> |---|---|
> | the ragged edge | the next `w` cells |
> | a bit | already covered from above or the left |
> | placing vertical | mark the cell below |
> | placing horizontal | mark the cell to the right |
> | a hole | a blocked cell |

![Only the cells on the boundary between done and not done matter.](img/tiling.svg)

### The idea in plain words (broken profile)

Visit cells in row order. Bit `c` says whether the next cell in column `c` is already covered. At a free uncovered cell, choose vertical or horizontal; at a covered one, clear the bit.

### A tiny example by hand (broken profile)

A 2×3 board.

> [!pause] Predict before the table: broken profile
> How many tilings?

<details class="answer">
<summary>Then check</summary>

3: all upright, or one upright domino at the left or at the right end.

</details>

{{trace: DP-11/tiling.trace.md}}

The final mask 000 counts them all.

Start at the first cell. The domino on it stands upright and reaches into the next row, which marks column 0: `001`. Or it lies flat and covers the neighbour, which marks column 1: `010`. There is no third choice.

At every later cell you do the same, unless a domino already covers it. Then you only remove the mark. At the end the mask must be `000`, because no domino may stick out of the board. Three ways arrive there.

### The precise version (broken profile)

After processing cell `(r, c)`, bit `c` refers to cell `(r+1, c)`; bits to the right still refer to row `r`. Blocked cells must not be covered. The answer is the count for mask 0 after the last cell.

{{code: DP-11/tiling.teach.cpp region=solve}}

Rules to remember:

1. **One bit per column.**
2. **Never cover a blocked cell.**
3. **Do not place vertical at the last row.**
4. **Use a fresh array per cell.**

### Why it works (broken profile)

**In one breath.** Everything behind the edge is finished, so only the pieces sticking across it can affect the future.

**In more detail.** A tiling is built by giving each cell, in order, the domino that starts there if it is not already covered. This choice is unique for each tiling, so each tiling corresponds to exactly one sequence of choices. The future depends only on which cells ahead are covered, which is the mask.

**Check on the tiny example.** Mask 000 ends with 3, the three tilings of 2×3. ✓

### What it costs (broken profile)

`O(h w 2^w)` time and `O(2^w)` memory.

For a 10 × 10 board that is `100 · 1024`, about 100,000 steps. Turn the board so that `w` is the shorter side, since only `w` stands in the exponent. A 4 × 1000 board is easy one way round and impossible the other way.

### Example problem E1: paving

> **Problem.** Count domino tilings of the free cells.
>
> Limits: `w ≤ 12` in contests; sides up to 4 in the tests.
>
> Example: an odd number of free cells gives 0.

**Plan.** Cell by cell mask DP.

**Testing.** Compared with backtracking.

**Contest version.**

{{code: DP-11/tiling.contest.cpp region=snippet}}

### Huge lengths

When `h` is `10^18` and `w` is small, the row transition is a matrix on masks; raise it to the power `h`.

### Other pieces

Trominoes need two bits of look-ahead per column or a second row. The idea, finishing cells in order and remembering what sticks out, is unchanged.

### Swap sides

Always make the width the smaller side.

### Part 2: plug DP for loops

Count single closed loops visiting every free cell exactly once.

### The picture: loose ends with name tags

> [!picture] Loose ends with name tags
> Each path sticking out has two loose ends wearing the same tag.
>
> | In the picture | In the program |
> |---|---|
> | a loose end | a plug |
> | name tag | a label |
> | a new corner | opening a piece |
> | tying two ends | joining labels |
> | tying a piece to itself | closing the loop |

![Plugs carry labels so that a loop is closed only once.](img/plug.svg)

### The idea in plain words (plug DP)

At each cell there are two incoming plugs, from the left and from above. A visited cell needs exactly two used sides, so the number of incoming plugs decides the choices.

### A tiny example by hand (plug DP)

A 2×2 board.

> [!pause] Predict before the table: plug DP
> How many loops?

<details class="answer">
<summary>Then check</summary>

1: a 2 × 2 or 2 × 3 board allows a single loop, all around.

</details>

{{trace: DP-11/plug.trace.md}}

The single loop opens at the first cell and closes at the last.

Follow the loop cell by cell. At the first cell nothing lies above or to the left, so the loop can only leave to the right and downwards. That opens two plugs. At the second cell the plug from the left must turn down, because the board ends there. The lower row now receives two plugs from above. The two cells there join them, and the loop is closed.

No cell had a choice, so there is one loop. On larger boards the choices begin, and the profile keeps track of which plugs belong together.

### The precise version (plug DP)

With no incoming plug, open a piece going down and right with a new label. With one, continue it down or right. With two different labels, join them and rename. With two equal labels, closing is allowed only at the last free cell with no other plug left. Rename labels canonically after each step so equal states merge.

{{code: DP-11/plug.teach.cpp region=solve}}

Rules to remember:

1. **Every free cell gets degree 2.**
2. **Close only at the last free cell.**
3. **Canonicalise labels.**
4. **Shift the profile between rows.**

### Why it works (plug DP)

**In one breath.** The finished region is a set of path pieces whose ends cross the boundary, so their pairing is all that affects the future.

**In more detail.** Each cell of a loop uses two of its four sides. Processing cells in order, the left and upper sides are decided already, so the number of plugs coming in forces how many go out. Closing a piece to itself creates a finished loop; if any cell or plug remains, the final answer would have two loops or an unvisited cell, so it is allowed only at the end. Two states with the same pattern up to renaming have identical completions.

**Check on the tiny example.** The 2×2 loop passes states 110, 110, 011 and closes. ✓

### What it costs (plug DP)

About `h w S` map operations, where `S` is the number of reachable profiles; comfortable for width 10.

### Example problem E2: garden loop

> **Problem.** Count loops through all free cells.
>
> Limits: `w ≤ 12` in contests; sides up to 4 in the tests.
>
> Example: a 1×2 board has no loop.

**Plan.** Plug DP with a map of profiles.

**Testing.** Compared with depth first search over all walks.

**Contest version.**

{{code: DP-11/plug.contest.cpp region=snippet}}

### Speed

Encode each profile as base-4 digits, or as bracket notation in two bits per slot, and use a hash table. Pre-merge identical states as they are inserted.

### Variants

Allowing several loops removes the labels: only plug bits remain. Requiring one path between two corners adds "free end" plugs that may not be joined.

### Why hard

The difficulty is the case analysis, not the DP. Write the four cases separately and test against brute force on every small board with random holes.

### Putting it together

Both parts sweep the grid in the same order; they differ in what the boundary must remember. For tiling, one bit per column says whether that cell is already filled. For loops, each boundary position has a plug or not, and the plugs carry labels that record which two belong to the same path.

Always process cell by cell and not row by row. A row transition enumerates all ways to fill a whole row at once; a cell transition has at most two or three choices, and there are only `h·w` of them.

### State counts

With `w = 10`, tiling has at most 1024 states. Loop states are bounded by matched bracket strings with blanks, a few thousand. That is why these problems give widths of about ten to twelve and lengths of hundreds.

### Worked example: the first row of a tiling

Board with two rows and three columns, start mask 000. At cell (0,0) we may place a vertical domino, which marks column 0 as covered for the next row, or a horizontal one, which marks column 1. At cell (0,1) with mask 001, the bit for column 0 refers to row one and stays; column 1 is free, so we again choose between vertical, giving 011, and horizontal, giving 101. With mask 010 the cell is already covered, so the bit is cleared to 000. At cell (0,2) the three masks lead to 001, 100 and 111. The second row then has no vertical option and finishes with three tilings in mask 000.

### Worked example: reading a loop profile

On the 2×2 board the first cell has no incoming plug, so it opens a piece with a plug going down and one going right, both labelled 1. The next cell receives it from the left and may only go down. After the row ends the profile is shifted: a blank slot enters on the left, for the left side of the next row. In the second row the first cell receives a plug from above and sends it right; the last cell receives one from the left and one from above with the same label, closes the piece, and, being the last free cell with nothing else open, adds one to the answer.

### Debugging advice

Print the map after every cell on a 3×4 board and compare with drawings. Almost every mistake is visible at the first cell where the number of states differs from what you can draw: a plug allowed into a wall, a label not renamed, or a row shift forgotten.

### Worked example: how many profiles are there?

A profile for loops is a row of `w + 1` slots, each empty or with an end of a piece of path. The ends belong together in pairs that never cross, so they are correct brackets with blanks between them. For three slots there are four: `. . .`, `( ) .`, `( . )`, `. ( )`.

These counts are the Motzkin numbers. For width 4 (five slots) there are 21, for width 10 there are 5,798, and for width 12 there are 41,835. Compare that with all patterns of three signs: `3^13` is about 1.6 million. So a hash table of reachable profiles is not a luxury here. It makes the difference of a factor of nearly 40, and it needs no thought about which patterns are valid.

### Where the picture breaks

> [!picture] Where the two pictures stop
> The boundary must be narrow.
>
> | The picture says | What to remember |
> |---|---|
> | a ragged edge one row wide | both sides large make it infeasible |
> | tags are unlimited | renaming keeps the number small |
> | paths never cross | only on planar grids |
> | any order of cells | row order keeps the boundary short |

### Mistakes and misconceptions

> [!watch] Forgetting the shift at the end of a row
> After the last column, the vertical edge of the boundary moves from the right side to the left side. Without shifting the mask by one place, the plug of column 0 is read as column 1, and pieces continue in the wrong column. Shift all states once per row.

> [!watch] Closing a loop too early
> On a 4 by 4 board, two separate rings can cover all cells. If a piece may close whenever its two ends meet, such pairs are counted as solutions. Allow closing only in the last free cell.

> [!watch] Leaving labels as they are
> The connection patterns `1 1 2 2` and `3 3 1 1` say the same thing: first two together, last two together. As different keys they split the count and multiply the number of states. Rename from left to right: the first label becomes 1, the next new one 2.

> [!watch] Letting a plug point into a wall
> If the cell to the right is blocked and you still open a plug to the right, that end can never continue. Depending on the code, the state dies silently or the loop runs through the wall. Before opening, check that the neighbour exists and is free.

> [!watch] A plug at the end of the row
> In the last column a plug to the right leaves the board. In the shifted mask it reappears at the left of the next row, and a path jumps across the board. Accept only states with an empty side plug when the row ends.

> [!watch] One bit where two cells matter
> A piece that is three cells tall also covers the row after next. One bit per column says only "covered" or "free" for the next cell. You need the number of cells still covered, 0, 1 or 2, so three values per column.

> [!watch] Using the long side as the width
> A board of 10 by 100 has `2^10` masks per cell if the width is 10, and `2^100` if it is 100. The count is the same when you turn the board. Swap the sides at the start so that the width is the smaller one.

### Check yourself

**1. Predict.** Tilings of 2×2.

<details class="answer">
<summary>Two ways</summary>

2: both upright, or both flat.

</details>

**2. True or false.** A 3×3 board has a loop through all cells.

<details class="answer">
<summary>Colour</summary>

False. Colour the cells like a chessboard: a loop alternates colours, so it needs an even number of cells, and 9 is odd.

</details>

**3. Find the bug.** Joining without renaming the other end.

<details class="answer">
<summary>Labels</summary>

The other end still carries its old label. It then looks like an end without a partner, and the loop can never close correctly.

</details>

**4. What changes if....** several loops are allowed?

<details class="answer">
<summary>Labels</summary>

Then you need not know which ends belong together. One bit per column, "plug or no plug", is enough.

</details>

**5. Compute by hand.** Tilings of 2×4.

<details class="answer">
<summary>Fibonacci</summary>

5. The counts for the lengths 1, 2, 3, 4 are 1, 2, 3, 5: each is the sum of the two before.

</details>

**6. Explain it back.** Why cell by cell?

<details class="answer">
<summary>Few choices</summary>

A cell has only two or three possible moves. Filling a whole row at once means trying all combinations of a row for each mask, which is many more.

</details>

**7. Cost.** w = 10 tiling, h = 100?

<details class="answer">
<summary>Product</summary>

About a million: 1,000 cells with `2^10 = 1024` masks each.

</details>

### Change one thing

Count paths from the top left to the bottom left that visit every cell. Predict. Add an extra row of forced plugs or two special cells with degree 1.

### Variants and extensions

- **Very long grids.** For a fixed small width, the change from one column to the next is a matrix. Take its power ([[DP-10.09]]).
- **Brackets.** For one closed loop, each crossing point is `(`, `)` or empty. The brackets tell which ends belong together, so no closed loop forms too early.
- **Paths instead of loops.** Allow at most two loose ends. A third symbol marks a plug that leads to a loose end.
- **Other graphs.** The same idea works on every graph that can be cut into thin layers. The number of open vertices replaces the width ([[RARE-20.01]]).

### What to practise next

- Trace 2×3 by hand.
- Count loops on 4×4 (there are 6).
- Return to the catalog of DP topics.

### Quick recap

- Finish cells in order.
- Remember the boundary.
- Labels record connections.
- Close only at the end.

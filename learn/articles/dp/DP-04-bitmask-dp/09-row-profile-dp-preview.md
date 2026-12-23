---
id: DP-04.09
title: "Row-profile DP (preview)"
level: L5
hard: false
prereqs: [DP-04.01]
cues: ["broken profile", "domino tiling count", "grid with small width", "fill a board with 1x2 tiles", "DP cell by cell with a mask of the frontier", "plug DP preview", "width up to 12 height large"]
---

> [!story] Tiling the bathroom
> A floor of 2 by 3 squares is to be covered with 1 by 2 tiles, leaving no gap. There are 3 ways. A 4 by 4 floor has 36. A 10 by 1000 floor has a number with hundreds of digits.
>
> Laying tiles by trial and error explodes. Laying them **square by square**, and remembering only which squares ahead are already covered, does not.

When one side of a grid is small, the frontier between the finished part and the unfinished part is small too. A bit per frontier square records whether it is already covered. This is **row-profile** or **broken-profile** DP.

### The picture: a painter with a short memory

> [!picture] Only the boundary matters
> A tiler works through the floor in reading order. Everything behind is done and never looked at again. Just ahead, a few squares may already be covered by tiles sticking out from earlier choices.
>
> | On the floor | In the program |
> |---|---|
> | the next square to handle | position `(r, c)` |
> | squares ahead already covered | bits of `mask` |
> | lay a tile downwards | set bit `c` for the row below |
> | lay a tile to the right | set bit `c + 1` |
> | ways to reach this boundary | `dp[mask]` |

![A floor filled in reading order; the dashed cells on the boundary have one bit each.](img/profile.svg)

### The idea in plain words

**At each square there are only a few moves.** If it is already covered, or blocked, move on. Otherwise cover it with a tile going down or a tile going right. Each move changes a few bits of the mask. Sum the ways over all masks, square after square.

Bit `c` means: the next time column `c` is visited, that square is already taken.

### A tiny example by hand

A 2 by 3 floor.

> [!pause] Before the table: predict
> After deciding the first square, how many states exist, and what are they?

{{trace: DP-04/tiles.trace.md}}

The first square gets either a downward tile, mask `001`, or a tile to the right, mask `010`. At the end only mask `000` is valid: nothing sticks out below the floor. It counts `3` tilings.

### The precise version

For each square `(r, c)` in reading order, build a new table from the old one. For each `mask` with a non-zero count:

1. If bit `c` is set, the square is covered: clear the bit.
2. Else if the square is blocked: keep the mask.
3. Else try both: a downward tile, if the square below exists and is free, sets bit `c`; a rightward tile, if the square to the right exists, is free and is not covered, sets bit `c + 1`.

The answer is `dp[0]` after the last square.

{{code: DP-04/tiles.teach.cpp region=solve}}

Rules to remember:

1. **Make the width the smaller side.** Transpose the grid if needed.
2. **A blocked square must never have its bit set.** The downward move checks the square below.
3. **Start a new row with no special step:** the mask carries over unchanged.
4. **Use two tables and swap them.**

### Why it works

**In one breath.** Each tiling is built by exactly one sequence of moves, and the future depends only on which squares ahead are taken.

**Proof.** In a tiling, look at the first uncovered square in reading order. Its tile must go right or down, because squares above and to the left are already covered. So the sequence of choices is determined by the tiling, and every sequence of legal choices yields a tiling. When square `(r, c)` is reached, squares covered ahead are exactly: in row `r` from column `c`, and in row `r + 1` before column `c`. That is `w` squares, one per column, which is why `w` bits suffice.

**Check on the tiny example.** The three tilings of `2 x 3` are: three upright; one upright then two flat; two flat then one upright. ✓

### What it costs

`h * w` squares, `2^w` masks each, constant work: `O(h w 2^w)`.

| board | steps |
|:---|:---:|
| `10 x 1000` | about 10 million |
| `12 x 100` | about 5 million |
| `20 x 20` | about 420 million |

The alternative of a row-to-row table enumerates pairs of masks and costs `O(h * 3^w)` or worse.

### Example problem E1: the bathroom floor

> **Problem.** A grid of free squares `.` and blocked squares `#`. Count the ways to cover every free square with 1 by 2 tiles, modulo `10^9 + 7`.
>
> Limits: `1 ≤ h ≤ 100`, `1 ≤ w ≤ 12`.

**Plan.** The square-by-square DP.

**Testing.** The program was compared with a backtracking search on random boards up to 5 by 5, with blocked squares.

**Contest version.**

{{code: DP-04/tiles.contest.cpp region=snippet}}

**The shape.** Four cases: blocked, already covered, down, right.

### Row by row instead

Another way treats a whole row as one step. The state is the set of columns covered from above. For each such state, a small recursion fills the rest of the row and produces the set passed to the next row. It is easier to picture and costs more per row. Square by square does the same work in smaller bites.

### Following one tiling through the mask

Take the 2 by 3 floor, with one upright tile followed by two flat ones. Bits are written column 2, 1, 0.

| square | move | mask after |
|:---:|:---|:---:|
| (0, 0) | stand a tile down | 001 |
| (0, 1) | lay a tile right | 101 |
| (0, 2) | already covered | 001 |
| (1, 0) | already covered | 000 |
| (1, 1) | lay a tile right | 100 |
| (1, 2) | already covered | 000 |

The mask ends at zero, so nothing hangs over the edge. Each of the three tilings is one such path through the table.

### Example problem E2: a long corridor

> **Problem.** Count domino tilings of a floor of height 2 and width `n`.

Here the narrow side is 2, so the sweep goes column by column. The counts run 1, 2, 3, 5, 8: the Fibonacci numbers. A tiling of width `n` ends with one upright tile, leaving width `n - 1`, or two flat ones, leaving width `n - 2`.

The mask DP agrees without being told this. For a height of 3 it finds its own recurrence, which is much harder to guess by hand.

### Choosing the direction

Sweep so that the frontier has the **shorter** length. For `3 x 100`, take rows of width 3 and 100 of them. Swapping the grid is a few lines:

```text
if width > height:
    build the transposed grid
```

A domino tiling count does not change under transposing, since flat and upright tiles swap roles.

### What else fits in the frontier

The method works whenever a decision at a square touches only squares within one row ahead.

| task | bits per column | note |
|:---|:---:|:---|
| dominoes | 1 | covered or not |
| no two chosen squares adjacent | 1 | chosen or not |
| straight tiles of length 3 | 2 | how many rows still covered |
| three colours, neighbours differ | a digit in base 3 | colour of the frontier |

The last two show the general rule: the state is whatever the unfinished part needs to know about the finished part, column by column. Nothing more.

### Worked example: no two neighbours

How many ways are there to mark some squares of a `3 x 3` board so that no two marked squares share a side? Here the state is the pattern of the last row. Inside a row, no two neighbours may be marked. For width 3 that leaves five patterns: `000, 001, 010, 100, 101`.

A pattern may follow another one if they have no common bit.

| rows done | `000` | `001` | `010` | `100` | `101` | total |
|:---:|:---:|:---:|:---:|:---:|:---:|:---:|
| 1 | 1 | 1 | 1 | 1 | 1 | 5 |
| 2 | 5 | 3 | 4 | 3 | 2 | 17 |
| 3 | 17 | 12 | 13 | 12 | 9 | 63 |

Take `010` in row 2: allowed before it are `000, 001, 100, 101`, each with count 1, so 4. ✓ The answer is 63.

**How many patterns are there?** For width `w` it is a Fibonacci number: 5 for width 3, 377 for width 12. So row by row costs up to `377²`, about 142,000 pairs per row, and that is fine for 100 rows. For width 20 there are 17,711 patterns. Then the pairs are too many, and square by square is better: each square has only two choices, whatever the width.

### Worked example: a floor of width three

Domino tilings of a floor with 3 columns and `n` rows: for odd `n` there are none, since the number of squares is odd. For `n = 2, 4, 6, 8` the DP gives `3, 11, 41, 153`.

Such a row can be continued without the DP: each term is four times the one before minus the one before that. `4 · 11 - 3 = 41` ✓, `4 · 41 - 11 = 153` ✓. Why must there be such a rule? The step from row to row is always the same, linear, and has only finitely many states. So it is a matrix, and every sequence from a fixed matrix satisfies a linear recurrence ([[ALG-01.02]]).

That gives a practical plan for "width 4, length `10^18`": run the profile DP for the first 30 or so terms, find the recurrence with Berlekamp–Massey ([[ALG-05.04]]), and jump from there. You need not write down a single matrix.

### A test you should know by heart

The number of domino tilings of an ordinary `8 x 8` chessboard is **12,988,816**. If your program prints that, the transitions are right. Two more quick ones: `2 x 2` gives 2, `4 x 4` gives 36.

**Where to go next.** If the pieces are larger, or if the marked squares must hang together, the frontier has to remember more than one bit per column. That is the subject of [[DP-11.06]]. Everything you have learned here about the order of the squares and the change of the mask stays valid there.

### Where the picture breaks

> [!picture] Where the short memory is not enough
> A single bit per column records only "taken or not".
>
> | The picture says | What to remember |
> |---|---|
> | tiles cover two squares | longer tiles need more than one bit per column |
> | counting tilings | counting single loops through a grid must record how frontier ends connect, called plug DP |
> | narrow grids | two large sides leave no small frontier |
> | each square has two moves | other shapes, such as L pieces, have several |

### Mistakes and misconceptions

> [!watch] Laying a flat tile over a taken square
> A tile to the right also uses column `c + 1`. If a tile from above already reaches into that square, bit `c + 1` is set. Without the test, two tiles overlap, and the count is too large. Also check that `c + 1` is still on the floor.

> [!watch] Ignoring a pillar below
> If the square under you is `#`, an upright tile would lie on the pillar. The state is passed on with a set bit, and the tiling is counted, although it cannot exist. Before going down, check that the next row exists and that its square is free.

> [!watch] Passing on a taken square that is blocked
> A set bit at a `#` says "a tile sticks out into the pillar". That can never become a legal tiling. If you treat it like any covered square and only clear the bit, wrong tilings survive. Drop the state.

> [!watch] Taking the long side as the width
> For a floor of 100 by 12 the mask must have 12 bits, 4,096 states. With the other side it has 100 bits. Turning the floor does not change the number of tilings. Swap the sides at the start, together with the map of pillars.

> [!watch] Expecting tilings of odd area
> A `3 x 3` floor has 9 squares, and each tile covers 2. After four tiles one square is left, so the answer 0 is right. Some people look for a bug here. Walls count too: only the free squares matter. The program needs no special case, but the test saves you time.

> [!watch] Placing an upright tile in the last row
> Nothing forbids it inside the loop, and the mask then sticks out below the floor. If you add up **all** masks at the end, these are counted as tilings. For the 2 by 3 floor that gives more than 3. Only the entry for the empty mask counts.

> [!watch] Counts that outgrow their type
> An 8 by 8 floor already has 12,988,816 tilings, and a 12 by 12 floor about 5·10^16. A little larger, and 64 bits are not enough. If the statement gives a modulus, take it after every addition.

### Check yourself

**1. Predict.** Tilings of a `2 x 2` floor?

<details class="answer">
<summary>Draw them</summary>

`2`: both tiles upright or both flat.

</details>

**2. True or false.** A `3 x 3` floor has no tiling.

<details class="answer">
<summary>Count squares</summary>

True. Each tile covers two squares, and nine is odd.

</details>

**3. Find the bug.** The mask is reset to 0 at the start of each row.

<details class="answer">
<summary>What sticks out?</summary>

The bits tell which squares of the new row are already covered from above. Clearing them lets a second tile be laid there.

</details>

**4. What changes if...** squares may also be left uncovered?

<details class="answer">
<summary>A third move</summary>

Add a third move, "leave it empty": go on with the same mask and set no bit.

</details>

**5. Compute by hand.** `2 x 4` floor.

<details class="answer">
<summary>Fibonacci</summary>

`5`. A `2 x n` floor follows the Fibonacci numbers.

</details>

**6. Explain it back.** Why do `w` bits suffice in the middle of a row?

<details class="answer">
<summary>Which squares can be covered ahead?</summary>

One per column: the rest of this row, or the start of the next.

</details>

### Change one thing

Ask for the **fewest** single squares needed when 1 by 2 tiles and 1 by 1 squares are both allowed, on a board with blocked cells. Predict the change. Replace sums with minimums and add the single-square move with cost 1.

### Variants and extensions

- **Independent sets on a grid** use the previous row as the state.
- **Placing kings without attack** needs `w + 1` bits.
- **Plug DP** tracks connectivity for loops and paths.
- **Transfer matrices** raise the row step to a high power for huge `h`.

### What to practise next

- Trace the `2 x 3` floor without looking.
- Allow 1 by 3 tiles with two bits per column.
- Then try the practice pack.

### Quick recap

- Go square by square; the mask is the frontier.
- Four cases per square.
- `O(h w 2^w)` with `w` the short side.
- Only `dp[0]` at the end is valid.

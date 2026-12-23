---
id: DP-10.03
title: "Broken-profile DP (counting tilings)"
level: L7
hard: false
prereqs: [DP-10.02]
cues: ["broken profile DP", "count domino tilings", "bitmask over a column", "cell by cell transitions", "small height grid"]
---

> [!story] The tiler with a paper strip
> A tiler covers a floor with tiles of 2 by 1, row by row, always at the first free place. He does not need to remember the entire floor. Behind him everything is finished, before him all is empty. Only at the border do some tiles stick out. If he notes on a strip of paper which places are already covered, he can stop at any time, and somebody else can go on.
>
> This strip is the **profile**. There are only `2^h` different strips. So one can count, for each strip, in how many ways it can arise. It is a DP over the border between done and not done.

### The picture: a border that moves cell by cell

> [!picture] The strip of paper
> The border has the shape of a step: in the present column, the upper cells are done, the lower ones are not.
>
> | At work | In the program |
> |---|---|
> | the paper strip | `mask` with `h` bits |
> | "this place is already covered" | bit `r` is 1 |
> | moving on by one cell | the loop over `r` |
> | laying a tile across, into the next column | setting the bit `r` |
> | laying a tile upright | setting the bit `r + 1` |
> | the floor is finished, nothing sticks out | `dp[0]` at the end |

![One cell at a time, one bit per row.](img/profile.svg)

### The idea in plain words

Go through all cells in a fixed order. For each cell, only a small decision is due: is it already covered? If not, does a tile lie across or upright here? Whatever these decisions need to know is on the strip.

### A tiny example by hand

2 rows, 3 columns, 6 cells:

{{trace: DP-10/profile.trace.md}}

After three columns, only the state "nothing sticks out" counts: 3 ways.

> [!pause] Predict first
> How many ways are there for 2 rows and 4 columns?
>
> <details class="answer">
> <summary>Answer</summary>
>
> 5. The numbers are 1, 2, 3, 5, 8, …: the last column is either one upright tile or two that lie across.
>
> </details>

### The precise version

Before the cell `(r, c)` is treated, the bit `i` of `mask` means:

- for `i ≥ r`: the cell `(i, c)` is already covered,
- for `i < r`: the cell `(i, c + 1)` is already covered.

For the cell `(r, c)`:

1. It is covered or a wall: clear the bit. (A covered wall is impossible.)
2. It is free: lay a tile across, if the cell on the right exists and is no wall: **set** the bit `r`. Or lay it upright, if the cell below is free: set the bit `r + 1`, and leave the bit `r` at 0.

{{code: DP-10/profile.teach.cpp region=solve}}

### Why it works

**Each covering is built in exactly one way.** The first uncovered cell in the order must be covered by a tile that starts there. It cannot be covered from before. So each covering corresponds to exactly one sequence of decisions.

**The strip is enough.** A tile reaches at most into the next column or the next row. So the future depends only on which cells at the border are covered. Two histories with the same strip have the same continuations, and their numbers may be added.

**Why cell by cell?** Going column by column, one would have to find all successors of a mask at once: up to `2^h` for each of `2^h` masks. With single cells there are at most two.

**In one breath.** Behind the border all is done, before it all is empty, and the border fits into `h` bits.

**Check on the tiny example.** Three upright tiles, one upright on the left and two across, or the reverse: 3 ✓.

### What it costs

`O(h·w·2^h)` time and `O(2^h)` memory. In a local run, 16 by 16 cells took about 0.01 seconds. Turn the board so that `h` is the **smaller** side.

### Example problem E1: coverings with walls

> **Problem.** In how many ways can the free cells of a board be covered with dominoes? Modulo `10^9 + 7`.
>
> Limits in the local tests: `h ≤ 4`, `w ≤ 5`.
>
> Example: a board made only of walls has exactly one covering.

**From first reading to a plan.** A board with one short side (at most 15 to 20) and pieces that reach only to neighbours.

**Testing.** Backtracking that lays the first free cell in both ways.

{{code: DP-10/profile.contest.cpp region=snippet}}

### The first column step by step

A board with 2 rows and at least 2 columns. The strip is written as (upper bit, lower bit).

| after the cell | (0,0) | (1,0) | (0,1) | (1,1) |
|---|:---:|:---:|:---:|:---:|
| start | 1 | 0 | 0 | 0 |
| row 0, column 0 | 0 | 1 | 1 | 0 |
| row 1, column 0 | 1 | 0 | 0 | 1 |

After the first cell there are two histories. With (1,0), a tile lies across in the upper row: the upper bit now speaks about column 1. With (0,1), a tile stands upright: the lower bit says that the lower cell of column 0 is covered.

At the second cell, both go on differently. In (0,1) the cell is already covered: the bit is cleared, and (0,0) remains. In (1,0) the cell is free. There is no row below, so a tile must lie across: (1,1). So after one column there is one way with nothing sticking out and one with both cells sticking out. This is the second row of the table at the beginning ✓.

Work through one more column in this way before you program. The change of meaning of the bits, from "this column" to "next column", is the only difficult thing here.

### Known numbers for testing

| Board | Coverings |
|---|---:|
| 2 × 1 to 2 × 7 | 1, 2, 3, 5, 8, 13, 21 |
| 3 × 2, 3 × 4, 3 × 6, 3 × 8 | 3, 11, 41, 153 |
| 4 × 1 to 4 × 6 | 1, 5, 11, 36, 95, 281 |
| 6 × 6 | 6,728 |
| 8 × 8 | 12,988,816 |
| 3 × 3 with the middle as a wall | 2 |
| 3 × 3 with a wall in the middle of an edge | 0 |

The last line can be explained without a calculation. Colour the board like a chessboard. Each domino covers one black and one white cell. With the four corners black, there are 5 black and 4 white cells. The middle of an edge is white, so 5 and 3 remain: impossible. The middle cell is black: 4 and 4.

For a rectangle without walls there is even a closed formula (Kasteleyn), a product of cosine terms. For a statement with walls, only the DP helps.

> [!pause] Quick check
> Can a 5 by 7 board be covered completely?
>
> <details class="answer">
> <summary>Answer</summary>
>
> No. 35 is odd.
>
> </details>

### Other questions with the same strip

The strip does not have to say "covered". It says whatever the next cell must know.

**Colours.** "Colour the board so that neighbours differ." The strip contains the colours of the last `h` cells: `c^h` states. For `c = 3` and `h = 8`: 6,561. Store them as numbers in base 3, or with 2 bits per cell.

**Kings and knights.** Pieces that do not threaten each other. For kings, the cell needs left, above, above left and below left. So the strip needs `h + 1` cells. For knights two whole columns are needed.

**Only valid strips.** If no two neighbours may both be 1, only the Fibonacci number `F(h + 2)` of all masks is valid: for `h = 20` that is 17,711 in place of a million. Store the states in a hash map or number them once.

**Paths and loops.** If the pieces have to form **one** connected path, the strip must also know which ends belong together. That is a DP with connections ([[DP-11.06]]).

**Best value in place of number.** Replace + by `max` and the 1 by the gain. For example: the largest number of dominoes that fit. Then "leave the cell empty" is a third possibility.

**Two boards at once.** "Count the pairs of coverings that share no domino" needs a strip for each of the two: `4^h` states. In the same way, a condition between two rows of a colouring can be carried along. As long as the information per cell is small and the short side is at most about 10, this is possible.

**Order of the memory.** The new state differs from the old one in at most two bits. So neighbouring masks lie close together in memory, and the program runs fast even for `h = 20`: `20·20·2^20` is 4·10^8 simple steps.

### Very long boards

For `w = 10^18` and small `h`, walking is impossible. But for a board without walls, each column does the same: a matrix `T` with `2^h` rows, where `T[a][b]` is the number of ways to come from the strip `a` to the strip `b` in one column. The answer is `T^w[0][0]`. That costs `O(8^h·log w)`: fine for `h ≤ 6`, with only the reachable strips somewhat more ([[DP-10.09]]).

### Where the picture breaks

> [!picture] Where the tiler differs
> A tiler lays one floor. The program lays all of them at the same time.
>
> | The picture suggests | What is true |
> |---|---|
> | the strip shows a column | it shows the lower part of one column and the upper part of the next |
> | one strip belongs to one floor | to a huge number of floors that go on in the same way |
> | any shape of tile works | a piece that reaches `t` columns far needs `t` strips |
> | the direction does not matter | the time grows exponentially in `h`, only linearly in `w` |

### Mistakes and misconceptions

> [!watch] The long side as `h`
> For 5 by 1000, `2^1000` is out of the question. Turn the board first.

> [!watch] Forgetting to clear the bit
> On a 2 × 3 board there are 3 ways. If a covered cell keeps its bit, the cell to the right of it counts as covered too, without any tile. In the end all states still have bits set, and `dp[0]` is 0. When you step over a covered cell, take its bit out of the mask.

> [!watch] An upright tile across the lower border
> For `r = h − 1` there is no row below. Without the test, the bit `h` is set, outside the array.

> [!watch] Laying a tile upright over a covered cell
> The cell below may already be covered by a tile that lies across from the column before. Then bit `r + 1` is set. If you do not test it, two tiles overlap, and for 2 by 3 you count more than 3 ways. Test the bit first, and the lower border as well.

> [!watch] A covered wall
> A 2 × 2 board has a wall in one corner. Three free cells cannot be covered, so the answer is 0. If you do not test the wall, one tile lies on it, and the program finds 1 way. Test the target cell before you lay a tile, both to the right and downwards.

> [!watch] Changing the same array
> `next` must be separate from `dp`. Otherwise one state is treated twice for the same cell.

> [!watch] Reading the sum of all strips at the end
> Without a test for the last column, tiles may stick out over the edge. For the 2 × 3 board, the last row then contains 3 for "nothing sticks out" and 2 for other strips. The sum is 5, the right answer is 3. Read only `dp[0]`.

### Check yourself

**1. Compute by hand.** The 1 by 4 board (`h = 1`)?

<details class="answer">
<summary>Answer</summary>

One way: two tiles across. An upright tile does not fit in a single row.

</details>

**2. Predict.** How many states have to be kept for a board of 10 by 100?

<details class="answer">
<summary>Answer</summary>

`2^10 = 1024` states, kept twice, for `dp` and `next`. The short side is the height.

</details>

**3. True or false.** The number of coverings of an `a` by `b` board equals that of a `b` by `a` board.

<details class="answer">
<summary>Answer</summary>

True, by turning. The two calculations look completely different, so this is a good test.

</details>

**4. Compute by hand.** 2 by 3 with a wall in the top left corner?

<details class="answer">
<summary>Answer</summary>

0. Five cells are free, an odd number, and each tile covers two.

</details>

**5. Find the bug.** In case 1 the program writes `add(mask ^ (1 << r))` for a wall that is not covered.

<details class="answer">
<summary>Answer</summary>

Then the bit is **set** in place of cleared, and the cell to the right counts as covered. For an uncovered wall it must stay 0.

</details>

**6. What changes if.** single tiles of 1 by 1 are allowed too?

<details class="answer">
<summary>Answer</summary>

A third decision: put one there, the bit `r` stays 0. For 2 by 2 the number becomes 7.

</details>

**7. Explain it back.** Why may the numbers of two histories be added?

<details class="answer">
<summary>Answer</summary>

Their future possibilities depend only on the strip. Whatever can follow one can follow the other.

</details>

### Change one thing

Dominoes may be laid, but cells may also stay empty, and you want the **largest** number of dominoes. Predict a much faster method for large boards.

Black and white cells form a bipartite graph. Each domino is an edge. So it is a largest matching, and a flow program solves it for boards with thousands of cells on each side of the short edge ([[GR-14]]). Counting is hard, optimising is easy here.

### Quick recap

- The strip between done and not done is the state.
- Cell by cell: at most two or three decisions.
- `O(h·w·2^h)`, the short side as `h`.
- The strip contains whatever the next cell must know: colours, connections, two columns.
- Test with 1, 2, 3, 5, 8 for two rows and 36 for 4 × 4.

---
id: SRC-04.02
title: "N queens"
level: L2
hard: false
prereqs: [SRC-04.01]
cues: ["n queens", "place queens row by row", "column and diagonal arrays", "x plus y and x minus y", "attack along diagonals", "one queen per row", "count placements", "first solution and stop", "bit mask queens", "queens already on the board", "backtracking on a board", "row by row search", "return true to stop early", "known counts 92 for eight", "constraint check before placing"]
---

### A board, a rule and a search

The queens problem is the best-known backtracking exercise. On a chessboard a queen attacks every square in her **row**, her **column** and both **diagonals**. The task: put `n` queens on an `n × n` board so that no queen attacks another. How many ways are there? Is there any way at all?

The count of placements is large (there are `n²` squares to choose from for each queen), but the rule gives a strong structure to use:

- Two queens in the same row attack each other, so a solution has **exactly one queen in each row**.
- So we do not choose "a square for each queen". We go **row by row**, and for row `y` we choose only a **column** `x`. The state is the list of columns chosen so far.

That one observation cuts the search from `(n²)` choose `n` placements to at most `n^n` row-by-row choices, and the rule check below cuts it much further.

> [!picture]
> **Everyday picture: lamps on a stage.** Imagine each queen is a lamp that lights the whole column below it and two diagonal stripes going down-left and down-right. You place lamps row by row from the back of the stage towards the audience. Before you place a lamp in a row, you look at which squares are already lit. You may only stand a lamp on an unlit square. If every square of the next row is lit, you are stuck: lift the last lamp and move it one step to the right.
>
> | On the stage | In the search |
> |---|---|
> | the back row, then the next | the row index `y`, going 0, 1, … |
> | the lamp in a row | the choice of column `x` for row `y` |
> | the lit column | `column[x]` is set |
> | the two lit stripes | `diag1[x + y]` and `diag2[x - y + n - 1]` are set |
> | standing on an unlit square | the three arrays are all clear for `(y, x)` |
> | lifting the lamp when stuck | the undo after the recursive call |
> | every row has a lamp | a complete solution: count it |

![A four by four board with queens in rows 0 and 1. Row 2 is labelled to show which columns are lit by columns and diagonals, and only column 0 is free.](img/lamps.svg)

### The idea in plain words

**Row by row.** The function `place(y)` is responsible for rows `y, y+1, …, n−1`. If `y == n`, every row has a queen and a solution is complete. Otherwise it tries each column `x` in turn.

**Is the square safe?** The earlier queens are in rows `0 … y−1`. Square `(y, x)` is attacked if one of them shares the column, or a diagonal. A naive check loops over the earlier queens and tests each, taking `O(y)` time. There is a neater way: give every column and every diagonal a number and keep a flag per number.

**Numbering the diagonals.** Along a "down-left" diagonal (moving one row down and one column left), `x + y` stays the same. Along a "down-right" diagonal, `x − y` stays the same, and it can be negative, so we shift it by `n − 1` to get an index from `0` to `2n − 2`. So the whole safety test is three array look-ups, `O(1)`:

- `column[x]`
- `diag1[x + y]`
- `diag2[x - y + n - 1]`

**Choose, explore, undo.** Set the three flags, call `place(y + 1)`, and clear the three flags again. That is exactly the three-line pattern of [[SRC-04.01]], with three flags instead of one character.

**What the numbers look like.** The table below shows, for each board size, the number of solutions, how many calls `place` makes, and the number of ways to pick one cell in each row **and** column (`n!`) for comparison:

| n | solutions | calls | n! |
|---:|---:|---:|---:|
| 1 | 1 | 2 | 1 |
| 2 | 0 | 3 | 2 |
| 3 | 0 | 6 | 6 |
| 4 | 2 | 17 | 24 |
| 5 | 10 | 54 | 120 |
| 6 | 4 | 153 | 720 |
| 7 | 40 | 552 | 5040 |
| 8 | 92 | 2057 | 40320 |
| 9 | 352 | 8394 | 362880 |
| 10 | 724 | 35539 | 3628800 |

Two things are worth noticing. First, the numbers of solutions do not grow smoothly: 6 queens have fewer solutions (4) than 5 (10). Second, the calls grow much more slowly than `n!`: for `n = 10` the search makes about 35,000 calls where the number of rook-style arrangements is 3.6 million. The diagonal test cuts almost the whole tree.

**Only the first solution.** If the task asks for *any* valid placement, you do not need the whole tree. Make `place` return `true` when it finds a solution, and `return true` immediately in the parent. The queens then stay on the board and you read the answer from the stored columns. If it returns `false` after trying everything, there is no solution (for `n = 2` and `n = 3`).

**Queens already on the board.** Sometimes some queens are fixed in advance and you must complete the board. First check the fixed queens: two in one row or one column means no completion exists. Then in each row that already has a queen, the loop tries only that queen's column. The three flags do the rest, since the fixed queens are placed when their row is reached, and any clash with an earlier queen is caught by the usual test. This is the version used in the practice problem below.

**Bit masks for speed.** For `n ≤ 16`, replace the three arrays by three integers. Bit `x` of `cols` is set when column `x` is used. The diagonal masks slide: after placing in row `y`, the next row sees the down-left diagonals one step to the left (`d1 << 1`) and the down-right ones one step to the right (`d2 >> 1`). The set of free columns is `~(cols | d1 | d2)` restricted to `n` bits, and the lowest set bit is found with `free & -free`. It is the same search, but each step is a few machine operations and no loop over `x` is needed to skip the attacked columns.

### The precise version

The counting search with arrays:

{{code: SRC-04/queens.cpp region=queens-count}}

The first solution only. The function returns `true` as soon as the last row has a queen, and the choices stay in place:

{{code: SRC-04/queens.cpp region=queens-first}}

The bit-mask version:

{{code: SRC-04/queens.cpp region=queens-bitmask}}

A check that tries every permutation of columns and tests the diagonals:

{{code: SRC-04/queens.cpp region=brute-queens}}

{{trace: SRC-04/queens.trace.md}}

The counts for boards 1 to 10 are `1, 0, 0, 2, 10, 4, 40, 92, 352, 724`, and for 8 queens there are 92 solutions. The first solutions in row order are `1 3 0 2` for `n = 4`, `0 2 4 1 3` for `n = 5`, `1 3 5 0 2 4` for `n = 6` and `0 4 7 5 2 6 1 3` for `n = 8`. The program asserts that the array search, the bit-mask search and the permutation check agree.

### Example 1 · Four queens, step by step

Place queens on a 4 × 4 board, trying columns left to right in each row.

| step | action | result |
|---:|---|---|
| 1 | row 0, column 0 | safe |
| 2 | row 1, column 0 | same column: refused |
| 3 | row 1, column 1 | on the diagonal of (0,0): refused |
| 4 | row 1, column 2 | safe |
| 5 | row 2, columns 0, 1, 2, 3 | all attacked: stuck. Undo (1,2) |
| 6 | row 1, column 3 | safe |
| 7 | row 2, column 0 | same column as (0,0): refused |
| 8 | row 2, column 1 | safe |
| 9 | row 3, columns 0 to 3 | all attacked: stuck. Undo (2,1), then (1,3) |
| 10 | row 1 has no column left | undo (0,0) |
| 11 | row 0, column 1 | safe |
| 12 | row 1: 0, 1, 2 refused, 3 safe | continue |
| 13 | row 2: column 0 safe | continue |
| 14 | row 3: column 2 safe | complete: first solution `1 3 0 2` |

The first solution has queens at columns 1, 3, 0, 2 in rows 0 to 3. Backing up out of the first three tries (steps 1 to 10) is the whole story of backtracking: a bad early choice is only discovered several rows later, and the search returns to it.

### Example 2 · Counting the work for n = 6

The table says the search makes 153 calls for 6 queens and finds 4 solutions. The number of ways to give each row a different column is `6! = 720`. The queens search needs about a fifth of that, because every diagonal clash ends a branch at once. For 8 queens the ratio is `2057 / 40320`, about one twentieth. As `n` grows, the share shrinks further. That is why backtracking, which looks like brute force, is so much faster than listing every permutation and checking at the end.

### Example 3 · Completing a board

Take a 4 × 4 board. With nothing placed it has two solutions, written as the column in each row: `1 3 0 2` and `2 0 3 1`. Now fix a queen at row 0, column 1. The first solution starts with column 1, so it stays; the second starts with column 2, so it goes. The answer is **1**. Fix a queen at row 0, column 0 instead: neither solution starts with column 0, and the answer is **0**. Fix queens at `(0, 1)` and `(1, 2)`: they touch diagonally, and the search refuses the second one at once, so the answer is **0**. Fix two queens in row 0: the check before the search says **0** without searching. In the code a fixed row changes one thing: the loop over `x` tries only the fixed column.

> [!why]
> **Why one queen per row is not a restriction.** If a solution had two queens in one row it would break the rule, so every valid solution has at most one queen per row. With `n` queens and `n` rows, a pigeon-hole argument says each row has **exactly** one. So searching row by row, one column per row, finds every solution and finds each only once: a solution is exactly the list of its `n` column numbers, one per row. The diagonal numbering works because two cells are on one diagonal exactly when `x + y` is equal (down-left) or `x − y` is equal (down-right): moving one step along such a diagonal adds `+1` to one coordinate and `−1` to the other, or `+1` to both, and these sums and differences do not change.

### What it costs

| Part | Cost |
|---|---|
| calls | the number of partial placements that are safe, at most `n!`; in practice much smaller |
| per call | a loop of `n` columns, each with a three-flag test: `O(n)` |
| memory | the three arrays and the stack: `O(n)` |
| 8 queens | about 2,000 calls |
| 12 queens | about 10^7 calls: fine in a second |
| 15 queens with arrays | 10^8 calls or more: use bit masks |
| 16 or more | too slow to count; the counts must be known or computed by a better method |

The results do not follow a formula. For the largest sizes the counts have been computed by special programs that run for a long time, so a problem that asks for the count of `n` queens for large `n` can only expect `n` up to about 12 to 16.

### Where the picture breaks

- **Lamps light up to the edge of the stage.** On a board a diagonal stops at the border, and the arrays must be sized so that the index never goes out of range. `x − y + n − 1` is the safe form; `x − y` alone goes negative.
- **A lamp on a stage lights what is below.** The three flags describe attacks from earlier rows only, which is enough because we fill rows from the top. Nothing below matters yet.
- **The stage has no rotation or mirror.** Some solutions are mirror images or rotations of others. The search counts each one separately, which is usually what a problem asks for. Asking for "distinct up to symmetry" needs extra work.
- **Real lamps do not block each other.** Queens in chess do not attack through another queen in all variants. In this problem they attack **through** others, so even a queen shielded by another one counts as a clash. The three flags capture exactly that.

### Common mistakes

> [!watch]
> **Wrong diagonal index.** Symptom: wrong counts or a crash from an out-of-range index. Cause: `x − y` can be negative. Fix: use `x − y + n − 1`, and size both diagonal arrays at `2n`.

> [!watch]
> **Forgetting to clear the three flags.** Symptom: after the first solution the program finds almost nothing. Cause: the undo line is missing or clears only some flags. Fix: set and clear the same three flags, in the same line pattern.

> [!watch]
> **Mixing row and column roles.** Symptom: the counts are right but the stored positions look transposed. Cause: `at[y]` holds the column, not the row, and the printing code swaps them. Fix: decide once that `y` is the row and `x` the column, and print accordingly.

> [!watch]
> **Stopping too soon or too late.** Symptom: the program prints a count of 1 when it should count all, or runs for ages when one solution was enough. Cause: the early-exit `return true` is in the counting version, or missing in the first-solution version. Fix: write the two as separate functions.

> [!watch]
> **Using** `int` **for the count of large boards.** Symptom: a negative or wrong count for `n = 14` and above. Cause: counts past about two billion overflow `int`. Fix: use `long long` for the counter (the number of 14-queens solutions is 365,596).

> [!watch]
> **Shifting the bit masks the wrong way.** Symptom: the bit-mask count differs from the array count. Cause: the two diagonal masks must slide in opposite directions, and the left shift must be cut back to `n` bits. Fix: `(d1 | bit) << 1` masked with `(1 << n) − 1`, and `(d2 | bit) >> 1`.

> [!watch] **Counting mirrored solutions separately, or not.** Symptom: the answer for the 8 × 8 board is 92, and the statement expects 12, or the reverse. Cause: 92 counts all boards; 12 counts boards that are different even after turning and mirroring. Fix: read which one is wanted. For all boards, a search over the left half of the first row, doubled, is enough when the size is even.


### Check yourself

1. **Q1:** How many calls does the array search make for `n = 4`, and why is it fewer than `4! = 24`?

<details class="answer">
<summary>Show answer</summary>

17 calls. Partial placements that clash on a diagonal are never extended, so branches that `4!` would count (all orderings of columns) are cut early.

</details>

2. **Q2:** Which diagonal index does the cell in row 3, column 1 get on a 5 × 5 board?

<details class="answer">
<summary>Show answer</summary>

Use the column for `x = 1` and row for `y = 3`. The sum diagonal has index `1 + 3 = 4`. The difference is `1 − 3 = −2`. Shift it by `n − 1 = 4` to get index 2. This offset maps all differences from −4 through 4 into slots 0 through 8.

</details>

3. **Q3:** Why can the search place queens row by row without losing solutions?

<details class="answer">
<summary>Show answer</summary>

Two queens in one row would attack each other, so every solution has at most one queen per row. With `n` queens on `n` rows that means exactly one in each. A row-by-row search over columns reaches every solution.

</details>

4. **Q4:** What changes in the code when some rows already hold a queen?

<details class="answer">
<summary>Show answer</summary>

In such a row the loop tries only the fixed column. Before the search, reject boards with two fixed queens in one row or one column. The three flags and the undo stay as they are.

</details>

5. **Q5:** The first-solution function returns `true`. Why must the undo lines be skipped on that path?

<details class="answer">
<summary>Show answer</summary>

The queens are the answer. If the parent undid them while returning `true`, the board would be empty again by the time the caller reads it. The undo is done only when the child returns `false`.

</details>

6. **Q6:** The first queens stand in the columns `0, 2` (rows 0 and 1) of a 4 × 4 board. Which columns are free in row 2?

<details class="answer">
<summary>Answer</summary>

None. Column 0 and 2 are used, column 1 lies on a diagonal of the queen in row 1, and so does column 3. The search must go back.

</details>

### Variants and extensions

- **Count only, large** `n`. Bit masks make 12 to 15 queens fast.
- **Other pieces.** Knights, kings or rooks follow the same pattern with a different attack rule ([[SRC-04.03]] shows how a stronger test prunes).
- **First solution in dictionary order.** The row-by-row, left-to-right search already finds it first.
- **Complete a partly filled board.** The fixed rows try one column only, as in the practice problem.
- **Symmetry.** Fix the first queen to the left half and double the result, then fix up the middle column. It halves the work.
- **Permutation view.** A queens solution is a permutation of the columns with a diagonal rule ([[SRC-04.04]]).

### What to practise next

- **Drill 1:** by hand, find all solutions for `n = 5` that have a queen at `(0, 0)`, and match them with the first solution the search prints.
- **Drill 2:** write the array version, then the bit-mask version, and compare their counts for `n = 1 … 10` ([[BITS-01.04]]).
- **Drill 3:** add fixed queens to your program and compare it with the brute-force permutation check on small boards ([[SRC-01.05]]).

### Quick recap

- Put one queen in each row, choose its column, and let three flags say what is attacked.
- Diagonals are numbered by `x + y` and `x − y + n − 1`.
- Choose, explore, undo: set three flags, recurse, clear three flags.
- The search makes far fewer calls than `n!`, because clashes end branches early.
- To find only one solution, return `true` up the chain and keep the queens in place.
- Fixed queens limit a row to one column; bit masks speed the same search up.

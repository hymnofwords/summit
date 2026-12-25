---
id: SRC-07.06
title: "Exact cover and dancing links (Algorithm X)"
level: L6
hard: false
prereqs: [SRC-07.02]
cues: ["cover every cell exactly once", "choose rows so each column appears once", "tiling with pieces", "sudoku solver", "dancing links", "Algorithm X"]
---

You have a table of 0s and 1s. Pick some **rows** so that every **column** has exactly one 1 among them. This is **exact cover**. Many puzzles are exact cover in disguise.

| puzzle | columns (must happen exactly once) | rows (possible choices) |
|---|---|---|
| tiling a board | each cell, each piece | a piece in one position |
| sudoku | each cell filled, each digit per row, column, box | a digit in a cell |
| n rooks | each rank, each file | a rook on a square |

The problem is NP-complete, so this is search. The aim is to search well.

### Algorithm X

Knuth's recipe is ordinary backtracking:

1. If no columns remain, you have a solution.
2. Choose a column with the **fewest** rows. If it has none, go back.
3. Try each of its rows in turn. For each, remove every column that row covers, and every row that clashes with it.
4. Search what is left, then put everything back.

Step 2 is the ordering idea from [[SRC-07.02]]. A column with one choice is forced. A column with none ends the branch at once.

### A small example

Columns 1 to 4. Rows: A = {1, 2}, B = {3, 4}, C = {1, 3}, D = {2}, E = {4}.

Column 1 has rows A and C. Try A: columns 1 and 2 go, and with them C and D. Columns 3 and 4 remain, with rows B and E. Column 3 has only B, which covers both: solution **{A, B}**. Try C instead: columns 1 and 3 go. Column 2 has D, column 4 has E: solution **{C, D, E}**. So there are two.

### Turning a puzzle into rows

Take n rooks on a board where some squares are blocked. Make one column per rank and one per file, so `2n` columns. Each free square becomes a row with two 1s: its rank and its file. An exact cover is then a way to place `n` rooks that do not attack each other. A blocked square gets no row.

### Why links can dance

Removing and restoring rows thousands of times must be cheap. Keep each column as a circular doubly linked list, and each row too. To remove node `x` from its column:

`D[U[x]] = D[x]; U[D[x]] = U[x];`

The node `x` still remembers its two neighbours. So to put it back:

`D[U[x]] = x; U[D[x]] = x;`

No searching and no copying. The one condition: **restore in exactly the reverse order** of removal. Then every node finds its neighbours as it left them. Knuth called this dancing links.

`cover(c)` unlinks column `c` from the header list, then unlinks every row that uses `c` from its **other** columns. `uncover(c)` does the same steps backwards, going up instead of down and left instead of right.

### The program

Input: `n m` (columns, rows), then for each row its size and its column numbers. Output: the number of exact covers. To print one solution, push `row[i]` onto `chosen` before the recursive call and pop it after.

{{code: SRC-07/dlx.contest.cpp}}

### Why it is correct

In any solution, the chosen column `c` is covered by exactly one row. The loop tries every row of `c`, so it meets every solution, and each one only once, since different rows of `c` give different solutions. Covering the other columns of the chosen row removes exactly the rows that would cover something twice.

### What it costs

Exponential in the worst case. In practice it is fast on puzzle-shaped input, since each step touches only the nodes it removes, and the fewest-choices rule cuts most branches early.

Two limits to know. Counting all solutions takes at least as long as there are solutions. And if some columns are **optional** (covered at most once, like diagonals in n queens), give those columns headers that are **not linked** into the root list.

### When to use it, and when not

Use it for tiling, placement and puzzle problems with up to a few hundred columns. If there are about 20 columns, a bitmask DP ([[DP-04.08]]) is simpler and has a guaranteed bound. If choices are weighted and you need the cheapest cover, DP or a flow model may fit better.

### Common mistakes

- **Uncovering top to bottom.** Undo must run the lists upwards and leftwards, and rows of the chosen line in reverse order of covering.
- **Covering the chosen column twice.** Cover the column once before the loop; inside it, cover only the **other** columns of the row.
- **Listing a column twice in one row.** The links then form a broken list. Remove duplicates while building.
- **Forgetting symmetry.** Tiling puzzles often count rotated copies of one solution. Fix one piece in one orientation to count each once.
- **Modelling an "at most once" rule as a normal column.** It would then have to be covered, and solutions vanish.

### Check yourself

1. Why pick the column with the fewest rows?

<details class="answer">
<summary>Answer</summary>

It gives the fewest branches, and finds dead ends at once.

</details>

2. What breaks if you uncover in the wrong order?

<details class="answer">
<summary>Answer</summary>

A node is re-linked to neighbours that are not yet restored, and the lists are corrupted.

</details>

3. In the sudoku model, how many columns does one row cover?

<details class="answer">
<summary>Answer</summary>

Four: the cell, the digit in its row, in its column and in its box.

</details>

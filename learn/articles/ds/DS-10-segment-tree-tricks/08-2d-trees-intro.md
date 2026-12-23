---
id: DS-10.08
title: "2D trees (intro)"
level: L5
hard: false
prereqs: [DS-08.05, DS-10.07]
cues: ["rectangle minimum with updates", "two dimensional segment tree", "segment tree of segment trees", "submatrix query and point update", "2d range query with changes"]
---
> [!story] The greenhouse floor
> A greenhouse floor is a grid of sensors, n rows by m columns, each reporting a temperature. Readings change. The keeper asks: "what is the coldest reading in the rectangle from row r1 to r2 and column c1 to c2?"

Checking every cell of the rectangle costs O(nm). With a 1,000 by 1,000 grid, one question can cost a million steps.

If values never changed and the question asked for **sums**, you would use two-dimensional prefix sums from [[DS-02]]. Changes with sums suit a two-dimensional Fenwick tree. But a minimum cannot be subtracted: knowing the minimum of a big rectangle and of its left part does not tell you the minimum of the rest. So we need a structure that only **combines**, never subtracts.

A segment tree can hold another segment tree in every node. That is what a **two-dimensional segment tree** is: an outer tree over rows, and for each outer node, an inner tree over columns [[book:GCP:283|(p. 275 printed)]] · [[book:CPH:273|(p. 263 printed)]].

### The picture: a map at every zoom level

> [!picture] Zooming a map of districts
> Picture a country divided into horizontal strips. For each single strip you have a list of its coldest reading in every block of columns. For each pair of neighbouring strips, you have the same kind of list for the two together. And so on up to the whole country. A question about some strips and some columns picks a few strip lists, then a few column blocks in each.
>
> | On the map | In the structure |
> |---|---|
> | A group of neighbouring strips | An outer node |
> | Its list over column blocks | That node's inner tree |
> | A block of columns | An inner node |
> | Coldest reading in that group and block | `t[i][j]` |
> | Choosing strips, then blocks | Outer cover, then inner cover |
>
> The picture has limits. They are listed under "Where the picture breaks".

![An outer tree over two rows where each node owns an inner tree over four columns](img/08.svg)

### The idea in plain words

Treat each row as an ordinary segment tree over columns. Then treat **those trees** as the leaves of an outer segment tree over rows. Combining two trees means combining them position by position. A rectangle splits into O(log n) row groups, and each group answers its column range in O(log m).

### A tiny example by hand

Take this 4 by 4 grid:

```text
9 4 7 6
8 5 3 9
6 2 8 7
7 6 5 1
```

What is the minimum in rows 1 to 3 and columns 1 to 2? By hand the cells are 5, 3, 2, 8, 6, 5, so the answer is 2. The program visited these entries.

{{trace: DS-10/08.trace.md}}

Rows 1 to 3 split into outer node 5 (row 1 alone) and outer node 3 (rows 2 and 3 together). Columns 1 to 2 split into two inner leaves. So four entries are read, and the smallest is 2.

> [!pause] Predict
> Which single entry would answer "rows 2 to 3, columns 0 to 3"?
>
> <details class="answer">
> <summary>Both ranges are whole blocks</summary>
>
> Outer node 3, inner root 1: the minimum of the bottom two rows.
>
> </details>

### The precise version

Outer and inner trees are both the loop-based form of [[DS-08.05]]: node 1 is the root, node k has children 2k and 2k + 1, and leaf i sits at i + size. Here the sizes are n and m, not rounded to powers of two.

`t[i][j]` = minimum over the rows covered by outer node i and the columns covered by inner node j.

**Rules.**
- At a leaf row and leaf column, it is the cell.
- At a leaf row and inner column node, it is `min(t[i][2j], t[i][2j + 1])`, an ordinary row tree.
- At an inner row node, it is `min(t[2i][j], t[2i + 1][j])`, for **every** column node j.

**Update cell (r, c).** Set the leaf entry. Repair column ancestors in that leaf row. Then, for each outer ancestor from the bottom up, repair the same column path, combining the two child rows.

**Query [r1, r2] × [c1, c2].** Cover the rows as usual. For each row node, cover the columns inside its inner tree and combine.

```pseudo
set(r, c, v):
    i ← r + n
    t[i][c + m] ← v
    for j from (c + m)/2 down to 1: t[i][j] ← min(t[i][2j], t[i][2j+1])
    for i ← i/2 down to 1:
        for j from c + m down to 1: t[i][j] ← min(t[2i][j], t[2i+1][j])
```

### One update by hand

Set the cell in row 2, column 1 to 0. Row 2 is outer leaf 6, and column 1 is inner leaf 5. The row ancestors are 6, 3 and 1. The column ancestors are 5, 2 and 1. So nine entries are looked at.

| Outer node | Rows | Column 1 | Columns 0–1 | All columns |
|---|---|---|---|---|
| 6 | row 2 | 0 | min(6, 0) = 0 | min(0, 7) = 0 |
| 3 | rows 2–3 | min(0, 6) = 0 | min(0, 6) = 0 | min(0, 1) = 0 |
| 1 | rows 0–3 | min(4, 0) = 0 | min(4, 0) = 0 | min(3, 0) = 0 |

Read the first row left to right: it is an ordinary update of one row's tree. Read each column top to bottom: every entry is the smaller of the same column position in the two child rows. In row 3 and column 1, the other child is row 3's value 6.

The entries for columns 2 to 3 did not change. No column ancestor of column 1 covers them.

### Why it works

**The reason in one breath:** each entry is the minimum of a block of cells, and every block can be rebuilt from two smaller blocks by either splitting rows or splitting columns.

**Which entries can change.** A cell (r, c) lies in entry (i, j) only if outer node i contains row r and inner node j contains column c. So exactly the pairs (ancestor of r, ancestor of c) change. There are O(log n · log m) of them, and the update visits them all.

**Order of repair.** First the leaf row's entries are rebuilt bottom-up, so each is correct before its parent is computed. Then outer rows go bottom-up. Each entry of row i uses row 2i and 2i + 1, which are already correct: one of them was just repaired and the other never changed.

**Query.** The row cover splits the rows into disjoint pieces, and the column cover splits each piece into disjoint column pieces. Together they tile the rectangle exactly, so the minimum over the chosen entries is the rectangle's minimum.

### What it costs

The table has 2n × 2m entries, 4nm in total. For n = m = 1,000 that is 4·10^6 integers, 16 MB. For n = m = 5,000 it is 400 MB, which is usually too much.

| Operation | Time |
|---|---|
| Build by n·m updates | O(nm log n log m) |
| Update one cell | O(log n log m) |
| Rectangle query | O(log n log m) |

Laaksonen quotes O(n²) memory and O(log² n) time for square grids [[book:CPH:273|(p. 263 printed)]], which matches.

A faster build fills the leaf rows first and then each outer level once, in O(nm). The simple version above is fine for grids up to a few hundred on a side.

### The code

{{code: DS-10/grid.hpp region=update}}

{{code: DS-10/grid.hpp region=query}}

{{code: DS-10/08.cpp region=main}}

It was compared with scanning the rectangle on 1,000 random grids up to 9 by 9 with 30 operations each, plus 2 hand-made grids. Entries start at `INT_MAX`, which is the identity for `min`.

### Example problem E1: the hottest corner

**The statement.** A heat map of 500 by 500 cells changes one cell at a time. Each question asks for the **maximum** in a rectangle.

**Modelling.** Replace `min` by `max` and `INT_MAX` by `INT_MIN`. That is the whole change. The cost per operation is about 10 × 10 = 100 basic steps.

**The sum version.** Replace `min` with `+` and the identity with 0. The structure works. But for sums, a two-dimensional Fenwick tree is shorter and faster: both loops climb by lowest set bit, as in [[DS-07.02]], and a rectangle is four corner prefixes. Use the two-dimensional segment tree when the operation has no subtraction.

### Where to go further

- **Sparse grids.** If only a few of the 10^9 × 10^9 cells are ever touched, create nodes only when needed, or compress coordinates, as in [[DS-10.05]]. Dynamic and persistent trees are later topics (DS-13 and DS-17).
- **Static rectangle minimum.** A two-dimensional sparse table answers in O(1) but needs O(nm log n log m) memory.
- **Offline rectangle counts.** The sweep of [[DS-10.06]] is far cheaper than any 2D tree.
- **Range updates on a rectangle.** Lazy propagation in two dimensions is not straightforward, because pending changes in an outer node cannot be pushed into the inner trees cheaply. Treat it as out of scope here.

### Do you need the tree at all?

For **sums** there is a cheaper way. A two-dimensional Fenwick tree has only n · m entries in place of about four times as many, and its update is two short nested loops. A rectangle comes from four corner sums, by adding and subtracting.

For the **minimum** this fails, since a minimum cannot be subtracted. If you know the minimum of a large rectangle and of a part of it, you know nothing about the rest. So here the tree is needed. And if nothing ever changes, a sparse table in two directions answers in four look-ups.

### Where the picture breaks

- **A map can be redrawn locally.** A 2D tree must repair every zoom level that contains the changed cell, a product of two logarithms.
- **Strips are not symmetrical with columns.** The outer tree is over rows. The table is not a quadtree: a rectangle is cut into rows first, then columns.
- **Memory is real.** The picture hides that the lists cost four times the grid.

### Mistakes and misconceptions

> [!watch] Updating only the leaf row
> The outer rows keep old values. Smallest breaking case: a 2 × 1 grid, change row 0, then ask for both rows.

> [!watch] Using the column rule in an inner row
> An inner row's **leaf** column has no column children, so `t[i][2j]` does not exist there. It must be built from the two child rows.

> [!watch] Stopping the loop at j > 1
> The inner root is at j = 1 and must be repaired too. Smallest breaking case: one row, two columns, then a whole-row question.

> [!watch] Swapping rows and columns
> The bounds n and m are different. Smallest breaking case: a 1 × 3 grid indexed as `grid[c][r]`.

> [!watch] Calculating with four corners for a minimum
> For sums, "everything minus the strip above" works. For minima it does not: if the whole has the minimum 1, nobody can say whether the 1 lies in the strip or in the rest. A minimum has nothing that undoes it. Put the answer together from pieces inside the rectangle.

> [!watch] Filling with 0
> For a minimum the unused entries must be very large. With 0, every question that touches such an entry returns 0, although all cells hold at least 1. Use `INT_MAX`; for sums 0 is right.

> [!watch] Underestimating the memory
> The table has `2n · 2m = 4nm` entries. For 8,000 by 8,000 cells that is 256 million `int`s, about 1 GB. The limit of 256 MB is reached at 4,000 by 4,000. Compute it before you write the code.

### Check yourself

**1. How many entries change when one cell changes, for n = m = 8?**

<details class="answer">
<summary>Count both paths</summary>

4 outer nodes times 4 inner nodes, 16 entries.

</details>

**2. What is** `t[1][1]`**?**

<details class="answer">
<summary>Both roots</summary>

The minimum of the whole grid: root of the rows, root of the columns.

</details>

**3. True or false, with a reason.**
A query visits O((log n)(log m)) entries.

<details class="answer">
<summary>Two covers, one inside the other</summary>

True. About 2 log n row nodes, and each uses about 2 log m column nodes.

</details>

**4. Why not repair inner rows before the leaf row?**

<details class="answer">
<summary>Order of dependencies</summary>

Inner rows are built from their child rows, so the children must be correct first.

</details>

**5. Which tool for a static grid and many sum queries?**

<details class="answer">
<summary>No updates at all</summary>

Two-dimensional prefix sums. Building takes one pass over the grid, and each question uses four table values. A tree would cost a factor `log n · log m` and bring nothing without updates.

</details>

**6. Explain it back.**
Why does the row-tree merge work position by position?

<details class="answer">
<summary>Each column block is independent</summary>

The minimum of two row groups over a column block is the minimum of the two groups' minima over that same block.

</details>

### Change one thing

Ask for the **position** of the coldest reading too. Store pairs (value, row, column) in the entries and compare by value, then by row and column for ties. Nothing else changes, since combining two pairs is still associative. Memory roughly triples, so check the limit first.

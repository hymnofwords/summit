---
id: GR-02.03
title: "Flood fill on grids"
level: L3
hard: false
prereqs: [GR-02.02]
cues: ["flood fill", "grid as a graph", "direction arrays", "dr dc arrays", "four neighbours", "eight neighbours", "grid bounds check", "region of connected cells", "area of a region", "largest region", "enclosed cells", "cells not connected to the border", "fill from the border", "padding a grid with a border", "grid component sizes", "pond and lake", "cells as nodes", "recursion on a grid is too deep"]
---

> [!story] Ink on a map
> Tove has a map of a marsh drawn on squared paper. Water squares are blank and rock squares are shaded. She wants to know how big each pond is. She drops a blob of ink on a blank square, and the ink creeps to every blank square that shares a side with an inked one, and goes on creeping until it meets only rock and paper edge. She counts the inked squares: that is the pond. Then she finds the next blank square and drops more ink in a different colour. Ink never crosses a shaded square and never moves along a diagonal. The ponds are exactly the regions the ink fills. Flood fill is this ink, and the grid is a graph whose edges nobody has to write down.

A grid is the most common graph in contests, and it almost never comes with edges. Each cell is a node, and a cell is joined to the cells beside it. You do not build lists. You write the four directions once, test the bounds, and let the search compute the neighbours of a cell when it needs them, as in [[GR-01.05]]. This article uses that idea to find regions, measure them, and answer questions such as "which water cannot get out to the edge of the map?".

### The picture: ink on squared paper

> [!picture] Ink spreading over a map
> The grid is the map. The ink is a search, and a region is everything one blob of ink reaches.
>
> | On the map | In the program |
> |---|---|
> | a square | a cell `(r, c)`, a node of the graph |
> | a shaded square | a wall: a cell the search never enters |
> | squares that share a side | neighbours: `(r ± 1, c)` and `(r, c ± 1)` |
> | the edge of the paper | the bounds test `0 <= r < h` and `0 <= c < w` |
> | a drop of ink | the start of a search |
> | the ink already on a square | `seen`, or the cell itself rewritten to another character |
> | a pond | a region (a connected component of the grid) |
> | the number of inked squares | the area of the region |

![A five by six map with ponds marked A, B and C; rock squares are dark. Pond A has four squares, pond B has thirteen, pond C has two.](img/pond.svg)

The trace scans the same map row by row. Every time it meets a water square that has no ink yet, it starts a new pond.

{{trace: GR-02/flood.trace.md}}

The scan meets the cell `(0, 0)` first, so pond A grows from there and takes four squares. The next unfilled water square is `(0, 3)`, which starts pond B: it winds down the right side and across the bottom and takes 13 squares. Pond C is two squares at the bottom left. Together that is 19 water squares in three ponds, and the biggest has area 13.

### The idea in plain words

**The neighbour arrays.** Four moves, written once:

`const int DR[4] = {-1, 1, 0, 0}, DC[4] = {0, 0, -1, 1};`

For a cell `(r, c)` the neighbour in direction `d` is `(r + DR[d], c + DC[d])`. A loop over `d` replaces four copies of nearly the same code, which is where most typing errors in grid problems hide. For eight neighbours (the diagonals as well) use eight pairs and nothing else changes.

**The bounds test.** Check that the new row and column are inside the grid *before* you read the cell. Reading `g[-1][c]` is undefined behaviour and may silently pass.

**The seen table.** Either a second table `seen[r][c]`, or write a marker into the grid itself: change `.` to `#` or to another character as soon as a cell is claimed. Writing into the grid saves memory, and the grid is then also the picture of what is done. Use a copy if the original is needed later.

**Mark when you push.** As with every search ([[GR-02.01]]), mark a cell when it is put on the stack, so no cell enters twice.

**One fill, one region.** A fill started at a cell visits all cells that can be reached from it through allowed cells. The cells it visits are one region. The area is the number of cells it visits.

**Scanning for all regions.** Go over the cells in order. Every allowed cell that has not been claimed starts a new fill. It is the same loop as the scan for components in [[GR-02.02]], with a cell in place of a node.

**Filling from outside.** A question such as "which cells cannot reach the border?" is easier to answer backwards. Start fills from the cells that *can* reach the border (every allowed border cell) and mark everything they reach. The unmarked allowed cells are the enclosed ones. One multi-source search replaces a search per cell. A neat trick is to add a ring of "outside" cells around the grid, and start one fill from a corner of the ring.

**Depth.** On a grid, a depth-first search can wander through almost every cell before it returns, so the recursive form can be `h · w` calls deep ([[GR-02.01]] measured it at 99,856 on a grid of about 100,000 cells). For a grid with a potentially long region, use an explicit stack. There is no universal safe row or column threshold for recursion.

### A tiny example by hand

The map of the trace, 5 rows and 6 columns. We follow pond A.

- The scan reaches `(0, 0)`, water and unclaimed. Claim it. Its neighbours: up and left are outside the grid, down `(1, 0)` is water, right `(0, 1)` is water. Claim both.
- Take `(0, 1)`: right is `(0, 2)`, a rock; down is `(1, 1)`, water, claim it. Take `(1, 1)`: right `(1, 2)` is rock, down `(2, 1)` is rock. Take `(1, 0)`: down `(2, 0)` is rock.
- Four cells are claimed: `(0,0)`, `(0,1)`, `(1,0)`, `(1,1)`. The stack is empty, so pond A has area 4.
- The scan goes on. `(0, 2)` is rock; `(0, 3)` is water and unclaimed, so pond B starts there.

### The precise version

A flood fill that rewrites the cells it claims, and returns the number of cells. It is the shape that most grid problems reuse.

{{code: GR-02/snippets.cpp region=flood-fill}}

Rules to remember:

1. **Directions in two arrays,** and one loop over `d`.
2. **Bounds first,** then the cell test, in that order: `nr < 0 || nr >= h || nc < 0 || nc >= w || g[nr][nc] != from`.
3. **Claim a cell when you push it.** Writing `to` into the cell is the claim. A generic repaint function must return immediately when `from == to`, or use a separate seen table, because repainting would otherwise leave the cell looking unvisited.
4. `h` **is the number of rows and** `w` **the number of columns.** Mixing them up makes a bounds test that works on square grids and fails on others.
5. **Read each row as a string** with `cin >> row`; a row has no spaces.
6. **Use a stack for big grids.** A recursion of `10^6` frames will not survive.

### Why it works

**In one breath.** A flood fill is a depth-first search on the graph whose nodes are the cells and whose edges join cells that share a side, so it finds exactly one connected component.

**The full argument.** Define the graph `G` on the allowed cells, with an edge between two cells that share a side. A cell has at most four neighbours, so `G` has at most `4hw` directed edges (`2hw` undirected). The loop over the four directions computes the neighbour list of a cell on demand, and the tests (bounds and allowed) discard the neighbours that are not in `G`. So the fill is a search on `G`, and the results of [[GR-02.01]] and [[GR-02.02]] apply: the fill from `s` visits exactly the component of `s`, each cell once, and the scan over the grid starts exactly one fill per component.

The area of a region is the number of cells visited, which is the size of the component.

*Why the backward fill answers the "enclosed" question.* Let `B` be the allowed cells on the border of the grid. A cell `x` can reach the border exactly when some border cell is in the component of `x`. So the cells that can reach the border are the union of the components of the cells in `B`, and a search that starts from all of `B` at once (a multi-source search: push them all first) visits exactly this union. The remaining allowed cells belong to components with no border cell, and these are the enclosed cells.

*The cost.* Each cell is claimed once and examines four neighbours, so the work is `O(hw)`, with a small constant. A search per cell, by contrast, costs up to `O((hw)²)`.

**Check on the tiny example.** The scan found pond A with 4 cells, B with 13 and C with 2: `4 + 13 + 2 = 19`, which is the number of `.` cells in the map. Every water cell is in exactly one pond.

### What it costs

`O(h · w)` time and memory for any one pass. The shape of the regions depends on how much of the grid is water. The table is for a grid of 400 × 400 cells, each cell water with the given probability, filled in a scan.

{{code: GR-02/flood.run.md}}

When 30 per cent of the cells are water, the ponds are tiny: 20,506 of them and the largest has only 34 squares. At 55 per cent the largest has 1,441 squares, still under 2 per cent of the water. At 59 per cent, close to the point where water first spans the whole grid, the largest pond takes 21 per cent of the water, and at 63 per cent it takes 89 per cent. From there one pond holds nearly all the water (99.3 per cent at 75 per cent). This sudden change is the same kind of jump as the giant group in [[GR-02.02]], and it is the reason test generators that use random walls often use around 60 per cent water: the interesting cases are in the narrow band near the change.

### Example problem E1: the largest lake

> **Problem.** A map has `h` rows and `w` columns of `.` (water) and `#` (rock). A lake is a set of water cells connected by moves up, down, left and right. Print the area of the largest lake, or 0 if there is no water.
>
> Limits: `1 <= h, w <= 1000`.
>
> Sample input: `5 6` and the rows `..#...`, `..#.#.`, `###.#.`, `.#..#.`, `.##...`. Sample output: `13`.

This is the map of the trace. The lakes have areas 4, 13 and 2, and the largest is 13.

**Plan.**
1. **Scan** the cells; a water cell starts a fill.
2. **Fill** and return the number of cells; keep the maximum. The fill turns the lake into rock as it goes, so the scan never starts a second fill in the same lake.

{{code: GR-02/lake.teach.cpp region=solve}}

The program was compared with a brute-force program that does not search at all: it gives every water cell its own number and repeats a sweep in which each cell takes the smallest number among its neighbours, until nothing changes; then it counts how many cells carry each number. The random grids have 1 to 7 rows and columns and between 0 and 100 per cent water. The hand-made grids include a single water cell, a single rock cell, a row of four water cells, a column of four with one rock, a ring of rock round one water cell, a five by five frame of water round a ring of rock with one water cell inside, a ring of water round a rock cell inside a rock frame, a plus-shaped wall that splits four lakes, a 12 by 12 grid of water, three rows of rock, a chessboard in which no two water cells touch by a side, and a 7 by 7 grid of nested rings.

**Cost.** `O(hw)`. The recursive teaching form is safe only for small grids.

**Contest version.** An explicit stack of `(row, column)` pairs and a `seen` table.

{{code: GR-02/lake.contest.cpp region=snippet}}

### Example problem E2: water that cannot get out

> **Problem.** The same kind of map. A water cell is *enclosed* if no sequence of moves through water (up, down, left, right) leads to a cell on the border of the map. A water cell on the border is not enclosed. Print the number of enclosed water cells.
>
> Limits: `1 <= h, w <= 1000`.
>
> Sample input: `5 7` and the rows `..#####`, `.#...#.`, `.#.#.#.`, `.#...#.`, `..#####`. Sample output: `8`.

The ring of water in the middle (eight cells around the rock at `(2, 3)`) is closed in by rock all round. The water along the left edge and the right edge touches the border, so it is not enclosed.

**Plan.**
1. **Seed the fill with every water cell on the border** and mark everything the fill reaches.
2. **Count** the water cells that were not marked.

{{code: GR-02/enclosed.teach.cpp region=solve}}

The program was compared with a brute-force program that runs a separate breadth-first search from every water cell and checks whether it ever stands on a border cell. The random grids have 1 to 8 rows and columns and between 0 and 100 per cent water. The hand-made grids are the twelve grids of the previous problem, which include a ring of rock round one water cell, a water ring inside a rock frame, a plus-shaped wall and nested rings.

**Cost.** `O(hw)`, against `O((hw)²)` for the brute force.

**Contest version.** Pad the grid with a ring of water and run a single fill from a corner of the ring. Everything the fill reaches can get out; the water cells it does not reach are the enclosed ones.

{{code: GR-02/enclosed.contest.cpp region=snippet}}

### Where the picture breaks

> [!picture] Ink needs no list of neighbours
> Ink moves by touching; the program must test every move.
>
> | The map says | The program must also handle |
> |---|---|
> | the paper ends at the edge | out-of-range reads: the bounds test comes first, always |
> | ink moves to touching squares | four neighbours or eight is a decision in the statement; diagonals change which cells are joined |
> | squares are small | a grid of `10^6` cells with a recursive fill overflows the stack |
> | ink needs no table | the search needs a claim on every cell, in a table or in the grid itself |
> | one map | several test cases need a fresh grid and fresh marks each time |

### Mistakes and misconceptions

> [!watch] Bounds test after the cell test
> `g[nr][nc] != '.' || nr < 0` reads `g[nr][nc]` before checking `nr`. When `nr` is `-1` that read is out of range. Check the bounds first.

> [!watch] Swapping rows and columns
> `h` rows and `w` columns: the row index runs to `h - 1`. Using `h` for the column bound works when the grid is square and breaks on every other shape.

> [!watch] Marking when popped
> A fill that claims a cell when it is popped pushes the same cell several times (once per neighbour that sees it) and the stack can grow to four times the grid. Claim on push.

> [!watch] Including the diagonals by accident
> Two rooms touch only at a corner. With eight directions they become one, and you count 1 instead of 2. "Share a side" means four directions, "share a corner" means eight. Look for this word before you copy the list.

> [!watch] A recursive fill on a big grid
> A snaking pond makes a recursive fill as deep as the number of cells. For a grid of `10^6` cells the program crashes, often only on the largest test.

> [!watch] Starting a search from every cell
> Asking "can this cell reach the border?" with a fresh search per cell is `O((hw)²)`. Fill once from the border, or once from outside the padded grid.

> [!watch] Reading the grid with the spaces lost
> A line such as `. . #` with blanks, read by `cin >> s`, gives only the first dot, and the next line begins too early. Look at the sample: are the cells separated? With single characters, `cin >> c` for each cell skips blanks in any case. If blanks **are** cells, use `getline`.

**A small test for the border rule.** Draw three rows, `...`, `#.#`, `###`, with three cells per row. The middle cell is away from the border. Is it enclosed? Follow its upper edge and you are already outside the middle row. A border fill reaches all four water cells. Now change the top row to `.#.`. Both corner cells still drain, but the centre loses its only side exit. The enclosed area changes from 0 to 1. A diagonal step would silently undo that change.

### Check yourself

**1. Neighbours.** A cell is at row 0, column 0 of a grid. How many of its four neighbours are inside the grid?

<details class="answer">
<summary>Show answer</summary>

There are two if both dimensions are at least two. With one row, only the right neighbour can exist; with one column, only the down neighbour can exist. A one-cell grid has none. Up and left are always outside.

</details>

**2. Cells and edges.** A grid has 1000 rows and 1000 columns, all water. About how many edges does the implicit graph have?

<details class="answer">
<summary>Show answer</summary>

Each cell has a right neighbour (except in the last column) and a down neighbour (except in the last row): about `2 · 10^6` undirected edges, or `4 · 10^6` if you count each direction. Nobody stores them; the loop over `d` finds them.

</details>

**3. Eight directions.** In the sample map of the trace, would allowing diagonals change the number of lakes?

<details class="answer">
<summary>Show answer</summary>

No. The three lakes stay apart: no water cell of one lake touches a water cell of another lake by a corner. A chessboard pattern would be different. There no two water cells share a side, so every water cell is its own lake, but with diagonals the whole pattern becomes one lake.

</details>

**4. Enclosed.** A water cell is at the border and has no water neighbour. Is it enclosed?

<details class="answer">
<summary>Show answer</summary>

No. A border cell is already on the border, so it needs no moves to reach it. Enclosed cells are the water cells whose whole region avoids the border.

</details>

**5. Padding.** Why does a ring of water around the grid let one fill replace the multi-source search?

<details class="answer">
<summary>Show answer</summary>

The ring is connected all the way round, and every border cell of the original grid touches it. So a fill from one corner of the ring reaches the ring, and from the ring every water cell that is on the border of the original grid, and from there everything those cells can reach. That is exactly what the multi-source fill computes.

</details>

**6. Cost.** A 2000 × 2000 grid, a fill per cell to test "can reach the border". Roughly how many steps in the worst case?

<details class="answer">
<summary>Show answer</summary>

Up to `(4 · 10^6)²`, about `1.6 · 10^13`. One fill from the border does the same job in about `1.6 · 10^7` steps.

</details>

### Variants and extensions

- **Eight neighbours** and **knight moves** are the same loop with a different pair of arrays.
- **Multi-source fills** start with several cells on the stack at once. The enclosed-water problem is an example, and so is any "spread from all the sources at the same time" task ([[GR-02.04]]).
- **Counting regions** is the number of fills started. It is the same scan as the component count in [[GR-02.02]].
- **Walls between cells** (a maze drawn with lines between squares, not shaded squares) need an extra test per move that reads the walls.
- **Colouring a region** (the paint bucket tool in a drawing program) is exactly the fill in this article, with the colour in place of `.` and `#`.

### What to practise next

- Continue with [[GR-02.04]]: breadth-first search, which measures distances on the same grids.
- Run the percolation table yourself with a different grid size and see where the jump happens.
- Rewrite the largest-lake program with eight neighbours and compare the answers on random maps.

### Quick recap

- A grid is a graph without edges: cells are nodes, and the four directions in two arrays give the neighbours.
- Test the bounds before reading the cell, and claim a cell when you push it.
- A fill from one cell visits one region; a scan that starts a fill at every unclaimed allowed cell finds all regions.
- The area of a region is the number of cells the fill visits; the whole grid costs `O(hw)`.
- Questions about reaching the border are answered by one fill from the border, or from a ring added round the grid.
- On large grids use an explicit stack; a recursive fill can be as deep as the grid is large.

---
id: CMB-02.07
title: "Grid paths avoiding blocked cells (preview)"
level: L4
hard: false
prereqs: [CMB-02.03]
cues: ["grid paths with obstacles", "large grid few blocked cells", "first bad cell", "count paths avoiding", "H W up to 100000", "right and down moves", "inclusion exclusion on paths"]
---

> [!story] The flooded streets
> A courier walks a city grid from the north-west corner to the south-east corner, moving only east or south. Some crossroads are flooded. How many dry routes are there? On a small map you fill in a table, one cell at a time. On a map 100,000 by 100,000 with 2,000 flooded crossroads, the table has ten billion cells.
>
> The flooded points are few, so count with them instead: subtract each path's *first* flooded point. The work depends on the number of floods, not on the size of the city.

### The picture: the first puddle you step in

> [!picture] Blame each wet route on its first puddle
> Every wet route has one first puddle. Count routes to that puddle that stayed dry until then, then all ways onward to the goal. Each wet route is blamed exactly once.
>
> | On the walk | In the program |
> |---|---|
> | a route | a right/down lattice path |
> | a puddle | a blocked cell |
> | first puddle on a route | the one the path hits earliest |
> | dry routes to puddle `i` | `first[i]` |
> | the goal | one extra "puddle" |

![A small grid with two blocked cells and the number of paths reaching each open cell.](img/blocked.svg)

### The idea in plain words

**Count dry routes to each blocked cell, then reuse them.** All routes to cell `i` are a binomial. From that, remove those that hit an earlier blocked cell `j` first: `first[j]` times the routes from `j` to `i`. What remains reaches `i` without stepping in water before. Treat the goal as the last cell, and its `first` value is the answer.

### A tiny example by hand

A 3 by 4 grid with floods at row 1 column 3 and row 2 column 2.

> [!pause] Before the table: predict
> Fill the dry-route counts by hand. Which cells are zero?

{{trace: CMB-02/grid.trace.md}}

The goal has one route: down, down, then right three times. Ten routes in all, three blamed on the first flood, six on the second.

### The precise version

**Routes between cells.** From `(r1, c1)` to `(r2, c2)` with `r2 >= r1` and `c2 >= c1`: `C(dr + dc, dr)`.

**Recurrence.** Sort blocked cells by row then column, and append the goal. For each `i`:
`first[i] = paths(start, i) - sum over j < i of first[j] * paths(j, i)`.

{{code: CMB-02/grid.teach.cpp region=solve}}

Rules to remember:

1. **Sort first,** so that any cell that can reach `i` comes before `i`.
2. **A pair that cannot reach each other contributes zero.** The binomial must return `0` for negative moves.
3. **Keep the result non-negative** after subtraction.
4. **The answer is** `first[goal]`**.**

### Why it works

**In one breath.** Each route that reaches `i` either is dry before `i`, or has exactly one first blocked cell `j` before it.

**Proof.** Split the routes from start to `i` by their first blocked cell on the way, excluding `i` itself. A route with no such cell is counted by `first[i]`. Otherwise it has a unique first cell `j`: its part up to `j` is dry, counted by `first[j]`, and its part from `j` to `i` is any path. These classes are disjoint and cover all routes, so `paths(start, i) = first[i] + sum first[j] * paths(j, i)`. Rearranging gives the formula. The sorted order makes every needed `first[j]` ready.

**Check on the tiny example.** `first` for the two floods is `1` and `2`; the goal gets `10 - 1x3 - 2x3 = 1`. ✓

### What it costs

`O(K^2 + H + W)` for `K` blocked cells: sorting, a table of factorials up to `H + W`, and a double loop. With `K = 2000` that is two million steps. The plain grid DP costs `O(H W)`, which wins when the grid is small and crowded.

| situation | method |
|:---|:---|
| `H W` up to about `10^7` | grid DP |
| large grid, `K` up to a few thousand | this section |
| one or two blocked cells | total minus products, by hand |

### Example problem E1: the flooded streets

> **Problem.** Count right/down routes from `(1,1)` to `(H,W)` avoiding `K` blocked cells, modulo `10^9 + 7`.
>
> Limits: `1 ≤ H, W ≤ 10^5`, `0 ≤ K ≤ 2000`, blocked cells distinct and not the start or goal.
>
> Example: `3 4`, floods `(1,3)` and `(2,2)` gives `1`.

**Plan.** Sort, then the recurrence.

**Testing.** The program was compared with the plain DP on random grids up to `8 x 8`, shuffling the order of the blocked cells.

**Contest version.** The same loop, skipping cells that lie to the right.

{{code: CMB-02/grid.contest.cpp region=snippet}}

**Why the single test is enough.** After sorting, `p[j]` has a row no larger than `r`. Only its column needs checking.

### One blocked cell, by hand

For a single blocked cell `(r, c)` in an `H x W` grid, the answer is `C(H+W-2, H-1) - paths(start, cell) * paths(cell, goal)`. In a 3 by 3 grid with the centre blocked: `6 - 2 x 2 = 2`.

For two cells, inclusion–exclusion says: all, minus through `A`, minus through `B`, plus through both. That agrees with the first-blame method, but grows as `2^K` if used for many cells. Blaming the first cell is the same idea reorganised into `O(K^2)`.

### Worked example: two routes that never meet

Two couriers walk from the top left to the bottom right of a 3 by 3 grid. Except at start and goal they may not meet. How many pairs of routes are there?

One must begin to the right and the other downwards. So look at the starts `(1,2)` and `(2,1)`, and at the ends `(2,3)` and `(3,2)`. The upper courier goes from `(1,2)` to `(2,3)`: 2 routes. The lower one from `(2,1)` to `(3,2)`: 2 routes. That gives 4 pairs, but in some they meet.

Now the trick. If two routes meet, let them **exchange the rest** after the first meeting point. Out comes a pair in which the upper courier ends at `(3,2)` and the lower one at `(2,3)`. In the other direction every such crossed pair must meet somewhere, and swapping gives a pair of the first kind. So there are as many bad pairs as crossed pairs: `1 · 1 = 1`.

`2 · 2 - 1 · 1 = 3`. ✓ In general: `N(a1, b1) · N(a2, b2) - N(a1, b2) · N(a2, b1)`.

For a 4 by 4 grid: `6 · 6 - 4 · 4 = 20`. If the cell `(2,2)` is flooded, the four numbers are `3, 3, 1, 1`, and `9 - 1 = 8` pairs remain. The numbers `N` may come from any method, from the plain table as well as from this lesson's sum over obstacles.

For three or more couriers the same formula becomes a determinant. It is called the **Lindström–Gessel–Viennot lemma**. The exchange idea is worth more than the name: turn bad pairs into pairs that are easy to count.

### Table or formula?

| grid | flooded cells | method | steps |
|:---|:---|:---|:---|
| `1,000 x 1,000` | any number | table | 1 million |
| `10^5 x 10^5` | 2,000 | sum over cells | 2 million plus factorials |
| `10^5 x 10^5` | 0 | one binomial | constant |
| 10 rows, `10^9` columns | a few | matrix powers between them | about `10³ · 30` each |

The last row is easily overlooked. If the grid is narrow and very long, each column step is a fixed matrix. Only at the columns with floods do you have to stop.

### Worked example: routes with a lower price

Sometimes flooded streets are not forbidden, but cost one coin each, and the courier has 1 coin. In the topic's example with floods at `(1,3)` and `(2,2)` count the routes by the number of coins. Use a second index: `first[j][c]` is the number of routes to flood `j` that have paid `c` coins before. Or use the plain table with two numbers in every cell: "no coin used" and "one coin used". On a flooded cell the first number moves over to the second one, and the old second is lost.

That is a general method. "Forbidden" becomes "allowed `k` times" as soon as you add a small counter to the state.

### Where the picture breaks

> [!picture] Where the puddle method stops helping
> The method needs every step to move forward.
>
> | The picture says | What to remember |
> |---|---|
> | moves are only east or south | with all four moves there are infinitely many walks |
> | every path between two points is a binomial | diagonal moves or walls change the count |
> | floods are few | with many floods the grid DP is better |
> | each route has a first puddle | you also need the order, so sorting by row then column matters |

### Mistakes and misconceptions

> [!watch] Not sorting the cells
> With floods given in the order `(2,2)` then `(1,2)`, the formula for `(2,2)` misses the earlier cell and overcounts.

> [!watch] Subtracting paths to j without "first"
> Using `paths(start, j) * paths(j, goal)` for every `j` removes routes through two floods twice. On a 1 by 5 strip with floods at columns 2 and 4 it gives `-1`.

> [!watch] A negative result after the modulus
> Total 3, blocked 5, both already reduced: the difference is -2, and C++ prints it. The true value is `MOD - 2`. Add the modulus after each subtraction.

> [!watch] A table of factorials that is too small
> In a grid of 1000 by 1000 a path has 1998 steps, so you need `1998!`. A table up to 1000 is read outside its end. The size is `H + W`.

> [!watch] A blocked start or goal
> If the goal is blocked, the last line of the recurrence still computes the number of paths to it. If the start is blocked, no path exists either. Test both cells first, and print 0.

> [!watch] Using coordinates instead of differences
> From (1, 1) to (3, 4) you go 2 down and 3 right: `C(5, 2) = 10`. With the coordinates themselves you compute `C(7, 3) = 35`. Subtract the start from the goal first, also between two blocked cells.

> [!watch] Subtracting for a cell that cannot be reached
> From (1, 3) you cannot go to (2, 2), since that would mean going left. The binomial gets the difference -1. If your function does not return 0 for it, it reads outside the table or adds a wrong term. Test both differences.

### Check yourself

**1. Predict.** Routes in a 1 by 5 strip with one flood in the middle?

<details class="answer">
<summary>Only one path exists</summary>

`0`, since the only route passes through it.

</details>

**2. True or false.** The answer does not depend on the order of the input cells.

<details class="answer">
<summary>After sorting</summary>

True: the program sorts the cells first, so each one is handled after all cells that can lie before it.

</details>

**3. Find the bug.** The loop runs `j <= i`.

<details class="answer">
<summary>What does j = i add?</summary>

For `j = i` it subtracts `first[i]` times one way from itself, before the value is finished. Only blocked cells **before** `i` may count: `j < i`.

</details>

**4. What changes if...** you must pass through a cell instead of avoiding it?

<details class="answer">
<summary>Split the path</summary>

Multiply the ways to the cell by the ways from it to the goal. Every way to it can be continued in each possible manner.

</details>

**5. Compute by hand.** 3 by 3 with `(2,2)` blocked.

<details class="answer">
<summary>Use one-cell formula</summary>

`6 - 2 x 2 = 2`.

</details>

**6. Explain it back.** Why is each wet route counted once?

<details class="answer">
<summary>Uniqueness</summary>

A route has exactly one first flooded cell, so it belongs to exactly one class.

</details>

### Worked example: three floods by hand

Take a 4 by 4 grid with floods at `(2,2)`, `(3,3)` and `(4,2)`. All routes: `C(6, 3) = 20`.

| cell | routes from start | minus earlier floods | first |
|:---:|:---:|:---|:---:|
| (2,2) | 2 | none | 2 |
| (3,3) | 6 | 2 x 2 | 2 |
| (4,2) | 4 | 2 x 1 (from (2,2): down 2, right 0) | 2 |
| goal (4,4) | 20 | 2 x 6 + 2 x 2 + 2 x 1 | 2 |

The routes from `(2,2)` to the goal are `C(4, 2) = 6`, from `(3,3)` they are `C(2, 1) = 2`, and from `(4,2)` only `1`. So the answer is `20 - 12 - 4 - 2 = 2`.

Note that `(3,3)` cannot reach `(4,2)`, which lies to its left, so it is not subtracted there. Two dry routes remain, and you can find them by eye: both go along the top row or down the left column first.

### Why the order matters

The formula for cell `i` reads `first[j]` for every earlier `j` that can reach it. Sorting by row, then column, puts every cell after all cells that are above it or to its left in the same row. Sorting by column first would work too. Sorting by the sum `r + c` also works. Any order that respects "reachability" is fine.

### The limits of the method

With `K = 10^5` floods, the double loop needs `10^10` steps. Faster methods exist using divide and conquer on the grid, but they are far beyond this level. For competition problems of this kind, `K` is usually at most a few thousand, and that limit is your clue to use this method.

### Change one thing

Require routes that step in **exactly one** puddle. Predict how to compute it. For each cell `i`, multiply `first[i]` by the number of dry routes from `i` to the goal, computed by running the same method backwards.

### Variants and extensions

- **Catalan paths** are a blocked half-plane, handled by reflection instead.
- **Counting paths through several required cells** multiplies binomials in order.
- **Cells with values.** Counting paths has a formula. The best sum along a path has none, so it needs a table over the grid ([[DP-01.07]]).
- **The same first-bad-event idea** counts strings avoiding patterns.

### What to practise next

- Draw a 4 by 4 grid with two floods and check both methods.
- Extend the program to count paths through a given cell.
- Then try the practice pack.

### Quick recap

- Sort blocked cells; add the goal.
- `first[i] = paths - sum first[j] * paths(j, i)`.
- `O(K^2)`, independent of grid size.
- Use `0` for unreachable pairs.

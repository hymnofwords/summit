---
id: DP-06.03
title: "Counting paths through obstacles by inclusion–exclusion (Grid 2)"
level: L5
hard: false
prereqs: [DP-06.02]
cues: ["grid paths with blocked cells", "huge grid few obstacles", "count paths avoiding cells", "first blocked cell", "binomial coefficients mod p", "H and W up to 100000"]
---

> [!story] The courier and the roadworks
> A courier drives from the top-left corner of a city to the bottom-right, always moving right or down. The city is 100,000 blocks by 100,000 blocks. A few hundred junctions are closed. How many routes are open?
>
> Filling a table of ten billion cells is out of the question. But there are only a few hundred closures, and counting routes between two points of an empty city takes one formula.

With a big empty grid and few obstacles, turn the table inside out: the states are the **obstacles**, not the cells.

### The picture: blaming the first closure

> [!picture] Every blocked route has one first offender
> A route that hits closures hits some closure first. Count the bad routes by grouping them by that first one, so no route is counted twice.
>
> | In the city | In the program |
> |---|---|
> | all routes from start to a junction | a binomial coefficient |
> | routes whose first closure is here | `first[i]` |
> | those that had an earlier closure | subtracted |
> | the goal | listed as the last "closure" |
> | open routes | `first[goal]` |

![A four by four grid with two closed cells; a surviving route runs along the top and right edges.](img/grid.svg)

### The idea in plain words

**Start with all routes to the obstacle. Remove those that hit an earlier obstacle first.** A route reaching obstacle `i` either meets no other obstacle before it, or has a first one `j`. The routes through `j` first and then to `i` number `first[j]` times the free routes from `j` to `i`.

Treat the destination as one more obstacle. Its "first" count is the number of routes that reach it without touching a real obstacle.

### A tiny example by hand

A 4 by 4 grid with closures at `(2,2)` and `(3,3)`.

> [!pause] Before the table: predict
> How many routes reach `(3,3)` when `(2,2)` is open? How many of those passed through `(2,2)`?

{{trace: DP-06/grid.trace.md}}

The free counts come from the formula. `(2,2)` is reached in 2 ways. `(3,3)` is reached in 6 ways, of which `2 * 2 = 4` pass through `(2,2)`, leaving 2. The goal has 20 routes, minus 12 through `(2,2)` first, minus 4 through `(3,3)` first: 4 open routes.

### The precise version

**Free routes.** From `(r1,c1)` to `(r2,c2)` with `r2 >= r1` and `c2 >= c1`: you make `dr = r2 - r1` down moves and `dc = c2 - c1` right moves in any order, so there are `C(dr + dc, dr)` routes.

**Sort** the obstacles by row, then column. Any obstacle that can precede obstacle `i` sorts before it.

**Recurrence.**
`first[i] = ways(start, i) - sum over j before i with pos j <= pos i of first[j] * ways(j, i)`.

{{code: DP-06/grid.teach.cpp region=solve}}

Rules to remember:

1. **Sort first,** so every predecessor is computed.
2. **Only** `j` **above and left of** `i` can precede it: check both coordinates.
3. **The goal is the last entry,** and it sorts last.
4. **Precompute factorials up to** `H + W` and their inverses.
5. **Keep residues non-negative** after subtraction.

### Why it works

**In one breath.** Every route to `i` that touches an earlier obstacle touches exactly one of them first.

**Proof.** Let `R` be all routes from the start to `i`. Partition those meeting an obstacle before `i` by the first such obstacle `j`. These classes are disjoint, because "first" is unique, and their union is the set of routes to remove. A route in class `j` consists of a route to `j` meeting no earlier obstacle, counted by `first[j]`, followed by any route from `j` to `i`, counted by the binomial. The choices are independent, so the class size is the product. So `first[i] = |R| - sum of the class sizes`.

**Why sorting is enough.** If `j` can precede `i` on a monotone path, `j` has row `<=` and column `<=`, so it sorts before `i` in (row, column) order.

**Check on the tiny example.** `first[goal] = 20 - 2 * 6 - 2 * 2 = 4`. ✓

### What it costs

`O(H + W)` for factorials, then `O(n^2)` for `n` obstacles. With `n = 3000` that is about 4.5 million terms, fast. The grid size enters only through the factorial table, so `H, W` may be `10^5` or `10^6`.

| method | time | when |
|:---|:---|:---|
| fill the grid | `O(H W)` | `H W <= 10^7` |
| obstacle DP | `O(H + W + n^2)` | few obstacles |

### Binomials modulo a prime

`C(a+b, a) = (a+b)! / (a! b!)`. Under a prime modulus `M`, dividing means multiplying by an inverse, and by Fermat's little theorem `x^-1 = x^(M-2)`.

Compute all factorials once. Compute the inverse of the largest one by fast exponentiation. Then walk downward with `inv[i-1] = inv[i] * i`. That gives every inverse factorial for the price of one exponentiation.

This works because `M = 10^9 + 7` is larger than `H + W`, so no factorial is divisible by `M`. With a small modulus, this method fails; see [[NT-05]] for Lucas' theorem.

### Example problem E1: the courier

> **Problem.** On an `H x W` grid, count monotone paths from `(1,1)` to `(H,W)` avoiding `n` given cells, modulo `10^9 + 7`.
>
> Limits: `1 ≤ H, W ≤ 10^5`, `0 ≤ n ≤ 3000`; the two corners are never blocked.
>
> Example: a `3 x 3` grid with cell `(2,2)` blocked has `2` routes.

**Plan.** Add the goal to the list, sort, apply the recurrence.

**Testing.** The program was compared with a plain grid DP on grids up to 8 by 8, with no obstacles, single rows and clustered closures.

**Contest version.**

{{code: DP-06/grid.contest.cpp region=snippet}}

### Worked example: a forced waypoint

Some questions ask for routes that **must** pass through a cell. That needs no subtraction: multiply the routes to the cell by the routes from it. To require cells `A` then `B` in order, multiply three binomials. To require at least one of `A` or `B`, add the two counts and subtract those through both: `through A + through B - through A and B`.

On the 4 by 4 grid: through `(2,2)` is `2 * 6 = 12`, through `(3,3)` is `6 * 2 = 12`, through both is `2 * 2 * 2 = 8`. At least one: `16`. Open routes: `20 - 16 = 4`, matching the recurrence.

### Why not full inclusion–exclusion?

The classic formula sums over every subset of obstacles with alternating signs: `2^n` terms. The first-obstacle grouping gets the same number with `n^2` work, because the order along a path is fixed. When a problem gives no such order, as in "numbers divisible by none of these primes", the subset form is the right tool. See [[CMB-04]].

### Worked example: exactly one closure on the way

Take the 4 by 4 grid with the cells `(2,2)` and `(3,3)`. There are `C(6, 3) = 20` routes in all.

- Through `(2,2)`: `2 · C(4, 2) = 12`. Through `(3,3)`: also 12.
- Through both: `2 · 2 · 2 = 8`.
- Through none: `20 - 12 - 12 + 8 = 4`.
- Through exactly one: `12 + 12 - 2·8 = 8`.

Together `4 + 8 + 8 = 20`. ✓

For "at most `k` closed cells", as in a game where each closed cell costs a life, give the DP a second index: the number of routes to obstacle `i` that have met exactly `j` obstacles so far. That costs `n² · k` steps. For `n = 2,000` and `k` up to 20 it is still fast.

### Where the picture breaks

> [!picture] Where the first offender stops being unique
> The method needs a direction of travel.
>
> | The picture says | What to remember |
> |---|---|
> | routes only go right or down | with four directions, paths can revisit, and counting is a different problem |
> | counting free routes is one formula | with diagonal moves or bounds, the formula changes |
> | few closures | with `10^6` obstacles, the square cost is too slow |
> | first is unique | because a route visits the cells in one order |

### Mistakes and misconceptions

> [!watch] Looking only at the rows
> With closures at (1, 3) and (2, 2), the first has the smaller row. But from column 3 no route leads back to column 2. The formula asks for a binomial with a negative number and reads outside the table, or invents routes. Test that the column does not decrease.

> [!watch] Negative remainders
> Subtracting may give -5, and in C++ `-5 % M` stays -5. If the next step multiplies it, the sign spreads. Write `((a - b) % M + M) % M`, or add `M` once if both numbers are already reduced.

> [!watch] A factorial table that ends too early
> In a grid with 4 rows and 4 columns the route has 6 steps, so you need `6!`. A table up to `max(H, W) = 4` is too short. Compute the factorials up to `H + W`.

> [!watch] Dividing remainders with `/`
> Modulo 7, `C(4,2)` is `24 / 4 = 6`. But `24` is stored as 3, and `3 / 4` is 0 in whole numbers. Multiply by the inverse: the inverse of 4 modulo 7 is 2, and `3 · 2 = 6`.

> [!watch] A blocked start or goal
> If the start is closed, there is no route at all. The formula still counts from the start and gives a positive number. Read whether the statement excludes this. If it does not, test both ends first and print 0.

> [!watch] Off-by-one between 0- and 1-based cells
> From cell (1, 1) to (3, 3) there are 2 moves down and 2 to the right: `C(4, 2) = 6`. If you put in the coordinates themselves, you get `C(6, 3) = 20`. With cells from 0 the same formula would be right. Always subtract the start from the goal.

> [!watch] Subtracting all routes through each closure
> In the example 20 routes lead to the goal, 12 through (2,2) and 12 through (3,3). `20 - 12 - 12 = -4` cannot be right: 8 routes pass both and were removed twice. Subtract only the routes that meet a closure **first** there: `20 - 12 - 4 = 4`.

### Check yourself

**1. Predict.** Routes on an empty `3 x 3` grid?

<details class="answer">
<summary>Two down, two right</summary>

`C(4,2) = 6`: there are 4 moves, and you choose which 2 of them go down.

</details>

**2. True or false.** Every obstacle contributes a subtraction for every other one.

<details class="answer">
<summary>Order</summary>

False. Only closures above and to the left, or in the same row or column before it, can lie on a route to it.

</details>

**3. Find the bug.** `first[i] -= ways(j, i);`

<details class="answer">
<summary>What is being removed?</summary>

The routes through `j` first: `first[j] * ways(j, i)`.

</details>

**4. What changes if...** moves may be diagonal too?

<details class="answer">
<summary>Free count</summary>

The binomial becomes the Delannoy number, because the number of moves is no longer fixed. The subtraction over the first obstacle stays the same.

</details>

**5. Compute by hand.** `3 x 3` grid with `(2,2)` blocked.

<details class="answer">
<summary>6 minus 2 x 2</summary>

`2`: all 6 routes minus the `2 · 2 = 4` through the middle.

</details>

**6. Explain it back.** Why sort by row then column?

<details class="answer">
<summary>Predecessors first</summary>

A route only goes down and right. So everything that can come before `i` has a smaller row, or the same row and a smaller column.

</details>

### Worked example: three closures in a line

Take a `3 x 4` grid with closures at `(1,3)` and `(2,2)`, goal `(3,4)`. Sorted order: `(1,3)`, `(2,2)`, goal.

`first[(1,3)] = ways` from `(1,1)`: zero down, two right, so 1.

`first[(2,2)]`: one down, one right gives 2 routes. `(1,3)` has column 3, larger than 2, so it cannot precede. `first = 2`.

Goal: all routes are `C(5, 2) = 10`. From `(1,3)` to the goal: two down, one right, `C(3,1) = 3`, times `first = 1`. From `(2,2)`: one down, two right, `C(3,1) = 3`, times `first = 2`. The result is `10 - 3 - 6 = 1`.

The one open route goes down twice first, then right three times. A quick sketch confirms it, and such a sketch is worth making whenever an answer looks odd.

### What the recurrence computes for each obstacle

`first[i]` has a meaning of its own: the number of routes from the start to obstacle `i` that are clean up to that point. So it also answers "how many open routes reach cell `X`?" Add `X` to the list as a pretend obstacle and read its value, as long as nothing else depends on it, or compute it last.

For several targets, compute real obstacles first, then each target with one `O(n)` pass over them. The targets never subtract from one another.

### Larger grids and other moves

If `H` and `W` reach `10^12`, factorial tables are impossible, but `C(n, k)` with small `k` can be computed as a product of `k` terms. If only one side is large, the binomial has a small second argument and the method still works.

Moves "up to three cells right or down" replace the binomial with another free-space count. The structure of the proof, first offender then free continuation, is unchanged. That is the part to remember.

### Change one thing

Cells are not closed but carry a toll, and you want the number of routes that avoid exactly `k` of them. Predict: add a dimension, `first[i][t]` for the number of routes whose `t`-th closure is `i`. The work grows by a factor of `k`.

### Variants and extensions

- **Staying below a diagonal.** A line is an endless row of obstacles. Reflect the path at the line instead of listing them ([[CMB-05.03]]).
- **A small modulus.** If `p` is smaller than the grid, factorials contain the factor `p`. Use Lucas' theorem for the binomials ([[NT-05.02]]).
- **Matrix power** when the grid is narrow and long.
- **Obstacle DP on a DAG** of checkpoints in other shapes.

### What to practise next

- Compute the 4 by 4 example by hand.
- Write factorials and inverses from memory.
- Continue with permutations and signs.

### Quick recap

- Free routes are a binomial.
- Group bad routes by their first obstacle.
- The goal is the last obstacle.
- `O(n^2)` after factorials.

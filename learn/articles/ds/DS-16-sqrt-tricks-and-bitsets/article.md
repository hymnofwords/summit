## The 60-second version

**Sqrt tricks and bitsets** are five ways to beat a too-slow loop when no tree structure fits. Two reorder offline questions. One packs 64 yes-or-no answers into a word. Two split the work at a threshold.

1. **Changes mixed with range questions, all known ahead.** Sort by (block of l, block of r, time) with blocks of `n^(2/3)` ([[DS-16.01]]).
2. **Questions on tree paths.** Write each vertex on entry and on exit, toggle as the window moves, add the LCA by hand ([[DS-16.02]]).
3. **Reachability and subset sums.** OR whole rows. Split copies into bundles of 1, 2, 4 and the rest ([[DS-16.03]]).
4. **A small shape in a big grid.** Shift rows so the cells line up, then AND them ([[DS-16.04]]).
5. **Updates and questions on a graph's neighbours.** Vertices with degree above `√(2m)` keep a board ([[DS-16.05]]).
6. **Adding is easy but removing is hard.** Let the right end grow, add the short left part for each question, and roll it back ([[DS-16.06]]).

### One-minute example

A path from hut 4 to hut 6 in a tree of six huts. The tour writes each hut twice. The stretch between the right positions contains a detour hut twice and each path hut once. Toggling cancels the detour. Add the meeting point, and the path is exactly the set of vertices in the window. Now ordinary Mo's algorithm can answer it.

### What ties these together

In each method you stop redoing work by choosing what to remember. Mo remembers a window. A bitset remembers 64 facts in one place. A hub remembers a count. The price is the same question each time: what changes when one small thing happens? If the answer costs about `√n` or `n / 64`, the method is worth it. Read the limits first. If `n` is 10^5, `n√n` is about 3·10^7, `n^(5/3)` is about 2·10^8 and `n²` is 10^10.

## Use this when

- The statement gives **all questions and changes in advance**, and they ask about a range.
- Questions ask about a **path in a tree** and the statistic cannot be merged.
- You see **n around 5,000 and reachability** between many vertices.
- **Limited copies** of weights, and totals up to about 10^5.
- A **grid of bits**, with a shape or corners to count.
- A graph where a few vertices have **huge degree** and you must update and ask about neighbours.

Choose something else when questions are encrypted with the previous answer. Then nothing can be sorted. Choose a segment tree when the statistic merges. Choose a sparse table for static minima.

**The window state is a maximum or a union,** so it cannot forget an element, but it can undo the last steps ([[DS-16.06]]).

### Recognition clues

| Statement says | Move | Lesson |
|---|---|---|
| "change one value, then ask about a range", all given | Mo with time | [[DS-16.01]] |
| "on the path between u and v", "how many different" | tour, toggle, Mo | [[DS-16.02]] |
| "which vertices can reach", "many pairs" | bitset rows or 64-token sweeps | [[DS-16.03]] |
| "each weight at most c times" | binary bundles and a shift | [[DS-16.03]] |
| "count places where the pattern fits" | shift and AND | [[DS-16.04]] |
| "rectangle or square with marked corners" | AND two rows | [[DS-16.04]] |
| "friends of v", updates on vertices, sparse graph | degree split | [[DS-16.05]] |
| "count triangles" | orient by degree | [[DS-16.05]] |

### Map of the article

| Lesson | What you get |
|---|---|
| [[DS-16.01]] | Time as a third pointer, the `n^(2/3)` block, a swap that undoes |
| [[DS-16.02]] | The two tour cases, toggling, path counts |
| [[DS-16.03]] | Closure rows, batched pair questions, bounded subset sums with a recipe |
| [[DS-16.04]] | Stamp matching, squares by shifting, edge masks |
| [[DS-16.05]] | Boards for hubs, the cost bound, triangles |
| [[DS-16.06]] | Growing windows, a log of old contents, the mirrored version |

Read .01 before .02. The last three stand alone. For the older versions of these ideas see [[DS-11.04]], [[DS-11.02]] and [[BITS-03.04]].

## When you're stuck on a problem like this

1. **Ask what is known ahead.** If all operations are given, reordering is on the table.
2. **Ask what one change touches.** One element in a window? One vertex's neighbours? One row of bits?
3. **Look at the limits.** 5,000 vertices and reachability means bitsets. 10^5 and paths means Mo on the tour.
4. **Check that add and remove are cheap.** If they cost a logarithm, look for a counting structure that is flat.
5. **Find the small side.** Few heavy vertices, few colours with many cells, few distinct weights. Split on that.
6. **Write the slow program first.** A walk along the path or a cell-by-cell count is short, and it catches the edge bugs.
7. **Test the shapes that break things:** a chain, a star, all values equal, one row, one vertex.

## Cheat card

| You want | You write |
|---|---|
| Mo with changes | sort by `(l/B, r/B, t)`, `B = n^(2/3)`, total `n^(5/3)` |
| Turning time | swap the stored value with `a[pos]`; fix counts if `pos` is inside |
| Path u to v, u entered first | `[tin u, tin v]` if u is the LCA, else `[tout u, tin v]` plus LCA |
| Path window | toggle by a membership bit |
| Closure | `row[v] = v` OR children, reverse topological order, DAG only |
| 64 pair questions | one word per vertex, push along topological order |
| Copies c | bundles 1, 2, 4, ..., leftover |
| One bundle of weight w | `can \|= can << w` |
| Recipe | first bundle to reach each total: `fresh = shifted & ~old` |
| Shape at column c | `AND` of `row >> j` (or `~row >> j`), then mask `c <= C - w` |
| Squares | `both = a AND b; both & (both >> (b - a))` |
| Degree split | heavy if `deg > √(2m)`; toggles tell hubs, light vertices look |
| Triangles | orient low degree to high, stamp out-neighbours |

**Numbers to remember.** For `n = 10^5`: `n^(2/3)` is about 2,154, `√n` about 316, `n / 64` about 1,563 words.

**The three most common bugs.** Applying a change without checking the window. Forgetting the LCA in the tour case. Forgetting the right-edge mask in a grid shift.

**Snippets.** `mo_with_updates`, `path_range`, `reach_counts`, `reach_pairs`, `best_total`, `count_stamp`, `count_squares`, `Lamps`, `count_triangles`.

### Practice assignment · Six problems

Six original tasks cover the lessons. Task 01 is open. Solve the others with the lesson closed, then compare. Each has starter files and a local checker in the practice folder. Run `node check.mjs 01` there.

#### 01 · Pairs on the shelf

A shelf holds `n ≤ 100,000` labelled jars. There are `q ≤ 100,000` operations. `1 p x` relabels jar `p` to `x`. `2 l r` asks how many labels appear **exactly twice** among jars `l` to `r` at that moment. Labels are 1 to 200,000 and jars are numbered from 1. Input `n q`, the labels, then the operations.

```input
4 4
5 5 7 7
2 1 4
1 3 5
2 1 4
2 3 4
```

```output
2
0
0
```

The first question sees 5 5 7 7, so both labels appear twice. After jar 3 becomes 5 the next question sees 5 5 5 7, where nothing appears exactly twice.

<details class="answer">
<summary>Hint</summary>

Only the statistic differs from the lesson. Update the tally before and after changing the count. See [[DS-16.01]].

</details>

<details>
<summary>02 · Even flags on the trail</summary>

Huts form a tree and each flies one colour, numbered 0 to n-1. For each pair print how many colours appear on an **even** number (2 or more) of huts on the path, both ends included. Input `n q`, the colours, `n-1` edges and `q` pairs, `n, q ≤ 100,000`.

```input
5 3
0 1 0 1 1
1 2
2 3
3 4
3 5
1 3
1 4
4 5
```

```output
1
2
1
```

The path 1 to 3 has colours 0, 1, 0, so one colour is even. The path 1 to 4 has two colours, twice each.

<details class="answer">
<summary>Hint</summary>

Toggle each vertex with a membership bit, and tally even counts above zero. Do not forget the LCA. See [[DS-16.02]].

</details>
</details>

<details>
<summary>03 · Through the lighthouse</summary>

A directed network has no cycles. Each query `s t u` asks whether some route from `s` to `t` visits `u`. A vertex always reaches itself. Count the queries answered yes. Input `n m q`, `m` edges, `q` queries, `n ≤ 5,000`, `m, q ≤ 20,000`.

```input
4 3 3
1 2
2 3
1 4
1 3 2
1 3 4
1 1 1
```

```output
2
```

Routes are 1 to 2 to 3 and 1 to 4. From 1 to 3 you can pass 2 but not 4. The query 1 1 1 is true because a vertex reaches itself. So the answer is 2.

<details class="answer">
<summary>Hint</summary>

A route through u is a route s to u followed by u to t. Ask both pairs together, 64 at a time. See [[DS-16.03]].

</details>
</details>

<details>
<summary>04 · Two vans</summary>

Parcels come in `k ≤ 100` kinds with a weight (1 to 1,000) and a number of copies (0 to 1,000). The total weight is at most 200,000. Every parcel goes into one of two vans. Print the smallest difference of van weights. Input `k` then `weight copies` lines.

```input
2
5 3
7 2
```

```output
1
```

Three fives and two sevens total 29. One van can take 14, so the difference is 1.

<details class="answer">
<summary>Hint</summary>

Find the largest total not above half. Binary bundles, then shift. See [[DS-16.03]].

</details>
</details>

<details>
<summary>05 · Right-angle beacons</summary>

In a grid of `#` and `.` count triples of black cells `(r,c)`, `(r,c+d)`, `(r+d,c)` with `d ≥ 1`. Rows and columns are at most 1,500. Input `R C`, then the rows.

```input
3 3
##.
##.
#..
```

```output
2
```

The two triples are at corner (0,0) with d=1 and at corner (1,0) with d=1.

<details class="answer">
<summary>Hint</summary>

Fix the top row and the bottom row. The gap is d. One row needs two bits, d apart. See [[DS-16.04]].

</details>
</details>

<details>
<summary>06 · Neighbours' savings</summary>

`n` people form `m` friendships and start with savings 0. `1 v x` adds `x` to v's savings (`x` may be negative). `2 v` prints the total of the savings of v's friends. `n, m, q ≤ 100,000` and `|x| ≤ 10^6`. Input `n m q`, friendships, operations.

```input
4 4 7
1 2
1 3
1 4
2 3
1 2 10
1 3 5
2 1
2 2
1 2 -3
2 1
2 4
```

```output
15
5
12
0
```

Person 1 has friends 2, 3 and 4. After adding 10 to person 2 and 5 to person 3 the answer for 1 is 15.

<details class="answer">
<summary>Hint</summary>

Hubs keep a sum. An update tells the heavy neighbours only. Use 64-bit totals. See [[DS-16.05]].

</details>
</details>

### Where to return if you get stuck

| If this went wrong | Go back to |
|---|---|
| A changed jar gives an old answer | [[DS-16.01]] |
| A path count is off by one vertex | [[DS-16.02]] |
| A route through a waypoint is missed | [[DS-16.03]] |
| A grid count is too large at the edge | [[DS-16.04]] |
| A hub answer is stale or too slow | [[DS-16.05]] |

### Book shelf

| Book | Where | What to read |
|---|---|---|
| Guide to CP | [[book:GCP:128\|§8.1 (p. 115)]] | Bit-parallel distances, grids, reachability |
| Guide to CP | [[book:GCP:272\|§15.1 (p. 263)]] | Block structures, two-method splits, parameter tuning |
| Matters Computational | [[book:ARN:35\|§1.9 (p. 23)]] | A machine word as a set |
| Matters Computational | [[book:ARN:176\|§4.6 (p. 164)]] | A bit-array class |

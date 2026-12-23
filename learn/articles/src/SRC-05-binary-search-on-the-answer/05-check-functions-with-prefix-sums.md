---
id: SRC-05.05
title: "Check functions with prefix sums"
level: L3
hard: false
prereqs: [SRC-05.04]
cues: ["check function with prefix sums", "binary search with prefix sums", "2D prefix sums in a check", "smallest square with enough items", "generalised binary search", "find where a monotone function changes", "binary search for every start", "OR of a window changes few times", "check is a graph search", "bottleneck connectivity", "binary search plus connectivity", "count windows with sum at least T", "make the check cheap", "per-bit prefix counts"]
---

> [!story] The garden club's tally cards
> The garden club has a plot divided into a grid of beds, four rows by five columns. Some beds have a flower. The council will give a prize to the smallest **square** patch of beds that holds at least three flowers, and the club must name its side.
>
> Counting flowers in a patch bed by bed is slow, because the club wants to try many patches. So the club prepares one **tally card** for each corner of the grid: the card says how many flowers there are in the rectangle between the north-west corner of the garden and that corner. With four cards, the secretary can read off the number of flowers in *any* patch: the big rectangle, minus the strip above, minus the strip on the left, plus the corner that was taken off twice.

This is the last article of the topic, and it is about the *check*. Binary search on the answer is only as fast as its check. When the check must add up numbers over a stretch of data many times, **prefix sums** turn each such sum into a few lookups. Then the same idea reaches further: binary search can be used for *every start* of a window, and the check can be a full graph algorithm.

### The picture: four lookups for any rectangle

> [!picture] Tally cards at every corner
> The card at corner `(i, j)` holds `pre[i][j]`: the number of flowers in the rectangle from the north-west corner of the garden down to row `i` and across to column `j`. A patch is a difference of such rectangles. Take the big one that ends at the patch's south-east corner, remove the strip that lies above the patch, remove the strip on its left, and add back the small corner rectangle that was removed twice.
>
> | In the garden | In a program |
> |---|---|
> | a tally card at corner `(i, j)` | the table entry `pre[i][j]` |
> | "flowers in the rectangle to the north-west of this corner" | the prefix count of the top-left `i x j` block |
> | the patch of side `s` with its south-east corner at `(i, j)` | rows `i - s + 1 .. i`, columns `j - s + 1 .. j` |
> | reading four cards | `pre[i][j] - pre[i-s][j] - pre[i][j-s] + pre[i-s][j-s]` |
> | a larger patch holds at least as many flowers | the check is monotone in `s` |
> | the council's question for a side `s` | the check `someSquareHas(s)` |

![A grid with four rows and five columns. The target two by two square is shown equal to the big rectangle minus the strip above, minus the strip to the left, plus the corner that was removed twice.](img/garden.svg)

Here is the whole table for a small garden, and one patch read from four corners.

{{trace: SRC-05/prefix2d.trace.md}}

The patch in rows 2 and 3, columns 3 and 4 has `8 - 3 - 4 + 1 = 2` flowers. We can verify by looking at the grid: row 2 has flowers in columns 2 and 3, row 3 has them in columns 1, 2, 4 and 5. Columns 3 and 4 in rows 2 and 3 hold the flower at (2, 3) and the one at (3, 4): two.

### The idea in plain words

**Three tools, used together.**

1. **Binary search on the answer** ([[SRC-05.01]]): the answer is the side `s`, and "some square of side `s` has at least `T` flowers" flips from no to yes once.
2. **Prefix sums** ([[DS-02.01]] in one dimension, [[DS-05.01]] in two): after one pass to build the table, any rectangle sum costs `O(1)`.
3. **A cheap check**: with the table, the check for one `s` looks at each possible square once, with four lookups each: `O(nm)` per check, instead of `O(nm · s^2)` by counting flowers.

**Why the check is monotone.** Let `s < min(n, m)`. If some `s x s` square holds at least `T` flowers, then so does some `(s+1) x (s+1)` square: any square of side `s` fits inside a square of side `s + 1` that still lies in the grid (extend it by one row and one column, or the opposite way if it touches the south or east edge), and flowers are never negative, so the larger square holds at least as many. So the verdicts read no, ..., no, yes, ..., yes for `s = 1, ..., min(n, m)`.

**Generalised binary search.** The same idea works for a different shape of problem, from PAPS ([[book:PAPS:197|(PAPS §10.3.3)]]): there is a *monotone function* of the length of a window, and you want the place where it changes, for **every** starting position. With a fixed start `i`, let `f(j)` be a sum, an OR or a maximum over `a[i..j]`. It never decreases as `j` grows, so for any threshold, the first `j` where `f(j)` reaches it can be found by binary search. Prefix data makes `f(j)` an `O(1)` or `O(log)` lookup.

**A check that is itself a graph algorithm.** CP4 lists many combinations of this search with other algorithms ([[book:CP4-2:201|(CP4 Book 2, §8.7.1)]]). A clean example is **bottleneck connectivity**. Towns are joined by roads, each road has a weight, and we ask for the smallest `W` such that the first and last towns are connected by roads of weight at most `W`. The check for a given `W` is a connectivity test on the roads with weight at most `W`. More roads are allowed as `W` grows, so the verdicts flip once.

### A tiny example by hand

Take the array `2 0 3 1 4` with non-negative values, and count the windows (contiguous stretches) whose sum is at least `T = 5`. The prefix sums are `0, 2, 2, 5, 6, 10` (the entry `pre[j]` is the sum of the first `j` numbers). A window from `i` to `j - 1` has sum `pre[j] - pre[i]`.

For each start `i`, the prefix sums never go down, so the first index `j` with `pre[j] >= pre[i] + 5` can be found by binary search, and every later `j` works too.

- `i = 0`: need `pre[j] >= 5`. The first is `j = 3`, so windows ending at `j = 3, 4, 5`: 3 windows.
- `i = 1`: need `pre[j] >= 7`. The first is `j = 5`: 1 window.
- `i = 2`: need `>= 7`. First `j = 5`: 1 window.
- `i = 3`: need `>= 10`. First `j = 5`: 1 window.
- `i = 4`: need `>= 11`. None: 0 windows.

The total is 6. A direct count of all fifteen windows gives the same six: `2 0 3`, `2 0 3 1`, the whole array, `0 3 1 4`, `3 1 4` and `1 4`.

### The precise version

**Counting windows.** The function below does exactly that, for non-negative numbers.

{{code: SRC-05/snippets.cpp region=windows-at-least}}

`lower_bound` runs on `pre` from position `i + 1`, looking for the first value at least `pre[i] + T`. The window count for this start is the number of valid ends: `(n + 1) - j`. Prefix sums are non-decreasing **only** because the numbers are non-negative. With negative numbers the table is not sorted and the search is invalid.

**Changes of an OR.** For a fixed start `i`, the OR of `a[i..j]` can only gain bits as `j` grows. With values below `2^16`, it changes at most 16 times. For each of the 16 bits, binary search for the first `j` where that bit appears, using a table of how many of the first `j` numbers have the bit.

{{trace: SRC-05/ormax.trace.md}}

The table shows the example array of the book, and for each start where the OR changes. Start 2 has three changes: at `j = 2` the value is 4, at `j = 3` it becomes 6, and at `j = 7` it becomes 7. Every start has at most 3 changes here because the numbers are small. In general there are at most 16 changes.

{{code: SRC-05/snippets.cpp region=or-change-points}}

The function `changePoints(i)` does 16 binary searches, each with an `O(1)` check. That is about `16 log n` steps per start, and then the answers are sorted and merged. PAPS uses this to solve a problem about maximising a sum of the OR and the maximum of a window: with at most 16 distinct values of the OR per start, a problem that looked cubic becomes near-linear ([[book:PAPS:198|(PAPS §10.3.3, "Or Max")]]).

**A connectivity check.** Here is the bottleneck connectivity problem. The check is a union-find test over the roads with weight at most `W`; the search is a first-yes over `W`.

{{code: SRC-05/snippets.cpp region=bottleneck}}

On a small graph, here is what the check says for each limit.

{{trace: SRC-05/bottleneck.trace.md}}

For `W = 3, 4, 5` town 5 cannot be reached. At `W = 6` the roads 0-1, 1-4 and 4-5 (weights 4, 3, 6) make a path: yes. So the smallest limit is 6. A different tool for this specific question is a minimum spanning tree, whose largest edge on the path equals the answer ([[GR-05.07]]); the search shows that the technique does not depend on that special structure, and it still works when the check is a harder question.

### Why it works

**The prefix identity.** Define `pre[i][j]` as the number of flowers in rows `1..i` and columns `1..j`, with `pre = 0` on the zero row and zero column. Then the flowers in rows `a+1..b` and columns `c+1..d` equal `pre[b][d] - pre[a][d] - pre[b][c] + pre[a][c]`. The reason is counting by inclusion and exclusion: `pre[b][d]` counts everything up to `(b, d)`; subtracting `pre[a][d]` removes rows up to `a`; subtracting `pre[b][c]` removes columns up to `c`; but the block rows up to `a` and columns up to `c` was removed twice, so we add `pre[a][c]` once.

**Building the table.** `pre[i][j] = pre[i-1][j] + pre[i][j-1] - pre[i-1][j-1] + cell(i, j)`: the same inclusion-exclusion, with the new cell added.

**The search.** The verdicts are monotone (shown above), so the standard invariant holds with `lo` a no (side 0 is imaginary) and `hi` a yes.

**An extra yes/no before the search.** If even the biggest square `min(n, m)` fails, no square works, and the answer is `-1`. This is not part of the search: the search needs a yes at `hi`, so we test it first.

**Check on the tiny example.** For the grid in the trace, the single-cell squares (`s = 1`) hold at most one flower, so `T = 3` fails. For `s = 2` the square at rows 2-3, columns 2-3 holds `1 + 1 + 1 + 0 = 3`: yes. So the answer for `T = 3` is 2.

### What it costs

Building the table is `O(nm)`. One check tries `(n - s + 1)(m - s + 1)` squares, each with four lookups, so it is `O(nm)`. The search makes `O(log min(n, m))` checks. Total `O(nm log min(n, m))`. For a grid of 1000 x 1000 that is about 10 million steps. Counting flowers cell by cell would cost `O(nm s^2)` per check, up to `10^12`.

Counting windows costs `O(n log n)`: one binary search per start. The OR table costs `O(16 n)` to build and `O(16 log n)` per start.

### Example problem E1: the smallest square patch

> **Problem.** A garden is a grid of `n` rows and `m` columns. Each bed is `1` (a flower) or `0` (bare ground). Print the smallest `s` such that some `s x s` square of beds holds at least `T` flowers, or `-1` if no square does. `T >= 1`.
>
> Limits: `1 <= n, m <= 1000`, `1 <= T <= nm`.
>
> Sample input: `4 5 3`, then the rows `01100`, `11010`, `00110`, `01001`. Sample output: `2`.

**Plan.**
1. Build the prefix table, `O(nm)`.
2. **Check.** `someSquareHas(s)`: loop over south-east corners, four lookups each.
3. **Monotone?** Yes, by the argument above, for `s` up to `min(n, m)`.
4. If `someSquareHas(min(n, m))` is false, print `-1`.
5. **Search**: `lo = 0` (imaginary no), `hi = min(n, m)` (a yes).

{{code: SRC-05/squares.teach.cpp region=solve}}

For the sample, side 1 fails (no bed holds three flowers). Side 2 works: the square in rows 1-2, columns 2-3 has `1 + 1 + 1 + 0 = 3` flowers (row 1 has `1 1` in columns 2 and 3, row 2 has `1 0`). So the answer is 2.

The program was compared with a brute force that tries every size, counts each square flower by flower, and prints the first size that works. 1,000 random inputs agreed, and 8 hand-made ones. The random grids have 1 to 8 rows and columns, flower densities of 15%, 40% and 80%, and `T` from 1 up to 8 or 14. The hand-made ones cover one bed with and without a flower, a single row, a full grid with `T` equal to all the beds, the same grid with one hole, a grid where flowers sit on the diagonal, and a tall grid with a single flower.

**Cost.** `O(nm log min(n, m))`, about 10 million steps for the largest grid.

**Contest version.** The table and the search written in `main`, with the check as a lambda.

{{code: SRC-05/squares.contest.cpp region=snippet}}

Here `hi = min(n, m) + 1` stands for "a yes by decree", and the final test prints `-1` when `hi` never moved. It passed the same tests.

### Where the picture breaks

- **Tally cards cover rectangles only.** The trick relies on the region being a rectangle (or a union of a few). For other shapes (circles, diagonals) a prefix table is of no use.
- **Sums must be additive.** A card holds a sum, which can be subtracted. A maximum or a minimum cannot be subtracted, and other tools (sparse tables, segment trees) are needed ([[DS-07]]).
- **The window shape must be fixed.** The square patch grows with `s`. If the shape also changes in other ways, the monotone argument has to be redone.
- **The garden changes.** The table is built once. If beds change during the search, the cards must be updated (a Fenwick tree helps, but that is another topic).

### Mistakes and misconceptions

> [!watch] Index shifts in the prefix table
> The table has one extra row and column of zeros. Cell `(i, j)` of the grid (counted from 0) is `pre[i+1][j+1]` minus its neighbours. Mixing up the shifts is the usual bug. Test the four-corner formula on a tiny grid first.

> [!watch] Rebuilding the table inside the check
> The table does not depend on `s`. Build it once before the search, not once per check. Otherwise each check costs `O(nm)` extra, and the total doubles.

> [!watch] Forgetting that `s` must fit
> A square of side `s` needs `s <= min(n, m)`. The loops start at `i = s` and `j = s`, so a larger `s` has no squares. Search only up to `min(n, m)`.

> [!watch] Using the sorted-prefix search with negative numbers
> The search needs all values below the threshold before all values at or above it. For `[5, −4, 6]` the nonempty prefix sums are `5, 1, 7`. At threshold 4 the valid ends are separated by an invalid one. Even finding the first valid end would no longer let you count the whole suffix.

> [!watch] Wrong direction of the verdicts
> For "smallest `s` such that some square has at least `T`", the verdicts read no, yes. For "largest `s` such that every square has at most `T`", they read yes, no. Check which one you have before choosing the template.

> [!watch] Stopping before testing the biggest square
> If the biggest square has fewer than `T` flowers, the answer is `-1`. Searching without this test returns `min(n, m)` as if it were a yes.

> [!watch] Letting the check hide an expensive part
> If the check sorts or builds something big each time, the total is `rounds` times that cost. Move anything that does not depend on `x` out of the check.

### Check yourself

**1. Predict.**
Use the table in the trace: how many flowers are in the bottom-right 2 x 2 square (rows 3-4, columns 4-5)?

<details class="answer">
<summary>Show answer</summary>

`pre[4][5] - pre[2][5] - pre[4][3] + pre[2][3] = 11 - 5 - 7 + 4 = 3`. Counting directly: row 3 has flowers at columns 4 and 5, row 4 has a flower at column 5: three.

</details>

**2. Find the bug.**
A solution builds the table with `pre[i][j] = pre[i-1][j] + pre[i][j-1] + cell(i, j)`. What goes wrong?

<details class="answer">
<summary>Show answer</summary>

The block of rows `1..i-1` and columns `1..j-1` is counted twice, once in each of the two neighbours. The line must subtract `pre[i-1][j-1]`.

</details>

**3. Is it monotone?**
"Smallest `s` such that **every** `s x s` square holds at least `T` flowers." Is a larger `s` always easier?

<details class="answer">
<summary>Show answer</summary>

Yes. If every `s x s` square holds at least `T` flowers, then every `(s+1) x (s+1)` square contains an `s x s` square, so it holds at least `T` too. The verdicts read no, ..., no, yes, ..., yes, and the same search works with a different check.

</details>

**4. Count the windows.**
For the array `1 1 1 1` and `T = 2`, how many windows have a sum of at least 2, and what does each start contribute?

<details class="answer">
<summary>Show answer</summary>

Prefix sums: `0 1 2 3 4`. Start 0 needs `pre[j] >= 2`: first `j = 2`, so ends 2, 3, 4: three windows. Start 1 needs `>= 3`: `j = 3`, so two windows. Start 2 needs `>= 4`: `j = 4`, one window. Start 3 needs `>= 5`: none. Total 6.

</details>

**5. Bottleneck.**
In the trace, what is the smallest limit for which town 5 is reachable, and which roads are used?

<details class="answer">
<summary>Show answer</summary>

6, with the roads 0-1 (weight 4), 1-4 (weight 3) and 4-5 (weight 6). The largest weight on the path is 6.

</details>

**6. Cost.**
A 1000 x 1000 grid, about how many table lookups does the whole search make?

<details class="answer">
<summary>Show answer</summary>

Each check tries up to 10^6 squares with four lookups: about 4 million. There are about 10 checks (`log2(1000)`). So roughly 40 million lookups, plus 10^6 steps to build the table.

</details>

### Variants and extensions

- **Rectangles instead of squares.** Fix the area or the perimeter, or search the side with a fixed aspect ratio.
- **At most** `T` **flowers.** Largest square with at most `T` flowers: the verdicts flip the other way.
- **Prefix sums on one dimension.** Longest window with a sum of at most `T` (for non-negative numbers) is a two-pointer problem too ([[SRC-02.02]]); the binary search version is a useful second method.
- **Per-bit prefix counts.** Used for OR, AND and XOR over windows ([[DS-05.05]]).
- **Binary search over time with a simulation.** The check applies all events up to time `t` and then tests a condition. This is the typical shape of an "earliest time when ..." problem.
- **A graph check with a different test.** Connectivity, bipartiteness, existence of a path of limited length, a matching of a given size.

### What to practise next

- **Drill 1:** write `smallestSquare` for squares with **at most** `T` flowers (find the largest side), and test it against a brute force on 200 random small grids.
- **Drill 2.** Count nonempty windows with sum exactly `T` on non-negative data. For each start `i`, search the prefix sums from `i + 1` onwards. Subtract the `lower_bound` position for `pre[i] + T` from its `upper_bound` position. Test `[0, 0]` with `T = 0`. All three nonempty windows should count.
- **Drill 3:** for the bottleneck problem, write the same answer with Kruskal's algorithm ([[GR-05.01]]) and compare it with the search on random graphs.

### Quick recap

- The check decides the speed of binary search on the answer. Make it cheap before you worry about anything else.
- Prefix sums turn a rectangle or window sum into a few lookups. In two dimensions, four lookups give any rectangle: big minus strip above minus strip left plus the corner.
- A square of larger side holds at least as many flowers, so the verdicts flip once and the search works.
- Generalised binary search finds, for every start, the place where a monotone window function changes. An OR changes at most 16 times.
- The check can be a whole algorithm, such as connectivity; the search around it does not change.
- Build tables once, outside the check, and watch for index shifts and for negative numbers when you search a prefix array.

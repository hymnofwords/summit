---
id: DS-11.04
title: "Mo's order"
level: L5
hard: false
prereqs: [DS-11.03]
cues: ["Mo's algorithm", "offline range queries", "distinct values in a range", "move two pointers", "sort queries by block of left end", "no updates, many range questions"]
---

> [!story] The museum photographer
> A photographer must take 100,000 pictures, each of a stretch of a long gallery from painting `l` to painting `r`. The camera frame can be widened or narrowed by one painting at a time.
>
> Taken in the order the requests arrived, the frame swings from one end of the gallery to the other over and over. Taken in a sensible order, it creeps.

When all range questions are known in advance, **Mo's algorithm** answers them in an order that keeps a sliding window's total movement small. The window is adjusted element by element from one query to the next.

### The picture: queries as points

> [!picture] A tour through the points
> Draw each query as a point: left end across, right end up. Moving the window costs the horizontal plus the vertical distance. Visit the points in vertical strips, going up one strip and down the next.
>
> | In the gallery | In the algorithm |
> |---|---|
> | a picture request | a query `(l, r)` |
> | widen or narrow by one | one pointer move |
> | a strip of the plan | all queries whose `l` lies in one block |
> | walking up a strip | sorting by `r` |
> | turning at the end | alternating the direction |

![Queries as points, visited strip by strip in a snaking path.](img/mo.svg)

### The idea in plain words

**Keep the answer for a window and move its ends.** Adding or removing one element updates a table of counts and the answer.

**Order the queries.** Group by the block of `l`; inside a group, sort by `r`. The left pointer then moves little within a group, and the right pointer crosses the array once per group.

**Answer out of order,** and store each result at its original index.

### A tiny example by hand

The values are `1 2 1 3 2 3`; the queries are `(4,5), (0,3), (2,5), (1,2)`; blocks of 2 by left end.

> [!pause] Before the table: predict
> In which order will the four queries be answered?

{{trace: DS-11/mo.trace.md}}

The two queries whose left end is in the first block come first, by increasing right end. The window starts empty. In total the ends move 12 times. Taken in the order given, the same four windows need 24 moves.

### The precise version

1. Block of a query: `l / B`.
2. Sort by block; within an even block by increasing `r`, within an odd block by decreasing `r`.
3. Keep `left = 0`, `right = -1`, an empty window.
4. For each query: first **extend** (move `left` down and `right` up), then **shrink**.
5. Store the answer under the query's index.

{{code: DS-11/mo.teach.cpp region=solve}}

Rules to remember:

1. **Grow before shrinking,** so the window never has negative length.
2. `add(--left)` **and** `add(++right)` move first; `remove(left++)` and `remove(right--)` move after.
3. **The sort must be a strict ordering.**
4. **Queries must be offline,** with no updates.

### Why it works

**In one breath.** After the pointer moves, the window is exactly `[l, r]`, and the counts describe it.

**Correctness.** `add` and `remove` keep `count[v]` equal to the number of times `v` occurs in the window and `current` equal to the number of values with a positive count. Four loops bring `left` to `l` and `right` to `r`. So at that moment `current` is the answer.

**Bound on movement.** Within one block, `left` moves at most `B` per query: `O(q B)` in all. `right` is monotone within a block, so at most `n` per block: `O(n x n / B)`. With `B = √n` the total is `O((n + q) √n)`.

**Check on the tiny example.** Query `(1,2)` holds `2, 1`: two distinct values. ✓

### What it costs

| part | cost |
|:---|:---|
| sorting | `O(q log q)` |
| pointer moves | `O((n + q) √n)` |
| each move | `O(1)` here |
| memory | `O(n + q)` |

For `n = q = 2 * 10^5` this is about `2 * 10^8` simple moves, comfortable in compiled code when `add` is a few instructions.

### Example problem E1: the photographer

> **Problem.** For each query `(l, r)`, print the number of distinct values in `a_l .. a_r`.
>
> Limits: `1 ≤ n, q ≤ 10^5`, values up to `10^6`.
>
> Example: `1 1 1 1 1`, query `(1,5)` gives `1`.

**Plan.** Sort the queries, slide the window, restore the order.

**Testing.** The program was compared with a map per query, on arrays with few distinct values.

**Contest version.**

{{code: DS-11/mo.contest.cpp region=snippet}}

**Compress large values** so that `count` is a plain array, not a map. A map inside `add` can multiply the running time by twenty.

### Why snake

Without alternating, the right pointer walks to the far end of one block's queries and then returns all the way to start the next. Reversing the order in odd blocks makes it sweep back while doing useful work, saving close to half of the right-pointer movement.

### Worked example: the four loops

Window `[1, 3]`, next query `[4, 5]`. Grow first: `left` is already below 4, so nothing; `right` rises 4, 5, adding two elements. Then shrink: `left` rises from 1 to 4, removing three elements. Had you removed first, `left` would have passed `right` for a moment, and `remove` would have been called on elements not in the window. With counts that leads to negative values and a wrong distinct count.

### When Mo applies

You need three things. The questions are all given in advance. The array does not change. The answer for a window can be updated cheaply when one element enters or leaves. Distinct counts, pair counts, frequencies, XOR conditions on prefix values all qualify. A minimum does not qualify easily, since removal can lose it.

Offline queries with other methods are often faster for special cases: distinct values can be done with a sweep and a Fenwick tree in `O((n+q) log n)`. Mo is the general tool that needs the least insight.

### The same idea on other objects

**Subtrees** of a tree become ranges after an Euler tour, so subtree distinct-colour questions are Mo on the tour. **Paths** can also be handled, using a tour that lists each node twice and toggling a node in or out each time it is met. **Sliding windows** given in increasing order need no sorting at all, since both pointers only move forward; Mo's order is what you do when the windows come in a disorderly pile.

Before reaching for Mo, ask whether the queries can be sorted so that one pointer is monotone overall. If so, a single sweep with a suitable structure is both faster and shorter.

### Counting the pointer steps yourself

Take the four queries in the order in which they were given, `(4,5), (0,3), (2,5), (1,2)`, and start with an empty window, `left = 0`, `right = -1`.

| order | steps per query | total |
|:---|:---|:---:|
| as given | `4+6, 4+2, 2+2, 1+3` | 24 |
| Mo's order | `1+3, 1+1, 2+2, 2+0` | 12 |

Half the work with only four queries. With 2,000 random queries on 2,000 elements the given order needs about 2.2 million steps, and Mo's order about 76,000. The bound `n √q` says 89,000, so it describes reality well.

### Which value will the answer take?

A frequent wish is to do better than Mo with an own order, such as "always go to the nearest query next". In general, finding the best order is a travelling-salesman problem. Mo's order is not the best one. It is one whose **worst case** can be proved in three lines, and that is what you need against hostile tests.

If you want to save time, save it in `add` and `remove`. These run ten million times or more, while sorting runs once. An array look-up in place of a map there matters more than any cleverer order.

### Where the picture breaks

> [!picture] Where the creeping frame fails
> The plan needs the whole list.
>
> | The picture says | What to remember |
> |---|---|
> | all requests known | not for queries that depend on earlier answers |
> | paintings stay put | updates need a third pointer in time, with blocks of `n^{2/3}` |
> | one step is cheap | if `add` is expensive, the total grows |
> | frames are contiguous | trees need an Euler tour first |

### Mistakes and misconceptions

> [!watch] Shrinking before growing
> The window is `[4, 5]`, the next query `[0, 1]`. Moving the right end first removes the elements 5, 4, 3, 2, although 3 and 2 were never added. Their counts become -1 and the number of distinct values is wrong. First extend both ends (left to 0), then shorten.

> [!watch] Sorting by the left end alone
> Left ends 0, 1, 2, 3 with right ends `n, 5, n, 5` make the right pointer cross the whole array for each query: `q · n` moves. Inside a block of left ends, sort by the right end. Then it crosses once per block.

> [!watch] Printing in processing order
> In the example, the query `(0, 3)` is answered before `(4, 5)`, although it was asked later. Printing at once gives the right numbers in the wrong lines. Store the index with the query, write into `answer[index]`, and print at the end.

> [!watch] A comparator that says "true" for equal queries
> With `return a.r <= b.r`, two equal queries each claim to come before the other. `std::sort` may then read outside the array and crash, often only for large input. Use `<`, never `<=`.

> [!watch] Keeping counts in a `std::map` or `std::set`
> For `n = q = 10^5` the ends move about 6·10^7 times. A tree access takes about 100 ns, so 6 seconds; an array access takes about 1 ns. Compress the values to `0 … k-1` once at the start and count in a `vector<int>`.

> [!watch] Starting with a window that is not empty
> With `left = 0, right = 0` the program believes that element 0 is already counted. The first query then misses it, or removes it without ever adding it. Start with `left = 0, right = -1`, the empty window.

> [!watch] Using it when values change between queries
> Mo answers the queries in a different order. If "set position 3 to 7" stands between two of them, the reordered program no longer knows which version a query should see. You need the variant with time as a third coordinate, or another method. The plain version is for a fixed array.

### Check yourself

**1. Predict.** Window `[2,5]` to `[3,7]`: how many moves?

<details class="answer">
<summary>Both ends</summary>

One removal and two additions: `3`.

</details>

**2. True or false.** Mo's algorithm can answer queries as they arrive.

<details class="answer">
<summary>Offline</summary>

False. It sorts all queries before answering the first one, so it must know them in advance. If each query depends on the last answer, it cannot be used.

</details>

**3. Find the bug.** `while (right < r) add(right++);`

<details class="answer">
<summary>Order</summary>

It adds the old right end once more and leaves out the new one. The window includes `right`, so move first: `add(++right)`.

</details>

**4. What changes if...** the question is the sum of the range?

<details class="answer">
<summary>Simpler tool</summary>

Use prefix sums: `O(1)` per query after `O(n)`. Mo is for answers that you cannot combine from stored parts.

</details>

**5. Compute by hand.** Distinct values of `(0,3)` in the example.

<details class="answer">
<summary>1 2 1 3</summary>

`3`. The values are 1, 2, 1, 3, and the 1 counts once.

</details>

**6. Explain it back.** Why does the right pointer cost `n` per block?

<details class="answer">
<summary>Monotone</summary>

Within a block the right ends are sorted, so the pointer moves only forwards, at most `n` steps. For the next block it goes back once.

</details>

### The whole example, move by move

The values are `1 2 1 3 2 3`. After sorting, the queries are `(1,2)`, `(0,3)`, `(2,5)`, `(4,5)`.

**Query (1,2).** The window starts empty, with `left = 0` and `right = -1`. The right end moves three times, adding `1, 2, 1`. The left end moves once, removing the first 1. The window is `2 1`, with two distinct values.

**Query (0,3).** Left moves down once and adds a 1. Right moves up once and adds a 3. The window is `1 2 1 3`, with three values.

**Query (2,5).** Right moves up twice, adding `2, 3`. Left moves up twice, removing `1, 2`. The counts show one 1, two 3s and one 2: three values.

**Query (4,5).** Left moves up twice, removing `1, 3`. The window `2 3` has two values.

The answers are then written back in the order the queries arrived: `2, 3, 3, 2`.

### Reading the cost from the limits

Before writing Mo, do the sum. With `n = q = 10^5`, the bound is about `n √q`, near `3 * 10^7` moves for each pointer. That is fine. With `n = q = 10^6` it is `10^9`, which is not. Limits of `5 * 10^5` sit on the edge and need a very cheap `add`.

### Getting input and output out of the way

With `2 * 10^5` queries, slow input can cost as much as the algorithm. Turn off stream synchronisation, print with a newline character instead of `endl`, and read all queries before doing any work.

### A check you can run

Answer each query a second way, by building a fresh set, on small random inputs. Mo errors are loud under this test: a wrong loop order shows up on the second or third case. Also assert, after the four loops, that `left == l` and `right == r`. The assertion costs nothing and catches a swapped `++` at once.

### Change one thing

The array receives point updates between queries. Predict. Add a time pointer: each query is `(l, r, t)`, sorted by the blocks of `l` and `r` with block size near `n^{2/3}`, then by `t`. Moving in time applies or undoes one update.

### Variants and extensions

- **Changes between the queries.** Time becomes a third pointer ([[DS-16.01]]).
- **Paths in trees.** An Euler tour turns a path into a range in which vertices seen twice cancel ([[DS-16.02]]).
- **A better route.** Sorting the queries along a Hilbert curve often saves a constant factor ([[DS-11.08]]).
- **If removing is hard.** Let the window only grow and roll back the short left part ([[DS-16.06]]).

### What to practise next

- Write the four loops from memory.
- Count moves with and without snaking.
- Continue with the block size.

### Quick recap

- Offline, sort by block of `l`, then `r`, snaking.
- Grow, then shrink.
- Answer by original index.
- `O((n + q) √n)` moves.

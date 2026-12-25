---
id: DP-04.05
title: "Hamiltonian paths"
level: L5
hard: false
prereqs: [DP-04.02]
cues: ["visit every node exactly once", "count Hamiltonian paths", "count routes through all cities", "Hamiltonian cycle small n", "path that uses each vertex once", "n up to 20 directed graph"]
---

> [!story] The island tour
> A ferry company has one-way routes between islands. A traveller starts on the first island, wants to see every island exactly once, and finishes on the last. In how many ways can it be done?
>
> With 20 islands, counting by walking every route could take forever. Yet two facts describe any half-finished journey: which islands have been seen, and where the traveller is now.

A **Hamiltonian path** visits every vertex exactly once. Deciding whether one exists is NP-complete, so nobody expects a polynomial method. For `n` up to about 20, the state of [[DP-04.02]] answers it, and counts all such paths.

### The picture: stamps in a passport

> [!picture] Count travellers, not journeys
> Picture many travellers on every possible route. At each moment, group them by the set of stamps in their passports and the island they stand on. Only the size of each group matters.
>
> | With the travellers | In the program |
> |---|---|
> | stamps collected | `mask` |
> | current island | `v` |
> | how many travellers in this group | `dp[mask][v]` |
> | boarding a ferry `v` to `to` | add the group to `dp[mask + to][to]` |

![Four towns with one-way flights; two routes from 0 to 3 pass through every town.](img/flights.svg)

### The idea in plain words

**The number of ways to be in a situation is the sum of the ways to arrive there.** A traveller at island `v` with stamps `mask` came from some island `u` in the mask, having stamps `mask` without `v`. So add up those counts over all routes into `v`.

It is the travelling salesman with `+` in place of `min`.

### A tiny example by hand

Flights: `0 to 1`, `0 to 2`, `1 to 2`, `2 to 1`, `1 to 3`, `2 to 3`.

> [!pause] Before the table: predict
> How many ways are there to stand on town 1 having seen `{0, 1, 2}`?

{{trace: DP-04/ham.trace.md}}

The only way is `0, 2, 1`. By the end, two routes reach town 3 having seen all four towns.

### The precise version

**State.** `dp[mask][v]`: number of paths from vertex 0 that use exactly the vertices in `mask` and end at `v`.

**Start.** `dp[{0}][0] = 1`.

**Transition.** `dp[mask][v] = sum over edges u -> v with u in mask - v of dp[mask - v][u]`.

**Answer.** `dp[all][n-1]`.

{{code: DP-04/ham.teach.cpp region=solve}}

Rules to remember:

1. **Parallel edges count separately:** two flights give two routes.
2. **The end vertex may appear only in the full mask,** so skip those states early.
3. **Work modulo a number** when the count can be huge.
4. `dp[mask ^ 1 << v][u]` **is zero** unless `u` is in the smaller mask, so no extra test is needed.

### Why it works

**In one breath.** Each path has a unique last edge, so splitting by it counts every path once.

**Proof.** A path counted by `dp[mask][v]`, with more than one vertex, has a unique last edge `u -> v`. Removing it leaves a path from 0 through `mask` without `v`, ending at `u`. The map is reversible: any such shorter path extended by the edge is a path through `mask` ending at `v`, and it stays simple because `v` was not yet used. So the sum is exact.

**Order.** `mask` without `v` is a smaller number than `mask`, so increasing order works.

**Check on the tiny example.** The routes are `0 1 2 3` and `0 2 1 3`. ✓

### What it costs

`O(2^n * m)` where `m` is the number of edges, at most `O(2^n * n^2)`. Memory is `2^n * n`. For `n = 20` that is 21 million counts; 4-byte integers need 84 MB.

### Example problem E1: the island tour

> **Problem.** `n` towns and `m` one-way flights. Count the routes from town 1 to town `n` that visit every town exactly once, modulo `10^9 + 7`.
>
> Limits: `2 ≤ n ≤ 20`, `0 ≤ m ≤ 400`.

**Plan.** The DP above.

**Testing.** The program was compared with a brute force over all orders for `n <= 8`, with repeated flights.

**Contest version** uses a bitmask of incoming neighbours and a table of multiplicities.

{{code: DP-04/ham.contest.cpp region=snippet}}

**The line that matters.** `in[v] & s` leaves exactly the towns that can precede `v` and are already stamped. The loop then touches only those.

### Existence and cycles

| question | change |
|:---|:---|
| is there any Hamiltonian path? | store a bit: `reach[mask]` = set of possible end vertices |
| any start and any end | begin with every single vertex |
| count Hamiltonian cycles | start at 0, end anywhere with an edge back to 0 |
| shortest such path | replace the sum with a minimum |

The first row is a fine trick. `reach[mask]` is a single integer whose bit `v` says a path through `mask` can end at `v`. Vertex `v` in `mask` is reachable when `reach[mask - v] & in[v]` is not zero. That gives `O(2^n * n)` time and `O(2^n)` integers.

**Counting each cycle once.** In an undirected graph, fixing the start at the smallest vertex of the cycle and then halving the total handles both rotation and direction.

### Example problem E2: is there a route at all?

With only yes or no to answer, one integer per set is enough. Bit `v` of `reach[mask]` says that some route through exactly `mask` can end at `v`.

On the island example:

| visited | possible ends | reason |
|:---|:---|:---|
| 0 | 0 | start |
| 0, 1 | 1 | flight 0 to 1 |
| 0, 2 | 2 | flight 0 to 2 |
| 0, 1, 2 | 1, 2 | from 2 to 1, and from 1 to 2 |
| 0, 1, 3 | 3 | flight 1 to 3 |
| 0, 2, 3 | 3 | flight 2 to 3 |
| 0, 1, 2, 3 | 3 | from 1 or 2 |

In the last row, ending at town 1 would need a flight from 3 to 1, and there is none.

The update for a vertex `v` in `mask` is one line:

```text
if reach[mask without v] AND in[v] is not 0:
    set bit v of reach[mask]
```

For `n = 20` that is a million integers and about 20 million steps, with no table of counts.

### Printing one path

Start at the full mask with any end vertex in `reach`. The previous vertex is any bit of `reach[mask without v] AND in[v]`. Take one, remove `v`, and repeat. No parent table is needed, because `reach` already holds the information.

### Shortest common superstring

A famous disguise: given up to 15 words, find the shortest string containing all of them. Make each word a vertex. The length of going from word `a` to word `b` is the number of letters `b` adds after the best overlap. The task is then a shortest Hamiltonian path.

Words contained inside other words must be removed first, or the overlaps mislead. The DP is that of [[DP-04.02]], and the preprocessing is where the care goes.

### Why counting is harder than it looks

For large graphs no fast method is known even to decide existence. That is why problem limits stay near 20. A limit of 1,000 with the words "visit every town once" almost always means the graph has a special shape, such as a tree, a grid with a pattern, or a tournament, and the shape is what you must exploit.

### Worked example: counting with almost no memory

The table needs `2^n · n` numbers. There is a method that needs nearly none. It uses **walks**, which may visit towns repeatedly, and removes the bad ones by inclusion–exclusion.

A walk with `n` stops that visits every town at least once visits each exactly once. So count the walks with `n - 1` steps from start to end, and use the conditions "town `v` is missed":

`paths = sum over all sets S of towns of (-1)^(n - |S|) · walks inside S`.

Take four towns with flights between all pairs, start 0, end 3. How many walks have three steps?

- **All towns allowed:** the two middle stops `x, y` must satisfy `x ≠ 0`, `y ≠ 3`, `x ≠ y`. That gives `3 · 3 = 9`, minus 2 for `x = y = 1` and `x = y = 2`: 7.
- **Without town 1:** `x` is 2 or 3, `y` is 0 or 2, not both 2: 3. **Without town 2:** also 3.
- **Without both:** only `0, 3, 0, 3`: 1.

Result: `7 - 3 - 3 + 1 = 2`. ✓ The two paths are `0, 1, 2, 3` and `0, 2, 1, 3`.

For each set the walks are counted by a small DP of `n` steps over the edges. The total is `2^n · n · m` instead of `2^n · m`, but the memory is only `n` numbers. For `n = 24` that can be what decides.

### Worked example: a long path in a large graph

The graph has a million vertices. Is there a simple path with 5 vertices and a given property, such as smallest total weight? A mask over a million vertices is impossible. The way out is chance, and it is called **colour coding**.

1. Give each vertex a random colour from 1 to 5.
2. Look only for paths whose five colours are all different. For these a mask over **colours** is enough: `dp[mask][v]`, with 32 masks.
3. Repeat with new colours.

A certain path gets five different colours with chance `5! / 5^5 = 120 / 3125`, about 3.8 percent. After 120 rounds the chance of having missed it every time is `0.9616^120`, below 1 percent. After 240 rounds it is below 1 in 10,000.

Each round costs `2^5` steps per edge. So "all vertices different" becomes "all colours different", and that fits into a mask. The trick works for any small pattern without a high price up to about `k = 10`.

### Two facts that can replace the DP

- In a **tournament**, where every two towns are joined by exactly one arrow, a Hamiltonian path always exists. Insert the towns one by one: put a new one in front of the first town that it beats, or at the end.
- If every vertex of an undirected graph with `n ≥ 3` has at least `n/2` neighbours, there is always a Hamiltonian cycle (Dirac's theorem).

If the limits are far above 20 and the statement mentions such a condition, it is a hint: the answer is then a construction, not a search.

### Where the picture breaks

> [!picture] Where counting travellers stops helping
> Groups forget the routes themselves.
>
> | The picture says | What to remember |
> |---|---|
> | only counts are kept | to print one path, store a predecessor and walk back |
> | each island once | walks that may repeat are counted by matrix powers instead |
> | small graphs | 30 islands need meet in the middle or inclusion–exclusion |
> | structured graphs | a tournament always has a Hamiltonian path, found greedily; no masks needed |

### Mistakes and misconceptions

> [!watch] Letting the end vertex appear early
> Paths that pass through the last town and continue are not wanted. They cannot return, so they do not corrupt the answer, but they waste time.

> [!watch] Treating two flights as one
> If two different flights go from 0 to 1, each route over them counts twice. A table of true and false knows only "there is one". Store the **number** of flights and multiply by it, or go through the list of edges.

> [!watch] Overflowing before the modulus
> Summing many values near `10^9` in an `int` wraps. Use `long long` for the sum.

> [!watch] Allocating dp as vector of vectors for n = 20
> There are 1,048,576 small vectors with 20 numbers each. The numbers need 84 MB, and the headers of 24 bytes add another 25 MB. They also lie scattered in memory, so each access is slower. Use one flat array with the index `mask * n + v`.

> [!watch] Counting each cycle from every start
> On a ring of four towns with one-way flights there is one round trip. If you add up the results for all four starts, you get 4. Fix town 0 as the start, since every full cycle passes it. In a graph with two-way edges, also halve for the direction.

> [!watch] Reading the edges in the wrong direction
> The sum for town `v` runs over flights that **arrive** at `v`. If you use the list of flights that leave `v`, you count routes through the reversed map. In the example the start 0 has no arrivals, so the result would be 0 instead of 2. Store the edges by their end.

> [!watch] Adding up the wrong end states
> "From 0 to town n-1" is a single entry, `dp[all][n-1]`. The sum over all `v` counts routes that end anywhere. In a complete graph of four towns that is 6 instead of 2. Read whether the end is fixed.

### Check yourself

**1. Predict.** How many Hamiltonian paths from 0 to 3 exist in a complete directed graph on 4 vertices?

<details class="answer">
<summary>Order the middle</summary>

`2`: the two middle vertices can come in either order.

</details>

**2. True or false.** If `dp[all][v] = 0` for all `v`, there is no Hamiltonian path from 0.

<details class="answer">
<summary>What does the state count?</summary>

True. Every such path ends somewhere, and it would be counted there. With a modulus, though, a count may also be 0 because it is a multiple of the modulus.

</details>

**3. Find the bug.** `dp[mask][v] += dp[mask][u]`.

<details class="answer">
<summary>Which set did u see?</summary>

The previous set excludes `v`: use `dp[mask ^ 1 << v][u]`.

</details>

**4. What changes if...** the graph is undirected?

<details class="answer">
<summary>Add both directions</summary>

Each edge is added both ways; the DP is unchanged.

</details>

**5. Compute by hand.** `dp[{0,1,3}][3]` in the example.

<details class="answer">
<summary>Path 0 1 3</summary>

`1`, but the program skips it, because town 3 may only come last.

</details>

**6. Explain it back.** Why can a path never repeat a vertex in this DP?

<details class="answer">
<summary>Bits only turn on</summary>

A vertex is added only when its bit is new.

</details>

### Change one thing

Ask for paths that visit at least all the towns in a required set, not necessarily all towns. Predict the answer formula. Sum `dp[mask][n-1]` over every mask that contains the required set.

### Variants and extensions

- **Longest simple path** in a small graph uses the same masks.
- **Colour coding** finds paths of length `k` in large graphs by random colours.
- **Little memory.** Count closed walks of length `n` that avoid a set `S`, and add them with sign `(−1)^|S|`. This counts Hamiltonian cycles with `2ⁿ` rounds and a small table.
- **Tournament paths** exist always and need only insertion.

### What to practise next

- Add path reconstruction.
- Implement the bit version for existence.
- Continue with submask enumeration.

### Quick recap

- State `(visited set, end)`.
- Sum over the last edge.
- `O(2^n n^2)` worst case.
- `reach` bitmasks answer yes or no faster.

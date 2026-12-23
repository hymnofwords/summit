---
id: GR-04.04
title: "SPFA and Floyd–Warshall"
level: L4
hard: false
prereqs: [GR-04.03]
cues: ["SPFA", "shortest path faster algorithm", "queue based Bellman-Ford", "in queue flag", "Floyd-Warshall", "Floyd–Warshall algorithm", "all pairs shortest paths", "all pairs", "distance matrix", "triple loop k i j", "k as the outer loop", "intermediate towns", "transitive closure", "graph centre", "negative cycle in Floyd-Warshall", "d[i][i] negative", "INF plus INF overflow", "n cubed", "n at most 400", "adjacency matrix", "SPFA worst case"]
---

> [!story] Only the towns that changed need to speak
> In Bellman–Ford's rounds of news, every town re-reads every road in every round, even when nothing near it has changed. Ines runs a courier office and finds that wasteful. She keeps a **to-do list** instead. Whenever a town's best cost drops, she writes the town on the list, unless it is already there. She then takes a town from the front, and passes its news along its roads. A town whose cost has not changed has nothing new to say, so it is never read out. When the list is empty, no road can improve anything. The ledger is final.

Section 03 gave Bellman–Ford: simple, safe with negative costs, and slow. Two tools in this section go in two directions. **SPFA** speeds up the single-source case by doing only the work that can matter. **Floyd–Warshall** answers the *all pairs* question: the cheapest distance between every pair of towns, in a few lines of code and a triple loop.

### The picture: opening hubs one by one

> [!picture] Allowing one more stopover town each round
> Floyd–Warshall builds a table of distances between all pairs of towns. In round `k` it opens town `k` as a **hub**, a place where a route may change.
>
> | In the airline | In the program |
> |---|---|
> | the table of fares from every town to every town | the matrix `d[i][j]` |
> | the fare of a direct flight | the starting value of `d[i][j]`; infinity if there is none |
> | opening town `k` as a hub | round `k` of the outer loop |
> | going `i → k → j` instead of `i → j` | the test `d[i][k] + d[k][j] < d[i][j]` |
> | after round `k`, flights may change only at towns 1 to `k` | `d[i][j]` is the best route whose middle towns are all among 1 to `k` |
> | a fare to oneself below zero | `d[i][i] < 0`: town `i` lies on a negative cycle |

![Three towns i, k and j. A thin line joins i to j labelled with its current distance. Two thick amber arrows go from i to k and from k to j, each labelled with its distance. Below, the update rule says the distance from i to j becomes the smaller of its old value and the sum of the two distances through k.](img/floyd.svg)

The trace runs Floyd–Warshall on four towns with one negative road. Look at the table after each round, and at the lines that say which entries improved.

{{trace: GR-04/floyd.trace.md}}

### The idea in plain words

**SPFA: Bellman–Ford with a queue.** Keep a queue of towns whose `dist` has dropped a moment ago, and a flag for "is this town in the queue now". Start with the source. Take a town from the front. For each road `v → u`, if `dist[v] + c < dist[u]`, update `dist[u]`, and push `u` unless it is already in the queue. Stop when the queue is empty.

**Why it can be faster.** Bellman–Ford re-reads every road in every round. A road can only give an improvement if its start town changed since the road was last read. SPFA reads the roads of a town only when that town changed.

**But not in the worst case.** On some graphs a town changes many times, and SPFA does as much work as Bellman–Ford, `O(n m)`. Test sets on many sites contain such graphs. So for graphs with no negative costs, use Dijkstra. For negative costs and a moderate size, SPFA is a good tool when you also know the graph is not built to defeat it.

**Negative cycles in SPFA.** If a town enters the queue more than `n` times, its route has more than `n` roads, so a negative cycle is reachable. Count how many times each town is pushed, and stop when a count passes `n`.

**Floyd–Warshall: all pairs at once.** Let `d[i][j]` start as the direct cost (0 on the diagonal, infinity if there is no road). In round `k = 1, 2, ..., n`, for every pair `(i, j)`, try the detour through `k`: `d[i][j] = min(d[i][j], d[i][k] + d[k][j])`. After round `n` every entry is the true cheapest distance.

**Loop order matters.** The loop over `k` must be the *outermost*. Putting `k` inside gives a different, wrong algorithm.

**Guard the infinity.** Skip a pair when `d[i][k]` or `d[k][j]` is infinity. Without the guard, `INF + INF` may overflow, and `INF + negative` looks like a real distance ([[GR-04.03]]). The run below tests this on random graphs.

**Negative cycles.** After the rounds, if `d[i][i] < 0` for some `i`, town `i` lies on a negative cycle. Floyd–Warshall also works unchanged with negative costs, as long as there is no negative cycle. With a negative cycle the numbers can fall very fast, roughly doubling in size each round, so clamp them at some very negative value if you must run it anyway.

**When to use which.** One source, no negative cost: Dijkstra. One source, negative cost, moderate size: Bellman–Ford or SPFA. Every pair, up to about 400 towns (the cost is `n³`): Floyd–Warshall. Every pair on a large graph: run Dijkstra from each source if the costs allow, or look for a better idea.

**Other uses of the same triple loop.** Replace `min` and `+` by `or` and `and`, and you have the transitive closure: can `i` reach `j`? Replace them by `max` and `min`, and you have the widest path. The triple loop works for any pair of operations that behave like "choose the better" and "combine".

### A tiny example by hand

**SPFA.** One-way roads 1→2 (4), 1→3 (2), 3→2 (−3), 2→4 (2). Source 1.

1. **Queue:** `[1]`. Distances `0, ∞, ∞, ∞`.
2. **Take 1.** Road 1→2 gives 4: push 2. Road 1→3 gives 2: push 3. Queue `[2, 3]`.
3. **Take 2.** Road 2→4 gives `4 + 2 = 6`: push 4. Queue `[3, 4]`.
4. **Take 3.** Road 3→2 gives `2 - 3 = -1`, better than 4: update town 2 to −1 and push 2 (it is not in the queue). Queue `[4, 2]`.
5. **Take 4.** No roads leave it. Queue `[2]`.
6. **Take 2.** Road 2→4 gives `-1 + 2 = 1`, better than 6: update town 4 to 1 and push 4. Queue `[4]`.
7. **Take 4.** Nothing. The queue is empty.

The distances are `0, -1, 2, 1`. Town 2 was updated twice and town 4 twice: the first value was found by a route that turned out not to be the cheapest.

**Floyd–Warshall.** Three towns with one-way roads 1→2 (3), 2→3 (−1), 1→3 (5). Start: `d[1][2] = 3`, `d[2][3] = -1`, `d[1][3] = 5`, the diagonal 0, the rest infinity. Round 1 (hub 1): nothing arrives at 1, so nothing improves. Round 2 (hub 2): `d[1][3]` can go through 2, costing `3 + (-1) = 2`, better than 5, so `d[1][3] = 2`. Round 3 (hub 3): nothing leaves 3. The final table has `d[1][3] = 2`.

### The precise version

SPFA is Bellman–Ford with a queue. The `uses` counter detects a negative cycle:

{{code: GR-04/snippets.cpp region=spfa}}

Floyd–Warshall is a triple loop over a matrix. The guard on the infinity is the important line:

{{code: GR-04/snippets.cpp region=floyd-warshall}}

The first run compares plain Bellman–Ford with SPFA on random graphs with negative roads, and on a path whose roads are listed from the far end:

{{code: GR-04/spfa.run.md}}

The second run counts the town pairs that come out wrong when "no route" is written in three ways:

{{code: GR-04/inf.run.md}}

Rules to remember:

1. **SPFA: push a town only when its distance drops and it is not already queued.**
2. **SPFA: count pushes per town,** and stop with "negative cycle" when a town is pushed more than `n` times.
3. **Floyd–Warshall:** `k` **is the outermost loop.**
4. **Guard the infinity:** skip a pair when either part is infinite. Use `LLONG_MAX / 4`, not `LLONG_MAX`.
5. **Floyd–Warshall is** `O(n³)`: use it for `n` up to about 400, and read the answers from the matrix.
6. **A negative** `d[i][i]` **after the loops means a negative cycle through** `i`.

### Why it works

**In one breath.** SPFA ends only when no road can improve anything, and a distance table with no improvable road is the true table; Floyd–Warshall proves by induction that after round `k` it knows the best route that uses only the towns 1 to `k` in the middle.

**SPFA.** Every distance is the cost of a real route (relaxation adds one road to a real route), so `dist[v] ≥ δ(v)`. Look at the moment the queue is empty. We claim that no road can improve any distance. Suppose a road `a → b` of cost `c` had `dist[a] + c < dist[b]`. Then the last time `dist[a]` changed, `a` was pushed (or was already in the queue), and when `a` was taken out its roads were read with its final value. At that read, `dist[b]` was lowered to at most `dist[a] + c` or was already lower. Distances only fall, so `dist[a] + c ≥ dist[b]` holds now, a contradiction. So every road satisfies `dist[b] ≤ dist[a] + c`.

Now take a cheapest route `source = v_0 → v_1 → ... → v_k = v`. We have `dist[v_0] ≤ 0`, and each road gives `dist[v_{i+1}] ≤ dist[v_i] + c_i`, so `dist[v] ≤` the cost of the route `= δ(v)`. With `dist[v] ≥ δ(v)`, they are equal. This also explains the early exit of Bellman–Ford: a round without change is a state with no improvable road.

**SPFA and negative cycles.** Without a negative cycle, a town's distance can drop at most as many times as there are different route lengths in roads, and its final distance comes from a route with at most `n - 1` roads. A town that is pushed more than `n` times has had a route with more than `n` roads accepted as an improvement. Such a route repeats a town, and the repeated part is a cycle that made the route cheaper, so it is negative.

**Floyd–Warshall.** Let `D_k[i][j]` be the cost of the cheapest route from `i` to `j` all of whose *middle* towns (not counting `i` and `j`) are among `1, ..., k`. `D_0` is the table of direct roads. Suppose the claim holds for `k - 1`, and take the cheapest route counted by `D_k[i][j]`. Either it does not use town `k` in the middle, and its cost is `D_{k-1}[i][j]`. Or it uses town `k` once (a cheapest route without a negative cycle never repeats a town). Then it splits into a route `i → k` and a route `k → j`, each with middle towns among `1, ..., k - 1`, with costs `D_{k-1}[i][k]` and `D_{k-1}[k][j]`. So `D_k[i][j] = min(D_{k-1}[i][j], D_{k-1}[i][k] + D_{k-1}[k][j])`, which is exactly what the loop computes. The in-place version, which overwrites one matrix, is still right: in round `k`, the entries `d[i][k]` and `d[k][j]` do not change (a route through `k` to `k` costs at least 0), so reading them early or late gives the same numbers.

**Negative cycles.** If a negative cycle passes through `i`, the cheapest "route" from `i` to `i` that the loops can find is below zero, so `d[i][i] < 0`. If no negative cycle exists, the diagonal stays at 0.

**Check on the tiny examples.** SPFA ends with `0, -1, 2, 1`, the values a Bellman–Ford run would give. The Floyd–Warshall table has `d[1][3] = 2` after round 2, the only round in which a detour helps. The stress tests compare the SPFA search with Floyd–Warshall, and the Floyd–Warshall program with a Dijkstra from every town, on a thousand random graphs each.

### What it costs

Floyd–Warshall costs `O(n³)` time and `O(n²)` memory. For `n = 400` that is 64 million steps, and for `n = 1000`, a billion, too slow in most limits. The matrix of `long long` values takes 8 `n²` bytes, which is 1.3 MB for `n = 400`.

SPFA costs `O(n m)` in the worst case and often close to `O(m)` in practice. The first run above shows that on random graphs it makes about four to eight times fewer relaxation attempts than Bellman–Ford with early exit. The second run shows the opposite extreme for Bellman–Ford: on a path with the roads listed against the direction of travel, it needs one round per town and about a million attempts for 1000 towns, while SPFA needs 999.

### Example problem E1: rebates

> **Problem.** There are `n` towns and `m` one-way roads `a b c`. The cost `c` may be negative (a rebate), but there is no cycle whose total cost is negative. Print the least cost from town 1 to town `n`, or `-1` if town `n` cannot be reached. It is guaranteed that, whenever town `n` can be reached, the cheapest cost is at least 0, so `-1` is never a real answer.
>
> Limits: `1 ≤ n ≤ 10^5`, `0 ≤ m ≤ 3 * 10^5`, `-10^6 ≤ c ≤ 10^6`.
>
> Example: roads 1→2 (2), 1→3 (5), 2→3 (−4), 3→4 (4), 2→4 (9) have answer 2. The route 1→2→3→4 costs `2 - 4 + 4 = 2`, less than the direct roads 1→3→4 (9) and 1→2→4 (11).

**Plan.**
1. **Adjacency lists** of `(town, cost)`.
2. **SPFA** from town 1: a queue and an in-queue flag.
3. **Print** the distance of town `n`, or `-1` if it is still infinity.

{{code: GR-04/rebates.teach.cpp region=solve}}

The statement promises that there is no negative cycle, so the loop ends. Without that promise the loop could run for ever, and the pushes would have to be counted. The promise about the answer being at least 0 keeps the marker `-1` apart from real costs. A town may enter the queue several times, as in the hand example, and each entry carries news that is better than the last.

The program was compared with a plain one that runs Floyd–Warshall. The random inputs have up to 6 towns and up to 12 roads, and the costs are built from random potentials (`cost = w + p_a - p_b` with `w ≥ 0`), which gives negative costs but never a negative cycle. The hand-made inputs include one town, two towns with no road, one negative road, a negative road that makes a longer route cheaper, a zero-cost cycle, a negative road leading away from town 1 (unreachable), and a graph where the first route found is not the cheapest.

**Cost.** `O(n m)` worst case, usually close to `O(m)`.

**Contest version.**

{{code: GR-04/rebates.contest.cpp region=snippet}}

### Example problem E2: the meeting town

> **Problem.** There are `n` towns and `m` two-way roads with lengths. Choose a town to host a meeting so that the farthest town is as near as possible. Print the number of the best town (the smallest number if several are equally good) and the distance to its farthest town. Print `NO` if some two towns cannot reach each other.
>
> Limits: `1 ≤ n ≤ 400`, `0 ≤ m ≤ 10^4`, `1 ≤ w ≤ 10^9`.
>
> Example: a chain of four towns, 1-2, 2-3, 3-4, each of length 1. The farthest town is 3 from town 1 and 4, and 2 from towns 2 and 3. The answer is `2 2`.

**Plan.**
1. **Matrix** `d` with 0 on the diagonal, the road lengths where roads exist (the smaller one for repeated roads), infinity elsewhere.
2. **Floyd–Warshall** to get all distances.
3. **For each town** `c`, the radius is the largest `d[c][v]`. If it is infinite, print `NO`.
4. **Print** the town with the smallest radius, taking the smallest number on a tie.

{{code: GR-04/meeting.teach.cpp region=solve}}

The infinity guard is in the loop: a pair is skipped when `d[i][k]` is infinite, and the inner test also checks `d[k][j]`. A graph with several roads between the same two towns keeps only the shortest in the starting matrix. The distances can reach `400 * 10^9 = 4 * 10^11`, which needs `long long`.

The program was compared with a plain one that runs a simple array-based Dijkstra from every town. The random inputs have up to 7 towns, either with a random tree and extra roads (connected) or with random roads (often not connected). The hand-made inputs include one town, two towns with no road (`NO`), one road, a chain of three and of four, a square, a triangle with lengths `10^9`, a star, and two separate roads.

**Cost.** `O(n³)`.

**Contest version.**

{{code: GR-04/meeting.contest.cpp region=snippet}}

### Where the picture breaks

> [!picture] Where the hubs and the to-do list stop helping
> The airline and the courier explain the loops. They leave out some points.
>
> | The picture says | What to remember |
> |---|---|
> | a hub is opened once | the outer loop runs `n` times, one per town; an inner pair `(i, j)` is tested `n` times in all |
> | the table after round `k` is the final table | only for routes that use towns 1 to `k` in the middle. The final table is the one after round `n` |
> | the courier only reads changed towns | a town may change many times, and the worst case is as bad as Bellman–Ford |
> | the fare table is the number of roads | `d[i][j]` is the cost, not the number of roads or the number of flights |
> | every pair is tested with the same rule | correct in `n` rounds, but the guard against infinity is part of the rule |
> | Floyd–Warshall tells the route | the matrix gives costs only. To print a route, keep a second matrix with the next town of each cheapest route and follow it |

### Mistakes and misconceptions

> [!watch] Putting `k` in the inner loop
> The triple loop with `i` outermost and `k` innermost gives wrong answers on many graphs. The hub must be the outermost loop, because round `k` needs all of round `k - 1`.

> [!watch] No guard on the infinity
> `INF + INF` can overflow, and `INF + (-3)` looks like a real distance. Skip the pair when either part is infinite, and use `LLONG_MAX / 4` so that sums are safe.

> [!watch] Using SPFA on a graph with a negative cycle and no counter
> The queue never empties. Count the pushes of each town, or the number of roads in the best route found, and stop when a town is pushed more than `n` times.

> [!watch] Using SPFA when Dijkstra would do
> With non-negative costs, Dijkstra has a guaranteed bound, and SPFA does not. Some test sets contain graphs on which SPFA is very slow.

> [!watch] Forgetting that Floyd–Warshall is cubic
> For `n = 2000` the triple loop is `8 * 10^9` steps. Check `n` before choosing it.

> [!watch] Putting the repeated roads into the matrix with `=` and not `min`
> If two roads join the same two towns, the later one overwrites the earlier one, even when it is dearer. Take the smaller of the two.

> [!watch] Forgetting the diagonal
> `dist[i][i]` must be 0 at the start. If it stays infinite, the way from a town to itself becomes the shortest round trip, for example 6, and "nearest shop, my own town included" is wrong. The other way round: a **negative** value on the diagonal at the end shows a negative cycle.

### Check yourself

**1. When is it pushed?** In SPFA, a town's distance drops while the town is already in the queue. Do you push it again?

<details class="answer">
<summary>Show answer</summary>

No. The flag says it is already waiting. When it is taken out, it will use its latest distance, so the improvement is not lost.

</details>

**2. Hand run.** Floyd–Warshall on one-way roads 1→2 (1), 2→3 (1), 1→3 (5). Which entry changes, and in which round?

<details class="answer">
<summary>Show answer</summary>

`d[1][3]` changes from 5 to 2 in round 2, when town 2 is opened as a hub: `d[1][2] + d[2][3] = 1 + 1 = 2`.

</details>

**3. Order.** What goes wrong if the loops run in the order `i`, `j`, `k`?

<details class="answer">
<summary>Show answer</summary>

Each pair `(i, j)` is finished before any other pair is, and it can use only the entries that exist at that moment, which are not yet improved by the hubs. Routes that need several hubs in a row are missed. The hub must be the outermost loop.

</details>

**4. Negative cycle.** After Floyd–Warshall, `d[2][2] = -3`. What does it mean?

<details class="answer">
<summary>Show answer</summary>

Town 2 lies on a negative cycle: a route from 2 back to 2 costs less than zero, and going round it again makes it cheaper still. Distances for any pair whose routes can pass through that cycle are not defined.

</details>

**5. Cost.** `n = 500`. About how many steps does Floyd–Warshall take?

<details class="answer">
<summary>Show answer</summary>

`500³ = 1.25 * 10^8` basic steps. That is fine within a typical limit of a second or two.

</details>

**6. Spot the bug.** A program reads `d[i][j] = w` for each road, instead of `min(d[i][j], w)`. The input has two roads between towns 1 and 2, of lengths 3 and 7, in that order. What goes wrong?

<details class="answer">
<summary>Show answer</summary>

The second road overwrites the first, so `d[1][2] = 7` and the cheaper road of length 3 is lost. The distance is wrong unless some other route is shorter.

</details>

### Variants and extensions

- **Printing a route in Floyd–Warshall.** Keep `next[i][j]`, the first town after `i` on a cheapest route to `j`. When a detour through `k` wins, set `next[i][j] = next[i][k]`.
- **Transitive closure.** Use booleans: `reach[i][j] |= reach[i][k] && reach[k][j]`. With bitsets this runs about 64 times faster.
- **Widest path.** Use `max(d[i][j], min(d[i][k], d[k][j]))` to find the route whose smallest capacity is as large as possible.
- **Which towns are on a negative cycle.** After Floyd–Warshall, they are exactly the towns with `d[i][i] < 0`; a pair `(i, j)` is undefined if some town `t` with `d[t][t] < 0` has `d[i][t]` and `d[t][j]` finite.
- **Johnson's algorithm.** To get all pairs on a larger sparse graph with negative costs, remove the negatives using potentials from one Bellman–Ford run, then run Dijkstra from each source.
- **SPFA with a deque.** Putting a town at the front when its distance is smaller than the front's is a common speed-up; its guarantee is no better.

### What to practise next

- Go on to [[GR-04.05]] for the second-best price and for graphs with no cycles.
- Write Floyd–Warshall from memory with the guard, and test it on the chain of the second example.
- Draw a graph on which SPFA takes many rounds, with a long path whose roads are in a bad order, and count the pushes by hand.

### Quick recap

- SPFA is Bellman–Ford with a queue of towns whose distance has dropped a moment ago, and an in-queue flag; stop when the queue is empty.
- Count the pushes of each town: more than `n` means a negative cycle. In the worst case SPFA is as slow as Bellman–Ford.
- Floyd–Warshall computes all pairs: hub `k` is the outermost loop, `d[i][j] = min(d[i][j], d[i][k] + d[k][j])`, with a guard on infinity.
- After the loops, `d[i][i] < 0` marks a negative cycle through `i`.
- Floyd–Warshall costs `O(n³)` and needs `n` up to about 400; SPFA is usually near `O(m)`.
- The same triple loop gives transitive closure and widest paths.

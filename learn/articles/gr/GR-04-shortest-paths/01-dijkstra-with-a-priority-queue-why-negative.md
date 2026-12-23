---
id: GR-04.01
title: "Dijkstra with a priority queue, and why negative edges break it"
level: L4
hard: false
prereqs: [LNG-18]
cues: ["Dijkstra", "Dijkstra's algorithm", "priority queue", "shortest path with weights", "cheapest route", "weighted graph", "single source shortest path", "relaxation", "stale entries", "lazy deletion", "skip stale heap entries", "greater pair priority_queue", "min heap", "dist array infinity", "long long distances", "INF value", "parent array", "rebuild the route", "negative edges break Dijkstra", "settled means final", "non-negative weights", "O((n + m) log n)", "grid with cell costs"]
---

> [!story] The clerk with the slips
> A sorting office receives one slip for every possible way a parcel could reach a town. Each slip says "town 5, distance 12". The clerk keeps one rule: always take the slip with the **smallest** distance from the pile. If the notice board already shows a better distance for that town, the slip is out of date and goes in the bin. Otherwise the town's distance is now final. The clerk writes it down, looks at every road leaving the town, and for each road adds a new slip if it gives a better distance than the board shows. The pile never runs dry before every reachable town has been settled.

Plain BFS counts roads. Real maps give each road a length, a price or a time, and the cheapest route is no longer the one with the fewest roads. A road of length 1 may be a motorway and a road of length 100 may be a mountain pass. We need an algorithm for the cheapest total length from one town, the **source**, to every other town.

**Dijkstra's algorithm** does it whenever every length is zero or more. It is BFS with a priority queue in place of the plain queue. BFS takes the node that has waited longest, which is the nearest one because every step costs 1. Dijkstra takes the node with the smallest distance so far, which is the nearest one because we sort by distance.

The second half of this section explains the condition "zero or more": what goes wrong with a negative length, and why no small repair saves the algorithm.

### The picture: the clerk and the slips

> [!picture] Slips, a pile and a notice board
> Everything Dijkstra stores has a counterpart in the sorting office.
>
> | In the sorting office | In the program |
> |---|---|
> | a slip: "town 5, distance 12" | a heap entry, the pair `(distance, town)` |
> | the pile, smallest distance on top | the priority queue (a min-heap) |
> | the notice board with the best distance known per town | the `dist` array, started at a large value |
> | taking the top slip | `heap.top()` then `heap.pop()` |
> | a slip worse than the board | a **stale** entry: `d > dist[v]`, skipped |
> | writing "final" next to a town | the town is **settled**: its `dist` will never change again |
> | looking at the roads leaving a town | relaxing the edges: `dist[u] = min(dist[u], d + w)` |
> | a note on the board saying which road improved a town | the `parent` array, used to rebuild the route |

![Five towns on a line in order of distance. Town one is at distance zero, town three at one, town two at three, town four at four and town five at seven. The first three towns are drawn as settled. A box below says the next town to settle is town four, the smallest entry left in the heap, which is four.](img/frontier.svg)

The picture shows the settled towns growing outwards, nearest first. A town joins the settled set only when its slip is the smallest in the pile, so every town that is not yet settled is at least as far away as the one that was settled last.

The trace runs the algorithm on five towns. Look at steps 4 and 6: two slips come out of the pile and are thrown away because a better slip for the same town came out first.

{{trace: GR-04/dijkstra.trace.md}}

### The idea in plain words

**Keep a best-known distance for every town.** `dist[v]` starts at infinity for every town except the source, which has 0. At every moment `dist[v]` is the length of a real route to `v`, so it can only be too large, never too small.

**Relaxing a road.** For a road `v → u` of length `w`, the route to `v` followed by this road is a route to `u` of length `dist[v] + w`. If that is smaller than `dist[u]`, write the new number on the board and add a slip. This step is called *relaxation*.

**Always settle the nearest unsettled town.** Among all towns not yet settled, take the one with the smallest `dist`. We will see that this number is already the true distance. Then relax every road out of it.

**Why a priority queue.** Finding the smallest `dist` by scanning all towns costs `n` per step. A heap gives it in `O(log n)`. C++ `priority_queue` is a *max*-heap, so the pair is stored with `greater<>` to put the smallest on top.

**Lazy deletion.** A heap cannot change an entry that is already inside. Instead of changing a slip we add a new one with the better distance and leave the old one. When an old slip finally comes out, `d > dist[v]` tells us it is stale, and we skip it. This is simpler than a heap with a decrease-key operation, and it costs nothing important.

**Use** `long long`. A route may have up to `n - 1` roads of length up to `10^9`. The total reaches `10^14`, which does not fit in a 32-bit `int`. Write all distances as `long long`.

**Choosing infinity.** Pick a value that is larger than any real distance and still safe to add to. `LLONG_MAX / 2` or `4e18` work. `LLONG_MAX` itself is dangerous, because `LLONG_MAX + w` overflows. Never use `-1` as "unreachable" in the comparison, because `-1` looks smaller than every real distance.

**Rebuilding the route.** Whenever `dist[u]` improves because of `v`, store `parent[u] = v`. After the search, walk back from the target through the parents and reverse the list, exactly as in BFS ([[GR-02.05]]).

**Stopping early.** If only one target matters, stop at the moment its slip comes out: its distance is final then. Do not stop when the target is first *pushed*, because a cheaper slip for it may still be in the pile.

**The condition.** All lengths must be zero or more. Zero-length roads are fine. A negative road is not, and the rest of this section shows why.

### A tiny example by hand

Four towns and four two-way roads: 1-2 (7), 1-3 (2), 3-2 (3), 2-4 (1). Source: town 1.

1. **Start.** Board: town 1 is 0, all others infinity. Pile: `0:1`.
2. **Take** `0:1`. Town 1 is final at 0. Road 1-2 gives 7, so town 2 becomes 7 and we add `7:2`. Road 1-3 gives 2, so town 3 becomes 2 and we add `2:3`. Pile: `2:3`, `7:2`.
3. **Take** `2:3`. Town 3 is final at 2. Road 3-2 gives 2 + 3 = 5, better than 7, so town 2 becomes 5 and we add `5:2`. Pile: `5:2`, `7:2`.
4. **Take** `5:2`. Town 2 is final at 5. Road 2-4 gives 6, so town 4 becomes 6 and we add `6:4`. Road 2-3 gives 8, worse than 2. Pile: `6:4`, `7:2`.
5. **Take** `6:4`. Town 4 is final at 6. Nothing else improves. Pile: `7:2`.
6. **Take** `7:2`. The board shows 5 for town 2, and 7 is worse, so this slip is stale and is thrown away. The pile is empty.

The distances are 0, 5, 2, 6 for towns 1 to 4. The direct road 1-2 of length 7 lost to the detour through town 3 of total length 5, and the slip of the losing route was discarded in step 6.

### The precise version

This is the whole algorithm. Note the three details: the `greater<>` comparison, the stale test, and the `INF` that can be added to safely.

{{code: GR-04/snippets.cpp region=dijkstra}}

To get the route and not only its length, read the `parent` array backwards from the target:

{{code: GR-04/snippets.cpp region=path-rebuild}}

How many slips does the program create? The run below counts the pushes and the stale pops on random graphs, with random lengths and with all lengths equal.

{{code: GR-04/stale.run.md}}

Rules to remember:

1. **Every length must be zero or more.** Otherwise use [[GR-04.03]].
2. **Store** `(distance, town)` **with the distance first,** and use `greater<>` so that the smallest is on top.
3. **Skip a slip when** `d > dist[v]`. Without this test the answers stay right, but a town may be processed many times.
4. **Relax with strict** `<`. An equal distance adds nothing and would add a slip.
5. **Use** `long long` **and a safe infinity.** Test for it before printing, and print the "unreachable" answer the statement asks for.
6. **For undirected roads, add the edge in both directions.**

### Why it works

**In one breath.** When a slip is taken from the pile, no unsettled town can be nearer than it, and a route to it through an unsettled town would be at least as long, because no road has a negative length.

**The full argument.** Call a town *settled* when its slip with the smallest distance has come out of the pile and been processed. We claim: at that moment `dist[v]` equals the true shortest distance `δ(v)`.

Suppose not, and let `v` be the first town for which the claim fails. The route behind `dist[v]` is a real route, so `dist[v] > δ(v)`. Take a truly shortest route from the source to `v`. It begins at the source, which is settled, and ends at `v`, which is not yet. So there is a first town `u` on the route that is not settled, and its predecessor `p` on the route is settled.

- Because `p` is settled and the claim holds for it, `dist[p] = δ(p)`. When `p` was processed it relaxed the road `p → u`, so `dist[u] ≤ δ(p) + w(p, u)`. That is the length of the part of the shortest route up to `u`, which is `δ(u)`. So `dist[u] = δ(u)`, and a slip with that distance is in the pile.
- The route continues from `u` to `v` along roads of length zero or more, so `δ(u) ≤ δ(v)`. This is the only place where we use that lengths are not negative.
- Together: `dist[u] = δ(u) ≤ δ(v) < dist[v]`.

But the clerk takes the smallest slip, and a slip for `v` with value `dist[v]` came out before the slip for `u` with the smaller value `dist[u]`. That is impossible. So no first failing town exists, and every settled town has its true distance.

*The pile is never empty too early.* A town that is reachable has a first unsettled town on its route, as above, and a slip for it is in the pile. So the loop only stops when every reachable town is settled.

**Check on the tiny example.** Town 2 is settled at 5 and not at 7. The direct route was longer, and the slip `7:2` was still in the pile when the better one came out, as the proof requires. The stress tests compare the algorithm with Floyd–Warshall on a thousand random graphs and with repeated sweeps on a thousand random grids.

### Why negative edges break it

> [!picture] A farther town that leads back to a nearer one
> Three towns: the source S, and A and B. The road S → A costs 3, S → B costs 4, and B → A costs −3.

![Three towns S, A and B. A road from S to A with cost three, a road from S to B with cost four, and a road from B to A with cost minus three, drawn in red. A box says A is settled at three, but the true answer is one.](img/negative.svg)

Dijkstra starts at S. The pile has `3:A` and `4:B`. The clerk takes `3:A` first and settles A at 3. Next comes `4:B`, and the road B → A gives 4 − 3 = 1, better than 3. But A is already settled, and the algorithm trusts its settled towns. The true distance to A is 1, and the program prints 3.

The proof breaks at one line: "`δ(u) ≤ δ(v)` because the rest of the route costs zero or more". With a negative road the rest of the route can have a *negative* cost, so a town that is farther along a route can have a smaller distance. The order in which the clerk settles towns no longer means anything.

Three repairs come to mind. The run below tests all of them on random graphs with a growing share of negative roads (and no negative cycles). Column A is Dijkstra as above. Column B adds the most negative length to every road, runs A, and reports the real cost of the route found. Column C removes the "settled" idea and only skips slips that are worse than the board.

{{code: GR-04/negative.run.md}}

- **A** gives wrong answers as soon as there is a negative road.
- **B** is worse. Adding a constant to every road penalises routes with many roads more than routes with few, so it changes which route is the cheapest.
- **C** is correct in every test, because each improvement adds a new slip and nothing is ever frozen. It is the Bellman–Ford idea in disguise. But the guarantee of settling each town once is gone, and so is the time bound that comes with it. On a graph with a negative *cycle* it never stops at all.

So the rule is: Dijkstra when no length is negative, and the next section when one may be. A negative length can also hide in a problem that does not look like one, for example a profit, a refund or "gain minus cost". Convert the question to costs and look at the signs.

### What it costs

Every road is relaxed at most once per time its tail is settled, and each settled town is processed once, so there are at most `m` relaxations, at most `m + 1` pushes and at most `m + 1` pops. A heap operation costs `O(log m)`, which is `O(log n)` because `m ≤ n²`. The total is `O((n + m) log n)`.

The run above shows how far below the bound a typical graph stays: with random lengths on 100,000 towns and 300,000 roads there are about 1.58 pushes per town and 58,000 stale pops. With equal lengths there are no stale pops at all, because the first slip for a town is already the best.

For a dense graph with `m` close to `n²`, a simple array scan for the smallest distance costs `O(n²)` in total and beats the heap. For the usual limits of `2 * 10^5` towns and roads the heap version is the one to write.

### Example problem E1: the farthest town

> **Problem.** There are `n` towns and `m` two-way roads, each with a length `w`. Town 1 is the depot. Print the largest cheapest distance from town 1 to any town that can be reached, and the number of towns that cannot be reached.
>
> Limits: `1 ≤ n, m ≤ 2 * 10^5`, `1 ≤ w ≤ 10^9`.
>
> Example: roads 1-2 (4), 2-3 (6), 1-3 (11) and a fourth town with no roads give `10 1`. The cheapest way to town 3 goes through town 2 and costs 10.

**Plan.**
1. **Build the adjacency lists** with both directions of every road.
2. **Run Dijkstra** from town 1 with `long long` distances.
3. **Scan the distances:** keep the largest finite one and count the towns still at infinity.

{{code: GR-04/depot.teach.cpp region=solve}}

The largest finite distance can be about `2 * 10^5 * 10^9 = 2 * 10^14`, so `long long` is needed even for the answer. The count of unreachable towns is separate, because a town with distance 0 (the depot itself) is a valid answer for the largest distance when nothing else can be reached.

The program was compared with a plain one that runs Floyd–Warshall on a matrix. The random inputs have up to 8 towns and up to 14 roads, with lengths from 1 to 9, and one input in four has lengths close to `10^9`, which would overflow 32-bit sums. The hand-made inputs include one town, two towns with no road, one road, a triangle with lengths near `10^9` where the direct road is slightly shorter than the detour, a loop road on a town, repeated roads between the same two towns, and a chain of five roads of length `10^9`.

**Cost.** `O((n + m) log n)`.

**Contest version.**

{{code: GR-04/depot.contest.cpp region=snippet}}

### Example problem E2: the cheapest hike

> **Problem.** A map is a grid of `h` rows and `w` columns. Each cell holds a digit from 1 to 9, the price of entering it. You start in the top left cell, which costs nothing, and want to reach the bottom right cell. In one step you move to a neighbouring cell (up, down, left or right) and pay the price of that cell. Print the smallest total price.
>
> Limits: `1 ≤ h, w ≤ 1000`.
>
> Example: the grid `191`, `191`, `111` has answer 4. The route goes down the left column and along the bottom row, entering four cells of price 1.

**Plan.**
1. **Nodes are cells,** numbered `row * w + column`. There is no need to build adjacency lists: the neighbours are the four cells around.
2. **A step into a cell costs that cell's digit,** so the length depends on where you arrive, not where you leave.
3. **Run Dijkstra** from cell 0 and read the distance of the last cell.

{{code: GR-04/hike.teach.cpp region=solve}}

The best route may go up or to the left to get round an expensive block, so all four directions are needed. A step's price is the digit of the cell it *enters*, which is why the start cell adds nothing.

The program was compared with a plain one that sweeps the whole grid again and again until no cell improves. The random inputs are grids up to 6 by 6 with uniform digits, with mostly cheap digits and a few dear ones, and with only 1s and 9s. The hand-made inputs include one cell, a single row and a single column, a two-by-two grid with a dear and a cheap route, a grid with a cheap detour round a column of 9s, a grid of only 9s, and a two-row grid where going back left pays off.

**Cost.** `O(h w log(h w))`. For a million cells that is about twenty million heap steps, which is fine.

**Contest version.**

{{code: GR-04/hike.contest.cpp region=snippet}}

### Where the picture breaks

> [!picture] Where the sorting office stops helping
> The clerk and the slips explain the algorithm. They leave out some points.
>
> | The picture says | What to remember |
> |---|---|
> | the clerk takes the smallest slip, so the pile is sorted | a heap is only partly sorted. Only the top is guaranteed to be the smallest |
> | an old slip is bin material | it stays in the heap until it reaches the top. The heap can hold more slips than there are towns |
> | a settled town is closed for good | true only for lengths of zero or more. With a negative road, "final" is a false promise |
> | one slip per town | a town may have many slips, one for each improvement. Only the last has the right distance |
> | the board shows the distance | `dist` also shows a number for towns not settled yet. That number may still drop |
> | the clerk stops when the pile is empty | for one target you can stop when its slip comes out, and the rest of the graph is not touched |

### Mistakes and misconceptions

> [!watch] Using `int` for distances
> A route of 100,000 roads of length `10^9` is `10^14` long, which wraps around in 32 bits and gives negative "distances". Use `long long` for `dist`, for the pair in the heap and for the lengths.

> [!watch] Forgetting `greater<>`
> The default `priority_queue` takes the *largest* element first. The search then runs backwards and the answers are wrong or slow. Either write the third template argument, or push negated distances.

> [!watch] Marking the target when it is pushed
> A town's first slip is not always its best. If the loop stops when the target is first pushed, a cheaper slip may still be in the pile. Stop when the target comes *out*.

> [!watch] Choosing `LLONG_MAX` as infinity
> The test `d + w < dist[u]` is safe, because `d` is finite. But code that adds two distances, such as the meeting point of two searches, overflows with `LLONG_MAX`. Use `LLONG_MAX / 2` or `4e18` and compare against it.

> [!watch] Running Dijkstra on a graph with a negative road
> The answer is wrong with no warning, and often right on the small samples. Check the signs before choosing the algorithm, and think about refunds, bonuses and gains.

> [!watch] Pushing `(town, distance)` instead of `(distance, town)`
> The heap compares pairs from the first element. With the town first, the order is by town number and the algorithm degrades to a different, wrong search.

> [!watch] Adding the roads of a town more than once
> A town comes out of the heap several times. Without the test `if (d > dist[u]) continue;` its roads are looked through each time. The distances stay right, but in a prepared graph the running time becomes quadratic. The line costs nothing: always write it.

### Check yourself

**1. Hand run.** Roads 1-2 (4), 1-3 (1), 3-2 (2), 2-4 (1), source 1. List the slips in the order they come out of the pile and say which are stale.

<details class="answer">
<summary>Show answer</summary>

`0:1` settles town 1 and adds `4:2` and `1:3`. `1:3` settles town 3 and adds `3:2`. `3:2` settles town 2 and adds `4:4`. Then `4:2` comes out and is stale (town 2 is already 3). Then `4:4` settles town 4. The distances are 0, 3, 1, 4. One slip is stale: `4:2`.

</details>

**2. Why strict.** What happens if the test is `d + w <= dist[u]` instead of `<`?

<details class="answer">
<summary>Show answer</summary>

Equal distances add new slips. The answers stay correct, but a road of length 0, or two routes of equal length, add slips for no reason, and in a graph with zero-length cycles the number of slips is no longer bounded by the number of roads. The strict test keeps `m + 1` as the limit.

</details>

**3. The proof.** Which line of the proof uses that no length is negative?

<details class="answer">
<summary>Show answer</summary>

The line `δ(u) ≤ δ(v)`: the part of the shortest route from `u` to `v` costs zero or more, so `v` is at least as far away as `u`. With a negative road that part can cost less than zero, and `v` can be nearer than `u`.

</details>

**4. Cost.** A graph has `n = 10^5` towns and `m = 5 * 10^5` roads. About how many heap operations does Dijkstra do at most?

<details class="answer">
<summary>Show answer</summary>

At most `m + 1` pushes and `m + 1` pops, so about a million of each. Each costs about `log₂` of the heap size, around 20 steps, so the total is around forty million elementary steps. That is well within the limit.

</details>

**5. Negative or not.** A problem gives each road a toll and each town a "bonus" that is paid when you enter it, so entering town `u` by a road of toll `w` costs `w − bonus(u)`. May you use Dijkstra?

<details class="answer">
<summary>Show answer</summary>

Only if every `w − bonus(u)` is zero or more. If any bonus exceeds a toll, the cost of that step is negative and Dijkstra can fail. In that case use Bellman–Ford ([[GR-04.03]]), or find a reason why no negative cycle exists and use SPFA ([[GR-04.04]]).

</details>

**6. Spot the bug.** A program writes `priority_queue<pair<int, int>> pq;` and pushes `{dist[u], u}`. What goes wrong, and what is the smallest fix?

<details class="answer">
<summary>Show answer</summary>

The default heap puts the largest pair on top, so the search takes the farthest town first. The fix is the third template argument: `priority_queue<pair<long long, int>, vector<pair<long long, int>>, greater<>> pq;`. The `int` for the distance should also become `long long`.

</details>

### Variants and extensions

- **Early exit.** Stop when the target comes out of the heap. For a single target this often skips most of the graph.
- **Many sources.** Put every source in the heap at distance 0, as in [[GR-03.01]].
- **Costs on the towns.** If entering a town costs a fee, add the fee when you relax the road into it, as the hike grid does.
- **Dense graphs.** Replace the heap by a scan for the smallest unsettled distance. It costs `O(n²)` and beats the heap when `m` is close to `n²`.
- **Implicit graphs.** The nodes need not be stored. Positions, states and puzzle boards work if you can list the neighbours of a node ([[GR-04.02]]).
- **Potentials.** A cost transformation can remove negative lengths when there is no negative cycle. It is the idea behind Johnson's algorithm, and it is a topic for later.

### What to practise next

- Go on to [[GR-04.02]] to run Dijkstra on states and to count the cheapest ways.
- Write the program from memory, with `greater<>`, `long long` and the stale test, and run it on the example by hand.
- Find a road network from daily life (a train timetable, a city map) and write down which lengths could be negative. There should be none.

### Quick recap

- Dijkstra settles the nearest unsettled town and relaxes its roads; the first slip out of the heap for a town gives its final distance.
- Use a min-heap of `(distance, town)`, `long long` distances and a safe infinity; skip stale slips with `d > dist[v]`.
- Rebuild a route with a `parent` array; stop early when the target comes out, not when it goes in.
- The proof needs every length to be zero or more. With a negative road, a settled town may still improve.
- Adding a constant to all lengths does not repair it, and the lazy version without the settled rule loses the time bound.
- Cost: `O((n + m) log n)`.

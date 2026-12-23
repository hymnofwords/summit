---
id: GR-04.06
title: "A decision table for which algorithm to use"
level: L4
hard: false
prereqs: [GR-04.05]
cues: ["which shortest path algorithm", "choose the algorithm", "decision table", "BFS or Dijkstra", "Dijkstra or Bellman-Ford", "Floyd-Warshall or Dijkstra", "negative edges which algorithm", "all pairs or single source", "how to read the costs", "minimax path", "minimise the largest edge", "bottleneck path", "Dijkstra with max instead of plus", "time dependent shortest path", "earliest arrival timetable", "waiting allowed", "monotone route value", "FIFO property", "generalised Dijkstra", "recognise a shortest path problem"]
---

> [!story] The trip planner's checklist
> Odile works at a travel desk. Customers come with all sorts of questions: "the cheapest ticket", "the fewest changes", "the route where the worst leg is as short as possible", "the earliest I can get there if the buses run to a timetable". At first she tried to remember which method fits which customer. Then she wrote a checklist with five questions on the wall: *how many starts? what do the costs look like? how big is the map? is there a special shape? what do they want printed?* Once she answers the five questions, the method follows. She has not had to guess since.

You now know BFS, 0-1 BFS, Dijkstra, Bellman–Ford, SPFA, Floyd–Warshall and the pass through a DAG. A problem arrives with none of these names on it. The skill is to read the statement and pick one tool in under a minute. This section gives the checklist and a table, and then shows that Dijkstra is more general than it looks: the same loop solves problems in which a route's value is not a sum, such as "the largest toll on the route" or "the time of arrival at the last stop".

### The picture: a list of situations and the tool for each

> [!picture] Read the costs and the question, then choose
> The table pairs each situation with its algorithm. The words on the left are what you look for in the statement.
>
> | What the statement gives | The tool |
> |---|---|
> | every road counts the same | BFS ([[GR-02]]) |
> | each road costs 0 or 1 | 0-1 BFS with a deque ([[GR-03.02]]) |
> | costs of zero or more, one source | Dijkstra with a heap ([[GR-04.01]]) |
> | negative costs, one source, a few thousand towns | Bellman–Ford ([[GR-04.03]]) |
> | negative costs, one source, a larger graph | SPFA ([[GR-04.04]]), if no negative cycle is promised |
> | every pair of towns, up to about 400 towns | Floyd–Warshall ([[GR-04.04]]) |
> | the graph has no cycle | one pass in topological order ([[GR-04.05]]) |

![Six rows, each with a situation on the left and an arrow to the algorithm on the right: every road costs the same leads to BFS, costs only zero or one lead to a deque, no negative costs with one source lead to Dijkstra with a heap, negative costs with one source lead to Bellman-Ford or SPFA, every pair with at most about four hundred towns leads to Floyd-Warshall, and a graph with no cycle leads to a topological order and one pass.](img/choose.svg)

### The idea in plain words

**Five questions.**

1. **How many sources and targets?** One source to everything: a single-source method. One source to one target: stop early. Every pair: Floyd–Warshall, or a single-source method from each town.
2. **What do the costs look like?** All equal, only 0 and 1, non-negative, or some negative? The answer eliminates most of the table.
3. **How big is the map?** For `n` up to 400, the cubic Floyd–Warshall is fine. For `n` up to a few thousand and negative costs, `O(n m)` Bellman–Ford may be fine. For `2 * 10^5`, you need `O((n + m) log n)` or better.
4. **Is there a special shape?** A grid with costs on cells, a DAG, a graph of states, a tree. A tree has a single route between two towns and needs no shortest-path algorithm. A DAG needs only the topological pass.
5. **What must be printed?** A distance, a route, a count, the second-best, whether a negative cycle exists, or a property of all pairs. Each asks for a small addition to the tool, as in the earlier sections.

**Signs that point to a tool.**

| In the statement | It usually means |
|---|---|
| "fewest roads", "minimum number of steps" | BFS, or 0-1 BFS if some steps are free |
| "cheapest", "shortest", "least time", all positive | Dijkstra |
| "refund", "discount", "gain", "profit" | check for negative costs |
| "can it be done for ever", "unbounded", "arbitrage" | a negative cycle |
| "for every pair", "between any two" with small `n` | Floyd–Warshall |
| "at most `k` roads", "exactly `k` roads" | Bellman–Ford rounds |
| "the second cheapest", "the `k` cheapest" | labels per town |
| "number of cheapest routes" | Dijkstra with counts, positive lengths |
| "with a limited fuel, a budget, a ticket" | Dijkstra on states |
| "order of tasks", "dependencies", "prerequisites" | a DAG: topological pass |

**Dijkstra is more general than a sum.** The proof in [[GR-04.01]] used three facts about the *value* of a route, and nothing about adding numbers:

1. A route's value is never *better* than the value of a part of it. Extending a route does not improve it.
2. If one route to a town is at least as good as another, then after the same road it is still at least as good.
3. The source has a best possible start value.

For a sum of non-negative lengths, all three hold. They also hold for these:

- **The largest toll on the route**, to be made as small as possible. A route's value is the maximum of its tolls. Extending it by a road with toll `w` gives `max(value, w)`, which is never smaller than `value`.
- **The arrival time**, to be made as early as possible, when you may wait at a stop and board a bus that leaves later than you arrive. Extending by a bus gives the time at which that bus arrives, which is not earlier than your time of arrival at the stop.
- **The product of probabilities**, to be made as large as possible, if you take logarithms or work with "largest first".

In each case the code is the same Dijkstra, with the line `d + w` replaced by the new rule.

**When the generalisation fails.** If extending a route can make it *better*, as when a road has a negative cost, or a bus arrives before you could have boarded it, the first fact fails. If an earlier arrival at a stop can lead to a *later* arrival at the next one (a case where waiting could be better), the second fact fails. Then Dijkstra's argument breaks, and you need another method.

**A note on size and constants.** Dijkstra with a heap runs well up to a million towns and roads. SPFA is often faster on random inputs, but test sets contain graphs on which it is very slow. A matrix algorithm is the right tool only when the matrix fits and the cube is small.

### A tiny example by hand

**Minimax.** Roads 1-2 (5), 2-3 (5), 1-3 (8). Find the route from 1 to 3 whose largest road is as small as possible.

1. **Start:** town 1 has value 0. Pile `0:1`.
2. **Take** `0:1`. Road 1-2: `max(0, 5) = 5`, town 2 gets 5. Road 1-3: `max(0, 8) = 8`, town 3 gets 8. Pile `5:2`, `8:3`.
3. **Take** `5:2`. Road 2-3: `max(5, 5) = 5`, better than 8, so town 3 gets 5. Pile `5:3`, `8:3`.
4. **Take** `5:3`. Town 3 is settled with value 5. The slip `8:3` is stale.

The answer is 5. The sum of the roads on the route 1-2-3 is 10, which is more than the direct road of 8, so the route with the smallest sum is *not* the answer here. The values are different in kind.

**Timetable.** Buses: town 1 to town 2, leaves at 0, arrives at 4; town 2 to town 3, leaves at 5, arrives at 6; town 1 to town 3, leaves at 0, arrives at 20. You start in town 1 at time 0.

1. **Town 1** at time 0. The bus to town 2 leaves at 0 ≥ 0: board it, arrive at time 4. The bus to town 3 leaves at 0: board it, arrive at 20.
2. **Town 2** at time 4. The bus to town 3 leaves at 5 ≥ 4: board it (wait one time unit), arrive at 6, which is better than 20.

The earliest arrival at town 3 is 6. If the second bus left at 3, you could not board it, because you reach town 2 only at time 4.

### The precise version

The minimax version differs from Dijkstra in one line: the new value of a town is the larger of the old value and the toll.

{{code: GR-04/worst.teach.cpp region=solve}}

The timetable version relaxes with arrival times, and only buses that leave at or after your current time can be taken:

{{code: GR-04/timetable.teach.cpp region=solve}}

Rules to remember:

1. **Ask the five questions** before writing any code: sources, costs, size, shape, output.
2. **Check the sign of every cost,** including refunds, bonuses and "gain minus cost".
3. **Match the limits to the tool:** `n³` for Floyd–Warshall, `n m` for Bellman–Ford, `(n + m) log n` for Dijkstra.
4. **A route's value may be any quantity** that never improves when the route is extended and keeps the order when the same road is added.
5. **Use** `long long` **and a safe infinity** in every variant.
6. **Test the model on a tiny input by hand** and compare with a plain program that relaxes every road until nothing changes.

### Why it works

**In one breath.** Dijkstra needs only that extending a route never improves it and that a better route stays at least as good after the same road; the sum of non-negative lengths, the maximum of tolls and the arrival time with waiting all have those two properties.

**The full argument for the generalisation.** Write `f_e(x)` for the value of a route after adding the road `e` to a route of value `x`. Suppose (a) `f_e(x)` is never better than `x`, and (b) if `x` is at least as good as `y`, then `f_e(x)` is at least as good as `f_e(y)`. Take the proof of [[GR-04.01]]. Let `v` be the first town settled with a value that is not the best possible, and let a best route to `v` have a first unsettled town `u`, with predecessor `p` settled. By the choice of `v`, `p` has its best value, so after relaxing the road `p → u` the value of `u` is at least as good as the value of that part of the best route. By (a), the part of the best route from `u` to `v` cannot improve on it, so the best route's value at `u` is at least as good as at `v`. So `u`'s slip is at least as good as `v`'s best, and the heap would have taken `u`'s slip first, a contradiction. Property (b) is needed to say that relaxing from the best value of `p` gives the best value at `u`.

**Minimax.** The value of a route is the largest toll on it, and "better" means smaller. `max(x, w) ≥ x`, so (a) holds. If `x ≤ y` then `max(x, w) ≤ max(y, w)`, so (b) holds. The source starts at 0, the empty maximum.

**Timetable.** The value is the arrival time, and better means earlier. A bus from `a` leaving at `s` and arriving at `e ≥ s` has `f(x) = e` if `x ≤ s` and "cannot be taken" otherwise, which we may write as infinity. Then `f(x) ≥ x` whenever a bus can be taken, since `e ≥ s ≥ x`. For (b): if you arrive at `a` earlier, you can take every bus that a later arrival could take, so the result is at least as good. The source starts at time 0.

**Check on the tiny examples.** Minimax settles town 3 at value 5, not 8. The timetable settles town 3 at 6. Both match what a plain program that relaxes every road until nothing changes gives. The stress tests compare each version with such a program (Floyd–Warshall with `max` and `min` for the minimax, a relaxation loop for the timetable) on a thousand random inputs each.

### What it costs

Both variants cost the same as Dijkstra: `O((n + m) log n)`. The minimax can also be solved by sorting the roads and joining towns with a union-find structure, which gives the same answer in `O(m log m)` ([[DS-06]]). The timetable costs `O((n + m) log n)` as long as each bus is looked at once from its starting town.

### Example problem E1: the lightest worst toll

> **Problem.** There are `n` towns and `m` two-way roads, each with a toll `w`. A route's burden is the largest toll on it. Print the smallest burden of a route from town 1 to town `n` (0 if `n = 1`), or `-1` if there is no route.
>
> Limits: `1 ≤ n, m ≤ 2 * 10^5`, `1 ≤ w ≤ 10^9`.
>
> Example: roads 1-2 (5), 2-3 (5), 1-3 (8) have answer 5. Roads 1-2 (1), 2-3 (1), 3-4 (1), 1-4 (9) have answer 1.

**Plan.**
1. `worst[v]` is the smallest burden of a route to `v`, infinity at the start, and 0 for town 1.
2. **Dijkstra** with the new value `max(d, w)` in place of `d + w`.
3. **Print** `worst[n]`, or `-1` if it is infinity.

{{code: GR-04/worst.teach.cpp region=solve}}

The only change from [[GR-04.01]] is the line that computes the new value. A town can be improved more than once, so stale slips still occur, and the stale test `d > worst[v]` still applies. For `n = 1` the loop does nothing and the answer is 0, the empty route.

The program was compared with a plain one that runs Floyd–Warshall with `max` in the place of `+`. The random inputs have up to 7 towns, up to 12 roads, and tolls up to 9 or near `10^9`. The hand-made inputs include one town with no road and with a loop road, two towns with no road, one road, two parallel roads of tolls 9 and 4, a triangle where the detour has the smaller largest toll, a chain with a heavy shortcut, and a graph where the target is not connected to town 1.

**Cost.** `O((n + m) log n)`.

**Contest version.**

{{code: GR-04/worst.contest.cpp region=snippet}}

### Example problem E2: the bus timetable

> **Problem.** There are `n` towns and `m` buses. Bus `a b s e` leaves town `a` at time `s` and reaches town `b` at time `e ≥ s`. You are in town 1 at time 0. You may wait anywhere for as long as you like, and changing buses takes no time. Print the earliest time you can be in town `n`, or `-1` if you cannot get there. For `n = 1` the answer is 0.
>
> Limits: `1 ≤ n, m ≤ 2 * 10^5`, `0 ≤ s ≤ e ≤ 10^9`.
>
> Example: buses `1 2 0 4`, `2 3 5 6`, `1 3 0 20` give 6. With the second bus leaving at 3 (`2 3 3 9`) and no direct bus, the answer is −1, because you reach town 2 at time 4, after the bus has gone.

**Plan.**
1. `best[v]` is the earliest time you can be in `v`: 0 for town 1, infinity for the others.
2. **Dijkstra** on times: take the town with the earliest time. For each bus out of it, if the bus leaves at `s ≥ t` and arrives at `e < best[to]`, update and push.
3. **Print** `best[n]`, or `-1`.

{{code: GR-04/timetable.teach.cpp region=solve}}

The test `b.leaves >= t` is the only place that the timetable matters. Waiting is allowed, so a bus that leaves later than your arrival can be taken, and the wait does not appear anywhere in the code. The times can reach `10^9`, which fits in `long long` with room for any sums.

The program was compared with a plain one that goes through all buses again and again, taking a bus whenever you can be at its start before it leaves, until no arrival time improves. The random inputs have up to 6 towns, up to 10 buses, leaving times 0 to 11 and journeys of 0 to 5. The hand-made inputs include one town, two towns with no bus, one bus leaving at time 0 and one leaving at time 1, a connection where you miss the second bus by one time unit and one where you catch it, a direct bus that is slower than a connection, a pair of buses with zero duration in a cycle, and a bus from town 1 that you have to wait for at the start.

**Cost.** `O((n + m) log n)`.

**Contest version.**

{{code: GR-04/timetable.contest.cpp region=snippet}}

### Where the picture breaks

> [!picture] Where the checklist stops helping
> The checklist gets you to the right tool in most cases. It leaves out some points.
>
> | The checklist says | What to remember |
> |---|---|
> | pick by the costs | the costs may hide in the story. A discount, a bonus or "time saved" can be a negative cost |
> | pick by the size | the *number of states* is the size, not the number of towns. A state graph of `10^7` states needs the cheapest tool |
> | one tool per problem | many problems combine two. A state graph with 0-1 costs uses a deque on states; a grid with costs uses Dijkstra on cells |
> | the value is a sum | not always. Minimax and arrival time work with the same loop, but a value that can improve by extension does not |
> | the table decides | for a problem near a limit, check both the bound and the constant. SPFA may be best on random data and worst on a built case |
> | the answer is a distance | it may be a count, a second-best, a property of a set of routes, or a yes-or-no about cycles |

### Mistakes and misconceptions

> [!watch] Choosing by habit
> Writing Dijkstra for every shortest-path problem fails when a cost is negative, and Floyd–Warshall for every problem fails when `n` is large. Read the costs and the size first.

> [!watch] Overlooking a hidden negative cost
> "On this road you get 4 back" is an edge with −4. Dijkstra finishes a town too early and prints a cost that is too large, without a message. Write all edges as costs and look for a minus sign before you choose the method.

> [!watch] Treating a state graph as a town graph
> A problem with a counter or a tank has `n` times that many nodes. The limits apply to the number of states, and the answer may need a state index.

> [!watch] Using plain BFS on weighted roads
> BFS counts roads. It gives the right answer only when all roads cost the same. With any other cost use a heap or a deque.

> [!watch] Replacing `+` with `max` and forgetting the start value
> For minimax the source starts at 0, the empty maximum. For the timetable the source starts at the time you begin. A wrong start value gives wrong answers for every town.

> [!watch] Forgetting that a bus can leave before you arrive
> In the timetable the test is `leaves >= current time`. Writing it the other way round takes buses that have gone, and the arrival times come out too early.

> [!watch] Running one search for every start although the target is fixed
> 100,000 people want to go to the same place. You start a search from each of them. Turn every road round, and run a **single** search from the target: the distance found is the way of each person to the target.

### Check yourself

**1. Which tool?** A road map has 10^5 towns, 3 * 10^5 roads with lengths from 1 to 100, and one query: the cheapest trip from town 1 to town 5. Which tool?

<details class="answer">
<summary>Show answer</summary>

Dijkstra with a heap, stopping when town 5 comes out. All costs are positive, the graph is large, and there is one source.

</details>

**2. Which tool?** The same map, but the question is the cheapest trip between every pair of towns, and there are 300 towns.

<details class="answer">
<summary>Show answer</summary>

Floyd–Warshall. For 300 towns the cube is 27 million steps. (With positive costs, Dijkstra from every town also works.)

</details>

**3. Hidden sign.** A problem says each road has a toll and each town gives a bonus when entered. Entering a town by a road costs the toll minus the bonus. Which tool?

<details class="answer">
<summary>Show answer</summary>

Check the sign: if some bonus exceeds some toll, a cost is negative, and Dijkstra can fail. Use Bellman–Ford or SPFA, and ask whether a negative cycle can exist.

</details>

**4. Minimax by hand.** Roads 1-2 (3), 2-4 (7), 1-3 (6), 3-4 (6). What is the smallest largest toll from 1 to 4?

<details class="answer">
<summary>Show answer</summary>

6. The route 1-2-4 has largest toll 7. The route 1-3-4 has largest toll 6. The smallest is 6.

</details>

**5. Timetable by hand.** A bus from town 1 to town 2 leaves at 2 and arrives at 3. A bus from town 2 to town 3 leaves at 3 and arrives at 8. You start in town 1 at time 0. When do you arrive in town 3?

<details class="answer">
<summary>Show answer</summary>

At time 8. You wait until 2, take the first bus, arrive at 3, and the second bus leaves at 3, which is not before 3, so you can board it.

</details>

**6. Spot the bug.** A student solves the minimax problem by running ordinary Dijkstra and printing the largest road on the route found. What goes wrong?

<details class="answer">
<summary>Show answer</summary>

The route with the smallest *sum* may have a large road on it, while another route with a larger sum has a smaller largest road. In the example with roads 1-2 (5), 2-3 (5), 1-3 (8), the smallest sum is the direct road of 8, but the smallest largest road is 5 on the other route.

</details>

### Variants and extensions

- **Maximum bottleneck.** To maximise the smallest capacity on a route, use `min(d, w)` with a max-heap, or negate and use the minimax.
- **Most reliable route.** Multiply probabilities, maximise, and use a max-heap, or work with `-log p` as lengths.
- **Time-dependent travel times.** If a road's duration depends on the departure time, Dijkstra works as long as leaving later never lets you arrive earlier.
- **Combining tools.** A state graph with a counter and costs 0 or 1 uses a deque over states ([[GR-03.03]]).
- **A tree.** There is exactly one route between two towns; use a depth-first search ([[GR-02]]) or a lowest common ancestor ([[TR-04]]).
- **Minimum spanning tree.** If the question is to connect all towns as cheaply as possible, not to travel, it is a different problem ([[GR-05]]).

### What to practise next

- Try the Practice problems of this topic: four tasks that need different tools from this checklist.
- Take the last three shortest-path problems you solved, and write the five answers for each, then say which tool is the fastest that works.
- Go on to [[GR-05]] for minimum spanning trees, which look like shortest paths but are not.

### Quick recap

- Ask five questions: sources, costs, size, shape, output.
- Equal costs: BFS. Costs 0 and 1: deque. Non-negative: Dijkstra. Negative: Bellman–Ford or SPFA. All pairs on a few hundred towns: Floyd–Warshall. No cycle: topological pass.
- Dijkstra works for any route value that never improves when extended and keeps its order after the same road: the sum, the largest toll, the arrival time.
- Check the signs of the costs, the number of states, and what must be printed.
- Test the model by hand on a tiny input and against a plain relaxation loop.

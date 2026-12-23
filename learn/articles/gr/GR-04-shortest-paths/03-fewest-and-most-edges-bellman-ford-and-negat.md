---
id: GR-04.03
title: "Fewest and most edges, Bellman–Ford and negative cycles"
level: L4
hard: false
prereqs: [GR-04.02]
cues: ["Bellman-Ford", "Bellman–Ford algorithm", "negative edges", "negative weights", "negative cycle", "detect a negative cycle", "relax all edges n minus 1 times", "rounds of relaxation", "at most k edges", "exactly k edges", "shortest path with at most k edges", "walk with exactly k edges", "difference constraints", "system of inequalities x_b minus x_a at most c", "virtual source", "feasible assignment", "profit loop", "O(nm)", "edge list relaxation", "early exit when nothing changes", "cheapest route with limited number of roads"]
---

> [!story] News that travels one road per round
> A rumour starts in town 1. In every round, each town reads every road once and passes on the best news it has: "I can be reached from town 1 for 12 coins". After round 1, towns next to town 1 know their cost for a single road. After round 2, towns two roads away know a cost too. Round after round the news moves one road further. A route has at most `n - 1` roads if it never visits a town twice, so after `n - 1` rounds every town knows its best cost. If the news is *still* changing in round `n`, something is wrong: a loop of roads whose costs add up to less than nothing keeps making every town's best cost smaller.

[[GR-04.01]] could not cope with a negative cost. **Bellman–Ford** can. It is the plainest idea in this topic: look at every road, improve any distance that can be improved, and repeat until nothing changes. It is slower than Dijkstra, and it pays for that with two things Dijkstra cannot do: it accepts negative costs, and it tells you when a negative cycle makes "cheapest route" meaningless.

The same rounds give an answer to a different question: the cheapest route that uses **at most** `k` **roads**, or **exactly** `k` **roads**. And a system of inequalities such as "the second event starts at least 3 minutes before the first ends" turns out to be a shortest-path problem with negative costs.

### The picture: rounds of news

> [!picture] A table that fills in round by round
> Each round is one pass over all roads. Round `r` knows the best route that uses at most `r` roads.
>
> | In the rumour | In the program |
> |---|---|
> | a town's best news so far | `dist[v]`, started at a large value (0 for the source) |
> | one round | one loop over the whole list of roads |
> | reading a road `a → b` of cost `c` | the test `dist[a] + c < dist[b]`, and the update if it is true |
> | news that reaches a town one road further | the distances after round `r` are the best over routes with at most `r` roads |
> | a round in which nothing changes | all distances are final: stop at once |
> | news still changing in round `n` | a negative cycle can be reached from the source |

![A table with rows for round zero to round three and columns for towns one to four. Round zero shows zero and three dashes. Round one shows zero, four, two and a dash. Round two shows zero, four, one and three. Round three shows zero, four, one and two. The cells that changed in each round are highlighted.](img/rounds.svg)

The trace runs Bellman–Ford twice. In part 1 the roads are listed against the direction of travel, so each round moves the news only one step further, and the distances settle after three rounds. In part 2 an extra road makes a loop of negative total cost, and round 4 still changes something.

{{trace: GR-04/bellman.trace.md}}

### The idea in plain words

**Relax every road, again and again.** Start with `dist[source] = 0` and infinity elsewhere. Loop over all roads `a → b` of cost `c`. If `dist[a]` is finite and `dist[a] + c < dist[b]`, set `dist[b] = dist[a] + c`. That is one round.

**Why** `n - 1` **rounds are enough.** If there is no negative cycle, a cheapest route to any town visits each town at most once, so it has at most `n - 1` roads. Round `r` fixes the correct distance of every town whose cheapest route has `r` roads, if not earlier. After `n - 1` rounds every town is correct.

**Early exit.** If a whole round changes nothing, no later round can change anything, because each round does exactly the same work on the same numbers. Stop at once. On many graphs this happens after a handful of rounds.

**Negative cycles.** A cycle whose costs add up to less than zero makes every town it can reach arbitrarily cheap, because you can go round again. If the graph has no such cycle, round `n` changes nothing. So: run `n` rounds and, if the last one still changed something, a negative cycle can be reached from the source.

**What to do about it.** If a negative cycle exists, the cheapest route is not defined for the towns it can reach, so the program prints "no answer" or marks those towns. Towns that cannot be reached from the cycle still have correct distances.

**Fewest and most roads: using the rounds themselves.** Because round `r` looks at routes of at most `r` roads, the algorithm can answer questions about the number of roads. To get the cheapest route with **at most** `k` **roads**, run exactly `k` rounds, and in each round read from the *old* distances and write to a *copy*. A negative cycle does not matter then, because the route cannot be longer than `k` roads. To get exactly `k` roads, start every round's copy at infinity instead of at the old values.

**Why the copy.** In the in-place version, a distance updated early in a round may be used again later in the *same* round. That gives answers that can use more than `r` roads in round `r`. This helps for plain shortest paths, because it converges faster, but it spoils the "at most `r`" meaning. For limited-roads questions use the copy.

**Difference constraints.** Suppose you must choose numbers `x_1, ..., x_n` with rules of the form `x_b - x_a ≤ c`. Draw a road `a → b` of cost `c` for each rule. A solution is a set of distances: if `d` are cheapest distances from some source, then `d_b ≤ d_a + c` on every road, which is exactly the rule. Add a hidden source with a cost-0 road to every town. The rules can be satisfied if and only if there is no negative cycle, and the distances from the hidden source are then the *largest* solution with all `x_i ≤ 0`.

**Which tool when negative costs appear.** For one source and at most about `10^3` to `10^4` towns, Bellman–Ford is the simple, safe choice. For larger graphs where negative costs are rare, SPFA ([[GR-04.04]]) is usually faster. For all pairs on a few hundred towns, Floyd–Warshall ([[GR-04.04]]). For a graph with no cycle at all, one pass in topological order ([[GR-04.05]]).

### A tiny example by hand

One-way roads, listed in this order: 3→4 (1), 2→3 (−3), 1→3 (2), 1→2 (4). Source: town 1. Distances in order for towns 1 to 4.

1. **Start:** `0, ∞, ∞, ∞`.
2. **Round 1.** Road 3→4: `dist[3]` is infinite, skip. Road 2→3: `dist[2]` is infinite, skip. Road 1→3: `dist[3] = 2`. Road 1→2: `dist[2] = 4`. Result: `0, 4, 2, ∞`.
3. **Round 2.** Road 3→4: `dist[4] = 2 + 1 = 3`. Road 2→3: `4 - 3 = 1`, better than 2, so `dist[3] = 1`. Roads from town 1 change nothing. Result: `0, 4, 1, 3`.
4. **Round 3.** Road 3→4: `1 + 1 = 2`, better than 3, so `dist[4] = 2`. Result: `0, 4, 1, 2`.
5. **Round 4.** Nothing changes. Stop. The distances are `0, 4, 1, 2`, and the best route to town 4 is 1→2→3→4 with cost `4 - 3 + 1 = 2`.

Now add the road 3→2 (1). The loop 2→3→2 costs `-3 + 1 = -2`, so each trip round it makes towns 2 and 3 cheaper by 2. Round 4 still changes distances, so a negative cycle is reachable from town 1.

### The precise version

For a list of roads, `n` towns and a source, the algorithm is two nested loops. It returns `false` if a negative cycle can be reached from the source:

{{code: GR-04/snippets.cpp region=bellman-ford}}

The loop stops early when a round changes nothing. If round `n` still changes something, a negative cycle is reachable and the function returns `false`.

For a limited number of roads, copy the distances before every round:

{{code: GR-04/atmost.teach.cpp region=solve}}

Rules to remember:

1. **Use an edge list.** The algorithm does not need adjacency lists, only a loop over all roads.
2. **Skip roads whose tail is still infinite,** or an infinity plus a negative cost will look like a real distance.
3. `n - 1` **rounds are enough without a negative cycle;** one more round that still changes something proves there is one.
4. **Stop early when a round changes nothing.**
5. **For "at most** `k` **roads", read from the old distances and write to a copy;** start the copy at the old values for "at most", at infinity for "exactly".
6. **Use** `long long`. With negative costs the distances can reach `-n * 10^9` or worse, and a cycle can be repeated.

### Why it works

**In one breath.** After round `r` the distance of every town is at most the cost of the best route with at most `r` roads, and every distance is the cost of some real route, so after `n - 1` rounds each is the true cheapest.

**The full argument.** Call a distance *valid* if it is the cost of some real route from the source. The source starts at 0, a valid distance, and a relaxation sets `dist[b] = dist[a] + c`, a valid distance plus one road, which is again the cost of a real route. So every finite distance is the cost of a real route, and it is never below the true distance `δ`.

*Claim.* After round `r`, `dist[v] ≤` the cost of every route to `v` with at most `r` roads. Proof by induction on `r`. For `r = 0` the only route is the empty one to the source, with cost 0. Suppose it holds for `r - 1`, and take a route to `v` with at most `r` roads. Let its last road be `a → v`. The part before it is a route to `a` with at most `r - 1` roads, so `dist[a]` after round `r - 1` is at most its cost. In round `r` the road `a → v` is read, and at that moment `dist[a]` is at most that value (it can only have fallen). So after the relaxation `dist[v]` is at most the cost of the whole route.

*No negative cycle.* A cheapest route to `v` can be chosen without repeating a town: removing a cycle of cost zero or more does not make it dearer. So it has at most `n - 1` roads, and after round `n - 1` we have `dist[v] ≤ δ(v)` and also `dist[v] ≥ δ(v)`. The distances are final, and round `n` changes nothing.

*A negative cycle reachable from the source.* Suppose round `n` changed nothing, though a negative cycle is reachable. Then every road satisfies `dist[b] ≤ dist[a] + c` for all roads on the cycle, with `dist` finite along it. Add these inequalities round the cycle: the `dist` terms cancel, and we get `0 ≤` the cycle's cost, which is negative. That is a contradiction. So round `n` must change something.

*Difference constraints.* A set of numbers `d` that satisfies `d_b ≤ d_a + c` for every road is exactly a solution of the rules `x_b - x_a ≤ c`. With the hidden source, `dist` is a solution if there is no negative cycle, because it satisfies every road. It is the largest one with all values at most 0, because every solution `x` with `x ≤ 0` satisfies `x_v ≤ x_u + cost(path)` for the cheapest path from the hidden source to `v`, which is `dist[v]`. If a negative cycle exists, adding the inequalities round it gives `0 ≤` something negative, so no solution exists.

**Check on the tiny example.** In the first run the distances are final after round 3, as the claim says (the cheapest route has 3 roads), and round 4 finds no change. With the extra road, round 4 changes distances: the loop is negative. The stress tests compare the limited-roads search with a depth-first enumeration of all walks of at most `k` roads, and the constraint solver with Floyd–Warshall, on a thousand random inputs each.

### What it costs

Each round reads every road once, so one round costs `O(m)` and the whole algorithm `O(n m)`. For `n = m = 2 * 10^5` that is `4 * 10^10`, too slow. For `n, m ≤ 3000` it is `9 * 10^6`, which is fast. The limited-roads version costs `O(k m)` with an extra array of `n` numbers.

Early exit often brings the real cost far below `n m`, but the worst case needs about `n` rounds, as the second table of [[GR-04.04]] shows for a path.

### Example problem E1: at most k roads

> **Problem.** There are `n` towns and `m` one-way roads `a b c`. The cost `c` may be negative (a refund). Print the least total cost of a walk from town 1 to town `n` that uses at most `k` roads, or `-1` if there is none. A walk may use a road or a town more than once.
>
> Limits: `1 ≤ n ≤ 1000`, `0 ≤ m ≤ 5000`, `0 ≤ k ≤ 1000`, `-10^9 ≤ c ≤ 10^9`.
>
> Example: roads 1→2 (4), 2→3 (4), 1→3 (9). With `k = 2` the answer is 8, and with `k = 1` it is 9. With roads 1→2 (−3), 2→1 (1), 2→3 (1) and `k = 20`, the answer is −20: the walk goes round the loop 2→1→2 nine times.

**Plan.**
1. **Distances** with `dist[1] = 0`, everything else infinity.
2. `k` **rounds.** In each, copy `dist` to `next`, relax every road reading from `dist` and writing to `next`, then replace `dist` by `next`.
3. **Stop early** if a round changes nothing.
4. **Print** `dist[n]`, or `-1` if it is still infinity.

{{code: GR-04/atmost.teach.cpp region=solve}}

Reading from `best` and writing to `next` is what keeps the meaning "at most `round` roads". The copy starts as `best`, so a route that is already good stays. The answer needs `long long` because `k` roads of cost `10^9` can reach `10^12`.

The program was compared with a plain one that tries every walk of at most `k` roads by depth-first search. The random inputs have up to 5 towns, up to 8 roads, `k` up to 5 and costs from −4 to 9. The hand-made inputs include one town with `k = 0` and `k = 3`, two towns with `k = 0` (impossible), a road in the wrong direction, `k` too small for a two-road route, a negative loop with a large `k`, and a loop at town 1.

**Cost.** `O(k m)`.

**Contest version.**

{{code: GR-04/atmost.contest.cpp region=snippet}}

### Example problem E2: schedule gaps

> **Problem.** A schedule has `n` events with start times `x_1, ..., x_n`, which are whole numbers that must be at most 0. There are `m` rules `a b c`, each meaning `x_b - x_a ≤ c`. Print the largest possible value of `x_1 + ... + x_n`, or `NO` if the rules cannot all hold.
>
> Limits: `1 ≤ n ≤ 1000`, `0 ≤ m ≤ 5000`, `-10^9 ≤ c ≤ 10^9`.
>
> Example: rules `1 2 -3`, `2 3 -1`, `3 1 5` give `-7`: the largest choice is `x = (0, -3, -4)`. Rules `1 2 -3` and `2 1 2` give `NO`: adding them gives `0 ≤ -1`.

**Plan.**
1. **Each rule is a road** `a → b` of cost `c`.
2. **A hidden source** reaches every town at cost 0, so start every `x_i` at 0.
3. **Bellman–Ford:** repeat the relaxation. If a round changes nothing, stop and print the sum. If round `n` still changes something, print `NO`.

{{code: GR-04/gaps.teach.cpp region=solve}}

The starting value 0 for every `x_i` is the road from the hidden source. The hidden source adds one town, so `n + 1` towns are in play and `n` rounds suffice: a cheapest route from the hidden source has at most `n` roads, the first being the one from the source itself. The answer is a sum of `n` values, each up to about `n * 10^9` in size, so it fits in `long long`.

The program was compared with a plain one that runs Floyd–Warshall on the constraint graph with the hidden source, and says `NO` if some town has a negative distance to itself. The random inputs have up to 5 events and up to 8 rules, with costs from −2 or −6 up to 7. The hand-made inputs include one event with no rule, with the rule `x_1 - x_1 ≤ 0` and with `x_1 - x_1 ≤ -1` (impossible), two events with a rule that forces a gap, two rules that contradict each other, two rules that fit, a negative loop of three rules, and three rules in a line with a cheap shortcut.

**Cost.** `O(n m)`.

**Contest version.**

{{code: GR-04/gaps.contest.cpp region=snippet}}

### Where the picture breaks

> [!picture] Where the rounds of news stop helping
> The rumour explains the rounds. It leaves out some points.
>
> | The rumour says | What to remember |
> |---|---|
> | round `r` knows routes of at most `r` roads | exactly so only with a copy. In-place updates may use more roads in the same round, which is faster but loses the meaning |
> | after `n - 1` rounds everything is known | only when there is no negative cycle. With one, distances keep falling for ever |
> | all towns end up with a distance | towns that cannot be reached from the source stay infinite. A negative cycle that the source cannot reach does no harm |
> | one cycle ruins every town | only the towns reachable from the cycle. The others keep correct distances, and some problems ask you to separate the two groups |
> | the news is the cost | a distance is the cost of a real route. It is not the number of roads, so "round count" and "distance" are different things |
> | it is slow | `O(n m)` is slow for big graphs but unbeatable in simplicity, and early exit helps a lot in practice |

### Mistakes and misconceptions

> [!watch] Adding to infinity
> If `dist[a]` is a huge number standing for infinity and the cost is negative, `dist[a] + c` can look smaller than `dist[b]` when `dist[b]` is also huge. A town that cannot be reached appears reachable. Skip the road when `dist[a]` is infinite.

> [!watch] Running only `n - 1` rounds and trusting the result
> If a negative cycle exists, the answer after `n - 1` rounds is not the cheapest, and the program will not tell you. Run one more round and see if anything changes.

> [!watch] Reading from the same array in a limited-roads problem
> The in-place version lets a route in round `r` use more than `r` roads. For "at most `k` roads" the answer can then be too small. Read from the old array and write to a copy.

> [!watch] Confusing "at most `k`" with "exactly `k`"
> For "at most", the copy starts as the old distances. For "exactly", it starts as infinity. A walk with exactly `k` roads may be dearer than one with fewer.

> [!watch] Reversing the direction of a rule
> The rule `x_b - x_a ≤ c` becomes the road `a → b`, not `b → a`. With the wrong direction the solution satisfies the opposite rules, and the sum comes out different.

> [!watch] Using `int` for distances
> With a negative cycle, repeating it can drive a distance down by `10^9` every round. After 1000 rounds the number is below `-10^12`. Use `long long`.

> [!watch] Reporting a cycle that has nothing to do with the target
> Somewhere in the graph costs can fall for ever, but no road leads from there to the goal. The answer is still a normal number. Mark the towns that still improve in round `n`, spread this mark along the roads, and report "no minimum" only if the **target** is marked.

### Check yourself

**1. Rounds.** A cheapest route to town 5 has 3 roads. After how many rounds is `dist[5]` final?

<details class="answer">
<summary>Show answer</summary>

At most 3. After round 3 the distance is at most the cost of the best route with 3 roads, which is the cheapest route. With in-place updates it may be final earlier, but not later.

</details>

**2. Negative cycle.** Roads 1→2 (1), 2→3 (−5), 3→2 (2). Is there a negative cycle reachable from town 1?

<details class="answer">
<summary>Show answer</summary>

Yes. The loop 2→3→2 costs −5 + 2 = −3 each time round. Town 1 reaches town 2, so the loop is reachable, and every round makes towns 2 and 3 cheaper.

</details>

**3. At most or exactly.** Roads 1→2 (5), 2→1 (1), and `n = 2`. What is the cheapest walk from 1 to 2 with exactly 3 roads, and with at most 3 roads?

<details class="answer">
<summary>Show answer</summary>

At most 3: the direct road, cost 5. Exactly 3: 1→2, 2→1, 1→2 with cost 5 + 1 + 5 = 11. A walk with exactly three roads has to go round the loop once.

</details>

**4. Constraints.** The rules are `x_2 - x_1 ≤ 4` and `x_1 - x_2 ≤ -5`. Is there a solution?

<details class="answer">
<summary>Show answer</summary>

No. The roads 1→2 (4) and 2→1 (−5) form a cycle of cost −1. Adding the rules gives `0 ≤ -1`, which is false.

</details>

**5. Cost.** `n = 3000`, `m = 3000`. Is Bellman–Ford fast enough in the worst case?

<details class="answer">
<summary>Show answer</summary>

`n m = 9 * 10^6` relaxations at most, which is fast. For `n = m = 2 * 10^5` it would be `4 * 10^10`, far too slow.

</details>

**6. Spot the bug.** A program relaxes `dist[a] + c < dist[b]` without testing that `dist[a]` is finite, with `INF = 10^18`. A road of cost −5 leaves a town that cannot be reached. What goes wrong?

<details class="answer">
<summary>Show answer</summary>

`dist[a]` is `10^18`, so `10^18 - 5` is less than `dist[b] = 10^18`. The target looks reachable with distance `10^18 - 5`, and the answer is wrong. The road must be skipped when `dist[a]` is infinite.

</details>

### Variants and extensions

- **Which towns are ruined by a negative cycle.** After `n` rounds, run `n` more rounds and mark every town whose distance still falls, or search from the towns that fell in round `n`. Those are the towns reachable from a negative cycle.
- **Fewest roads among the cheapest routes.** Use the pair `(cost, roads)` as the distance and compare it as a pair.
- **A cap on the number of roads that changes the structure.** For large `k` with no negative cycle, `k = n - 1` already gives the plain answer, so a larger `k` can be cut to `n - 1`.
- **Matrix form.** The "exactly `k` roads" table is a power of a matrix in the (min, +) algebra, which gives a faster method for huge `k` on a small graph.
- **Reading the cycle.** Keep a `parent` array and walk back from a town that still changes in round `n`; this prints a negative cycle, with the walk-back idea of [[GR-03.05]].
- **Feasibility of schedules.** Constraints of the form `x_b ≤ x_a + c` come up in timetables, in layouts, and in tasks with start and end times.

### What to practise next

- Go on to [[GR-04.04]] for SPFA, which keeps the idea and skips the work that is not needed, and for Floyd–Warshall.
- Run Bellman–Ford by hand on the roads of the trace with the order of the roads reversed, and count the rounds.
- Write three rules on your own for a weekly timetable (for example "lunch at least 30 minutes after the meeting ends") and decide by hand if they can be satisfied.

### Quick recap

- Bellman–Ford relaxes every road in rounds; round `r` is right for routes of at most `r` roads.
- Without a negative cycle, `n - 1` rounds suffice and a round with no change means stop. A change in round `n` shows a negative cycle.
- Skip roads from towns that are still at infinity.
- For "at most `k` roads", read from the old array and write to a copy; for "exactly", start the copy at infinity.
- Rules of the form `x_b - x_a ≤ c` are roads of cost `c`; start every value at 0 and look for a negative cycle.
- Cost: `O(n m)` for the plain algorithm, `O(k m)` for `k` rounds.

---
id: GR-05.07
title: "Minimax paths"
level: L4
hard: false
prereqs: [GR-05.01, GR-05.04]
cues: ["minimax paths", "bottleneck path", "minimize the maximum edge on a path", "smallest possible dearest road", "path lies on the minimum spanning tree", "bottleneck between two towns", "sum of bottlenecks over all pairs", "all pairs minimax", "binary search on the limit with union find", "the merge that first joins two towns", "pairs finished at each merge", "widest path versus minimax", "highest point on the route", "flood level", "smallest D such that connected"]
---

> [!story] The hiker and the passes
> A hiker wants to walk from one valley to another. Every path crosses mountain passes, and each pass has a height. The hiker does not care how long the walk is. What matters is the highest pass on the way, because that is where the weather is worst. Among all routes, the hiker picks one whose highest pass is as low as possible. The route is rarely the shortest and rarely the direct path. Yet there is a quiet fact: the best such route can always be found among the roads of the minimum spanning tree.

A **minimax path** between two towns minimises the largest cost on the path. The value of the best path is the **bottleneck** between the two towns. Shortest-path algorithms add costs along a route; here only the largest cost matters. This section shows three ways to compute bottlenecks and why the spanning tree holds all the answers.

### The picture: raise the water until the valleys meet

> [!picture] Rising water
> Imagine the water level rising from zero. A road is open once the level reaches its cost. At first no two towns are connected. As the level rises, groups of towns become connected. The bottleneck between two towns is the level at which they first meet.
>
> | In the water story | In the program |
> |---|---|
> | the water level | a limit `D` |
> | a road under water | a road with cost at most `D` |
> | two valleys that meet | two groups that become one |
> | the level when two towns first meet | the bottleneck of the pair |
> | one rise of the water | Kruskal: add roads in increasing order |
> | the highest pass on the best route | the dearest road on the path in the spanning tree |

![A path of six towns along the cheapest tree with road costs three, two, five, four, four. The dearest road, three to four with cost five, decides the bottleneck between towns one and six. Below, the two groups it joins.](img/minimax.svg)

{{trace: GR-05/minimax.trace.md}}

### The idea in plain words

**Three views of one number.**
1. **Threshold view.** `bottleneck(a, b) ≤ D` exactly when `a` and `b` are connected using only roads of cost at most `D`. This turns the problem into a yes/no connectivity question that you can test with a union-find or a search.
2. **Kruskal view.** Run Kruskal. At the moment a road of cost `w` first puts `a` and `b` into the same group, `bottleneck(a, b) = w`. Before that moment no route of roads cheaper than `w` exists.
3. **Tree view.** In a minimum spanning tree, the path between `a` and `b` is a minimax path. Its largest road is the bottleneck.

**One structure, all pairs.** The spanning tree answers every pair. Kruskal can also count how many pairs are finished at each merge: when two groups of sizes `s` and `t` merge, exactly `s * t` pairs get their bottleneck equal to the cost of the merging road. That gives the sum over all pairs in one pass (E2).

**Several pairs at once.** To make `k` pairs of towns all connected with the smallest limit, binary search on the limit `D` and test connectivity of all pairs (E1). The answer is the largest bottleneck among the pairs.

**Not the shortest path.** A route that minimises the largest cost may be long, and the direct road may be worse than a detour. In the four-town example below, the direct road costs 4 but a two-road detour has a worst road of 3.

**Mirror image.** If the problem asks for the route whose *smallest* road is as large as possible (the widest path), do the same with the maximum spanning tree ([[GR-05.06]]).

**Compared with Dijkstra.** A Dijkstra variant that keeps the largest cost so far, instead of the sum, also finds a minimax route from one start town ([[GR-04.06]]). It costs `O(m log n)` for each start. The spanning tree approach prepares everything once and then answers any pair.

### A tiny example by hand

Four towns: `1-2` costs 4, `2-3` costs 1, `3-4` costs 3, `1-4` costs 2, `1-3` costs 5. The minimum spanning tree is `2-3` (1), `1-4` (2), `3-4` (3) with the shape `2 - 3 - 4 - 1`.

**Pair (1, 2).** The direct road costs 4. The tree path is `1-4`, `4-3`, `3-2` with costs 2, 3, 1; the largest is 3. So `bottleneck(1, 2) = 3`, better than the direct road.

**By Kruskal.** The groups merge as follows: `2-3` (cost 1) makes `{2,3}`. `1-4` (cost 2) makes `{1,4}`. `3-4` (cost 3) joins `{2,3}` with `{1,4}`; this is the first time towns 1 and 2 are in one group, so the answer is 3.

**All pairs.** Finished pairs per merge: cost 1 finishes `(2,3)`; cost 2 finishes `(1,4)`; cost 3 finishes `2 * 2 = 4` pairs. The sum is `1 + 2 + 4 * 3 = 15`.

### The precise version

**One pair, by the Kruskal view.** Sort the roads by cost. Unite them one by one. As soon as `find(s) == find(t)`, the cost of the road united a moment ago is the answer. If the list ends first, the towns are not connected.

{{code: GR-05/snippets.cpp region=bottleneck}}

**Many pairs, one limit (threshold view).** Sort the roads. For a candidate limit, unite the cheapest roads and test all pairs. Binary search on the number of roads used.

**All pairs, summed.** Run Kruskal with sizes. At each merge add `cost * size_a * size_b`.

Rules to remember:

1. **Think "levels".** The bottleneck is the level at which the two towns first meet.
2. **The direct road is only one candidate.** A detour with smaller worst road is better.
3. **Pairs in the same group already have their answer.** A later road does not change it.
4. **Use sizes to count pairs.** A merge of groups with `s` and `t` towns finishes exactly `s * t` pairs.
5. **Check overflow.** `s * t * w` can reach `2 * 10^10 * 10^6`; use `long long` and keep costs within the limit.
6. **Distinguish minimax from shortest.** If the problem adds costs along the route, it is not minimax.

### Why it works

**In one breath.** All roads of cost below `w` cannot join `a` and `b` if the first group-merge of `a` and `b` happens at cost `w`; and the roads of cost at most `w` already do, so `w` is the best possible worst road.

**Kruskal view.** Let `w` be the cost of the road that first joins `a` and `b` in Kruskal's run. Before that road, every road of cost less than `w` has been united (and some of cost `w`). If a route from `a` to `b` had all roads cheaper than `w`, the ends would be in one group before the road was read, a contradiction. So every route has a road of cost at least `w`. After the road, a route of roads of cost at most `w` exists (the picked roads). So the best worst road is exactly `w`.

**Tree view.** Let `T` be a minimum spanning tree and `P` the path of `T` between `a` and `b`, with largest road `e` of cost `w(e)`. Suppose some route `R` has all its roads cheaper than `w(e)`. Remove `e` from `T`: the tree splits into two parts with `a` and `b` on different sides, a cut. The route `R` joins `a` to `b`, so it crosses the cut at a road `f` with `w(f) < w(e)`. Then `T - e + f` is a spanning tree cheaper than `T`: a contradiction. So `P` is a minimax path.

**Counting pairs.** A pair is finished at the merge that first puts its two towns in one group. At a merge of groups `A` and `B`, the new pairs are those with one town in `A` and one in `B`: `|A| * |B|` of them, all with bottleneck equal to the merging road's cost.

**Check on the tiny example.** Merge sizes were `1 * 1`, `1 * 1` and `2 * 2`, with pairs counts 1, 1 and 4: these add up to 6, which is every pair of four towns.

### What it costs

One pair or all pairs: sort `O(m log m)`, then `O(m α(n))` for the loop. The binary search of E1 makes about `log2 m` probes, and each probe rebuilds the union-find in `O((m + k) α(n))`, so the whole is `O((m + k) log m)`. Memory `O(n + m)`.

Many individual pair queries on the same graph can be answered quickly by the spanning tree and a lowest-common-ancestor structure ([[GR-05.10]]).

### Example problem E1: convoy

> **Problem.** `n` towns and `m` roads `a b w` are given, together with `k` pairs of towns. A convoy limit `D` allows only roads of cost at most `D`. Find the smallest `D` (a non-negative integer) such that every one of the `k` pairs is connected using roads within the limit. Print `0` if no road is needed (for example when `k = 0`), or `-1` if some pair can never be connected.
>
> Limits: `1 ≤ n ≤ 2 * 10^5`, `0 ≤ m, k ≤ 5 * 10^5`, `1 ≤ w ≤ 10^9`.
>
> Example: the six-town network from the traces with pairs `(1, 6)` and `(2, 3)` prints `5`. Towns 2 and 3 are connected by a road of cost 2. Towns 1 and 6 first meet when the road `3-4` of cost 5 joins `{1,2,3}` with `{4,5,6}`. The limit must cover the worse pair, 5.

**Plan.**
1. **Sort the roads by cost.**
2. **Test the full list.** If not all pairs are connected even with all roads, print `-1`.
3. **Test with no roads.** If all pairs are already trivial (both towns equal), print `0`.
4. **Binary search** on the number of roads `c` in the cheapest prefix: the smallest `c` for which the pairs are all connected.
5. **Print the cost of the** `c`**-th road.** It is the dearest of the cheapest `c`.

{{code: GR-05/convoy.teach.cpp region=solve}}

The program was compared with a brute force that tries every limit from 0 upwards, builds the connectivity of the towns with the roads within the limit by the closure of a table, and checks the pairs. The random inputs have 1 to 7 towns, 0 to 9 roads with costs 1 to 9 and 0 to 3 pairs. The hand-made inputs include one town with no road and no pair (0), one town with a pair of the town with itself (0), two towns with a pair but no road (`-1`), two towns joined by one road of cost 7 (7), three towns where the pairs need roads of cost 3 and 9 (9), a triangle with costs 4, 4, 9 and the pair `(1, 3)` (4), a chain with a cheap and a dear road and two pairs (8) and a case with no pairs at all (0).

**Cost.** `O(m log m)`.

**Contest version.**

{{code: GR-05/convoy.contest.cpp region=snippet}}

### Example problem E2: the sum over all pairs

> **Problem.** A connected network of `n` towns and `m` roads `a b w` is given. For each pair of different towns, let its bottleneck be the smallest possible dearest road on a route between them. Print the sum of the bottlenecks over all `n(n - 1)/2` pairs.
>
> Limits: `1 ≤ n ≤ 2 * 10^5`, `0 ≤ m ≤ 5 * 10^5`, `1 ≤ w ≤ 10^6`.
>
> Example: the six-town network from the traces prints `65`. The merges are `2-3` (1 pair at cost 2), `1-2` (2 pairs at cost 3), `4-5` (1 pair at cost 4), `5-6` (2 pairs at cost 4) and `3-4` (9 pairs at cost 5): `2 + 6 + 4 + 8 + 45 = 65`.

**Plan.**
1. **Sort the roads by cost.**
2. **Run Kruskal with group sizes.**
3. **At each merge** add `cost * size_a * size_b` to the answer.
4. **Print the sum.**

{{code: GR-05/allpairs.teach.cpp region=solve}}

The program was compared with a brute force that fills a table with the best worst road for every pair using a Floyd–Warshall pass in which a route is worth its dearest road, and adds up the table. The random inputs have 1 to 6 towns, a random tree plus up to four extra roads (self-loops and parallel roads included), costs from 1 to a bound between 1 and 9. The hand-made inputs include one town (0), two towns with one road, a triangle of equal costs (3), two roads of cost `10^6` (a total of `3 * 10^6`, with three pairs), a chain with costs 1, 5, 2 and a complete four-town graph with six different costs.

**Cost.** `O(m log m)`.

**Contest version.**

{{code: GR-05/allpairs.contest.cpp region=snippet}}

### Where the picture breaks

> [!picture] Where the rising water stops helping
> The rising-water picture explains the bottleneck. It leaves out some points.
>
> | The picture says | What to remember |
> |---|---|
> | the best route is the one with the lowest highest pass | that is minimax; it can be much longer than the shortest route |
> | one level opens everything below it | roads exactly at the level open together; the answer is the level, not the number of roads |
> | the tree has the answers | the tree path gives the value; it need not be the route you would drive |
> | the answer is a path | the algorithm returns a number; a path comes from the tree |
> | minimax and widest are different | they are mirror images: use the minimum tree for one and the maximum tree for the other |
> | the sum is cheap | the sum counts `n²` pairs but needs only `n` merges, and its size needs 64-bit integers |

### Mistakes and misconceptions

> [!watch] Adding up the costs
> From 1 to 2 the tree path has the costs 2, 3, 1. The sum is 6, the bottleneck 3. Use `max(d, w)` instead of `d + w`.

> [!watch] Taking the direct road
> Between 1 and 2 there is a road of cost 4. The detour 1–4–3–2 has nothing dearer than 3. The bottleneck is 3, not 4. Look at the path in the smallest spanning tree, not at the edge between the two towns.

> [!watch] Counting pairs again at later roads
> The pair (2, 3) is joined by the road of cost 1. When a road of cost 5 between the same groups is read later, nothing changes for it. Count pairs only at a real merge: size times size.

> [!watch] Mixing up the two questions
> "The dearest road shall be as cheap as possible" needs the smallest tree. "The weakest bridge shall be as strong as possible" needs the largest one. With the wrong tree the output looks plausible. Write the wish as one sentence with "largest" and "smallest" first.

> [!watch] Forgetting that towns may not be connected
> If a pair has no route, the answer is not a number; E1 prints `-1`.

> [!watch] A 32-bit sum
> `n = 2 * 10^5` gives `2 * 10^10` pairs. With costs up to `10^6` the total reaches `2 * 10^16`.

> [!watch] Walking the tree path for every question
> On a path of 200,000 towns one walk costs up to 200,000 steps. For as many questions that is 4 · 10^10. The answer to a single question is right, the program is too slow. Store the largest cost for jumps of length 1, 2, 4, … as in binary lifting: 18 steps per question.

### Check yourself

**1. The direct road.** Towns `a` and `b` are joined by a road of cost 10, and by a detour of two roads of costs 4 and 7. What is the bottleneck?

<details class="answer">
<summary>Show answer</summary>

7. The detour's worst road is 7, which beats the direct road of 10.

</details>

**2. Pairs at a merge.** Groups of size 3 and 5 merge by a road of cost 8. How many pairs get bottleneck 8?

<details class="answer">
<summary>Show answer</summary>

`3 * 5 = 15` pairs.

</details>

**3. Threshold.** Is `bottleneck(a, b) ≤ 6` the same as "`a` and `b` are connected by roads of cost at most 6"?

<details class="answer">
<summary>Show answer</summary>

Yes. A route with all roads at most 6 has worst road at most 6, and the other way round.

</details>

**4. Tree path.** The minimum spanning tree path from `a` to `b` has roads 2, 9, 4. What is `bottleneck(a, b)`?

<details class="answer">
<summary>Show answer</summary>

9, the dearest road on the tree path.

</details>

**5. Several pairs.** Three pairs have bottlenecks 4, 7 and 5. What is the smallest limit that connects all three?

<details class="answer">
<summary>Show answer</summary>

7, the largest of the three.

</details>

**6. Widest path.** Which spanning tree gives the route whose smallest road is as large as possible?

<details class="answer">
<summary>Show answer</summary>

The maximum spanning tree. It is the mirror image of the minimax result.

</details>

### Variants and extensions

- **A single pair by binary search.** Test `D` with a graph search instead of a union-find.
- **Many queries.** Build the minimum spanning tree and answer each pair with the largest road on a tree path (lowest common ancestor with maxima, [[GR-05.10]]).
- **Minimax with a start town only.** A modified Dijkstra, as in [[GR-04.06]].
- **Widest path.** Use the maximum spanning tree ([[GR-05.06]]).
- **Counting pairs under a limit.** Merge sizes tell you how many pairs have bottleneck at most `D`.
- **Minimise the largest road of the whole network.** The largest road of any minimum spanning tree is the smallest `D` that connects the graph at all.

### What to practise next

- Compute the bottleneck for three pairs of the six-town network by hand with the rising-water picture.
- Modify E2 to print how many pairs have bottleneck at most `D` for a given `D`.
- Continue with [[GR-05.08]]: the next best network.

### Quick recap

- The bottleneck of two towns is the smallest possible largest road on a route between them.
- It equals the cost of the Kruskal merge that first joins the two towns, and the largest road on their path in the minimum spanning tree.
- `bottleneck(a, b) ≤ D` exactly when the towns are connected by roads of cost at most `D`.
- A merge of groups of sizes `s` and `t` finishes `s * t` pairs at the cost of the merging road.
- Several pairs need the largest of their bottlenecks, found by binary search or by reading Kruskal's run.
- The widest path is the same with the maximum spanning tree.

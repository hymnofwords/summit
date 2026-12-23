---
id: GR-05.01
title: "Kruskal with DSU"
level: L4
hard: false
prereqs: [LNG-18]
cues: ["Kruskal with DSU", "Kruskal's algorithm", "minimum spanning tree", "MST", "spanning tree", "cheapest network", "sort edges by weight", "union find", "DSU", "greedy edge selection", "connect all towns at least cost", "n minus 1 edges", "spanning forest", "cable laying", "cheapest cabling", "edge list sorted", "skip an edge that closes a cycle", "early exit after n minus 1 picks", "virtual node trick", "super source", "free links already built", "contract components"]
---

> [!story] The cable company
> A small company has to wire `n` offices together. Any two offices can be joined by a cable of a known price, but not every pair is allowed: some walls cannot be crossed. The boss wants every office to be able to reach every other one, through other offices if needed, and wants the total price of the cables to be as small as possible. The first idea is to try every set of cables and keep the cheapest one that works. With only 30 possible cables that is already more than a billion sets. The second idea is much shorter: go through the price list from the cheapest cable upwards, and lay every cable that connects two offices that are not yet connected. This section shows why that short idea is right, and how a union-find ([[DS-06.02]]) makes it fast.

A **spanning tree** of a connected graph uses all `n` towns and exactly `n - 1` of its roads, so that every town can reach every other town and there is no cycle. A **minimum spanning tree** (MST) is a spanning tree whose total cost is as small as possible. This section builds one with **Kruskal's algorithm**. The next sections show other ways to build it ([[GR-05.02]], [[GR-05.03]]) and why all of them are correct ([[GR-05.04]]).

### The picture: a shopping list sorted by price

> [!picture] Ticking the cheap cables first
> Think of a shopping list of all possible cables, sorted from the cheapest to the dearest. You walk down the list with a pen. For each cable you ask one question: "are these two offices already connected through cables I have ticked?" If not, you tick it. If yes, you cross it out, because it would close a loop.
>
> | In the shopping list | In the program |
> |---|---|
> | the sorted list of cables | the edge list sorted by cost |
> | a ticked cable | an edge kept in the tree |
> | a crossed-out cable | an edge skipped because both ends are already in one group |
> | "already connected through ticked cables" | `find(a) == find(b)` in the union-find |
> | ticking a cable | `unite(a, b)`: two groups become one |
> | a loop of cables | a cycle |
> | the pen stops after `n - 1` ticks | the tree is complete: stop reading the list |

![Six towns and nine roads. The roads picked by Kruskal are thick: two to three, one to two, four to five, five to six and three to four. Road one to three is dashed. A sorted list on the right shows a tick for each picked road and a cross for the skipped road.](img/kruskal.svg)

{{trace: GR-05/kruskal.trace.md}}

### The idea in plain words

**The groups.** At the start every town is a group of its own. Whenever you pick a road, the two groups at its ends become one group. After `n - 1` picks only one group is left, which is the whole network.

**The greedy rule.** Look at the cheapest road you have not yet looked at. If it connects two different groups, it is safe to take it. If it connects two towns of the same group, taking it would close a cycle, which spends money and adds nothing. So skip it.

**Why only a union-find is needed.** The question "are `a` and `b` already connected?" is asked once per road. With a union-find ([[DS-06.01]], [[DS-06.02]]) each question costs almost nothing, so the whole run is dominated by the sort.

**What is a tree here?** A tree on `n` towns has `n - 1` roads. Fewer roads cannot connect everything. More roads must contain a cycle. This gives a free stopping rule: when you have `n - 1` picks, you are done.

**If the graph is not connected.** No tree can span it. Kruskal then ends with several groups and picks a **spanning forest**: a minimum spanning tree inside every component. Check `picked == n - 1` at the end if the problem promises connectivity or asks you to detect that it fails.

### A tiny example by hand

Four towns and five roads: `1-2` costs 4, `2-3` costs 1, `3-4` costs 3, `1-4` costs 2, `1-3` costs 5.

1. Sort by cost: `2-3` (1), `1-4` (2), `3-4` (3), `1-2` (4), `1-3` (5).
2. `2-3`: towns 2 and 3 are in different groups. Take it. Groups: `{1} {2,3} {4}`. Total 1.
3. `1-4`: towns 1 and 4 are in different groups. Take it. Groups: `{1,4} {2,3}`. Total 3.
4. `3-4`: town 3 is in `{2,3}`, town 4 is in `{1,4}`. Different groups. Take it. Groups: `{1,2,3,4}`. Total 6.
5. That is `n - 1 = 3` picks. Stop. The roads `1-2` and `1-3` are never even looked at.

The network is `2-3`, `1-4`, `3-4` with total 6. Roads `1-2` and `1-3` are dearer than every road of the tree, and each of them would close a cycle. Equal costs may be listed in any order. The tree can change with that order, but its total cannot ([[GR-05.05]]).

### The precise version

**Input.** `n` towns, a list of `m` roads `(a, b, w)`.

**Steps.**
1. Sort the roads by `w`, smallest first.
2. Start a union-find over the towns.
3. For each road in order: if `find(a) != find(b)`, call `unite(a, b)`, add `w` to the total, and remember the road. Otherwise skip it.
4. Stop when `n - 1` roads have been picked, or when the list ends.
5. If fewer than `n - 1` roads were picked, the graph is not connected.

{{code: GR-05/snippets.cpp region=kruskal}}

The program above stops as soon as the tree is complete. The next run measures how much of the sorted list is read before that moment on random graphs, for graphs with 2, 5 and 20 roads per town:

{{code: GR-05/sort.run.md}}

Rules to remember:

1. **Sort once, ascending.** For a maximum tree sort descending ([[GR-05.06]]).
2. **Ask** `find` **first, then** `unite`. Using the result of `unite` (true when it merged two groups) does both at once.
3. **The total can be large.** With `m` up to a million and costs up to `10^9`, use `long long` for the total.
4. **Self-loops and parallel roads are harmless.** A self-loop always fails the group test. Of two parallel roads only the cheaper one can be kept.
5. **Stop at** `n - 1` **picks.** It saves time on dense graphs and it is a correctness hint: more picks than that means a bug.
6. **Count picks to test connectivity.** If the list ends with fewer than `n - 1` picks, no spanning tree exists.

### Why it works

**In one breath.** At any moment the roads you have picked form some groups. Take the cheapest unread road `e` that leaves a group. Some cheapest network contains all your picks and also `e`, because if it did not, you could add `e` to it, which closes a cycle, and remove a road of that cycle that leaves the same group; that road costs at least as much as `e`, so the network does not get dearer.

**The argument.** Let `T` be a cheapest network that contains all the roads picked so far. Suppose Kruskal now picks `e = (a, b)` and `e` is not in `T`. Adding `e` to `T` creates exactly one cycle. That cycle starts at `a`, ends at `b`, and so it has to cross from the group of `a` (the group that `e` leaves) to the outside at some other road `f`. Road `f` is in `T`, and `f` is not picked, because the picked roads never leave a group. It was not skipped either, because a skipped road has both ends in one group and `f` leaves a group. So `f` is still unread, and since Kruskal reads the list in order, `f` costs at least as much as `e`. So `T - f + e` is still a spanning tree, still contains all picks, and costs no more than `T`. By induction Kruskal never makes a pick that every cheapest network refuses. The skipped roads are cycle-closers, and a road that closes a cycle of picked roads is not needed because the groups it connects are already one.

This is the **cut rule** in a special form. [[GR-05.04]] states it for any cut and proves both rules cleanly.

**Check on the tiny example.** Before the third pick the groups were `{1,4}` and `{2,3}`. The cheapest road leaving `{2,3}` is `3-4` (3), which is cheaper than the other two ways out, `1-2` (4) and `1-3` (5). Kruskal took exactly that road.

### What it costs

Sorting `m` roads costs `O(m log m)`. The loop makes at most `2m` `find` calls and `n - 1` merges, which is `O(m α(n))` ([[DS-06.07]]). Memory: the edge list and two arrays of `n` integers. With the early stop, a dense graph needs much less than `m` steps after the sort, as the run above shows; but the sort itself still looks at every road. If you only need a few of the cheapest roads, a heap or `nth_element` could avoid a full sort, but that rarely matters.

If all costs are small integers (say below a few million), a counting sort replaces the `log m` factor. For `m = 2 * 10^6` roads a plain `std::sort` of 24-byte records takes a fraction of a second, so the standard sort is the normal choice.

### Example problem E1: power stations

> **Problem.** There are `n` villages. Building a power station in village `i` costs `c_i`. There are `m` possible cables; cable `j` joins villages `a_j` and `b_j` and costs `w_j`. A village has power if it has a station or if it is joined by cables to a village that has one. Print the least total cost that gives every village power.
>
> Limits: `1 ≤ n ≤ 2 * 10^5`, `0 ≤ m ≤ 5 * 10^5`, `1 ≤ c_i, w_j ≤ 10^9`.
>
> Example: `n = 4`, prices `6 3 8 5`, cables `1-2` (2), `2-3` (2), `3-4` (1) gives `8`. One station in village 2 costs 3, and the three cables cost 2 + 2 + 1, so the total is 8. Four stations would cost 22.

**Plan.**
1. **Model the stations as roads.** Add a ground town `0`. A station in village `i` is a road `0 - i` of cost `c_i`.
2. **Every village must reach the ground town.** In the new graph, villages with power are exactly those connected to town 0. All villages have power if and only if the new graph is spanned by one tree.
3. **The cheapest answer is an MST of the new graph.** It has `n` roads on `n + 1` towns, and the new graph is always connected, because every village has its own road to town 0.
4. **Run Kruskal** over the original cables plus the `n` new roads.

{{code: GR-05/stations.teach.cpp region=solve}}

The program was compared with a brute force that tries every subset of villages as the stations and then prices the remaining villages by growing the powered set with Prim's method over the cables. The random inputs have 1 to 7 villages, 0 to 10 cables (self-loops and parallel cables included), cable costs up to a random bound between 2 and 9 and station prices a little higher. The hand-made inputs include a single village with no cable, a single village with a cable to itself, two villages with no cables (each needs its own station), two villages where the cable is cheaper than a station, a triangle of cables where one cheap station plus two cables beats three dear stations, two cables that cost more than a station, a chain of four villages with equal prices, and a triangle where three stations tie with one station plus two cables.

**Cost.** `O((n + m) log (n + m))`.

**Contest version.**

{{code: GR-05/stations.contest.cpp region=snippet}}

### Example problem E2: islands with free bridges

> **Problem.** There are `n` towns. `k` pairs of towns are already joined by free bridges. There are `m` possible ferry links `a b w` with cost `w`. Choose ferry links so that all towns can reach each other and the total cost is as small as possible. Print the number of ferry links you build and their total cost, or `-1` if it cannot be done.
>
> Limits: `1 ≤ n ≤ 2 * 10^5`, `0 ≤ k, m ≤ 5 * 10^5`, `1 ≤ w ≤ 10^9`.
>
> Example: `n = 6`, free bridges `1-2` and `5-6`, ferries `2-3` (4), `1-3` (5), `3-4` (2), `4-5` (3), `3-5` (7) gives `3 9`. The groups `{1,2}`, `{3}`, `{4}`, `{5,6}` need three links: `3-4` (2), `4-5` (3) and `2-3` (4).

**Plan.**
1. **Unite the free bridges first.** They cost nothing and are always used, so they are the starting groups.
2. **Run Kruskal on the ferries only.** Every pick joins two groups, so the number of picks is the number of ferries built.
3. **Check the group count.** If more than one group remains after all ferries, print `-1`.

{{code: GR-05/islands.teach.cpp region=solve}}

The program was compared with a brute force that tries every subset of ferry links, joins the towns with the free bridges and the chosen ferries, and keeps the cheapest subset that connects everything. The random inputs have 1 to 7 towns, 0 to 8 ferries, 0 to 3 free bridges and costs up to a random bound between 2 and 9, with self-loops and parallel ferries possible. The hand-made inputs include one town with no links, one town with a free bridge to itself and a ferry to itself, two towns with nothing (impossible, `-1`), two towns already joined by a free bridge (zero ferries, cost 0), two towns with one ferry, a triangle of equal ferries, two free bridges joined by one of three candidate ferries, and a case where a town is cut off from everything (`-1`).

**Cost.** `O((n + m + k) log (m))`.

**Contest version.**

{{code: GR-05/islands.contest.cpp region=snippet}}

### Where the picture breaks

> [!picture] Where the shopping list stops helping
> The shopping list explains the greedy rule. It leaves out some points.
>
> | The picture says | What to remember |
> |---|---|
> | a list of all possible cables | a graph that is not connected has no spanning tree; you get a forest |
> | tick when not yet connected | the test needs a union-find; a slow search per road would be too slow |
> | the cheapest cables first | for a longest-path or a maximum tree, sort the other way ([[GR-05.06]]) |
> | one list, one answer | with equal costs the picked set can differ, but the total is the same ([[GR-05.05]]) |
> | ticks are final | true: Kruskal never removes a road. Algorithms that need undo are different ([[DS-06.07]]) |
> | the cost is the price of one cable | if costs are on towns (a station, a toll), model them as roads to a new town, as in E1 |

### Mistakes and misconceptions

> [!watch] Forgetting to sort
> The input lists the roads `1-2` (4), `1-3` (5), `1-4` (2) first. Without sorting you take all three and get a connected network for 11 instead of 6. It is a tree, so no other test complains. Sort by cost before the loop.

> [!watch] Comparing towns instead of groups
> Checking `a != b` is not the test. The test is `find(a) != find(b)`: two different towns can already be connected.

> [!watch] An `int` total
> Fifty thousand roads of cost `10^9` add up to `5 * 10^13`. Declare the total as `long long`, and the costs too if they come close to the limit.

> [!watch] Stopping too early or too late
> Stopping at `n - 1` picks is correct for a connected graph. If the graph is not connected, you never reach `n - 1` picks; check the count after the loop rather than assuming a tree.

> [!watch] A sort that is not stable with ties
> The total does not depend on how equal costs are ordered. If the problem asks for the chosen roads, remember that different orders give different valid answers; read whether any answer is accepted.

> [!watch] Treating Kruskal as "cheapest roads, period"
> The cheapest roads are not all in the tree: a cheap road inside a group is skipped. The tree is the cheapest set that keeps everything connected, not the `n - 1` cheapest roads.

> [!watch] Paying for roads that exist already
> Some roads are already built, and the question is what is missing. If you start with single towns, you may pay again for a connection that exists. First unite the ends of all finished roads, at the cost 0. Then run Kruskal over the rest, and stop when one group is left.

### Check yourself

**1. How many roads?** A connected graph has 10 towns and 40 roads. How many roads does Kruskal pick?

<details class="answer">
<summary>Show answer</summary>

Nine, which is `n - 1`. Each pick joins two groups and there are ten groups at the start, so nine merges leave one group.

</details>

**2. Which roads?** Four towns, roads `1-2` (1), `2-3` (1), `1-3` (1), `3-4` (5). Which roads can Kruskal pick, and what is the total?

<details class="answer">
<summary>Show answer</summary>

Two of the three roads of cost 1, and road `3-4`. The third cost-1 road closes a cycle. The total is 7 in every case.

</details>

**3. Why the first road is always taken.** Why does Kruskal always take the first road of the sorted list?

<details class="answer">
<summary>Show answer</summary>

At the start every town is a group of its own. The first road joins two different towns, so it cannot close a cycle, unless it is a self-loop. A self-loop is skipped because `find(a) == find(a)`.

</details>

**4. A disconnected graph.** The graph has two components. What does the loop do and how do you detect it?

<details class="answer">
<summary>Show answer</summary>

It picks a minimum spanning tree in each component, which gives `n - 2` picks. Since the count is less than `n - 1`, the graph is not connected.

</details>

**5. Station prices.** In E1 all stations cost more than every cable. What does the answer look like?

<details class="answer">
<summary>Show answer</summary>

Exactly one station is built, in the cheapest village of its cable component, and the rest of the villages are reached by cables. The ground-town MST does that: the cheapest ground link is the first one used and all other ground links are skipped as cycle-closers.

</details>

**6. Where is the sort?** Which line of Kruskal costs the most for `m = 10^6` roads?

<details class="answer">
<summary>Show answer</summary>

The sort, which is `O(m log m)`, about 20 million comparisons. The union-find part costs a few million steps.

</details>

### Variants and extensions

- **Prim** grows one tree instead of merging groups ([[GR-05.02]]); better for dense graphs.
- **Borůvka** merges all groups at once, round by round ([[GR-05.03]]); good for graphs that are never written out.
- **Virtual town** (E1): costs on towns become roads to a new town. The same idea models "a free option at each town".
- **Contracting known links** (E2): any links that must be in the tree are united first.
- **A forced road**: to force a road `e` into the tree, unite its ends first, add its cost, then run Kruskal on the rest.
- **Spanning forest**: the same code on a disconnected graph; count the groups at the end.
- **Maximum tree**: sort descending ([[GR-05.06]]).

### What to practise next

- Write the program from memory without the union-find struct, using a recursive `find`.
- Generate a random graph with equal costs and see that different tie orders give different roads but the same total.
- Continue with [[GR-05.02]]: the same answer by a different method.

### Quick recap

- A spanning tree has `n - 1` roads and no cycle. A minimum spanning tree is the cheapest one.
- Kruskal: sort the roads, keep a road when its ends are in different groups, stop at `n - 1` picks.
- A union-find answers "same group?" in near-constant time; the sort costs `O(m log m)`.
- If fewer than `n - 1` roads are picked, the graph is not connected.
- Costs on towns turn into roads to an extra town; links that already exist are united first.
- Total costs can exceed 32 bits: use `long long`.

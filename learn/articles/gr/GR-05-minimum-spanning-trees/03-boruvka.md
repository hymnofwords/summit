---
id: GR-05.03
title: "Borůvka"
level: L4
hard: false
prereqs: [GR-05.01]
cues: ["Borůvka", "Boruvka's algorithm", "Sollin's algorithm", "every component picks its cheapest outgoing edge", "rounds of merging", "number of components halves", "log n rounds", "tie breaking by edge index", "cheapest edge out of each component", "MST of an implicit graph", "complete graph with a cost formula", "prefix and suffix best two from different components", "parallel MST", "best and second best from different groups", "cycle from equal costs"]
---

> [!story] Club merger day
> A school has `n` clubs, and each pair of neighbouring clubs knows how much it would cost to merge them. On merger day every club looks at its own neighbours and puts a note in the box: "we want to merge with the neighbour that is cheapest for us". At the end of the day all notes are carried out at once. The next day the merged clubs do the same, and so on. Nobody sorts a global list. Nobody keeps a single growing blob. Each day, the number of clubs at least halves, because every club has been merged with at least one other. After about `log2 n` days only one club is left.

Kruskal ([[GR-05.01]]) sorts all roads once. Prim ([[GR-05.02]]) grows one group. **Borůvka's algorithm** is the oldest of the three: it grows every group at the same time. It is the right tool when the roads are not written down, when they are generated cleverly, or when the work can be done in parallel.

### The picture: every group raises one hand

> [!picture] A round of notes
> In every round, each group looks at the roads that leave it and raises a hand for the cheapest one. All raised roads are added together.
>
> | In the club day | In the program |
> |---|---|
> | a club | a group (a connected piece of the tree built so far) |
> | the note "merge with this neighbour" | the cheapest road leaving the group |
> | two clubs write the same note | the same road is picked by both of its groups and added once |
> | all notes carried out at once | all picked roads are united in one pass at the end of the round |
> | a merger day | one round: scan all roads, then merge |
> | the number of clubs at least halves | every group is merged with at least one other |

![The six towns. In the first round every town picks its cheapest road: town one picks one to two, towns two and three pick two to three, towns four and five pick four to five and town six picks five to six. Four roads are added and two groups remain.](img/boruvka.svg)

{{trace: GR-05/boruvka.trace.md}}

### The idea in plain words

**A round.** For every group find the cheapest road that leaves it (one end in the group, one end outside). Then add all these roads to the tree, merging groups.

**The number of groups at least halves.** Every group picks one road, and a picked road joins it to some other group. So after the round every new group contains at least two old groups. Starting from `n` groups, after `r` rounds at most `n / 2^r` groups remain. So there are at most `⌈log2 n⌉` rounds.

**Each round costs one pass over the roads.** A round looks at every road once to update the best road of its two groups. With a union-find it needs one more pass to merge. So the total is `O(m log n)`.

**The danger of ties.** If several roads leaving a group have the same cost, "the cheapest" is not one road. Different groups may choose different roads of equal cost, and together the chosen roads can form a cycle. Picture three groups in a triangle with all costs equal: group A picks `A-B`, B picks `B-C` and C picks `C-A`. Adding all three closes a cycle. The fix is a **total order on the roads**: compare by cost first, and by the position in the input (or the pair of town numbers) when costs are equal. With a strict order every group has exactly one cheapest road, and cycles cannot appear.

**A road picked by two groups.** If groups A and B both choose the road between them, it is the same road. The union-find notices at the second merge that the groups are already joined, so the road is added once.

**Why it is useful.** Kruskal needs the whole edge list, sorted. Borůvka only needs a way to answer "what is the cheapest road from this group to a different group?" For a complete graph with a cost formula, you can sometimes answer that question without writing the roads down. E2 below is an example.

### A tiny example by hand

The four towns of the previous sections: `1-2` costs 4, `2-3` costs 1, `3-4` costs 3, `1-4` costs 2, `1-3` costs 5.

**Round 1.** Each town is a group.
- Town 1: roads of cost 4, 2, 5. Cheapest: `1-4` (2).
- Town 2: roads of cost 4, 1. Cheapest: `2-3` (1).
- Town 3: roads of cost 1, 3, 5. Cheapest: `2-3` (1).
- Town 4: roads of cost 3, 2. Cheapest: `1-4` (2).

Added roads: `1-4` and `2-3` (each was picked twice). Groups: `{1,4}` and `{2,3}`. Total 3.

**Round 2.**
- `{1,4}`: roads that leave: `1-2` (4), `1-3` (5), `3-4` (3). Cheapest: `3-4`.
- `{2,3}`: roads that leave: `1-2` (4), `1-3` (5), `3-4` (3). Cheapest: `3-4`.

Added: `3-4`. One group is left. Total 6, in two rounds, the same tree as before.

### The precise version

**Steps.**
1. Start a union-find over the towns. Set `groups = n`.
2. **Round.** Make an array `cheapest[g] = -1` for every group name `g`. For each road `i`: let `ga`, `gb` be the groups of its ends. If they are equal, skip it. Otherwise, for both `ga` and `gb`, replace `cheapest[g]` by `i` if the road `i` is cheaper than the current choice (equal cost keeps the road with the smaller index).
3. For every group with a pick, unite the two ends of the road. If the union-find says they were not yet joined, count the road and add its cost.
4. If no group had a pick, the graph is not connected; stop. Otherwise repeat from step 2 until one group remains.

{{code: GR-05/snippets.cpp region=boruvka-round}}

How many rounds does it take? The run builds random graphs with three roads per town, and, for comparison, a path whose costs follow a pattern that pairs the groups up in every round (the cost of road `i` grows with the number of trailing zero bits of `i`):

{{code: GR-05/rounds.run.md}}

Rules to remember:

1. **Break ties by a strict order.** Cost first, then the index of the road.
2. **Pick before you merge.** Choose the cheapest exit of every group from the groups as they were at the start of the round, then merge. Merging while choosing breaks the guarantee.
3. **Use the group of each end, not the town.** A road inside a group is not an exit.
4. **A road picked twice is added once.** Rely on the union-find's answer.
5. **Stop when nothing merged.** If a round makes no merge, the graph is disconnected; otherwise you loop forever.
6. **There are at most** `⌈log2 n⌉` **rounds.** If your loop runs more, there is a bug.

### Why it works

**In one breath.** Each group's cheapest exit is safe, by the cut rule, and the strict order ensures that all the picked roads of a round fit together without a cycle.

**The argument.** Fix a strict order on the roads (cost, then index). Under this order all roads have different "costs", so a minimum spanning tree `T*` is unique. Consider one group `C` and its cheapest exit `e`. Suppose `e` is not in `T*`. Adding `e` to `T*` closes a cycle that leaves `C` through `e` and must come back into `C` through another road `f` that also leaves `C`. Under the strict order `e` is smaller than `f`, so `T* - f + e` is a spanning tree that is cheaper than `T*`, which is a contradiction. So every group's pick is in `T*`. Roads of `T*` cannot form a cycle, so adding all picks is safe. And the total cost under the original costs is the cost of the tree, which is minimal because the order only ever broke ties.

**The number of rounds.** In a round every group picks a road to a different group, so every group gets joined to at least one other. The groups form pairs, chains and stars, each of size at least 2. So `groups_after ≤ groups_before / 2`.

**Check on the tiny example.** Round 1 started with four groups and finished with two. Round 2 started with two and finished with one. That is `4 → 2 → 1`, which is the halving bound with equality.

### What it costs

Each round reads all `m` roads once and does about `2m` union-find lookups. There are at most `⌈log2 n⌉` rounds. Total `O(m log n)` time, `O(n + m)` memory. For `m = 10^6` and `n = 10^5` that is about 17 passes over a million roads, a few hundred milliseconds, similar to Kruskal's sort.

The run above shows the two sides. On random graphs the rounds grow very slowly (from 3 to 6 while `n` grows 256 times), because the random picks pair groups up unevenly and merge much faster than the bound. On the specially built path the number of rounds equals `log2 n` exactly, so the bound cannot be improved.

An improvement: after each round, delete the roads that are now inside a group. Then later rounds scan fewer roads. With this contraction the work can drop to `O(m)` for planar graphs, but for contests the plain version is enough.

### Example problem E1: Borůvka by the book

> **Problem.** A network of `n` towns and `m` roads `a b w` is given. Run Borůvka's algorithm: in each round every group picks its cheapest outgoing road (equal costs: the road that appears earlier in the input), and all picked roads are added. Print the number of rounds and the total cost of the roads added, or `-1` if the towns cannot all be joined.
>
> Limits: `1 ≤ n ≤ 10^5`, `0 ≤ m ≤ 3 * 10^5`, `1 ≤ w ≤ 10^9`.
>
> Example: the six-town network from the trace above (roads `1-2` 3, `1-3` 3, `2-3` 2, `2-4` 7, `3-4` 5, `3-5` 6, `4-5` 4, `4-6` 9, `5-6` 4) prints `2 18`. Round 1 adds `1-2`, `2-3`, `4-5` and `5-6` (cost 13). Round 2 adds `3-4` (cost 5).

**Plan.**
1. **Union-find and a group counter.** Start with `groups = n`, `rounds = 0`.
2. **While more than one group remains:** compute `cheapest[g]` for every group over all roads, with the strict order, then unite.
3. **If no merge happened in a round**, print `-1`.
4. **Otherwise count the round** and continue. At the end print the round count and the cost.

{{code: GR-05/rounds.teach.cpp region=solve}}

The program was compared with a brute force that keeps an explicit label for every town, relabels by hand after each round, and finds each group's cheapest road by scanning all roads. The random inputs have 1 to 8 towns, 0 to 13 roads and costs from 1 to a bound between 1 and 5, so that ties are common. The hand-made inputs include one town with no road (answer `0 0`), one town with a road to itself, two towns with no road (`-1`), two towns with one road, a triangle with equal costs (the index order decides), a chain with equal costs, a four-town cycle where two rounds are needed, a graph with two components (`-1`), and a six-town ring with costs 1 and 2 that needs two rounds.

**Cost.** `O(m log n)`.

**Contest version.**

{{code: GR-05/rounds.contest.cpp region=snippet}}

### Example problem E2: hubs on a line

> **Problem.** There are `n` towns in a row, numbered 1 to `n`. Town `i` has a number `a_i`. A link between towns `i` and `j` (any pair) costs `a_i + a_j + |i - j|`. Print the least total cost of links that connect all the towns.
>
> Limits: `1 ≤ n ≤ 2 * 10^5`, `0 ≤ a_i ≤ 10^9`.
>
> Example: `a = 4 1 6 3 5` gives `29`. The cheapest links are `1-2` (6), `2-4` (6), `2-3` (8) and `2-5` (9).

**Plan.**
1. **The graph has** `n(n-1)/2` **roads**: far too many to write down, so Kruskal and Prim in the usual forms are out.
2. **Borůvka needs only one thing per round:** for every town, the cheapest link to a town in a different group.
3. **A link to the left** (`j < i`) costs `(a_j - j) + (a_i + i)`. For a fixed `i` the second part is constant, so the best partner minimises `a_j - j` over the towns on the left. A link to the right (`j > i`) costs `(a_j + j) + (a_i - i)`, so the best partner minimises `a_j + j` over the towns on the right.
4. **The partner must not be in the same group.** While sweeping from left to right keep the best value and the second best value that come from *different* groups. If the best belongs to the group of `i`, use the second best.
5. **Break ties by a strict order** on the pair (cost, lower town, higher town).
6. **Each group takes the cheapest of its towns' best links**, all are united, and the loop repeats until one group remains.

{{code: GR-05/hubs.teach.cpp region=solve}}

The program was compared with a brute force that fills the whole `n x n` table of costs and runs Prim on it. The random inputs have 1 to 9 towns, with values that are all zero, small (up to a random bound of 1 to 9) or large (up to `10^9`). The hand-made inputs include a single town, two towns with value 0, two towns with different values, three towns with value 0, a deep valley (`9 1 9`), four equal values, a decreasing sequence (`5 4 3 2 1`) and a mix of values `10^9` and 1.

**Cost.** `O(n log n)` time (each round is `O(n)`, and there are at most `⌈log2 n⌉` rounds). The answer needs `long long`.

**Contest version.**

{{code: GR-05/hubs.contest.cpp region=snippet}}

### Where the picture breaks

> [!picture] Where the club day stops helping
> The club day explains the rounds. It leaves out some points.
>
> | The picture says | What to remember |
> |---|---|
> | every club picks the cheapest neighbour | with equal costs, picks can form a cycle unless a strict order is used |
> | all notes are carried out at once | the cheapest exits must be chosen before any merging in that round |
> | the number of clubs halves | the bound is worst case; random graphs finish much faster |
> | no global list | Borůvka still needs, in every round, the cheapest exit of every group |
> | merger day is cheap | each round is one full pass; with very few roads Kruskal's single sort is simpler |
> | a club may be alone | a group with no exit means the graph is disconnected |

### Mistakes and misconceptions

> [!watch] Forgetting the tie rule
> With equal costs, three groups may pick three roads that form a triangle. The union-find may hide this in a plain version, but the proof, and a correct answer for the order of picks, rely on a strict order. Use cost then index.

> [!watch] Merging while choosing
> If you merge a group as soon as it picks, the next group sees a bigger group and may pick a different road. Pick for every group first, then merge.

> [!watch] Adding a road twice
> In round 1, town 2 chooses `2-3`, and town 3 chooses the same road. If you add the cost at each choice, the 1 is counted twice. Add it only when the union-find reports that two groups were really joined.

> [!watch] Infinite loop on a disconnected graph
> If every road is inside a group but there are still several groups, no one has an exit. Check whether the round merged anything.

> [!watch] Reading "cheapest" as "cheapest to any town"
> The cheapest road from a group must lead to a different group. In E2, the best partner of town `i` may be in the same group, and then the second best is needed.

> [!watch] Always running `log2 n` rounds
> For 1,000,000 towns that is 20 rounds. On a random graph 6 or 7 are often enough, and in the remaining ones you search all roads for nothing. Stop as soon as one group is left, or no road was added in a round.

> [!watch] Keeping the cheapest roads of the last round
> After round 1 the road `2-3` lies inside a group. If the list "cheapest road per group" is not cleared, it is still there with cost 1, and no real way out is cheaper. The group picks a road that leads nowhere, and the loop never ends. Clear the list at the beginning of each round.

### Check yourself

**1. How many rounds?** `n = 1000`. What is the largest number of rounds?

<details class="answer">
<summary>Show answer</summary>

Ten, because `2^10 = 1024 ≥ 1000`. After ten rounds at most `1000 / 1024 < 1` groups would remain, so the process has ended by then.

</details>

**2. Triangle with equal costs.** Three towns, all three roads cost 1, roads listed `1-2`, `2-3`, `1-3`. Which roads are picked in round 1 with the index rule?

<details class="answer">
<summary>Show answer</summary>

Town 1 picks `1-2` (index 0). Town 2 picks `1-2` (index 0). Town 3 has `2-3` (index 1) and `1-3` (index 2) and picks `2-3`. Roads `1-2` and `2-3` are added, which joins all three towns in one round.

</details>

**3. Why not the same group.** In E2, why must the partner of town `i` come from a different group?

<details class="answer">
<summary>Show answer</summary>

A link inside a group closes a cycle and is useless. The group's cheapest exit has to leave the group.

</details>

**4. Two best values.** The best value on the left comes from a town in the same group as `i`. What do you use?

<details class="answer">
<summary>Show answer</summary>

The second best value, the best one among towns of other groups. That is why the sweep keeps the best and the second best from different groups.

</details>

**5. When is Borůvka better?** A graph is given by a rule and has `10^5` towns and no list of roads. Which of the three algorithms can work?

<details class="answer">
<summary>Show answer</summary>

Borůvka, if the cheapest exit of a group can be found by a smart scan. Kruskal needs the whole list and Prim with a heap needs the roads of each town. Dense Prim needs `n²` steps, which is `10^10` here.

</details>

**6. A skipped round.** A round merges nothing, but there are two groups. What does that mean?

<details class="answer">
<summary>Show answer</summary>

No road leaves any group, so the graph is not connected. The answer is `-1` in E1.

</details>

### Variants and extensions

- **Contraction.** After a round, drop roads inside groups and rename the groups; later rounds scan less.
- **Parallel MST.** Each group's choice is independent, so rounds map well to threads or GPUs.
- **Hybrid.** A few rounds of Borůvka shrink the graph, then Kruskal or Prim finishes it.
- **MST of an implicit graph.** Points with the Manhattan or xor distance: find each group's nearest outsider by a data structure (a trie for xor, a sweep for Manhattan).
- **Counting rounds.** As in E1, the number of rounds can itself be the question.
- **Minimum spanning forest.** On a disconnected graph the same loop spans every component and ends when no group has an exit.

### What to practise next

- Write the round function from memory and check it against Kruskal on random graphs.
- Re-do E2 with `a_i` all equal; predict the tree before you run the program.
- Continue with [[GR-05.04]]: the two rules that explain all three algorithms.

### Quick recap

- Borůvka: in each round every group picks its cheapest exit, then all picks are added.
- The number of groups at least halves each round, so there are at most `⌈log2 n⌉` rounds.
- Break ties by a strict order (cost, then index) so picks never form a cycle.
- Total time `O(m log n)`; its strength is that it only needs "the cheapest exit of a group".
- For a graph given by a formula, sweep with the best and second best from different groups.
- A round that merges nothing means the graph is disconnected.

---
id: GR-07.03
title: "The condensation DAG and DP on it"
level: L5
hard: false
prereqs: [GR-07.02]
cues: ["the condensation DAG and DP on it"]
---

> [!story]
> A game map has one-way portals between rooms. Each room holds a collectible that can be taken only once, and walking through a room again is allowed. Inside a group of mutually reachable rooms you can pick up every collectible and then move to whichever exit portal you prefer. Once you cross a portal into another group, you may be unable to come back.

### The picture

> [!picture]
> Contract each strongly connected group into a single supervertex. Give the supervertex the sum of its room rewards. The remaining one-way arcs form an acyclic graph on which a future reward can be computed from already solved successors.
>
> | In the situation | In the method |
> |---|---|
> | Mutually reachable rooms | SCC |
> | Collected reward within a group | Sum of its vertex weights |
> | Portal between two groups | Condensation arc |
> | Irreversible group order | Topological order |
> | Best remaining reward | DAG DP value |

![Condensation DAG with component weights and dynamic programming values.](img/03.svg)

### The idea in plain words

Dynamic programming on directed acyclic graphs is straightforward because dependencies can be processed in topological order. Cycles create a difficulty. A recurrence like best[u]=value[u]+max(best[v]) over outgoing neighbours can depend on itself indirectly if the graph contains a directed cycle.

The strongly connected components identify exactly where mutual reachability creates this issue. Within one SCC, every vertex can reach every other vertex. Between different SCCs, there cannot be a cycle. Contract the components and you obtain a DAG called the condensation graph.

Contraction means replacing every vertex by the ID of its component. An original edge whose endpoints have the same ID is internal and is omitted. An original directed edge whose endpoints have different IDs creates an arc between the two component IDs. Multiple original edges may create the same arc. Depending on the next algorithm, that multiplicity can be kept or removed.

This reduction can simplify a large directed graph into a relatively small DAG. It is particularly powerful in problems where visiting a vertex grants a nonnegative reward once, and revisiting vertices and edges is allowed. Such a problem has a clear meaning within each SCC: if we enter the group, we can visit every member and reach any exit portal without leaving the group. So the group can be represented by the sum of its vertex rewards.

The assumptions matter. If a problem forbids repeated vertices, charges per step, or requires avoiding negative rewards, contraction can lose essential information about the route. We must prove that the information encoded by the group weight is sufficient for the intended objective.

### A tiny example by hand

Take vertices 0 through 6 with rewards [2,3,4,1,6,2,5]. The directed arcs are 0→1, 1→0, 1→2, 1→3, 2→3, 3→2, 3→4, 2→5, 5→6 and 4→6.

The SCCs are A={0,1}, B={2,3}, C={4}, D={5}, E={6}. Their weights are respectively 5,5,6,2,5. The original edges 1→2 and 1→3 both become A→B. The other group arcs are B→C, B→D, C→E and D→E.

If we enter group A, we can obtain both rewards of total five, then exit toward B. In B, use paths within the group to collect rewards from both 2 and 3. Now we must choose whether to continue to C or D. Both lead to E, but C has higher reward.

Write best[X] for the maximum reward of a walk beginning in group X. At E the best is 5. At C it is 6+5=11; at D it is 2+5=7. At B we choose the larger future reward, so best[B]=5+11=16. At A we get 5+16=21.

| Group | Weight | Successors | Best starting here |
|---|---:|---|---:|
| E | 5 | none | 5 |
| C | 6 | E | 11 |
| D | 2 | E | 7 |
| B | 5 | C,D | 16 |
| A | 5 | B,B | 21 |

> [!pause] Why do the two arcs A→B not cause the reward of B to be counted twice?

A walk can choose either arc, and choosing one leads to the same group B. The maximum over two identical candidate scores is that score. However, a recurrence summing the number of distinct component paths could count those arcs twice. Whether that would be correct depends on what paths mean in the problem.

### The precise version

Let the component mapping be c[u] with K different IDs. Create a directed graph H with vertices 0 through K-1. For each original arc u→v, if c[u]!=c[v], append c[v] to H[c[u]]. If we require a simple condensation graph, sort and remove duplicate neighbours in each list, or use a suitable deduplication technique. For the maximum reward recurrence, retaining duplicates preserves correctness and keeps graph construction linear.

To prove H is acyclic, assume it has a directed cycle through distinct components. Along that cycle, from any component we can enter the next component through an original edge and move within each component to whichever endpoint the following edge needs. Going around the cycle provides paths between arbitrary vertices of every component on it in both directions. They would all belong to the same SCC, a contradiction.

Now define W[C] as the sum of rewards of all vertices with c[u]=C. Suppose rewards are nonnegative, each reward is collected at most once, and arbitrary directed walks are allowed. A walk in the original graph projects to a sequence of components after adjacent duplicates are removed. That sequence is a directed path in H, because revisiting a previous component would create a cycle of different components.

The maximum possible reward along such a projected path C0,C1,...,Ct is exactly the sum of the corresponding W values. The upper bound holds because every original vertex belongs to one component and its reward is counted at most once. Achievability holds because inside each SCC we may visit every member in any desired order by concatenating directed paths internal to that SCC. We can finish at the tail of an arc leading to the next component. Then continue similarly in that next group. Nonnegative rewards mean acquiring every vertex reward in a visited component cannot decrease the score.

Therefore we have reduced the original problem to a maximum-weight path in H. Let dp[C] be the best total from C, allowing the walk to stop there. Initialise dp[C]=W[C]. For each outgoing arc C→D, update dp[C]=max(dp[C],W[C]+dp[D]). Process vertices in reverse topological order so that all dp[D] values are final before dp[C] is computed.

If the starting vertex can be chosen freely, the final answer is max over all dp[C]. If a particular original start s is specified, the answer is dp[c[s]]. A specified target instead of arbitrary stopping requires a different base condition: mark components that cannot reach the target as impossible and initialise the target component's value appropriately.

### Why it works

The condensation theorem establishes that the component graph is a DAG. The contraction proof establishes equivalence of the maximum reward objective with choosing a path on that DAG. Both must hold before the recurrence is valid.

The remaining induction is on reverse topological order. A sink has no outgoing edge, so stopping there is its only option in the component graph and dp equals its weight. For a non-sink C, any path either stops at C or has a first outgoing edge C→D and then an optimal or suboptimal suffix beginning at D. By induction dp[D] is the maximum possible reward of that suffix. Our recurrence considers stopping and every available successor, and each candidate can actually be realised by choosing the corresponding edge and a best suffix. Taking the maximum therefore computes the exact optimum at C.

Processing in decreasing ID order is valid specifically because both SCC functions in our reference assign IDs increasing along intercomponent edges. For any other SCC API, verify its ordering contract. If the labels are arbitrary, compute a topological sort of H with Kahn's algorithm or DFS before running the DP.

Notice the effect of the apparently harmless phrase "collect every vertex." If a walk were required to be simple, an SCC does not necessarily have a Hamiltonian path joining the desired entry and exit. Strong connectivity only promises directed paths, which may overlap. If collected values could be negative and collecting them were compulsory on every visit, choosing the best internal traversal would become another optimisation problem. The sum remains the correct weight under the stated assumptions even if repeated traversal is needed to collect or reach an exit.

### What it costs

SCC decomposition takes O(n+m). Computing W by scanning original vertices takes O(n). Building H with parallel arcs costs O(m), and the total number of component adjacency entries is at most m. Processing each entry once in the DP costs O(K+m), where K≤n. Thus the whole procedure takes O(n+m) time and O(n+m) memory.

If you sort each component adjacency list to deduplicate, the total sorting cost is at most O(m log m). This is unnecessary for max or Boolean reachability operations. It is appropriate if you need a simple component graph for counting distinct component arcs or treating the graph as a partial order, where duplicates have no independent meaning.

Use a sufficiently wide type for W and dp. If n is 200,000 and a vertex reward can be 10^9, the sum may reach 2·10^14. A 32-bit integer cannot hold that. The reference uses signed 64-bit values and assumes all legitimate sums fit that type.

### C++20 code

The reference component graph retains repeated arcs. The maximum reward is computed with decreasing IDs rather than building a second topological sort, because the earlier Kosaraju function provides that order already.

{{code: GR-07/components.hpp region=condensation}}

For clarity, the function chooses the starting component freely. To constrain it, return dp[c.id[start]] after the same loop. An empty graph returns zero under the interpretation that no reward can be collected.

{{code: GR-07/components.hpp region=kosaraju}}

The partition itself is independent of weights. If a problem contains several queries changing weights but not graph edges, you can retain the component graph and recalculate only component sums and dynamic programming values where appropriate. The reference function rebuilds these structures per call for simplicity.

### Example problem E1

**Choose a treasure route.** Given n rooms, m directed portals and nonnegative coin counts, choose a starting room and walk through directed portals. Each room gives its coins on the first visit only. Return the largest number of coins that can be collected.

First extract SCCs. A room with no incident arc is its own SCC; it is still an eligible starting room and its reward contributes a candidate. Sum the original coins for every ID. Construct the condensation with only cross-component edges. Then initialise dp to the component weights and process components from largest ID down to zero.

For the seven-room example, the maximum is 21. A route may start at room 0, go to 1, enter room 2 and move to 3, then go to 4 and finally 6. This visits rewards 2,3,4,1,6,5. The unvisited room 5 contributes two coins but taking the path through it would force us to skip room 4, giving a smaller total.

For an independent oracle on small graphs, use a state (visitedMask,currentVertex). The first component of the state lists all vertices whose coins have already been acquired. Every directed edge is allowed; the new mask is oldMask OR the destination bit. Maintain a queue of states and mark each state once, so cycles in the original graph cannot cause an infinite search. Start from every possible vertex. Track the maximum sum of rewards among all reached masks. This direct search handles the original objective without using SCC contraction, making it useful for checking the reduction.

Another application uses SCC contraction only for reachability. If a query asks whether one vertex can reach another, equal component IDs establish reachability immediately. Otherwise reachability is equivalent to whether the source component can reach the target component in H. For many queries on a small component DAG, compute bitsets of reachable components in reverse topological order: include the component itself, then union the reachable sets of each successor. This costs more memory than the single maximum-value DP, so choose it only when the number of components and query requirements justify it.

### Where the picture breaks

The game room model assumes walking has no cost, all coins are nonnegative and visits can repeat. Contraction preserves reachability, but a shortest path may depend on the exact entry and exit vertices within a component. A sum of rewards is insufficient for those shortest-path or simple-path objectives.

### Mistakes and misconceptions

> [!watch] Keeping arcs inside a component
> For `0→1`, `1→0`, `1→2`, compressing the arc `0→1` gives the arc `A→A`. The in-degree of A never reaches 0, the topological sort outputs nothing, and the DP stays empty. Add a group arc only when `comp[u] != comp[v]`.

> [!watch] Adding up weights when the goal is something else
> For "largest total reward on a walk", a group with rewards 2 and 3 is worth 5, because you can visit both. For "longest path without repeating a vertex", that is wrong: in a star of two-way roads with centre 0 and three leaves, all four vertices form one group, but no simple path visits all of them. Ask first what the walk may repeat.

> [!watch] Trusting component numbers as an order
> Kosaraju numbers the groups from sources to sinks, Tarjan the other way round. A loop `for c = 0..k-1` that reads `best[next]` is right with one of them and reads zeros with the other. On the arc `A→B` with weights 5 and 7 the wrong direction answers 7 instead of 12. Check the direction once, or sort.

> [!watch] Adding all successors
> Group B with weight 5 leads to C (worth 11 to the end) and D (worth 7). One walk goes to C **or** D, so B is worth `5 + 11 = 16`. Adding both gives 23, a value no walk reaches. Use the maximum. A sum belongs to counting questions.

> [!watch] Counting the same group arc twice
> Vertices 1 and 2 of group A both point into group B. That is one arc `A→B` for reachability, but two entries in the list. A maximum does not mind. "How many different groups follow A?" answers 2 instead of 1. Sort the list and remove duplicates when you count.

> [!watch] Reading the answer at one group only
> Take the groups A (weight 4) and B (weight 9) without arcs, and any start allowed. Printing `best[A]`, because vertex 0 lies there, gives 4; the right answer is 9. Take the maximum over all groups, unless the statement fixes the start.

> [!watch] Summing in `int`
> One cycle through 200,000 vertices with rewards of 10^9 forms a group worth 2·10^14. An `int` overflows long before that and may print a negative total. The single rewards fit, their sum does not: store group weights and `best` in `long long`.

### Check yourself

Why is a cycle between different SCCs impossible?

<details class="answer">
<summary>Follow the whole cycle.</summary>

It makes all those groups mutually reachable, contradicting maximality.

</details>

Can an SCC contain just one vertex?

<details class="answer">
<summary>A zero-edge path is allowed.</summary>

Yes. A vertex on no cycle is a group of its own and adds its own weight.

</details>

Why can all rewards in a visited SCC be obtained?

<details class="answer">
<summary>May vertices be revisited?</summary>

Mutual reachability allows concatenating paths to every member and then to any required exit.

</details>

Which direction should the reference DP process IDs?

<details class="answer">
<summary>Arcs go from smaller to larger.</summary>

Decreasing order, so successor values are ready.

</details>

Do duplicate arcs affect this maximum?

<details class="answer">
<summary>Compare max(x,x).</summary>

No. The same value is compared twice, and a maximum does not change by that. For **counting** paths it would matter.

</details>

How would a fixed starting vertex change the answer?

<details class="answer">
<summary>Look up its component.</summary>

Return `dp[c[start]]`, the value of the component in which the start lies, instead of the maximum over all. `dp` already contains the best continuation from there.

</details>

### Change one thing

Require the route to end at a specified vertex t after collecting coins. Set dp[C] to impossible for all components initially. In reverse topological order assign W to c[t] and allow other groups to use only successors with a feasible value. Once the route reaches the target component, collect its nonnegative rewards and finish at t. A source that cannot reach c[t] has no feasible route.

### Variants and extensions

A condensation can also expose source and sink components, support dependency analysis, and turn reachability computations into bitset unions. In implication graphs, SCCs identify contradictions when a variable and its negation share one component. The corresponding 2-SAT construction uses additional logical structure, taught separately. For minimum edge additions needed to strongly connect a DAG of SCCs, source and sink counts matter; constructing the actual added arcs requires care about reachability.

{{trace: GR-07/03.trace.md}}

### Quick recap

Contract SCCs, discard internal arcs, and obtain a DAG. When rewards are nonnegative and repeated visits are allowed, sum all rewards within each component. Compute best starting reward by reverse topological DP, choosing at most one outgoing successor. The entire reduction and recurrence run in linear time with the reference IDs.

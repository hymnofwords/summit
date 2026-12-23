---
id: GR-09.06
title: "The Chinese postman problem"
level: L6
hard: true
prereqs: [GR-09.05]
cues: ["the Chinese postman problem"]
---

> [!story]
> A road inspector drives along every road in a town and returns to the depot. Each road has a positive or zero travel cost, and the inspector may drive along a road more than once. If every junction has even degree, an Euler circuit is the ideal inspection plan. Otherwise there will be unavoidable repeat journeys. How can the inspector arrange those repeats as cheaply as possible?

### The picture

> [!picture]
> The inspector must pay for every original road at least once. Extra passages can be regarded as a multiset of road copies. Matching odd junctions using cheapest paths makes the degrees of the enlarged road network even.
>
> | In the situation | In the method |
> |---|---|
> | Road | Weighted edge |
> | One obligatory inspection of each road | Base sum of edge weights |
> | Junction with odd incidence count | Odd-degree vertex |
> | Extra journeys | Duplicated path edges |
> | Return to depot | Euler circuit in the augmentation |

![Odd junctions paired using shortest path distances; duplicates restore even degrees.](img/06.svg)

### The idea in plain words

In an undirected graph, an Euler circuit visits every edge exactly once and returns to the starting point. We know the conditions: all vertices incident to edges must lie in one connected component and have even degree.

A road network need not meet the second condition. Instead of declaring the inspection impossible, we permit revisiting roads. Our goal is a closed walk visiting each edge at least once with minimum total weight. This is the undirected Chinese postman problem.

Think of the original edge weights as a bill you have to pay no matter what. Every edge must be traversed at least once, so the bill begins with the sum of all edge weights. The remaining part of the bill is caused by extra traversals. Those extra traversals can be viewed as additional copies of original edges, creating a multigraph. For a closed walk to use every edge of that multigraph once, every degree must be even.

Each copy of an edge changes the parity of its two endpoints. Duplicating a path changes the parity of its two endpoints and changes the degree of each internal vertex by two. This is exactly what we want for two odd-degree vertices. Connect them by a cheapest path, duplicate the edges of that path, and both become even.

There must be an even number of odd vertices. We can therefore pair them all. The question left to solve is which pairing is cheapest.

### A tiny example by hand

Take a triangle with edges 0–1 of cost 2, 1–2 of cost 3, and 2–0 of cost 4. Add a road 2–3 of cost 5. Every road costs something to inspect, so the obligatory cost is 14.

The degrees are 2, 2, 3, 1. Junctions 2 and 3 are odd. The only way to get to junction 3 is the road from 2, so the inspector must take it into 3 and back out. An extra copy of road 2–3 costs 5. The augmented graph has degrees 2, 2, 4, 2. One circuit is 0, 1, 2, 3, 2, 0, and its total cost is 2+3+5+5+4=19.

| Quantity | Value |
|---|---:|
| Base inspection cost | 14 |
| Odd junctions | 2, 3 |
| Cheapest path between odd junctions | 5 |
| Total cost | 19 |

> [!pause] Suppose another direct road between 2 and 3 is added with weight 8
> Which road should the postman duplicate now?

Neither. The new parallel road changes both odd degrees to even. All four junctions are now even and connected, so the inspector can use each of the five roads once. The cost becomes 22. Remember that degree counts every edge copy, even when several edges connect the same pair.

### The precise version

Let the graph have n vertices numbered from zero and m undirected edges. Each edge has a nonnegative integer weight. Parallel edges and loops are allowed. The edge-bearing support must be connected for a single closed inspection to exist. Isolated vertices are irrelevant unless the statement requires a particular starting vertex. An empty edge set has zero cost when the depot can be chosen freely.

Write B for the sum of all weights and O for the set of vertices of odd degree. Let k be the size of O. The handshaking lemma says k is even. Write D[u][v] for the shortest path distance between vertices u and v in the original graph.

The answer is

$$B+\min_{M}\sum_{\{u,v\}\in M}D[u][v],$$

where M ranges over all perfect pairings of the odd vertices. A perfect pairing partitions O into disjoint unordered pairs. A single odd vertex cannot be repaired by itself.

Compute shortest distances first. For n at most 200, Floyd–Warshall is a straightforward choice. Start with distance zero from each vertex to itself, infinity for unreachable pairs, and the minimum weight among parallel edges for every pair of distinct endpoints. Keep base B separately and add the weight of every original edge to it, even if that edge is heavier than another parallel edge. Floyd–Warshall repeatedly allows one further intermediate vertex. The final distance matrix also tells us whether the edge-bearing support is connected.

When k is small we can solve the pairing by subset DP. Index the odd vertices O[0], O[1], ..., O[k-1]. A mask records exactly the odd vertices remaining to pair. Define dp[mask] as the minimum sum of distances needed to pair all vertices in mask. The empty mask costs zero.

For a nonempty even-sized mask, pick the lowest-indexed set bit i. In every possible pairing, i has exactly one partner j. Try each other set bit j and combine distance D[O[i]][O[j]] with dp of the mask that removes i and j. Choose the minimum. Odd-sized masks cannot have perfect pairings and may remain at infinity.

The final state has all k bits set. Removing two bits makes the mask strictly smaller, so increasing numerical mask order is sufficient. The base case covers k=0: there are no extra costs.

> [!picture]
> Imagine laying out numbered odd junction cards. Select the first remaining card, attach a second card with a cheapest path, and set both aside. Each possible partner gives a smaller set of unpaired cards.
>
> | Physical action | Mathematical state |
> |---|---|
> | Cards still on the table | Bits in mask |
> | Pick the first card | Lowest set bit i |
> | Try a partner | Set bit j other than i |
> | Pay for the connecting path | D[O[i]][O[j]] |
> | Clear both cards | Smaller DP mask |

### Why it works

There are two directions to prove. First, any perfect pairing supplies a feasible solution of the proposed cost. For every pair choose a shortest path in the original graph and duplicate every edge on that path, counting multiplicities even if paths intersect. At each paired endpoint degree parity changes once. Every internal vertex of a duplicated path gains two incidences, preserving its parity. This changes precisely the original odd degrees into even degrees. The graph is still connected on its edge-bearing support because the original edges remain. Hierholzer's algorithm therefore supplies a closed circuit using all edge copies exactly once, with cost B plus the pairing distances.

Second, every feasible closed inspection has cost at least B plus the cheapest pairing. Let x[e] be the number of times the walk traverses edge e. Every x[e] is at least one. Build an extra multigraph by giving e exactly x[e]-1 copies. The full traversal multigraph has even degrees because it forms a closed walk. Subtracting one copy of every original edge gives an extra multigraph whose odd-degree vertices are exactly O.

We need a property of an undirected multigraph with odd vertex set O. Its edges can be decomposed into paths whose endpoints pair the odd vertices, plus closed trails or cycles. To see this, temporarily add a new vertex joined to each odd vertex by one artificial edge. Every original vertex now has even degree, and the artificial vertex has even degree because k is even. In each connected component, take an Euler circuit. In the component containing the artificial vertex, split the circuit whenever it visits that vertex and delete the artificial edges. Each resulting segment runs from one odd vertex to another. Every original odd vertex occurs exactly once as a segment endpoint because it has exactly one artificial edge. Any components without artificial edges have Euler circuits of their own.

A segment might revisit vertices, but it still costs at least the shortest path distance between its endpoints. The other closed trails have nonnegative cost. Hence the sum of extra traversals is at least the sum of shortest distances for the pairing discovered by this decomposition, which is at least the minimum perfect pairing cost.

The construction and lower bound agree. They establish optimality, including the case where two selected shortest paths share edges. We duplicate each occurrence and the internal parity changes still cancel.

Finally, the DP optimises over all pairings. In every pairing of a mask, the first remaining vertex has exactly one partner in that mask. Our recurrence considers all such partners. Once a pair is chosen, no other pair may contain its endpoints, and the remaining choice is exactly the smaller mask problem. Induction on mask population proves the recurrence.

### A pairing example E1

Consider four junctions at positions 0, 2, 3 and 5 along a number line. Include an undirected road between every pair of junctions, with weight equal to the absolute difference of their positions. The graph is a complete graph with all four degrees equal to three. The base cost is 2+3+5+1+3+2=16. The direct road costs satisfy the triangle inequality, so they are already shortest distances.

| Pairing of junction IDs | Extra cost |
|---|---:|
| (0,1) and (2,3) | 2+2=4 |
| (0,2) and (1,3) | 3+3=6 |
| (0,3) and (1,2) | 5+1=6 |

The globally lightest edge is between 1 and 2, of weight one. Pairing those two first forces 0 and 3 to be paired at cost five. That greedy pairing costs six instead of the optimum four. The answer is 16+4=20.

> [!pause] Fill dp[1100] and dp[0110] with the odd vertices numbered 0, 1, 2, 3
> Which of these smaller masks is left after choosing partner 1 for vertex 0?

The mask 1100 represents the pair 2,3 and costs two. The mask 0110 represents 1,2 and costs one. Pairing 0 with 1 leaves 1100. Its total candidate cost is two plus two, giving four.

### What it costs

Floyd–Warshall costs O(n³) time and O(n²) storage. The pairing DP stores 2^k numbers. For each even mask we pick one fixed vertex and check at most k-1 partners, giving O(k·2^k) time and O(2^k) memory. Reading the original edges takes O(m).

The critical parameter is k. A town with thousands of edges but six odd junctions only needs 64 pairing states. At k=20 the table holds 1,048,576 costs. At k=40 the same representation is impractical. General minimum-weight perfect matching algorithms solve the larger pairing problem without this subset table.

With nonnegative weights, a 64-bit sum comfortably covers constraints such as m at most 2,000 and each weight at most 10^9. Keep the infinity sentinel far above the legitimate sums and avoid adding unreachable distances. For substantially larger constraints, check the maximum possible base cost and shortest path sums explicitly.

### C++20 code

The reference returns the minimum cost for a nonnegative undirected multigraph with n up to 200 and at most 20 odd vertices. An empty optional means that an edge-bearing component cannot reach another, or that the input exceeds the supported odd-vertex bound. In the practice task the latter is ruled out by the statement.

{{code: GR-09/routes.hpp region=postman}}

This version computes costs using shortest paths without storing their vertex sequences. To construct an actual inspection route, also keep a next-hop matrix in Floyd–Warshall and the selected partner of each DP mask. Follow those decisions from the full mask. For each pair recover an original shortest path, append a copy of every traversed edge, and keep unique edge IDs for copies. The following procedure then constructs the circuit on that augmented graph.

{{code: GR-09/routes.hpp region=hierholzer}}

For weighted parallel edges, next hop alone may leave ambiguity about which edge to duplicate. Keep the identity of the selected original edge as part of the shortest-path reconstruction. When weights can be zero, ensure the reconstruction makes progress using a properly maintained predecessor or next-hop scheme.

### Example problem E2

A street sweeper receives n intersections and m bidirectional roads with nonnegative costs. The street sweeper may choose any depot. Return the cheapest cost to sweep every road at least once and end at the depot. If no such walk exists, return -1. There are at most twenty odd-degree intersections.

Start by reading the roads, accumulating their weights and degrees. A self-loop contributes two to a vertex's degree and one to the base sum. For shortest paths, initialise the diagonal to zero and keep minimum weights between each pair. After Floyd–Warshall, test all non-isolated intersections for reachability from the first non-isolated intersection. If one is unreachable, return -1. If there are none, return zero.

Collect the odd-degree vertices and fill the subset table. A street plan with all even degrees gives an empty odd list, so dp[0]=0 supplies the whole additional cost. A street plan that is a tree provides another strong sanity check: every bridge separates the graph into two sides. A closed walk crosses that cut an even number of times, and it must cross at least once to visit the bridge. It therefore crosses every tree edge at least twice. Traversing the tree and returning along each edge achieves exactly twice the base sum.

This observation makes a particularly good boundary test. Subdivide the branches of a star into arbitrary paths. E.g. use twenty leaves and many degree-two intermediate vertices. The twenty leaves are odd, the centre has even degree, and every bridge has to be traversed twice. This checks the supported limit of twenty odd vertices without relying on the DP to calculate its own expected answer.

For small random graphs an independent oracle can search states (coveredEdges, currentVertex), with shortest-path transitions along either direction of any road. The terminal state is the full edge mask at the original start. This oracle is exponential in m, which makes it unsuitable for the full constraints but useful for testing the matching reduction on small graphs, including zero weights and parallel edges.

### Where the picture breaks

The road inspection model assumes every edge is mandatory, every road can be taken in both directions, and all costs are nonnegative and additive. A one-way street problem needs a different balancing condition. A route that may finish at a different depot needs different endpoint parities. Time windows, vehicle capacities and optional roads introduce further constraints which the pairing model does not capture.

### Mistakes and misconceptions

> [!watch] Pairing only neighbouring odd junctions
> Two odd junctions may not be joined by a road, or only by an expensive one, while a way over even junctions is cheap. If you use only direct roads, the answer is too large or missing. Compute shortest distances between all odd junctions first.

> [!watch] Pairing the nearest two greedily.
> Four odd junctions lie on a road at 0, 3, 5 and 8. The nearest two are 3 and 5, distance 2. Then 0 and 8 are left, distance 8: together 10. The pairs 0–3 and 5–8 cost only `3 + 3 = 6`. A good first pair can make the rest expensive. Try all pairings with a mask.

> [!watch] Printing only the extra distance
> In the example the repeated road costs 5. The inspector also drives every road once, 14 in total. The answer is 19. The pairing gives only what is driven **twice**.

> [!watch] Keeping only the shortest of parallel roads
> For shortest paths that is fine. But each of two parallel roads must be inspected. If you delete one, its cost is missing in the sum, and the degrees at both ends are wrong too. Keep all roads in the sum and in the degrees; use the shortest only for distances.

> [!watch] Counting a loop as one end
> A road from a junction back to itself is left and entered there, so it adds 2 to the degree. With 1 the junction seems odd, you look for a partner, and the number of odd junctions may even become odd, which is impossible.

> [!watch] Ignoring separate road networks
> If roads lie on two islands, no closed drive covers both. The distance between odd junctions may be infinite, or, if both islands are even, nothing looks wrong at all and you print the sum. Test that all roads are connected.

> [!watch] Using a huge mask without checking k.
> With 20 odd junctions there are about a million masks, and that is fine. With 40 there are `10^12`, and the program asks for more memory than any judge has. The number of all vertices does not matter here, only the odd ones. Look for this limit in the statement.

### Check yourself

Why can every even-degree vertex stay out of the pairing?

<details class="answer">
<summary>Think about internal path incidences.</summary>

Its parity is already correct. Passing through it as an internal vertex adds two incidences.

</details>

Can the shortest path between two odd vertices pass through a third odd vertex?

<details class="answer">
<summary>What does an internal occurrence do?</summary>

Yes. Passing through adds two to its degree there, so its parity stays the same. It is still paired on its own.

</details>

If all edge-bearing vertices are connected and even, what is the answer?

<details class="answer">
<summary>Start from the Euler circuit condition.</summary>

The sum of all roads. An Euler circuit exists, so nothing is driven twice.

</details>

Can the optimal pairing contain an edge of metric distance zero?

<details class="answer">
<summary>Weights may be zero.</summary>

Yes. A zero-cost path can repair two odd vertices without additional cost.

</details>

Why does choosing the first set bit avoid missing pairings?

<details class="answer">
<summary>Every pairing contains its partner.</summary>

Any perfect pairing assigns exactly one partner to that vertex, and every possible partner is enumerated.

</details>

What is the answer for a single road of weight 7?

<details class="answer">
<summary>Must the inspector return?</summary>

14. Its endpoints are odd and the road must be crossed in both directions.

</details>

Why is the proof restricted to nonnegative weights?

<details class="answer">
<summary>Consider adding more repetitions.</summary>

A negative-weight undirected road allows unlimited back-and-forth traversals decreasing the objective, and dropping cycles in the lower-bound proof would no longer be valid.

</details>

### Change one thing

Allow the walk to start at prescribed vertex s and end at a different prescribed vertex t. The desired final degrees are odd at s and t and even elsewhere. Toggle the membership of s and t in the original odd-degree set, and pair the resulting even-sized set. Both endpoints must lie in the edge-bearing component for a nonempty road network.

### Variants and extensions

For many odd vertices, compute the metric closure and use a general minimum-weight perfect matching algorithm. For a directed postman problem, parity is replaced by the difference between in-degree and out-degree and extra directed paths can be chosen with a minimum-cost flow model. For a required closed inspection from a fixed depot, also verify that the depot can reach all mandatory edges. The source on De Bruijn graphs is about a different application of Euler circuits; the postman reduction changes the graph by duplicating selected edges.

{{trace: GR-09/06.trace.md}}

### Quick recap

Pay the original sum of edge weights. Find the vertices with odd degree, compute shortest distances, and find a minimum-cost perfect pairing of those vertices. Duplicate the matching paths. The resulting connected even multigraph has an Euler circuit. The lower-bound decomposition proves this extra cost is optimal.

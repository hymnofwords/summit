---
id: RARE-21.01
title: "Using Hall's condition without building a matching"
level: L8
hard: true
prereqs: [ALG-04]
cues: ["Rare topics"]
---

> [!story]
> A coordinator must assign each student one laboratory workstation. Each student's equipment requirements give a list of compatible workstations. There may be enough workstations overall, and every student may have a compatible choice, yet the assignment can still be impossible if several students all depend on the same smaller set of stations.

### The picture

> [!picture]
> Represent students on the left and workstations on the right. Draw an edge for each compatible assignment. A group of three students that collectively has access to only two workstations cannot all be assigned distinct stations.
>
> | In the situation | In the method |
> |---|---|
> | Students | Left vertices L |
> | Workstations | Right vertices R |
> | Compatibility | Bipartite edge |
> | Stations accessible to a group S | Neighbour set N(S) |
> | Two students sharing one station | Violation of matching |
> | Group with too few options | Hall bottleneck |

![A left subset with three vertices and only two distinct neighbours prevents a full matching.](img/01.svg)

### The idea in plain words

A matching in a graph is a collection of edges with no shared endpoints. In a bipartite graph, the vertices are divided into a left set L and a right set R, and each edge joins a left vertex to a right vertex. A matching covering L assigns every left vertex a distinct compatible right vertex. If the sides have the same size, such a matching covers both sides and is a perfect matching. If R is larger, some right vertices can remain unused.

For a subset S of the left vertices, let N(S) be the set of right vertices adjacent to at least one member of S. A matching covering all left vertices must send the members of S to distinct members of N(S). Thus N(S) must contain at least as many elements as S. This is a necessary condition.

Hall's theorem says that this condition is also sufficient. More formally, a matching covering L exists exactly when

$$|N(S)|\ge |S|\quad\text{for every }S\subseteq L.$$

A subset S with strictly fewer neighbours than members is called a **Hall bottleneck**, or a deficient set. It provides a compact certificate of impossibility. You need to exhibit just one such set to prove that no matching covers all left vertices.

The theorem is powerful because it replaces an existential question about a potentially enormous number of assignments with a structural statement about groups of left vertices. It is often easier to prove the inequality for every group using a counting argument than to design a matching manually. In a computational problem on an arbitrary graph, an efficient bipartite matching algorithm tests the condition indirectly and can extract a bottleneck when it fails.

### A tiny example by hand

Consider four students A,B,C,D and four workstations 0,1,2,3.

| Student | Compatible workstations |
|---|---|
| A | 0,1 |
| B | 0,1 |
| C | 0,1 |
| D | 2,3 |

Every student has two choices. All four workstations occur somewhere in the lists. The total number of workstations equals the number of students. However, choose S={A,B,C}. Its neighbour set is {0,1}, so |S|=3 and |N(S)|=2. At least one of A, B and C cannot be assigned.

Student D has access to two other workstations, but that does not help the first three students because none of those workstations is compatible with them. The group constraint reveals the problem that both individual degree checks and total set size checks miss.

Now add a compatible edge C–2. The assignment A–0, B–1, C–2 and D–3 covers every student. The new edge enlarges the deficient group's neighbourhood and makes a complete assignment possible in this example.

> [!pause] In the original graph, does S={A,B,C,D} itself violate Hall's inequality?

No. Its neighbour set contains all four workstations, so the inequality holds with equality. This demonstrates why the theorem quantifies over every left subset, rather than only the full left set.

### The precise version

We consider finite bipartite graphs, with no requirement that the sides have equal sizes. An edge means a pairing is allowed. Preference rankings, costs and stability do not enter Hall's theorem.

For every subset S of L, define

$$N(S)=\{v\in R:\text{some }u\in S\text{ is adjacent to }v\}.$$

The empty set has an empty neighbourhood and meets the inequality. Singletons require each left vertex to have at least one neighbour. Larger subsets require that compatible options be collectively numerous enough. If |L|>|R|, then S=L immediately violates the inequality, because N(L) is contained in R.

One equivalent formulation is the system of distinct representatives problem. Given finite sets A₁, A₂, ..., Aₖ, choose one member of each set so that all chosen members are distinct. View set indices as left vertices, all distinct candidate elements as right vertices and membership as edges. Hall's condition states that the union of any subcollection of k sets contains at least k different elements.

This formulation appears frequently in scheduling, allocating resources, assigning letters to positions, and constructing combinatorial objects with uniqueness constraints. Explicitly identifying what the left and right vertices represent is the most important modelling step.

### Why it works

The necessity is immediate from an injection. Suppose M is a matching covering L. Restrict that matching to the vertices in any subset S. Each u in S has a matched neighbour in N(S), and those matched neighbours are all distinct. They give an injection from S into N(S). Hence |N(S)|≥|S|.

For sufficiency, the mapped MCS text uses a strong induction argument on |L|. We reproduce the reasoning in our own notation because the two cases are useful in contest existence proofs.

The base case L empty is covered by the empty matching. If |L|=1, Hall's condition implies that its one vertex has a neighbour. Choose an edge to that neighbour.

Now assume the statement holds for all smaller left sets, and suppose the current graph satisfies Hall's condition. There are two cases.

Case one: every nonempty proper subset S of L has strictly more neighbours than members. Because sizes are integers, |N(S)|≥|S|+1. Choose an arbitrary left vertex u and one of its neighbours v; the existence of that edge follows from Hall's condition. Match u to v and remove both vertices. Every nonempty subset T of the remaining left side was a proper subset of the original L. Removing v can reduce its neighbourhood by at most one, so it still has at least |T| neighbours. The smaller graph satisfies Hall's condition. Apply induction to match the remaining left vertices, then include the chosen edge u–v.

Case two: there exists a nonempty proper subset S with |N(S)|=|S|. Such a set is often called tight. Consider the graph induced by S and N(S). For every subset T of S, its original neighbours already belong to N(S), so the Hall inequality remains true in that subgraph. Induction provides a matching covering S. Since S and N(S) have equal sizes, this matching uses all of N(S).

Now remove S and its neighbourhood. For any subset T of the remaining left vertices, suppose its remaining neighbour set N(T) outside N(S) were smaller than T. The original subset S∪T would then have neighbour set N(S)∪N(T). Its size would be

$$|N(S)|+|N(T)\setminus N(S)|<|S|+|T|=|S\cup T|.$$

That contradicts Hall's condition in the original graph. Therefore the smaller remaining graph also satisfies Hall's condition. Induction covers all remaining left vertices. The two matchings are disjoint on both sides, so their union covers L.

The cases exhaust the possibilities because a nonempty proper subset either has strictly more neighbours than vertices or some has equality; a smaller neighbourhood is excluded by assumption. Hence Hall's inequality is sufficient.

> [!picture]
> A tight subset S has exactly enough right vertices to match its own members. In any complete assignment, every member of N(S) is consumed by S. Split off S and its neighbourhood, then solve the remaining instance.
>
> | Part of the split | Reason it can be matched |
> |---|---|
> | S with N(S) | Original condition inherited by subsets of S |
> | L outside S, R outside N(S) | A violation would combine with S to violate the original condition |
> | Union of both matchings | They use disjoint left and right vertices |

This inductive proof gives a constructive existence argument but finding an arbitrary tight set by enumerating every subset may be expensive. We can also prove Hall's theorem and obtain an efficient certificate using augmenting paths.

### Finding a bottleneck computationally

Given a matching, an augmenting path begins at an unmatched left vertex, alternates between unmatched edges from left to right and matched edges from right to left, and ends at an unmatched right vertex. Reversing the membership of edges on this path increases the matching size by one.

A maximum matching has no augmenting path. The converse follows from the symmetric difference of a matching M and any larger matching M'. Each connected component of the symmetric difference is an alternating path or cycle, because every vertex is incident to at most one edge from each matching. The larger matching has more edges somewhere, so one alternating path contains one more M' edge than M edge. Its endpoints are unmatched in M, giving an augmenting path. Thus a matching with no augmenting path is maximum.

For a maximum matching that leaves at least one left vertex unmatched, start a traversal from **all** unmatched left vertices. Follow unmatched edges toward the right and matched edges back toward the left. Let S be the reached left set and T the reached right set.

Every neighbour of S is in T. An unmatched edge from a reached left vertex is traversed directly. If a left vertex is matched, it was reached by following its own matched edge from an already reached right vertex, so its matched neighbour is also in T. Conversely, every reached right vertex is a neighbour of some reached left vertex. Therefore T=N(S).

Every vertex of T must be matched; otherwise the traversal would have found an augmenting path from an unmatched left root. Its matched partner is in S because the traversal follows the matched edge back toward the left. Conversely every matched left vertex in S has its matched right partner in T. Thus the matching defines a bijection between T and the matched left vertices in S. Since S also contains all unmatched left roots, we get |S|>|T|=|N(S)|.

> [!pause] If we use a matching that is not maximum, could this same traversal reach an unmatched right vertex?

Yes. That would be an augmenting path, showing we must improve the matching before extracting the bottleneck. The final witness proof relies on maximum matching, not just a maximal matching that has no immediately addable single edge.

In fact the traversal produces a maximum-deficiency set. If a maximum matching has size m, it leaves |L|-m left vertices unmatched, all of which are in S. Hence |S|-|N(S)|=|L|-m. Any matching can cover at most |N(X)| members of any subset X, so at least |X|-|N(X)| left vertices must remain unmatched. This proves the deficiency formula

$$|L|-m=\max_{X\subseteq L} (|X|-|N(X)|).$$

When a matching covers L, the right-hand side is zero because all subsets satisfy Hall's condition and the empty set gives zero.

For the four-student example, suppose A–0, B–1 and D–2 have been matched, leaving C unmatched. From C we reach 0 and 1, then their matched students A and B. Those students have no additional neighbours. The final S is {A,B,C} and T is {0,1}, the exact witness we found by hand.

### An easy degree condition

A particularly useful consequence from MCS comes from counting edges. Suppose there is a positive integer d such that every left vertex has degree at least d and every right vertex has degree at most d. Then Hall's condition holds.

Fix any S⊆L. Count the edges from S to its neighbourhood N(S). The left-degree condition gives at least d|S| such edges. Every right vertex of N(S) has total degree at most d, so there are at most d|N(S)| edges entering the neighbourhood from S. Combining these inequalities gives d|S|≤d|N(S)|. Dividing by d>0 proves |S|≤|N(S)|.

As a special case, a finite d-regular bipartite graph with d>0 has a perfect matching. It satisfies the degree condition, and counting all edges from each side yields d|L|=d|R|, so both sides have equal sizes. The d>0 assumption matters because a graph with no edges and nonempty sides has no covering matching.

Repeatedly removing a perfect matching from a d-regular bipartite graph leaves a (d-1)-regular graph. Applying the same argument until no edges remain decomposes its edge set into d perfect matchings. This is a useful way to prove combinatorial scheduling and edge-colouring existence.

### What it costs

A direct Hall check over every subset of n left vertices takes exponential time. A matching algorithm is usually preferable for explicitly given graphs. The reference uses the simple augmenting-path method often called Kuhn's algorithm. It tries to augment once from each left vertex, using a fresh visited-right timestamp for each attempt.

Each search examines at most O(m+n_R) relevant adjacency and right-state work in a graph with m edges; with timestamps the scanning work across the reachable part is O(m) per attempt plus constant setup. The standard worst-case bound is O(n_L·m+n_L+n_R), excluding input reading, with O(n_L+n_R) extra storage beyond adjacency. Its recursion may be too deep on very large instances. For larger graphs use Hopcroft–Karp or a suitably implemented flow algorithm.

Extracting S and T after maximum matching takes O(n_L+n_R+m) time. Checking a claimed bottleneck requires marking the listed left vertices and counting distinct right neighbours, also at most linear in the input. It is unnecessary to enumerate all subsets when an efficient maximum matching algorithm is available.

### C++20 code

The following implementation computes a maximum matching with augmenting paths. Each attempt follows an unmatched right vertex or recursively reroutes the current holder of a right vertex. The visited timestamp prevents repeatedly exploring the same right vertex within one attempt.

{{code: RARE-21/hall.hpp region=matching}}

Process left vertices in order. After adding each new left vertex, the existing matching was maximum on the previously processed left set. Including one new vertex can increase the optimum by at most one. If it can increase, an augmenting path relative to the existing matching must begin at the newly added vertex, since there was no augmenting path entirely among previously processed vertices. Searching from that new vertex and augmenting if possible therefore maintains maximum cardinality on the prefix. This proves the simple outer loop.

The next helper assumes the supplied matching is maximum. It traverses every neighbour of reached left vertices, including a matched edge if encountered. That inclusion is harmless because the matched right neighbour of any reached matched left vertex is already reached via the edge used to enter that vertex. The traversal thus computes the same S and T as the alternating-path proof.

{{code: RARE-21/hall.hpp region=witness}}

Finally check a proposed left subset independently by counting its distinct neighbours and comparing the sizes.

{{code: RARE-21/hall.hpp region=verify}}

This verifier requires valid original edge endpoints, as does the graph representation. It rejects repeated or out-of-range IDs in the claimed subset. It does not need to know how the subset was obtained. The strict inequality alone certifies that no matching covers the whole left side.

### Example problem E1

**Distinct badges.** Each of n participants lists a set of acceptable badge identifiers. Each identifier can be assigned at most once. Determine whether an assignment exists, and if not print a group of participants requesting too few distinct badges.

Compress all distinct badge values to right-vertex indices. Create a left vertex per participant and add membership edges. Compute a maximum matching. If its size is n, output success and use the matched right IDs to recover the original badge identifiers. Otherwise traverse alternating edges from all unmatched left vertices, obtain S and print its original participant IDs. The checker can independently verify that the union of their acceptable badge sets has size less than |S|.

For the original four-student instance, the answer is negative with the certificate A,B,C. If an input contains duplicate compatible identifiers within one participant's list, they are still one possible badge. Counting edges instead of distinct neighbours would falsely inflate N(S). The matching algorithm can tolerate repeated adjacency entries, while the witness verifier explicitly marks neighbours.

### Example problem E2

**Minimum unassigned workers.** There are n workers and m jobs, each job available at most once. Each worker may perform any compatible job. Determine the minimum number of workers who must remain unassigned.

This is n minus the maximum matching size. Hall's deficiency formula shows that the answer also equals the maximum excess |S|-|N(S)| over all worker subsets. For the sample with three workers depending on just two jobs and another worker with its own two choices, the minimum unassigned count is one.

A related formulation allows job v to accept up to c[v] workers. Replace that right vertex conceptually with c[v] identical slots. A set S of workers has access to the sum of capacities of its distinct neighbouring jobs. Hence the capacitated Hall condition is

$$\sum_{v\in N(S)} c[v]\ge |S|\quad\text{for every }S\subseteq L.$$

For large capacities, construct a flow network instead of literally copying slots: connect the source to each worker with capacity one, compatible workers to jobs with capacity one, and jobs to the sink with the given job capacities. A flow of value n precisely represents a complete feasible assignment. This is an application of the same Hall counting idea; the explicit matching code above implements the unit-capacity case.

### Where the picture breaks

The workstation story models feasibility with binary compatibility and one student per station. It does not decide which of several feasible assignments best satisfies preferences, or minimise a cost. Stable matching and weighted matching have additional objectives. If right-side options have capacities greater than one, replace the cardinality of the neighbour set by its total capacity under the appropriate model.

### Mistakes and misconceptions

> [!watch] Looking only at single vertices
> Three students each know two workstations, so everybody "has a choice". But all three know the same two, and one student goes empty. The condition speaks about every **group**: 3 people with only 2 places between them can never be seated.

> [!watch] Testing only the complete left side
> Four students and four workstations, all of which occur somewhere: `4 ≤ 4`. Still A, B and C share only 0 and 1. The spare place of D hides the shortage in the total. The bad group is often a small part, so the whole side proves nothing.

> [!watch] Counting edges instead of neighbours
> A, B and C have 6 edges, and 6 is more than 3. But these edges end at only two different workstations. The set N(S) contains each neighbour **once**. In code, use a set or a mark, not a sum of degrees.

> [!watch] Calling the matching perfect
> With 3 students and 5 workstations, Hall's condition can give everybody on the left a place. Two workstations remain empty. The matching covers L, but it is perfect only if both sides have the same size. Read which side the statement asks about.

> [!watch] Stopping at a matching that cannot be extended directly
> A knows 0 and 1, B knows only 0. If A takes 0, no edge can be added, and it looks as if B were a counterexample. But A can move to 1. "No free edge" is not the same as "largest". Search for augmenting paths before you conclude anything.

> [!watch] Reading off the bad group too early
> The group is found by a search from an unmatched left vertex. That works only after the matching is a **maximum**. Before that, the search may reach a free vertex on the right. Then there is an augmenting path and no proof of a shortage.

> [!watch] Forgetting `d ≥ 1` in the degree argument
> If each left vertex has at least `d` edges and each right one at most `d`, then `d·|S| ≤ d·|N(S)|`, and dividing by `d` gives Hall's condition. For `d = 0` you would divide by 0, and in fact there are no edges at all. State the condition.

> [!watch] Expecting more than existence
> Hall's condition answers "can everybody get a place?" It does not say which matching is cheapest, or whether two people would rather change partners. For costs you need the Hungarian method or a flow with costs, for preferences the stable matching.

### Check yourself

What does N(S) contain?

<details class="answer">
<summary>Consider all compatible options.</summary>

Every right vertex adjacent to at least one member of S, counted once.

</details>

Why is |N(S)|≥|S| necessary?

<details class="answer">
<summary>Restrict an existing matching.</summary>

The matched neighbours give an injection from S into N(S).

</details>

If each left vertex has a neighbour, is Hall guaranteed?

<details class="answer">
<summary>Use three students sharing two stations.</summary>

No. Every group must have enough neighbours together, and not only every single vertex.

</details>

In the induction, what happens to a tight subset S?

<details class="answer">
<summary>Its neighbourhood has equal size.</summary>

Match it independently and remove both S and N(S); the remaining graph still satisfies Hall.

</details>

Why can no reached right vertex be unmatched after maximum matching?

<details class="answer">
<summary>Follow the alternating route.</summary>

Then the way to it would be an augmenting path, and the matching could still grow.

</details>

If a matching of size 7 covers 7 of 10 left vertices, what is the maximum Hall deficiency?

<details class="answer">
<summary>Use the deficit formula.</summary>

3. Three left vertices stay without a partner, and this number equals the largest shortage.

</details>

Why does min left degree≥d≥max right degree imply Hall?

<details class="answer">
<summary>Count edges incident to a subset.</summary>

At least d|S| edges leave S and at most d|N(S)| enter its neighbourhood, so |S|≤|N(S)|.

</details>

### Change one thing

Suppose compatible stations have capacities rather than one available place. Conceptually create a copy for every slot, with the same compatible students. Hall's condition becomes a lower bound on the total capacity of each neighbourhood. Use a maximum-flow formulation when literal copies would make the graph too large.

### Variants and extensions

Hall's theorem is also the basis for many systems of distinct representatives arguments. The positive regular bipartite graph corollary yields a decomposition into edge-disjoint perfect matchings. Kőnig's theorem relates maximum bipartite matching size to minimum vertex cover, and the same alternating search can construct a minimum cover by taking unreached left vertices together with reached right vertices. For general non-bipartite graphs, Hall's bipartite criterion is insufficient; matching existence and maximum matching require different results.

{{trace: RARE-21/01.trace.md}}

### Quick recap

Hall's theorem states that L can be covered exactly when each left subset has at least as many distinct right neighbours as members. Necessity follows from an injection; sufficiency follows by strong induction or alternating paths. After maximum matching, an alternating traversal from unmatched left vertices exposes a maximum-deficiency bottleneck. The maximum deficiency equals the minimum number of uncovered left vertices.

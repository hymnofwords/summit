---
id: RARE-19.01
title: "Chordal graphs and perfect elimination orders"
level: L8
hard: true
prereqs: [ALG-04]
cues: ["chordal graph", "perfect elimination order", "maximum cardinality search", "simplicial vertex", "triangulated graph", "clique number", "chromatic number", "clique tree"]
---

> [!story] The seating of a festival
> A festival books performers, and some pairs cannot share a time slot. The organiser draws a dot for each performer and a line for each clashing pair, and asks for the fewest slots. On a general drawing this is one of the famously hard questions: nobody knows a fast method.
>
> The organiser tries the obvious plan of giving each performer, in booking order, the first free slot. On one set of bookings it uses three slots where two would do. Then the organiser notices something special about the drawing: whenever clashes run in a ring of four or more, two performers on opposite sides of the ring clash as well. That single promise turns the hard question into a short one.

A **chord** of a cycle is an edge joining two of its vertices that are not neighbours along the cycle. A graph is **chordal** (also called **triangulated**) when every cycle of four or more vertices has a chord. On chordal graphs, colouring, largest clique, largest independent set and smallest clique cover all have simple linear-time style methods, although each is hard in general. The tool behind all of them is one special ordering of the vertices.

### The picture: peeling one corner at a time

> [!picture] Peeling a patchwork of triangles
> Imagine a patchwork built from tight little knots of friends. There is always a person at an outer corner, all of whose friends know one another. Removing that person leaves a smaller patchwork of the same kind.
>
> | In the patchwork | In the graph |
> |---|---|
> | person | vertex |
> | friendship | edge |
> | a knot where all know all | clique |
> | corner person | simplicial vertex |
> | the order in which corners are removed | perfect elimination order |
> | a ring with no shortcut | chordless cycle, which is forbidden |

![A ring of four without a shortcut, and the same ring with a diagonal.](img/chord.svg)

### The idea in plain words

A vertex is **simplicial** when its neighbours are pairwise joined. Such a vertex is easy to reason about: whatever happens elsewhere, its neighbourhood is one tight group. A chordal graph always has a simplicial vertex, and deleting it leaves a chordal graph. So the whole graph can be peeled away one easy vertex at a time.

An ordering `v1, v2, …, vn` is a **perfect elimination order** when, for every `i`, the neighbours of `vi` that come **later** in the list form a clique. Peeling in this order means every vertex is simplicial at the moment it leaves.

Read backwards, the same list builds the graph up. Each new vertex arrives attached to a clique of vertices already present. That backward reading is the one the algorithm produces, so two names are used in this lesson. The **search order** is the building order. The **elimination order** is its reverse. The **earlier neighbours** of a vertex are its neighbours that come before it in the search order.

### A tiny example by hand

Take the ring `1-2-3-4-1` with the diagonal `1-3`. Vertices 2 and 4 are simplicial: the neighbours of each are 1 and 3, which are joined. Vertices 1 and 3 are not, because 2 and 4 are not joined.

> [!pause] Before the table: predict
> Which order of the four vertices would peel this graph, and which order could never be used?

> [!pause] Count the earlier neighbours
> If the search visits 4, 3, 1, 2, how many visited neighbours does each vertex have at the moment it is visited?

<details class="answer">
<summary>Then check</summary>

0, 1, 2 and 2. Any order that starts peeling with vertex 1 or 3 fails, while 2, 1, 3, 4 works.

</details>

{{trace: RARE-19/chordal.trace.md}}

Every row says yes, so the order is perfect and the graph is chordal. Remove the diagonal and the same search visits 4, 3, 2, 1. The last vertex then has earlier neighbours 2 and 4, which are not joined, and the test fails.

![The search builds the graph up, and its reverse peels it.](img/order.svg)

### The precise version

**Maximum cardinality search.** Give every vertex a counter starting at 0. Repeatedly visit an unvisited vertex with the largest counter, and add 1 to the counter of each of its unvisited neighbours. Ties may be broken in any way.

**Verification.** For each vertex `v` let `p` be its earlier neighbour visited latest, called its **parent**. Check that every other earlier neighbour of `v` is a neighbour of `p`.

**Theorem.** A graph is chordal if and only if the reverse of a maximum cardinality search is a perfect elimination order. So run the search, run the verification, and the answer is decided.

{{code: RARE-19/chordal.teach.cpp region=solve}}

The shared part of every program in this lesson is the search itself and the list of earlier neighbours, latest first. The test above and the three applications below are each a few lines on top.

### Why it works

**In one breath.** A perfect order rules out long rings, and a search that always visits the most connected vertex cannot miss a perfect order when one exists.

**A perfect elimination order implies chordal.** Take any cycle of four or more vertices and look at the vertex of the cycle that is eliminated first. Its two cycle neighbours are both later, so they are joined. That edge is a chord.

**Comparing with the parent is enough.** Go through the vertices in search order and suppose all earlier vertices have pairwise joined earlier neighbours. For vertex `v` with parent `p`, every other earlier neighbour `u` was visited before `p`. If `u` is joined to `p` then `u` is an earlier neighbour of `p`, and those are pairwise joined. So the whole set, `p` included, is a clique. Conversely, if some `u` is not joined to `p`, the set is not a clique and the order is not perfect.

**What the search guarantees.** Suppose `u` is visited before `v`, `v` before `w`, and `u` is joined to `w` but not to `v`. When `v` was chosen its counter was at least the counter of `w`. The vertex `u` counts for `w` and not for `v`. So some other vertex `x`, visited before `v`, counts for `v` and not for `w`.

**The search finds a perfect order.** Let the graph be chordal and suppose the order is not perfect. Then some vertex has two earlier neighbours that are not joined. That is a **bad path**: a path without chords, of at least two edges, whose interior vertices are all visited after both of its ends. Among all bad paths choose one whose later end is visited as early as possible. Call the earlier end `u`, the later end `v`, and let `w` be the neighbour of `u` on the path. Then `u` comes before `v`, `v` before `w`, and `u` is joined to `w` but not to `v`. The guarantee gives a vertex `x` before `v`, joined to `v` and not to `w`.

If `x` were joined to `u`, start at `x` and go to the path vertex nearest `u` that is joined to `x`, follow the path to `u`, and return to `x`. That vertex is not `w`, so this is a cycle of at least four vertices with no chord, impossible in a chordal graph. So `x` is not joined to `u`. Now go from `x` to the path vertex nearest `u` that is joined to `x`, or to `v` itself if there is none closer, and continue to `u`. This is a bad path with ends `x` and `u`, both visited before `v`. That contradicts the choice of the path, so no bad path exists.

**Where simplicial vertices come from.** The theorem also shows that every chordal graph has a perfect elimination order, and therefore a simplicial vertex: the vertex visited last. A classical fact due to Dirac says more, that a chordal graph which is not complete has two simplicial vertices that are not joined. This is why the search may start anywhere.

**Check on the tiny example.** Vertex 2 was visited last with earlier neighbours 1 and 3. They are joined, so 2 is simplicial, and it is first in the elimination order.

### What it costs

The search keeps the unvisited vertices in a set ordered by counter. There are at most `m` counter updates and `n` removals, so it takes `O((n + m) log n)`. Replacing the set with one list per counter value gives `O(n + m)`, since the largest counter rises by at most one per update. The verification performs one adjacency lookup per earlier neighbour, `O(m log n)` with sets or `O(n + m)` with a marking array processed parent by parent. Memory is `O(n + m)`.

| n | m | set version |
|:---|:---|:---|
| 1,000 | 500,000 | about 10^7 basic steps |
| 100,000 | 200,000 | about 5·10^6 |
| 200,000 | 1,000,000 | about 4·10^7 |

### Example problem E1: the fewest slots and the number of timetables

> **Problem.** A festival has `n` performers and `m` clashing pairs, and the clash graph is promised to be chordal. Find the fewest time slots needed, and the number of ways to assign one of `k` slots to every performer so that no clashing pair shares a slot, modulo `10^9+7`.
>
> Limits: `n ≤ 100,000`, `m ≤ 200,000`, `k ≤ 10^9`.
>
> Example: the ring of four with one diagonal and `k = 4` gives 3 slots and 48 timetables.

**Plan.** Colour in search order. When a vertex is reached, its coloured neighbours are exactly its earlier neighbours, and they are pairwise joined, so they use that many **different** colours. It therefore has exactly `k − d` choices, where `d` is their number, no matter which colours were picked before. The count is the product of `k − d` over all vertices.

{{trace: RARE-19/colour.trace.md}}

**Fewest slots.** Let `D` be the largest `d`. A vertex together with its earlier neighbours is a clique of size `D + 1`, so at least `D + 1` slots are needed. Greedy colouring in search order never needs more, since each vertex has at most `D` coloured neighbours. So the chromatic number equals the clique number. Graphs in which this holds for every induced subgraph are called **perfect**, and chordal graphs are one family of them.

{{code: RARE-19/colour.teach.cpp region=solve}}

**Testing.** For up to eight vertices, try all `k^n` assignments and all vertex subsets for the largest clique. Generate chordal inputs by adding one vertex at a time and joining it to part of an existing clique, then shuffle the labels, so the program cannot rely on the input order.

{{code: RARE-19/colour.contest.cpp region=snippet}}

### Example problem E2: the most performers on one stage

> **Problem.** From the same clash graph choose as many performers as possible with no clashing pair among them.
>
> Limits: `n ≤ 100,000`, `m ≤ 200,000`.
>
> Example: the ring with a diagonal gives 2, namely performers 2 and 4.

**Plan.** Walk the elimination order. Take a vertex if no neighbour of it has been taken.

{{trace: RARE-19/independent.trace.md}}

**Why the greedy choice is safe.** Let `v` be simplicial in the graph that remains. A best set contains at most one vertex of `v` and its neighbours, because they form a clique, and it contains at least one, or `v` could be added. Swapping that one for `v` cannot create a clash, since every neighbour of `v` is in the same clique. So some best set contains `v`.

**A certificate for free.** Every vertex ends up chosen or blocked. Each chosen vertex together with its later neighbours is a clique, and these cliques cover everything, because a vertex is first blocked while it is still waiting in the order. Two chosen performers can never fit in one clique. So the number of cliques in the cover equals the size of the set, which proves both are optimal.

{{code: RARE-19/independent.teach.cpp region=solve}}

{{code: RARE-19/independent.contest.cpp region=snippet}}

### All the maximal cliques

A clique is **maximal** when no vertex can be added to it. A general graph can have exponentially many. A chordal graph has at most `n`: for any maximal clique, look at its member visited last; the others are earlier neighbours of it, so the clique is that vertex with all its earlier neighbours.

So there is one candidate per vertex, and only the contained ones must be removed. The candidate of `v` lies inside the candidate of a child `w`, a vertex whose parent is `v`, exactly when `w` has one more earlier neighbour than `v`.

{{trace: RARE-19/cliques.trace.md}}

{{code: RARE-19/cliques.teach.cpp region=solve}}

The maximal cliques can be arranged in a tree, the **clique tree**, in which the cliques containing any given vertex form a connected piece. Dynamic programming over that tree solves many further problems when the cliques are small, and it is the simplest case of a tree decomposition.

### A second example by hand

Vertices 1 to 6 with edges `1-2`, `1-3`, `2-3`, `2-4`, `3-4`, `3-5`, `4-5`, `5-6`: a strip of three triangles with a tail.

The search starts at 6 and visits 6, 5, 4, 3, 2, 1. The earlier neighbours, latest first, are: none for 6; vertex 6 for 5; vertex 5 for 4; vertices 4 and 5 for 3; vertices 3 and 4 for 2; vertices 2 and 3 for 1. Each pair listed is joined, so the graph is chordal.

The largest count of earlier neighbours is 2, so three colours are needed. With three colours the number of colourings is `3 · 2 · 2 · 1 · 1 · 1 = 12`.

For the independent set walk 1, 2, 3, 4, 5, 6. Take 1, which blocks 2 and 3. Take 4, which blocks 5. Take 6. The answer is 3, matched by the cliques `{1, 2, 3}`, `{4, 5}` and `{6}`.

The candidates for maximal cliques are `{6}`, `{5, 6}`, `{4, 5}`, `{3, 4, 5}`, `{2, 3, 4}` and `{1, 2, 3}`. The first is inside the second and the third inside the fourth, which leaves four maximal cliques.

### Weighted independent set, worked through

The weighted form is worth one hand run, because the two passes are easy to mix up. Take the path `a-b-c` with weights 3, 5 and 3. An elimination order is `a, b, c`.

First pass, in elimination order. Vertex `a` still has weight 3, so mark it and subtract 3 from its later neighbour `b`, which drops to 2. Vertex `b` still has positive weight 2, so mark it and subtract 2 from `c`, which drops to 1. Vertex `c` still has positive weight 1, so mark it.

Second pass, walking the marked vertices backwards. Take `c`. Then `b` is skipped because it touches `c`. Then take `a`, which touches nothing chosen. The result is `a` and `c` with total weight 6, and that beats the single middle vertex worth 5.

The amounts marked in the first pass are 3, 2 and 1, and their sum is also 6. This is not a coincidence. Each marked amount is a price placed on the clique formed by the vertex and its later neighbours, and every vertex receives total price at least its weight. No independent set can use a clique twice, so no set weighs more than the sum of the prices. The chosen set reaches that sum, so it is optimal. It is the weighted version of the certificate seen in example E2.

### Counting the fill when a graph is not chordal

The same ordering idea tells what goes wrong outside the class. Choose any order and eliminate vertices one at a time. Before a vertex leaves, join all its remaining neighbours to each other. The edges added are the **fill**. The graph with the fill is chordal, and the order used is perfect for it.

On the plain ring of four, eliminating vertex 1 first adds the edge between 2 and 4, and nothing else is needed. On a large grid, a careless order can add a very large number of edges, while a good order adds far fewer. Finding the order with the least fill is hard in general, so programs use rules of thumb such as eliminating a vertex of smallest current degree. A contest solution meets this when the graph is nearly a tree: vertices of degree at most two can be eliminated one after another, joining their two neighbours, which is exactly how series-parallel graphs are reduced.

### Implementing it without surprises

**Read the graph as simple.** Sort each adjacency list and remove repeats if the statement allows the same pair twice.

**Keep the earlier neighbours in latest-first order.** Then the parent is the first entry, and no search for it is needed.

**Do not build an adjacency matrix for large inputs.** A set per vertex, or a sorted list with binary search, answers the lookups of the verification within `O(m log n)`.

**Separate the test from the application.** When the statement promises a chordal graph, the test can be left out. When it does not, running an application on a graph that fails the test gives a wrong number with no sign of trouble.

**Finding a witness.** When the test fails, at parent `p` and vertex `u`, the graph has a chordless cycle of length four or more. A judge may ask for it. One way is to try, for each vertex `v` and each pair of its non-joined neighbours, a breadth-first search between the pair that avoids `v` and its other neighbours; a shortest path found closes a chordless cycle. That is slower and is only needed when the cycle itself must be printed.

**Interval clashes.** If each performer occupies a time interval and two clash when intervals overlap, the graph is chordal, and sorting by right endpoint is already a perfect elimination order. No search is needed. The familiar sweep for the fewest rooms is the colouring above in another form.

### How to test it

The most direct brute force for chordality looks for a subset of four or more vertices whose induced graph is a single ring: every vertex has exactly two neighbours inside the subset, and the subset is connected. This follows the definition and shares no idea with the fast method, which is what makes it a good judge. Mix random graphs, most of which fail on larger sizes, with generated chordal graphs, which always pass, so both answers are exercised. Shuffle vertex numbers in both.

### Recognising the problem in disguise

Look for a promise about **shortcuts** in every ring, for graphs built by repeatedly attaching a new vertex to a group that is already fully connected (a **k-tree** when the group size is fixed), for overlapping intervals, and for families of subtrees of one tree where two clash when they share a node. That last description is exactly the class of chordal graphs. In numerical work the same ordering appears as elimination of a sparse symmetric matrix without creating new non-zero entries.

### Where the picture breaks

> [!picture] Limits of the patchwork
> A patchwork suggests something flat and drawn on a table; the graph class is wider and narrower than that.
>
> | The picture says | What to remember |
> |---|---|
> | pieces lie flat | cliques of any size are allowed, planar or not |
> | triangles are enough | a ring of triangles around a hole is not chordal |
> | any corner will do | only simplicial vertices may be peeled |
> | every graph can be peeled | only chordal graphs can |

A graph that is not chordal can be **made** chordal by adding edges, and finding the addition with the smallest largest clique is the treewidth problem, which is hard. The methods here therefore do not extend to general graphs for free.

### Mistakes and misconceptions

> [!watch] Running the clique rules on a graph that is not chordal.
> On a ring of four the product for two colours is 0, but two proper colourings exist. Test chordality first, or be sure the statement guarantees it.

> [!watch] Using the search order where the elimination order is needed.
> On a star searched from the centre, taking vertices in search order picks the centre alone. The independent set must be read backwards.

> [!watch] Replacing maximum cardinality search by breadth-first or depth-first search.
> Plain breadth-first order ignores how many visited neighbours a vertex has, and there are chordal graphs on which some breadth-first orders fail the test.

> [!watch] Testing only that there is a parent
> On a ring of four each vertex has an earlier neighbour, so the weak test says "chordal". The full test asks: are all **other** earlier neighbours joined to the parent? For the last vertex of the ring they are not.

> [!watch] The wrong parent
> A vertex has the earlier neighbours 2 (visited first) and 7 (visited last). The parent is 7. With 2 as the parent the test fails for graphs that are chordal. Choose by the time of the visit, not by the number.

> [!watch] Visiting a vertex twice
> Its weight is raised although it has already left the queue. It returns with a higher weight and is chosen again, and the order has `n + 1` entries. Skip visited neighbours when raising weights.

> [!watch] Stopping after the first component
> The graph consists of two triangles without a connection. The search from vertex 1 visits three vertices, and the order is incomplete. Put **all** vertices into the queue with weight 0 at the beginning; then the search goes on by itself.

> [!watch] Keeping double edges and loops
> The edge 1–2 is there twice. Vertex 2 then has two earlier neighbours instead of one, and the number of colourings gets the factor `k − 2` instead of `k − 1`. Remove repeats and loops while reading.

### Check yourself

**1. Predict.** Is a tree chordal?

<details class="answer">
<summary>Look for rings</summary>

Yes. It has no cycle at all, so it has no long chordless cycle. A leaf is a simplicial vertex.

</details>

**2. True or false.** A graph made only of triangles glued anywhere is chordal.

<details class="answer">
<summary>Think of a ring of triangles</summary>

False. Triangles glued edge to edge around a hole leave a long ring with no chord.

</details>

**3. Find the bug.** A solution computes the largest independent set by scanning the search order.

<details class="answer">
<summary>Which end is simplicial?</summary>

The vertex visited **last** has only neighbours that all know each other. This is the safe one to take first. So go through the list from the end.

</details>

**4. What changes if....** we need the fewest cliques that cover all vertices?

<details class="answer">
<summary>Same scan</summary>

Each chosen vertex with its later neighbours is one clique, so the number equals the size of the independent set.

</details>

**5. Compute by hand.** Two triangles sharing one edge, three colours. How many proper colourings?

<details class="answer">
<summary>Multiply</summary>

3 times 2 times 1 times 1, which is 6.

</details>

**6. Explain it back.** Why is comparing with the parent enough?

<details class="answer">
<summary>The parent was checked too</summary>

The other earlier neighbours are visited before the parent. Being joined to it, they are among its earlier neighbours, which are already pairwise joined.

</details>

**7. Cost.** n is 200,000 and m is 400,000. Is the set-based version fast enough?

<details class="answer">
<summary>Count set operations</summary>

Yes. About n plus m updates, each logarithmic, is roughly ten million basic steps.

</details>

**8. Design.** How would you list one largest clique?

<details class="answer">
<summary>Keep the vertex</summary>

In the search, note the vertex with the most earlier neighbours. It and these neighbours are all joined to each other, and in a chordal graph no clique is larger.

</details>

### Change one thing

Give each performer a **weight** and ask for the heaviest set with no clash. Predict first whether the same greedy works. It does not, since a heavy neighbour of a simplicial vertex may be worth more than the vertex itself. The repair is a two-pass method: walk the elimination order, keep each vertex that still has positive weight and subtract that weight from its later neighbours, then walk the kept vertices backwards and take those with no chosen neighbour.

### Variants and extensions

- **Lexicographic breadth-first search** is the other classical ordering; it also yields a perfect elimination order on chordal graphs.
- **Clique trees** support dynamic programming when maximal cliques are small.
- **Interval graphs** are the chordal graphs whose clique tree can be a path.
- **Split graphs** are chordal graphs whose complements are chordal.
- **Treewidth** asks for the best chordal supergraph and is hard in general.

### What to practise next

- Trace the second example on paper without looking.
- Write the search and the verification from memory.
- Solve the three practice tasks below the frame.

### Quick recap

- Chordal means every ring of four or more has a shortcut.
- A simplicial vertex has pairwise joined neighbours.
- Reverse maximum cardinality search is a perfect elimination order exactly when one exists.
- Verify by comparing earlier neighbours with the parent.
- Colouring multiplies k minus d; the independent set greedy walks the elimination order; at most n maximal cliques.

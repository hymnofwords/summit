---
id: GR-10.05
title: "Disjoint paths, path covers in DAGs and Dilworth's theorem"
level: L6
hard: false
prereqs: [GR-10.04]
cues: ["routes that share no road", "routes that share no junction", "node splitting", "vertex capacity", "cover all nodes with fewest paths", "longest set of mutually incomparable items", "Dilworth"]
---

> [!story] Two couriers, one crossroads
> A dispatcher wants several couriers to travel from the office to the client without any two passing through the same junction, so one blocked junction delays only one of them.
>
> The map shows two routes that use different roads and still meet at a single square. Counting roads says two. Counting squares says one.
>
> The same flow machine answers both, once each square is drawn as a road of its own.

Two paths are **edge-disjoint** if they share no edge and **vertex-disjoint** if they share no vertex except the ends. Both are unit flows. This lesson also turns a question about covering a directed acyclic graph with few paths into a matching, and states **Dilworth's theorem**, which connects it to large sets of unrelated items.

### The picture: turnstiles at the squares

> [!picture] A one-person turnstile
> Put a turnstile inside every junction: you enter on one side and leave on the other, and the turnstile lets one courier through.
>
> | In the picture | In the algorithm |
> |---|---|
> | entrance of the square | vertex v in |
> | exit of the square | vertex v out |
> | turnstile | edge v in to v out, capacity 1 |
> | a road | edge u out to v in |
> | number of couriers | maximum flow |
> | squares that stop everyone | minimum cut through turnstiles |

![A vertex split into two](img/disjoint.svg)

### The idea in plain words

For edge-disjoint paths, give every edge capacity 1; the max flow counts the paths, and following the used edges recovers them. For vertex-disjoint paths, split every vertex v into two copies joined by an edge of capacity 1, leave the two end vertices unlimited, and connect the out copy of u to the in copy of v for every edge.

By the max-flow min-cut theorem the number of disjoint paths equals the smallest number of edges, or vertices, whose removal separates the ends. That pair of facts is **Menger's theorem**.

### A tiny example by hand

Take edges 1-2, 1-3, 2-4, 3-4, 4-5. Vertex 1 is the start and 5 the end.

> [!pause] Before the table: predict
> How many edge-disjoint paths are there, and how many vertex-disjoint?

> [!pause] A shared square
> Two roads enter square 4 and two leave it. Edge-disjoint counting allows two paths through. What does splitting allow?

<details class="answer">
<summary>Then check</summary>

Only one, because the turnstile edge has capacity 1.

</details>

{{trace: GR-10/disjoint.trace.md}}

Only one of each: the single edge 4-5 is a bottleneck. Add an edge 1-5 and both counts become 2, because the new path shares nothing.

### The precise version

Below, the split vertex for v is numbered 2v and 2v + 1. The start and end get a large capacity on their inner edge, because all paths are allowed to meet there. Every original edge gets capacity 1, so that a direct start to end road is counted once.

{{code: GR-10/disjoint.teach.cpp region=solve}}

Rules to remember:

1. Edge-disjoint: capacity 1 per edge.
2. Vertex-disjoint: split every inner vertex.
3. Original edges go from out to in.
4. Start at s in and finish at t out, with large inner capacity.
5. The answer is the max flow.

### Why it works

**In one breath.** A unit flow through capacity-one edges splits into that many paths that reuse nothing, and splitting turns a vertex limit into an edge limit.

**In more detail.** With integer capacities a maximum flow with whole values exists, so each edge carries 0 or 1. Follow used edges from the start to the end and remove them; what remains is still a legal flow of value one less. After as many rounds as the value you hold that many paths, none sharing an edge. In the split graph two paths through v would need two units on its inner edge, which holds one.

Conversely any set of k disjoint paths is a flow of value k. So the maximum flow equals the largest number of paths.

**Check on the tiny example.** With the edge 1-5 added, the flow is 2: one unit goes straight and one through 2 or 3 and then 4.

### What it costs

The split graph has 2V vertices and V + E edges, so Dinic on unit capacities is fast: O(E V^(1/2)) for the vertex version.

### Example problem E1: how many separate routes

> **Problem.** A network of n junctions and m one-way roads. Print the most routes from junction 1 to junction n such that no two share a junction other than the ends, and no road is used twice.
>
> Limits: n up to 500, m up to 2000.
>
> Example: roads 1-2, 2-4, 1-3, 3-4 give 2.

**Plan.** Split each junction, then run Dinic.

**Testing.** The brute force lists every simple route and finds the largest compatible group, for up to 6 junctions. 1,000 random cases and edge cases, including parallel and self-loop roads, agree.

**Contest version.**

{{code: GR-10/disjoint.contest.cpp region=snippet}}

#### Minimum path cover of a DAG

Now cover every vertex of a directed acyclic graph with the fewest paths that share no vertex. Start with one path per vertex. Each edge u to v that you use joins the path ending at u with the path starting at v, saving one. A vertex may use one edge out and one edge in. That is a matching between a left copy of the vertices (who comes next) and a right copy (who came before). The answer is V minus the maximum matching. Cycles would break it: the joined pieces could close into a loop, which is not a path.

{{code: GR-10/pathcover.teach.cpp region=solve}}

For edges 1-3, 2-3, 3-4, 2-4 the matching takes 1-3 and 3-4, so two paths cover four vertices. The table shows the progress.

{{trace: GR-10/pathcover.trace.md}}

#### When paths may share vertices

If a path may pass through a vertex already covered, first add an edge u to v whenever v is reachable from u. This **transitive closure** lets a path skip over vertices, after which the disjoint version gives the right answer. It costs O(V E) to build and can make the graph dense.

#### Dilworth's theorem

In a partial order, a **chain** is a set where every two items are comparable and an **antichain** one where no two are. Dilworth says the size of the largest antichain equals the fewest chains that cover everything. In a DAG read "u reaches v" as u below v: the fewest chains is the path cover of the closure. So a question such as "what is the largest set of boxes where none fits in another" becomes a matching. One direction is easy to see, since two members of an antichain cannot share a chain.

#### Getting the paths back

Start at each vertex that no matched edge enters, and follow the partner of its left copy until there is none. Each vertex appears on exactly one path.

#### Why the cover formula is exact

Take any cover by k disjoint paths. A path with t vertices uses t - 1 edges, so the k paths use V - k edges altogether. Those edges give each vertex at most one successor and at most one predecessor, which is a matching of size V - k in the two-copy graph. In the other direction, take a matching of size M and keep those edges. Every vertex has at most one edge out and one edge in, and there is no cycle because the graph has none, so the edges form paths, and there are V - M of them counting lone vertices. Both directions together give the fewest paths as V minus the largest matching.

#### A worked closure

Take 1-3, 2-3, 3-4, 3-5. Without closure, the best matching uses one edge into 3 and one edge out of 3, so three paths are needed. If routes may pass over vertices, add 1-4, 1-5, 2-4, 2-5. Now 1 can continue to 4 through 3, and 2 to 5 through 3, giving a matching of size 3 (1-3, 3-4, 2-5) and only two routes. The largest set of vertices with no route between any two is 4 and 5, or 1 and 2, of size 2, exactly as Dilworth says.

#### Recovering the edge-disjoint paths

After the flow, each used edge is one whose remaining capacity is 0 and whose reverse gained 1. Walk from the start, take any used edge, mark it, and continue until the end. Repeat as many times as the flow value. A walk may pass round a loop on the way; if the statement wants simple paths, cut the loop out when a vertex repeats.

#### Taking any flow apart

The same walk works when pipes carry more than one unit. **Every flow with `m` used edges splits into at most `m` paths from start to end and round trips.** Walk along edges that still carry flow. Either you reach the end, or you meet a vertex again and have found a round trip. Take the smallest amount on this path or round trip and subtract it everywhere on it. At least one edge is now empty. So after at most `m` rounds nothing is left.

A small case: `s → a` carries 3, `a → t` carries 1, `a → b` carries 2, `b → t` carries 2. The path `s, a, t` takes 1 unit. The path `s, a, b, t` takes 2. That is the whole flow of 3.

Two things follow. Round trips add nothing to the value, so you may delete them, and there is always a largest flow without any. And a flow of value `F` always contains one path that carries at least `F/m`. This is why taking the **widest** path first needs few rounds: each round removes at least the share `1/m` of what is still missing. See [[book:ERK:354|Erickson, PDF pages 354–359]].

### Worked example: chains and their opposite

Take the divisors of 12: 1, 2, 3, 4, 6, 12, ordered by "divides". How few **chains** cover all of them? A chain is a row in which each number divides the next.

Two are enough: `1, 2, 4, 12` and `3, 6`. Could one do it? No, since 4 and 6 do not divide each other and so can never be in one chain.

A set in which no two are comparable is called an **antichain**. Its members need separate chains. So the largest antichain is a lower bound, and here `{4, 6}` has size 2. Dilworth's theorem says that the two numbers always agree.

By matching: the graph has an edge for each pair "divides". It has six vertices, and the largest matching joins `1-2, 2-4, 4-12, 3-6`. So `6 - 4 = 2` paths. ✓ Use **all** divisibility pairs here, not only the neighbouring ones, so that a chain may jump over a number that another chain has already used.

### Where the picture breaks

> [!picture] A turnstile is one direction
> The split edge runs from in to out. For an undirected map, each road still needs both directions between out and in copies.
>
> | The picture says | What to remember |
> |---|---|
> | any road can be used once | in an undirected graph, opposite uses cancel out |
> | split every vertex equally | the ends must stay unlimited |
> | covering means visiting | disjoint and overlapping covers differ |
> | paths in any graph | the matching trick needs no cycles |

### Mistakes and misconceptions

> [!watch] Limiting the two end vertices
> If the start also gets a turnstile with capacity 1, at most one path can leave it, and every answer is 0 or 1. The ends are shared by all paths on purpose. Give them an inner capacity as large as the number of vertices.

> [!watch] Joining the wrong copies
> For the road from u to v, the edge must go from `u_out` to `v_in`. If you join `u_in` to `v_in`, the path never passes the turnstile of u, and u may be used by many paths. Check with two roads into one square and two out: the answer must be 1.

> [!watch] Counting covers with shared vertices without the closure
> Take 1-3, 2-3, 3-4, 3-5. Paths that share no vertex: you need 3. If paths may share vertex 3, two are enough: 1-3-4 and 2-3-5. For the second question, first add an edge from u to every vertex it can reach, then match.

> [!watch] Using the path cover in a graph with cycles
> On the cycle 1-2-3-1 all three vertices get a successor. The matching has size 3, and the formula says `3 - 3 = 0` paths, which is impossible. The theorem needs a graph without cycles. If shared vertices are allowed, shrink strongly connected parts first.

> [!watch] Printing the size of the matching
> For 7 vertices and a matching of 4 the answer is 3. Every matched edge glues two paths together, and you start with 7 single vertices. So the number of paths is `V` minus the matching.

> [!watch] Mixing up the two theorems on chains
> Dilworth: the largest set of elements that cannot be compared equals the fewest **chains** that cover everything. The other one: the longest chain equals the fewest groups without comparable pairs. For the chain 1 < 2 < 3 the first number is 1, the second 3.

> [!watch] Entering a two-way road once
> Stored from 2 to 3 only, the road cannot be used from 3 to 2, and one path may be missing. Add both directions with capacity 1. If a flow uses both at the same time, the two units cancel, so nothing is counted twice.

### Check yourself

**1. Trace.** V = 7, matching 4. Paths?

<details class="answer">
<summary>Subtract.</summary>

3, from `7 - 4`. Each matched edge joins two paths into one.

</details>

**2. Reason.** Why does splitting limit a vertex?

<details class="answer">
<summary>Edge.</summary>

All paths through the vertex must take the single inner edge, and that edge has capacity 1.

</details>

**3. Predict.** No edges at all, V = 5.

<details class="answer">
<summary>Singletons.</summary>

5 paths. Nothing can be joined, so each vertex is a path of its own.

</details>

**4. Build.** A junction may host 3 routes.

<details class="answer">
<summary>Capacity.</summary>

Split the junction into an entrance and an exit, and give the edge between them capacity 3 instead of 1. Every route has to pass this edge.

</details>

**5. Decide.** Largest set of envelopes, none fitting another.

<details class="answer">
<summary>Dilworth.</summary>

Fewest chains that cover all envelopes, which is a path cover of the closure of "fits inside". By Dilworth it equals the largest set you look for.

</details>

**6. Debug.** Answers are doubled on undirected input.

<details class="answer">
<summary>Edges.</summary>

A road was probably added twice as two separate roads. One undirected road is a pair of opposite edges with capacity 1, and not two such pairs.

</details>

**7. Cost.** Closure of a DAG with V = 1000, E = 5000?

<details class="answer">
<summary>Search per vertex.</summary>

About 5 million steps: one search from each of 1,000 vertices, each over 5,000 edges.

</details>

### Change one thing

Ask for the fewest junctions to close. It is the same flow; the cut consists of inner edges, so give roads a large capacity and read which in copies are reachable while their out copies are not.

### Variants and extensions

- **Menger's theorem.** The largest number of separate paths equals the smallest number of edges (or inner vertices) whose removal cuts `s` from `t`.
- **Vertices with limits.** Split `v` into "in" and "out" and give the inner edge the limit as capacity.
- Path cover with path costs needs min-cost flow.

### What to practise next

- Lesson 6 explains why the matching leftovers certify the answer.
- Recover the two paths in the cover example.

### Quick recap

- Disjoint paths are unit flows.
- Split vertices to limit them.
- DAG path cover equals V minus matching.
- Dilworth: largest antichain equals fewest chains.

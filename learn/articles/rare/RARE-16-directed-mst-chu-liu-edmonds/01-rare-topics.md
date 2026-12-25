---
id: RARE-16.01
title: "Directed spanning trees: Chu–Liu/Edmonds"
level: L8
hard: true
prereqs: [ALG-04]
cues: ["minimum arborescence", "directed MST", "Chu-Liu Edmonds", "cycle contraction", "reduced cost", "unknown root", "mergeable heap", "rollback union-find"]
---

> [!story] The irrigation district
> A district has one reservoir and a handful of fields. Channels can be dug between particular places, each with a price, and water in a channel runs one way only. Every field must receive water, directly from the reservoir or through other fields.
>
> The obvious plan is for each field to choose its own cheapest incoming channel. Two neighbouring fields do exactly that and choose each other. Each is now fed by the other, the choices are as cheap as they can be, and not a drop arrives. The planner must break such rings without throwing away more money than necessary.

The object wanted here is a **minimum arborescence**: a set of directed edges in which every vertex except the root has exactly one incoming edge and every vertex can be reached from the root. It is the directed counterpart of the minimum spanning tree, and the tools for the undirected problem do not carry over. **Chu–Liu/Edmonds** solves it by taking the cheapest incoming edges, **contracting** any cycle they form, correcting the prices, and repeating.

### The picture: a ring with no water

> [!picture] A ring of fields feeding each other
> Each field made the best local choice, yet the ring as a whole still needs one channel from outside.
>
> | In the district | In the graph |
> |---|---|
> | reservoir | root |
> | field | vertex |
> | channel with a price | directed edge with a cost |
> | each field's cheapest supply | minimum incoming edge |
> | fields feeding each other | cycle of chosen edges |
> | opening the ring to outside water | replacing one cycle edge by an entering edge |
> | extra money for that | cost minus the price it replaces |

![Two fields choose each other as cheapest supplier and neither is connected to the source.](img/ring.svg)

### The idea in plain words

Every field needs exactly one supply. Pretend for a moment that each takes its cheapest and count that money as spent, because no plan can pay less for that field. If the choices reach the reservoir from everywhere, the plan is finished and cannot be beaten.

If some choices form a ring, the ring must be opened: at least one of its fields must instead be supplied from outside. Treat the whole ring as one large field. A channel entering the ring at field `x` costs, **on top of what has already been counted**, its price minus the price of the ring channel it displaces. Solve the smaller district with those adjusted prices, then unfold the ring again.

![The four stages of the method, repeated while rings remain.](img/shrink.svg)

### A tiny example by hand

Root 0, edges `0→1` and `0→2` of cost 10, edges `1→2` and `2→1` of cost 1.

> [!pause] Before the table: predict
> Which three of these four edges can never all be used, and what is the cheapest total?

> [!pause] Count the incoming edges
> A tree on three vertices has how many edges, and how many enter each non-root vertex?

<details class="answer">
<summary>Then check</summary>

Two edges, one into vertex 1 and one into vertex 2. The pair `1→2`, `2→1` is a cycle, so at most one of them is used and one vertex is supplied by the root: the total is 11.

</details>

{{trace: RARE-16/value.trace.md}}

The first round pays 2 and finds a ring. The entering edge `0→1` now costs `10 − 1 = 9`, because using it cancels the ring edge `2→1` that was already paid. The second round pays 9 and finds no ring: 11 in all.

### The precise version

Input: `n` vertices, a root `r`, edges `(u, v, w)` with non-negative integer costs. Parallel edges are allowed. Self-loops and edges into the root can never be used.

1. For every vertex other than the root find the cheapest incoming edge, of cost `in[v]`. If some vertex has none, there is no arborescence.
2. Add every `in[v]` to the answer.
3. Look at the graph made of those chosen edges. Every vertex has one predecessor, so each weakly connected piece either leads back to the root or contains exactly one cycle. If there is no cycle, stop.
4. Contract each cycle into a single vertex. Every edge `(u, v, w)` that now joins two different vertices becomes an edge with cost `w − in[v]`.
5. Repeat from step 1 on the smaller graph.

{{code: RARE-16/value.teach.cpp region=solve}}

Rules to remember:

1. The cheapest incoming edge is **subtracted from every edge entering that vertex**, not only from edges entering cycles.
2. Self-loops created by contraction are dropped.
3. The root is never given an incoming edge.
4. Unreachability can appear only after some contractions, so test it in every round.

### Why it works

**In one breath.** Every solution has exactly one edge into each vertex, so subtracting a constant from all edges into a vertex changes all solutions equally, and after that subtraction each cycle is free.

**In more detail.** Let `T` be any arborescence. It contains exactly one edge entering each non-root vertex `v`. Replacing each cost `w(u, v)` by `w(u, v) − in[v]` therefore lowers the cost of `T` by the same amount `Σ in[v]`, whatever `T` is. The optimal trees are unchanged, all reduced costs are non-negative, and every chosen edge now costs zero.

Now take a cycle `C` of zero-cost edges. We claim some optimal tree uses all edges of `C` except one. Let `T` be optimal and let `x` be a vertex of `C` whose path from the root first touches `C` at `x`. Build `T'` as follows: keep `T`'s edge into `x`, and for every other vertex of `C` replace its incoming edge by the cycle edge into it. Every vertex of `C` is reachable from `x` along the cycle. Every vertex outside `C` still has its old path, or a path whose part up to the last vertex of `C` is replaced by the route through `x`. So `T'` is an arborescence, and since each replacement swaps an edge of non-negative cost for one of zero cost, `T'` is no more expensive.

Trees that use all but one edge of `C` correspond one to one with trees of the contracted graph: the single entering edge of the contracted vertex says which cycle edge is left out. Their reduced costs are equal, because the cycle edges cost zero. So an optimum of the small graph expands to an optimum of the large one, and induction on the number of vertices finishes the proof.

**Check on the tiny example.** Reduced costs are `0→1: 9`, `0→2: 9`, `1→2: 0`, `2→1: 0`. The cycle is free, one entry of 9 is needed, and `2 + 9 = 11`.

### What it costs

Each round takes `O(n + m)` and removes at least one vertex, so there are fewer than `n` rounds and the total is `O(nm)`. Memory is `O(n + m)`, since the edge list only shrinks. Totals reach `n · max cost`, so use 64-bit integers.

| n | m | plain version | heap version |
|:---|:---|:---|:---|
| 100 | 10,000 | about 10^6 steps | not needed |
| 1,000 | 100,000 | about 10^8, borderline | about 2·10^6 |
| 200,000 | 200,000 | far too slow | about 4·10^6 |

### Example problem E1: the cheapest broadcast

> **Problem.** A head office must send a file to every branch. Some branches can forward it to others at a price. Find the cheapest total, or report that some branch cannot be reached.
>
> Limits: `n ≤ 100`, `m ≤ 10,000`, prices up to `10^9`.
>
> Example: the tiny district above, answer 11.

**Plan.** Head office is the root, a possible forward is a directed edge. The plain `O(nm)` version is about a million steps.

**Testing.** For graphs of up to seven vertices, try every way of giving each non-root vertex one incoming edge, keep those in which everything reaches the root, and compare.

**Contest version.**

{{code: RARE-16/value.contest.cpp region=snippet}}

### Example problem E2: buy it or copy it

> **Problem.** A lab has `n` machines. Machine `v` can download a dataset from outside for price `c_v`, or copy it from another machine along a cable that exists in one direction for price `w`. Every machine must end up with the data. Find the cheapest total.
>
> Limits: `n ≤ 1,000`, `m ≤ 100,000`, prices up to `10^9`.
>
> Example: two machines with download prices 10 and 10, a cable `1→2` of price 1 and a cable `2→1` of price 1. The answer is 11.

**Plan.** Add one super root standing for the outside world, with an edge of cost `c_v` to every machine. The answer is the minimum arborescence from that root. No machine can be unreachable, because each has its own download edge. With `n·m = 10^8` the heap version is the safer choice.

**Why nothing else is needed.** Any valid plan gives each machine exactly one source, outside or a cable, and no machine may depend on itself through a loop. That is precisely an arborescence from the super root. Unlike the unknown-root construction, there is no large constant: buying several downloads is allowed and is often optimal.

**Testing.** Generate up to six machines and enumerate, for every machine, which single source it uses. Reject the choices in which some chain of sources never reaches outside.

### Recovering the chosen edges

Many tasks ask which channels to dig. Contraction hides them, so each edge of the small graph must remember which edge of the larger graph it came from. The recursive form is the clearest:

1. Choose the cheapest incoming edge of every vertex. If there is no cycle, those are the answer.
2. Otherwise build the contracted edge list, keeping beside each new edge the index of the original.
3. Solve recursively and translate the returned indices back.
4. Each returned edge that ends inside a cycle breaks that cycle at its head. For every other vertex of each cycle, add the cycle edge into it.

{{trace: RARE-16/recover.trace.md}}

{{code: RARE-16/recover.teach.cpp region=solve}}

Step 4 is where hand-written solutions usually go wrong. The vertex that receives the outside edge must **not** also keep its cycle edge, or it would have two predecessors and some other vertex of the ring would have none.

### Making it fast: heaps that can be merged

The plain version looks at every edge in every round. The faster version keeps, for each contracted vertex, a heap of its incoming edges, and grows one path at a time:

1. Start at any unprocessed vertex. Pop its cheapest incoming edge that comes from outside itself.
2. Subtract that cost from everything left in its heap. A lazy tag on the heap root does this in constant time.
3. Step to the tail of the edge. If the tail belongs to the root or to a finished path, the current path is done.
4. If the tail is already on the current path, a cycle has closed: merge the heaps of its vertices, union their labels, and continue from the merged vertex.

{{trace: RARE-16/fast.trace.md}}

Two data structures make this work. A **skew heap** can be merged in amortised `O(log m)` and accepts a lazy addition. A **union-find with rollback** records which vertices were merged, so that the contractions can be undone in reverse order while the chosen edges are unfolded. Path compression would destroy the history, so only union by size is used.

{{code: RARE-16/fast.teach.cpp region=solve}}

Every edge is popped at most once and every cycle contraction merges heaps and labels, giving `O(m log n)` overall. During the expansion each recorded cycle is visited once: the union-find is rolled back to the moment before that cycle was merged, the edge entering the merged vertex is noted, the cycle edges are restored, and the noted edge then overrides the one cycle edge that shares its head.

> [!picture] Why the lazy tag is safe
> Imagine a price list pinned above a stall with "everything 3 cheaper" written on a note. You do not rewrite each line; you apply the note to a line only when you look at it, and pass the note down to the lines below.
>
> The order between lines on one list never changes, because all drop by the same amount. That is why the heap property survives.

### When the root is not given

Sometimes any vertex may be the source. Add a new **super root** with an edge to every vertex, each of cost `B`, where `B` is larger than the sum of all real costs. An optimal tree then uses as few super edges as possible, because one super edge costs more than any saving from real edges. If it uses exactly one, the head of that edge is the best real root and the answer is the total minus `B`. If it needs two or more, no single vertex reaches everything.

The same construction with different prices models **paying to open a source**: if each branch may instead buy the file for `c_v`, connect the super root to `v` with cost `c_v`. Now several super edges are allowed and the plain answer of the method is the cheapest mix of buying and forwarding.

To prefer the smallest root index among equally good ones, give super edge `i` the cost `B·1000 + i` and multiply real costs by 1000, when the limits allow, then read the root from the remainder.

### Why greedy growing fails

It is tempting to grow a tree from the root, always adding the cheapest edge that leaves the tree. That is Prim's method, and in a directed graph it is wrong. Take `0→1` of cost 5, `0→2` of cost 6 and `2→1` of cost 1. Growing takes `0→1` first, then `0→2`, for 11. The best tree is `0→2`, `2→1`, for 7. The early edge was cheapest at the moment it was taken, but a vertex reached later offered a far better way in, and a directed edge cannot be turned around.

Sorting all edges and using union-find, as Kruskal does, fails for the same reason: it ignores direction and may produce a set whose edges point the wrong way.

Two special cases are easy. On a **directed acyclic graph** the cheapest incoming edges can never form a cycle, so one pass solves it. On an **undirected** graph, where every edge exists in both directions at equal cost, the answer equals the ordinary minimum spanning tree, and Kruskal is the shorter program.

### A second example by hand

Eight edges on five vertices, root 0: `0→1` 9, `1→2` 1, `2→1` 1, `2→3` 1, `3→4` 1, `4→3` 1, `3→2` 7, `0→4` 9.

Round one. Cheapest entries: vertex 1 from 2 (1), vertex 2 from 1 (1), vertex 3 from 2 or 4 (1, say from 2, the first seen), vertex 4 from 3 (1). Paid 4. The choices give a ring `{1, 2}` and, following vertex 4 back to 3 and then to 2, no second ring, because vertex 3 chose vertex 2.

Round two. Contract `{1, 2}` into `A`. Entries into `A`: `0→1` costs `9 − 1 = 8`, `3→2` costs `7 − 1 = 6`. Entries into 3: `A` costs `1 − 1 = 0`, `4→3` costs 0. Entry into 4: `3→4` costs 0, `0→4` costs `9 − 1 = 8`. Cheapest choices are `3→A` (6), then `A→3` (0) and `3→4` (0). `A` and 3 now form a ring. Paid 6.

Round three. Contract into `B`. Entries: `0→1` costs `8 − 6 = 2`, `4→3` costs 0, `0→4` costs 8. Cheapest into `B` is from 4 (0) and into 4 from `B` (0), a new ring. Round four contracts everything but the root, with `0→1` at cost 2 and `0→4` at cost 8. Pay 2.

The total is `4 + 6 + 0 + 2 = 12`, and the tree is `0→1`, `1→2`, `2→3`, `3→4`: `9 + 1 + 1 + 1 = 12`. Notice that rings can nest, and that a later round may pay nothing at all.

### Implementing it without surprises

**Number the pieces carefully.** After finding the cycles, give each cycle one new label and every other vertex its own label. The new root is the label of the old root. A common slip is to relabel while still walking the predecessor chain, which mixes old and new numbers. Finish all labels first, then rebuild the edge list.

**Walk each chain once.** To find cycles, start a walk at every vertex and follow predecessors, marking each visited vertex with the number of the walk. The walk stops at the root, at a vertex already assigned to a cycle, or at a vertex with a mark. Only a mark equal to the current walk number means a new cycle. A mark from an earlier walk means the chain joins something already examined.

**Keep the costs honest.** Reduced costs never drop below zero, because each is a cost minus the smallest cost into the same head. If a negative value appears, the subtraction used the wrong vertex. An assertion on this catches most mistakes in seconds.

**Mind the memory in the heap version.** Heap nodes are created once, one per edge, and never copied. Reserve the pool before pushing, because a vector that grows moves its contents and every pointer into it becomes invalid.

**Recursion depth.** The recursive recovery goes one level per round of contraction, at most `n` levels, which is safe for a few thousand. Melding two skew heaps recurses along right spines, whose amortised length is logarithmic.

**What to print when there is no answer.** Unreachability shows up as a vertex, possibly a contracted one, with no incoming edge from outside. Return at that moment. Continuing with a sentinel cost produces a huge total that looks like an answer.

### How to test it

The brute force is short: for each non-root vertex pick one of its incoming edges, then check that following predecessors from every vertex reaches the root. With seven vertices and a couple of dozen edges this finishes instantly. Draw random edges including self-loops, parallel edges and edges into the root, since each is a classic source of errors. Half of the random cases should be forced to have a solution by adding one extra edge into every vertex, or most tests only exercise the failure path.

When the program also returns the edges, do not compare edge lists with the brute force, because several trees can share the optimal cost. Check instead that the returned set has one edge into each non-root vertex, that everything reaches the root, and that the costs add up to the optimum.

### Recognising the problem in disguise

The words to look for are **one-way** together with **each needs exactly one provider**: installing programs where one can be copied from another, sending orders down a chain of command where only some pairs may give orders, compressing a set of files by storing each either whole or as a difference from another file. In the last example each file is a vertex, storing it whole is an edge from a super root, and storing it as a difference is an edge from the file it is based on. The limits usually settle the version: a few hundred vertices with all pairs available means a dense graph, where an array-based `O(n²)` variant or the plain loop is enough.

### Where the picture breaks

> [!picture] Limits of the irrigation picture
> Water districts have capacities and engineers; the graph problem has neither.
>
> | The picture says | What to remember |
> |---|---|
> | one channel can feed many fields | out-degree is unlimited; bounding it makes the problem hard |
> | some fields are optional | that is a directed Steiner tree, which is hard |
> | two reservoirs | add a super root |
> | water can flow back through a channel | then it is an undirected spanning tree |

### Mistakes and misconceptions

> [!watch] Growing from the root like Prim.
> Three edges are enough to break it: costs 5, 6 and 1 as shown above.

> [!watch] Lowering only the edges into the ring
> Every vertex has chosen its cheapest edge, and this cost is already in the total. If the other edges into a vertex outside the ring keep their full price, it is paid again in the next round. Lower **all** edges by the cost of their head.

> [!watch] Subtracting the wrong minimum
> The edge `u → v` gets cheaper by the smallest cost that enters **`v`**. If you subtract the minimum of `u` instead, edges into the same vertex change by different amounts, and their order is no longer the original one. The total then belongs to no tree at all. Always use the head of the edge.

> [!watch] Keeping loops after merging
> The ring 1, 2 becomes one vertex. The edge `1 → 2` now leads from this vertex to itself. If it stays, it may be the cheapest one that enters, and forms a ring of length one, again and again. Drop every edge whose two ends are in the same group.

> [!watch] Letting an edge enter the root
> With `0 → 1` for 4 and `1 → 0` for 1, choosing the cheapest edge into **every** vertex also takes the second one. Root and 1 form a ring, and the total becomes 5 instead of 4. The root needs no edge into it. Leave it out.

> [!watch] Testing reachability only once at the start as a count of incoming edges.
> Every vertex may have an incoming edge and still be unreachable; the failure shows up after contraction.

> [!watch] Path compression together with undoing
> To find the edges of the tree, the merges are undone one by one. If `find` has shortened ways in between, vertices point to groups that no longer exist after undoing, and wrong edges are chosen. Use union by size without compression.

> [!watch] A price for the extra root that is too small
> To allow any start, you add a root with edges of cost `M`. With a small `M` the cheapest result uses two of them: two separate trees. `M` must be larger than the sum of all costs. Afterwards, check that exactly one was used.

### Check yourself

**1. Predict.** Root 0, edges 0→1 cost 4 and 1→0 cost 1. What is the answer?

<details class="answer">
<summary>Root edges</summary>

4. Nothing may enter the root, so the edge of cost 1 is never used.

</details>

**2. True or false.** The cheapest incoming edges always form a forest.

<details class="answer">
<summary>Think of two vertices</summary>

False. They can form rings, for example `1 → 2` and `2 → 1`. That is why rings are merged.

</details>

**3. Find the bug.** A contracted edge is given cost w − in[from].

<details class="answer">
<summary>Which vertex chose?</summary>

Subtract `in[to]`, the cost of the vertex that is **entered**. Whoever takes this edge gives up the cheapest one into the same vertex, which was already paid.

</details>

**4. What changes if....** every edge cost is increased by 100?

<details class="answer">
<summary>Edges per tree</summary>

Every tree has n − 1 edges, so the answer grows by 100(n − 1) and the same trees stay optimal.

</details>

**5. Compute by hand.** Edges 0→1 8, 1→2 2, 2→1 3, 0→2 4.

<details class="answer">
<summary>One ring</summary>

7: `0 → 2` for 4 and `2 → 1` for 3. The other way costs `8 + 2 = 10`.

</details>

**6. Explain it back.** Why may we assume a cycle loses exactly one edge?

<details class="answer">
<summary>Enter once</summary>

Keep the first entry into the ring and reach the rest along the free ring edges.

</details>

**7. Cost.** n = 100,000 and m = 200,000. Which version?

<details class="answer">
<summary>n times m</summary>

The version with heaps. The simple one takes `n · m = 2 · 10^10` steps in the worst case, the other about `m log n`, a few million.

</details>

**8. Design.** Edge costs may be negative. Does the method still work?

<details class="answer">
<summary>Shift</summary>

Yes for the arborescence with fixed root, since every tree has n − 1 edges and a constant can be added to all costs.

</details>

### Change one thing

Ask for the **largest** total instead. Predict first. Negate all costs, or take the maximum incoming edge and contract in the same way. The tree must still give every non-root vertex one incoming edge; if edges are optional and only cycles are forbidden, the structure is a maximum branching, obtained by adding a super root with zero-cost edges.

### Variants and extensions

- **Not everyone needs a parent.** You want the largest total weight and may leave vertices without a parent. Add a root with edges of weight 0 to all vertices. The heaviest directed tree then contains the best forest.
- **Counting** arborescences of a directed graph: a determinant of the Laplacian with the root row and column removed.
- **Lexicographically smallest tree** among optimal ones: scale costs and add edge indices where limits allow.
- **Packing** several edge-disjoint arborescences: possible for k trees exactly when every vertex set avoiding the root has at least k entering edges.
- **Degree bounds or optional vertices** turn the problem hard; with few terminals a subset DP applies.

### What to practise next

- Trace the second example without looking.
- Code the plain version from memory, then add recovery.
- Solve the three practice tasks below the frame.

### Quick recap

- One incoming edge per non-root vertex.
- Subtract the cheapest entry from all edges into a vertex.
- Contract cycles and repeat; unwind to recover edges.
- O(nm) in the plain form, O(m log n) with mergeable heaps and rollback.
- A super root handles an unknown or purchasable source.

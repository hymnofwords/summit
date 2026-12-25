---
id: RARE-20.01
title: "Tree decompositions and treewidth"
level: L8
hard: true
prereqs: [ALG-04]
cues: ["treewidth", "tree decomposition", "bags", "elimination order", "dynamic programming on bags", "series-parallel", "bounded treewidth", "separator"]
---

> [!story] The thin railway
> A rail company owns a network that looks almost like a tree. Here and there a second line closes a loop, and loops sometimes sit on top of one another, but no part of the map is a dense tangle. The company wants to pick stations for new ticket halls, earning a known amount at each, with the rule that two stations joined by a track cannot both get one.
>
> On a true tree this is a short dynamic program. On an arbitrary network it is as hard as anything in computer science. The planner notices that the network, although not a tree, can be cut into small overlapping zones that hang together like a tree, and that a decision only has to be remembered while it is inside the current zone.

A **tree decomposition** is exactly that arrangement of zones, and the **treewidth** of a graph measures how small the zones can be made. A graph of small treewidth can be processed by dynamic programming over the zones at a cost that is exponential only in their size. The topic is rare in contests, but it explains why many problems on cactuses, series-parallel networks, narrow grids and graphs with few extra edges become easy, and it gives one method that covers all of them.

### The picture: overlapping zones on a map

> [!picture] Zones that hang like a tree
> Each zone is a small set of stations. Neighbouring zones overlap, and the overlap is the only way information passes between them.
>
> | On the railway | In the graph |
> |---|---|
> | station | vertex |
> | track | edge |
> | zone | bag |
> | zones linked in a tree | decomposition tree |
> | stations in two neighbouring zones | separator |
> | size of the biggest zone minus one | width |
> | narrowest possible arrangement | treewidth |

![A ring of four stations and its chain of overlapping bags.](img/bags.svg)

### The idea in plain words

Solve the problem from the outermost zones inward. For each zone, write down every possible decision about its few stations together with the best result obtainable from everything that hangs below. When the zone is folded into its neighbour, only the decisions about shared stations matter. The private stations are settled for good: whatever is best for them, given the shared ones, is recorded and they are never looked at again.

Two things make this legal. Every track lies completely inside some zone, so no rule is ever skipped. And the zones containing one particular station form a connected piece of the tree, so a station is never forgotten and then met again with a different decision.

### A tiny example by hand

Take four stations in a ring, `A B C D`, worth 4, 5, 6 and 3. The ring is not a tree, yet it splits into bags of three.

> [!pause] Before the table: predict
> Which set of non-neighbouring stations is worth the most, and how large is it?

> [!pause] Count the zones
> If one station is removed and its two neighbours are joined, what shape remains?

<details class="answer">
<summary>Then check</summary>

A and C are worth 10, against 8 for B and D. Removing one station of a four-ring and joining its neighbours leaves a triangle.

</details>

Building the bags by removing stations one at a time gives this:

{{trace: RARE-20/order.trace.md}}

The dynamic program then walks the bags from the first to the last:

{{trace: RARE-20/table.trace.md}}

The last bag holds only `D`, and the larger of its two rows, 10, is the answer. Note how the first bag, containing `A`, was folded away immediately: its only lasting effect is that the row in which neither `B` nor `D` is chosen carries the 4 that `A` contributes.

### The precise version

A tree decomposition of a graph is a tree whose nodes are **bags**, sets of vertices, satisfying three rules.

1. Every vertex is in at least one bag.
2. For every edge, some bag holds both ends.
3. For every vertex, the bags that hold it form a connected part of the tree.

The **width** is the size of the largest bag minus one. The **treewidth** of the graph is the smallest width over all its decompositions. The subtraction of one makes trees come out at width 1: one bag per edge satisfies all three rules.

Checking a proposed decomposition is worth knowing, because it pins the definition down. The third rule has a short test in a forest: the bags holding a vertex are connected exactly when their number minus the number of links between them equals one.

{{code: RARE-20/check.hpp region=check}}

The bags are stored with a parent index, and the builder below guarantees that a parent comes after its children.

{{code: RARE-20/decomp.hpp region=types}}

### Building a decomposition from an order

![Each removal saves a bag and joins the neighbours.](img/eliminate.svg)

Choose any order of the vertices and remove them one at a time. When a vertex is removed, make a bag of the vertex and its current neighbours, then join those neighbours to each other, because whatever is decided later must still know that they met through the removed vertex. The added edges are called **fill edges**. The parent of the bag is the bag of whichever neighbour is removed first.

{{code: RARE-20/decomp.hpp region=build}}

Every order produces a valid decomposition, so the only question is how wide it is. Finding the best order is NP-hard in general. A good cheap choice is always to remove a vertex of **minimum degree**.

{{code: RARE-20/decomp.hpp region=mindegree}}

For widths up to two the choice is not a heuristic. A graph has treewidth at most 2 exactly when it can be emptied by repeatedly removing a vertex with at most two neighbours, joining the two neighbours when there are two. This gives a recogniser and a builder in one short loop.

{{code: RARE-20/decomp.hpp region=widthtwo}}

> [!picture] Fill edges are handover notes
> When a station leaves the planning table, the planner pins a note between every pair of its remaining neighbours: these two share a past. The note builds no track and forbids nothing. It only guarantees that both names will later sit on the same page.
>
> | With the notes | In the graph |
> |---|---|
> | station leaving the table | eliminated vertex |
> | note between two neighbours | fill edge |
> | names on one page | vertices in one bag |
> | a note forbids nothing | rules use real edges only |

### Why it works

**The three rules are kept.** A vertex gets its own bag when removed, so rule 1 holds. An edge, original or filled, is present when its first end is removed, and both ends are then in that bag, so rule 2 holds. For rule 3, follow a vertex `x` that appears in the bag of `v`. At that moment `x` is a neighbour of `v`, and the filling joins `x` to the neighbour `u` removed next among them, so `x` also appears in the bag of `u`, the parent. Walking up the parents reaches the bag of `x` itself, so all bags holding `x` hang below it in one connected piece.

**The separator property.** Cut any link of the decomposition tree. The vertices in both end bags separate what lies on one side from what lies on the other: no edge joins a vertex found only on the left to one found only on the right, because by rule 2 they would share a bag, and by rule 3 a vertex with bags on both sides would be in the end bags. This is the whole reason the dynamic program is correct. Once the decision on the separator is fixed, the two sides cannot influence each other, so the best result of the child side can be computed on its own.

**The narrowness of width two.** Eliminating a vertex of degree at most two never increases any other degree: each neighbour loses the removed vertex and gains at most one edge. So the set of removable vertices only grows, and the order of removal cannot block progress.

### The dynamic program

Start with one table per bag. Row `mask` says which bag vertices are chosen, and its value is their total weight, or impossible when two chosen ones are joined by a real edge.

{{code: RARE-20/table.hpp region=start}}

The simple way to fold a child into its parent is to compare every parent row with every child row, keep the pairs that agree on the shared vertices, and remove the weight counted twice.

{{code: RARE-20/slow.hpp region=solve}}

This is correct and costs the product of the two table sizes. The improvement is to notice that the child rows matter only through what they say about the shared vertices. Sort them once into piles by that key, keeping the best private contribution in each pile, then let each parent row read its pile.

{{code: RARE-20/fast.hpp region=solve}}

Both versions print the same numbers; the fast one is the one to keep.

### What it costs

With `n` bags and width `w`, each table has at most `2^(w+1)` rows. The fast fold costs `O(n · 2^(w+1) · w)`, plus the cost of filling the tables. The slow fold has `4^(w+1)` in place of `2^(w+1)`.

| width | rows per bag | feasible bags |
|:---:|:---:|:---:|
| 2 | 8 | millions |
| 10 | 2,048 | about a hundred thousand |
| 20 | 2,097,152 | a few dozen |

Memory can be reduced by releasing a child table as soon as it has been folded. When the states have three or more values per vertex, the base of the power changes and the usable width drops.

### Example problem E1: stations on a thin network

Given stations with weights and tracks, print the largest total of a set with no two joined, or `-1` when the network is not of treewidth at most 2. The width-two test decides which case applies and supplies the order in the same pass.

{{code: RARE-20/e1.cpp region=solve}}

The number of vertices can be large here, because every bag has at most three vertices and every table at most eight rows. The set-based graph gives a logarithmic factor per operation, which is comfortable for a hundred thousand vertices.

### Change the question, keep the walk

To count independent sets rather than find the heaviest one, replace the maximum in a pile by a sum, and the addition into the parent by a product. A forest of bags multiplies the totals of its roots.

{{code: RARE-20/count.cpp region=count}}

No weights are needed, and nothing has to be subtracted: a shared vertex is not double counted, because the private vertices of each child are summed exactly once and the shared ones are only used to index.

### Knowing the width of common shapes

| graph | treewidth |
|:---|:---:|
| no edges | 0 |
| forest with an edge | 1 |
| cycle, cactus | 2 |
| series-parallel network | 2 |
| grid with k rows and at least k columns | k |
| complete graph on n vertices | n − 1 |

A graph with `n − 1 + k` edges that is connected has treewidth at most `k + 1`, which explains the familiar trick of trying all choices for the endpoints of the few extra edges on a spanning tree. A narrow grid processed column by column, as in broken-profile dynamic programming, is a decomposition into a long path of bags.

A clique must lie entirely inside one bag of any decomposition, so the largest clique size minus one is a lower bound on the treewidth. Removing edges or vertices, and contracting edges, never increases it.

### Exact width for tiny graphs

For graphs of up to about sixteen vertices the exact value can be found by dynamic programming over the set of vertices already removed. After removing a set `S`, the neighbours of a further vertex `v` are the vertices outside `S` that `v` reaches by paths running inside `S`, so the cost of removing `v` depends on the set and not on the order within it. The cost is about `2^n · n · (n + m)`. It is used in the tests of this lesson as an independent judge of the two builders.

### Nice decompositions

Many textbook presentations convert a decomposition into a **nice** one, whose nodes are of only four kinds: a leaf, introducing one vertex, forgetting one vertex, and joining two children with identical bags. Each kind has a tiny transition, which makes proofs and harder state spaces easier to write. The conversion multiplies the number of nodes by about the width. The direct fold used above does the introducing and forgetting in one step and is shorter when states are simple.

For problems whose state includes connectivity, such as Hamiltonian cycles or Steiner trees, a row must also record how the chosen bag vertices are connected below, which is a partition of the bag. The number of states then grows like the Bell numbers, and only very small widths remain practical.

### A second example by hand

Take a triangle `A B C` with a tail `C D`. Removing `D` first makes the bag `D C` with no fill. Removing `A` makes the bag `A B C`, where `B` and `C` are already joined. Then `B` and `C` give bags that are contained in `A B C`. The width is 2, set by the triangle. With all weights equal to 1, the heaviest independent set has size 2: `D` together with `A` or `B`. The tail bag contributes `D` to the rows that do not choose `C`, and nothing to the rows that do.

### How to test it

Write the exhaustive search over all vertex subsets and compare on random graphs of up to ten vertices, mixing sparse and dense ones. Test the builders separately with the checker: every order must give a decomposition that passes all three rules and is at least as wide as the true treewidth. Damage valid decompositions on purpose, by dropping a vertex from a bag or deleting a link, and confirm that the checker names the right broken rule.

### Why the choice of order matters

Take a star with one centre and many leaves. Removing the leaves first gives bags of two and width 1, exactly as expected for a tree. Removing the centre first joins every pair of leaves, producing one bag holding the whole graph. Both results are valid decompositions, and only one is usable. The minimum degree rule picks the leaves first here. When a solution is unexpectedly slow or runs out of memory, print the width of the decomposition that it actually built before looking anywhere else.

### Following one station through the walk

Look again at station `B` in the ring. It enters the first bag as a neighbour of `A`, it is still present in the second bag, where it is removed, and it never appears afterwards. The bags holding `B` are therefore the first two, and they are linked. While `B` is present, the table must say whether it is chosen, because a later rule may depend on that: the track from `B` to `C` is checked in the second bag. Once the second bag has been folded into the third, no remaining rule mentions `B`, so the two possibilities are merged and only the better total survives, separately for each choice of `C` and `D`.

This gives a useful way to read any dynamic program on bags. A vertex is **introduced** at the lowest bags that hold it, is carried upward while some of its rules are still open, and is **forgotten** at the highest bag that holds it. The third rule of the definition says that there is exactly one highest bag, so each vertex is forgotten exactly once. That is why counting is exact: every assignment of the whole graph corresponds to one path of rows through the tables, neither lost nor repeated.

It also explains where an output reconstruction comes from. To recover the chosen set and not only its value, keep for every pile the child row that won. After the root row has been selected, walk the tree downward, look up the pile for the shared part of the parent row, and read the winning child row. The extra memory is one integer per pile.

### Recognising it in a problem

Statements rarely say treewidth. Look for a cactus, a series-parallel or ring-like network, a graph with only a few more edges than vertices, a grid with very few rows, or a note that every block is small. Sometimes the decomposition is handed to you as part of the input, and then the whole task is the dynamic program. When the graph is special and the width is small, this one method replaces several shape-specific tricks.

### Where the picture breaks

> [!picture] Limits of the zone picture
> Zones on a real map are areas, and nearby stations share a zone. Bags have no geometry: two vertices far apart in the drawing may share a bag only because of a fill edge, and two neighbours in the drawing may sit in bags that are otherwise unrelated.

The picture also suggests that any sparse network can be cut into small zones. It cannot: there are graphs in which every vertex has three neighbours and yet the treewidth grows in proportion to the number of vertices. Few edges per vertex do not imply small width. And a decomposition shows nothing about the direction of edges, which the dynamic program must still respect in its own state.

### Mistakes and misconceptions

> [!watch] Counting a shared vertex twice.
> When a child table is added to a parent table, the weight of every chosen shared vertex is in both. Subtract it from the child side once. The smallest failing input is a single edge with two bags that share a vertex.

> [!watch] Checking only the edges inside some other bag.
> A choice must be rejected when two chosen vertices are joined by a real edge. Every real edge lies in some bag, so checking inside each bag is enough, but it must use the original graph, not the filled one. A fill edge is not a constraint.

> [!watch] Forgetting the third rule.
> A structure where each edge is covered but the bags holding one vertex are scattered passes a lazy checker and gives wrong answers, because two separate parts of the tree may decide the same vertex differently.

> [!watch] Treating width as bag size.
> Width is the largest bag size minus one, so a tree has width 1, not 2. Off by one here changes which limits look feasible.

> [!watch] Trusting the minimum degree order as exact.
> It is a heuristic. It is exact for widths 0, 1 and 2, which the second builder relies on, and can be larger than the true width beyond that.

> [!watch] Processing bags in the wrong order.
> A parent may be finished only after all its children. With the builder here every parent has a larger index, so increasing order works; an input decomposition needs a traversal from a root.

> [!watch] Ignoring separate components.
> Two rings without a connection give two trees of bags. If you start only at bag 0, the second ring is missing from the answer. Start at the root of **each** tree. For the largest value, add the results. For the number of solutions, multiply them.

> [!watch] Exponential cost in the wrong number.
> The work is exponential in the width, not in the number of vertices. A graph with a clique of thirty vertices is hopeless however small the rest is.

### Check yourself

**1. Predict.** What is the width of the decomposition of a path on five vertices into bags of two neighbours each?

<details class="answer">
<summary>Bag size</summary>

1. Every bag holds two vertices, and the width is the largest bag size minus one.

</details>

**2. True or false.** A cycle of any length has treewidth 2.

<details class="answer">
<summary>Eliminate one at a time</summary>

True for length three or more: removing a vertex joins its two neighbours and leaves a shorter cycle, with bags of three.

</details>

**3. Find the bug.** The parent row adds the whole child row without subtracting shared weights.

<details class="answer">
<summary>Shared vertices</summary>

A shared vertex is in the row of the child and in the row of the parent, so its weight is counted twice. Subtract it once.

</details>

**4. What changes if....** we count sets instead of maximising their weight?

<details class="answer">
<summary>Operations</summary>

The maximum becomes a sum, because all choices count. The sum over children becomes a product, because their choices are independent. The loops stay.

</details>

**5. Compute by hand.** The ring of four with all weights 1: how many independent sets?

<details class="answer">
<summary>List by size</summary>

Seven: the empty set, four single vertices and the two opposite pairs.

</details>

**6. Explain it back.** Why can a child subtree be forgotten after its table is merged?

<details class="answer">
<summary>Separator</summary>

The shared vertices separate the subtree from the rest, so only the choice on them matters outside.

</details>

**7. Cost.** A decomposition of width 10 with 100,000 bags: how large are the tables?

<details class="answer">
<summary>Two to the eleven</summary>

About 2,048 entries per bag, 2·10^8 in total, so memory should be freed as children are merged.

</details>

**8. Design.** Why can the colouring task not reuse the bitmask table directly?

<details class="answer">
<summary>Three states</summary>

Each vertex has three colours, so a row is a base three number of length equal to the bag size.

</details>

### Change one thing

Ask for the **smallest vertex cover** of weight instead. Predict first. The complement of an independent set is a vertex cover, so the answer is the total weight minus the heaviest independent set, and no new code is needed. Ask instead for the smallest **dominating set** and the change is real: a row must record for each bag vertex whether it is chosen, already dominated, or still waiting, giving three states and a more careful join.

### Variants and extensions

- **Path decompositions:** the tree is a path; broken profile on grids is the usual example.
- **Branch and clique width:** other measures that stay small on some dense graphs.
- **Courcelle theorem:** every property expressible in a certain logic is decidable in linear time on bounded treewidth, with constants far too large to use directly.
- **Chordal graphs:** their maximal cliques form a decomposition, so their treewidth is the clique number minus one.
- **Exact algorithms:** for a fixed width there are linear time algorithms in theory; in contests use the structure given by the problem.

### What to practise next

Write the checker from the definition without looking, then the width-two builder, then the independent set walk. Draw the bags of a small cactus by hand. Afterwards try the three tasks in the practice pack of this article.

### Quick recap

- Three rules: cover vertices, cover edges, keep each vertex connected.
- Width is the largest bag minus one.
- Elimination orders always give valid decompositions.
- Separators make the dynamic program correct.
- Cost is exponential in the width only.

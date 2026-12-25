---
id: CPX-03.07
title: "Special structure (trees, bipartite graphs)"
level: L5
hard: false
prereqs: [CPX-03.06]
cues: ["tree DP independent set", "bipartite graph", "Konig's theorem", "maximum matching", "minimum vertex cover", "hard in general but easy on trees", "planar or interval special case"]
---

> [!story] The guards in two castles
> In one castle every corridor forms a tangle with many loops, and choosing the fewest guard posts is a long puzzle. In another, the corridors branch like a tree, and a child can do it by starting at the dead ends.
>
> Same question, different building. The shape of the building did the work.

A problem that is hard for all graphs may be easy for the graphs you are actually given. Read the statement for the words that reveal structure.

### The picture: two friendly shapes

> [!picture] A tree and a two-sided room
> A **tree** has no loops, so what happens in one branch cannot affect another except through the joint. A **two-sided graph** splits into left and right with edges only across, like workers and jobs.
>
> | Shape | Gift |
> |---|---|
> | tree | solve from the leaves upward |
> | two-sided graph | matching equals cover |
> | intervals | sort and be greedy |
> | grid of small width | DP across a narrow profile |
> | degree at most two | paths and rings, easy by hand |

![Choosing from the leaves of a tree, and a matching in a two-sided graph.](img/structure.svg)

### The idea in plain words

**On a tree,** the heaviest set of non-adjacent vertices is computed from two numbers per vertex: the best with it, and the best without it.

**On a two-sided graph,** the smallest vertex cover has the same size as the largest **matching**, a set of edges sharing no ends. That theorem is König's, and matching is found quickly.

Neither trick works in a general graph.

### A tiny example by hand

A path `1-2-3-4` with weights `5, 1, 1, 5`, processed from vertex 4 up to vertex 1.

> [!pause] Before the table: predict
> Which two vertices should be chosen?

{{trace: CPX-03/tree.trace.md}}

The answer is `10`, taking vertices 1 and 4. A greedy by weight happens to work here, but the two-number method is correct in every case.

### The precise version

**Tree.** Root anywhere. For vertex `v`: `take = weight(v) + sum of skip(child)`, `skip = sum of max(take(child), skip(child))`. Process children before parents: a breadth first order reversed does it, without recursion.

{{code: CPX-03/tree.teach.cpp region=solve}}

**Two-sided graph.** Find a maximum matching by augmenting paths: for each left vertex, look for a free right vertex, moving earlier partners along if needed.

{{code: CPX-03/bipartite.teach.cpp region=solve}}

The smallest cover has size `k`, the matching size, and the largest independent set has size `L + R - k`.

For jobs and workers with edges `a-1, a-2, b-1, c-2, c-3`:

{{trace: CPX-03/bipartite.trace.md}}

### Why it works

**In one breath.** On a tree, subtrees are independent once you know whether the parent is taken; in a two-sided graph, a matching forces a cover of the same size.

**Tree proof.** Removing `v` splits its subtree into the subtrees of its children, with no edges between them. If `v` is taken, no child may be, so each child subtree contributes its `skip`. If not, each contributes its better value. Independence within each part gives independence overall.

**Matching and cover.** Every cover needs a different vertex for each matched edge, so a cover is at least as large as any matching. König's theorem says that in a two-sided graph, when no augmenting path remains, a cover of exactly that size exists: take the left vertices **not** reachable by alternating paths from free left vertices, and the right vertices that are.

**Check on the job example.** The matching has size 3, and the left side `{a, b, c}` is a cover of size 3. ✓

### What it costs

| method | cost |
|:---|:---|
| tree DP | `O(n)` |
| augmenting paths matching | `O(V E)` |
| Hopcroft and Karp | `O(E sqrt(V))` |
| general graph independent set | exponential |

### Example problem E1: the guest list on a tree

> **Problem.** A company is a tree of bosses. Each employee has a fun value. No one may attend together with their direct boss. Print the largest total.
>
> Limits: `n ≤ 2 * 10^5`, values up to `10^9`.
>
> Example: a boss with value 10 and three reports with 1 each gives `10`.

**Testing.** The tree program was compared with trying every subset on random trees, including chains. The matching program was compared with trying every subset for both the smallest cover and the largest independent set.

**Contest versions.**

{{code: CPX-03/tree.contest.cpp region=snippet}}

{{code: CPX-03/bipartite.contest.cpp region=snippet}}

### Spotting the structure

| Statement says | Structure |
|:---|:---|
| `m = n - 1` and connected | tree |
| "two groups; pairs only across groups" | two-sided |
| "colour with two colours is possible" | two-sided |
| "segments on a line" | interval graph |
| "rows at most 8 wide" | narrow grid |
| "each station connects to at most two" | paths and cycles |

To **test** for a two-sided graph, colour it by breadth first search, alternating colours; a clash means an odd cycle.

### Worked example: interval independent set

Meetings `[1,4], [3,5], [4,7], [6,9]`. Sort by end and take each meeting that starts after the last chosen one ends: `[1,4]`, then `[4,7]` if touching is allowed, giving two. The same question on a general conflict graph would need exponential search.

### Almost a tree

A graph with `n` edges has exactly one cycle. Break one cycle edge and solve the tree twice: once forbidding one end, once forbidding the other. With a few extra edges `k`, try all `2^k` choices for their ends: exponential only in the number of extras.

### Worked example: cover and matching side by side

Left `a, b, c`, right `1, 2, 3`, edges `a1, a2, b1, c1`.

- A matching of size 2: `a2, b1`. There is no larger one, since `b` and `c` both want only 1.
- A cover of size 2: `{a, 1}` touches all four edges.

A matching of size 2 shows that every cover needs at least 2 vertices. The cover of size 2 shows that no matching is larger. Each proves the other best. In a two-sided graph both numbers are **always** equal (König's theorem).

What remains outside the cover is an independent set: `b, c, 2, 3`, with `6 - 2 = 4` vertices. So three hard problems are solved by one matching search.

In a triangle this fails: the largest matching is 1, but every cover needs 2. The odd ring is the culprit, and it is exactly what a two-sided graph does not have.

### Worked example: a long, narrow graph

A tree lets you cut at one vertex. A ladder with two rows can be cut at one **column**. Choose fields with the largest sum so that no two chosen fields touch along a side:

| | column 1 | column 2 | column 3 |
|:---|:---:|:---:|:---:|
| top | 3 | 2 | 4 |
| bottom | 1 | 5 | 4 |

Keep three numbers per column: best with nothing chosen, with the top, with the bottom.

| | nothing | top | bottom |
|:---|:---:|:---:|:---:|
| column 1 | 0 | 3 | 1 |
| column 2 | 3 | `2 + 1 = 3` | `5 + 3 = 8` |
| column 3 | 8 | `4 + 8 = 12` | `4 + 3 = 7` |

The best is 12, with `3, 5, 4` in a zigzag. For `r` rows there are at most `2^r` states per column, so ten rows and a thousand columns are easy.

The general idea is called **treewidth**: how many vertices must you remember so that the two sides know nothing of each other? For a tree it is one, for a ladder two, for an `n x n` grid about `n`. If this number is small, many hard problems become simple DPs. So look not only for "tree" in a statement but also for "long and narrow".

### Where the picture breaks

> [!picture] Where the friendly shapes end
> One extra edge can spoil a gift.
>
> | The picture says | What to remember |
> |---|---|
> | trees are easy | many cycles destroy the independence of branches |
> | two sides give matching | an odd cycle breaks the theorem |
> | weights are fine | weighted cover in two-sided graphs needs flow, not matching |
> | special means obvious | structure can be hidden in the story |

### Mistakes and misconceptions

> [!watch] Recursion on a long chain
> A tree may be a single path with 200,000 vertices. Then 200,000 calls are open at once, and the program crashes without a message. Store the order of a first visit in a list, and go through it from the back: each child is then ready before its parent.

> [!watch] Choosing the heaviest vertex first
> A star with a centre of weight 10 and four leaves of weight 3: greedy takes the 10 and must leave out all leaves. The four leaves give 12. The largest single value can block several smaller ones. Use the two numbers per vertex.

> [!watch] Using a matching for weighted vertices
> On one edge with the weights 1 and 100 the cheapest cover costs 1. The matching has size 1, which agrees by chance. With the weights 5 and 100 the cover costs 5, the matching still says 1. The theorem counts vertices. With weights use a minimum cut.

> [!watch] Using König's theorem on any graph
> A triangle has a largest matching of one edge, but every cover needs two vertices. The equality holds only for two-sided graphs. If a graph has a ring of odd length, the matching gives only a lower bound.

> [!watch] Not clearing the marks
> Each search for an improving path marks the right side as visited. If the marks stay, the next search finds everything "already tried" and gives up, and the matching is too small. Fill the array with 0 before every start on the left side.

> [!watch] Assuming that the graph is two-sided
> "Friendships in a class" can contain three people who all know each other. The matching program still runs and prints a number, but it means nothing. Colour the graph with two colours first. If that fails, the method is not allowed.

> [!watch] Passing only one number upwards
> Each vertex reports its best result to its parent, and the parent adds its own weight. But that result may contain the child itself, and then two neighbours are chosen. For the path 5, 1, 1, 5 you get 12, for example. The parent needs **two** numbers: the best with the child, and the best without it.

### Check yourself

**1. Predict.** Smallest cover of a star with 5 leaves.

<details class="answer">
<summary>Centre</summary>

1: the centre touches every edge.

</details>

**2. True or false.** Every tree is two-sided.

<details class="answer">
<summary>No odd cycles</summary>

True. Colour by the parity of the depth: each edge joins two neighbouring depths.

</details>

**3. Find the bug.** `take[p] += max(take[v], skip[v]);`

<details class="answer">
<summary>Parent taken</summary>

If the parent is taken, the child must not be. So only `skip[v]` may be added.

</details>

**4. What changes if...** you need the cover, not its size?

<details class="answer">
<summary>Alternating reach</summary>

Search from the free vertices on the left along alternating paths. The cover consists of the left vertices that were **not** reached and the right ones that were (König's rule).

</details>

**5. Compute by hand.** Largest independent set in the job example.

<details class="answer">
<summary>6 minus 3</summary>

3. The other vertices form a smallest cover, and the two sizes add up to `n`.

</details>

**6. Explain it back.** Why does a matching bound a cover from below?

<details class="answer">
<summary>Disjoint edges</summary>

The matched edges share no ends. So each of them needs a covering vertex of its own.

</details>

### Rebuilding the chosen vertices

The two numbers give the best total; to list the guests, go from the root downward in breadth first order. The root is taken if `take > skip`. A child of a taken vertex is left out; a child of a left-out vertex is taken exactly when its own `take` exceeds its `skip`. One pass, no extra tables.

In the path example the root has `take = 10` and `skip = 6`, so vertex 1 is taken. Vertex 2 is then left out. Vertex 3 has `take = 1`, `skip = 5`, so it is left out. Vertex 4, a child of a left-out vertex, has `take = 5 > 0` and is taken. Guests 1 and 4, total 10. ✓

### Weighted covers on trees

Turn the states around. `with[v]` is the price of `v` plus the sum of the cheaper state of each child; `without[v]` is the sum of `with[child]`, because every edge from an unchosen vertex must be covered from below. For a path with prices `5, 1, 5` the middle vertex alone costs 1, and the table finds it.

### Testing for two sides

Colour a start vertex 0, then each neighbour with the opposite colour, breadth first. If an edge ever joins two vertices of one colour, there is a cycle of odd length and the graph is not two-sided. Run the search from every uncoloured vertex, since the graph may have several pieces.

### Why the matching search stops

Each successful search raises the matching size by one, and the size cannot exceed the number of left vertices. Each search visits each right vertex at most once, because of the `seen` flags, so it costs at most the number of edges. A greedy first pass, matching each left vertex to any free neighbour, removes most of the searches in practice and is three lines of code.

### Intervals as a third friendly shape

Intervals on a line form graphs where two vertices are joined when the intervals overlap. Three questions that are hard in general become greedy sweeps there. The largest independent set: sort by right end and take whatever fits. The largest clique: sweep the endpoints and record the largest number of intervals open at once. The fewest colours: the same number, assigning to each new interval any colour that has been freed, kept in a queue.

For meetings `[1,4], [3,5], [4,7], [6,9]`, treating the ends as open, at time 3.5 two meetings run, at time 6.5 two run, and never three. So two rooms suffice.

### Change one thing

The graph is a tree but the question becomes the **fewest** guards so that every corridor has one. Predict the change. Swap the roles: a guarded vertex lets its children be either; an unguarded one forces all children to be guarded. Or subtract the largest independent set from `n` for unit weights.

### Variants and extensions

- **Dominating set on a tree.** Three states per vertex: chosen, covered by a child, still waiting for its parent ([[TR-05.05]]).
- **Matching in general graphs** by Edmonds' blossom method.
- **Treewidth** DP, the general idea behind tree DP.
- **Weights.** In a bipartite graph, the cheapest vertex cover with weights is a minimum cut ([[GR-13.05]]).

### What to practise next

- Run the tree method on a star.
- Draw an odd cycle and watch the theorem fail.
- Then try the practice pack.

### Quick recap

- Read the structure before judging hardness.
- Trees: two states per vertex, leaves first.
- Two-sided: cover equals matching.
- One odd cycle can end the gift.

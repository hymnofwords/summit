---
id: DS-16.05
title: "Splitting graph nodes into heavy and light by degree"
level: L6
hard: true
prereqs: [DS-16.04, DS-11.02]
cues: ["heavy and light vertices", "degree threshold", "neighbour sum queries with updates", "count triangles", "sqrt of m"]
---

> [!story] The notice boards
> A village has 100,000 houses. Each house knows its friends, and each house has a lamp. Messages arrive: "house v switches its lamp" and "how many of v's friends have their lamp on?"
>
> Walking to every friend costs as much as the number of friends. One house with 100,000 friends, asked 100,000 times, means 10^10 steps. Keeping a counter at every house fixes the questions and breaks the switching: a popular lamp must then update 100,000 counters.

Neither plan works alone, and the two bad cases are different. [[DS-11.02]] split colours into common and rare ones. Here you split **vertices** into hubs and small houses.

### The picture: hubs keep a board

> [!picture] The town hall notice board
> A house with many friends is a **hub**. Each hub has a board showing how many of its friends are lit. When a lamp switches, it walks to its hub friends and updates their boards. A small house has no board; when asked, it visits its friends.
>
> | In the village | In the program |
> |---|---|
> | a hub | a vertex with degree above the limit |
> | its board | `total[h]` |
> | telling the boards | looping over `heavy_adj[v]` |
> | a small house looking round | looping over `adj[v]` |
> | the threshold | `limit` |

**Where the picture breaks.** Boards only work because friendships do not change. If a friendship is added, houses can turn into hubs, and their boards must be built.

![A hub of degree four with a board showing two lit neighbours.](img/05.svg)

### The idea in plain words

Pick a limit `L`. A vertex with more than `L` neighbours is heavy. There are few heavy vertices. So switching a lamp only needs to tell the few heavy neighbours. Asking a light vertex only needs to visit its few neighbours. Each operation is cheap for a different reason.

### How many hubs can there be?

Every edge adds 1 to two degrees, so all degrees add to `2m`. A hub has more than `L` of that total. So there are fewer than `2m / L` hubs.

- A **toggle** costs at most the number of heavy neighbours, below `2m / L`.
- A **question** about a light vertex costs at most `L`.
- A question about a heavy vertex costs 1.

Choose `L` so that `L` and `2m / L` are equal: `L = √(2m)`. Both are about `√(2m)`.

> [!pause] Predict
> With `m = 2·10^5`, what is the largest cost of one operation?
>
> <details class="answer">
> <summary>The square root of 4·10^5</summary>
>
> About 632 steps.
>
> </details>

{{code: DS-16/lamps.hpp region=lamps}}

### A first worked example

The hub 0 is joined to 1, 2, 3 and 4, and 1 is also joined to 2. With limit 2 only vertex 0 is heavy.

{{trace: DS-16/05.trace.md}}

A toggle of lamp 1 changes one board. The question at hub 0 reads one number. The question at vertex 2 looks at its two neighbours, 0 and 1.

### Why it works

> [!why] One sentence
> Every board always equals the number of lit neighbours of its hub.

**What is being proved.** For every heavy `h`, `total[h]` is the number of neighbours `w` of `h` with `lit[w] = 1`. A light question returns the same number computed directly.

**Start.** All lamps are dark and every board shows 0.

**Each toggle.** Only lamp `v` changes. The hubs whose counts change are the heavy neighbours of `v`, and `heavy_adj[v]` lists exactly them. Each gets `+1` if `v` is now lit and `-1` if now dark.

**Questions** change nothing. So the claim holds at every moment.

**Where** `2m / L` **matters.** The cost bound needs the list `heavy_adj[v]` to be short. It is at most `deg(v)` and at most the number of hubs.

### What it costs

Building costs `O(n + m)`. Each operation costs `O(√m)`. For `q = 10^5` operations on `m = 2·10^5` edges, the worst case is about `6·10^7` simple steps. That is fine.

The same split solves many tasks where the roles are "tell others" and "ask others": sums of values instead of lamp counts, or the minimum, though a minimum needs a set per hub because removals are harder.

### A check of the worst case

Suppose 200 hubs each touch the same 1,000 small houses, so `m = 2·10^5`. A hub has degree 1,000, above the limit of about 632. A small house has degree 200, so it is light.

Toggling a small house tells the 200 hubs next to it. Toggling a hub tells nobody, since it has no heavy neighbour. A question at a hub reads one number. A question at a small house visits its 200 friends.

Without boards, a question at a hub would cost 1,000 steps. The split keeps every case within the threshold, whichever shape the graph takes.

> [!pause] Predict
> In this graph, what does a question about a small house cost?
>
> <details class="answer">
> <summary>It is light</summary>
>
> It visits its 200 friends, below the limit.
>
> </details>

### Counting triangles with the same split

> [!picture] Arrows from the quiet to the popular
> Point each friendship from the person with fewer friends to the one with more. A triangle then has one vertex whose two arrows both leave it. Count from there and every triangle is counted once.
>
> | In the friend circle | In the program |
> |---|---|
> | the quieter friend | lower degree, ties by number |
> | the arrow | `out[u]` |
> | "are you also my friend?" | `mark[w] == u` |

**Where the picture breaks.** Popularity is only a tie-breaker order. Any fixed total order finds every triangle. Degree order is what keeps it fast.

{{code: DS-16/triangles.hpp region=triangles}}

**Why each triangle is found once.** The three vertices of a triangle are ordered. The lowest has arrows to both others. The middle has an arrow to the highest. The program starts at the lowest, stamps its two friends, then walks from the middle to the highest and finds the stamp.

**Why it is fast.** Take any vertex `u` with out-degree `d`. All `d` targets have degree at least that of `u`, which is at least `d`. So their degrees add to at least `d²`, and degrees add to `2m` in total. So `d <= √(2m)`. The work is the sum over arrows of the out-degree of the target, at most `m · √(2m)`.

### A second worked example

Take the same graph. Vertices 3 and 4 have degree 1, vertices 1 and 2 degree 2, vertex 0 degree 4. The arrows are 3 to 0, 4 to 0, 1 to 2 (tie, lower number first), 1 to 0 and 2 to 0. From vertex 1 the stamps go to 2 and 0. Walking from 2 finds 0, which is stamped. That is the only triangle.

### Example problem E1: the common neighbours

> Many questions ask how many neighbours two given vertices share.

**First attempt.** Scan the shorter list and look up each in the other. Cost is the smaller degree. It is fine for light pairs and slow for two hubs.

**Split.** If either vertex is light, scan its list: at most `L` steps. If both are heavy, use bitsets: there are below `2m / L` hubs, so give each hub a bitset row of its neighbours and take `(row[u] & row[v]).count()`. The row costs `n / 64` words.

**Memory.** Rows for only the hubs cost `(2m / L) · n` bits. With `m = 2·10^5`, `n = 10^5` and `L = 632`, there are under 633 hubs, about 8 MB. This lesson does not ship code for this example; write it and test it against a direct count.

### Testing the split

A test on random graphs can miss the split entirely, because few vertices are heavy. Force both kinds: add a star centre joined to everyone, and use a threshold that is small for tiny tests. Compare each answer with a direct count of lit neighbours. The lesson's tests use the formula `√(2m)`, so dense small graphs contain both heavy and light vertices.

### Choosing the threshold

The formula `√(2m)` balances worst cases. Measure with your mix. If questions far outnumber toggles, a smaller limit makes more hubs and cheaper questions. The cost of a toggle then rises.

### A full trace of a mixed case

Suppose lamps 1 and 3 are lit, and you then ask hub 0 and house 2. The board reads 2, since lamps 1 and 3 are both neighbours. House 2 scans 0 and 1: lamp 0 is dark and lamp 1 lit, so the answer is 1. The last two rows of the table above show lamp 1 switched off again: the board drops to 1.

### Where the picture breaks

Degrees are fixed here. With edges added over time, a light vertex can pass the limit. A common repair is to rebuild all boards after every `√m` insertions. Another is to fix the limit and promote a vertex, building its board once.

For four-vertex cycles the same orientation helps, but it needs a second idea about counting paths of length two. This lesson does not cover it.

### Mistakes and misconceptions

> [!watch] Always adding on a toggle
> A lamp switched off must subtract. On a star, the three answers came out 1, 2, 2 where 1, 0, 0 is right.

> [!watch] Reading the board of a light vertex
> Light vertices have no board. On two houses the question returned 0 instead of 1.

> [!watch] Telling every neighbour
> A hub has 100,000 neighbours. If each switch of the hub updates all of them, 1,000 switches cost 10^8 steps. The answers stay right, so small tests do not show it. A vertex informs only its **heavy** neighbours; there are few of them. Light ones are asked when needed.

> [!watch] No tie-break in triangles
> When degrees are equal, both directions fail the test, so arrows follow the input order. A triangle listed as a cycle then has no vertex with two outgoing arrows, and the count is 0 instead of 1.

> [!watch] Using the limit √n
> The split balances degrees, which add to `2m`. In a dense graph `√n` makes far too many hubs.

> [!watch] Repeated edges and loops
> The edge 1–2 stands twice in the input. The triangle 1, 2, 3 is then counted twice. A loop 1–1 can even be taken for a side. Sort the edges, remove repeats, and skip loops before you start.

> [!watch] Deciding "heavy" while still reading
> After half of the edges, vertex 7 has the degree 50 and counts as light. In the end it has 5,000 neighbours, and each question about it takes 5,000 steps. Read all edges first, then compute degrees and classes.

### Check yourself

**1. Compute.** With `m = 5,000`, what limit balances the costs?

<details class="answer">
<summary>Square root of 10,000</summary>

`√(2 · 5000) = 100`: then neither side of the balance is larger.

</details>

**2. True or false.** A light vertex can have 1,000 heavy neighbours.

<details class="answer">
<summary>Degree bound</summary>

False if the limit is below 1,000, since its degree is at most the limit.

</details>

**3. Predict.** A hub has 50 lit neighbours and one switches off. What does its board show?

<details class="answer">
<summary>One less</summary>

49: a hub's board is changed by each message from a neighbour.

</details>

**4. What changes if** we need the sum of values instead of the count of lamps?

<details class="answer">
<summary>Add the change</summary>

Store a value per vertex. On update add the difference `x` to each heavy neighbour's board. Task 6 asks this.

</details>

**5. Find the bug.** A solver uses `deg > limit` when building the lists and `deg >= limit` when answering.

<details class="answer">
<summary>Two definitions</summary>

A vertex with degree equal to the limit reads a board that nobody updates.

</details>

**6. Which technique?** A static graph, many updates of vertex values and questions about neighbour totals.

<details class="answer">
<summary>Split by degree</summary>

Heavy and light vertices, with a threshold near `√(2m)`: updates inform only heavy neighbours.

</details>

**7. Explain it back.** Why can there not be too many heavy vertices?

<details class="answer">
<summary>Degrees share a budget</summary>

All degrees add to `2m`, and each heavy vertex takes more than the limit of it.

</details>

**Change one thing.** Make the graph directed: "how many vertices that point to `v` are lit?" Keep a board at vertices with a large **in**-degree and tell them from the lamp's out-neighbours.

### Book shelf for this lesson

[[book:GCP:272|GCP §15.1.2 (pp. 264–266)]] shows the same idea of two methods chosen by a threshold, on colours in a grid. It also shows measuring the best parameter. The degree split and the orientation argument are extensions checked here against direct counting.

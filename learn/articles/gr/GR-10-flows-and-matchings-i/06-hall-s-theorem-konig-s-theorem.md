---
id: GR-10.06
title: "Hall's theorem and König's theorem"
level: L6
hard: false
prereqs: [GR-10.05]
cues: ["can everyone be assigned", "smallest set of rows and columns that covers all marks", "minimum vertex cover", "largest independent set in a bipartite graph", "Hall condition", "why is it impossible", "certificate of no perfect matching"]
---

> [!story] The inspector and the guards
> A museum has rooms along corridors. A guard standing at a junction watches every corridor touching it. The director wants the fewest guards so that no corridor goes unwatched.
>
> In general this is one of the hard problems. But if the junctions split into two groups with corridors only between them, the matching program from lesson 4 already holds the answer.
>
> The largest set of pairs and the smallest set of guards are the same size.

Two theorems explain what a maximum matching tells you beyond its size. **Hall's theorem** says when every left vertex can be matched. **König's theorem** says that in a bipartite graph the largest matching equals the smallest **vertex cover**, a set of vertices touching every edge.

### The picture: a reach that stops

> [!picture] Follow the frustrated
> Start from every unmatched left vertex and walk: any unused edge to the right, then the used edge back. Where you can and cannot walk marks the guards.
>
> | In the picture | In the theorem |
> |---|---|
> | frustrated person | free left vertex |
> | places asked about | right vertices reached |
> | their holders | matched left vertices reached |
> | a group wanting too few chairs | Hall violator |
> | guards | minimum vertex cover |
> | everything else | independent set |

![A matching and a cover](img/konig.svg)

### The idea in plain words

Every matched edge needs its own cover vertex, since matched edges share no endpoint. So a cover is at least as large as any matching. König supplies a cover of exactly that size. Run the alternating search from all free left vertices. The cover is the left vertices not reached plus the right vertices reached.

Hall looks at the same search from the other side. All left vertices can be matched exactly when every set of k left vertices has at least k neighbours altogether. When the matching is not complete, the reached left vertices form a set with too few neighbours: proof that no assignment exists.

### A tiny example by hand

Edges a-x, b-x, b-y, c-y. A maximum matching is a-x with b-y, leaving c free.

> [!pause] Before the table: predict
> Starting at c, which vertices can the alternating walk reach?

> [!pause] The violator
> In that example, which set of left vertices has too few neighbours?

<details class="answer">
<summary>Then check</summary>

a, b and c together see only x and y: three people, two chairs.

</details>

{{trace: GR-10/konig.trace.md}}

It reaches everything: c, y, b, x, a. So no left vertex is unreached, and the cover is x and y.

### The precise version

After the maximum matching, search from each free left vertex. From a left vertex follow every edge to a right vertex not yet seen; from a right vertex follow only its matched edge. The complement of a vertex cover is an **independent set**, so a bipartite graph has a largest independent set of V minus the matching size.

{{code: GR-10/konig.teach.cpp region=solve}}

Rules to remember:

1. Compute a maximum matching first.
2. Search from free left vertices only.
3. Right vertices lead back only along matched edges.
4. Cover = unreached left plus reached right.
5. Independent set = all vertices not in the cover.

### Why it works

**In one breath.** The search never reaches a free right vertex, so each cover vertex is matched to a different edge, and every edge has an end in the cover.

**In more detail.** Every edge is covered: if an edge u-v had u reached and v not reached, the search would have followed it, unless it is the matched edge of u, but then u was reached through v. So each edge has u unreached or v reached.

The size is right: an unreached left vertex is matched, since free ones are starting points. A reached right vertex is matched, or there would be an augmenting path. No matched edge has both kinds of end, since reaching the right end of a matched edge reaches its left partner. So cover vertices lie on distinct matched edges, and the cover is no larger than the matching. It is also no smaller.

For Hall, let Z be the reached left set. Its neighbours are exactly the reached right vertices, each matched back into Z. The free vertices of Z have no partner there, so Z is larger than its neighbourhood.

**Check on the tiny example.** Matching size 2, cover {x, y} of size 2, and each of the four edges ends in x or y.

### What it costs

One search after the matching: O(V + E).

The search starts at the unmatched left vertices and looks at each edge at most once. The expensive part comes before it: the matching itself, `O(E√V)` with Hopcroft–Karp. One set of marks then answers both questions, the smallest vertex cover and the set that breaks Hall's condition.

### Example problem E1: fewest guards

> **Problem.** A bipartite graph has l left and r right vertices and m edges. Print the size of the smallest set of vertices touching every edge, after checking that your set really covers them all.
>
> Limits: l, r up to 100000, m up to 200000.
>
> Example: edges 1-1, 2-1, 2-2, 3-2 on three and three vertices give 2.

**Plan.** Run Hopcroft–Karp, then the alternating search, then verify each edge.

**Testing.** The brute force tries every vertex subset for up to 7 a side. 1,000 random cases and edge cases agree, and no edge is ever missed.

**Contest version.**

{{code: GR-10/konig.contest.cpp region=snippet}}

#### Rows and columns

A grid has some cells marked. Remove whole rows or columns, as few as possible, until no mark is left. Make a left vertex per row, a right vertex per column and an edge per mark. Removing a line is choosing a vertex, so the answer is the minimum vertex cover, which equals the largest number of marks with no two in a line. The same grid therefore answers two questions that look different.

#### Largest safe set

Pieces that attack only between opposite colours give a bipartite conflict graph. The most pieces that can be placed without any attack is the number of cells minus the maximum matching. Knights are the usual case: a knight always moves to the other colour.

#### Fewest edges to touch every vertex

A related quantity is the **edge cover**: the fewest edges such that every vertex lies on one. With no isolated vertex it equals V minus the matching. Take the matching and add one edge for every vertex left over. Do not confuse it with the vertex cover, where you choose vertices to touch edges.

#### Hall in proofs

Hall is mostly used to argue that an assignment exists without computing one. In a graph where every vertex on both sides has the same degree d, any k left vertices send out kd edges, which must be received by at least k right vertices since each accepts d. So a perfect matching exists, and after removing it the graph is still regular, which decomposes it into d matchings. That is how a round schedule is built for a league where every team plays the same number of games.

A useful variation: the largest matching is l minus the biggest shortfall, the maximum over sets Z of the size of Z minus the number of neighbours of Z. When Z is restricted to special shapes, such as intervals, this formula often gives a faster algorithm than matching.

#### Where it stops

On a triangle the largest matching has 1 edge and the smallest cover needs 2 vertices. König depends on having no odd cycle, and vertex cover in general graphs is NP-hard.

#### Reading the violator on a larger case

Five people, five tasks. People 1, 2 and 3 can only do tasks A and B; persons 4 and 5 can do everything. A maximum matching has four pairs: two of the first three people take A and B, and persons 4 and 5 take two others. Suppose person 3 is free. The search from 3 reaches A and B, then their holders 1 and 2, and nothing further, since neither has other options. So Z is {1, 2, 3} and its neighbours are {A, B}. The shortfall is 3 - 2 = 1, matching the one person left over. The cover is persons 4 and 5 with tasks A and B, four vertices, equal to the matching.

This is worth printing when a program answers "impossible": the group Z is something a person can check by hand in a few seconds, while the absence of a matching is not.

#### From König to Dilworth

The two theorems of lessons 5 and 6 are one fact seen twice. In the two-copy graph of a transitive order, a minimum vertex cover leaves some vertices with neither copy chosen. Those vertices cannot be comparable, or the edge between them would be uncovered, so they form an antichain. At most M vertices are touched by a cover of size M, so the antichain has at least V - M members, which is the number of chains. It cannot have more, since each chain holds at most one of its members.

### Worked example: how much is missing?

Five students want books. Three of them only want the same two books. The other two have enough choice. Hall's condition fails for the group of three: 3 students, 2 books. The shortage is 1.

So at most `5 - 1 = 4` can be served. That is true in general: the largest matching is the number of left vertices minus the **largest shortage** of any group. Hall's theorem is the special case with shortage 0. And the group can be read from the last failing search: it is the set of left vertices the walk has reached.

### Where the picture breaks

> [!picture] A guard sees only its own corridors
> The picture of guards suggests adding one more always helps. The theorem is about the minimum, and it holds only for two-group graphs.
>
> | The picture says | What to remember |
> |---|---|
> | any graph | only bipartite |
> | one cover | usually several minimum covers exist |
> | cover the vertices | a vertex cover touches edges, an edge cover touches vertices |
> | Hall needs equal sides | it asks only that the left side be matched |

### Mistakes and misconceptions

> [!watch] Starting the search from all left vertices
> Let a be joined to x and y. The matching has one edge, so the cover has one vertex: a. If you start from a although it is matched, you reach x and y, and the "cover" is {x, y} with size 2. Start only from **free** left vertices.

> [!watch] Going back along any edge
> From a right vertex you may return only to its partner. Take b joined to x, y, z, and a and d joined to z, with a-z and b-x matched. From d you reach z and then a. If you also go back from z to b, you reach x and y too, and the cover has 3 vertices instead of 2.

> [!watch] Taking the reached left vertices
> In the example, the search from c reaches a, b and c on the left and x and y on the right. The cover is x and y. With the reached left vertices you would get five vertices. The rule: left **not** reached, right reached.

> [!watch] Starting from a matching that is not maximum
> Take a joined to x and y, and an empty matching. From a you reach x and y, both free, and the construction returns two vertices. One, a, would do. Reaching a free right vertex means: the matching can still grow. Finish it first.

> [!watch] Checking Hall's condition only for single people
> Three students like the same two books. Each has two choices, each pair has two, but all three together have only two books. No complete assignment exists. The condition must hold for **every** group. Do not test all groups; compute the matching.

> [!watch] Using König on a graph with an odd cycle
> In a triangle the largest matching has one edge, but a cover needs two vertices. The equality is proved for graphs with two sides only. Check this before you trust "cover = matching"; in general graphs the cover is NP-hard.

> [!watch] Mixing up independent set and matching
> A matching is a set of **edges** without common ends. An independent set is a set of **vertices** without edges between them. For a star with five leaves the numbers are 1 and 5. With two sides, the second is `V` minus the first.

### Check yourself

**1. Trace.** V = 10, maximum matching 4. Largest independent set?

<details class="answer">
<summary>Complement.</summary>

6. The smallest cover has 4 vertices, and the other `10 - 4` form an independent set.

</details>

**2. Reason.** Why is every cover at least the matching size?

<details class="answer">
<summary>Disjoint.</summary>

Matched edges share no end. So each needs a cover vertex of its own.

</details>

**3. Predict.** Every left vertex is matched. What does the search start from?

<details class="answer">
<summary>Nothing.</summary>

From nothing, since no left vertex is free. Nothing is reached, and the cover is the complete left side.

</details>

**4. Decide.** Three students only want the same two books.

<details class="answer">
<summary>Hall.</summary>

No complete assignment exists: three people, two books. That is a group that breaks Hall's condition.

</details>

**5. Build.** Fewest lines to erase all marks.

<details class="answer">
<summary>Rows and columns.</summary>

Rows are left vertices, columns right ones, and each mark is an edge. Lines that erase all marks are a vertex cover, so the number equals the matching.

</details>

**6. Debug.** Some edge is not covered.

<details class="answer">
<summary>Direction.</summary>

Either the search follows the edges in the wrong direction, or the matching is not a maximum. The proof needs both: free edges to the right and matched ones back.

</details>

**7. Cost.** After matching?

<details class="answer">
<summary>Linear.</summary>

`O(V + E)`: one search along alternating paths. The matching before it is the expensive part.

</details>

### Change one thing

Give vertices weights and ask for the cheapest cover. The matching theorem no longer applies, but a minimum cut does: source to left with the left weights, right to sink with the right weights, and infinite capacity on the edges.

### Variants and extensions

- **With weights.** The cheapest vertex cover is a minimum cut: the weights are the capacities at the source and at the sink ([[GR-13.05]]).
- **Largest independent set.** It is the rest after removing a smallest vertex cover, so it has `n −` (matching) vertices.
- **Edge cover.** If no vertex is isolated, `n −` (matching) edges touch all vertices: the matching plus one edge for each free vertex.

### What to practise next

- Lesson 7 uses cuts for modelling.
- Find the cover for a 4 by 4 grid of marks.

### Quick recap

- Hall: every left set needs enough neighbours.
- König: matching equals vertex cover in bipartite graphs.
- Alternating search builds the cover.
- Independent set is the complement.

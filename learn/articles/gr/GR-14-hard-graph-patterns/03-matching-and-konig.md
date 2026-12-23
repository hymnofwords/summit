---
id: GR-14.03
title: "Matching and König"
level: L8
hard: false
prereqs: [GR-14.02]
cues: ["bipartite matching", "Konig theorem", "minimum vertex cover", "maximum independent set", "augmenting path"]
---

> [!story] The feuding guests
> A host invites guests from two families. Some pairs, always one from each family, have quarrelled and must not be at the party together. How many guests can come at most?
>
> In any graph, "the largest set without a conflict" is a famously hard problem. But here all conflicts run **between** two groups. This small extra piece of information makes the hard problem easy. The key is a theorem by the Hungarian mathematician Dénes König: in a bipartite graph, two quantities that look quite different are equal.

### The picture: pairs and guards

> [!picture] Each quarrel needs a guard
> Think of someone who must be absent as a guard over all their quarrels. Every quarrel needs at least one guard.
>
> | At the party | In the mathematics |
> |---|---|
> | a guest | a vertex, left or right |
> | a quarrel | an edge |
> | quarrelling pairs without a common person | a **matching** |
> | absent people who cover every quarrel | a **vertex cover** |
> | the people who come | an **independent set**, the complement of the cover |

![The largest independent set is everyone except the smallest cover](img/konig.svg)

### The idea in plain words

Take quarrels that share no person. Each of them needs its own absentee. So at least as many people must stay away as there are pairs in the largest matching. König's theorem says that **exactly** that many are enough. So the largest party has `L + R − (largest matching)` guests.

### A tiny example by hand

Two guests on each side, with quarrels 0–0, 1–0 and 1–1.

{{trace: GR-14/konig.trace.md}}

The matching 0–0, 1–1 has size 2. So 2 must stay away: for example left guest 1 and right guest 0. The other two come.

> [!pause] Predict first
> How many can come if the quarrel 0–0 did not exist?
>
> <details class="answer">
> <summary>Answer</summary>
>
> The quarrels 1–0 and 1–1 share the left guest 1. The matching has size 1, so only one person stays away: left guest 1. Three come.
>
> </details>

### The precise version

For a bipartite graph with `L` left and `R` right vertices:

- largest matching = smallest vertex cover (König),
- largest independent set = `L + R` − largest matching.

{{code: GR-14/konig.teach.cpp region=solve}}

The function is Kuhn's algorithm: for each left vertex, look for a free partner, and if none is free, ask the present partners to move. [[GR-10]] explains it.

**The cover itself.** Start at all left vertices without a partner. Walk along alternating paths: to the right along **any** edge, back to the left only along matching edges. Let `Z` be the set of vertices reached. The cover is: left vertices **not** in `Z`, right vertices **in** `Z`.

### Why it works

**At least.** The edges of a matching have no common vertices. A cover needs a different vertex for each.

**At most.** We show that the set described above is a cover of the right size.

*It covers each edge.* Suppose the edge `l–r` is not covered: then `l` is in `Z` and `r` is not. If `l–r` is not a matching edge, we could go from `l` to `r`, so `r` would be in `Z`. If it is a matching edge, then `l` has a partner and can have been reached only through this partner `r`. Again `r` is in `Z`. A contradiction.

*It is small.* Each vertex of the cover has a partner. A left vertex outside `Z` has one, because all left vertices without a partner are in `Z`. A right vertex in `Z` has one, since otherwise we would have found an augmenting path, and the matching would not be largest. And no matching edge has both ends in the cover: if `r` is in `Z`, its partner is reached too, so it is in `Z` and not in the cover. So there are at most as many cover vertices as matching edges.

**In one breath.** The alternating walk picks one guard from each matched pair, and these guards are enough.

**Check on the tiny example.** All left vertices have a partner, so `Z` is empty, and the cover is both left vertices: also a correct cover of size 2. ✓

### What it costs

Kuhn: `O(L·E)`. For 10^5 vertices, use Hopcroft–Karp with `O(E√V)`. The cover costs one more search, `O(V + E)`.

### Example problem E1: the party

> **Problem.** Given the quarrels between two families, print the size of the largest matching and of the largest party.
>
> Limits in the local tests: `L, R ≤ 6`.
>
> Example: the quarrels 0–0, 1–0, 1–1 with two guests on each side give 2 and 2.

**From first reading to a plan.** "The largest set in which no two … ". First ask: is the conflict graph bipartite? Often it is, though the statement does not say so. Look for a parity.

**Testing.** All subsets of the vertices are tested for conflicts.

{{code: GR-14/konig.contest.cpp region=snippet}}

### Finding the two sides

- **Chessboard.** Knights attack only cells of the other colour. So the largest number of knights that do not attack each other on a board with holes is (free cells) − matching.
- **Even and odd.** Numbers `a` and `b` are in conflict if `a + b` is prime. Except for the case 1 + 1 = 2, one is even and the other odd.
- **Number of prime factors.** `a` and `b` are in conflict if one is the other times a prime. The number of prime factors then differs by one: even against odd.
- **Rows and columns.** Points in a grid as **edges** between their row and their column. "The fewest lines through all points" is a vertex cover.

> [!pause] Quick check
> On a board with holes, rooks attack along rows and columns until the next hole. What are the left and right vertices, and what is an edge?
>
> <details class="answer">
> <summary>Answer</summary>
>
> Left: the horizontal strips without a hole. Right: the vertical strips. Each free cell is an edge between its two strips. A largest set of rooks is a largest matching.
>
> </details>

### Chains and antichains: Dilworth's theorem

In a directed graph without cycles, we want to cover all vertices with as few paths as possible, each vertex exactly once. At the beginning, every vertex is a path of its own: `n` paths. Each edge `u → v` that is used joins two paths. Every vertex may have at most one successor and one predecessor. So the used edges form a matching between "outgoing copies" and "incoming copies": **fewest paths = n − matching**.

If vertices may be visited several times, first add an edge for every pair with a path between them (the transitive closure).

Dilworth's theorem: this number equals the size of the largest **antichain**, the largest set in which no vertex can reach another. Example: the numbers 1 to 6 with "divides". The chains 1–2–4, 3–6 and 5 cover everything. And 4, 5, 6 is a set of three without divisors among them. So 3 is right on both sides.

### Hall's condition: why something is impossible

All left vertices can get a partner exactly when each set `X` of left vertices has at least `|X|` neighbours together. If the matching is too small, the set `Z` gives the proof: its left vertices have too few neighbours. This is the short answer to "explain why it cannot be done".

A consequence: if every vertex, left and right, has the same degree `d ≥ 1`, all vertices can be matched. Take one matching away, and all degrees are `d − 1`. So the edges of such a graph split into `d` complete matchings. That solves many problems with timetables.

### A game on a matching

Two players move a token along the edges of a graph, and no vertex may be used twice. Whoever cannot move loses. The first player wins exactly when **each** largest matching uses the start vertex. The winning strategy is to move always along the matching. The test: compute the matching with and without the start vertex. If the size differs, the first player wins. This holds in general graphs, too.

### Where the picture breaks

> [!picture] Where the party differs
> The theorem needs two families. One quarrel within a family can break it.
>
> | The picture suggests | What is true |
> |---|---|
> | the theorem holds for every guest list | in a triangle, the matching has size 1, but the cover needs 2 |
> | each guest counts the same | with weights, use a minimum cut: `s → l`, `r → t` with the weights |
> | quarrels are the only rule | "a may come only with b" is a dependency, [[GR-14.02]] |
> | the smallest cover is unique | there are often several, but all have the same size |

### Mistakes and misconceptions

> [!watch] Using it for graphs that are not bipartite
> For the triangle, `3 − 1 = 2` would be the size of the party, but only 1 guest can come. First test with two colours.

> [!watch] Taking both ends of each pair
> The matching has 3 pairs, and you report the 6 people as the cover. But 3 are enough: one from each pair. Which one it is, the search from the free vertices decides. The size of the cover equals the size of the matching.

> [!watch] Greedy matching
> Suppose the pair 1–0 is taken first. Then left guest 0 has only right guest 0, who is taken, and the result is 1 in place of 2. Without augmenting paths, the formula is wrong.

> [!watch] Beginning the alternating walk on the wrong side
> If you begin at the right vertices without a partner, the cover is "right not in `Z`, left in `Z`". Mixing both versions leaves edges uncovered.

> [!watch] Clearing the marks in the wrong place
> If `seen` is emptied before **every** recursive call, two vertices send each other round in circles, and the program does not end. If it is never emptied, later searches find nothing. Once before each new vertex on the left is right.

> [!watch] Forgetting people without a quarrel
> Of 10 guests, 4 occur in quarrels, and 2 must stay away. The answer is `10 − 2 = 8`. If you count only vertices with edges, you get `4 − 2 = 2`. Everybody who quarrels with nobody always comes.

> [!watch] Path cover without the transitive closure
> For the edges 1 → 3, 2 → 3, 3 → 4 and 3 → 5, paths without common vertices need 3. If 3 may be used twice, 2 are enough. The statement decides.

### Check yourself

**1. Compute by hand.** Three left and three right guests, and each left one has quarrelled with each right one. How many come?

<details class="answer">
<summary>Answer</summary>

The matching is 3, so `6 − 3 = 3`: one whole family.

</details>

**2. Predict.** The conflict graph is a path with 7 vertices. What is the largest set without a conflict?

<details class="answer">
<summary>Answer</summary>

The matching has 3 edges. `7 − 3 = 4`: every second vertex.

</details>

**3. True or false.** The smallest **edge** cover (edges that touch every vertex) also has size `L + R − matching`, if there are no isolated vertices.

<details class="answer">
<summary>Answer</summary>

True. Take the matching, and one more edge for each vertex without a partner. So it equals the largest independent set.

</details>

**4. Find the bug.** For knights on a board with holes, a program computes `64 − matching`.

<details class="answer">
<summary>Answer</summary>

Holes are not squares on which a knight can stand. The largest independent set is the number of **free** cells minus the matching. With 64 each hole counts as a knight.

</details>

**5. What changes if.** guests have a value and the total value should be largest?

<details class="answer">
<summary>Answer</summary>

A minimum cut: `s → l` with the value of `l`, `l → r` infinite for each quarrel, `r → t` with the value of `r`. The answer is the total value minus the cut.

</details>

**6. Compute by hand.** How many paths are needed at least to cover the vertices of the DAG with the edges 1 → 2, 1 → 3, 2 → 4, 3 → 4?

<details class="answer">
<summary>Answer</summary>

The matching: 1 → 2, 2 → 4, or 3 → 4. The largest has size 2. `4 − 2 = 2`: `1 2 4` and `3`.

</details>

**7. Explain it back.** Why must at least as many stay away as the matching has edges?

<details class="answer">
<summary>Answer</summary>

Each matching edge is a quarrel, and no two of them share a person. So each needs a different absentee.

</details>

### Change one thing

A third family arrives that has quarrels with both others. Predict what remains of the method.

In general, nothing: with three groups, the problem is as hard as in any graph. If the third family is small, say 15 people, try all `2^15` choices for them, delete their opponents, and solve the bipartite rest each time.

### Quick recap

- In bipartite graphs: matching = vertex cover, and independent set = all − matching.
- Look for a hidden parity: colours, even and odd, rows and columns.
- The cover comes from alternating walks out of the unmatched left vertices.
- Fewest paths in a DAG: `n` − matching; with the closure, equal to the largest antichain.
- Hall's condition explains why something fails.

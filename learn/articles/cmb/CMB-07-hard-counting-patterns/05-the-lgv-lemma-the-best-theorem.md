---
id: CMB-07.05
title: "The LGV lemma and the BEST theorem"
level: L8
hard: false
prereqs: [CMB-07.04]
cues: ["Lindstrom-Gessel-Viennot lemma", "non-intersecting lattice paths", "determinant of path counts", "BEST theorem", "Eulerian circuits"]
---

> [!story] Two hikers who must not meet
> Two hikers cross a town whose streets form a grid. Both walk only right or up. One starts a little higher, the other a little further to the right, and their goals lie the same way. In how many ways can they walk without ever using the same corner?
>
> Counting the routes of **one** hiker is easy. Two independent hikers: multiply. But the pairs that meet must go. They can meet once or ten times, at any corner, and sorting these cases looks hopeless.

Then somebody has a wonderful idea: when the two meet, let them **exchange their goals**.

### The picture: swap the tails

> [!picture] At the meeting point they swap plans
> From the first common corner on, each hiker follows the route of the other. A pair that meets turns into a pair with crossed goals, and back.
>
> | In the town | In the mathematics |
> |---|---|
> | routes of one hiker | `e(a, b)`, the number of paths from `a` to `b` |
> | both reach their own goal | the product `e(a1, b1)·e(a2, b2)` |
> | both reach the other's goal | the product `e(a1, b2)·e(a2, b1)` |
> | swapping the tails | a pairing of the bad cases with opposite signs |
> | the difference | a determinant |

![When two paths meet, exchange the parts after the meeting point](img/lgv.svg)

### The idea in plain words

Pairs of routes with crossed goals **must** meet, because the hikers start and end in the same order. Every such pair becomes a meeting pair with the right goals when the tails are swapped, and the other way round. So the number of meeting pairs is the number of crossed pairs. Subtract, and only the pairs that never meet are left.

### A tiny example by hand

The starts are (0, 1) and (1, 0), the goals (1, 2) and (2, 1).

{{trace: CMB-07/lgv.trace.md}}

Each hiker has one step right and one step up: 2 routes, so 4 pairs. Crossed goals: from (0, 1) to (2, 1) there is one route, straight along, and from (1, 0) to (1, 2) one, straight up. `4 − 1 = 3`.

> [!pause] Predict first
> Which one of the 4 pairs meets?
>
> <details class="answer">
> <summary>Answer</summary>
>
> The first goes right and then up, the second goes up and then right. Both pass (1, 1).
>
> </details>

### The precise version

**The lemma of Lindström, Gessel and Viennot.** Let `G` be a directed graph without cycles, with starts `a_1, …, a_k` and goals `b_1, …, b_k`. Let `M[i][j]` be the number of paths from `a_i` to `b_j`. Then

`det M = Σ of sign(π) over all families of paths without a common vertex`,

where path `i` runs from `a_i` to `b_π(i)`.

If the paths can only avoid each other when each start goes to its **own** goal, then only the sign +1 occurs, and `det M` is the number wanted. In a plane grid with starts and goals in the same order, this holds.

{{code: CMB-07/lgv.teach.cpp region=solve}}

For two paths the determinant is `M11·M22 − M12·M21`. For `k` paths, use Gaussian elimination modulo the prime ([[ALG-06.03]]).

### Why it works

**In one breath.** Swapping the tails at the first meeting point pairs all bad families with opposite signs.

**In more detail.** The determinant is a sum over all permutations `π`, with a sign, of products of path numbers. So it is a signed sum over **all** families of paths. Take a family in which some paths meet. Choose the smallest `i` whose path meets another. On this path take the first common vertex `v`, and there the smallest other index `j`. Swap the parts of the two paths after `v`. The new family uses the same edges. So `i`, `v` and `j` are chosen in the same way again, and a second swap leads back. The permutation has changed by one swap, so its sign is opposite. The two families cancel. Only the families without meetings remain.

**Why no cycles?** In a graph with cycles, a path could meet itself, and a swap could change which vertex comes first.

**Check on the tiny example.** `2·2 − 1·1 = 3`. ✓

### What it costs

`k²` path counts and a determinant in `O(k³)`. In a free grid each count is a binomial coefficient. With blocked cells, one DP over the grid per start is needed: `O(k·R·C)`. A direct DP over the positions of all hikers would need about `C^k` states.

### Example problem E1: two hikers

> **Problem.** The starts are (0, 1) and (1, 0), the goals (n, m + 1) and (n + 1, m). Count the pairs of routes without a common corner, modulo `10^9 + 7`.
>
> Limits in the local tests: `n, m ≤ 5`.
>
> Example: `1 1` gives 3; `0 0` gives 1.

**From first reading to a plan.** "Paths that do not touch" in a grid with two directions of movement. Check the condition: can crossed goals be reached without a meeting? Here not.

**Testing.** For small grids all pairs of routes are listed. Asymmetric sizes, such as `n = 1, m = 4`, find exchanged coordinates.

{{code: CMB-07/lgv.contest.cpp region=snippet}}

### Applications you may not recognise

**Paths that may touch but not cross.** Move the second hiker by one step to the right and down, with start and goal. Now touching has become "side by side", and crossing has become touching. Then count without a common corner.

**Two routes from the same start to the same goal,** which share only the ends. Let the first hiker's first step be up and the other's right. This gives two separate starts, and in the same way two separate goals. This is the standard form of the problem in contests.

**Tilings with lozenges.** A hexagon with the sides 2, 2, 2 is covered with rhombi. Follow the rhombi of two directions from one side to the opposite one: two paths that do not touch. The determinant is `C(4, 2)² − C(4, 3)·C(4, 1) = 36 − 16 = 20`. The same number counts the ways to stack cubes in the corner of a 2 × 2 × 2 box.

**Increasing tables.** Numbers in a table that grow weakly along rows and columns can be read as paths: the border between "at most `t`" and "more than `t`", one for each `t`.

> [!pause] Quick check
> Three hikers walk without meeting. How large is the matrix, and what does its entry in row 1, column 3 mean?
>
> <details class="answer">
> <summary>Answer</summary>
>
> 3 × 3. The entry is the number of routes from the first start to the third goal.
>
> </details>

### The BEST theorem: counting Euler circuits

A postman must walk through every one-way street of a town exactly once and return. [[GR-09]] shows how to find such a circuit. How many are there?

**Theorem** (de Bruijn, van Aardenne-Ehrenfest, Smith, Tutte). Let `G` be a connected directed graph in which each vertex has as many outgoing as incoming edges. Then the number of Euler circuits is

`t(r) · Π over all v of (deg(v) − 1)!`

Here `t(r)` is the number of spanning trees in which all edges point **towards** the root `r`, and `deg(v)` is the number of outgoing edges. Circuits that differ only in the starting point count as one.

**The idea of the proof.** Walk along a circuit that begins and ends at `r`. At each other vertex, mark the edge by which you leave it for the **last** time. These edges form a tree towards `r`: following "last exits", you always move forward in time and end at `r`. Conversely, choose a tree. At each vertex, choose any order for the edges that are not in the tree, and use the tree edge last. The walk can only get stuck at `r`, and it has then used everything. That gives `(deg(v) − 1)!` orders at each `v ≠ r`, and at `r` the same number when the first edge is fixed.

**Example.** Three towns with a road in each direction between each pair. Each vertex has 2 outgoing edges. The number of trees towards a root is 3. So there are `3·1·1·1 = 3` circuits.

The number of trees comes from the matrix-tree theorem ([[ALG-06.06]]): take out-degrees on the diagonal, minus the number of edges elsewhere, and delete row and column `r`.

**De Bruijn sequences.** In the graph for binary words of length `n` there are `2^(n−1)` vertices with 2 outgoing edges each. The theorem gives `2^(2^(n−1) − n)` cyclic sequences: 1, 1, 2, 16 for `n = 1` to 4.

### Where the picture breaks

> [!picture] Where the hikers differ
> The lemma always gives a signed sum. That this is a plain count must be checked.
>
> | The picture suggests | What is true |
> |---|---|
> | paths with crossed goals always meet | not in space, not on a ring, and not with bridges over streets |
> | hikers meet at the same time | time plays no part; a common corner at different times also counts |
> | common edges are forbidden | common **vertices** are; for edges only, use the graph of the edges |
> | undirected streets work as well | the BEST theorem needs directions; counting Euler circuits in undirected graphs is hard |

### Mistakes and misconceptions

> [!watch] Subtracting the pairs for each meeting point
> Two routes meet at three crossings. If you subtract "pairs that meet at P" for every P, this pair is subtracted three times, and the result can be negative. Exchanging the ends at the first meeting counts each such pair once.

> [!watch] Goals in the wrong order
> If `b1` and `b2` are exchanged, the result is the negative number, modulo `p` a huge one. In the example you would get `1 − 4 = −3`.

> [!watch] Applying it to common starts
> If both start at the same corner, two rows of the matrix are equal, and the determinant is 0. That is right: they share a corner. Separate the starts by the first step.

> [!watch] A negative remainder
> `e1·e2 − e3·e4` can be negative after the reduction. The code adds `MOD·MOD` before the last `%`. The sum stays below `2·10^18` and fits.

> [!watch] Binomials on a grid with blocked cells
> A wall stands in the way, and you still fill in `C(m + n, n)`. This counts routes through the wall. The determinant itself stays valid, but its entries must be the **real** numbers of routes: count them with a DP.

> [!watch] Keeping vertices without edges
> Vertex 6 has no street. The number of trees that reach **all** vertices is 0, and with it the whole product, although a tour exists. Remove such vertices first, and number the others anew.

> [!watch] Mixing circuits and walks
> If the **starting vertex** is fixed and the walks are lists of edges, there are `deg(r)` times as many: each circuit passes `r` that often. In the example with three towns: 6.

### Check yourself

**1. Compute by hand.** The problem E1 for `n = 2, m = 1`.

<details class="answer">
<summary>Answer</summary>

Own goals: `C(3, 1) = 3` for each, so 9. Crossed: from (0, 1) to (3, 1): 1; from (1, 0) to (2, 2): `C(3, 1) = 3`. `9 − 3 = 6`.

</details>

**2. Predict.** What is the answer for `n = 0` and any `m`?

<details class="answer">
<summary>Answer</summary>

Own goals: 1 route each. Crossed: from (0, 1) to (1, m) there are `m` routes for `m ≥ 1`, and from (1, 0) to (0, m + 1) none. So 1.

</details>

**3. True or false.** The determinant can be negative although paths exist.

<details class="answer">
<summary>Answer</summary>

True. If only odd permutations allow paths without meetings, each family counts −1.

</details>

**4. Compute by hand.** How many Euler circuits has a graph with one vertex and three loops?

<details class="answer">
<summary>Answer</summary>

`t = 1` and `(3 − 1)! = 2`. The three loops in a circle: two orders.

</details>

**5. Find the bug.** For the BEST theorem, a program multiplies the number of trees by `deg(v)!` for each vertex.

<details class="answer">
<summary>Answer</summary>

The last exit of each vertex is fixed by the tree, so only `deg(v) − 1` edges can be ordered freely. For the three towns the program prints `3·2·2·2 = 24`, and the right number is 3.

</details>

**6. What changes if.** edges have weights and the weight of a path is the product?

<details class="answer">
<summary>Answer</summary>

Nothing in the proof. `M[i][j]` becomes the sum of the weights of all paths. Swapping tails does not change the product over the whole family.

</details>

**7. Explain it back.** Why does the swap change the sign?

<details class="answer">
<summary>Answer</summary>

The two paths exchange their goals. That is one swap in the permutation, and each swap changes the sign.

</details>

### Change one thing

The two hikers may meet exactly at corners, but must not walk along the same **street**. Predict how the lemma can be used.

Make each street a vertex of a new graph, with an edge between streets that follow each other. "No common street" is then "no common vertex". But crossed goals are now possible without a common street: the paths may cross at a corner. So the determinant is a signed count, and the plain number needs another method, for example a DP.

### Quick recap

- Paths without a common vertex: the determinant of the matrix of path numbers.
- Meeting families cancel in pairs by swapping tails.
- Check that only the natural assignment allows paths without meetings.
- Euler circuits: trees towards the root times `(deg − 1)!` for each vertex.
- Both need a directed graph; for the first it must be without cycles.

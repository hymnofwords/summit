---
id: ALG-06.06
title: "The matrix-tree theorem (Kirchhoff)"
level: L7
hard: false
prereqs: [ALG-06.05]
cues: ["matrix-tree theorem", "Kirchhoff", "Laplacian", "spanning tree count", "number of networks"]
---

> [!story] The island ferries
> Some islands are connected by possible ferry lines. The government wants exactly as many lines as necessary so that everybody can get everywhere. In how many ways can the lines be chosen?
>
> For three islands in a triangle, there are three ways: leave out one line. For 50 islands and 300 lines, nobody can list the choices. And yet the number comes from a single determinant. That is one of the most surprising theorems of this library.

### The picture: a bookkeeping table for islands

> [!picture] The table of connections
> On the diagonal stands the number of lines at each island. Between two islands stands minus the number of lines that connect them.
>
> | On the map | In the matrix |
> |---|---|
> | the number of lines at the island `v` | the diagonal entry `L[v][v]` |
> | a line between `u` and `v` | −1 at `(u, v)` and `(v, u)` |
> | "every row adds up to 0" | each line counts once with plus and once with minus |
> | crossing out one island | delete one row and the same column |
> | the number of minimal networks | the determinant of the rest |

![Any vertex can be the deleted one.](img/trees.svg)

### The idea in plain words

The table with the degrees and the −1 entries is called the **Laplacian**. As all rows add up to 0, its determinant is 0. But if you cross out one row and the column with the same number, exactly the number of spanning trees remains as the determinant.

### A tiny example by hand

The triangle: each vertex has the degree 2.

{{trace: ALG-06/trees.trace.md}}

`2·2 − (−1)(−1) = 3` ✓.

> [!pause] Predict first
> And for a path with three vertices?
>
> <details class="answer">
> <summary>Answer</summary>
>
> Degrees 1, 2, 1. Cross out the last one: (1, −1), (−1, 2). The determinant is `2 − 1 = 1`. A tree has only itself as a spanning tree.
>
> </details>

### The precise version

For a graph with `n` vertices, multiple edges allowed and loops ignored:

- `L[v][v]` = the number of edges at `v`,
- `L[u][v]` = −(the number of edges between `u` and `v`).

The number of spanning trees is the determinant of `L` without row `k` and column `k`, for any `k`.

{{code: ALG-06/trees.teach.cpp region=solve}}

### Why it works

There are several proofs. This one follows the edges one by one.

Let `τ(G)` be the number of spanning trees, and let `D(G)` be the reduced determinant. Take an edge `e` between the crossed-out vertex `k` and a neighbour `v`.

**The trees.** They fall into those without `e` and those with `e`. The first are the spanning trees of `G − e` (edge deleted). The second correspond to the spanning trees of `G/e` (`k` and `v` melted together). So `τ(G) = τ(G − e) + τ(G/e)`.

**The determinant.** In the reduced matrix, `e` appears only once: as +1 in `L[v][v]`, since the row of `k` is missing. The determinant is linear in the row `v`. Split this row into "the row without `e`" and "a single 1 at the place `v`". The first part is `D(G − e)`. The second is the determinant without row and column `v`, and that is exactly the matrix of `G/e`, with the melted vertex crossed out. So `D(G) = D(G − e) + D(G/e)`.

**The end.** Both obey the same rule. If `k` has no edge left and there are further vertices, both are 0: no tree, and the rows of the remaining matrix add up to 0. For a single vertex both are 1. By induction over the number of edges and vertices, they are equal.

**In one breath.** Trees and determinants fall apart in the same way when an edge is removed or shrunk.

**Check on the tiny example.** The triangle: without `e` there is a path with 1 tree; with `e` shrunk, there are two vertices with a double edge, 2 trees. `1 + 2 = 3` ✓.

### What it costs

`O(n²)` for the table and `O(n³)` for the determinant. The number of **edges** hardly matters.

### Example problem E1: the ferry lines

> **Problem.** The number of spanning trees modulo `10^9 + 7`.
>
> Limits in the local tests: `n ≤ 6`, `m ≤ 12`.
>
> Example: one vertex; loops; double edges.

**From first reading to a plan.** "Choose edges so that everything is connected without a cycle" and "count". For `n` up to 500 a determinant is possible. If the graph has a special form (complete, grid, wheel), there may be a formula.

**Testing.** All subsets with `n − 1` edges and a disjoint-set structure.

{{code: ALG-06/trees.contest.cpp region=snippet}}

### A square with a diagonal

The vertices 0, 1, 2, 3 in a circle, with the additional line 0–2.

| | 0 | 1 | 2 | 3 |
|---|:---:|:---:|:---:|:---:|
| **0** | 3 | −1 | −1 | −1 |
| **1** | −1 | 2 | −1 | 0 |
| **2** | −1 | −1 | 3 | −1 |
| **3** | −1 | 0 | −1 | 2 |

Cross out vertex 3: the rows (3, −1, −1), (−1, 2, −1), (−1, −1, 3). The determinant: `3·(6 − 1) + 1·(−3 − 1) − 1·(1 + 2) = 15 − 4 − 3 = 8`.

Test by thinking: without the diagonal there are 4 trees (leave out one side). With the diagonal, choose one of two sides in each of the two triangles: `2·2 = 4`. Together 8 ✓.

> [!pause] Quick check
> How many spanning trees have two triangles that share only one vertex?
>
> <details class="answer">
> <summary>Answer</summary>
>
> `3·3 = 9`. Each triangle is solved on its own.
>
> </details>

### Minimum networks counted by hand

Five edges with weights: 0–1 and 1–2 and 0–2 with the weight 1, 2–3 and 0–3 with the weight 2. How many **minimum** spanning trees are there?

1. **Weight 1.** The three edges form a triangle. A minimum tree uses two of them: 3 ways, by the theorem or by looking.
2. Melt 0, 1, 2 together into one component.
3. **Weight 2.** Both edges now lead from this component to 3. A double edge between two vertices: the reduced matrix is (2), so 2 ways.
4. Together `3·2 = 6`, each with the total weight `1 + 1 + 2 = 4`.

It works because every minimum spanning tree has the same number of edges of each weight and connects the same components at each stage ([[GR-05]]). The groups are independent of each other, so their numbers are multiplied. The total cost is small: the sizes of all small matrices together are at most about `2n`.

### Known results

- **Complete graph:** `n^(n−2)` (Cayley's formula): 1, 3, 16, 125, 1296 for `n = 2 … 6`.
- **Complete bipartite graph** with `a` and `b` vertices: `a^(b−1)·b^(a−1)`. For 2 and 3: `2²·3 = 12`.
- **Joined at a single vertex:** multiply the numbers of the parts.
- **Circle of length `n`:** `n`.

### Four extensions

**Weights.** Give each edge a weight `w`, and put weights in place of 1 into the table. The determinant is then the sum over all spanning trees of the **product** of their weights. A triangle with the weights 2, 3, 5: `2·3 + 3·5 + 2·5 = 31`.

**The sum of the weights.** Use the polynomial `1 + w·x` as a weight and calculate modulo `x²`. In the product, the factor of `x` is the sum of the weights in the tree. So the determinant with pairs `(a, b)` for `a + b·x` gives the number of trees and the sum over all trees at once.

**Counting trees with `k` red edges.** Give the red edges the weight `x`. The determinant is a polynomial of degree at most `n − 1` in `x`. Compute it at `n` places and interpolate ([[ALG-05.04]]): `O(n⁴)`.

**Directed graphs.** How many trees are there in which all edges lead **to** the root `r`? Put the out-degree on the diagonal, and −1 at `(u, v)` for each edge `u → v`. Cross out the row and column of `r`. Example with the edges 1→0, 2→0, 1→2, 2→1, 0→1: for the root 0, the rest is (2, −1), (−1, 2) with the determinant 3. Now the choice of the vertex matters: for the root 1 it is 2, for the root 2 it is 1. With in-degrees, one counts the trees that lead away from the root. The number of Eulerian circuits is built on this ([[CMB-07.05]]).

**Minimum spanning trees.** Go through the weights in rising order, as Kruskal does ([[GR-05]]). For each weight, the edges with this weight connect the present components. Count the spanning trees of this small graph, multiply, and melt the components together.

### Where the picture breaks

> [!picture] Where the islands differ
> The number is exact, but it says nothing about a single network.
>
> | The picture suggests | What is true |
> |---|---|
> | the determinant lists the trees | it only counts them |
> | two lines between the same islands are the same | they count as different; read the statement |
> | an island without a line is left out | then there is no spanning tree: 0 |
> | the result can be compared | modulo `p` the numbers have no order, and 0 can also mean a multiple of `p` |

### Mistakes and misconceptions

> [!watch] Taking the complete Laplacian
> All its rows add up to 0, so they depend on each other, and the determinant is always 0. The program prints 0 for every graph. Cross out one row and the column with the same number; which one does not matter.

> [!watch] Crossing out row `i` and column `j` with `i ≠ j`
> For a triangle there are 3 spanning trees. If you cross out row 1 and column 2, the determinant is −3. The size is right, but the sign is `(−1)^(i+j)`. Modulo a prime you cannot even see the minus. Cross out the row and the column of the **same** vertex.

> [!watch] Wrong sign outside the diagonal
> With +1 in place of −1, the triangle still gives `4 − 1 = 3`, but the complete graph with 4 vertices gives (3, 1, 1), (1, 3, 1), (1, 1, 3) with the determinant 20 in place of 16.

> [!watch] Counting loops in the degree
> A loop can never belong to a tree. If it raises the diagonal, the triangle with one loop gives `3·2 − 1 = 5` or even more instead of 3. Skip edges with equal ends while reading. Parallel edges, on the other hand, do count.

> [!watch] Reading "0" as "not connected"
> A triangle has 3 spanning trees. Modulo 3 this is 0, but the graph is connected. With a large prime it happens rarely, but a hostile test can be built. The determinant says only "a multiple of the modulus". Test connectivity separately, with a disjoint-set structure.

> [!watch] Mixing up the directions
> There is one edge, 1 → 2. Towards the root 2 there is exactly one tree. With out-degrees, the remaining matrix is `[1]`, and that is right. With in-degrees it is `[0]`, "no tree". Out-degrees belong to trees **towards** the root, in-degrees to trees away from it. Test with this edge.

> [!watch] Weights added in place of multiplied
> A path has two edges with the weights 2 and 3. It has one spanning tree, and the theorem gives `2 · 3 = 6`. If you want the total **sum** of the weights of all trees, it is 5. Use the weight `1 + w·x` for each edge, and read off the coefficient of `x`.

### Check yourself

**1. Compute by hand.** A circle with 4 vertices.

<details class="answer">
<summary>Answer</summary>

The rest: (2, −1, 0), (−1, 2, −1), (0, −1, 2): `2·3 + 1·(−2) = 4` ✓.

</details>

**2. Predict.** What happens to the number if one edge is doubled?

<details class="answer">
<summary>Answer</summary>

The trees that contain it count twice: `τ(G) + τ(G/e)`.

</details>

**3. True or false.** For the complete graph with 10 vertices the number is `10^8`.

<details class="answer">
<summary>Answer</summary>

True. Cayley's formula gives `n^(n−2)`, and for `n = 10` this is `10^8`.

</details>

**4. Compute by hand.** The number of trees with the fixed edge `e` in the complete graph with `n` vertices?

<details class="answer">
<summary>Answer</summary>

Each tree has `n − 1` of `n(n − 1)/2` edges, and all are equal: `n^(n−2)·2/n = 2·n^(n−3)`. For `n = 4`: 8.

</details>

**5. Find the bug.** A program computes `1.0·det` with `double` and takes the remainder at the end.

<details class="answer">
<summary>Answer</summary>

For `n = 50`, the number can have 80 digits, but a `double` keeps about 16. Calculate modulo `p` from the start.

</details>

**6. What changes if.** forests with two trees are counted, with `s` and `t` in different trees?

<details class="answer">
<summary>Answer</summary>

Cross out **both** rows and columns `s` and `t`. That is the number for the graph in which `s` and `t` are melted together.

</details>

**7. Explain it back.** Why does the edge `e` occur only once in the reduced matrix?

<details class="answer">
<summary>Answer</summary>

An edge has four entries, two on the diagonal and two beside it. Three of them lie in the row or column of the crossed-out vertex.

</details>

### Change one thing

The graph is a grid with 3 rows and 10^9 columns. Predict the method.

A determinant of this size is impossible. But only the state of the last column matters: which of its 3 cells are already connected. That is a recursion with a fixed small matrix, and matrix powers give the result ([[ALG-01.06]]).

### Quick recap

- Laplacian: degrees on the diagonal, minus the number of edges elsewhere.
- Cross out one vertex; the determinant counts spanning trees.
- Proof: "without `e` plus with `e`" holds for both.
- With weights: the sum of the products.
- Directed: out-degrees for trees towards the root.

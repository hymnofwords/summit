---
id: GR-08.08
title: "Eulerian subgraphs"
level: L5
hard: false
prereqs: [GR-08.07]
cues: ["Eulerian subgraph", "every vertex even degree", "cycle space", "count edge subsets", "2^(m-n+c)", "choose edges to fix parity", "T-join on a tree"]
---

> [!story] The lamp switches
> Each corner of a garden has a lamp. Each path between corners has a switch that flips both lamps at its ends. Which sets of switches leave every lamp as it was? And given a target pattern, can it be reached?
>
> Both answers come from the depth-first tree.

An **Eulerian subgraph** here means a set of edges in which every vertex has even degree. It need not be connected.

### The picture: loose ends must pair up

> [!picture] Choose the arms freely, the rope follows
> Pick any set of back edges you like. Then each tree edge is forced: it must be taken exactly when the team below it has an odd number of loose ends. So every choice of back edges gives exactly one even set.
>
> | In the garden | In the graph |
> |---|---|
> | a switch you choose freely | a back edge |
> | a switch that is forced | a tree edge |
> | an odd lamp below | a team with odd parity |
> | lamps all restored | every degree even |
> | a pattern to reach | the set of odd-degree vertices |

![The chosen path of switches between vertex 1 and vertex 7.](img/08.svg)

### The idea in plain words

**Settle the leaves first.** A leaf has one tree edge. Whether to take it is decided by what the leaf still needs. Then remove the leaf and repeat. The back edges are free choices made before this process starts.

### A tiny example by hand

In the sample graph, take exactly vertices 1 and 7 to have odd degree.

> [!pause] Before the table: predict
> Which edges will be chosen?

{{trace: GR-08/even.trace.md}}

The chosen edges form a path from 1 to 7 along the tree. Every vertex in between has degree two.

### The precise version

**Counting.** With `c` components, the number of even edge sets is `2^(m - n + c)`.

**Reaching a pattern.** Let `want[v]` be the required parity of the degree of `v`. A solution exists exactly when every component has an even number of vertices with `want = 1`. One is found by walking the tree and taking the edge to a child when the child still needs odd parity, flipping the parent's need.

{{code: GR-08/even.teach.cpp region=solve}}

Rules to remember:

1. **Process children before parents.**
2. **Fail only at a root** that still needs a flip.
3. **All solutions** are one solution combined with any even set, by symmetric difference.
4. **Self-loops** add two to a degree and may be taken freely.

### Why it works

**In one breath.** Back edges can be chosen freely and the tree edges then have no choice.

**Proof of the count.** Fix any subset of back edges. Visit tree edges from the leaves upward. At vertex `v`, every edge to a child is already decided, so the parity of `v` is fixed except for the edge to its parent, which is therefore determined. At the root, the total degree over the component is even, so if every other vertex is even the root is even too. Different back-edge subsets give different sets, and every even set arises from its own back edges. So the number of even sets is `2^(back edges) = 2^(m - n + c)`.

**Why the parity condition.** Each edge changes the parity of two vertices, so the number of odd vertices in a component is always even.

**Check on the tiny example.** `m - n + c = 8 - 7 + 1 = 2`, so four even sets: nothing, the first triangle, the second, and both. ✓

### What it costs

`O(n + m)`. The count needs fast or repeated multiplication under a modulus, `O(m)`.

### Example problem E1: the lamps

> **Problem.** Print the number of even edge sets modulo `10^9 + 7`, and `YES` if some edge set gives degree parity `want[v]` at every vertex, else `NO`.
>
> Limits: `1 ≤ n, m ≤ 2 * 10^5`.
>
> Example: the sample graph with `want` on vertices 1 and 7 gives `4 YES`.

**Plan.** Count components; then test parity per component.

**Testing.** The program was compared with trying all `2^m` edge sets.

**Contest version** needs no tree: a disjoint-set structure merges components and carries the parity to the new root.

{{code: GR-08/even.contest.cpp region=snippet}}

**Existence needs no walk.** Only when the edges themselves are asked for do you need the tree.

### The cycle space

Combining two even sets by symmetric difference gives another even set. The even sets therefore form a vector space over two elements, of dimension `m - n + c`. A basis is given by the cycles of the back edges. Many problems are linear algebra in disguise on this basis.

**Worked example: XOR-largest cycle walk.** Edges carry numbers, and you want the largest XOR along a path from 1 to `n`, where edges may be reused. Any walk is one tree path XOR some cycles. So take the XOR of the tree path, build a linear basis from the XOR of each back edge's cycle, and maximise greedily over the basis.

**Worked example: is there a cycle of odd length?** Odd length is a linear function, so some even set has odd size exactly when some basis cycle does, which is the bipartiteness test on back edges.

### Relation to Euler circuits

A connected even set of edges has a closed walk using each edge once. So an Eulerian subgraph splits into cycles that share no edge. In the sample, the set made of both triangles is even but not connected: it has two circuits, not one.

### Worked example: the postman's shortest round

A postman must walk through every street at least once and return home. If all degrees are even, an Euler circuit does it, and no street is walked twice. Otherwise some streets must be walked again. The repeated ones must make every odd vertex even, and that is exactly an edge set with prescribed parities.

In the sample the degrees of `1` to `7` are `2, 2, 3, 3, 2, 3, 1`. Odd are 3, 4, 6 and 7. Every street has length 1. Pair the odd vertices so that the total distance is smallest:

| pairing | extra |
|:---|:---:|
| 3–4 and 6–7 | 1 + 1 = 2 |
| 3–6 and 4–7 | 2 + 2 = 4 |
| 3–7 and 4–6 | 3 + 1 = 4 |

So he walks `8 + 2 = 10` streets. The two extra ones are the bridges. That is no accident: a bridge must be crossed once in each direction on any round trip.

The number of odd vertices is always even, so a pairing exists in every connected graph. With up to about 16 of them, find the best pairing with a bitmask DP ([[DP-05]]). For more, a matching algorithm for general graphs is needed.

### Worked example: the largest XOR of a walk

Every edge has a number, and the value of a walk is the XOR of its edges. Edges used twice cancel. Which values are possible from 1 to 7?

Take one path and then any combination of cycles. To pick up a distant cycle you walk there, go round, and come back the same way: the way there cancels.

Let the numbers be `1-2: 1`, `2-3: 2`, `3-1: 4`, `3-4: 3`, `4-5: 2`, `5-6: 5`, `6-4: 1`, `6-7: 1`.

- Path `1-3-4-6-7`: `4 ^ 3 ^ 1 ^ 1 = 7`.
- First triangle: `1 ^ 2 ^ 4 = 7`. Second: `2 ^ 5 ^ 1 = 6`.
- Possible values: `7`, `7 ^ 7 = 0`, `7 ^ 6 = 1`, `0 ^ 6 = 6`.

So the largest is 7 and the smallest 0. With many cycles you cannot list all combinations. Put the cycle values into a linear basis and ask it for the best result. One cycle per back edge is enough, since all others are combinations of these. The value of that cycle is `d[u] ^ d[v] ^ w`, where `d` is the XOR from the root. So one walk through the graph delivers everything the basis needs.

Keep the sample's numbers as a small test.

### Where the picture breaks

> [!picture] Where the switches stop helping
> Parity is all that is tracked.
>
> | The picture says | What to remember |
> |---|---|
> | any solution will do | finding the smallest or cheapest one is a matching problem |
> | switches flip two lamps | a switch flipping one lamp breaks the parity rule |
> | the set is even | it need not be connected |
> | directions do not matter | directed versions need in equals out, a flow condition |

### Mistakes and misconceptions

> [!watch] Forgetting the number of components in the exponent
> Two separate triangles have 6 vertices and 6 edges. `2^(m - n + 1) = 2`, but you can take none, the first, the second or both: 4. The exponent is `m - n + c` with `c` components.

> [!watch] Deciding a parent before its children
> The edge above vertex 2 is chosen by the parity at 2. If a child of 2 is handled later and takes the edge to 2, that parity changes and 2 ends up wrong. Work in reverse entry order: when a vertex is settled, all its children are done.

> [!watch] Checking only the total number of odd vertices
> Two separate edges `1-2` and `3-4`, with 1 and 3 to be odd: the total is 2, an even number, but no choice works. Each component has its own handshake rule. Test the parity for each component.

> [!watch] Believing that the found set is the smallest
> In the triangle rooted at 1, make 1 and 3 odd. The tree solution takes `1-2` and `2-3`; the edge `3-1` alone would do. The method finds **a** set. For the smallest one with two odd vertices you need a shortest path, with more of them a matching.

> [!watch] Computing the power of two directly
> For `m - n + c = 100,000` the number has 30,000 digits. `1LL << 100000` is not even defined. Multiply by 2 in a loop and take the remainder each time, or use fast exponentiation.

> [!watch] Calling every even set "a cycle"
> In two separate triangles, all six edges form an even set, but not one cycle. An even set is a union of cycles that share no edge. If the statement asks for single cycles, this count is too large.

> [!watch] Not looking at the root at the end
> Each vertex passes its open parity up to its parent, and the root has no parent. With only vertex 1 to be odd, the program prints a set in which 1 is even. After the loop, check the root of each component. If its parity is wrong, the answer is "impossible".

### Check yourself

**1. Predict.** Even sets of a tree?

<details class="answer">
<summary>No back edges</summary>

One, the empty set. Any non-empty set of tree edges has a leaf, and a leaf has degree 1.

</details>

**2. True or false.** A pattern with three odd vertices in one component is reachable.

<details class="answer">
<summary>Parity</summary>

False. The degrees in a component add up to twice the number of edges, so the number of odd vertices is always even.

</details>

**3. Find the bug.** Count `2^(m - n)`.

<details class="answer">
<summary>Components</summary>

It must be `m - n + c`: the edges outside the spanning forest. A tree with 4 vertices and 3 edges already shows it: `2^(-1)` makes no sense, `2^0 = 1` is right.

</details>

**4. What changes if...** `want` is zero everywhere?

<details class="answer">
<summary>Trivial</summary>

It is always possible, because the empty set gives every vertex the degree 0. Any union of cycles is a solution too.

</details>

**5. Compute by hand.** Even sets in a graph of two vertices with three parallel edges.

<details class="answer">
<summary>3 - 2 + 1</summary>

`4`: the empty set and the three pairs. The formula agrees: `2^(3 − 2 + 1) = 4`.

</details>

**6. Explain it back.** Why are back edges free?

<details class="answer">
<summary>Tree fixes the rest</summary>

You may choose them as you like. If they change the parity at some vertices, the tree edges, chosen from the leaves upwards, repair it.

</details>

### Worked example: settling the leaves

Take the star with centre 1 and leaves 2, 3 and 4, with all four vertices wanting odd degree. Vertex 2 wants odd, so edge `1-2` is taken, and the need of vertex 1 flips from odd to even. Vertex 3 takes `1-3`, and vertex 1 flips to odd. Vertex 4 takes `1-4`, and vertex 1 flips to even. At the root nothing is left to do, so the answer is yes, using all three edges. Degrees are `3, 1, 1, 1`, all odd.

Change the pattern so that only the three leaves want odd. The same three edges are chosen, but now vertex 1 ends with an unmet need, because three flips on an even want leave it owing one. The count of wanted vertices is three, which is odd, so no solution exists.

### Recognising a parity question

1. "Each switch toggles two lamps."
2. "Every city must have an even number of repaired roads."
3. "Choose edges so that exactly these vertices have odd degree."

The third is called a T-join. Finding any T-join is what you have just done. Finding the cheapest one needs shortest paths between the wanted vertices and then a minimum matching, which is the heart of the postman problem.

### Counting patterns instead of sets

The number of reachable parity patterns in a graph is `2^(n - c)`: every pattern with an even count in each component. Each reachable pattern is produced by exactly `2^(m - n + c)` edge sets. Multiply the two and you get `2^m`, the number of all edge sets, which is a neat check on both formulas.

### Change one thing

Every vertex must have **odd** degree. Predict when it is possible. Set `want` to one everywhere: it works exactly when every component has an even number of vertices.

### Variants and extensions

- **XOR along cycles.** Any even set is a XOR of basic cycles. So "largest XOR of a walk" uses a linear basis ([[ALG-03.01]]).
- **Cheapest set with given odd vertices.** Pair them up by shortest paths. The cheapest pairing gives the answer.
- **The postman.** He repeats exactly such a set of edges ([[GR-09.06]]).
- **One walk.** If the even set is connected, one closed walk uses each edge once ([[GR-09.02]]).

### What to practise next

- Count the even sets of a square with one diagonal and list them.
- Code the construction and print the edges.
- Continue with the block-cut tree.

### Quick recap

- `2^(m - n + c)` even sets.
- A parity pattern needs an even count in each component.
- Build it bottom-up on the tree.
- Back-edge cycles form a basis.

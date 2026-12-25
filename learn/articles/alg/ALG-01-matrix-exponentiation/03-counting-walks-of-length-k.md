---
id: ALG-01.03
title: "Counting walks of length k"
level: L5
hard: false
prereqs: [ALG-01.02]
cues: ["number of paths of length k", "walks with exactly k edges", "adjacency matrix power", "k up to 10^18 on a small graph", "repeated vertices allowed", "count routes"]
---

> [!story] The delivery drone's endless tour
> A drone hops between a handful of rooftops along one-way corridors. It must make exactly `k` hops, where `k` may be astronomically large, and may revisit rooftops as often as it likes. In how many ways can it end at the depot?
>
> Listing routes is impossible. But the number of ways to reach a rooftop in `k` hops is made from the ways to reach its neighbours in `k - 1` hops.

A **walk** of length `k` is a sequence of `k` edges, each starting where the previous ended. Nodes and edges may repeat. The `k`-th power of the adjacency matrix counts walks between every pair.

### The picture: counts flowing along arrows

> [!picture] Tokens that split at every corner
> Put one token on the start. Each tick, every token copies itself along each outgoing corridor. After `k` ticks, the number of tokens on a rooftop is the number of walks.
>
> | With tokens | In the matrix |
> |---|---|
> | a corridor from `u` to `v` | `T[u][v] = 1` |
> | two corridors between the same pair | `T[u][v] = 2` |
> | tokens now | a row vector |
> | one tick | multiply by `T` |
> | `k` ticks | multiply by `T^k` |

![A directed graph on three nodes with a cycle back to the start.](img/walks.svg)

### The idea in plain words

**Sum over the last step.** A walk of `k` edges ending at `v` is a walk of `k-1` edges ending at some `u`, followed by an edge `u to v`. Adding over `u` is exactly the matrix product.

**Then use fast powers.** `T^k` needs `O(n^3 log k)` work.

### A tiny example by hand

Edges `1-2, 1-3, 2-3, 3-1`, starting at node 1.

> [!pause] Before the table: predict
> After 3 hops, how many walks end at node 1?

{{trace: ALG-01/walks.trace.md}}

After three hops there is one walk to each node. The walks of length 3 back to 1 are `1-2-3-1`, which the count of 1 confirms. The route `1-3-1` has length 2.

### The precise version

Let `T[u][v]` be the number of edges from `u` to `v`. Then `(T^k)[u][v]` is the number of walks of exactly `k` edges from `u` to `v`.

{{code: ALG-01/walks.teach.cpp region=solve}}

Rules to remember:

1. `T^0` **is the identity:** one walk from a node to itself, none elsewhere.
2. **Parallel edges add,** and self-loops count.
3. **Undirected graph:** add both directions.
4. **Answers grow fast,** so take them modulo something.

### Why it works

**In one breath.** The product sums over the middle node, which is the node where a walk is split.

**Proof by induction on** `k`**.** `T^1` counts single edges. Suppose `T^(k-1)[u][w]` counts walks of length `k-1`. A walk of length `k` from `u` to `v` splits uniquely into its first `k-1` edges, ending at some `w`, and a last edge `w to v`. So the number is `sum_w T^(k-1)[u][w] T[w][v] = T^k[u][v]`. Splitting at other places gives the same sum, which is the associativity that fast powers use: `T^(a+b) = T^a T^b`.

**Check on the tiny example.** `T^2[1][3] = 1` through node 2. ✓

### What it costs

`O(n^3 log k)`. With `n = 100` and `k = 10^18` that is about `60 * 10^6` operations. With `n = 500`, a single product is `1.25 * 10^8` and sixty are too slow.

If only walks from one start are needed and `k` is small, step a vector: `O(k m)` with `m` edges. For `k <= 10^5` and sparse graphs this is better.

### Example problem E1: the drone

> **Problem.** A directed graph with `n` nodes and `m` edges. Count walks of exactly `k` edges from `a` to `b` modulo `10^9 + 7`.
>
> Limits: `1 ≤ n ≤ 100`, `0 ≤ k ≤ 10^18`.
>
> Example: in the graph above, from 1 to 3 with `k = 2` there is `1` walk.

**Plan.** Adjacency matrix, fast power, read one entry.

**Testing.** The program was compared with stepping a vector along every edge, on graphs with parallel edges and self-loops and `k` up to 30.

**Contest version.**

{{code: ALG-01/walks.contest.cpp region=snippet}}

### Variations

**Walks of length at most** `k`**.** Add an extra node that absorbs: give each target a path into a sink with a self-loop, or use a block matrix `[[T, I], [0, I]]`, whose `k`-th power holds `I + T + ... + T^(k-1)` in its top right corner. The same block matrix sums any matrix geometric series.

**Total walks** of length `k`: add all entries of `T^k`.

**Closed walks:** the trace of `T^k`, the sum of the diagonal.

**Forbidding immediate return:** make the states the **edges** instead of the nodes, and allow edge `(u,v)` to be followed by `(v,w)` only when `w != u`.

### Worked example: a triangle

On the complete undirected triangle, the number of closed walks of length `k` from one node is `(2^k + 2 (-1)^k) / 3`: for `k = 2` it is `2`, for `k = 3` it is `2`, the two directions round. The matrix power gives the same numbers, and the formula is a good test of your code.

### Paths versus walks

A **simple path** may not repeat nodes. Matrix powers cannot express that, since the state does not remember where it has been. Counting simple paths needs bitmask DP, see [[DP-04]], and is exponential.

### Building the matrix from a description

Problems rarely say "graph". They say words such as "after a red tile comes a blue or green one", or "a knight moves on a small board", or "a machine changes mode". In each, the states are the possible situations, and the edges are the allowed changes. Write the states down first, then read every rule as a set of arrows. A `3 x 3` board for a knight has nine states, and the centre square has no outgoing arrows, which is correct and costs nothing.

### Worked example: the knight on the telephone

A chess knight stands on a telephone keypad with rows `1 2 3`, `4 5 6`, `7 8 9` and a `0` below the 8. It dials the key it stands on, jumps, dials again. How many numbers with `n` digits can it dial, starting anywhere?

The keys are nodes and the jumps are edges: from 1 to 6 and 8, from 2 to 7 and 9, from 4 to 3, 9 and 0, from 0 to 4 and 6. From 5 there is no jump at all. A number with `n` digits is a walk with `n - 1` edges. The matrix has 10 rows, and the answer is the sum of all entries of `T^(n-1)`.

By symmetry you can do it by hand. The four corners always have the same count, so do 2 and 8, and 4 and 6. Let `A`, `B`, `C`, `Z` be the number of walks that **start** at one corner, at 2, at 4 and at 0. The jumps give:

`A' = B + C`, `B' = 2A`, `C' = 2A + Z`, `Z' = 2C`.

| digits | A | B | C | Z | key 5 | total `4A + 2B + 2C + Z` |
|:---:|:---:|:---:|:---:|:---:|:---:|:---:|
| 1 | 1 | 1 | 1 | 1 | 1 | 10 with key 5 |
| 2 | 2 | 2 | 3 | 2 | 0 | 20 |
| 3 | 5 | 4 | 6 | 6 | 0 | 46 |
| 4 | 10 | 10 | 16 | 12 | 0 | 104 |

So a `10 x 10` matrix has shrunk to `4 x 4`, and the product costs 64 steps instead of 1,000. Merging is allowed when all members of a group have the same number of edges into each other group. Check it for the corners: each has one edge to `{2, 8}` and one to `{4, 6}`. ✓

### Counting triangles with a power

A closed walk of three edges in a simple undirected graph can only be a triangle. The trace of `T^3` counts them, but each triangle several times: you may start at any of its 3 corners and go round in 2 directions. So the number of triangles is `trace(T^3) / 6`.

Check on four nodes that are all joined. From each node there are `3 · 2 = 6` closed walks of three edges: choose the first neighbour, then another one, then go home. The trace is `4 · 6 = 24`, so 4 triangles. And indeed, leaving out one of the four nodes gives a triangle each time. ✓

For four edges this no longer works directly, since `a-b-a-b-a` is a closed walk but no cycle. Such false walks must be counted and subtracted.

In contests this step often appears in reverse: the statement gives a picture, and you must first notice that it is a graph at all.

### Where the picture breaks

> [!picture] Where the tokens stop copying freely
> Tokens carry no memory.
>
> | The picture says | What to remember |
> |---|---|
> | repeats are free | "no node twice" needs memory |
> | every corridor counts once per hop | weights and probabilities fit too: use them as entries |
> | the graph is small | large graphs need other methods |
> | each hop is identical | a corridor that opens at certain hours changes the matrix per step |

### Mistakes and misconceptions

> [!watch] Calling them paths
> In the example, 1-3-1-3 counts as one of the walks with three edges from 1 to 3, although it visits both nodes twice. If the statement forbids repeated nodes, matrix powers are the wrong tool, and small limits point to subsets.

> [!watch] Setting the entry to 1 for repeated edges
> Two bus lines run from 1 to 2. Then there are two different walks of length 1, and `T[1][2]` must be 2. `T[u][v] = 1` counts them as one. Use `++`, unless the statement says that equal edges count once.

> [!watch] Entering two-way roads once
> For the single road 1-2 there is one walk of length 2 from 1 to 1. With only `T[1][2]` set, the program gives 0. Raise both `T[u][v]` and `T[v][u]`.

> [!watch] Forgetting `k = 0`
> A walk without edges stays where it is. So the answer is 1 for `a = b` and 0 otherwise. If your loop always multiplies at least once, you get the walks of length 1. Starting from the identity gives the right value for free.

> [!watch] Counting without a modulus
> In a complete graph of 100 nodes each step has 99 choices. After 10 steps there are about 9·10^19 walks, more than 64 bits hold. If no modulus is given, ask whether only "is there a walk?" is wanted, and use `or` instead of `+`.

> [!watch] Mixing labels from 1 with indices from 0
> With labels 1 to 3 in a 3 by 3 matrix, `T[3][1]` writes outside. Reading `a = 1` as index 1 asks about the second node. Subtract 1 from **all** labels as you read them: edges, start and end.

> [!watch] Using `T^k` for "at most k edges"
> From 1 to 2 in the example there is a walk with 1 edge and one with 3 edges. "At most 3" needs the sum over all lengths, and `T^3` has only the last part. Add an extra node with a loop, entered from the target: whoever arrives early waits there.

### Check yourself

**1. Predict.** Walks of length 3 from node 1 to node 2 in the example.

<details class="answer">
<summary>Read the table</summary>

`1`: the walk 1-3-1-2.

</details>

**2. True or false.** `T^0` is all zeros.

<details class="answer">
<summary>Identity</summary>

False. It is the identity: with zero edges you are still at your start, in exactly one way.

</details>

**3. Find the bug.** `t[u][v] = 1; t[v][u] = 1;` for a directed graph.

<details class="answer">
<summary>Direction</summary>

The second assignment adds a road back that does not exist. In a directed graph only `t[u][v]` belongs to the edge.

</details>

**4. What changes if...** edges have probabilities?

<details class="answer">
<summary>Entries</summary>

`T^k` gives the probability of being at each node after `k` steps.

</details>

**5. Compute by hand.** Closed walks of length 4 at a node of the triangle.

<details class="answer">
<summary>Formula</summary>

`(16 + 2) / 3 = 6`: of the `2^4 = 16` walks from a node, 6 end where they began, and 5 end at each other node.

</details>

**6. Explain it back.** Why does the split at the last edge not double count?

<details class="answer">
<summary>Unique</summary>

A walk has exactly one last edge. So it falls into exactly one of the cases you add up.

</details>

### Worked example: squaring the example matrix

For edges `1-2, 1-3, 2-3, 3-1` the matrix is `[[0,1,1],[0,0,1],[1,0,0]]`. Its square is `[[1,0,1],[1,0,0],[0,1,1]]`. Read the first row: from node 1 in two hops there is one walk back to 1 and one to 3, none to 2. That agrees with row 2 of the trace table.

Multiply the square by the matrix once more and the first row is `(1, 1, 1)`, matching row 3.

### Counting with a start set and an end set

If the walk may start at any of several nodes and end at any of several others, put a 1 for each start in a row vector, multiply by `T^k`, and add the entries of the end nodes. One power serves all pairs.

### A sanity bound

The number of walks of length `k` from one node is at most `d^k`, where `d` is the largest out-degree. If your unreduced answer on a small test is larger than that, the matrix has duplicate or reversed edges.

### Change one thing

The drone may also wait on a rooftop for a hop. Predict the change. Add a self-loop at every node, that is, add `I` to `T`.

### Variants and extensions

- **Markov chains.** Put probabilities in the matrix, with row sums 1. Then `Mᵏ` gives the chance of being at each place after `k` steps ([[PRB-02.04]]).
- **Cheapest walks.** Use minimum and plus in place of plus and times. That is the next section ([[ALG-01.04]]).
- **Automata.** Count strings of length `k` without a forbidden word: the states of the word matcher are the vertices of the graph ([[STR-06.02]]).
- **Counting with a sink** for "at most `k`".

### What to practise next

- Draw a graph of four nodes and power it twice by hand.
- Verify the triangle formula in code.
- Continue with the min-plus product.

### Quick recap

- `T^k[u][v]` counts walks of length `k`.
- Fast power: `O(n^3 log k)`.
- Walks may repeat nodes.
- Add `I` to allow waiting.

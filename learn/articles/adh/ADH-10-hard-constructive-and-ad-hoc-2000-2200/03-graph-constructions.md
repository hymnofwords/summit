---
id: ADH-10.03
title: "Graph constructions"
level: L6
hard: false
prereqs: [ADH-10.02]
cues: ["construct a tree", "degree sequence", "graph construction", "Havel-Hakimi", "sum of degrees"]
---

> [!story] The telephone cables
> An office has to connect its rooms with cables so that every room can reach every other one, and without any superfluous cable. For each room, the number of cables that must end there is given. Is there such a network, and what does it look like?
>
> For the numbers 3, 2, 1, 1, 1 you find one after a little drawing. For 3, 3, 1, 1 you will not find one, no matter how long you draw. When should you stop trying?

The best constructive problems have this shape: a **condition** that is easy to test, and a **construction** that works whenever the condition holds.

### The picture: a spine with ribs

> [!picture] Connect the big ones first
> Put the rooms that need several cables in a row, and connect neighbours. Then hang the rooms with a single cable on them.
>
> | In the office | In the program |
> |---|---|
> | a room | a vertex |
> | the number of cable ends in the room | its **degree** |
> | rooms with several cables | inner vertices, the spine |
> | rooms with one cable | leaves, the ribs |
> | no superfluous cable | the network is a tree |

![Inner vertices form a chain; the leaves fill the remaining places](img/tree.svg)

### The idea in plain words

First collect conditions that **every** solution must satisfy. Then try to build a solution using only these conditions. If the construction succeeds, the conditions were also sufficient, and the problem is solved completely. If it fails, the place where it fails shows the missing condition.

### A tiny example by hand

The degrees 3, 2, 1, 1, 1 for the vertices 1 to 5:

{{trace: ADH-10/tree.trace.md}}

The inner vertices are 1 and 2. Connect them. Vertex 1 still needs 2 edges, vertex 2 needs 1. There are exactly three leaves for these three places.

> [!pause] Predict first
> For the degrees 3, 3, 1, 1: how many edges would the tree have, and does that fit?
>
> <details class="answer">
> <summary>Answer</summary>
>
> A tree with 4 vertices has 3 edges, so the degrees must add up to 6. Here they add up to 8. It is impossible.
>
> </details>

### The precise version

**Theorem.** Let `n ≥ 2`. A tree with the degrees `d_1, …, d_n` exists exactly when each `d_i ≥ 1` and the sum of all `d_i` is `2(n − 1)`.

**Necessary.** A tree has `n − 1` edges, and each edge adds 1 to two degrees. In a connected graph with at least two vertices, no vertex has degree 0.

**The construction.**

1. Split the vertices into inner ones (degree at least 2) and leaves (degree 1).
2. Connect the inner vertices to a chain.
3. Go through the inner vertices and hang leaves on each, until its degree is reached.
4. If there is no inner vertex, then `n = 2`: connect the two leaves.

{{code: ADH-10/tree.teach.cpp region=solve}}

`left[v]` is the number of edges that `v` still needs. The chain uses one place at each end vertex and two at the others.

### Why it works

**In one breath.** The chain uses the places that the inner vertices surely have, and the sum says that the leaves exactly fill the rest.

**In more detail.** Let there be `p ≥ 1` inner vertices and `q = n − p` leaves. Each inner vertex has degree at least 2, so it can take part in the chain: that needs at most 2 places. The sum of the inner degrees is `2(n − 1) − q = 2(p + q − 1) − q = 2p + q − 2`. The chain has `p − 1` edges and uses `2(p − 1) = 2p − 2` places. So exactly `q` places are free, one for each leaf. The result has `p − 1 + q = n − 1` edges and is connected. So it is a tree, and all degrees are right.

**Check on the tiny example.** `p = 2`, `q = 3`: the inner degrees add up to 5, the chain uses 2, and 3 places are left for 3 leaves. ✓

### What it costs

`O(n)` time and memory. Compare that with the number of labelled trees on `n` vertices, which is `n^(n−2)`: already 10^8 for `n = 10`.

### Example problem E1: the network

> **Problem.** Given the degrees of `n` vertices, print the edges of a tree with these degrees, or `NO` if none exists.
>
> Limits in the local tests: `n ≤ 6`.
>
> Example: `3 2 1 1 1` gives, for example, the edges 1–2, 1–3, 1–4 and 2–5.

**From first reading to a plan.** Any tree is accepted. So choose the simplest shape that uses all given numbers, here the chain with leaves. The case `NO` needs a proof, and the sum provides it.

**Testing.** For `n ≤ 6`, all labelled trees are listed, and the set of possible degree lists is compared with the program's `NO` answers. For each `YES`, the edges are checked: right number, connected, right degrees.

{{code: ADH-10/tree.contest.cpp region=snippet}}

### A second construction: graphs with given degrees

If cycles are allowed but no double edges, the condition is harder. The **Havel–Hakimi method** builds the graph step by step:

1. Take a vertex with the largest remaining degree `d`.
2. Connect it with the `d` vertices that have the next largest remaining degrees, and lower each by 1.
3. If there are not enough vertices with a positive remainder, no graph exists.
4. Repeat until all remainders are 0.

For 3, 3, 2, 2, 2: the first 3 connects with 3, 2, 2, which leaves 2, 1, 1, 2. Sorted: 2, 2, 1, 1. The first 2 connects with 2 and 1, leaving 1, 0, 1. Then 1 connects with 1. All are 0, so the graph exists.

Why "the largest ones"? Suppose a solution connects the vertex `v` with `y` but not with `x`, although `x` needs at least as many edges as `y`. Then `x` has a neighbour `z` that `y` does not have. Replace the edges `v–y` and `x–z` by `v–x` and `y–z`. All degrees stay the same. This is an exchange argument as in [[GRD-03.01]].

### Building blocks

Many graph constructions are put together from a few shapes. Know what each gives:

| Shape | Edges | Longest shortest path | Useful for |
|---|:---:|:---:|---|
| star | `n − 1` | 2 | small distances with few edges |
| path | `n − 1` | `n − 1` | large distances |
| cycle | `n` | `n/2` | every degree 2 |
| complete graph | `n(n − 1)/2` | 1 | many edges, few vertices |
| two complete parts, linked | many | 3 | bottlenecks |
| path with one star at the end | `n − 1` | anything from 2 to `n − 1` | an exact diameter |

**A connected graph with n vertices, m edges and largest distance k.** Take a path of length `k` first. Hang all other vertices onto one inner vertex of the path. Then add edges that do not shorten the path until there are `m`. The limits for `m` come from counting how many edges can be added.

> [!pause] Quick check
> You need a tree with 10 vertices and a longest path of exactly 4 edges. Give one.
>
> <details class="answer">
> <summary>Answer</summary>
>
> A path with 5 vertices, and the other 5 vertices all connected to its middle vertex. New paths through the middle have at most `1 + 2 = 3` edges.
>
> </details>

### When the construction fails: find the missing condition

Suppose you forgot "each degree at least 1" and try 2, 2, 2, 0. The sum is 6 = 2·3. The chain connects the first three vertices with 2 edges, and two places are left without leaves. The construction gets stuck. What is wrong? The vertex with 0 cannot be connected at all. So the missing condition is `d_i ≥ 1`.

This is a good working method. Build, get stuck, look at the state, and turn it into a condition. Repeat until nothing gets stuck. Then compare your list of conditions with a search over all small graphs. If the two agree up to 6 vertices, start writing the proof.

### Where the picture breaks

> [!picture] Where the office differs
> The construction delivers one network, not all of them.
>
> | The picture suggests | What is true |
> |---|---|
> | the network is decided by the degrees | many trees have the same degrees |
> | the best network comes out | nothing is minimised; if lengths count, it is another problem |
> | inner rooms must stand in a chain | any tree on the inner vertices with enough free places would do |
> | the condition is obvious from the drawing | it must be proved in both directions |

### Mistakes and misconceptions

> [!watch] Testing only the sum
> For 2, 2, 2, 0 the sum is right, but no tree exists. Each condition in the theorem is needed.

> [!watch] Connecting the leaves first
> If you connect two leaves with each other, they form a separate piece that can never be linked to the rest, unless `n = 2`. Leaves must hang on inner vertices.

> [!watch] Forgetting `n = 1`
> A single vertex has degree 0 and is a tree. The test "`d_i ≥ 1`" rejects it. The statement says whether this case can occur; the function here expects `n ≥ 2`.

> [!watch] Accepting any connected answer
> The task asks for a tree with four vertices, and your construction gives a square. Your checker says "connected, fine". But the square has 4 edges and a cycle, while a tree with 4 vertices has exactly 3 edges. Check two things: connected, **and** `n − 1` edges.

> [!watch] Using the first `d` vertices in Havel–Hakimi without sorting
> For 2, 2, 1, 1, suppose the first vertex takes the two vertices with degree 1. Then the other 2 has no partner left, and the program says "impossible". But a path has these degrees. The proof needs the partners with the largest remainders. Sort again after each step, or use a heap.

> [!watch] Printing the internal numbers
> The code counts vertices from 0, while statements usually count from 1. The checker then reports a vertex 0. Add 1 in the output, once, in one place.

> [!watch] Saying `NO` because your construction got stuck
> That shows only that this way fails. `NO` is right only if you can name a condition that every solution must satisfy and this input does not.

### Check yourself

**1. Predict.** Is there a tree with the degrees 4, 1, 1, 1, 1?

<details class="answer">
<summary>Answer</summary>

Yes, the star. The sum is `8 = 2·4`. There is one inner vertex, so the chain is empty.

</details>

**2. Compute by hand.** Build a tree with the degrees 2, 3, 1, 1, 2, 1.

<details class="answer">
<summary>Answer</summary>

The sum is 10 = 2·5. The inner vertices are 1, 2 and 5. Chain: 1–2, 2–5. Free places: one at 1, one at 2, one at 5. Leaves 3, 4 and 6 fill them: 1–3, 2–4, 5–6.

</details>

**3. True or false.** Every list of positive degrees with an even sum belongs to some graph without double edges.

<details class="answer">
<summary>Answer</summary>

False. For 3, 1 the sum is 4, but with two vertices a degree of 3 is impossible.

</details>

**4. Find the bug.** A learner makes the chain from **all** vertices and then adds missing edges.

<details class="answer">
<summary>Answer</summary>

The leaves in the middle of the chain get degree 2 at once, although they may have only 1.

</details>

**5. What changes if.** the tree should have the smallest possible longest path?

<details class="answer">
<summary>Answer</summary>

Do not use a chain. Put the vertex with the largest degree in the middle and connect the next largest around it, level by level. The leaves come last.

</details>

**6. Explain it back.** What does the construction prove about the condition?

<details class="answer">
<summary>Answer</summary>

That it is sufficient. Whenever the condition holds, the program returns a tree. Together with the necessary part, the condition describes exactly the solvable cases.

</details>

### Change one thing

You are given only the **number** of leaves, `L`, and `n`. Print a tree with exactly `L` leaves. Predict for which `L` it works.

For `n ≥ 3`, every `L` from 2 to `n − 1`. Take a star with `L` leaves and make one of its arms longer by adding the remaining `n − 1 − L` vertices to it. For `L = 2` this is a path, for `L = n − 1` a star.

### Quick recap

- Collect necessary conditions, then build using only them.
- A tree with given degrees exists exactly for positive degrees with the sum `2(n − 1)`.
- Spine of inner vertices, leaves in the free places.
- Getting stuck shows a missing condition.
- Know the standard shapes and what they give.

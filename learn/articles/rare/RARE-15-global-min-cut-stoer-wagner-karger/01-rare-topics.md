---
id: RARE-15.01
title: "Global minimum cut: Stoer–Wagner and Karger"
level: L8
hard: true
prereqs: [ALG-04]
cues: ["global minimum cut", "Stoer-Wagner", "Karger contraction", "edge connectivity", "split a graph cheapest", "k-edge-connected", "maximum adjacency order", "number of minimum cuts"]
---

> [!story] The museum with four halls
> A museum has four halls joined by corridors. Each corridor has a number: how many guards it takes to close it. The director wants to split the building into two parts that cannot reach each other, so that one part can be repainted. It does not matter which halls end up on which side, only that neither side is empty. What is the fewest guards that does it?
>
> A first idea is to pick the hall with the weakest set of doors and seal it off alone. That is often right, and sometimes badly wrong: two large wings joined by one thin corridor are best split in the middle, where no single hall looks special.

This is the **global minimum cut**. Given an undirected graph with non-negative edge weights, split the vertices into two non-empty sides so that the total weight of the edges between the sides is as small as possible. No source and no sink are given. When every weight is 1, the answer is the **edge connectivity**: the fewest edges whose removal disconnects the graph.

You could run a maximum flow from one fixed vertex to each other vertex and keep the smallest, which needs n − 1 flows. This lesson gives two methods that need no flow at all. **Stoer–Wagner** is deterministic and exact. **Karger** is randomized, very short, and tells you something surprising about how many minimum cuts a graph can have.

### The picture

> [!picture] Halls and corridors
> A split is a way of colouring the halls in two colours. Only corridors whose two ends have different colours must be closed.
>
> | In the museum | In the graph |
> |---|---|
> | a hall | a vertex |
> | a corridor with a guard count | an edge with a weight |
> | colouring halls red and blue | a cut |
> | corridors between colours | crossing edges |
> | guards needed | weight of the cut |
> | gluing two halls into one | contraction |

![Four halls with corridor weights; three weight-one corridors separate halls 0 and 1 from halls 2 and 3](img/halls.svg)

### The idea in plain words

Both methods shrink the graph by **gluing two vertices together**. Gluing is safe when we already know the best cut that keeps those two apart: any other cut keeps them on the same side, so nothing is lost by treating them as one vertex from now on.

Stoer–Wagner finds, in one sweep, a pair of vertices together with the best cut separating that pair. It records the cut, glues the pair, and repeats until one vertex is left. The answer is the best recorded cut.

Karger does not compute anything about the pair. It glues the two ends of a random edge, on the hope that a minimum cut has few edges and so a random edge is unlikely to be one of them. Repeating the whole experiment many times turns a small chance into near certainty.

### A tiny example by hand

The museum has corridors 0–1 with weight 3, 1–2 with weight 1, 2–3 with weight 3, 0–3 with weight 1 and 1–3 with weight 1. With four vertices there are only seven splits, so we can list them all. Vertex 0 is kept on one side to avoid counting each split twice.

> [!pause] Predict first
> Which split do you expect to be cheapest, and is it a single hall against the other three?

{{trace: RARE-15/allcuts.trace.md}}

The cheapest split is {2,3} against {0,1}, with weight 3. Every single hall costs at least 4. The weak place is between the two wings.

Listing all splits takes about 2 to the power n − 1 steps, which is already half a million at twenty vertices. We need the structure behind the best split.

### The precise version

A **cut** is a set S of vertices that is neither empty nor everything. Its weight is the sum of the weights of the edges with exactly one end in S. An **s–t cut** is a cut with s inside and t outside.

**Contracting** s and t replaces them by one vertex whose edge to any other vertex v has weight w(s,v) + w(t,v). Edges between s and t disappear. Every cut of the new graph is a cut of the old graph, of the same weight, that keeps s and t together.

So for any two vertices s and t,

mincut(G) = smaller of ( best s–t cut in G , mincut(G with s and t contracted) ).

The formula is true because the best cut either separates s from t or it does not. It becomes an algorithm once we can find one s–t pair whose best cut is cheap to compute.

A **phase** of Stoer–Wagner does that. Start with any one vertex in a set A. Repeatedly add to A the outside vertex with the largest total edge weight into A, until every vertex is in A. This is the **maximum adjacency order**. Let s be the second to last vertex added and t the last.

**Key lemma.** The cut with t alone on one side is a minimum s–t cut.

Its weight is the total weight from t to everything else, which is the pull t had when it was added. So a phase gives, at no extra cost, a pair and their best cut. The algorithm is:

1. While more than one vertex remains, run a phase.
2. Record the weight of t against the rest, together with the original vertices that t stands for.
3. Contract s and t.
4. Return the smallest recorded value.

![One phase: vertex 0, then 1 with pull 3, then 3 with pull 2, then 2 with pull 4](img/phase.svg)

Here are the three phases on the museum, produced by running the code.

{{trace: RARE-15/phases.trace.md}}

The smallest number in the third column is 3, found in the second phase, where the vertex t stands for halls 2 and 3 together. That matches the list of all splits.

> [!pause] Check the first phase
> In phase 1 vertex 3 is added with pull 2, not 1. Where does the second unit come from?

<details class="answer">
<summary>Then check</summary>

Vertex 3 is pulled by both chosen vertices: 1 from the corridor to vertex 0 and 1 from the corridor to vertex 1. The pull is the total weight into the chosen set, not the single heaviest corridor.

</details>

{{code: RARE-15/stoer.teach.cpp region=solve}}

Reading the code: the matrix w holds merged weights. The list alive holds the vertices that still exist. The array group remembers which original vertices each one stands for, so the answer can report an actual split and not only its cost. The vertex last is t and prev is s. After the phase, the row and column of last are added into prev.

### Why it works

**In one breath.** In a maximum adjacency order the last vertex is so strongly attached to the vertices before it that no way of separating it from its predecessor can be cheaper than cutting all of its edges.

**The full proof.** Number the vertices v1, v2, …, vn in the order they were added. Take any cut C that separates s from t, where s is the vertex before last and t is the last. We show that C weighs at least as much as t's edges.

Call a vertex vi **active** if it is on the other side of C from the vertex added just before it. Let Ai be the set of vertices before vi. Let Ci be the weight of the edges of C that run among Ai together with vi. Let pull(Ai, v) be the total weight from v into Ai.

The claim is that pull(Ai, vi) is at most Ci for every active vertex vi. We use induction over the active vertices in order.

For the first active vertex, all of Ai lies on one side and vi on the other. So every edge from vi into Ai crosses C, and pull(Ai, vi) equals Ci.

Now let vj be the next active vertex after an active vi. Split the pull of vj into the part from Ai and the part from the vertices added from vi up to just before vj. At the moment vi was chosen, it had the largest pull of all outside vertices, and vj was still outside. So pull(Ai, vj) is at most pull(Ai, vi), which by induction is at most Ci. The other part consists of edges from vj to vertices vi, …, the one before vj. None of these changed sides after vi, because vj is the next active vertex, and vj is on the opposite side from them. So all those edges cross C, and none was counted in Ci, since they touch vj. Adding the two parts gives at most Cj.

Finally t is active, because s and t are on different sides. Its Ci is the whole cut C. So pull(all others, t) is at most the weight of C. This proves the lemma, and the contraction formula finishes the algorithm.

**Checked on the example.** In phase 1 the order is 0, 1, 3, 2, so s is 3 and t is 2. The cut-of-phase is 4. Any cut separating halls 3 and 2 costs at least 4; in the table above, the four splits that separate them weigh 4, 5, 7 and 8, never below 4.

### Why random contraction works

Suppose a particular minimum cut has weight k. In any graph whose minimum cut is k, every vertex has total edge weight at least k, because isolating a vertex is itself a cut. So with n vertices the total edge weight is at least nk/2. Contraction never creates a cheaper cut, so this stays true at every stage.

Choose an edge with probability proportional to its weight. The chance that it belongs to our cut is k divided by the total, which is at most 2/n. So the chance that the cut survives this step is at least 1 − 2/n. Running from n vertices down to 2, the chance that it survives every step is at least

(n−2)/n × (n−3)/(n−1) × (n−4)/(n−2) × … × 2/4 × 1/3.

Nearly everything cancels, leaving 2 / (n(n−1)).

That is small, but the runs are independent. After T runs the chance that all of them miss is at most (1 − 2/(n(n−1))) to the power T, which is at most e to the power −2T/(n(n−1)). With T = (n(n−1)/2) × ln n runs the failure chance is at most 1/n. Multiply by a constant to make it as small as you like.

The same bound gives a fact that is hard to see any other way. Each particular minimum cut is the output of one run with probability at least 2/(n(n−1)), and one run produces only one cut. These events cannot overlap, so **a graph has at most n(n−1)/2 different minimum cuts**. A ring with all weights equal reaches this number: removing any two of its n edges is a minimum cut.

> [!pause] Before reading on
> The number of cuts of a graph is about 2 to the power n. How many of them can be tied for the minimum in a graph with 10 vertices?

<details class="answer">
<summary>Then check</summary>

At most 45, that is `10 · 9 / 2`. A ring with 10 equal edges reaches this number.

</details>

{{code: RARE-15/karger.teach.cpp region=solve}}

The function keeps a union-find of glued vertices. Each step adds up the weight of edges that still join different groups, draws a number below that total, and walks the list until the number is used up. This walk is what makes the choice proportional to weight.

### What it costs

One Stoer–Wagner phase with a plain matrix takes about n squared steps, and there are n − 1 phases, so the total is cubic in n with quadratic memory. At 500 vertices that is about 125 million basic steps, comfortable in a normal time limit. With adjacency lists and a priority queue, one phase takes m log n and the whole method nm log n, better for sparse graphs.

One run of the Karger code above takes about n times m steps because it rescans the edges at every contraction, and it needs on the order of n squared runs. That is only for small graphs. The **Karger–Stein** refinement contracts until about n divided by 1.41 vertices remain, then branches into two independent recursive calls. Early contractions are safe and are shared; risky late ones are repeated. One call succeeds with probability about 1 over log n, and the total for high confidence is roughly n squared times log cubed n.

| Method | Time | Answer |
|---|---|---|
| all splits | 2 to the n, times m | exact |
| n − 1 maximum flows | n flows | exact |
| Stoer–Wagner, matrix | cubic | exact |
| Stoer–Wagner, heap | nm log n | exact |
| repeated contraction | large | correct with high probability |

Sums of weights can exceed 32 bits, so the code uses 64-bit integers. Weights must be non-negative.

### C++20 code

The teaching versions are shown above. The compact contest form of Stoer–Wagner is the one to copy.

{{code: RARE-15/stoer.contest.cpp region=snippet}}

It was compared against the exhaustive list of splits on a thousand random graphs, including zero weights, repeated edges, self-loops and disconnected graphs.

### Example problem E1: the cheapest split

> **Problem.** Given n vertices and m weighted undirected edges, print the weight of the global minimum cut.
>
> Limits: at least two vertices; weights non-negative.
>
> Example: the museum gives 3.

**Plan.** Build the weight matrix, adding parallel edges together and ignoring self-loops. Run Stoer–Wagner and print the weight.

**Edge cases.** A disconnected graph has answer 0. Two vertices with several edges give the sum of those edges.

### Example problem E2: how many cheapest splits are there

> **Problem.** For a connected weighted graph, print the number of different minimum cuts.

**Plan.** Run contraction many times. Keep the smallest weight seen and the set of distinct sides that achieve it. When a smaller weight appears, clear the set. Normalise each side so that vertex 0 is always marked 0, otherwise one split is counted twice.

{{code: RARE-15/count.contest.cpp region=snippet}}

The code above includes the contraction run and the counting loop. With at most eight vertices each minimum cut is found by one run with probability at least 1/28, so 3000 runs miss a given cut with probability far below anything observable. For larger graphs the number of runs must grow with n squared times a logarithm.

### Example problem E3: strong groups

> **Problem.** Repeatedly split any group that can be separated by removing corridors of total weight less than k. How many groups remain?

**Plan.** Find the minimum cut of the group. If it is at least k, the group is finished. Otherwise split it into the two sides and treat each side as its own graph. The result does not depend on which minimum cut is chosen, because a strong group can never be divided by a cut lighter than k and so stays on one side.

{{code: RARE-15/clusters.contest.cpp region=snippet}}

There are at most n − 1 splits, so the cost is at most n runs of Stoer–Wagner.

### A second example by hand

Take a ring of four vertices with every weight 1. Each single vertex costs 2 to isolate. The split {0,1} against {2,3} also costs 2, and so does {0,3} against {1,2}. The split {0,2} against {1,3} costs 4 because all four edges cross. So there are 4 + 2 = 6 minimum cuts, which is exactly 4 × 3 / 2: the ring meets the upper bound.

Now add one heavy edge of weight 10 between vertices 0 and 1. Any split separating 0 from 1 costs at least 11. The minimum is still 2, achieved by {2}, {3}, and {2,3}: three cuts.

### Choosing between this and maximum flow

If the statement names two vertices that must be separated, this is an ordinary s–t cut: use a maximum flow. If it says only that the graph must fall into two parts, this is a global cut. If it asks for the minimum cut between **every** pair, look at Gomory–Hu trees, which encode all of them with n − 1 flows. If the graph is directed, neither method here applies: contraction and the adjacency order both rely on edges being two-way. Fix a root and use flows from it and to it.

For unweighted edge connectivity of a sparse graph, checking for value 1 is just bridge finding, and value 0 is a connectivity test. Reach for the general method only when the threshold is higher or weights are present.

### Where the picture breaks

> [!picture] A museum is not every graph
> The story hides some conditions.
>
> | The picture says | What to remember |
> |---|---|
> | closing a corridor costs guards | weights must not be negative |
> | corridors go both ways | directed graphs need flows |
> | two parts | cutting into three or more parts is a different, harder problem |
> | any halls may be on either side | required sides make it an s–t cut |
> | random door choice | must be proportional to weight |

### Mistakes and misconceptions

> [!watch] Only trying single vertices
> In the museum, each single hall costs at least 4, so you print 4. But {0, 1} against {2, 3} costs only 3. Two dense wings with a thin link between them are the typical case. The lightest vertex gives an upper bound, no more. Let the phases glue vertices together, and record the cut each time.

> [!watch] Using the heaviest single edge to choose the next vertex
> The order needs the total pull from the whole chosen set. Using one edge turns it into a spanning tree and the lemma fails.

> [!watch] Reading the answer from the last phase only
> In the museum, the phases record 4, then 3, then 4. The last one is 4, but the answer is 3. Each phase only finds the best cut that separates its own pair `s` and `t`. The global minimum can appear in any phase. Keep the smallest value of all phases.

> [!watch] Forgetting to merge both row and column
> A triangle has the weights 1 (0–1), 4 (0–2) and 4 (1–2). The minimum cut is 5. A test program that added only the rows printed 4: the entries `g[s][v]` and `g[v][s]` differed, and the next pull was read from the old one. After adding to a row, copy the value to the column as well.

> [!watch] Overwriting parallel edges
> Halls 2 and 3 are glued. Hall 1 had a corridor of weight 1 to each of them, so the new weight is 2. If you write `w[1][s] = w[1][t]`, one corridor disappears and the cut looks too cheap. Add: `w[1][s] += w[1][t]`. The corridor between 2 and 3 itself no longer counts.

> [!watch] Choosing a random edge uniformly in a weighted graph
> Halls a and b are joined with weight 1000, and b and c with weight 1. The best cut has the value 1. If both edges are equally likely, half of all runs glue b and c together and lose it. With a chance proportional to the weight, this happens only once in 1,001 runs.

> [!watch] Running contraction once
> You contract random edges once, get 4 and print it. The right value is 3. For `n = 100`, one run is guaranteed only a chance of about 1 in 5000 (2 divided by `n(n − 1)`) of keeping the minimum cut. Repeat the run many times, about `n² ln n` for a safe result, and keep the smallest value.

> [!watch] Reseeding with the same value inside the loop
> You repeat the run 1000 times, but each one begins with `mt19937 rng(7)`. All runs then draw the same edges and find the same cut: 1000 runs are worth one. More repetitions change nothing, and that is the sign of this mistake. Create the generator once, **before** the loop.

> [!watch] Contracting a disconnected graph
> Halls 0 and 1 are joined, but 2 and 3 have no corridor at all. After one contraction there are still three groups, and no edge is left between them. The total weight is 0, and the random draw divides by zero. The answer is known: a split of weight 0 exists. Test connectivity first.

### Check yourself

**1. Predict.** Two triangles joined by one edge, all weights 1. What is the minimum cut?

<details class="answer">
<summary>Look at the link</summary>

1: remove the joining edge. Inside a triangle, each cut costs at least 2.

</details>

**2. True or false.** The minimum cut always isolates a single vertex.

<details class="answer">
<summary>The museum</summary>

False. There the best split has two halls on each side.

</details>

**3. Find the bug.** The next vertex is chosen by the largest single edge into the chosen set.

<details class="answer">
<summary>Pull</summary>

Use the sum of all edges into the set. Several light edges can pull harder than one heavy edge.

</details>

**4. Compute by hand.** A ring of 5 vertices with weights 1: how many minimum cuts?

<details class="answer">
<summary>Choose two edges</summary>

10. A cut removes any two of the five edges, and there are `5 · 4 / 2` such pairs.

</details>

**5. Explain it back.** Why may s and t be contracted after the phase?

<details class="answer">
<summary>Two cases</summary>

The best cut that separates them is already recorded. All other cuts keep them on the same side, so gluing them loses nothing.

</details>

**6. What changes if....** some weights are negative?

<details class="answer">
<summary>Lemma</summary>

The induction in the key lemma fails, because it needs weights of at least 0. The general problem then contains maximum cut, which is hard.

</details>

**7. Cost.** Is the matrix version suitable for n = 400?

<details class="answer">
<summary>Cube</summary>

Yes: `400³` is 64 million simple steps, and that takes well under a second.

</details>

**8. Predict.** Survival bound for one run with n = 6?

<details class="answer">
<summary>2/(n(n-1))</summary>

1/15, from `2 / (6 · 5)`.

</details>


### Change one thing

Suppose each split must put at least two vertices on each side. Predict whether Stoer–Wagner still works. It does not directly: the cut-of-phase with a single original vertex in t is no longer allowed, but discarding it is not enough, because the lemma says it is the best s–t cut, including over the forbidden ones. When it is forbidden, the contraction step may throw away a legal s–t cut that was never recorded. You would need a different method, such as flows between pairs of pairs for small graphs. Changing the set of allowed cuts usually breaks the contraction formula.

### Variants and extensions

- **Counting edges only.** With all weights 1, the result is the smallest number of edges whose loss cuts the graph.
- **Vertex connectivity:** split each vertex into two and use flows; contraction does not handle vertex removal.
- **Karger–Stein.** Shrink the graph to about `n/√2` vertices, and continue twice from there. Errors late in the process then cost less.
- **All pairs.** A Gomory–Hu tree stores the minimum cut of every pair in `n − 1` flows ([[RARE-03.01]]).
- **k-way cut:** contract down to k groups; the success probability drops quickly with k.
- **Sparsification:** for unweighted graphs, keeping a union of a few spanning forests preserves small cuts and shrinks m before running a cubic method.

### A method you can reuse

The reasoning behind Stoer–Wagner is a pattern: **solve the case that separates two chosen things, then merge them and repeat**. It works whenever an optimum either separates the pair or keeps it together, and whenever merging keeps the problem in the same family. The reasoning behind Karger is another: if a good answer is small compared with the whole, a random step probably does not harm it, and repetition does the rest. Both are worth recognising outside this topic.

When testing your own implementation, generate graphs of at most nine vertices with many zero weights and repeated edges, and compare with the loop over all splits. That loop is five lines long and catches every mistake listed above.

### A note on determinism

Ties in the choice of the next vertex may be broken in any way. Different tie breaks can produce a different order, a different pair and even a different optimal side, but the smallest recorded weight is always the same, because the lemma holds for every maximum adjacency order. If a task demands one particular side among several, such as the smallest, you must add that rule to the recorded value and check carefully whether contraction can still discard the side you want. Comparing against the exhaustive search with the same tie rule is the quickest test.

### Quick recap

- The global minimum cut has no given source or sink.
- A maximum adjacency order makes its last vertex a best cut against the one before it.
- Record that cut, contract the pair, repeat.
- Random contraction keeps a given minimum cut with probability at least 2/(n(n−1)).
- Therefore there are at most n(n−1)/2 minimum cuts.
- Use flows when sides are prescribed or edges are directed.

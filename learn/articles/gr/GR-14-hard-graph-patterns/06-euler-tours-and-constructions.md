---
id: GR-14.06
title: "Euler tours and constructions"
level: L8
hard: false
prereqs: [GR-14.05]
cues: ["Euler circuit", "Hierholzer", "lexicographically smallest tour", "de Bruijn", "degree balance"]
---

> [!story] The street sweeper
> A sweeper drives through a district of one-way streets. It should pass every street exactly once and be back at the depot in the end. Is there such a tour? And if there are several, which is the first one in the alphabet?
>
> If you drive off without a plan, you will often be stuck somewhere with streets left over. The good news: that is not a failure. The missing streets form **loops** that can be inserted into the tour later. No search with going back and trying again is needed.

### The picture: loops hung into loops

> [!picture] Stuck means: one loop is finished
> Drive until you can go no further. You are at the start of the loop. Then walk back along your route, and wherever a street is left, drive a further loop from there.
>
> | In the district | In the program |
> |---|---|
> | streets not driven yet | the lists `g[v]` |
> | the present route | the stack |
> | a crossing without free streets | it is finished and goes to the answer |
> | inserting a loop | going on from an earlier vertex of the stack |
> | the finished tour, backwards | the list `path` |

![A dead end closes a loop; the other loops are inserted on the way back](img/euler.svg)

### The idea in plain words

If at every crossing as many streets lead in as out, then whoever drives in can also drive out. The only place where you can get stuck is the start. So each drive is a closed loop. If streets are left, one of them begins at a crossing that has been visited, and there another loop is inserted.

### A tiny example by hand

{{trace: GR-14/euler.trace.md}}

Every crossing is balanced. But from 0 the streets between 1 and 2 cannot be reached. So there are two conditions: balanced **and** connected.

> [!pause] Predict first
> Streets 0 → 1, 1 → 0, 0 → 2, 2 → 0. What is the smallest tour in the alphabet?
>
> <details class="answer">
> <summary>Answer</summary>
>
> `0 1 0 2 0`. After `0 1 0` the stack goes on with 2.
>
> </details>

### The precise version

**Theorem.** A directed graph has a closed tour through every edge exactly once, starting at 0, exactly when each vertex has as many outgoing as incoming edges and all edges can be reached from 0.

**Hierholzer's algorithm:**

1. Put 0 on the stack.
2. Look at the top vertex `v`. If it has an unused edge `v → to`, delete the edge and push `to`.
3. Otherwise remove `v` from the stack and add it to the answer.
4. When the stack is empty, turn the answer round.

{{code: GR-14/euler.teach.cpp region=solve}}

The lists are sorted in falling order, so `pop_back` takes the smallest neighbour. At the end, the length is compared with the number of edges plus one. That checks whether all edges were reached.

### Why it works

**In one breath.** A vertex is written down only when all its edges are used, so everything that hangs on it has already been written.

**The walk is connected.** Let `v` be written, and let `u` be the vertex below it in the stack. So the edge `u → v` was used. Now there are two cases. If `u` has no free edges, `u` is written next, and `u → v` fits. If `u` has free edges, a new loop starts there. All vertices are balanced, so this loop can only get stuck at `u` itself. The next vertex to be written is this second copy of `u`. Again `u → v` fits. So the edges fit together when the list is read backwards.

**Every edge is used once.** Each edge is deleted when it is used. At the end every vertex that was reached has an empty list.

**The smallest tour.** The first loop always takes the smallest free neighbour. A larger neighbour is taken first only if the smaller one leads to a loop that cannot come back. In a balanced graph every loop comes back, so the order is right. This is also true for open trails: the dead end is then written last.

**Check on the tiny example.** From 0, two loops are written: 3 entries for the 2 loops. But there are 4 edges, so `3 ≠ 5` and the answer is `NO`. ✓

### What it costs

`O(m log m)` for sorting, `O(n + m)` for the rest. Each edge is pushed and removed once.

### Example problem E1: the sweeper

> **Problem.** Given one-way streets, print the smallest closed tour from 0 that uses each street exactly once, or `NO`.
>
> Limits in the local tests: `m ≤ 13`.
>
> Example: no streets give the tour `0`.

**From first reading to a plan.** "Every edge exactly once" is an Euler tour. "Every **vertex** exactly once" would be a Hamiltonian path, a much harder problem. Read this word twice.

**Testing.** The comparison goes through all tours in alphabetical order. Loops and parallel streets are included.

{{code: GR-14/euler.contest.cpp region=snippet}}

### The four versions

| Graph | Closed tour | Open trail from `a` to `b` |
|---|---|---|
| directed | out = in everywhere | `out − in` is 1 at `a`, −1 at `b`, otherwise 0 |
| undirected | all degrees even | exactly `a` and `b` have odd degree |

In all four cases, all edges must be in one connected part. For the open trail, start at `a`. In the undirected version, each edge is in two lists. Give both entries the same number and mark the number as used.

### Hidden Euler problems

**Words in a row.** Each word must begin with the last letter of the one before. Make **letters** the vertices and each word an edge from its first to its last letter. The natural idea, words as vertices, would lead to a Hamiltonian path.

**A string with all patterns.** A door lock opens when the last `n` digits are right. What is the shortest string that contains all codes of length `n` over `k` digits? The vertices are the `k^(n−1)` strings of length `n − 1`, and each code is an edge from its first `n − 1` digits to its last. Each vertex has `k` edges in and out. The tour gives a string of the length `k^n + n − 1`. For `k = 2`, `n = 3`: `0001011100`, 10 digits.

**Pairs from the middle.** Dominoes in a row: the numbers are the vertices, each stone an undirected edge.

**Rows and columns.** Points in a grid as edges between their row and their column. "Colour the points red and blue so that in each row and column the numbers differ by at most 1." Add a dummy vertex on each side for the odd degrees, drive an Euler tour, and colour each edge by its direction: from row to column red, from column to row blue.

> [!pause] Quick check
> Undirected streets should become one-way streets so that at each crossing the number of incoming and outgoing streets differs by at most 1. How?
>
> <details class="answer">
> <summary>Answer</summary>
>
> Add a new vertex and connect it to all vertices of odd degree. All degrees are even now. Direct the edges along the Euler tours. Then remove the new vertex: at each crossing at most one street is lost.
>
> </details>

### When no tour exists: how much is missing?

**The fewest trails.** A connected undirected graph has `2k` vertices of odd degree. For `k ≥ 1`, all edges can be covered by exactly `k` trails without repetition. Join the odd vertices in pairs by `k` new edges, drive the tour, and cut it at the new edges.

**The fewest repeated streets.** A postman must pass all streets and may use some twice. For an undirected graph: choose pairs of odd vertices so that the sum of the shortest distances is smallest, and double these paths. With up to about 20 odd vertices, a DP over subsets does this. For one-way streets it is a min-cost flow from the vertices with too many incoming edges to those with too few ([[GR-13.01]]).

**Splitting into pairs.** The edges of a connected graph can be divided into paths of length 2 exactly when the number of edges is even. A depth-first search from the leaves upwards pairs the edges at each vertex and passes one left over to the parent. This looks like an Euler problem and is not one.

### Where the picture breaks

> [!picture] Where the sweeper differs
> The tour asks about edges. Time, distance and order do not matter.
>
> | The picture suggests | What is true |
> |---|---|
> | the depot is any crossing | it must have a street, if there are streets at all |
> | the shortest tour is wanted | every Euler tour has the same length, the sum of all streets |
> | turning round is forbidden, as for real vehicles | here allowed; with forbidden turns, use the edges as vertices |
> | the answer appears in the order of driving | it appears backwards |

### Mistakes and misconceptions

> [!watch] Testing only the degrees
> 0 ↔ 1 and 2 ↔ 3: at each crossing one street leads in and one out. Still no tour reaches all of them. After the construction compare: a tour with `m` streets has `m + 1` crossings in the list. If it is shorter, print "impossible".

> [!watch] Printing the vertices when they are pushed
> For 0 → 1, 1 → 0, 0 → 2, 2 → 0 this happens to be right. For 0 → 1, 1 → 2, 2 → 0, 1 → 3, 3 → 1 the pushing order is `0 1 2 0 3 1`, and there is no street from 0 to 3. Written at the end and turned round, it is `0 1 3 1 2 0`.

> [!watch] Deleting edges from the front of a vector
> `erase(begin())` moves all others. At a crossing with 10^5 streets this gives 10^10 steps. Use a pointer or `pop_back`.

> [!watch] Using a street in both directions
> The street 1–2 stands in two lists. You remove it from the list of 1, but in the list of 2 it is still there, and the tour drives back over it. Give each street a number, and mark this number as used.

> [!watch] Recursion for long tours
> With 10^6 edges, the recursion is 10^6 deep. The version with a stack has no such limit.

> [!watch] Demanding that every vertex can be reached
> Village 7 has no street at all. A test "all vertices are reachable" then says "no tour", although all streets can be driven. Only streets must be reached. Start at a vertex that has one, and at the end compare the number of streets used with all of them.

> [!watch] Starting an open trail at the wrong vertex
> If you start at a balanced vertex, the program ends in a list that contains a jump. Start at the vertex with `out − in = 1`, or in the undirected case at an odd one.

### Check yourself

**1. Compute by hand.** For which `n` has the complete undirected graph on `n` vertices a closed tour?

<details class="answer">
<summary>Answer</summary>

For odd `n`. Then each degree `n − 1` is even.

</details>

**2. Predict.** How many trails are needed for the complete graph on 4 vertices?

<details class="answer">
<summary>Answer</summary>

All four degrees are 3, so odd: 2 trails.

</details>

**3. True or false.** If each vertex of a directed graph is balanced and the graph is connected when directions are ignored, it is strongly connected.

<details class="answer">
<summary>Answer</summary>

True. The Euler tour passes everything.

</details>

**4. Compute by hand.** How long is the shortest string that contains all codes of 4 decimal digits?

<details class="answer">
<summary>Answer</summary>

`10^4 + 3 = 10,003`.

</details>

**5. Find the bug.** For word chains a program tests whether every letter is balanced, and prints `NO` for the words `ab, bc`.

<details class="answer">
<summary>Answer</summary>

An open chain is allowed: `a` has one more outgoing, `c` one more incoming edge. The answer is `ab, bc`.

</details>

**6. What changes if.** the tour must be the **largest** in the alphabet?

<details class="answer">
<summary>Answer</summary>

Sort the lists in rising order, so that `pop_back` takes the largest.

</details>

**7. Explain it back.** Why can you get stuck only at the start?

<details class="answer">
<summary>Answer</summary>

At any other crossing you have driven in one more time than out. As it has equally many streets in both directions, one outgoing street must be left.

</details>

### Change one thing

Each street has a letter, and you look for the tour whose **letters** are first in the alphabet, not whose vertices are. Several streets at a crossing may have the same letter. Predict whether sorting is still enough.

No. With equal letters, the choice between two streets can only be judged by what follows. The greedy rule needs different letters at each crossing. With equal ones, the problem becomes much harder.

### Quick recap

- Balanced and connected: a tour through all edges exists.
- Hierholzer: go on until stuck, write down on the way back, turn round.
- Look for the model in which the things to be used are **edges**.
- Odd vertices: join them by dummy edges, and cut later.
- Compare the length with `m + 1`.

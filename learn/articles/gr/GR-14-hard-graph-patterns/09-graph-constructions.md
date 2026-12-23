---
id: GR-14.09
title: "Graph constructions"
level: L8
hard: false
prereqs: [GR-14.08]
cues: ["graph construction", "Havel-Hakimi", "degree sequence", "constructive problems", "Erdos-Gallai"]
---

> [!story] Handshakes at a party
> At a party, everyone counts how many different people they have shaken hands with. The host collects the numbers: 3, 3, 1, 1. "That is impossible," says a guest after a moment. How do they know, and how do you build the list of handshakes when the numbers are possible?
>
> The sum, 8, is even: no contradiction there. But the two people with 3 have shaken hands with everyone. So the other two have at least two handshakes each. They claim only one.

The task has the typical form of a construction: numbers are given, a graph with these numbers is wanted, or a proof that there is none.

### The picture: serve the busiest guest first

> [!picture] The busiest one chooses the next busiest
> The guest with the largest number shakes hands with those who still need the most. Then they are finished and go home.
>
> | At the party | In the program |
> |---|---|
> | a guest's remaining number | the first part of a pair in `rest` |
> | the busiest guest | the first after sorting |
> | shaking hands with the next `d` | lowering the next `d` numbers by 1 |
> | the guest goes home | removed from the list |
> | someone at 0 should shake hands | impossible |

![Remove the guest who has been served and repeat with the rest](img/havel.svg)

### The idea in plain words

Whoever needs the most handshakes has the least freedom. They are served first. Their partners should be those who also need many, because the ones with small numbers are quickly used up. It remains to show that this choice never spoils a possible solution.

### A tiny example by hand

{{trace: GR-14/havel.trace.md}}

After the first guest with 3, the numbers 2, 0, 0 remain. The one with 2 finds nobody.

> [!pause] Predict first
> Carry out the method for 3, 2, 2, 2, 1.
>
> <details class="answer">
> <summary>Answer</summary>
>
> Take 3: the next three fall to 1, 1, 1, and 1 stays: `1 1 1 1`. Take 1: `0 1 1`. Sorted `1 1 0`. Take 1: `0 0`. Possible.
>
> </details>

### The precise version

**Theorem** (Havel, Hakimi). Let `d_1 ≥ d_2 ≥ … ≥ d_n`. A simple graph with these degrees exists exactly when one exists for the list in which `d_1` is removed and the next `d_1` numbers are lowered by 1.

{{code: GR-14/havel.teach.cpp region=solve}}

Two places return "impossible": there are not enough guests left, or one of the needed partners is already at 0.

### Why it works

**One direction** is clear: from a solution of the smaller list, add the removed guest with their handshakes.

**The other direction by exchange.** Let `v` have the largest number, and suppose a solution in which `v` is not connected with `x`, one of the next largest, but with `y`, who comes later in the list. So `d_x ≥ d_y`. If they are equal, exchange the roles of `x` and `y`. If `d_x > d_y`, then `x` has a neighbour `z` that is not a neighbour of `y`, and `z ≠ y`. Replace the edges `v–y` and `x–z` by `v–x` and `y–z`. All degrees stay the same, no edge is doubled, and `v` has one more of the wanted partners. Repeat until `v` has exactly the wanted ones.

**In one breath.** Each solution can be changed, by swapping two edges, into one that begins like ours.

**Check on the tiny example.** `3 3 1 1` becomes `2 0 0`, and a 2 among only two others with 0 is impossible. ✓

### What it costs

The version with sorting in each step takes `O(n² log n)`. That is enough for `n` up to about 2,000. The output has `Σd/2` edges, so for large graphs that dominates anyway. For a mere yes or no there is a test in `O(n log n)`:

**Erdős–Gallai.** With falling degrees, a graph exists exactly when the sum is even and for each `k`:

`d_1 + … + d_k ≤ k(k − 1) + Σ for i > k of min(d_i, k)`.

In words: the `k` busiest can have at most `k(k − 1)` handshake ends among themselves, and each other person gives them at most `k`. For `3 3 1 1` and `k = 2`: `6 ≤ 2 + 1 + 1 = 4` is false.

### Example problem E1: the handshakes

> **Problem.** Given the degrees, print `YES` and the number of edges, or `NO`.
>
> Limits in the local tests: `n ≤ 6`.
>
> Example: `3 3 1 1` gives `NO`; all zeros give `YES` with 0 edges.

**From first reading to a plan.** Clarify first: loops? Double edges? Must the graph be connected? Each answer changes the method.

**Testing.** For `n ≤ 6`, all `2^15` graphs are generated and their degree lists collected. Constructed edges are checked separately.

{{code: GR-14/havel.contest.cpp region=snippet}}

### Other rules, other methods

| Allowed graph | Exists exactly when |
|---|---|
| tree | all `d ≥ 1`, sum `2(n − 1)` ([[ADH-10.03]]) |
| double edges allowed, no loops | sum even, and the largest `d` at most the sum of the others |
| loops and double edges | sum even |
| two groups, edges only between them | the analogous greedy method, or a flow |
| connected simple graph | simple graph exists, all `d ≥ 1`, sum at least `2(n − 1)` |

For the last row: build any simple graph. If it has several parts, one of them contains a cycle, because there are enough edges. Take an edge `a–b` of the cycle and an edge `c–d` of another part, and replace them by `a–c` and `b–d`. The degrees stay, and two parts become one.

### Building blocks for given properties

**All degrees equal `d`,** with `n > d` and `n·d` even: put the vertices in a circle and connect each with the next `d/2` in both directions. If `d` is odd, `n` is even: also connect opposite ones.

**Exactly `k` triangles.** Take a complete part with `c` vertices, which has `C(c, 3)` triangles. A new vertex that is connected with `j` of them adds `C(j, 2)`. Choose the largest possible number in each step. A few dozen vertices reach large numbers.

**Exactly `k` shortest paths.** A chain of pairs, in which each vertex of a layer is connected with both of the next, doubles the number in each layer. With the binary form of `k` you choose at which layers a side road leads off. All side roads must have the same length. So about `3·log2 k` vertices are enough.

**Complete rounds.** `n` teams (`n` even), each plays each, in `n − 1` rounds: put team `n` in the middle and the others in a circle. In round `r`, team `n` plays against `r`, and the others play in pairs that lie symmetrically to `r`. Turn by one for the next round.

**A tournament** (each pair plays, one wins) in which nobody has more than one win more than another: for odd `n`, let `i` win against the next `(n − 1)/2` in the circle. Everyone then has equally many wins.

> [!pause] Quick check
> Is there a graph with 7 vertices, all of degree 3? And one with 6?
>
> <details class="answer">
> <summary>Answer</summary>
>
> With 7: no, the sum 21 is odd. With 6: yes, a circle plus the three connections between opposite vertices.
>
> </details>

### How to find a construction

1. **Collect conditions** that every solution satisfies: sums, parity, limits by size.
2. **Solve small cases completely by computer.** For `n ≤ 6` all graphs can be generated. For which inputs is there a solution? Compare with your conditions.
3. **Choose a regular shape** with one free parameter, and see which values it reaches.
4. **Look for a local change** that alters the wanted number by exactly 1. Then all values in between are reached.
5. **Prove by exchange** that your rule spoils nothing, or show that the regular shape covers every allowed case.

Step 4 is strong. Example: a connected graph with `n` vertices can have every number of edges from `n − 1` to `n(n − 1)/2`: start with a path and add one edge after another.

### Where the picture breaks

> [!picture] Where the party differs
> Degrees say little about the graph.
>
> | The picture suggests | What is true |
> |---|---|
> | the numbers determine the handshakes | many different graphs have the same degrees: a ring of 6, and two triangles |
> | the busiest first is a natural order | the proof works for any chosen `v`, as long as the **partners** are the largest |
> | a sum that is even is enough | `3 3 1 1` shows that it is not |
> | everyone at the party is connected | the result can consist of several parts |

### Mistakes and misconceptions

> [!watch] Taking arbitrary partners
> For 2, 2, 1, 1: the first chooses the two with 1. The other 2 has nobody left. With the largest partners: `1 0 1`, then `0 0`. Possible.

> [!watch] Sorting only once
> After lowering, the order can change. For 2, 2, 2, 2 the list becomes `1 1 2`. Without sorting, the first 1 takes the other 1, and the 2 is left alone: "impossible". But a ring of four has these degrees. Sorted, the list is `2 1 1`, and the 2 takes both.

> [!watch] Not checking for 0
> If a partner is at 0, the number becomes −1. The sum of the remaining numbers may still come out right, and the program prints a wrong list.

> [!watch] Testing only whether the sum is even
> For 3, 3, 1, 1 the sum is 8. But both guests with 3 must shake hands with everybody, so each of the others has at least 2. An even sum is necessary, not sufficient. Carry out the method, or use the conditions of Erdős and Gallai.

> [!watch] Printing each edge twice
> The degrees 2, 2, 2 belong to a triangle with 3 edges. If you print the partner list of each guest, 6 lines appear. Print an edge only at the moment when it is made, or only if `u < v`.

> [!watch] The same pair twice
> Guest 1 has been served and still stands in the queue with 0. Guest 2 needs a partner and takes 1 again. The edge 1–2 is then there twice. Remove the served guest completely, and test each partner for a remaining number above 0.

> [!watch] Trusting a pattern that was tested only for even `n`
> Many regular shapes work only for one parity. Test at least all `n` up to 10 with a checker.

### Check yourself

**1. Compute by hand.** Is 4, 3, 2, 2, 1 possible?

<details class="answer">
<summary>Answer</summary>

`2 1 1 0`, then `0 0 0`. Yes, with 6 edges.

</details>

**2. Compute by hand.** Is 4, 4, 2, 2, 2 possible?

<details class="answer">
<summary>Answer</summary>

`3 1 1 1`, then `0 0 0`. Yes.

</details>

**3. Predict.** Can all degrees in a simple graph with `n ≥ 2` vertices be different?

<details class="answer">
<summary>Answer</summary>

No. The values 0 to `n − 1` would all occur. But whoever knows everyone knows the one with 0, too.

</details>

**4. True or false.** If a list is possible, the list with every number replaced by `n − 1 − d` is possible as well.

<details class="answer">
<summary>Answer</summary>

True. It belongs to the complement graph: all handshakes that did not take place.

</details>

**5. Find the bug.** A program for connected graphs tests only that all degrees are at least 1.

<details class="answer">
<summary>Answer</summary>

1, 1, 1, 1 passes, but the graph consists of two separate pairs. The sum must be at least `2(n − 1) = 6`.

</details>

**6. What changes if.** the graph is directed, with given numbers of outgoing and incoming edges?

<details class="answer">
<summary>Answer</summary>

It is a two-group problem: each vertex on the left with its out-degree and on the right with its in-degree. A loop is a forbidden pair. A flow solves it.

</details>

**7. Explain it back.** Why does `x` have a neighbour `z` that `y` does not have?

<details class="answer">
<summary>Answer</summary>

`x` has more neighbours than `y`, and `v` is a neighbour of `y` but not of `x`. So among the others, `x` has at least two more than `y`. At most one of them can be `y` itself.

</details>

### Change one thing

Each pair may shake hands **up to twice**. Predict a method.

The greedy rule still works with a small change: serve the busiest guest, and let them shake hands with the others in turn, always with the one who still needs the most and has not yet been used twice. For safety, compare it with a flow or a brute force for small `n`: the exchange proof must be carried out again for the new rule.

### Quick recap

- The busiest first, with the next busiest as partners: Havel–Hakimi.
- The proof swaps two edges and keeps all degrees.
- Only yes or no: Erdős–Gallai with sorted degrees.
- Ask whether loops, double edges and several parts are allowed.
- Regular shapes and changes by exactly 1 reach most wanted numbers.
- Test a construction with a checker, and the word "impossible" with a full search.

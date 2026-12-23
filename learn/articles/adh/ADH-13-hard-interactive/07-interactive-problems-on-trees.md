---
id: ADH-13.07
title: "Interactive problems on trees"
level: L8
hard: true
prereqs: [ADH-13.06]
cues: ["interactive problems on trees", "hidden vertex in a tree", "centroid search", "distance queries on a tree", "reconstruct a tree", "diameter by queries", "heavy path query", "next vertex on the path"]
---

> [!story] The signposts in the park
> A park's paths form a tree with 100,000 junctions. A lost child waits at one of them. At any junction you may shout, and a helper answers "not here, take the path towards junction u", pointing along the one route to the child. How many shouts are needed?

Walking from junction to junction could take 100,000 shouts. Asking the middle of a path works on a straight line. On a tree there is no left and right. Is there a junction that plays the role of "middle"?

There is: the **centroid**, from [[TR-07]]. Removing it leaves no piece with more than half the junctions. One shout there names the piece to keep.

### The picture: a town square in the middle

> [!picture] Shouting from the main square
> From the right square, every street leads into a district holding at most half the town. A helper points down one street, and you forget the rest.
>
> | In the town | In the program |
> |---|---|
> | the square | the centroid of the candidates |
> | a street out of it | an edge from the centroid |
> | the district beyond | the branch behind that edge |
> | the helper's pointing | the reply |
> | forgetting the rest | removing all other vertices |

![A tree of ten vertices. The program asks vertex 3, then 7, then 9, and finds the token.](img/07.svg)

**Where the picture breaks.** A real town has loops. Here there is exactly one route between two points, and the method depends on that.

### The idea in plain words

Keep the set of vertices that could still hold the target. Find its centroid. Ask. Keep only the branch the reply names. The set halves each time.

### A tiny example by hand

The tree has ten vertices and the token sits at 9. Predict the first question.

{{trace: ADH-13/tree.trace.md}}

Vertex 3 is the first centroid, since every piece left by removing it has at most 5 vertices. Three questions finish the search. The tables below show the rest of the lesson.

> [!pause] After the reply "towards 6", which vertices are still possible?
> <details class="answer">
> <summary>The branch behind edge 3 to 6</summary>
>
> 6, 7, 8, 9 and 10.
>
> </details>

### The precise version

1. All vertices are alive.
2. Compute subtree sizes among alive vertices from any alive vertex.
3. Walk into a child holding more than half. When none does, you are at the centroid `c`.
4. If only one vertex is alive, report it. Otherwise ask `c`.
5. If the reply is "found", report `c`. If it is neighbour `t`, keep only alive vertices in the component of `t` after deleting `c`.

{{code: ADH-13/centroid.hpp region=centroid}}

{{code: ADH-13/centroid.teach.cpp region=solve}}

### Why it works

> [!why] One sentence
> The target's route from the centroid starts along the edge the reply names, so the target lies in that branch, which holds at most half the alive vertices.

**Invariant.** The alive set is connected and contains the target. The reply names the first edge of the path from `c` to the target. Because a tree has one path between two vertices, the target is in the component reached through that edge. That component, restricted to alive vertices, is still connected.

**Halving.** By the choice of centroid, each component of the alive set minus `c` has at most half of it. After `q` questions at most `n / 2^q` vertices remain. When one remains, no question is needed. So there are at most `⌊log₂ n⌋` questions. For `n = 100,000` that is 16.

**Cost.** Each round walks the alive set, which halves, so the total work is `O(n)`.

> [!pause] On a path of 7 vertices, which vertex is asked first?
> <details class="answer">
> <summary>The middle</summary>
>
> Vertex 4. On a path the centroid search is binary search.
>
> </details>

### The second picture: the family tree and the common ancestor

> [!picture] Where two branches of a family split
> Two cousins know their own generation number and how many steps separate them. From that alone, you can say which ancestor they share.
>
> | In the family | In the tree |
> |---|---|
> | generation number | depth from the root |
> | steps between cousins | `dist(u, w)` |
> | shared ancestor's generation | `(depth u + depth w - dist) / 2` |

**Where the picture breaks.** Families can marry between branches. A tree cannot.

### Example problem E1: the longest path

> **Problem (interactive).** A hidden tree of `n` vertices. `? a b` returns their distance. Find the diameter with at most `2n - 2` questions.

Two sweeps work, the same as with BFS on a known tree ([[TR-01]]). Ask the distances from vertex 1 to all others. The farthest vertex is one end of a longest path. Ask the distances from it. The largest reply is the diameter.

{{code: ADH-13/diameter.teach.cpp region=solve}}

### Example problem E2: rebuild the whole tree

> **Problem (interactive).** A hidden tree rooted at 1, each vertex with at most 2 children. Recover every parent with `? a b`.

Asking all pairs costs `n(n-1)/2`. Use depths. Ask `dist(1, v)` for every `v`, then place vertices in order of depth, so every ancestor is already placed.

To place `u`, start at the root and follow the **heavy path**, always the child with the biggest subtree, to a leaf `w`. One question, `dist(u, w)`, tells the depth where `u`'s route leaves this path:

`branch = (depth[u] + depth[w] - dist(u, w)) / 2`.

If `branch = depth[u] - 1`, the vertex at that depth is `u`'s parent. Otherwise `u` lies deeper, under a child of that vertex that is **not** on the heavy path. Try those children, one heavy path each.

{{code: ADH-13/rebuild.hpp region=rebuild}}

**Why few questions.** Every time the search steps off a heavy path, the subtree size at least halves. So there are at most `⌊log₂ n⌋` steps off. With at most `Δ` children, each step costs at most `Δ - 1` questions. That gives `O(Δ n log n)` in all. The trace's last table shows 5,630 questions for a complete tree of 1,023 vertices, against 522,753 pairs.

The method needs small degrees. On a star, each new leaf tries every earlier one, and the cost returns to `n²/2`.

### What it costs

Centroid search: `⌊log₂ n⌋` questions, `O(n)` time. Rebuild: `O(Δ n log n)` questions and `O(n²)` program time as written, since subtree sizes are recomputed for every vertex. For `n = 1000` that is fine.

### Example problem E3: the reply is a distance

A variant replies with `dist(v, target)` instead of a neighbour. One reply leaves a whole **layer** of vertices at that distance, not one branch. Asking the centroid then does not halve. Ask a leaf first, to fix a depth, and narrow by layers. The halving proof does not carry over, so check the question count before coding.

### Example problem E4: the judge only says which side

Suppose you may only point at an **edge**, and the reply says which of its two ends is nearer the target. Each question removes one side of the edge. Choose the edge whose larger side is smallest.

On a path this is binary search. On a star with 100 leaves, every edge cuts off one leaf, so the judge can force 100 questions. No clever order helps, because each reply "towards the centre" removes only one candidate. A vertex question finished the same star in one.

The general bound depends on the largest degree `Δ`. In a tree there is always an edge whose larger side holds at most about `(1 - 1/Δ)` of the vertices. So the number of questions is of order `Δ log n`. Small degree keeps this useful. Large degree does not.

Before designing, write down what one reply removes in the worst case. That single line often decides between a centroid, an edge split and a completely different plan.

### Worked example: "is it below this vertex?"

A tree is rooted, and a question names a vertex `v`. The reply says whether the target lies in the subtree of `v`. Which vertex should you ask about?

If `s` of the `n` remaining candidates lie below `v`, then `s` or `n - s` remain. So take the vertex whose number is nearest to `n / 2`. After each reply, recompute the numbers for the candidates only.

- **Path of 8 vertices.** Some vertex has exactly 4 below it, counting itself. That is binary search, with 3 questions.
- **At most two children each.** Walk from the root to the heavier child until at most two thirds of the vertices remain. Then there is still about one third there. So each reply removes about a third at least. For 1000 vertices about 18 questions are enough.
- **Star with 100 leaves.** Every subtree has one vertex. A "no" removes a single candidate, and up to 100 questions are needed.

So the limit in the statement tells you about the shape. If it promises few questions, look for a bound on the number of children. If none is given, the reply must contain more than yes or no, as with the neighbour reply in this lesson.

### Where the picture breaks

> [!picture] Limits of the signposts
> | The story suggests | What is true |
> |---|---|
> | a pointing helper is always there | the reply must give a direction |
> | any graph works | loops give several routes |
> | the square is obvious | the centroid must be recomputed |

### Mistakes and misconceptions

> [!watch] Always asking the root
> On a path of 1,000 vertices, asking from one end walks along vertex by vertex: up to 999 questions. After each answer look at the vertices that are **left**, and ask their centroid. Then half of them go each time, 9 questions in all.

> [!watch] Keeping the side you came from
> After the reply `t`, keep only the component of `t` after removing `c`, not the whole tree on that side.

> [!watch] Keeping the vertex you have just asked
> Two vertices are left, and the answer is "towards the other one". If the asked vertex stays in the set, you ask it again and again. When the reply is a direction, this vertex is not the target: remove it.

> [!watch] Starting the second sweep at the wrong vertex
> From 1 the farthest vertex is 8, at distance 5. The longest path runs from 8 to 9 and has the length 7. If you measure from 1 again, you find only 5. The second sweep must begin at the vertex found **first**.

> [!watch] Inserting the vertices in any order
> You insert `w` before its ancestor `u`. The place where `w` branches off is then not in the tree yet, and `w` is hung too high. Sort all vertices by their distance from the root first.

> [!watch] Dividing an odd number in the branch formula
> `depth[u] + depth[w] - dist` is always even for true replies. An odd value means the replies were read out of step.

> [!watch] Rebuilding a star
> The rebuilding walks down from the root and asks at each vertex which branch is right. In a star with 1,000 leaves the root has 999 branches, and each new leaf must be compared with all of them. Look for a limit on the degree before you choose this method.

### Check yourself

**1.** How many centroid questions can a tree of 1,000 vertices need?

<details class="answer">
<summary>Floor of log</summary>

At most 9: 1000, 500, 250, … 1, where each centroid itself also leaves the set.

</details>

**2.** `depth u = 5`, `depth w = 7`, `dist = 6`. Where do they split?

<details class="answer">
<summary>Apply the formula</summary>

`(5 + 7 - 6)/2 = 3`.

</details>

**3.** True or false: the centroid is always the middle of the longest path.

<details class="answer">
<summary>Think of a broom</summary>

False. A long handle with many bristles has its centroid near the bristles.

</details>

**4.** For a star of 100 vertices, how many centroid questions?

<details class="answer">
<summary>Ask the hub</summary>

One. The centre is the centroid, and the answer names the leaf.

</details>

**5.** What changes if edges have weights and distance replies are weighted?

<details class="answer">
<summary>Depths are no longer counts</summary>

Sort by weighted depth, and find the vertex on the path by comparing distances from the root.

</details>

**6.** Why is one question enough to locate the branch on a heavy path?

<details class="answer">
<summary>Three distances fix a meeting point</summary>

From the depths of `u` and `w` and their distance you compute the depth of the common ancestor: `(depth u + depth w − dist)/2`. On the heavy path there is exactly one vertex with this depth.

</details>

**7.** Which fits "tree known, find the hidden vertex, 20 questions, n = 10^5"?

<details class="answer">
<summary>Halving a tree</summary>

Centroid search: each question at least halves the set of candidates, and `2^17 > 10^5`, so about 16 or 17 questions are enough. Asking along a path could need thousands.

</details>

### Variants and extensions

Change one thing: the judge is adaptive and may move the target, but only if consistent with earlier replies. The halving still holds, because the judge can keep at most the largest branch. If the target really walks each turn, you are back to the game of [[ADH-13.05]].

### Quick recap

- A centroid plays the part of the middle on a tree.
- A direction reply halves the candidates.
- Depths and one distance give the branching point.
- Heavy paths keep the number of turns logarithmic.

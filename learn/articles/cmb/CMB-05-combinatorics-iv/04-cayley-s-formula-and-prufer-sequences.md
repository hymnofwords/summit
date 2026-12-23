---
id: CMB-05.04
title: "Cayley's formula and Prüfer sequences"
level: L6
hard: true
prereqs: [CMB-05.03]
cues: ["count labelled trees", "Cayley formula", "Prufer sequence", "tree from a degree sequence", "trees containing a given forest", "random labelled tree"]
---

> [!story] Wiring the villages
> Seven villages, labelled 1 to 7, must be joined by cables with no loops and no village left out. Every cable layout is a tree. How many layouts exist?
>
> Try a smaller case by hand. With 3 villages there are 3 layouts. With 4 there are 16. With 5, guessing is painful. There is a formula, $n^{n-2}$, and its proof gives a short code for every tree.

A sum over all trees is hopeless to enumerate. A **bijection** turns it into something trivial: a list of numbers that you can count in your head. A bijection is a perfect two-way matching between two sets, as with the coat tickets of [[CMB-01.05]].

### The picture: pruning a garden

> [!picture] Snip the smallest leaf and write down its neighbour
> A gardener has a labelled tree. A **leaf** is a village with one cable. Repeatedly the gardener cuts off the leaf with the smallest label and writes down the label of the village it hung from. They stop when two villages remain.
>
> | In the garden | In the code |
> |---|---|
> | a village | a vertex with a label |
> | a village with one cable | a leaf |
> | the written note | one entry of the sequence |
> | the two villages left at the end | the last edge, never written |
> | replaying the notes | decoding the tree |

This extends the coat-check tickets: here each coat is a whole tree and each ticket is a short list of numbers.

**Where the picture breaks.** A real garden has no smallest branch; the labels and the tie rule are essential. Without labels there is no code, and counting unlabelled trees is a much harder problem.

### The idea in plain words

Each removed leaf records the neighbour it was attached to. A tree on $n$ vertices has $n - 1$ edges, and we write $n - 2$ notes. Those notes are enough to rebuild the whole tree. Every list of $n-2$ labels, chosen freely, rebuilds exactly one tree. So the number of trees equals the number of lists, $n^{n-2}$.

![The tree for code 5 3 5 2 3: vertex 5 joins 1, 6 and 2; vertex 3 joins 2, 4 and 7.](img/04.svg)

### A tiny example by hand: decoding

The code is `5 3 5 2 3` with $n = 7$. A vertex that appears $c$ times in the code has $c + 1$ cables. So vertex 5 has 3, and vertex 1 has 1.

> [!pause] Predict the first cable
> Which vertices are leaves at the start, and which cable is added first?
>
> <details class="answer">
> <summary>Smallest absent label</summary>
>
> The leaves are 1, 4, 6 and 7, the labels not in the code. The smallest is 1, so the first cable is 1 to 5.
>
> </details>

{{trace: CMB-05/04.trace.md}}

The last edge joins the two vertices still having one cable. The label $n$ is never removed, so it is always one of them.

### The precise version

**Encode.** Repeat $n - 2$ times: remove the leaf with the smallest label and write its neighbour's label. The result is the **Prüfer sequence**.

**Decode.** Let $\deg v = 1 + (\text{occurrences of } v \text{ in the code})$. For each code entry $p$ in order:

1. Take the smallest vertex with degree 1.
2. Join it to $p$.
3. Reduce both degrees by one.

At the end two vertices have degree 1. Join them.

The naive search for the smallest leaf costs $O(n)$ per step. A pointer that only moves forward does better. A new leaf can appear only at $p$. If $p$ is smaller than the pointer, it is the next leaf at once. Otherwise advance the pointer. The pointer never goes back, so the whole decoding is $O(n)$.

{{code: CMB-05/prufer.hpp region=decode}}

{{code: CMB-05/prufer.hpp region=encode}}

### Cayley's formula

**Theorem.** The number of trees on $n \ge 2$ labelled vertices is $n^{n-2}$.

> [!why] A bijection with words
> Codes and trees match one to one, and there are $n^{n-2}$ codes.

**What is being proved.** Decoding sends each word of length $n-2$ over $n$ letters to a tree, and encoding is its inverse.

**Decode gives a tree.** Every step joins a vertex of degree 1 to $p$ and retires it. A retired vertex is never chosen again. Each new edge therefore attaches a fresh vertex that has no other future edge, so no cycle can form when you read the steps backwards. After $n-2$ steps and the last edge there are $n-1$ edges and no cycle, which means a tree.

**Encode undoes decode.** In the decoded tree, the first removed leaf is the smallest vertex absent from the code. That is exactly the vertex that decoding joined first. Removing it leaves the tree of the shorter code, so induction on $n$ finishes the job.

**Start of induction.** For $n = 2$ the code is empty and there is one tree.

**Check.** For $n = 3$ there are three words, `1`, `2`, `3`. Each is a path with that vertex in the middle.

### Degrees come for free

Vertex $v$ appears $\deg v - 1$ times. So the number of trees with degrees $d_1, \ldots, d_n$ (all at least 1, with sum $2n - 2$) is the number of words with those letter counts:

$$\frac{(n-2)!}{(d_1-1)!\,(d_2-1)!\cdots(d_n-1)!}.$$

In words: arrange the letters, forgetting the order among equal ones. For degrees $3,1,1,1$ there is one tree, a star. For $2,2,1,1$ there are two paths.

### Example problem E1: the pre-laid cables

> Seven villages. Cables $1$–$2$, $3$–$4$ and $5$–$6$ are already in the ground, and vertex 7 has none. You must add cables until the result is one tree. In how many ways?

**First attempt.** Count all $7^5$ trees and test each. That works for 7 and fails for 100.

**Observation.** The given cables split the villages into blobs. Here the blob sizes are 2, 2, 2 and 1. A tree on the blobs, expanded back, is what you add. An edge between blobs $i$ and $j$ can use any of $s_i s_j$ village pairs.

**The count.** With $c$ blobs, a blob of degree $d$ in the blob tree contributes $s^{d}$ choices of endpoints. Summing over blob trees with the degree formula, the multinomial theorem gives

$$\text{ways} = n^{c-2} \prod_{i=1}^{c} s_i.$$

In words: $n$ to the power of blobs minus two, times every blob size. For the villages, $c = 4$, so $7^2 \cdot 8 = 392$.

{{code: CMB-05/forest.hpp region=forest}}

The code finds blobs with union–find. A cable that closes a cycle means no tree can contain all of them. When only one blob remains, the answer is 1, and the formula's $n^{-1}$ must not be computed. The program was checked against every possible edge subset for $n \le 6$.

**Proof sketch of the formula.** The number of trees on $c$ blobs with blob degrees $d_i$ is $\binom{c-2}{d_1-1, \ldots, d_c-1}$. Each gives $\prod s_i^{d_i}$ village choices. Write $s_i^{d_i} = s_i \cdot s_i^{d_i-1}$. Summing over all degree choices is the multinomial expansion of $(s_1 + \cdots + s_c)^{c-2} = n^{c-2}$, times $\prod s_i$.

### More things the code proves

**Rooted forests.** The number of forests on $n$ labelled vertices with $k$ trees, with a chosen set of $k$ roots, is $k\,n^{n-k-1}$. With $n = 4$ and $k = 2$ that is 8. It follows from the blob formula: glue the $k$ roots to a new vertex. This fact is used in [[CMB-05.05]].

**Random trees.** A uniformly random labelled tree is one random word decoded. That is the standard way to build stress tests for tree algorithms.

**Spanning trees of other graphs.** $n^{n-2}$ is the complete graph. A general graph needs the matrix-tree theorem, which is beyond this article.

> [!pause] Recap
> Code letters are neighbours of removed leaves. Count letters to get degrees. What is the degree of vertex 2 in code `5 3 5 2 3`?
>
> <details class="answer">
> <summary>One more than the count</summary>
>
> 2 appears once, so its degree is 2.
>
> </details>

### A second picture: islands and docks

> [!picture] Bridging islands that already have paths
> Treat each blob of pre-laid cables as an island. A bridge may land at any village (dock) on the island.
>
> | At sea | In the formula |
> |---|---|
> | an island | a blob of size $s_i$ |
> | joining all islands with no loop of bridges | a tree on the $c$ blobs |
> | choosing the two docks of a bridge | a factor $s_i s_j$ |
> | an island with $d$ bridges | a factor $s_i^{d}$ |
>
> **Where the picture breaks:** paths inside an island are fixed here. If you could also remove laid cables, the islands would not be given.

Try two islands of sizes 2 and 3. One bridge is needed and it can use $2 \cdot 3 = 6$ dock pairs. The formula agrees: $5^{0} \cdot 2 \cdot 3 = 6$.

### Counting trees by their number of leaves

The code also answers "how many trees on $n$ vertices have exactly $k$ leaves?" A leaf is a label that never appears. So choose the $k$ absent labels, then write a word of length $n-2$ using **every** one of the other $n-k$ labels. That is an onto count:

$$\binom{n}{k} (n-k)!\; S(n-2,\, n-k),$$

where $S$ is the second-kind Stirling number of [[CMB-05.06]]. For $n = 5$ this gives 60 trees with two leaves (the paths), 60 with three and 5 with four (the stars). They add to 125, and listing all words confirms each number.

### What it costs

Decoding and encoding are $O(n)$. The forest count is $O(n \log n)$ with a small factor for union–find and one power. The value $n^{n-2}$ overflows 64 bits at $n = 18$, so compute it modulo a number.

If a formula and the code disagree, test with $n = 3$: there are exactly 3 trees, and their codes are the words `1`, `2` and `3`. Each word names the middle vertex, which has two cables.

### Where the picture breaks

The gardener depends on labels. In an unlabelled tree, many labelled versions are the same shape, and dividing by $n!$ fails because of symmetry, just as in [[CMB-05.01]]. Counting unlabelled trees needs orbit methods and is not covered here.

### Mistakes and misconceptions

> [!watch] Removing the wrong leaf
> Picking the largest leaf for code `2 3` gives edges 4–2, 2–3, 1–3 instead of 1–2, 2–3, 3–4.

> [!watch] Writing down the leaf instead of its neighbour
> The code should tell where each removed leaf was attached. If you write the leaf itself, you get only the order of removal, and trees with different shapes give the same list. Write the neighbour, and leaves never appear.

> [!watch] One entry too many
> A tree with 7 vertices has 6 edges, but the code has 5 entries. When two vertices are left, their edge needs no note. With `n - 1` entries you would count `n^(n-1)` codes, 7 times too many trees.

> [!watch] Using the formula for a single vertex
> For `n = 1` the exponent is −1. A power function with a loop returns 1 by luck, another one never ends. There is exactly one tree with one vertex. Treat `n = 1` before the formula.

> [!watch] Forgetting the sizes of the pre-laid groups
> A cable to a group may end at any of its members. If some cables are already laid, each group brings its size as a factor. In the example the formula without these factors gives 49, the truth is 392.

> [!watch] Moving the pointer backwards
> A new leaf below the pointer is handled at once. Scanning again from 1 costs $O(n^2)$.

> [!watch] Not testing the sum of the degrees
> A tree with `n` vertices has the degree sum `2n - 2`. For the degrees 2, 2, 2 and `n = 3` the sum is 6 and not 4: that would be a ring. The formula still returns a number or a fraction. Test the sum first, and answer 0.

### Check yourself

**1. Compute.** Trees on 5 labelled vertices?

<details class="answer">
<summary>Exponent is three</summary>

`5^3 = 125`: a code of three entries, five labels for each.

</details>

**2. Predict.** What tree does the code `4 4` give?

<details class="answer">
<summary>One letter twice</summary>

A star with centre 4: cables 1–4, 2–4, 3–4.

</details>

**3. Decode.** What tree does `2 3` give?

<details class="answer">
<summary>Leaves are 1 and 4</summary>

The path 1–2–3–4: leaf 1 goes to 2, then leaf 2 to 3, and 3–4 is left over.

</details>

**4. Count.** Trees on 5 vertices where vertex 5 is a leaf?

<details class="answer">
<summary>Ban one letter</summary>

5 never appears in the code, so there are $4^3 = 64$.

</details>

**5. What changes if** vertex 5 must have degree 4 among 5 vertices?

<details class="answer">
<summary>Code is one letter</summary>

The code is `5 5 5`, so there is exactly one tree, the star.

</details>

**6. Find the bug.** A solver outputs $n^{c-2}$ for the forest problem.

<details class="answer">
<summary>Endpoints</summary>

It forgets which village in each blob the cable lands on. Multiply by every blob size.

</details>

**7. Explain it back.** Why is a Prüfer word always decodable?

<details class="answer">
<summary>Counting degrees</summary>

A leaf exists at every step, because the remaining degrees sum to less than twice the number of remaining vertices.

</details>

**Change one thing.** Require vertex $n$ to be a leaf. The letter $n$ may no longer appear, so the count becomes $(n-1)^{n-2}$. For $n = 5$ this is 64.

### Book shelf for this lesson

[[book:CPH:224|CPH, "Cayley's formula" (pp. 214–215)]] and [[book:GCP:181|GCP §11.2.5 (p. 170)]] introduce Prüfer codes. [[book:GFO:94|GFO §3.12 (p. 89)]] proves $n^{n-2}$ a second way, through generating functions.

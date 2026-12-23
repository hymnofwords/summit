---
id: CMB-05.05
title: "Counting functional graphs and permutations by cycle type"
level: L6
hard: true
prereqs: [CMB-05.04]
cues: ["count functions by their cycles", "functional graph", "cycle type", "permutations with cycle lengths in a set", "every node has one outgoing edge", "count mappings with no fixed points"]
---

> [!story] The secret-friend machine
> Each of $n$ pupils writes down one pupil's name, possibly their own. Draw an arrow from each pupil to the name written. There are $n^n$ possible sheets. A teacher wants to know in how many sheets the arrows form a single connected group, or contain no cycle of length 1.
>
> With $n = 500$ you cannot try any of them. You must count by shape.

A rule that sends each element of a set to one element of the same set is a **function** on the set. Its picture, one outgoing arrow per vertex, is a **functional graph**. To count them by shape, we first need to know what shapes exist.

### The picture: roundabouts with side roads

> [!picture] Every car keeps driving, so it ends on a roundabout
> Each town has one road out. Start anywhere and keep driving. Since towns are finite, you eventually repeat a town, and from then on you loop. Every journey ends on a roundabout, and the other roads pour into the roundabouts as side roads.
>
> | On the roads | In the function |
> |---|---|
> | a town | an element |
> | the one road out of a town | $f(x)$ |
> | a roundabout | a cycle |
> | the side roads into a roundabout town | a tree pointing toward the cycle |
> | roundabouts with side roads | one connected component |

This extends the family-tree picture of rooted trees: each cycle town is the head of its own tree.

**Where the picture breaks.** A real road network lets you turn back. Here a road has one direction and a town has only one exit. Without that rule, the structure is an ordinary graph with no such tidy shape.

### The idea in plain words

Split every function into two independent parts. First, which vertices lie on cycles, and how they are permuted among themselves. Second, how all other vertices hang in trees rooted at those cycle vertices. Count the parts separately, multiply, and add over the number of cycle vertices.

![One arrow out of each vertex gives cycles with trees pointing in.](img/05.svg)

### A tiny example by hand

Let $n = 4$. Pick $c$, the number of vertices on cycles. Choose them, arrange them into cycles in $c!$ ways, then hang the other vertices as a forest rooted at those $c$.

> [!pause] Predict
> How many of the 256 functions on 4 elements have exactly one vertex on a cycle?
>
> <details class="answer">
> <summary>One root, everyone else points toward it</summary>
>
> Choose the root in 4 ways. The rest form a tree hanging from it: there are $4^2 = 16$ rooted trees per root. So 64.
>
> </details>

{{trace: CMB-05/05.trace.md}}

The rows add to $4^4$, which is a check that nothing was missed or counted twice. A brute force over all functions gives the same four numbers.

### The precise version

**Forests on chosen roots.** From [[CMB-05.04]], forests on $n$ labelled vertices with $c$ chosen roots number $c\,n^{n-c-1}$ for $c < n$, and 1 for $c = n$.

**Functions with exactly $c$ cyclic vertices:**

$$\binom{n}{c} \cdot c! \cdot c\, n^{n-c-1} = \frac{n!}{(n-c)!}\, c\, n^{n-c-1}.$$

In words: choose the cycle vertices, permute them, and grow the side roads.

Summing over $c$ recovers $n^n$, a famous identity that now needs no algebra.

**Permutations by cycle type.** A **cycle type** says how many cycles of each length a permutation has. With $c_L$ cycles of length $L$ and $\sum L c_L = n$, the number of such permutations is

$$\frac{n!}{\prod_{L} L^{c_L}\; c_L!}.$$

In words: write the $n$ items in a row and cut it into blocks of the required lengths. Each cycle can be started at any of its $L$ items, and equal-length cycles can be swapped. Divide by both kinds of repetition.

{{code: CMB-05/cycles.hpp region=type}}

For four items with two 2-cycles this is $24/(2^2 \cdot 2!) = 3$.

### Restricting the cycle lengths

Many questions allow only certain lengths: no fixed points, only cycles of length at most 2, only odd ones. Count permutations first. Let $P(m)$ count permutations of $m$ items whose cycle lengths are all allowed. Look at the cycle holding the first item. If it has length $L$, choose its other members in order:

$$P(m) = \sum_{L \text{ allowed}} (m-1)(m-2)\cdots(m-L+1)\; P(m-L), \qquad P(0) = 1.$$

In words: the first item's cycle takes $L - 1$ partners in order, and the rest is a smaller problem.

{{code: CMB-05/cycles.hpp region=allowed}}

With lengths at most 2 and $m = 4$, $P = 10$: the identity, six swaps and three double swaps.

To count **functions** whose cycles all have allowed lengths, replace $c!$ in the formula above by $P(c)$. The trees do not care.

{{code: CMB-05/cycles.hpp region=functions}}

### Why it works

> [!why] A function is a permutation with trees attached
> The cycle vertices are exactly those reached after many steps, and $f$ permutes them.

**What is being proved.** The map from a function to the pair (permutation of the cycle set $C$, forest rooted at $C$) is a bijection.

**Forward.** Let $C$ be the set of vertices lying on cycles. Applying $f$ keeps a cycle vertex on its cycle, so $f$ restricted to $C$ is a permutation. For each other vertex, keep the single arrow $x \to f(x)$. Following arrows from $x$ must reach $C$, because the set is finite, and it cannot cycle without entering $C$. So these arrows form a forest whose roots are exactly $C$.

**Back.** Given $C$, a permutation on it and a forest rooted at $C$, define $f$ by the permutation on $C$ and by the parent arrow elsewhere. Its cycles are those of the permutation, and no new ones, because forest arrows only move toward roots.

**The two maps undo each other,** so the count is the product of independent choices.

**Check.** For $n=4$, $c=4$ the forests are trivial and the 24 permutations appear.

> [!pause] Recap
> Choose the cycle set, permute it, hang trees. What changes if no vertex may point to itself?
>
> <details class="answer">
> <summary>Only the permutation</summary>
>
> Cycles of length 1 are forbidden, so replace $c!$ by the derangement count of $c$. The tree part is untouched.
>
> </details>

### A second picture: pointing in a room

> [!picture] Everyone points at someone
> Ask a room of people to point at one person each, themselves included. Then start at anyone and follow the pointing fingers.
>
> | In the room | In the function |
> |---|---|
> | a finger | the value $f(x)$ |
> | a ring of people you keep walking round | a cycle |
> | someone pointing at themselves | a cycle of length 1 |
> | a queue of fingers leading into a ring | a tree path |
>
> **Where the picture breaks:** in a real room nobody can point at two people, which matches. But real people could change their minds, and a function cannot.

### The five cycle types of four items

It is worth checking the type formula against a full list once. These are all the shapes a permutation of four items can take.

| Cycle lengths | Formula | Count |
|---|---|---:|
| 1, 1, 1, 1 | $24 / (1^4 \cdot 4!)$ | 1 |
| 2, 1, 1 | $24 / (2 \cdot 1^2 \cdot 2!)$ | 6 |
| 2, 2 | $24 / (2^2 \cdot 2!)$ | 3 |
| 3, 1 | $24 / (3 \cdot 1)$ | 8 |
| 4 | $24 / 4$ | 6 |

The counts add to 24, and listing the permutations gives the same numbers. A table like this is the fastest test for your own `of_cycle_type` code.

### What it costs

$P$ takes $O(n^2)$. The sum over $c$ takes $O(n \log n)$ with fast powers, after factorials. At $n = 5000$ that is about 12.5 million simple steps. All numbers are modulo $10^9 + 7$. The values $n^n$ pass 64 bits at $n = 16$, so never compute them exactly.

### Example problem E1: the one-group sheet

> $n$ pupils each write one name. In how many sheets is the arrow picture **connected**?

**First attempt.** Count all sheets and subtract disconnected ones. That needs a recursion over group sizes and is the slow route.

**Observation.** A connected functional graph has exactly one cycle. So the permutation on the cycle set must be a single $c$-cycle. There are $(c-1)!$ of those instead of $c!$.

$$\text{connected}(n) = \sum_{c=1}^{n} \binom{n}{c} (c-1)! \cdot c\, n^{n-c-1}$$

(with the last term $c = n$ read as $(n-1)!$). For $n = 4$ it gives 142, and a brute force over all 256 functions agrees.

**Why $(c-1)!$.** A cycle on $c$ labelled items can be written starting from any item. Fix the smallest first; the rest come in $(c-1)!$ orders.

### Example problem E2: machines that settle

> Count functions on $n$ elements where every element eventually **stays** at one value.

Staying means every cycle has length 1. So the permutation on $C$ is the identity, one way. The count is $\sum_c \binom{n}{c}\, c\, n^{n-c-1}$. For $n = 3$ this gives 16, which equals $(n+1)^{n-1}$, the number of rooted forests on 3 vertices. That is no accident: a function with only fixed points is a rooted forest, with each root marked by a self-loop.

### Involutions

An **involution** is a function with $f(f(x)) = x$. It must be a permutation whose cycles have length 1 or 2. Use `allowed` with lengths 1 and 2 on all $n$ items: for $n = 4$ there are 10. No trees are possible, because a tree vertex never returns to itself.

### Reading a statement for shape

"Every node has exactly one outgoing edge" means a functional graph. "Every node has at most one incoming and one outgoing edge" means paths and cycles. "The rule is reversible" means a permutation. "Repeated use of the rule" asks about cycle lengths, and binary lifting or cycle finding answers queries about a particular one, as in [[GR-07]].

For a quick test of any such count, take $n = 2$. There are four functions: two constant ones, the identity and the swap, and you can check each by eye.

### Where the picture breaks

The roundabout picture is about a single function. If the arrows may change between steps, the structure is gone. And if vertices are unlabelled, many sheets look alike and these counts no longer apply: that returns to the symmetry methods of [[CMB-05.01]].

### Mistakes and misconceptions

> [!watch] Using $n^{n-c}$ for the forests
> For $n = 4$, $c = 1$ this gives 64 trees per root instead of 16.

> [!watch] Treating $c = n$ like the rest
> $c\, n^{n-c-1}$ becomes $n \cdot n^{-1}$. Handle it as 1.

> [!watch] Using `c!` for a single cycle
> Three vertices have `3! = 6` permutations, but only 2 of them are one ring. The others contain fixed points and belong to several components. For **connected** graphs use `(c - 1)!`.

> [!watch] Forgetting equal-length swaps
> Two 2-cycles on four items: dividing by $2^2$ only gives 6 instead of 3.

> [!watch] Forgetting that a cycle can be turned
> Two cycles of length 2 on four items: `4! / 2! = 12` counts (1 2) and (2 1) separately. Each cycle of length `L` can be written from `L` starting points. So divide by `2 · 2` as well: 3.

> [!watch] Asking for a cycle length outside a cycle
> In a functional graph, 1 → 2 → 3 → 2: vertex 1 leads into the cycle, but does not lie on it. If the condition "allowed length" is tested for 1 as well, valid graphs are lost. Test only the vertices on cycles.

> [!watch] Computing powers in floating point
> $n^{n-c-1}$ must be exact modulo a prime. `pow` from the maths library rounds.

### Check yourself

**1. Compute.** How many functions on 3 elements have no fixed point?

<details class="answer">
<summary>Two choices each</summary>

`2^3 = 8`: each element has two targets other than itself.

</details>

**2. Predict.** Permutations of 5 items with one 3-cycle and one 2-cycle?

<details class="answer">
<summary>Divide by 3 and 2</summary>

$120/(3 \cdot 2) = 20$.

</details>

**3. Explain.** Why can a connected functional graph not have two cycles?

<details class="answer">
<summary>One exit</summary>

Each vertex has one path forward, which ends in one cycle. A link between two such areas would give some vertex two exits.

</details>

**4. Find the bug.** The `allowed` loop keeps `partners *= (m - len + 1)`.

<details class="answer">
<summary>Start value</summary>

The partners of the first item are $(m-1)(m-2)\cdots(m-L+1)$. The factor added after length $L$ is $m-L$.

</details>

**5. What changes if** all cycles must have even length?

<details class="answer">
<summary>Only the flags</summary>

Set `allowed` to true for even lengths only. For odd `c` the count is then 0 by itself, because even numbers never add up to an odd one.

</details>

**6. Which technique?** "Count rules where applying the rule twice equals applying it once."

<details class="answer">
<summary>Idempotent</summary>

Every element points to a fixed point or is one. Choose the $k$ fixed points and send the rest there: $\binom{n}{k} k^{n-k}$.

</details>

**7. Explain it back.** Why is the answer to "all cycles length 1" the number of rooted forests?

<details class="answer">
<summary>Self-loops mark roots</summary>

Remove each self-loop and the arrows form a forest. Adding them back is unique.

</details>

**Change one thing.** Replace "all cycles have length 1" with "all cycles have length 2 or less". For 4 items, the permutation count $P$ rises from 1 to 10. That changes the weight of each $c$, not the method.

### Book shelf for this lesson

[[book:GFO:86|GFO §3.5 (p. 81)]] counts permutations by cycles with generating functions. The first-kind Stirling numbers, which count permutations by **number** of cycles only, come next in [[CMB-05.06]].

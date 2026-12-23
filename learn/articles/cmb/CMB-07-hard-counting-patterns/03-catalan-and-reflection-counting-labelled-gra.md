---
id: CMB-07.03
title: "Catalan numbers, reflection and labelled graphs"
level: L8
hard: false
prereqs: [CMB-07.02]
cues: ["Catalan numbers", "reflection principle", "labelled connected graphs", "Cayley formula", "exponential formula"]
---

> [!story] The careful cashier
> Fans buy tickets for 5 euros each. Half of them pay with a 5 note, half with a 10 note. The cash box is empty at the start. In how many orders can the fans come so that the cashier can always give change?
>
> And a very different question: an engineer connects `n` named stations with cables, each pair at most once. In how many of these networks can every station reach every other?

Both questions ask for the objects that **never** break. In both, it is easier to count the ones that do. You look for the exact place where they break for the first time, and rebuild the object from there.

### The picture: find the first failure

> [!picture] Cut at the first bad place
> All objects are easy to count. A bad object has a first bad place. This place says how to take it apart.
>
> | In the stories | In the mathematics |
> |---|---|
> | an order in which change runs out | a path that touches the level −1 |
> | exchanging 5 and 10 up to that moment | reflecting the first part of the path |
> | a network that falls apart | a graph with several components |
> | the part around station 1 | the component of vertex 1 |
> | the rest | any graph on the other vertices |

![A graph is the component of vertex 1 plus any graph on the rest](img/connected.svg)

### The idea in plain words

Good = all − bad. For paths, a mirror turns every bad path into a free path with another starting point, and free paths are binomial coefficients. For graphs, the part that contains vertex 1 is a smaller **connected** graph, and the rest is arbitrary. So the bad ones are counted with numbers that you already know.

### A tiny example by hand

{{trace: CMB-07/connected.trace.md}}

Of the 8 graphs with three vertices, 2 have vertex 1 alone, and 2 have it together with exactly one other. 4 are connected.

> [!pause] Predict first
> For 4 vertices there are 64 graphs. In how many is vertex 1 alone?
>
> <details class="answer">
> <summary>Answer</summary>
>
> 8. The other three vertices may form any graph.
>
> </details>

### The precise version: connected graphs

Let `G(n) = 2^(n(n−1)/2)` be the number of all graphs with `n` named vertices, and `C(n)` the number of connected ones. Then

`C(n) = G(n) − Σ for k = 1 … n − 1 of binom(n − 1, k − 1) · C(k) · G(n − k)`.

Here `k` is the size of the part with vertex 1. The other `k − 1` members are chosen from `n − 1`.

{{code: CMB-07/connected.teach.cpp region=solve}}

The values are 1, 1, 4, 38, 728, 26704 for `n = 1` to 6.

### Why it works

**In one breath.** Each graph has exactly one component that contains vertex 1.

**In more detail.** Sort all graphs by the size `k` of this component. For a fixed `k`: choose the other members, choose a connected graph on them, and choose any graph on the remaining `n − k` vertices. No edge runs between the two parts. Each graph arises exactly once. For `k = n` the graph is connected. Solve the equation for this term.

The name "vertex 1" is important. If you chose "any component", a graph with three components would be counted three times.

**Check on the tiny example.** `8 − binom(2,0)·1·2 − binom(2,1)·1·1 = 8 − 2 − 2 = 4`. ✓

### What it costs

`O(n²)`. For `n` up to 10^5, the exponential formula helps: a graph is a **set** of connected graphs. So `Σ G(n)x^n/n! = exp(Σ C(n)x^n/n!)`, and the connected ones are the coefficients of the logarithm ([[ALG-05.02]]). The recurrence above is this equation without series. It can also be evaluated by divide and conquer with NTT in `O(n log² n)`.

### Example problem E1: the stations

> **Problem.** Print the number of connected graphs on `n` named vertices, modulo `10^9 + 7`.
>
> Limits in the local tests: `n ≤ 6`.
>
> Example: `3` gives 4; `1` gives 1.

**From first reading to a plan.** The word "connected" is hard to check edge by edge, but easy to subtract. The vertices have names, so choosing members gives binomial coefficients.

**Testing.** All edge sets for `n ≤ 6` are generated (`2^15 = 32,768`) and tested with a search.

{{code: CMB-07/connected.contest.cpp region=snippet}}

### Catalan numbers and the mirror

Write +1 for a 5 note and −1 for a 10 note. We need paths with `n` steps up and `n` down that never reach −1.

**All paths:** `C(2n, n)`.

**Bad paths:** take a path that reaches −1. Reflect everything **up to the first visit** at the level −1. The start 0 becomes −2. The result is a path from −2 to 0, with `n + 1` steps up and `n − 1` down. Conversely, each path from −2 to 0 must cross −1, and reflecting it back gives a bad path. So there are `C(2n, n + 1)` of them.

**Good paths:** `C(2n, n) − C(2n, n + 1) = C(2n, n)/(n + 1)`. For `n = 3`: `20 − 15 = 5`.

**The general formula.** The paths with `N` steps from height `a ≥ 0` to height `b ≥ 0` that never reach −1: all paths from `a` to `b` minus all paths from `−2 − a` to `b`. As `paths(N, d) = C(N, (N + d)/2)`, if `N + d` is even, that is `paths(N, b − a) − paths(N, a + b + 2)`.

**Two walls.** If the path must stay strictly between the levels `−1` and `w`, reflect at both walls again and again. The terms alternate in sign, with shifts by multiples of `2(w + 1)`. There are about `N/w` nonzero terms, so this is fast for a wide corridor. For a narrow one, use a DP over the height with `O(N·w)`.

> [!pause] Quick check
> A path starts at height 1 and ends at height 0 after 3 steps, without reaching −1. How many are there?
>
> <details class="answer">
> <summary>Answer</summary>
>
> `paths(3, −1) − paths(3, 3) = C(3, 1) − C(3, 3) = 2`: down-up-down is `1, 0, 1, 0`, and up-down-down is `1, 2, 1, 0`. ✓
>
> </details>

**A second proof that also works for larger steps.** Take a circular sequence of whole numbers, none larger than 1, with the sum 1. Then exactly **one** starting point makes all partial sums positive. This is the **cycle lemma**. For `n + 1` ups and `n` downs there are `C(2n + 1, n)` sequences, and each group of `2n + 1` rotations contains one good one: `C(2n + 1, n)/(2n + 1)`, again the Catalan number. With steps of +1 and −2 the mirror fails, but the cycle lemma still applies.

**How to recognise Catalan numbers.** The recurrence `C(n + 1) = Σ C(i)·C(n − i)` says: a first or last element splits the object into two independent smaller ones. Bracket strings, binary trees with `n` inner vertices, triangulations of a polygon with `n + 2` corners, and stack orders all have this form.

### Trees with names

**Cayley's formula:** there are `n^(n−2)` trees with `n` named vertices. [[CMB-05.04]] proves it with Prüfer codes. The code contains each vertex `degree − 1` times. That gives more:

- **Given degrees:** `(n − 2)! / Π (d_i − 1)!` trees.
- **Rooted forests** on `n` vertices: `(n + 1)^(n−1)`. Add a vertex 0 and connect it to all roots: it is a tree with `n + 1` vertices.
- **Joining components.** There are `m` components with the sizes `s_1, …, s_m`. The number of ways to join them with `m − 1` edges to one connected graph is `n^(m−2) · s_1 · s_2 · … · s_m`. For three single vertices: `3^1·1 = 3`. ✓

### Other graph counts by the same idea

**All degrees even:** `2^((n−1)(n−2)/2)`. Draw any graph on the first `n − 1` vertices. The last vertex must be connected to exactly those with odd degree. Their number is even, so the last degree is even too.

**Acyclic directed graphs:** here you cannot take "the" first vertex, since several can have no incoming edge. Use inclusion–exclusion over the set of these: `a(n) = Σ for k ≥ 1 of (−1)^(k+1) · binom(n, k) · 2^(k(n−k)) · a(n − k)`. The values are 1, 3, 25, 543.

### Where the picture breaks

> [!picture] Where the stories differ
> "First failure" must be unique, and the parts must be independent.
>
> | The picture suggests | What is true |
> |---|---|
> | the mirror works for all steps | only for steps of ±1 with equal weight; a step of −2 can jump over the line |
> | the stations have names | for networks without names, use Burnside, [[CMB-07.01]] |
> | the rest is arbitrary | with a fixed number of **edges**, the number must be an additional index |
> | any vertex may play the part of vertex 1 | it must be the same one for all graphs |

### Mistakes and misconceptions

> [!watch] Reflecting the wrong part
> Reflect up to the first contact with the forbidden line `−1`, not with the line 0. Touching 0 is allowed.

> [!watch] Taking `C(n, k)` in place of `C(n − 1, k − 1)`
> Vertex 1 is already chosen. With `C(3, 1)·1·2` one would subtract 6 graphs for `n = 3`, instead of 2.

> [!watch] Subtracting `C(k)·C(n − k)`
> The rest need not be connected. For `n = 3`, `k = 1` the rest has two vertices and 2 graphs, only one of them connected.

> [!watch] Reducing the exponent modulo p
> `n(n − 1)/2` for `n = 10^5` is about `5·10^9`. It needs 64 bits. If it must be reduced, then modulo `p − 1`.

> [!watch] Dividing after the reduction
> For `n = 4`, `C(8, 4) = 70`, and `70 / 5 = 14`. Modulo 13, 70 becomes 5, and `5 / 5 = 1` happens to be right, since 14 is 1. Modulo 11 it is 4, and `4 / 5` is 0. Use `C(2n, n) − C(2n, n + 1)`, or the inverse.

> [!watch] Using a path formula when the parity is wrong
> For `N + d` odd there is no path at all. In integer division `(N + d)/2` still gives a number, and the program returns a wrong value.

> [!watch] Counting trees as `C(n(n−1)/2, n − 1)`
> That counts all sets of `n − 1` edges, also those with cycles. For `n = 4`: 20 sets, but 16 trees. The other four are triangles.

### Check yourself

**1. Compute by hand.** The number of connected graphs with 4 vertices.

<details class="answer">
<summary>Answer</summary>

`64 − 1·1·8 − 3·1·2 − 3·4·1 = 64 − 8 − 6 − 12 = 38`.

</details>

**2. Compute by hand.** In how many orders can 3 fans with a 5 note and 3 with a 10 note come?

<details class="answer">
<summary>Answer</summary>

5, the third Catalan number, if fans with the same note are not told apart. With named fans, `5·3!·3! = 180`.

</details>

**3. Predict.** How many trees on 4 named vertices are paths?

<details class="answer">
<summary>Answer</summary>

Degrees 2, 2, 1, 1: `2!/(1!·1!) = 2` for a fixed choice of the inner vertices, and 6 choices. 12. The other 4 of the 16 are stars.

</details>

**4. True or false.** Most graphs with many vertices are connected.

<details class="answer">
<summary>Answer</summary>

True. For `n = 6`: 26,704 of 32,768. The share tends to 1.

</details>

**5. Find the bug.** A learner counts paths from 0 to 0 in `2n` steps that never go **above** a height `h`, and subtracts `C(2n, n + h)`.

<details class="answer">
<summary>Answer</summary>

The forbidden line is `h + 1`. The reflected target is `2h + 2`, so subtract `C(2n, n + h + 1)`.

</details>

**6. What changes if.** you count connected graphs in which every vertex has an even degree?

<details class="answer">
<summary>Answer</summary>

Only `G(n)` changes, to `2^((n−1)(n−2)/2)`. The recurrence stays, because the components of such a graph have the same property.

</details>

**7. Explain it back.** Why is each bad path hit exactly once by the mirror?

<details class="answer">
<summary>Answer</summary>

The first visit at −1 is unique. Reflecting up to this point twice gives the old path back.

</details>

### Change one thing

Count the graphs with exactly **two** components. Predict the formula.

The component of vertex 1 has size `k`, and the rest must be connected as well: `Σ binom(n − 1, k − 1)·C(k)·C(n − k)`. For `n = 3`: `1·1·1 + 2·1·1 = 3`. In terms of series it is the square of the connected series, divided by 2.

### Quick recap

- Good = all − bad, sorted by the first failure.
- Mirror for ±1 paths: subtract the paths from the reflected start.
- Connected graphs: subtract by the size of the part with vertex 1.
- Trees: `n^(n−2)`, and the degrees come from the Prüfer code.
- A set of connected things corresponds to `exp`.

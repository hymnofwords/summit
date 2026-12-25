---
id: ALG-01.04
title: "The min-plus product (shortest walk with exactly k edges)"
level: L5
hard: false
prereqs: [ALG-01.03]
cues: ["shortest path with exactly k edges", "min plus matrix", "tropical semiring", "cheapest walk of fixed length", "k up to 10^9", "max plus"]
---

> [!story] The courier who must use exactly k roads
> A courier's contract pays per road, and the company insists on a delivery using **exactly** `k` roads, no more and no fewer. Among all such routes, find the cheapest.
>
> Ordinary shortest-path algorithms ignore the number of roads. Counting walks ignores prices. Combine them: keep the same shape of matrix product, but change the two operations.

The matrix product is "multiply the legs, add over middle stops". Replace multiply by **add** and add by **minimum**, and the product computes cheapest two-leg routes.

### The picture: the cheapest change-over

> [!picture] Choosing the best middle city
> For each start and end, try every middle city, add the two ticket prices, and keep the cheapest total.
>
> | With counts | With prices |
> |---|---|
> | product of the two legs | sum of the two legs |
> | sum over middle stops | minimum over middle stops |
> | zero means no route | infinity means no route |
> | identity: ones on the diagonal | zeros on the diagonal, infinity elsewhere |

![From city 1 to city 3 through city 2 costs 4 plus 3, cheaper than the direct road of 9.](img/minplus.svg)

### The idea in plain words

**The product finds cheapest two-part routes.** `C[i][j] = min over t of A[i][t] + B[t][j]`.

**Powers find cheapest** `k`**-edge walks.** The `k`-th min-plus power of the price matrix holds the cheapest walk of exactly `k` edges.

**It is still associative,** so squaring works.

### A tiny example by hand

Roads: `1 to 2` costs 4, `1 to 3` costs 9, `2 to 3` costs 3, `3 to 1` costs 1.

> [!pause] Before the table: predict
> What is the cheapest route from 1 to 3 with exactly two roads? From 1 back to 1?

{{trace: ALG-01/minplus.trace.md}}

`1 to 3` in two roads is `4 + 3 = 7`, even though the direct road costs 9 and does not count here, since it has only one road. From 1 back to 1 needs `9 + 1 = 10`.

### The precise version

`(A * B)[i][j] = min over t of (A[i][t] + B[t][j])`.

`G[i][j]` = price of the cheapest road from `i` to `j`, or infinity. The answer is `G^k[a][b]`, or "none" if it is infinity.

{{code: ALG-01/minplus.teach.cpp region=solve}}

Rules to remember:

1. **Use a large finite infinity** such as `LLONG_MAX / 4`, so adding two does not overflow.
2. **Skip entries at infinity.**
3. **The identity has 0 on the diagonal.**
4. **Keep the minimum of parallel roads.**

### Why it works

**In one breath.** Minimum distributes over addition, just as addition distributes over multiplication, so all the algebra of powers carries over.

**Proof.** The cheapest walk of `a + b` edges from `i` to `j` passes through some node `t` after `a` edges. Its price is the cost of the first part plus the second, and for a fixed `t` each part is independently minimised. So `G^(a+b)[i][j] = min_t (G^a[i][t] + G^b[t][j])`. Induction gives `G^k` as the cheapest `k`-edge walks, and since the min-plus product is associative, `G^(2m)` may be computed as `(G^m)^2`.

**Check on the tiny example.** `G^2[1][3] = min(inf, 4 + 3, inf) = 7`. ✓

### What it costs

`O(n^3 log k)`. For `n = 100` and `k = 10^9`, about `3 * 10^7`. Prices may reach `k * maxweight`, for `10^9 * 10^9 = 10^18`, which fits in 64 bits; beyond that, check the limits.

| method | cost | handles |
|:---|:---|:---|
| Bellman-Ford with `k` layers | `O(k m)` | small `k` |
| min-plus power | `O(n^3 log k)` | huge `k`, small `n` |

### Example problem E1: the courier

> **Problem.** Directed graph with positive prices. Print the cheapest walk from `a` to `b` with exactly `k` edges, or `-1`.
>
> Limits: `1 ≤ n ≤ 100`, `0 ≤ k ≤ 10^9`, prices up to `10^9`.
>
> Example: `1 to 3` with `k = 2` in the graph above gives `7`.

**Plan.** Price matrix, fast min-plus power, one entry.

**Testing.** The program was compared with `k` rounds of relaxing every edge, including unreachable cases and `k = 0`.

**Contest version.**

{{code: ALG-01/minplus.contest.cpp region=snippet}}

**Skip the last squaring** when no bits remain, since it could only overflow sums that are never used.

### Other semirings

The pattern "combine along a route, choose among routes" works with other pairs:

| along a route | among routes | answers |
|:---|:---|:---|
| `+` | `min` | cheapest walk |
| `+` | `max` | longest walk with `k` edges |
| `min` | `max` | widest bottleneck |
| `and` | `or` | reachability |
| `*` | `+` | counting walks |

Each needs an identity and a "nothing" value. For max-plus the nothing value is minus infinity.

### Worked example: at most k edges

To find the cheapest walk with **at most** `k` edges, let the courier stay for free: put 0 on the diagonal of `G`. Then `G^k` allows waiting and gives the best walk of up to `k` edges. In the example, `1 to 3` with at most 2 roads is `7`, the direct road of 9 being worse.

With at most 1 road it is `9`, and with 0 roads it is infinity, as expected.

### Relation to all-pairs shortest paths

With zeros on the diagonal, `G^(n-1)` holds ordinary shortest distances, since a shortest path uses at most `n - 1` edges. That is `O(n^3 log n)`, slower than Floyd-Warshall's `O(n^3)`, but it shows that both are the same algebra.

### A period appears for huge k

For enormous `k`, the best walk goes to the cheapest cycle, goes round it many times, then leaves. So `G^k` grows linearly in `k` after a while, with the slope equal to the smallest average edge cost on a cycle. That fact explains why answers can reach `k` times a weight, and is a useful sanity check: doubling a very large `k` should roughly double the answer.

In the tiny graph the only cycle of three roads, `1-2-3-1`, costs `4 + 3 + 1 = 8`, so about `8/3` per road. The other cycle, `1-3-1`, costs `10` for two roads, or `5` per road.

### Worked example: a DP over a line as a product

A row of values `3, 2, 5`. Choose some, but never two neighbours, with the largest sum. The usual DP keeps two numbers: `take`, the best sum if the current item is chosen, and `skip`, the best if it is not. For the next value `x`:

`take' = skip + x` and `skip' = max(take, skip)`.

These are only additions and maxima. So each value is a small **max-plus** matrix acting on the column `(take, skip)`:

`M(x) = [[-inf, x], [0, 0]]`.

Now multiply from the right, starting at the first item:

- `M(2) · M(3)`: the first row is `2 +` the second row of `M(3)`, so `(2, 2)`. The second row is the larger of both rows, so `(0, 3)`.
- `M(5) ·` that: the first row is `5 + (0, 3) = (5, 8)`. The second row is `max((2, 2), (0, 3)) = (2, 3)`.

Before the first item the column is `(-inf, 0)`, so the second column of the product counts: `take = 8`, `skip = 3`. The best is `8 = 3 + 5`. ✓

**What is it good for?** Put the matrices into a segment tree ([[DS-07]]). If one value changes, only the products on one path are renewed: about `8 log n` steps instead of the whole DP. Change the middle value from 2 to 9. The product of the first two becomes `[[9, 9], [0, 3]]`, and with `M(5)` it is `[[5, 8], [9, 9]]`. The best is now 9: the middle one alone. ✓

This works for every DP along a line with a small state and the operations "add" and "best of". It is one of the most useful consequences of the fact that the product is associative.

### Worked example: how many roads are needed?

A courier has a budget. What is the **smallest** number of roads with which he can get from `a` to `b` at a price of at most `W`? With zeros on the diagonal, `G^k` gives the cheapest price with **at most** `k` roads, and it can only fall as `k` grows. So you can search, without computing a power from the beginning each time:

1. Compute `G, G^2, G^4, G^8, …` once, as long as needed.
2. Start with the identity and `k = 0`.
3. Go from the largest power down. Multiply it in **on trial**. If the price is still above `W`, keep the product and add its exponent to `k`. Otherwise throw it away.
4. The answer is `k + 1`.

In the small road map with free waiting, the cheapest price from 1 to 3 is 9 with one road and 7 with two. For `W = 8`: first try `G^2`, price 7, not above 8, so throw it away. Then try `G^1`: price 9, above 8, keep it, `k = 1`. The answer is 2 roads. ✓

This is the same descent as in binary lifting on trees ([[TR-03]]). To step a **vector** instead of a full matrix, keep only the row of `a`. Then each trial costs `n²` instead of `n³`, and only the powers themselves are expensive.

### When is a min-plus product allowed?

Two rules must hold, and it is worth checking them once for a new pair of operations:

- **Associative:** `(a + b) + c = a + (b + c)`, and the same for the minimum.
- **Distributive:** `a + min(b, c) = min(a + b, a + c)`. In words: a common first leg can be taken out of the choice.

For "minimum along the route, maximum among routes" both hold as well. For "average price per road" they do not. The average of a whole route cannot be made from the averages of its parts, unless you also know their lengths.

### Worked example: all distances by squaring the graph

If all edges have length 1 and no direction, an old idea of Seidel gives all distances with **ordinary** matrix products, without any minimum.

Form a new graph: join two vertices if their distance is 1 or 2. In it all distances are halved and rounded up. Solve that graph recursively. What remains is the question for each pair whether the true distance is `2d` or `2d - 1`.

Take the path 1 - 2 - 3 - 4. In the squared graph, 1 and 4 have distance 2, for instance through 3. So the true distance is 3 or 4. Look at the neighbours of 4: only 3, at squared distance 1 from vertex 1, which is **smaller** than 2. So the distance is odd: 3. ✓ For 1 and 3 the squared distance is 1. The neighbours of 3 are 2 and 4, with 1 and 2. On average they are not smaller than 1, so it is even: 2. ✓

The averages over neighbours for all pairs are one matrix product. So the whole takes `log n` products. In practice a breadth-first search from each vertex is simpler, and for sparse graphs much faster. The example shows something else: the min-plus product is not the only way to distances.

The repeated min-plus step itself is older than its name. Shimbel described it in the 1950s, before Bellman, Ford and Moore gave the method for single edges the form that is used today.

### Where the picture breaks

> [!picture] Where the middle city choice fails
> Prices must add along a route.
>
> | The picture says | What to remember |
> |---|---|
> | best legs combine | if a discount depends on earlier roads, the state must include it |
> | exact number of roads | with "at least `k`", handle separately by following with ordinary shortest paths |
> | infinity means none | a finite but huge sum can collide with it |
> | cheapest is stable | negative cycles are fine here, because `k` is fixed |

### Mistakes and misconceptions

> [!watch] Using the largest possible number as infinity
> `LLONG_MAX + 4` wraps to a huge negative number. `min` prefers it, and a road that does not exist becomes the cheapest. Use a quarter of the maximum, or skip infinite entries before adding.

> [!watch] Putting infinity on the diagonal of the start matrix
> The start stands for "zero roads". Staying where you are costs 0, so the diagonal must be 0 and all other entries infinite. With infinity everywhere, every product stays infinite, and each answer is -1.

> [!watch] Zeros on the diagonal of the price matrix
> A 0 there is a free road from a node to itself. Ask for exactly two roads from 1 to 2 in the example: none exists. With the zeros you get 4, by waiting once. That matrix answers "**at most** k roads".

> [!watch] Adding where you should take the minimum
> Two routes with costs 7 and 9 are alternatives: the best is 7, not 16. Along one route, prices add. Between routes, take the minimum. In the code, `+` stands inside and `min` outside.

> [!watch] Using Dijkstra for exactly `k` roads
> Dijkstra finds 7 as the cheapest way from 1 to 3, with two roads. Asked for exactly one road, the answer is 9. The ordinary algorithm forgets how many roads it used. For small `k`, use states (node, number of roads); for huge `k`, use powers.

> [!watch] Sums in 32 bits
> With `k = 10^6` roads at 10^6 each, the total is 10^12. An `int` overflows long before. Compute the largest possible total, `k` times the largest price, and choose infinity above it. For `k` and prices up to 10^9 that is 10^18.

> [!watch] Expecting a route without repeated roads
> From 1 to 3 with exactly three roads, the answer is 19: 1-3-1-3 uses the road from 1 to 3 twice. That is a legal **walk**. If each road may be used only once, this method gives too small a value, and the problem is a different, harder one.

### Check yourself

**1. Predict.** `G^1[1][3]`?

<details class="answer">
<summary>Direct road</summary>

`9`, the direct road. The cheaper way for 7 has two roads.

</details>

**2. True or false.** Min-plus multiplication is associative.

<details class="answer">
<summary>Distributivity</summary>

True. Both ways of bracketing take the minimum over all pairs of middle nodes. That is why squaring works.

</details>

**3. Find the bug.** `c[i][j] = 0;` initially in min-plus.

<details class="answer">
<summary>Start value</summary>

0 looks like a free route, and no real cost is smaller. Before the first candidate, the entry must be infinite.

</details>

**4. What changes if...** you want the most expensive walk?

<details class="answer">
<summary>Max-plus</summary>

Use `max`, minus infinity, and watch positive cycles: the answer is still finite for fixed `k`.

</details>

**5. Compute by hand.** `G^3[1][1]`.

<details class="answer">
<summary>Cycle</summary>

`4 + 3 + 1 = 8`.

</details>

**6. Explain it back.** Why does squaring work with min?

<details class="answer">
<summary>Split</summary>

A walk of `2m` edges is two walks of `m` edges that meet at some node. The product tries every meeting node and keeps the cheapest.

</details>

### Worked example: the full square

With `G` for roads `1-2 (4), 1-3 (9), 2-3 (3), 3-1 (1)`, the two-road table is

| from \ to | 1 | 2 | 3 |
|:---:|:---:|:---:|:---:|
| 1 | 10 | - | 7 |
| 2 | 4 | - | - |
| 3 | - | 5 | 10 |

Row 1: back to 1 through 3 costs `9 + 1`, and to 3 through 2 costs `4 + 3`. Row 2: only `2-3-1`, `3 + 1`. Row 3: `3-1-2` costs `5`, and `3-1-3` costs `10`.

A dash means no walk of exactly two roads exists. Note that the diagonal is not zero: standing still is not a road.

### Recovering the route

The matrix gives only the price. To print the route for moderate `k`, store for each layer which middle node achieved the minimum, or recompute layer by layer with a vector and remember predecessors. For huge `k` the route is too long to print anyway.

### Change one thing

The courier must use exactly `k` roads **and** pay a toll for each city visited. Predict. Add the toll of the arriving city to each road price; the start city's toll is added once at the end.

### Variants and extensions

- **Longest walk.** Replace min by max and start with −∞ for "impossible". With exactly `k` edges there is no trouble from cycles.
- **Widest path.** Use max and min: a walk is as wide as its narrowest edge, and you want the widest walk ([[GR-05.07]]).
- **Faster products.** In general `n³` is close to the best known. If the tables have the Monge property, one product costs only about `n²` ([[RARE-06.01]]).
- **Segment trees of matrices** for queries on paths.

### What to practise next

- Compute `G^2` in full by hand.
- Add a free-wait diagonal and compare.
- Continue with dice sums.

### Quick recap

- Add along, minimise across.
- Infinity as "no route", zeros for identity.
- Fast power gives exactly `k` edges.
- Zeros on `G`'s diagonal give "at most".

---
id: GR-14.02
title: "Flow and min-cut modelling"
level: L8
hard: false
prereqs: [GR-14.01]
cues: ["min cut modelling", "project selection", "max flow", "closure problem", "binary choice with constraints"]
---

> [!story] The start-up fair
> A company may take part in projects. Some bring money. Others only cost money, but other projects depend on them: the app needs the server, the server needs the room. Which projects should it choose so that the total profit is largest?
>
> If you choose the app, you **must** pay for the server. Two apps can share one server. Such dependencies form a tangle that no sorting can resolve. With 50 projects there are more than 10^15 choices.

A minimum cut finds the best one. The whole art lies in translating "choose or do not choose" into "left or right side of the cut".

### The picture: a river between yes and no

> [!picture] Two banks
> Every project stands on one bank of a river. The left bank means yes, the right one no. The river has a price, and we look for the cheapest course.
>
> | At the fair | In the program |
> |---|---|
> | chosen projects | the side of the source `s` |
> | refused projects | the side of the sink `t` |
> | refusing a project that earns `v` | cutting the edge `s → i` with capacity `v` |
> | choosing a project that costs `c` | cutting the edge `i → t` with capacity `c` |
> | "a needs b" | an edge `a → b` that can never be cut |

![Edges with infinite capacity can never be part of a cheapest cut](img/mincut.svg)

### The idea in plain words

First dream: all projects with profit are done, and the others cost nothing. Then come the disappointments. You give up a profit, or you pay a cost. Each disappointment is an edge in the cut. The smallest total disappointment is the minimum cut, and the best profit is the dream minus the cut.

### A tiny example by hand

Project 0 earns 10 and needs project 1, which costs 3.

{{trace: GR-14/mincut.trace.md}}

The dream is 10. Cheapest disappointment: pay 3. The profit is 7.

> [!pause] Predict first
> What does the cut look like if project 1 costs 12?
>
> <details class="answer">
> <summary>Answer</summary>
>
> Now it is cheaper to give up the 10. The cut is the edge from `s` to project 0, with 10. The profit is 0: do nothing.
>
> </details>

### The precise version

Projects with values `v_i` and dependencies `(a, b)`: whoever chooses `a` must choose `b`. We look for a set that is **closed** under the dependencies and has the largest sum.

1. For `v_i > 0`: edge `s → i` with capacity `v_i`.
2. For `v_i < 0`: edge `i → t` with capacity `−v_i`.
3. For each dependency: edge `a → b` with infinite capacity.
4. Answer: (sum of the positive `v_i`) − (minimum cut).

{{code: GR-14/mincut.teach.cpp region=solve}}

**The set itself:** after the flow, all vertices that can be reached from `s` through edges with remaining capacity.

### Why it works

**In one breath.** A cut without an infinite edge is the same as an allowed choice, and its price is the disappointment.

**In more detail.** Let `S` be the source side of a cut with finite price. If `a` is in `S`, then `b` must be too, because otherwise the infinite edge `a → b` would be cut. So `S` is closed. Conversely, each closed set gives a cut without an infinite edge. The price consists of the edges `s → i` for profitable projects outside `S` and the edges `i → t` for costly projects inside `S`:

`price = Σ (v_i > 0, i not in S) v_i + Σ (v_i < 0, i in S) (−v_i)`.

Subtract this from the sum of all positive values: what is left is `Σ over i in S of v_i`. So the smallest price belongs to the largest profit.

**The direction of the edge matters.** Only edges **from** the source side **to** the sink side count in a cut. The edge `a → b` forbids "a yes, b no". The combination "a no, b yes" stays allowed.

**Check on the tiny example.** `S = {0, 1}`: price 3. `S = {}`: price 10. `S = {1}`: price 13. `S = {0}` alone is forbidden. ✓

### What it costs

One maximum flow with `n + 2` vertices and `n + d` edges, where `d` is the number of dependencies. With Dinic this is usually fast for a few thousand vertices and some tens of thousands of edges. "Infinite" need only be larger than the sum of all finite capacities.

### Example problem E1: the projects

> **Problem.** Project values and dependencies are given. Print the largest possible total.
>
> Limits in the local tests: `n ≤ 10`.
>
> Example: values `10 −3` and "0 needs 1" give 7. With only negative values the answer is 0.

**From first reading to a plan.** Every object gets **yes or no**. The rules have the form "if this, then that". The value is a sum over the objects. These three signs together point to this model.

**Testing.** All subsets are tested. Cyclic dependencies must occur in the tests: then all projects of the cycle are chosen together, or none.

{{code: GR-14/mincut.contest.cpp region=snippet}}

### The general recipe: costs for pairs

Each object `i` gets side 0 (source) or side 1 (sink). You may use:

| Cost | Edge |
|---|---|
| cost `c` if `i` is on side 1 | `s → i` with `c` |
| cost `c` if `i` is on side 0 | `i → t` with `c` |
| cost `c` if `i` is on side 0 **and** `j` on side 1 | `i → j` with `c` |
| `i` and `j` must be equal, or cost `c` | edges in both directions with `c` |
| a bonus `b` if a whole group is on side 0 | extra vertex `g`: `s → g` with `b`, `g → i` infinite for all members |

**Example: two processors.** Each program runs on processor A or B, at different costs. If two programs run on different processors, communication costs extra. That is lines 1, 2 and 4.

**Example: pixels.** Each pixel is foreground or background. It has a preference, and neighbours should be equal. That is the same model ([[GR-13.04]]).

**What does not work directly:** a cost if `i` and `j` are on the **same** side. If the pairs form a bipartite graph, turn round the meaning of the sides for one half. Then "same" becomes "different". In general graphs, this contains hard problems such as the maximum cut.

> [!pause] Quick check
> Two shops, A and B, earn 5 together **only if both** are opened. How is this expressed?
>
> <details class="answer">
> <summary>Answer</summary>
>
> A bonus vertex `g`: edge `s → g` with 5, and infinite edges `g → A` and `g → B`. If one of them stays closed, the 5 must be cut.
>
> </details>

**How to check your model.** Take two objects and write down the four combinations of sides with their costs. Then compute the cost of the cut for each combination from your edges. The two columns must agree, up to a constant that you add at the end. This little table finds nearly every wrong direction before any code is written.

### More than two values

An object can have a value from 1 to `k`, with cost `c(i, x)` for the value `x`. Make a chain: `s → p_1 → p_2 → … → p_(k−1) → t`. Cutting the `x`-th edge of the chain means "value `x`". Add infinite edges **backwards** along the chain, so that only one edge of it is cut. A rule such as `x_i − x_j ≤ d` becomes infinite edges between the chains, shifted by `d` places.

### Two classic questions

**Can the team still win the league?** Our team wins all its remaining games and then has `W` wins. Team `i` has `w_i` wins so far. The other games among the rivals are still open. Flow: from `s` to each open pairing with the number of its games, from there to both teams, from team `i` to `t` with `W − w_i`. If all open games can be sent through, nobody gets more than `W`. If not, the minimum cut names a group of rivals whose games alone make it impossible: their wins and mutual games give an average above `W`. Example: `W = 5`, and the rivals A and B have 5 wins each and one game against each other. One of them gets 6.

**Can the survey be done?** Each customer should answer between `c` and `c'` questions, only about products they have bought. For each product, between `p` and `p'` answers are needed. This is a flow with lower and upper limits, `customer → product` with capacity 1. [[GR-13.03]] shows how to remove the lower limits. Kleinberg and Tardos treat both examples in detail: [[book:KT:410|survey design]] and [[book:KT:426|baseball elimination]].

### Where the picture breaks

> [!picture] Where the fair differs
> The cut sees only pairs and sums.
>
> | The picture suggests | What is true |
> |---|---|
> | any rule can be drawn as an edge | "at most 3 of these 10 projects" cannot; that is a knapsack-like rule |
> | the best set is unique | the sets reached from `s` give the smallest one, those not leading to `t` the largest |
> | the flow is the money | the flow has no meaning here; only the cut counts |
> | dependencies cost nothing | a finite capacity makes them breakable: a fine for breaking the rule |

### Mistakes and misconceptions

> [!watch] Turning the dependency round
> With `b → a`, "b yes, a no" is forbidden. For the values `10, −3` the program then chooses only project 0 and prints 10.

> [!watch] Printing the cut instead of the profit
> The dream is 10, the cut is 3. The cut says how much of the dream is lost, so the answer is `10 - 3 = 7`. If you print 3, small examples can even agree by chance, for instance with a dream of 6 and a cut of 3.

> [!watch] Counting negative values into the dream
> `10 − 3 = 7` as a "dream", minus the cut 3, gives 4. The dream contains only the positive values.

> [!watch] "Infinite" too small
> With `INF = 10^6` and values up to 10^9, breaking a dependency becomes cheaper than paying. Use more than the sum of all positive values.

> [!watch] An "infinite" capacity that overflows
> With `LLONG_MAX` on the edge, one unit of flow back is added to it, and the number becomes negative. The search then ignores an edge that must never be cut. Use a value larger than all profits together, for example `LLONG_MAX / 4`.

> [!watch] Taking the reachable set before the end of the flow
> Only after the last search are the vertices reached from `s` a minimum cut. In Dinic, these are the vertices with a level in the last, unsuccessful BFS.

> [!watch] Two rules for one pair, with the wrong meaning
> "Different sides cost 4" needs 4 in **both** directions. With one direction, only "i yes, j no" costs something.

### Check yourself

**1. Compute by hand.** Values 8, 6, −5, −4. Project 0 needs 2, project 1 needs 2 and 3. What is the best profit?

<details class="answer">
<summary>Answer</summary>

All: `14 − 9 = 5`. Only 0 and 2: `8 − 5 = 3`. Nothing: 0. So 5. The minimum cut is `14 − 5 = 9`.

</details>

**2. Predict.** Three projects depend on each other in a cycle and have the values 5, −2, −1.

<details class="answer">
<summary>Answer</summary>

They are chosen together: 2.

</details>

**3. True or false.** If all values are positive, the answer is their sum.

<details class="answer">
<summary>Answer</summary>

True. Choose everything: all dependencies hold.

</details>

**4. Find the bug.** For "choose at least one of a and b", a learner adds an infinite edge `a → b`.

<details class="answer">
<summary>Answer</summary>

That says "a needs b". "At least one" forbids "both no". Between two objects this is not a cut rule in this form. If all such pairs are bipartite, turn round one half; else see [[GR-14.07]].

</details>

**5. What changes if.** a dependency may be broken for a fine of 4?

<details class="answer">
<summary>Answer</summary>

The edge `a → b` gets the capacity 4 instead of "infinite": cutting it means paying the fine.

</details>

**6. Compute by hand.** The league: `W = 6`, rivals A with 5 wins and B with 4, and two games between them. Can we still finish without anyone above us?

<details class="answer">
<summary>Answer</summary>

A may win 1 more, B 2 more: 3 places for 2 games. Yes, for example one win each.

</details>

**7. Explain it back.** Why must every cut with a finite price be a closed set?

<details class="answer">
<summary>Answer</summary>

If a chosen project lacked a needed one, the infinite edge between them would lead from the left bank to the right one and be cut.

</details>

### Change one thing

Each project can also be done in a cheap version: half the value, but without its dependencies. Predict the model.

Three states per project: not at all, cheap, full. That is a chain of two inner vertices per project. "Full" of project `a` requires project `b`, so an infinite edge runs from the vertex "full" of `a` to `b`.

The densest group, with the most edges per vertex, is a famous use of such cuts: [[GR-14.10]].

### Quick recap

- Yes/no for each object, costs for sides and for pairs: minimum cut.
- Profit = sum of the positive values − minimum cut.
- "a needs b" is an infinite edge `a → b`.
- Only edges from the source side to the sink side count.
- Bonuses for groups and values with several levels need extra vertices.

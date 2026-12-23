## The 60-second version

Hard graph problems are rarely about a new algorithm. Nearly always, a known one stands behind a **translation**. The skill of this topic is to find the right vertices and edges.

- **Something besides the place decides the future:** put it into the vertex, [[GR-14.01]].
- **Yes or no for each object, with costs for pairs:** a minimum cut, [[GR-14.02]].
- **Largest set without a conflict, between two groups:** matching, [[GR-14.03]].
- **One-way roads with rings:** merge the rings, then DP, [[GR-14.04]].
- **What if one road or village fails?** Bridge tree and block-cut tree, [[GR-14.05]].
- **Use every edge once:** Euler tours, [[GR-14.06]].
- **Two possibilities each, conditions on pairs:** 2-SAT, [[GR-14.07]].
- **Edges come and go, all known in advance:** DSU with rollback, [[GR-14.08]].
- **Build a graph with given properties:** [[GR-14.09]].
- **Timetables and densest groups:** colour the edges of a bipartite graph with as many colours as the largest degree; find the best ratio "edges per vertex" by repeated cuts ([[GR-14.10]]).

## Use this when

**Edges must be split into rounds without a clash, or a group with the most edges per vertex is wanted** ([[GR-14.10]]).

- **Objects influence each other in pairs,** even if the statement never says "graph".
- **A plain search is not enough,** because of a resource, a ban, a failure or a deadline.
- **You recognise the parts of the problem but not the whole.**

**Not this article:**

- The algorithms from the beginning: [[GR-04]] for shortest paths, [[GR-07]] for components, [[GR-08]] for bridges, [[GR-10]] for flows, [[GR-11]] for 2-SAT.
- Costs on flows, lower limits, more cut models: [[GR-13]].

## When you're stuck on a problem like this

Work through these in order and stop at the first one that gives a next step.

1. **Write down in one sentence each: what is a vertex, what is an edge?** Try at least two versions. The things to be **used** can be edges.
2. **Which information about the past do I need?** That is the extra state. Calculate its size.
3. **Does each object have exactly two possibilities?** Conditions without costs: 2-SAT. With costs: minimum cut.
4. **Can the vertices be split into two groups** so that all conflicts run between them? Look at parities.
5. **Are there rings in a directed graph?** Merge them, and ask the question for a graph without rings.
6. **Is it about what happens if something fails?** Shrink the safe parts to a tree.
7. **Do edges disappear?** Read the events backwards, or build the tree over time.
8. **Look at the dual question.** Largest matching and smallest cover, most separate paths and smallest cut: one of the two is often easier to see.

## Cheat card

| You see | Model | Size to check |
|---|---|---|
| `k` free rides, keys, fuel | vertex × state | `n·states` |
| "a needs b", profits and costs | closure as a minimum cut | infinite > sum |
| pieces that do not attack | independent set, two colours | free cells only |
| fewest paths through all vertices | `n` − matching | may vertices repeat? |
| walk as often as you like, collect once | components and DP | values ≥ 0 |
| fewest new roads against one loss | `⌈leaves/2⌉` | one region: 0 |
| must every way pass `c`? | block-cut tree | on the path, not only a cut vertex |
| each street, stone, word once | Euler tour with objects as **edges** | connected and balanced |
| either this or that | 2-SAT | exactly two values |
| open and close, known in advance | time tree with rollback | no path compression |
| given degrees | the busiest first | parity, zeros |

**What the limits say**

| Limit | Likely model |
|---|---|
| `n ≤ 20` | subsets as state |
| `n ≤ 500`, costs | flow, matching with weights |
| `n ≤ 5,000`, two groups | matching, minimum cut |
| `n, m ≤ 2·10^5` | linear: components, bridges, 2-SAT, Euler, DSU |

**The mistakes that cost the most time**

1. Coding the first model without checking it on an example by hand.
2. An implication or a dependency in the wrong direction.
3. Loops, parallel edges and isolated vertices.
4. Vertices as objects where edges are needed: a Hamiltonian path in place of an Euler tour.

**An example of the whole process.** "Teams must play some given matches. Each match is played at the home of one of the two teams. Each team should have at most two home matches." First version: teams as vertices, matches as edges, and each edge must be directed so that no vertex has more than 2 outgoing edges. Two possibilities per match, but the condition speaks about many matches: not 2-SAT. Second version: matches on the left, teams on the right, each match chooses one team, each team accepts two. That is a matching with capacities, a flow. For large inputs, look at the first version again: a connected part with `n` vertices works exactly when it and every group inside it have at most twice as many edges as vertices. The same problem has several graphs, and the limits choose between them.

**When two models fit.** Prefer the one with fewer vertices and with an algorithm you can write without looking it up. A 2-SAT model with 10^6 clauses beats a flow with 10^4 vertices, both in running time and in the number of places for mistakes. If the special structure of a problem allows a greedy method, as on trees, that beats both.

**Before you submit.** Test the model with a brute force on graphs with up to 6 vertices. Include a loop, a double edge, an isolated vertex, `n = 1`, and a graph with two parts. For a depth-first search on a path with 200,000 vertices, use an explicit stack.

### Practice assignment · Six problems

Six tasks, each reading standard input and printing the answer. Task 01 is open; tasks 02 to 06 are folded.

**Run your code locally.** Open `learn/work/GR-14/Practice`, write your solution in `01.cpp` (through `06.cpp`), and run `node check.mjs 01` from that folder.

#### 01 · The coupon road

Find the cheapest route from town 0 to town n-1 when one road may be used for free. Print -1 if unreachable.

`n m`, then m directed roads `a b w`.

**Sample input**

```input
3 2
0 1 5
1 2 7

```

**Sample output**

```output
5
```

<details class="spoiler">
<summary>Hint for 01</summary>

State is town plus coupon.

</details>

<details class="spoiler">
<summary>More test cases for 01</summary>

**Test 1** — A second small case

```input
2 0

```

```output
-1
```

**Test 2** — An edge case

```input
2 1
0 1 9

```

```output
0
```

**Test 3** — A random case

```input
3 1
1 2 3

```

```output
-1
```

**Test 4** — A larger case

```input
3 3
0 1 4
1 2 4
0 2 20

```

```output
0
```

**Test 5** — Another large case

```input
4 3
0 1 2
1 2 9
2 3 2

```

```output
4
```

</details>

<details class="spoiler">
<summary>Task 02 · The film producer</summary>

#### 02 · The film producer

Choose items to maximise total value; choosing a forces choosing b.

`n m`, n values, m pairs `a b`.

**Sample input**

```input
2 1
10 -3
0 1

```

**Sample output**

```output
7
```

<details class="spoiler">
<summary>Hint for 02</summary>

Minimum cut.

</details>

<details class="spoiler">
<summary>More test cases for 02</summary>

**Test 1** — A second small case

```input
1 0
-5

```

```output
0
```

**Test 2** — An edge case

```input
1 0
5

```

```output
5
```

**Test 3** — A random case

```input
2 1
3 -10
0 1

```

```output
0
```

**Test 4** — A larger case

```input
3 2
4 4 -5
0 2
1 2

```

```output
3
```

**Test 5** — Another large case

```input
3 2
1 -2 9
2 1
0 1

```

```output
8
```

</details>

</details>

<details class="spoiler">
<summary>Task 03 · The guard posts</summary>

#### 03 · The guard posts

Print the maximum matching size and the maximum independent set size of a bipartite graph.

`L R m`, then m edges.

**Sample input**

```input
2 2 3
0 0
0 1
1 0

```

**Sample output**

```output
2 2
```

<details class="spoiler">
<summary>Hint for 03</summary>

Augmenting paths.

</details>

<details class="spoiler">
<summary>More test cases for 03</summary>

**Test 1** — A second small case

```input
1 1 0

```

```output
0 2
```

**Test 2** — An edge case

```input
3 1 3
0 0
1 0
2 0

```

```output
1 3
```

**Test 3** — A random case

```input
2 2 4
0 0
0 1
1 0
1 1

```

```output
2 2
```

**Test 4** — A larger case

```input
3 3 3
0 0
1 1
2 2

```

```output
3 3
```

**Test 5** — Another large case

```input
3 3 6
0 0
0 1
1 1
1 2
2 2
2 0

```

```output
3 3
```

</details>

</details>

<details class="spoiler">
<summary>Task 04 · The museum loop</summary>

#### 04 · The museum loop

Rooms hold coins and corridors are one-way. Print the most coins one walk can collect.

`n m`, n coin values, m arcs.

**Sample input**

```input
2 2
3 4
0 1
1 0

```

**Sample output**

```output
7
```

<details class="spoiler">
<summary>Hint for 04</summary>

Condense first.

</details>

<details class="spoiler">
<summary>More test cases for 04</summary>

**Test 1** — A second small case

```input
1 0
7

```

```output
7
```

**Test 2** — An edge case

```input
3 2
1 2 3
0 1
1 2

```

```output
6
```

**Test 3** — A random case

```input
3 2
5 1 9
0 1
0 2

```

```output
14
```

**Test 4** — A larger case

```input
2 0
8 9

```

```output
9
```

**Test 5** — Another large case

```input
4 4
5 1 1 9
0 1
1 2
2 1
0 3

```

```output
14
```

</details>

</details>

<details class="spoiler">
<summary>Task 05 · The party rules</summary>

#### 05 · The party rules

Print YES if all two-literal clauses can hold. Literal 2x means x true, 2x+1 means false.

`n m`, then m clauses.

**Sample input**

```input
1 2
0 0
1 1

```

**Sample output**

```output
NO
```

<details class="spoiler">
<summary>Hint for 05</summary>

Implication graph.

</details>

<details class="spoiler">
<summary>More test cases for 05</summary>

**Test 1** — A second small case

```input
1 1
0 0

```

```output
YES
```

**Test 2** — An edge case

```input
2 1
0 2

```

```output
YES
```

**Test 3** — A random case

```input
2 4
0 2
0 3
1 2
1 3

```

```output
NO
```

**Test 4** — A larger case

```input
2 3
0 2
1 2
3 1

```

```output
YES
```

**Test 5** — Another large case

```input
3 3
0 2
3 4
5 1

```

```output
YES
```

</details>

</details>

<details class="spoiler">
<summary>Task 06 · The ferry season</summary>

#### 06 · The ferry season

Each line toggles a route. Print the number of connected groups after each.

`n q`, then q pairs.

**Sample input**

```input
2 2
0 1
0 1

```

**Sample output**

```output
1 2
```

<details class="spoiler">
<summary>Hint for 06</summary>

Undo merges over time.

</details>

<details class="spoiler">
<summary>More test cases for 06</summary>

**Test 1** — A second small case

```input
1 1
0 0

```

```output
1
```

**Test 2** — An edge case

```input
3 3
0 1
1 2
0 1

```

```output
2 1 2
```

**Test 3** — A random case

```input
2 3
0 1
1 0
0 1

```

```output
1 2 1
```

**Test 4** — A larger case

```input
4 1
2 3

```

```output
3
```

**Test 5** — Another large case

```input
3 5
0 1
1 2
0 2
0 1
1 2

```

```output
2 1 1 1 2
```

</details>

</details>

### Where to return if you get stuck

- Task 01: layers in [[GR-14.01]].
- Task 02: cuts in [[GR-14.02]].
- Task 03: matching in [[GR-14.03]].
- Task 04: condensation in [[GR-14.04]].
- Task 05: implications in [[GR-14.07]].
- Task 06: rollback in [[GR-14.08]].

## The 60-second version

**Shortest paths that carry memory, come in ranks, or must satisfy rules.** Eight tools, all built on Dijkstra and Bellman-Ford.

- **Product graph:** the state is a node plus a situation ([[GR-12.01]]).
- **K shortest walks:** let each node be popped k times ([[GR-12.02]]).
- **Shortest path DAG:** keep tight edges, then count ([[GR-12.03]]).
- **Compulsory edges and nodes:** intervals on a distance ruler ([[GR-12.04]]).
- **Constraints:** store what the rule reads ([[GR-12.05]]).
- **Johnson:** potentials remove negative edges ([[GR-12.06]]).
- **Difference constraints:** each inequality is an arc ([[GR-12.07]]).
- **Remainders as places:** the smallest payable amount in each class, and the smallest multiple with given digits ([[GR-12.08]]).

## Use this when

**A target is huge, but steps may be used without limit.** Work modulo the smallest step ([[GR-12.08]]).

**The best way to reach a node is not one number,** because coupons, keys, fuel or the last move matter.

**More than the single best is wanted:** the second or k-th cost, the number of best routes, or the parts that all of them share.

**Negative weights appear and many sources are needed,** or a set of bounds on differences must be satisfied.

**Not this article:**
- One source, non negative weights, nothing extra: ordinary Dijkstra.
- Every pair on a small dense graph: Floyd-Warshall.
- Choosing edges to connect everything: spanning trees.

## When you're stuck on a problem like this

Work through these in order and stop at the first that gives a next step.

1. **Say what a state is** in one sentence. If two visits to a node allow different futures, the node alone is not a state.
2. **Count the states.** Nodes times situations must fit in memory and time.
3. **Check the signs.** Any negative move rules out Dijkstra.
4. **Is the question about all shortest paths?** Keep tight edges and work on that DAG.
5. **Is one feature capped at a small number?** It is probably the layer index.
6. **Are the rules inequalities between pairs?** Draw them as arcs.
7. **Solve a tiny instance by hand,** then by brute force, before trusting the model.

## Cheat card

**Pick the tool.**

| You want | You use |
|---|---|
| up to k special moves | layers of the graph |
| k cheapest walks | k pops per node |
| number of best routes | counts along tight edges |
| unavoidable roads | interval cover on two distance arrays |
| rule about the last move | last move in the state |
| all pairs with negative edges | Johnson |
| bounds on differences | Bellman-Ford on a constraint graph |

**Formulas.** An edge is on some shortest path when the distance from the source to its tail, plus its weight, plus the distance from its head to the target equals the total. Reweighted cost is the weight plus the height of the tail minus the height of the head. A rule that x of b minus x of a is at most c is an arc from a to b of weight c.

**Sizes.** A hundred thousand nodes with ten layers is over a million states, which is fine. A state holding a set of k keys costs two to the power k per node, fine for k up to about ten. Bellman-Ford does at most nodes times edges steps, so keep that product near a hundred million or lower.

**Before you submit.** Try an unreachable target, a single node, parallel edges, self loops, and a zero weight if the statement allows it. Use 64 bit distances. Make sure the target is accepted in every one of its states.

**The three most common bugs.** A visited flag per node when the state is larger. A count pushed before all its parents arrived. An arc drawn in the wrong direction in a constraint graph.

**Testing these.** Small random graphs with few nodes and many edges expose most errors, because ties and repeated roads appear constantly. Compare with something that shares no code: repeated relaxation without a queue, enumeration of all simple paths, or Floyd-Warshall. When a test fails, print the states in the order they were popped and find the first one that looks wrong.

**On model errors.** Most failures here are not in Dijkstra, which you have typed many times. They are in the arcs: a move that was forgotten, a move that should be forbidden, or a cost charged at the wrong moment. Before debugging the loop, list the arcs leaving one state by hand and compare them with the statement.

**Reading limits.** A tiny bound on one quantity, such as at most ten coupons, at most six keys or three colours, is the loudest hint that it belongs in the state. A huge number of sources with negative weights and few edges points to Johnson. Pairs of events with minimum and maximum gaps point to difference constraints.

### Practice assignment · Six problems

Six tasks, each reading standard input and printing the answer. Task 01 is open; tasks 02 to 06 are folded.

**Run your code locally.** Open `learn/work/GR-12/Practice`, write your solution in `01.cpp` (through `06.cpp`), and run `node check.mjs 01` from that folder.

#### 01 · The half-price ticket

Towns are numbered 1 to `n`. You travel from town 1 to town `n` and hold one ticket that halves the cost of a single road, rounding down. Print the cheapest total, or -1 if town `n` cannot be reached.

The first line holds `n` and `m`; each of the next `m` lines holds `u v w`, a one-way road from `u` to `v` with cost `w`.

**Sample input**

```input
3 2
1 2 4
2 3 7

```

**Sample output**

```output
7
```

<details class="spoiler">
<summary>Hint for 01</summary>

You need the distance from town 1 and the distance to town n. Then try each road as the cheap one.

</details>

<details class="spoiler">
<summary>More test cases for 01</summary>

**Test 1** — A second small case

```input
3 3
1 2 10
2 3 10
1 3 15

```

```output
7
```

**Test 2** — An edge case

```input
2 0

```

```output
-1
```

**Test 3** — A small random case

```input
1 0

```

```output
0
```

**Test 4** — A larger case

```input
3 2
1 2 10
2 3 2

```

```output
7
```

**Test 5** — Another large case

```input
4 4
1 2 2
2 4 9
1 3 6
3 4 6

```

```output
6
```

</details>

<details class="spoiler">
<summary>Task 02 · The runner-up fare</summary>

#### 02 · The runner-up fare

Print the smallest length of a walk from town 1 to town `n` that is strictly larger than the shortest one. Walks may repeat towns and roads. Print -1 if there is no such walk.

The first line holds `n` and `m`; each of the next `m` lines holds `u v w`, a one-way road from `u` to `v` with cost `w`. Costs are positive.

**Sample input**

```input
3 3
1 2 1
2 3 1
1 3 5

```

**Sample output**

```output
5
```

<details class="spoiler">
<summary>Hint for 02</summary>

Keep two numbers for each town, the best and the next different value.

</details>

<details class="spoiler">
<summary>More test cases for 02</summary>

**Test 1** — A second small case

```input
4 4
1 2 1
1 3 1
2 4 1
3 4 1

```

```output
-1
```

**Test 2** — An edge case

```input
2 1
1 2 4

```

```output
-1
```

**Test 3** — A small random case

```input
2 2
1 2 2
2 1 3

```

```output
7
```

**Test 4** — A larger case

```input
3 4
1 2 1
1 2 1
2 3 1
1 3 4

```

```output
4
```

**Test 5** — Another large case

```input
4 5
1 2 5
2 4 5
1 3 1
3 2 1
2 3 1

```

```output
9
```

</details>

</details>

<details class="spoiler">
<summary>Task 03 · Equally good walks</summary>

#### 03 · Equally good walks

Roads can be used in both directions. Print the cheapest cost from town 1 to town `n` and the number of cheapest routes modulo 1000000007, or -1 if there is none.

The first line holds `n` and `m`; each of the next `m` lines holds `u v w`, a two-way road with positive cost.

**Sample input**

```input
4 4
1 2 1
1 3 1
2 4 1
3 4 1

```

**Sample output**

```output
2 2
```

<details class="spoiler">
<summary>Hint for 03</summary>

Reset the count on a strictly better distance and add it on a tie.

</details>

<details class="spoiler">
<summary>More test cases for 03</summary>

**Test 1** — A second small case

```input
4 4
2 1 1
3 1 1
4 2 1
4 3 1

```

```output
2 2
```

**Test 2** — An edge case

```input
2 2
1 2 3
1 2 3

```

```output
3 2
```

**Test 3** — A small random case

```input
2 0

```

```output
-1
```

**Test 4** — A larger case

```input
7 8
1 2 1
1 3 1
2 4 1
3 4 1
4 5 1
4 6 1
5 7 1
6 7 1

```

```output
4 4
```

**Test 5** — Another large case

```input
5 6
1 2 1
1 3 1
2 4 1
3 4 1
4 5 1
1 4 2

```

```output
3 3
```

</details>

</details>

<details class="spoiler">
<summary>Task 04 · Roads that cannot close</summary>

#### 04 · Roads that cannot close

A road is vital if removing it makes the cheapest trip from town 1 to town `n` longer or impossible. Print the number of vital roads, then their numbers in increasing order, counting from 1.

The first line holds `n` and `m`; each of the next `m` lines holds `u v w`, a one-way road from `u` to `v` with cost `w`. Costs are positive.

**Sample input**

```input
5 5
1 2 1
2 3 2
2 4 1
4 3 1
3 5 1

```

**Sample output**

```output
2
1 5
```

<details class="spoiler">
<summary>Hint for 04</summary>

Draw each useful road as a stretch of distance and look for stretches nobody else covers.

</details>

<details class="spoiler">
<summary>More test cases for 04</summary>

**Test 1** — A second small case

```input
4 4
1 2 1
1 3 1
2 4 1
3 4 1

```

```output
0
```

**Test 2** — An edge case

```input
3 3
1 2 1
2 3 1
1 3 3

```

```output
2
1 2
```

**Test 3** — A small random case

```input
2 2
1 2 3
1 2 3

```

```output
0
```

**Test 4** — A larger case

```input
4 3
1 2 1
2 3 1
2 4 1

```

```output
2
1 3
```

**Test 5** — Another large case

```input
3 1
1 2 1

```

```output
0
```

</details>

</details>

<details class="spoiler">
<summary>Task 05 · Steps in threes</summary>

#### 05 · Steps in threes

Find the cheapest walk from town 1 to town `n` whose number of roads is divisible by 3. A walk with no road counts when `n` is 1. Print -1 if there is none.

The first line holds `n` and `m`; each of the next `m` lines holds `u v w`, a one-way road from `u` to `v` with cost `w`.

**Sample input**

```input
4 3
1 2 1
2 3 1
3 4 1

```

**Sample output**

```output
3
```

<details class="spoiler">
<summary>Hint for 05</summary>

The state is a town and the number of roads taken modulo 3.

</details>

<details class="spoiler">
<summary>More test cases for 05</summary>

**Test 1** — A second small case

```input
2 1
1 2 5

```

```output
-1
```

**Test 2** — An edge case

```input
2 2
1 2 5
2 1 1

```

```output
11
```

**Test 3** — A small random case

```input
3 4
1 3 1
1 2 4
2 3 4
3 1 2

```

```output
4
```

**Test 4** — A larger case

```input
1 0

```

```output
0
```

**Test 5** — Another large case

```input
4 4
1 2 1
2 4 1
1 3 3
3 2 3

```

```output
7
```

</details>

</details>

<details class="spoiler">
<summary>Task 06 · Who starts when</summary>

#### 06 · Who starts when

There are `n` jobs and `m` rules `a b c`, meaning job `b` must start at least `c` minutes after job `a` starts; `c` may be negative. No job starts before minute 0. Print the earliest start time of every job, or IMPOSSIBLE.

The first line holds `n` and `m`; each of the next `m` lines holds `a b c`.

**Sample input**

```input
3 2
1 2 3
2 3 2

```

**Sample output**

```output
0 3 5
```

<details class="spoiler">
<summary>Hint for 06</summary>

Turn the rules into longest paths and watch for a cycle that keeps growing.

</details>

<details class="spoiler">
<summary>More test cases for 06</summary>

**Test 1** — A second small case

```input
2 2
1 2 5
2 1 -5

```

```output
0 5
```

**Test 2** — An edge case

```input
2 2
1 2 5
2 1 -4

```

```output
IMPOSSIBLE
```

**Test 3** — A small random case

```input
1 0

```

```output
0
```

**Test 4** — A larger case

```input
3 3
1 2 2
3 2 -4
2 3 1

```

```output
0 2 3
```

**Test 5** — Another large case

```input
5 5
1 2 1
2 3 1
3 4 1
4 5 1
5 1 -6

```

```output
0 1 2 3 4
```

</details>

</details>

### Where to return if you get stuck

- Task 01: layers in [[GR-12.01]].
- Task 02: repeated pops in [[GR-12.02]].
- Task 03: counting on tight edges in [[GR-12.03]].
- Task 04: the ruler in [[GR-12.04]].
- Task 05: states in [[GR-12.05]].
- Task 06: constraints in [[GR-12.07]].

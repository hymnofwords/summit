## The 60-second version

Plain maximum flow answers "how much can get through?". This topic adds prices, minimums and decisions.

- **Prices.** Send each new unit along the cheapest open route, with refunds for undoing. That gives the cheapest maximum flow: [[GR-13.01]].
- **One worker per job.** The same question for a square table has its own faster method, with discounts on rows and columns: [[GR-13.02]].
- **Minimums.** If an edge must carry at least something, send that first and repair the balance with an extra source and sink: [[GR-13.03]].
- **Decisions.** "Take this and you must take that" with gains and costs is a minimum cut: [[GR-13.04]].
- **Conflicts between two groups.** The largest harmless set is everything minus a largest matching: [[GR-13.05]].
- **Chains.** The fewest paths that cover a graph without cycles also come from a matching: [[GR-13.06]].
- **A different engine.** Push–relabel moves water locally, without paths: [[GR-13.07]].
- **All amounts at once.** The cost curve, and the AtCoder Library that returns it: [[GR-13.08]].

The code is mostly the same few dozen lines. The skill is the **model**: deciding what a unit of flow is.

## Use this when

- **Things compete for limited places,** and each use has a price.
- **Each item goes to one partner,** and the total should be smallest or largest.
- **The statement says "at least" for an edge or a vertex,** and not only "at most".
- **Choosing one thing forces another,** with gains and costs attached.
- **Conflicts exist only between two groups,** and you want as many items as possible.
- **You want as few chains, buses or workers as possible** to cover all tasks.

**Not this article:**

- Plain maximum flow, minimum cut and bipartite matching: [[GR-10]].
- Shortest paths alone: [[GR-04]] and [[GR-12]].
- Conflicts in a general graph with more than two groups. No fast exact method is known; look at the limits, for example `n ≤ 20` or `n ≤ 40`.
- Items that can be sorted so that a greedy rule works. Try that first: [[GRD-01]].

## When you're stuck on a problem like this

Work through these in order and stop at the first one that gives a next step.

1. **Say what one unit of flow is.** "One unit means that worker `i` does job `j`." If you cannot finish that sentence, it may not be a flow.
2. **List the limits.** Limits on edges are capacities. Limits on vertices need two copies with an arc between them.
3. **Is there a price per unit?** Then min-cost flow. Does the price rise with the amount? Use parallel arcs.
4. **Is there a minimum?** Then lower bounds.
5. **Is it about yes or no for each item?** Give the two sides of a cut a meaning. Which pair of decisions is forbidden or penalised?
6. **Do conflicts have two sides?** Try the colours of a chessboard, odd and even, rows and columns.
7. **Draw the network for two or three items.** Check both directions: each legal plan is a flow, and each flow with whole numbers is a legal plan.
8. **Count vertices and arcs.** If there are too many arcs, add a vertex in the middle that many of them can share.

## Cheat card

| You see | Model | Answer |
|---|---|---|
| cheapest way to send `k` units | min-cost flow, limit `k` | total cost |
| `n` workers, `n` jobs, full table | Hungarian, `O(n³)` | sum of potentials |
| edge needs at least `lo` | optional part `hi − lo`, super source and sink | possible if all is filled |
| "needs", "requires", gains and costs | closure as a minimum cut | gains − cut |
| penalty if two items are separated | arc between them in a cut | cut |
| most items without conflict, two groups | matching | `V − M` |
| fewest lines covering all marked cells | rows and columns as vertices | `M` |
| fewest disjoint chains | out and in copies | `n − M` |
| fewest chains, sharing allowed | the same on the closure | `n − M` |
| cost for every amount | `slope` | points on a convex curve |

**Numbers to remember**

- Arc `i` and its reverse `i ^ 1`; the flow on an arc is the capacity of its reverse.
- A safe infinity: `LLONG_MAX / 4`. It must be larger than every possible total.
- Hungarian for `n = 1,000`: below 0.1 seconds here. Min-cost flow for a full table with `n = 300`: about 0.2 seconds.
- With whole-number capacities there is always a whole-number solution. That is why flows can stand for yes-or-no decisions.

**The mistakes that cost the most time**

1. A reverse arc with the wrong sign of the cost.
2. An infinity so small that the cut prefers it.
3. A rule arc drawn in the wrong direction.
4. The right number, but a wrong plan, because the flow was read from the wrong arcs.

**Before you submit.** Test the smallest network that shows the point of your model. Test a network without any path, arcs with capacity 0, several arcs between the same pair, and a case in which an earlier choice must be undone. Check the plan, not only the number: a matching and a cover of the same size, or a flow and a cut of the same value, prove each other right.

### Practice assignment · Six problems

Six tasks, each reading standard input and printing the answer. Task 01 is open; tasks 02 to 06 are folded.

**Run your code locally.** Open `learn/work/GR-13/Practice`, write your solution in `01.cpp` (through `06.cpp`), and run `node check.mjs 01` from that folder.

#### 01 · The delivery firm

Print the maximum flow from `s` to `t` and its minimum cost.

`n m s t`, then `m` lines `u v capacity cost`.

**Sample input**

```input
4 5 0 3
0 1 1 1
1 2 1 1
2 3 1 1
0 2 1 3
1 3 1 3

```

**Sample output**

```output
2 8
```

<details class="spoiler">
<summary>Hint for 01</summary>

Augment along cheapest paths.

</details>

<details class="spoiler">
<summary>More test cases for 01</summary>

**Test 1** — A second small case

```input
3 1 0 2
0 1 1 1

```

```output
0 0
```

**Test 2** — An edge case

```input
3 3 0 2
0 1 2 1
1 2 2 1
0 2 1 5

```

```output
3 9
```

**Test 3** — A random case

```input
3 6 0 2
0 1 1 5
0 2 1 4
0 2 1 5
0 2 1 1
1 2 2 1
0 2 1 0

```

```output
5 16
```

**Test 4** — A larger case

```input
2 2 0 1
0 1 2 3
0 1 2 1

```

```output
4 8
```

**Test 5** — Another large case

```input
4 5 0 3
0 1 2 3
2 3 1 1
1 3 1 0
1 3 1 1
1 3 1 0

```

```output
2 6
```

</details>

<details class="spoiler">
<summary>Task 02 · The job board</summary>

#### 02 · The job board

Print the minimum total cost of a perfect assignment.

`n`, then an `n × n` matrix.

**Sample input**

```input
2
4 1
2 3

```

**Sample output**

```output
3
```

<details class="spoiler">
<summary>Hint for 02</summary>

Hungarian or min-cost flow.

</details>

<details class="spoiler">
<summary>More test cases for 02</summary>

**Test 1** — A second small case

```input
3
9 2 7
6 4 3
5 8 1

```

```output
9
```

**Test 2** — An edge case

```input
1
-7

```

```output
-7
```

**Test 3** — A random case

```input
6
8 -7 -7 7 3 -8
1 -6 10 -18 -4 1
-2 1 16 5 10 0
-7 -14 -1 -9 15 19
14 -2 -15 -9 -8 -19
18 3 -14 5 -2 -1

```

```output
-64
```

**Test 4** — A larger case

```input
3
4 1 3
2 0 5
3 2 2

```

```output
5
```

**Test 5** — Another large case

```input
3
-13 9 -8
1 8 5
-17 15 -13

```

```output
-18
```

</details>

</details>

<details class="spoiler">
<summary>Task 03 · The expedition</summary>

#### 03 · The expedition

Choosing project `u` forces `v`. Print the best total profit.

`n m`, the profits, then `m` pairs `u v`.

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
<summary>Hint for 03</summary>

Minimum cut.

</details>

<details class="spoiler">
<summary>More test cases for 03</summary>

**Test 1** — A second small case

```input
2 1
3 -10
0 1

```

```output
0
```

**Test 2** — An edge case

```input
3 2
5 5 -8
0 2
1 2

```

```output
2
```

**Test 3** — A random case

```input
5 2
10 -7 -4 -4 0
1 1
3 0

```

```output
10
```

**Test 4** — A larger case

```input
3 3
5 5 -20
0 1
1 2
2 0

```

```output
0
```

**Test 5** — Another large case

```input
6 6
6 -2 1 9 5 10
4 0
0 3
1 5
4 5
3 0
2 3

```

```output
31
```

</details>

</details>

<details class="spoiler">
<summary>Task 04 · The party list</summary>

#### 04 · The party list

Print the size of a largest independent set of a bipartite graph.

`a b m`, then `m` edges (left, right).

**Sample input**

```input
3 1 3
0 0
1 0
2 0

```

**Sample output**

```output
3
```

<details class="spoiler">
<summary>Hint for 04</summary>

Vertices minus matching.

</details>

<details class="spoiler">
<summary>More test cases for 04</summary>

**Test 1** — A second small case

```input
3 2 4
0 0
1 0
1 1
2 1

```

```output
3
```

**Test 2** — An edge case

```input
3 3 3
0 0
1 0
2 0

```

```output
5
```

**Test 3** — A random case

```input
3 3 5
0 0
0 1
1 0
2 1
2 2

```

```output
3
```

**Test 4** — A larger case

```input
1 3 3
0 0
0 1
0 2

```

```output
3
```

**Test 5** — Another large case

```input
5 4 6
0 0
3 2
3 1
0 1
0 0
4 1

```

```output
6
```

</details>

</details>

<details class="spoiler">
<summary>Task 05 · The bus company</summary>

#### 05 · The bus company

Print the fewest vertex-disjoint paths covering a DAG.

`n m`, then `m` edges.

**Sample input**

```input
5 4
0 2
1 2
2 3
2 4

```

**Sample output**

```output
3
```

<details class="spoiler">
<summary>Hint for 05</summary>

Split each vertex and match.

</details>

<details class="spoiler">
<summary>More test cases for 05</summary>

**Test 1** — A second small case

```input
4 3
0 1
0 2
0 3

```

```output
3
```

**Test 2** — An edge case

```input
5 0

```

```output
5
```

**Test 3** — A random case

```input
4 4
0 2
0 3
1 2
2 3

```

```output
2
```

**Test 4** — A larger case

```input
4 3
0 2
0 3
1 2

```

```output
2
```

**Test 5** — Another large case

```input
4 9
2 3
1 2
2 3
0 3
1 2
1 3
1 3
1 3
0 2

```

```output
2
```

</details>

</details>

<details class="spoiler">
<summary>Task 06 · The hillside</summary>

#### 06 · The hillside

Print the maximum flow value.

`n m s t`, then `m` lines `u v capacity`.

**Sample input**

```input
3 2 0 2
0 1 5
1 2 3

```

**Sample output**

```output
3
```

<details class="spoiler">
<summary>Hint for 06</summary>

Push-relabel or Dinic.

</details>

<details class="spoiler">
<summary>More test cases for 06</summary>

**Test 1** — A second small case

```input
4 5 0 3
0 1 3
0 2 2
1 2 5
1 3 2
2 3 3

```

```output
5
```

**Test 2** — An edge case

```input
2 2 0 1
0 1 4
0 1 6

```

```output
10
```

**Test 3** — A random case

```input
5 7 0 4
2 3 10
1 0 2
3 1 3
1 3 5
1 3 5
4 1 5
0 4 8

```

```output
8
```

**Test 4** — A larger case

```input
3 2 0 2
1 0 4
2 1 4

```

```output
0
```

**Test 5** — Another large case

```input
5 8 0 4
4 1 7
2 1 7
0 3 7
1 4 4
2 4 5
2 0 4
0 1 10
3 4 8

```

```output
11
```

</details>

</details>

### Where to return if you get stuck

- Task 01: augmentations in [[GR-13.01]].
- Task 02: prices in [[GR-13.02]].
- Task 03: the cut in [[GR-13.04]].
- Task 04: König in [[GR-13.05]].
- Task 05: splitting in [[GR-13.06]].
- Task 06: heights in [[GR-13.07]].

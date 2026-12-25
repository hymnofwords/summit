---
id: GR-03.03
title: "BFS over states (position plus extra information)"
level: L4
hard: false
prereqs: [GR-03.02]
cues: ["BFS over states", "state space search", "position plus extra information", "state is more than the position", "implicit graph", "BFS on pairs", "state graph", "number of states", "encode a state as an index", "layers of the same grid", "cell and number of breaks used", "cell and parity of steps", "bitmask as part of the state", "jug pouring", "puzzle search with BFS", "shortest sequence of operations", "what does the future depend on"]
---

> [!story] The hiker with a punch card
> Anan hikes through a mountain park. At some gates a ranger stamps a punch card, and the card has room for three stamps. Anan stands at a gate with one stamp left and asks: "Which way to the car park?" The answer depends on the gate **and** on how many stamps are left. With three stamps the best way goes through two stamped gates. With none left, the same gate offers only the long open road. A map that shows only gates cannot answer the question. A map that shows *gate plus stamps left*, with one copy of the park for every number of stamps, can.

Plain BFS looks at **positions**: nodes, or cells of a grid. It works when the future of a walk depends only on where you stand. Many problems break this. How many moves you may still make, which key you hold, whether the number of steps so far is even or odd, how much water is in each jug: any of these changes what you may do next. The fix is to widen the idea of a node. A node is a **state**: everything that affects what can happen next and what the answer is. BFS then runs over states instead of positions.

This is the most useful widening in the whole BFS family. Once you see it, puzzles, games and many grid problems turn into the same loop you already have.

### The picture: layers of the same map

> [!picture] One copy of the map for every value of the extra part
> The punch card turns one map into several layers. Each layer is a copy of the park for one number of stamps left.
>
> | In the park | In the program |
> |---|---|
> | a gate | the position part of a state: a cell, a node |
> | stamps left on the card | the extra part: `used`, `mask`, `parity` |
> | a gate with 2 stamps left, a gate with 1 stamp left | two different states, two different nodes |
> | walking along an open road | an edge inside a layer: the extra part does not change |
> | having a stamp punched | an edge between layers: the extra part changes |
> | the car park, with any number of stamps left | the goal: many states count as arrival |
> | the number of layers | the size of the extra part: this multiplies the work |

![Three copies of a three by three grid side by side, labelled breaks used equal to zero, one and two. The cells with a wall are dashed. Arrows labelled into a wall lead from the first copy to the second and from the second to the third. Text below says the layers are not drawn in the code because the extra number is part of the index.](img/layers.svg)

The picture shows the idea for a grid where you may break walls. Walking over open floor stays inside a layer. Walking into a wall moves you to the next layer, because one more break has been used. The shortest way in this big graph of layers is the answer.

The trace is a puzzle with no grid: two jugs of 3 and 5 litres, and the aim to get exactly 4 litres in one of them. A state is the pair (litres in the first jug, litres in the second). The table lists the states found at each level of the search, then the way back from the goal.

{{trace: GR-03/jugs.trace.md}}

### The idea in plain words

**Ask what the future depends on.** Write down everything that decides which moves are allowed and what they cost. Position is one part. If something else matters, add it. Test the choice with this question: "If two situations have the same state, can they ever lead to different answers?" If so, the state is missing something.

**A state is a node, a move is an edge.** The graph of states may be huge, and you never build it. You generate the neighbours of a state when you take it out of the queue, exactly as you do for a grid cell.

**Count the states before you code.** If the position part has `P` values and the extra part has `E` values, the graph has up to `P * E` nodes. BFS visits each once and looks at each edge once. A grid of a million cells with ten values for the extra part has ten million states: possible, but near the limit. With a million values it is impossible.

**Encode the state as one number.** A distance array wants an integer index. For a pair `(cell, used)` with `used` in `0..k`, use `cell * (k + 1) + used`. For a pair `(a, b)` of litres, use `a * (B + 1) + b`. For a set of items, use a bitmask. Decoding is a division and a remainder.

**Start and goal.** The search starts from the initial state. It ends when any state that satisfies the goal is taken out of the queue. The goal may be several states: "any number of breaks used".

**Unweighted still means BFS.** Each move counts as one step, so BFS over states gives the fewest moves. If moves have costs 0 or 1, use [[GR-03.02]] on the state graph. If they have other costs, use Dijkstra on it ([[GR-04]]).

**Forget what does not matter.** Keep the state small. If the order of the moves does not matter, do not store it. If only the parity of a count matters, store the parity, not the count.

### A tiny example by hand

A walking problem: from the top left to the bottom right of a grid, you may step into at most `k` wall cells (`#`). Open cells (`.`) are free to enter. Here is a grid with 5 rows and 3 columns:

| row | column 1 | column 2 | column 3 |
|:---:|:---:|:---:|:---:|
| 1 | . | . | . |
| 2 | # | # | . |
| 3 | . | . | . |
| 4 | . | # | # |
| 5 | . | . | . |

1. **With** `k = 0` no wall may be entered. The only way is the long snake: right along row 1, down column 3, left along row 3, down column 1, right along row 5. That is 2 + 2 + 2 + 2 + 2 = 10 steps.
2. **With** `k = 1` one wall may be entered. Walk right along row 1 to (1,3), down through (2,3) and (3,3), then step down into the wall (4,3), which uses the one break, and on to (5,3). That is 2 + 2 + 1 + 1 = 6 steps.
3. **With** `k = 2` the answer is still 6, because 6 is the straight-line distance (4 rows down and 2 columns across), and no walk can be shorter.

So the answers for `k = 0, 1, 2` are 10, 6, 6. A search that remembers only the cell cannot get these, because (3,3) with no breaks left and (3,3) with one break left lead to different futures.

### The precise version

The state of the wall-breaking walk is `(row, column, used)`. Index it as one number, and keep the three parts easy to get back with a small helper:

{{code: GR-03/snippets.cpp region=state-index}}

The search is the BFS loop you know. A neighbour is allowed if it is inside the grid and if entering it does not push `used` above `k`:

{{code: GR-03/breaks.teach.cpp region=solve}}

The other example has no grid. The state is a pair of litres and the six moves are written out in one table. The loop is the same:

{{code: GR-03/jugs.teach.cpp region=solve}}

The next run shows how the number of states and the work grow with `k` on a 60 by 60 grid:

{{code: GR-03/states.run.md}}

Rules to remember:

1. **Define the state first**, in words: what everything depends on.
2. **Count the states** (`positions × extra values`) and compare with the limits.
3. **Pack the state into one integer** and use a plain `vector` for `dist`, if it fits in memory.
4. **Mark a state when you push it**, as in every BFS.
5. **Stop on any goal state**, and remember the goal may be many states.
6. **Do not store what the answer does not need.** A smaller state is faster and less error-prone.

### Why it works

**In one breath.** The state graph is an ordinary unweighted graph whose nodes are states and whose edges are legal moves, so BFS finds the fewest moves between two of its nodes.

**The full argument.** Let `G` be the graph whose nodes are all states and whose edges join a state to every state reachable by one legal move. A sequence of legal moves from the start is exactly a walk in `G` from the start state, and the number of moves is the length of the walk. The question "fewest moves to reach a goal" is the same as "the length of the shortest walk in `G` from the start to any goal state". `G` is unweighted, so GR-02's BFS argument applies unchanged: the first time a state is taken from the queue, its distance is the shortest possible, and the first goal state taken out gives the minimum. The only thing to check is that the state is *complete*: if two situations map to the same state, they must have the same set of legal moves and the same goal status. Otherwise a walk in `G` might not correspond to a real sequence of moves.

**The size bound.** There are at most `P * E` states and each has a bounded number of moves (four for a grid, six for the jugs). So the work is `O(P * E)`.

**Check on the tiny examples.** In the trace the first state with 4 litres is found at level 6, and the way back from it gives six operations. In the wall grid the three answers 10, 6, 6 come from the three searches with `k = 0, 1, 2`. The stress tests compare each search with a plain program that relaxes every state until nothing changes, on a thousand random puzzles and grids.

### What it costs

The cost is the number of states times the number of moves per state. For the wall problem it is `O(h * w * (k + 1))`. The run shows that on a 60 by 60 grid the number of states visited grows in step with `k + 1`. For the jugs it is `O(A * B)`: with jugs up to 1000 litres that is a million states, which is fine.

Memory is the distance array, which has one entry per state. For `10^7` states and `int` entries that is 40 MB. If memory is tight, use a `vector<char>` for visited and store the level in the queue.

### Example problem E1: two jugs

> **Problem.** Two jugs hold at most `A` and `B` litres and start empty. There is a tap and a drain. One operation is: fill a jug to the top, empty a jug, or pour one jug into the other until the first is empty or the second is full. Print the fewest operations after which one of the jugs holds exactly `T` litres, or `-1` if that is impossible.
>
> Limits: `1 ≤ A, B ≤ 1000`, `0 ≤ T ≤ 2000`.
>
> Example: `A = 3`, `B = 5`, `T = 4` has answer 6 (see the trace).

**Plan.**
1. **State** `(a, b)` with `0 ≤ a ≤ A` and `0 ≤ b ≤ B`, stored as `a * (B + 1) + b`.
2. **Start** at `(0, 0)`.
3. **Moves** from `(a, b)`: `(A, b)`, `(a, B)`, `(0, b)`, `(a, 0)`, and the two pours. A pour from the first to the second moves `min(a, B - b)` litres.
4. **Stop** when a state has `a == T` or `b == T`.

{{code: GR-03/jugs.teach.cpp region=solve}}

The six moves are listed in one array so that no move is forgotten. A move may lead back to the same state (filling a jug that is already full); the distance test `dist[j] == -1` ignores it. The goal test is done when a state is taken out, so the very first state taken out that holds `T` litres gives the shortest answer. If `T` is larger than both jugs, the queue empties and the answer is `-1`.

The program was compared with a plain one that relaxes the six operations from every state until nothing changes (Bellman–Ford style). The random inputs have `A` and `B` from 1 to 9 and `T` from 0 to a little above the larger jug. The hand-made inputs include `T = 0` (answer 0), `T` equal to a capacity, `T` larger than both jugs, `3 5 4`, `2 4 3` (impossible: all reachable amounts are even), `4 6 5`, and equal jugs.

**Cost.** `O(A * B)`.

**Contest version.**

{{code: GR-03/jugs.contest.cpp region=snippet}}

### Example problem E2: walls you may break

> **Problem.** A grid has `h` rows and `w` columns; each cell is open (`.`) or a wall (`#`). The top left and bottom right cells are open. In one step you move to one of the four neighbouring cells. Entering a wall cell uses up one of your `k` breaks. Print the fewest steps from the top left to the bottom right, or `-1` if it cannot be done with `k` breaks.
>
> Limits: `1 ≤ h, w ≤ 300`, `0 ≤ k ≤ 100`.
>
> Example: the grid of the tiny example has answers 10, 6 and 6 for `k = 0, 1, 2`.

**Plan.**
1. **State** `(r, c, used)` where `used` is the number of breaks used so far, stored as `(r * w + c) * (k + 1) + used`.
2. **Start** `(0, 0, 0)`.
3. **Moves** to each of the four neighbours; if the neighbour is a wall, `used` goes up by one, and a move that would make `used > k` is skipped.
4. **Stop** at the first state whose cell is the bottom right, whatever `used` is.

{{code: GR-03/breaks.teach.cpp region=solve}}

The first arrival at the goal cell, in any layer, is the shortest, because BFS takes states in order of distance. The goal cell is not a single state but `k + 1` states, one in each layer, and the test is on the cell only.

The program was compared with a plain one that relaxes the distance of every `(cell, used)` pair until nothing changes. The random inputs have grids up to 6 by 6, `k` up to 3, and a wall density between 10% and 70%. The hand-made inputs include one open cell, a row `.#.` with `k = 0` (answer -1) and `k = 1` (answer 2), a diagonal of walls, a fully walled middle row with `k = 1` (impossible) and with `k = 2` (answer 4), and a snake with different `k`.

**Cost.** `O(h * w * (k + 1))`. With the limits above that is about nine million states, which fits.

**Contest version.**

{{code: GR-03/breaks.contest.cpp region=snippet}}

### Where the picture breaks

> [!picture] Where the layers stop helping
> The layered map explains the extra index. It hides some points.
>
> | The layers say | What to remember |
> |---|---|
> | the number of layers is small | the extra part may be large, for example a bitmask of 20 items has a million values. The product can be too big, and then you need another method |
> | each layer is a copy of the map | the layers differ only by the extra index; the code does not copy anything |
> | moving between layers is one-way | in some problems the extra part can go down as well as up (a jug can be emptied). The state graph is then not layered, but BFS still works |
> | the goal is one place | several states may count as the goal. Test the part that matters |
> | all states are reachable | often only a small share is. Use the visited test to skip the rest, and do not allocate by the worst case if memory is short |
> | more breaks are always worse for the future | fewer used is never worse. That fact lets you prune some states with a cleverer search; BFS over all of them is simpler and fast enough here |

### Mistakes and misconceptions

> [!watch] Keeping only the position in `dist`
> If `dist` is indexed by the cell alone, a cell reached first with many breaks used blocks a later, cheaper visit with fewer used. The answer may be too large or `-1`. Index by the whole state.

> [!watch] Forgetting to count the states
> The grid has 1000 × 1000 cells, and up to 1000 walls may be broken. "BFS is linear", you say. But the states are (cell, breaks): 10^9 of them, and an `int` for each needs 4 GB. With at most 10 breaks it would be 11 million, and fine. Multiply `positions × extra` before you write code.

> [!watch] Putting too much into the state
> Storing the whole path, or a counter that does not affect the future, multiplies the states for nothing. Keep only what changes the set of moves or the goal.

> [!watch] Testing the goal on a single state
> The grid has two open cells and no wall, and `k = 1`. The walk needs one step and breaks nothing, so it arrives in the layer "0 broken". If you look only at (goal, 1 broken), this state is never reached, and you print −1. Stop when the **cell** is the goal, in any layer.

> [!watch] Encoding with the wrong base
> The index `cell * (k + 1) + used` needs `k + 1` slots because `used` can be `0` to `k` inclusive. Using `k` as the base collides two states.

> [!watch] Using DFS for shortest answers
> A depth-first search over states may find a goal, but not the nearest one. For the fewest moves you need BFS, a distance array and the order of the queue.

> [!watch] Moving first and testing the budget afterwards
> With `k = 1`, a robot that has used its one break walks into another wall. The index `cell * 2 + 2` is the same as `(cell + 1) * 2 + 0`. So it stands in the next cell with a full budget, and the answer gets too small. Test `used < k` before you compute the new index.

### Check yourself

**1. What is the state?** A robot moves on a grid and carries a battery that loses one unit per step and cannot go below 0. What is the state for the question "can it reach the exit"?

<details class="answer">
<summary>Show answer</summary>

`(row, column, battery left)`. Two visits to the same cell with different battery levels lead to different futures. The number of states is cells times (battery capacity + 1).

</details>

**2. Count.** A grid has 500 rows and 500 columns, and the extra part has 50 values. How many states are there, and is BFS over them reasonable?

<details class="answer">
<summary>Show answer</summary>

`500 * 500 * 50 = 12 500 000` states. With four moves each, that is about fifty million edge checks, which is fine in a few seconds, and an `int` distance array takes 50 MB.

</details>

**3. Hand run.** Jugs 2 and 4, target 1. What does the search conclude, and why?

<details class="answer">
<summary>Show answer</summary>

`-1`. Every amount that can ever be in either jug is even, since both capacities are even and each operation adds or removes an even amount or a whole jug. The queue empties without a jug reaching 1.

</details>

**4. Encode.** A state is `(cell, used)` with `used` from 0 to 3, and the cell number is 17. Which index is `(17, 2)`, and how do you get both parts back?

<details class="answer">
<summary>Show answer</summary>

There are 4 values of `used`, so the index is `17 * 4 + 2 = 70`. Back: `cell = 70 / 4 = 17` and `used = 70 % 4 = 2`.

</details>

**5. Goal states.** In the wall problem, why is it enough to stop at the first state whose cell is the bottom right corner?

<details class="answer">
<summary>Show answer</summary>

BFS takes states in order of distance, so the first one taken out with that cell has the smallest number of steps among all layers. Any later one has an equal or larger distance.

</details>

**6. Spot the bug.** A student declares `vector<int> dist(h * w, -1)` for the wall problem and writes `dist[r * w + c]`. What goes wrong?

<details class="answer">
<summary>Show answer</summary>

Two different states with the same cell share one slot. A cell first reached with many breaks used blocks a later visit with fewer breaks, which could have led further. The distance array needs one entry per `(cell, used)`.

</details>

### Variants and extensions

- **Parity as the extra part.** "Reach node `n` in an even number of steps" has the state `(node, parity of steps)`: two layers.
- **A bitmask as the extra part.** Keys and doors, items collected, towers visited: the state is `(position, mask)` and the number of states is `P * 2^m`. It works for about `m ≤ 20`.
- **Several moving things.** Two or more robots on one map give a state with several positions. The number of states is the product, so it stays small only for small maps.
- **Costs on the moves.** When moves have different costs, use 0-1 BFS for costs 0 and 1 ([[GR-03.02]]) or Dijkstra on the state graph ([[GR-04]]).
- **Search from both ends.** For a huge state graph with a known goal, search from the start and from the goal at once and stop when they meet; this is for later ([[SRC-07]]).

### What to practise next

- Go on to [[GR-03.04]] to learn how to detect a cycle in a graph.
- Take any grid problem you have solved with a plain BFS and add one extra rule (a key, a limited number of turns). Write the state first, then the code.
- Count the states in your last three solutions that used BFS over states, and check that the product fits the limits.

### Quick recap

- A state is everything that affects the future moves and the answer, not only the position.
- BFS over states is the same loop with a larger node; the neighbours are generated when needed.
- Count `positions × extra values` first, and pack the state into one integer.
- Goal states may be several; test the part that matters.
- The cost grows with the size of the extra part: `O(P * E)`.
- A distance array indexed by position alone is the most common bug.

## The 60-second version

Plain BFS finds the fewest steps when every step counts the same and the position is all that matters. Four small changes cover most of what the contests add to it. Start the queue with several sources at once. Let a free step go to the front of a deque. Widen the node into a state when the position is not enough. Keep three colours, or a parent for every node, when the question is about a cycle.

- With several starting places, put all of them in the queue at distance 0 and run one BFS. Each node gets the distance to its nearest start ([[GR-03.01]]).
- When steps cost 0 or 1, use a deque. A step of cost 0 goes to the front, a step of cost 1 goes to the back, and a node is queued again only when its distance gets strictly smaller ([[GR-03.02]]).
- When the future depends on more than the position, the node is a state: position plus a count, a parity, a bitmask. Count the states first, then pack them into one integer ([[GR-03.03]]).
- A cycle in an undirected graph is an edge to a seen node that is not the edge you arrived by (compare edge ids, not parent nodes). In a directed graph it is an arrow into a grey node ([[GR-03.04]]).
- To print a cycle, keep `parent` and walk back from the node where the closing edge starts. For one arrow per node, walk and note the step of each node, and the first repeat starts the cycle ([[GR-03.05]]).
- To model a story, list the states and the legal moves, remove the illegal states, and pick the tool from the question ([[GR-03.06]]).

## Use this when

**Distances start from several places at once**, such as the nearest depot, the time a fire spreads, or the farthest point from a set of sources ([[GR-03.01]]).

**Each step either costs nothing or costs one unit**: walls you may break, turns against an arrow, a change of line ([[GR-03.02]]).

**A plain BFS gives answers that are too small** because the position hides something: a counter, a parity, a set of items ([[GR-03.03]]).

**The statement asks whether a process can go on for ever**, whether a set of rules contains a circle, or whether a network of cables is a forest ([[GR-03.04]], [[GR-03.05]]).

**The statement is a story, not a graph**: puzzles, locks, jugs, crossings ([[GR-03.06]]).

**Not this article:**
- Shortest paths with other costs: [[GR-04]].
- Ordering tasks that depend on each other, and strongly connected components: [[GR-06]] and [[GR-07]].
- Plain BFS, DFS and connected components: [[GR-02]].
- Cycle detection with union-find: [[DS-06]].

## When you're stuck on a problem like this

Walk down these seven checks in order. Stop at the first line that exposes the problem.

1. **Is the graph given, or do you have to build it?** Write down what a node is and what an edge is, in words ([[GR-03.06]]).
2. **Are there several starts?** Put all of them in the queue before the loop begins ([[GR-03.01]]).
3. **What does one step cost?** All equal: BFS. Zero or one: a deque. Anything else: [[GR-04]] ([[GR-03.02]]).
4. **Does the position decide the future?** If two visits to the same place can have different futures, add the missing part to the node ([[GR-03.03]]).
5. **How many states are there?** Multiply the sizes of the parts and compare with the limits before writing code ([[GR-03.03]]).
6. **Is the graph directed?** Directed needs three colours; undirected needs the arrival edge id ([[GR-03.04]]).
7. **What can the loop meet?** Self-loops, repeated edges, several components, and an unreachable goal ([[GR-03.04]], [[GR-03.05]]).

## Cheat card

**Write it like this.**

| You want | You write |
|---|---|
| Distances from many sources | `for each source s: dist[s] = 0, push s;` then the normal BFS loop |
| Many sources, a single start | a node 0 with edges of length 1 to every source, then BFS from node 0 |
| Free and paid steps | `if (d + c < dist[u]) { dist[u] = d + c; c == 0 ? dq.push_front(u) : dq.push_back(u); }` |
| State index for `(cell, used)` | `cell * (k + 1) + used`; back with `/ (k + 1)` and `% (k + 1)` |
| Undirected cycle | skip the arrival edge by id; a seen node met by another edge is a cycle |
| Directed cycle | colours 0, 1, 2; an arrow into colour 1 is a cycle; set 2 when the node is done |
| Print the cycle | `for (x = v; x != w; x = parent[x]) path.push_back(x); path.push_back(w); reverse(path)` |
| One arrow per node | `step[v] = t++` until a node is seen twice; tail `= step[v]`, cycle `= t - step[v]` |

**Numbers to remember.** A grid of `10^6` cells with a counter of up to 10 values is `10^7` states, which is the limit of what fits. A forest with `n` nodes and `c` pieces has `n - c` edges, and more means a cycle. Long chains of `2 * 10^5` nodes can overflow the call stack of a recursive search.

**The three most common bugs.** Skipping the parent node, not the parent edge, in an undirected graph. Indexing `dist` by the position only, when the state has more parts. Forgetting to start the search from every unvisited node.

### Practice assignment · Four problems

These four tasks read their input from standard input and print the answer. They practise the multi-source search with a tie-break and an unreachable case (01), the deque with a free and a paid step (02), the state with a parity (03) and the walk to the first repeated node (04).

**Run your code locally.** Open `learn/work/GR-03/Practice`, write your solution in `01.cpp` (through `04.cpp`), and run `node check.mjs 01` from that folder.

#### 01 · The loneliest node

A town has `n` nodes numbered 1 to `n` (`1 ≤ n ≤ 2 * 10^5`) and `m` two-way roads (`0 ≤ m ≤ 3 * 10^5`). A road joins two different nodes, and two nodes may have several roads. There are `k` depots (`1 ≤ k ≤ n`) at different nodes. The distance of a node to the depots is the smallest number of roads from it to any depot. Find the node whose distance to the depots is the largest. If several nodes share the largest distance, print the smallest number. If some node cannot reach any depot, print `-1`.

The first line holds `n`, `m` and `k`. The second line holds the `k` depots. Each of the next `m` lines holds two nodes joined by a road. Print `v d`, the node and its distance, or `-1`.

**Sample input**

```input
6 5 2
1 6
1 2
2 3
3 4
4 5
5 6

```

**Sample output**

```output
3 2
```

<details class="spoiler">
<summary>Hint for 01</summary>

Put all depots in the queue at distance 0 before the loop starts, and run one BFS. Do not run one search per depot: with 40 depots and 200,000 nodes that is too slow, and the single search gives the distance to the nearest depot directly. At the end, look at the nodes in order. If one has no distance, print `-1`. Otherwise keep the first node with the largest distance, and use `>` and not `>=` so that ties keep the smaller number.

</details>

<details class="spoiler">
<summary>More test cases for 01</summary>

**Test 1** — Two pieces: one has no depot, so the answer is `-1`

```input
4 2 1
1
1 2
3 4

```

```output
-1
```

**Test 2** — A single node that is itself the depot

```input
1 0 1
1

```

```output
1 0
```

**Test 3** — A path with depots at nodes 7 and 4; the farthest node is node 1

```input
7 6 2
7 4
1 2
2 3
3 4
4 5
5 6
6 7

```

```output
1 3
```

**Test 4** — A big input: 200,000 nodes, about 300,000 roads and 40 depots

This case is too long to print here. The local checker runs it as test 4 of this task.

</details>

#### 02 · Fewest walls

A map is a grid with `h` rows and `w` columns (`1 ≤ h, w ≤ 1000`). Each cell is open (`.`) or a wall (`#`). The top left and the bottom right cells are open. In one step you move to one of the four neighbouring cells, and you may enter a wall cell by breaking it. Print the smallest number of wall cells you must enter to get from the top left cell to the bottom right cell. A wall cell that you enter twice counts twice.

The first line holds `h` and `w`. Each of the next `h` lines holds one row of the grid.

**Sample input**

```input
5 5
.....
##..#
...##
..##.
..#..

```

**Sample output**

```output
1
```

<details class="spoiler">
<summary>Hint for 02</summary>

Entering an open cell is free and entering a wall costs 1, so this is a shortest path with steps of cost 0 and 1. Use a deque. When a neighbour gets a better distance, put it at the front if the step was free and at the back if it cost 1. All four directions must be allowed: the best way may go up or to the left to get around a block. The distance array starts at a large value, not at `-1`.

</details>

<details class="spoiler">
<summary>More test cases for 02</summary>

**Test 1** — A winding free route exists, so the answer is 0

```input
5 4
....
..#.
##..
#..#
##..

```

```output
0
```

**Test 2** — One cell

```input
1 1
.

```

```output
0
```

**Test 3** — A grid that is almost all wall

```input
3 3
.##
###
##.

```

```output
3
```

**Test 4** — A big input: 1000 by 1000 with 45% walls

This case is too long to print here. The local checker runs it as test 4 of this task.

</details>

#### 03 · Even number of steps

A network has `n` nodes (`1 ≤ n ≤ 2 * 10^5`) and `m` two-way cables (`0 ≤ m ≤ 3 * 10^5`). A cable joins two different nodes, and two nodes may have several cables. A walk may use a cable many times and may visit a node many times. Print the smallest even number of cables in a walk from node 1 to node `n`, or `-1` if there is no walk with an even number of cables. When `n = 1`, the empty walk has 0 cables, so the answer is 0.

The first line holds `n` and `m`. Each of the next `m` lines holds the two nodes of a cable.

**Sample input**

```input
5 5
1 2
2 3
3 1
3 4
4 5

```

**Sample output**

```output
4
```

<details class="spoiler">
<summary>Hint for 03</summary>

The state is the pair (node, parity of the number of cables used so far). Start at (1, even). A cable changes the parity. Run a BFS over these `2n` states and read the distance of (`n`, even). Taking the plain shortest walk and checking whether its length is even is not enough: a longer walk that goes round an odd cycle may have the right parity. If the graph has no odd cycle, every walk to node `n` has the same parity, and the answer may be `-1`.

</details>

<details class="spoiler">
<summary>More test cases for 03</summary>

**Test 1** — One node and no cables

```input
1 0

```

```output
0
```

**Test 2** — Two nodes with one cable: every walk has an odd length

```input
2 1
1 2

```

```output
-1
```

**Test 3** — A triangle: the direct cable is odd, so the way through the third node is the answer

```input
3 3
1 2
2 3
1 3

```

```output
2
```

**Test 4** — A big input: a path of 200,000 nodes with one short cut

This case is too long to print here. The local checker runs it as test 4 of this task.

</details>

#### 04 · Tail and loop

There are `n` nodes (`1 ≤ n ≤ 2 * 10^5`) and every node `i` has exactly one arrow to `next[i]`, a node between 1 and `n` (it may be `i` itself). A traveller starts at node `s` and keeps following the arrows. The nodes the traveller meets before the first node that has been met earlier form the tail. The nodes after that form the cycle the traveller goes round for ever. Print the number of nodes in the tail and the number of nodes in the cycle.

The first line holds `n` and `s`. The second line holds `next[1]`, ..., `next[n]`.

**Sample input**

```input
6 6
2 3 4 5 3 1

```

**Sample output**

```output
3 3
```

<details class="spoiler">
<summary>Hint for 04</summary>

Walk from `s` and write down the step number at which each node is first met, in an array filled with `-1`. Stop at the first node that already has a number. If that node was met at step `a` and the walk has made `t` steps in all, the tail has `a` nodes and the cycle has `t - a` nodes. The tail is 0 when `s` itself lies on the cycle. Do not use recursion: the walk can be 200,000 steps long.

</details>

<details class="spoiler">
<summary>More test cases for 04</summary>

**Test 1** — The start lies on the cycle, so the tail is empty

```input
3 2
2 3 1

```

```output
0 3
```

**Test 2** — One node that points to itself

```input
1 1
1

```

```output
0 1
```

**Test 3** — A chain of four nodes that ends in a node pointing to itself

```input
5 1
2 3 4 5 5

```

```output
4 1
```

**Test 4** — A big input: a tail of 100,000 nodes and a cycle of 100,000 nodes

This case is too long to print here. The local checker runs it as test 4 of this task.

</details>

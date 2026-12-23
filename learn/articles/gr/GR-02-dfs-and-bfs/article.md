## The 60-second version

Two searches cover almost every "what can I reach, and how far?" question on a graph. **Depth-first search** goes deep along one road and steps back when stuck, and it is the tool for reachability, components, regions and colouring. **Breadth-first search** spreads in rings with a queue, and it is the tool for the fewest steps when every edge counts as 1. Both mark a node at discovery, and adjacency-list traversal costs `O(n + m)`. Here n is the number of nodes and m the number of edges. The memory for the graph itself is O(n + m), with O(n) extra search storage.

- A search marks a node on entry (or on push) so each node is handled once. The mark is what ends the search on a cycle ([[GR-02.01]]).
- Use an explicit stack when the graph can be a long path or a snaking grid: a recursion `10^5` deep may crash. Use a pointer per node when the visit order must match the recursive one ([[GR-02.01]]).
- A connected component is found by scanning all nodes and starting one search from each node that has no label yet. Labels answer "same group?" in `O(1)` ([[GR-02.02]]).
- A grid is a graph with no edge list: two direction arrays and a bounds test give the neighbours. A fill from one cell finds one region; a scan finds them all; a fill from the border finds what is not enclosed ([[GR-02.03]]).
- Breadth-first search sets `dist[w] = dist[v] + 1` when `w` is pushed, starts the source at 0 and all other distances at `-1`, and discovers each reachable node at its shortest distance. DFS can find a shortest path by chance but cannot guarantee one ([[GR-02.04]]).
- Remember the discoverer, `parent[w] = v`, once. Walk back from the target, add the start, reverse. In a tree climb the deeper end until the climbs meet ([[GR-02.05]]).
- Two colours by search: a new neighbour gets the other colour, a coloured neighbour with the same colour is a clash, and a clash means an odd cycle. A graph with `c` components and no clash has `2^c` colourings ([[GR-02.06]]).

## Use this when

**The question is about what can be reached:** reachability, groups of connected nodes, regions of a grid, nodes that cannot get out ([[GR-02.01]], [[GR-02.02]], [[GR-02.03]]).

**The question is about the fewest moves** in a graph, a grid or an implicit state space where every move costs 1 ([[GR-02.04]]).

**You must print the route,** as well as the length, in a graph or a tree ([[GR-02.05]]).

**Statements say "must be different" or "must be the same"** and you must decide whether they can all hold ([[GR-02.06]]).

**Not this article:**
- Storing the graph, edge lists and matrices: [[GR-01]].
- Moves with weights 0 and 1, and cycle detection: [[GR-03]].
- Shortest paths with general weights: [[GR-04]].
- Strongly connected components and ordering a directed graph: [[GR-06]], [[GR-07]].

## When you're stuck on a problem like this

Walk down these seven checks in order. Stop at the first line that exposes the bug.

1. **Is the node marked before the search goes on?** Marking after the loop lets a cycle run for ever ([[GR-02.01]]).
2. **Is the graph directed?** Reachability follows arrows, so reverse the edges when the question is "who can reach me" ([[GR-02.01]]).
3. **Do you search from every unvisited node?** A search from node 1 sees only its own component ([[GR-02.02]]).
4. **Are the bounds tested before the cell is read?** And `h` for rows, `w` for columns ([[GR-02.03]]).
5. **Is the distance set when the node is pushed,** and is the queue a queue? A stack can lead you down a longer route first ([[GR-02.04]]).
6. **Is the source marked as its own parent,** the route reversed, and an unreached target handled before the walk back? ([[GR-02.05]])
7. **Can you distinguish an uncoloured node?** Start at `-1`, use `0` and `1` for the two colours, and check every edge whose endpoints already have colours ([[GR-02.06]]).

## Cheat card

**Write it like this.**

| You want | You write |
|---|---|
| Reachable set | `seen[start] = 1; stack = {start};` pop, push each unseen neighbour after marking it |
| Order that matches recursion | stack plus `next[v]`: take `adj[v][next[v]++]`, pop when the list is used up |
| Components | `for s in 1..n: if (!label[s]) { label[s] = ++count; search from s }` |
| Grid neighbours | `const int DR[4] = {-1, 1, 0, 0}, DC[4] = {0, 0, -1, 1};` then bounds, then the cell |
| What cannot reach the border | fill from every border cell (or from a ring added round the grid); count the unmarked |
| Distances | `dist` all `-1`; `dist[w] = dist[v] + 1` when pushed; queue as a vector with `head` |
| Route | `parent[w] = v` once; `for (v = t; v != s; v = parent[v])`, add `s`, reverse |
| Two colours | `colour[w] = colour[v] ^ 1`; clash when `colour[w] == colour[v]` |
| Same or different labels | `colour[w] = colour[v] ^ s` along an edge labelled `s` |
| Number of colourings | `2^components`, or 0 if any clash |

**Numbers to remember.** A search costs `O(n + m)`; a grid costs `O(hw)`. A long path can exceed the available recursion stack; use an explicit stack for large inputs. The shortest way across an open `n × n` grid is `2(n - 1)` moves. In the 400 by 400 example, the stated neighbour order makes DFS's first route 200 times as long as the shortest route; another order can produce a different route. The measured random graphs illustrate a component-size transition; input graphs can have very different structures.

**The three most common bugs.** A mark set too late or a missing reverse edge. A `seen` or `label` table that is not reset between test cases, or a loop that does not start from every node. A route printed in the wrong order, or a walk back from an unreached target.

### Practice assignment · Six problems

Each task asks for one complete C++20 program. They practise a search on the reversed graph (01), component sizes (02), a fill from the border of a grid (03) and breadth-first search over a graph made of stops and lines (04). Finish with a shortest route that breaks ties (05) and a seating plan that must work across every group (06).

**Run your code locally.** Open `learn/work/GR-02/Practice`, write your solution in `01.cpp` (through `06.cpp`), and run `node check.mjs 01` from that folder.

#### 01 · Who can warn the chief

Read `n` (`1 ≤ n ≤ 10^5`) and `m` (`0 ≤ m ≤ 2 · 10^5`), then `m` lines `a b`: person `a` can pass a message directly to person `b`, but not the other way round. Loops and repeated lines may appear. Person 1 is the chief. A person can **warn** the chief if a chain of direct messages leads from them to the chief. Print how many people other than the chief can warn the chief.

**Sample input**

```input
6 7
2 1
3 2
4 3
1 5
6 5
5 6
3 3

```

**Sample output**

```output
3
```

<details class="spoiler">
<summary>Hint for 01</summary>

A search from person 1 finds who the chief can reach, which is the wrong direction. Store each line `a b` reversed, as `back[b].push_back(a)`, and search from 1 in that graph: the people it finds are exactly those with a chain of messages to the chief. Use an explicit stack, because a chain of 100,000 people is a likely test. Mark a person when pushing, count every person taken from the stack, and subtract one for the chief. In the sample, 2 sends to 1, 3 to 2, and 4 to 3, so 2, 3 and 4 can warn the chief, while 5 and 6 only talk to each other and the chief.

</details>

<details class="spoiler">
<summary>More test cases for 01</summary>

**Test 1** — One person and no messages

```input
1 0

```

```output
0
```

**Test 2** — A chain in which the chief sends to 2, 2 to 3 and 3 to 4, and nobody sends towards the chief

```input
4 3
1 2
2 3
3 4

```

```output
0
```

**Test 3** — A cycle of five people that leads round to the chief

```input
5 5
2 1
3 2
4 3
5 4
1 5

```

```output
4
```

**Full-size local test.** The local checker also runs the maximum-size fixture stored in `Practice/tests.json`.

</details>

#### 02 · Group sizes

Read `n` (`1 ≤ n ≤ 10^5`) and `m` (`0 ≤ m ≤ 2 · 10^5`), then `m` friendships `a b` (loops and repeated pairs may appear). A **group** is a set of people connected by chains of friends, as large as possible. Print the sizes of all the groups on one line, from the largest to the smallest, separated by spaces.

**Sample input**

```input
9 6
1 2
2 3
4 5
6 7
7 8
8 6

```

**Sample output**

```output
3 3 2 1
```

<details class="spoiler">
<summary>Hint for 02</summary>

Scan the people from 1 to `n`. Each person who has not been seen starts a search (a stack or a queue), and the search counts how many people it reaches: that is one group size. Put the sizes in a vector, sort it in decreasing order and print it. Loop over all people, not over the friendships, or people with no friend vanish from the answer. In the sample, `{1, 2, 3}` and `{6, 7, 8}` have three members each, `{4, 5}` has two, and person 9 is alone, so the answer is `3 3 2 1`.

</details>

<details class="spoiler">
<summary>More test cases for 02</summary>

**Test 1** — One person and no friendship

```input
1 0

```

```output
1
```

**Test 2** — Four people with no friendship, so four groups of one

```input
4 0

```

```output
1 1 1 1
```

**Test 3** — Loops and repeated pairs: two pairs of friends and a person with only a loop

```input
5 6
1 1
1 2
2 1
3 4
4 3
5 5

```

```output
2 2 1
```

**Full-size local test.** The local checker also runs the maximum-size fixture stored in `Practice/tests.json`.

</details>

#### 03 · Biggest enclosed pond

Read `h` and `w` (`1 ≤ h, w ≤ 1000`), then `h` lines of `w` characters: `.` is water and `#` is rock. A **pond** is a set of water cells connected by moves up, down, left and right, as large as possible. A pond is **enclosed** if none of its cells is on the border of the grid (row 1, row `h`, column 1 or column `w`). Print the number of cells of the largest enclosed pond, or 0 if there is none.

**Sample input**

```input
7 8
........
.#######
.#...#.#
.#.#.#.#
.#...#.#
.#######
........

```

**Sample output**

```output
8
```

<details class="spoiler">
<summary>Hint for 03</summary>

First fill from every water cell on the border, using one stack that starts with all of them, and mark everything reached. These cells belong to ponds that touch the border. Then scan the grid: every water cell that is still unmarked starts a fill of an enclosed pond, and the fill returns its area. Keep the largest. Use only the four side directions: a diagonal contact does not join two cells. Check the row bound with `h` and the column bound with `w`. In the sample the ring of rock has a pond of 8 cells inside its left part and a pond of 3 cells in its right part, so the answer is 8.

</details>

<details class="spoiler">
<summary>More test cases for 03</summary>

**Test 1** — A three by six grid where a pond of three cells touches only the left edge and one water cell stands alone inside

```input
3 6
######
...#.#
######

```

```output
1
```

**Test 2** — A five by five frame of rock around a pond of nine cells

```input
5 5
#####
#...#
#...#
#...#
#####

```

```output
9
```

**Test 3** — A three by three grid where the centre cell touches water only diagonally

```input
3 3
.#.
#.#
.#.

```

```output
1
```

**Full-size local test.** The local checker also runs the maximum-size fixture stored in `Practice/tests.json`.

</details>

#### 04 · Bus changes

Read `n` (`1 ≤ n ≤ 10^5`) and `m` (`0 ≤ m ≤ 10^5`), then `m` bus lines. A line is written as `k` followed by `k` distinct stops `s₁ … s_k`; the sum of all `k` is at most `2 · 10^5`. A bus on a line can take you from any of its stops to any other of its stops in one ride, without stopping in between. You start at stop 1. Print the fewest rides needed to reach stop `n`, 0 if `n = 1`, or `-1` if it cannot be done.

**Sample input**

```input
7 3
3 1 2 3
3 3 4 5
3 5 6 7

```

**Sample output**

```output
3
```

<details class="spoiler">
<summary>Hint for 04</summary>

Make a graph with two kinds of nodes: the stops `1..n`, and one extra node `n + i` for each line `i`. Join every stop of line `i` to the node of line `i`. A ride is then two steps: from a stop to its line, and from the line to another stop. A breadth-first search from stop 1 gives each node its distance, and the answer is the distance of stop `n` divided by 2, or `-1` if it was never reached. This keeps the number of edges equal to the sum of the `k`, where joining every pair of stops on a line would need up to `k²`. In the sample, the lines `1 2 3`, `3 4 5` and `5 6 7` need three rides from stop 1 to stop 7.

</details>

<details class="spoiler">
<summary>More test cases for 04</summary>

**Test 1** — One stop and no line

```input
1 0

```

```output
0
```

**Test 2** — Two lines that share no stop, so stop 4 cannot be reached from stop 1

```input
4 2
2 1 2
2 3 4

```

```output
-1
```

**Test 3** — Six stops and four lines, with a ride from 1 to 2 and a ride from 2 to 6

```input
6 4
3 1 2 3
2 3 4
3 4 5 6
2 2 6

```

```output
2
```

**Full-size local test.** The local checker also runs the maximum-size fixture stored in `Practice/tests.json`.

</details>

#### 05 · Which shortest route?

Read n and m, then m undirected roads as pairs of towns numbered 1 through n. Print the towns on a shortest route from 1 to n on one line, separated by spaces. Among equal-length routes, choose the one with the smaller town number at the first position where they differ. Print -1 if no route exists. Limits are 1 ≤ n ≤ 100000 and 0 ≤ m ≤ 200000. Pairs can repeat and the two ends can be equal.

**Sample input**

```input
5 5
1 3
3 5
1 2
2 5
2 4

```

**Sample output**

```output
1 2 5
```

<details class="spoiler">
<summary>Hint for 05</summary>

Store the first parent of each town. Which order should you use to visit neighbours? In test 3 the path through 6 wins even though 4 is smaller. Compare the entire routes from town 1.

</details>

<details class="spoiler">
<summary>More test cases for 05</summary>

**Test 1** — Already at the destination

```input
1 0

```

```output
1
```

**Test 2** — The last town is isolated

```input
5 3
1 2
1 3
2 4

```

```output
-1
```

**Test 3** — The smaller last parent gives the wrong route

```input
7 6
1 3
3 4
4 7
1 2
2 6
6 7

```

```output
1 2 6 7
```

**Test 4** — A loop and two copies of the same shortcut

```input
4 6
1 1
1 2
2 3
3 4
1 4
1 4

```

```output
1 4
```

The local checker also tests 100,000 vertices and 200,000 pairs.

</details>

#### 06 · Two tables

Read n and m, then m pairs of rivals among guests numbered 1 through n. Each guest must sit at one of two tables. Either table may be empty. Print YES if every pair of rivals can sit at different tables and NO otherwise. A guest listed as their own rival makes this impossible. Limits are 1 ≤ n ≤ 100000 and 0 ≤ m ≤ 200000. Pairs can repeat and the two ends can be equal.

**Sample input**

```input
6 4
1 2
3 4
4 5
5 3

```

**Sample output**

```output
NO
```

<details class="spoiler">
<summary>Hint for 06</summary>

Start with any unseated guest. A rival must sit at the other table. When this group is finished, look for someone still unseated. The sample hides its conflict away from guest 1.

</details>

<details class="spoiler">
<summary>More test cases for 06</summary>

**Test 1** — A single guest

```input
1 0

```

```output
YES
```

**Test 2** — An impossible request

```input
1 1
1 1

```

```output
NO
```

**Test 3** — Separate groups, both possible

```input
6 4
1 2
3 4
4 5
5 6

```

```output
YES
```

**Test 4** — A square with a repeated rivalry

```input
5 5
1 2
2 3
3 4
4 1
1 2

```

```output
YES
```

The local checker also tests 100,000 vertices and 200,000 pairs.

</details>

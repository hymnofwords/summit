## The 60-second version

Imagine 100,000 towns connected by a single chain of roads. A table with a cell for every ordered pair needs ten billion cells. A neighbour list stores just 199,998 road entries for this undirected chain. **Choose a graph representation by the question you need to answer.** Lists let you visit neighbours, a matrix gives direct access to a pair, and an edge list lets you scan all roads. If a rule already describes the neighbours, generate them as needed.

- For an undirected graph, degrees sum to `2m`. A loop contributes twice. In a directed graph, indegrees and outdegrees each sum to `m` ([[GR-01.01]]).
- An adjacency list stores a record at each end of an undirected edge. A full scan costs `O(n + m)`. In an unsorted list, checking for one particular neighbour may read the whole list ([[GR-01.02]]).
- A matrix uses n² cells. Checking one pair takes one lookup. A packed row can test many columns together, but still needs room for all n columns ([[GR-01.03]]).
- For the cheapest copy of each undirected road, put the smaller endpoint first and sort triples by endpoints, then weight. To process the cheapest road in the whole graph first, sort by weight first ([[GR-01.04]]).
- An implicit graph generates neighbours on demand. Count the possible states and budget for the queue or stack as well as the visited table ([[GR-01.05]]).
- For labels 1 through n, either leave slot 0 unused or subtract 1 from every vertex label. Reset the storage used by each test case ([[GR-01.06]]).

## Use this when

**You are starting a graph problem** and must decide how to store the input before writing a search ([[GR-01.02]], [[GR-01.03]], [[GR-01.04]]).

**The statement uses a word you must read exactly:** directed, simple, connected, bipartite, weighted ([[GR-01.01]]).

**The graph is not given, only the rules of a game, a puzzle or a number system,** and the question is about reachable states ([[GR-01.05]]).

**A graph solution passes the sample and fails later tests,** and the likely cause is a size, a clearing or a numbering error ([[GR-01.06]]).

**Not this article:**
- Visiting the nodes by depth-first or breadth-first search: [[GR-02]].
- Shortest paths with weights: [[GR-04]].
- Minimum spanning trees and union-find: [[GR-05]].
- Trees as a topic of their own: [[TR-01]].

## When you're stuck on a problem like this

Walk down these seven checks in order. Stop at the first line that exposes the bug.

1. **Did you read the sentence about direction?** "From `a` to `b`" is a directed edge. Storing it both ways finds paths that do not exist ([[GR-01.01]]).
2. **Is the reverse edge written for an undirected graph?** A traversal that reaches half of what it should usually misses it ([[GR-01.02]]).
3. **Where does the last node go?** With labels `1..n` used directly as indices, allocate `n + 1` entries. With labels `0..n-1`, n entries suffice ([[GR-01.06]]).
4. **Is anything left over from the last test case?** Reset all slots this case can read, or build the arrays inside the test loop ([[GR-01.06]]).
5. **Can loops or repeated pairs appear?** For undirected edges, count a loop twice in the degree and normalise pairs to `(min, max)` before comparing ([[GR-01.01]], [[GR-01.04]]).
6. **Is the matrix too large, or a table cleared once per node?** Compute `n²` first; use a stamp array instead of clearing ([[GR-01.02]], [[GR-01.03]]).
7. **Is the state of an implicit graph complete, and is the bound tested before the arithmetic?** `2 * x` can overflow before the comparison ([[GR-01.05]]).

## Cheat card

**Write it like this.**

| You want | You write |
|---|---|
| Lists, undirected | `adj[u].push_back(v); adj[v].push_back(u);` |
| Lists, weighted arc | `adj[u].push_back({v, w});` |
| Undirected degree table | `++deg[u]; ++deg[v];` (a loop adds 2) |
| Check the table | `sum(deg) == 2 * m` |
| Matrix row as a bitset | `bitset<N> row[N]; common = (row[u] & row[v]).count();` |
| Normalise an undirected edge | `if (u > v) swap(u, v);` then pack `1LL * u * (n + 1) + v` |
| Compressed rows | count into `start[u + 1]`, running total, place with a copy `next` of `start` |
| Grid neighbours | `const int DR[4] = {-1, 1, 0, 0}, DC[4] = {0, 0, -1, 1};` and a bounds test |
| Reachable states | `seen` table, a stack or queue, mark on insertion |
| Several tests | `fill(deg + 1, deg + n + 1, 0)` at the start of each |

**Numbers to remember.** A graph with `m` about `n` is sparse and one with `m` about `n²/2` is dense. A `char` matrix of `n = 5000` is 25 MB; `n = 10^5` would be `10^10` cells. A tree has `n - 1` edges. An undirected graph has an even number of odd-degree nodes. At one byte per flag, `2^20` states require 1 MiB and `2^30` require 1 GiB.

**The three most common bugs.** A missing reverse edge or an array of size `n` for labels `1..n`. A global structure that keeps the last test case's data. A degree or total in 32 bits that needs 64.

### Practice assignment · Four problems

Each task asks for one complete C++20 program. They practise an edge list with normalised pairs (01), a matrix with bitset rows (02), an implicit graph (03) and degrees over several test cases (04).

**Run your code locally.** Open `learn/work/GR-01/Practice`, write your solution in `01.cpp` (through `04.cpp`), and run `node check.mjs 01` from that folder.

#### 01 · Mutual follows

Read `n` (`1 ≤ n ≤ 10^5`) and `m` (`0 ≤ m ≤ 2 · 10^5`), then `m` lines `a b`, meaning that user `a` follows user `b`. The same line can appear several times, and a user can follow themselves. Two different users are a **mutual pair** if each follows the other. Print the number of mutual pairs.

**Sample input**

```input
5 7
1 2
2 1
3 4
3 4
4 3
3 3
2 5

```

**Sample output**

```output
2
```

<details class="spoiler">
<summary>Hint for 01</summary>

Only the set of different follows matters, so remove repeats and loops first. Pack each follow `a b` into one number such as `a * (n + 1) + b`, sort the numbers and remove equal neighbours. For each remaining follow with `a < b`, look for `b a` in the same sorted list with a binary search; counting only `a < b` makes sure every pair is counted once. In the sample the follows `1 2` and `2 1` form a pair, and so do `3 4` and `4 3`, even though `3 4` is listed twice, so the answer is 2. The loop `3 3` and the follow `2 5` add nothing.

</details>



#### 02 · Common friends

Read `n` (`2 ≤ n ≤ 600`) and `q` (`1 ≤ q ≤ 10^5`). The next `n` lines hold a string of `n` characters each, the friendship table: character `j` of line `i` is `1` if users `i` and `j` are friends and `0` otherwise. The table is symmetric and its diagonal is `0`. Then come `q` lines `a b` with `a ≠ b`. For every query print the number of users who are friends with both `a` and `b`.

**Sample input**

```input
5 4
01100
10100
11010
00101
00010
1 2
3 5
1 4
2 5

```

**Sample output**

```output
1
1
1
0
```

<details class="spoiler">
<summary>Hint for 02</summary>

Keep every row as a `bitset<600>`. The common friends of `a` and `b` are the columns where both rows hold a `1`, so the answer to a query is `(row[a] & row[b]).count()`. That costs about ten machine words per query, against 600 steps for a loop over the columns. Read each row as a string with `scanf("%s", ...)` and set bit `j + 1` for character `j`, or shift everything to zero-based labels, but use one rule throughout. In the sample, users 1 and 2 are both friends with user 3 only, so the first answer is 1.

</details>



#### 03 · Digit hops

Read `N` (`1 ≤ N ≤ 10^6`) and `S` (`1 ≤ S ≤ N`). The **digit sum** of `x` is the sum of its decimal digits. From a number `x` you may hop to `x + d` or to `x - d`, where `d` is the digit sum of `x`, as long as the result stays between `1` and `N`. Print how many different numbers can be reached from `S`, including `S` itself.

**Sample input**

```input
20 1
```

**Sample output**

```output
7
```

<details class="spoiler">
<summary>Hint for 03</summary>

This is an implicit graph: the nodes are the numbers `1..N` and nothing needs to be stored except a `seen` table. Write the two hops as a loop over `{x + d, x - d}`, test `1 ≤ y ≤ N` before touching `seen[y]`, and mark a number when you push it, not when you pop it. A stack is enough because only the count matters. In the sample `N = 20` and `S = 1`: 1 goes to 2, then 4, then 8, then 16, then 9 (16 minus 7), then 18, and the hop 18 minus 9 returns to 9. That makes seven numbers.

</details>



#### 04 · Star or not

The input starts with `T` (`1 ≤ T ≤ 10^4`). Each test is a tree: a line with `n`, then `n - 1` lines `u v` giving its edges. The sum of `n` over all tests is at most `2 · 10^5`. A **leaf** is a node of degree exactly 1. A tree is a **star** if one node is joined to all the others; a tree with a single node counts as a star. For every test print the number of leaves, a space, and `YES` if the tree is a star and `NO` otherwise.

**Sample input**

```input
3
3
1 2
2 3
4
1 2
1 3
1 4
1

```

**Sample output**

```output
2 YES
3 YES
0 YES
```

<details class="spoiler">
<summary>Hint for 04</summary>

For each test make a fresh `degree` array of size `n + 1`, add 1 at both ends of every edge, then scan the nodes once: count those with degree 1, and note whether any node has degree `n - 1`. Because `n = 1` has no edge, its single node has degree 0, which is not 1 (not a leaf) but equals `n - 1` (a star). A global array that is not cleared would carry degrees from one test into the next; building it inside the loop avoids that. In the sample, the path `1 2 3` has two leaves and its middle node touches both others, so it is a star; the second tree is a star with three leaves; the third has a single node.

</details>



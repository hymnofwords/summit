## The 60-second version

A shortest-path problem asks for the cheapest way through a graph, and the cheapest tool depends on what the costs look like. Equal costs call for BFS, and costs of 0 and 1 call for a deque. Costs of zero or more call for Dijkstra with a heap. Negative costs call for rounds of relaxation. A question about every pair of towns on a small map calls for Floyd–Warshall. A graph with no cycles needs one pass.

- Dijkstra takes the town with the smallest known distance, settles it, and relaxes its roads. A slip in the heap that is larger than the stored distance is stale and is skipped ([[GR-04.01]]).
- When the answer needs more than a town, the node is a state such as (town, fuel). Counting cheapest routes adds a second array that sums the counts of the roads that tie ([[GR-04.02]]).
- Bellman–Ford relaxes every road `n - 1` times. Copying the array between rounds limits a route to a number of roads. A further round that still improves something shows a negative cycle ([[GR-04.03]]).
- SPFA keeps a queue of towns that changed. Floyd–Warshall opens the towns one by one as hubs, with `k` as the outermost loop and a guard on infinity ([[GR-04.04]]).
- The second-best price keeps two labels per town. In a graph with no cycles, relax once in topological order, even with negative costs ([[GR-04.05]]).
- Pick the tool by asking five questions: how many sources, what the costs look like, how big the map is, what shape it has, and what must be printed ([[GR-04.06]]).

## Use this when

**The statement gives a map with costs and asks for the cheapest way** to get from one place to another, or from one place to every other ([[GR-04.01]]).

**The cost depends on more than the town**, such as fuel in a tank, a number of tickets left, or a fee for entering a town ([[GR-04.02]]).

**A cost can be negative**, or the question is about a limited number of roads, or about a schedule written as inequalities ([[GR-04.03]]).

**The map is small and the question is about every pair of towns**, such as the sum of all distances or the best meeting place ([[GR-04.04]]).

**The statement asks for the second-best answer, or the map has no cycles** ([[GR-04.05]]).

**You are not sure which method fits**, or the value of a route is a largest toll or an arrival time and not a sum ([[GR-04.06]]).

**Not this article:**
- Plain BFS and 0-1 BFS: [[GR-02]] and [[GR-03]].
- Connecting all towns as cheaply as possible, which is a minimum spanning tree: [[GR-05]].
- Ordering tasks with dependencies, and strongly connected components: [[GR-06]] and [[GR-07]].
- Joining towns with union-find: [[DS-06]].

## When you're stuck on a problem like this

Walk down these seven checks in order. Stop at the first line that exposes the problem.

1. **What is a node, and what is an edge?** Write both in words. If the story has a counter or a tank, the node is a state ([[GR-04.02]]).
2. **What do the costs look like?** Equal, 0 or 1, zero or more, or some negative? The answer removes most of the tools ([[GR-04.06]]).
3. **Is a cost hiding in the story?** A discount, a refund or a bonus on entering a town may make a negative number ([[GR-04.03]]).
4. **How many states and roads are there?** Compare `n³`, `n m` and `(n + m) log n` with the limits before you choose ([[GR-04.06]]).
5. **Is it one source or every pair?** Every pair with `n` up to about 400 is Floyd–Warshall. Otherwise run one search from each source that needs it ([[GR-04.04]]).
6. **What must be printed?** A distance, a count of cheapest routes, a route, the second-best, or a yes or no about a cycle. Each needs a small addition to the plain search ([[GR-04.02]], [[GR-04.05]]).
7. **What can the input hold?** One town, no roads, a town that cannot be reached, repeated roads, and totals that overflow 32 bits ([[GR-04.01]]).

## Cheat card

**Write it like this.**

| You want | You write |
|---|---|
| Dijkstra loop | `if (d > dist[v]) continue; for each road: if (d + w < dist[u]) { dist[u] = d + w; pq.push({dist[u], u}); }` |
| Safe infinity | `const long long INF = LLONG_MAX / 4;` and skip towns at `INF` before adding a cost |
| Cost on entering a town | add `fee[u]` to the road length when relaxing the road into `u` |
| State index for `(town, fuel)` | `town * (C + 1) + fuel` |
| At most or exactly `k` roads | `k` rounds, each reading the old array and writing a new one |
| Bellman–Ford round | `for each road (a, b, c): if (d[a] < INF && d[a] + c < d[b]) d[b] = d[a] + c;` |
| Floyd–Warshall | `for k, for i, for j: if (d[i][k] < INF && d[k][j] < INF) d[i][j] = min(d[i][j], d[i][k] + d[k][j]);` |
| Roads on a cheapest route | a road `u -> v` of length `w` lies on one if `dist1[u] + w + distN[v] == dist1[n]` |
| One pass in a DAG | process the towns in topological order and relax their roads once |

**Numbers to remember.** Floyd–Warshall on 400 towns is 64 million steps. A cheapest distance can reach `2 * 10^5 * 10^9 = 2 * 10^14`, which needs `long long`. A heap with `m` roads holds at most `m` slips, so stale slips cost nothing worse than `O(m log m)` in total.

**The three most common bugs.** Writing `INF + cost` without a guard, so that an unreachable town looks reachable. Putting `k` in the inner loop of Floyd–Warshall. Using Dijkstra on a graph with a negative road and trusting the answer.

### Practice assignment · Four problems

These four tasks read their input from standard input and print the answer. They practise Dijkstra with a fee for entering each town (01), exactly `k` roads with negative costs (02), Floyd–Warshall with a sum over reachable pairs (03), and the towns that lie on every cheapest route (04).

**Run your code locally.** Open `learn/work/GR-04/Practice`, write your solution in `01.cpp` (through `04.cpp`), and run `node check.mjs 01` from that folder.

#### 01 · Toll towns

A country has `n` towns numbered 1 to `n` (`1 ≤ n ≤ 2 * 10^5`) and `m` two-way roads (`0 ≤ m ≤ 4 * 10^5`). A road joins two different towns and has a length `w` (`1 ≤ w ≤ 10^9`). Two towns may have several roads. Every town `v` charges an entry fee `f(v)` (`0 ≤ f(v) ≤ 10^9`) each time you arrive in it. You start in town 1 and do not pay for town 1 itself. The cost of a trip is the sum of the road lengths plus the fees of all the towns you enter, counting a town again each time you enter it. Print the smallest cost of a trip from town 1 to town `n`, or `-1` if there is no trip. For `n = 1` the answer is 0.

The first line holds `n` and `m`. The second line holds `f(1)`, ..., `f(n)`. Each of the next `m` lines holds `u v w`.

**Sample input**

```input
5 6
5 3 1 4 2
1 2 4
2 5 3
1 3 1
3 4 1
4 5 1
2 3 1

```

**Sample output**

```output
10
```

<details class="spoiler">
<summary>Hint for 01</summary>

The fee belongs to the town you arrive in, so it can be added to the length of the road into that town. A road from `v` to `u` then costs `w + f(u)` in that direction and `w + f(v)` in the other, and the graph is a directed graph with non-negative costs. Run Dijkstra from town 1. Use `long long`: with `2 * 10^5` towns the answer can pass `10^14`. The fee of town 1 is never added, because you do not enter it at the start.

</details>

<details class="spoiler">
<summary>More test cases for 01</summary>

**Test 1** — Town 3 cannot be reached, so the answer is `-1`

```input
3 1
0 0 0
1 2 5

```

```output
-1
```

**Test 2** — One town and no roads

```input
1 0
7

```

```output
0
```

**Test 3** — A square where the longer way round avoids an expensive town

```input
4 4
0 9 1 0
1 2 1
2 4 1
1 3 3
3 4 3

```

```output
7
```

**Test 4** — A big input: 200,000 towns, 400,000 roads and lengths and fees up to `10^9`

This case is too long to print here. The local checker runs it as test 4 of this task.

</details>

#### 02 · Exactly k roads

There are `n` towns (`1 ≤ n ≤ 1000`) and `m` one-way roads (`0 ≤ m ≤ 5000`). A road goes from town `a` to town `b` and has a cost `c` (`-10^9 ≤ c ≤ 10^9`), which may be negative. A road may go from a town to itself, and two towns may have several roads. You start in town 1 and must use **exactly** `k` roads (`0 ≤ k ≤ 1000`), in order, and end in town `n`. A road may be used more than once. Print the smallest total cost of such a walk, or `-1` if there is none.

The tests never have a real answer of exactly `-1`, so the marker cannot be mistaken for a cost. The first line holds `n`, `m` and `k`. Each of the next `m` lines holds `a b c`.

**Sample input**

```input
2 2 3
1 2 5
2 1 1

```

**Sample output**

```output
11
```

<details class="spoiler">
<summary>Hint for 02</summary>

Keep an array `d` with the cheapest cost to reach each town using exactly `r` roads. For `r = 0`, town 1 has cost 0 and the others are infinity. To get the array for `r + 1`, start a **new** array filled with infinity and relax every road from the old array into the new one. The new array must start at infinity, not as a copy of the old one, or the walk may use fewer than `k` roads. Do this `k` times. A negative cycle is no problem, because the number of roads is fixed. Skip roads whose start is at infinity before adding the cost.

</details>

<details class="spoiler">
<summary>More test cases for 02</summary>

**Test 1** — One town and `k = 0`, so the empty walk costs 0

```input
1 0 0

```

```output
0
```

**Test 2** — Two towns, a road, and `k = 0`: you cannot be in town 2

```input
2 1 0
1 2 5

```

```output
-1
```

**Test 3** — Negative costs: a loop of three towns, and exactly 4 roads from town 1 to town 3

```input
3 4 4
1 2 -3
2 3 -3
3 1 5
2 1 1

```

```output
-8
```

**Test 4** — A big input: 1000 towns, 5000 roads, `k = 1000` and costs up to `10^9` in size

This case is too long to print here. The local checker runs it as test 4 of this task.

</details>

#### 03 · Total of all distances

There are `n` towns (`1 ≤ n ≤ 400`) and `m` two-way roads (`0 ≤ m ≤ 80000`). A road joins two different towns and has a length `w` (`1 ≤ w ≤ 10^9`). Two towns may have several roads. For an ordered pair of different towns `(a, b)`, the distance is the length of the cheapest route from `a` to `b`. Pairs with no route are left out. Print two numbers: the sum of the distances over all ordered pairs that have a route, and the number of such pairs. For `n = 1` the answer is `0 0`.

The first line holds `n` and `m`. Each of the next `m` lines holds `u v w`.

**Sample input**

```input
4 4
1 2 3
2 3 4
1 3 5
1 3 9

```

**Sample output**

```output
24 6
```

<details class="spoiler">
<summary>Hint for 03</summary>

With `n` up to 400, the cube is 64 million steps, so Floyd–Warshall fits. Start with 0 on the diagonal, the smaller length for repeated roads, and a large value for "no road". Put the loop over the middle town outermost, and skip a pair when either part is at infinity. A road is two-way, so set both `d[u][v]` and `d[v][u]`. At the end, add `d[i][j]` over all ordered pairs `i ≠ j` that are not at infinity, and count them. The sum can pass `10^15`, so use `long long`.

</details>

<details class="spoiler">
<summary>More test cases for 03</summary>

**Test 1** — One town and no roads

```input
1 0

```

```output
0 0
```

**Test 2** — Two separate roads, so only four ordered pairs have a route

```input
4 2
1 2 7
3 4 2

```

```output
18 4
```

**Test 3** — A triangle with all lengths 1

```input
3 3
1 2 1
2 3 1
1 3 1

```

```output
6 6
```

**Test 4** — A big input: 400 towns, about 20,000 roads and lengths from `10^8` to `10^9`

This case is too long to print here. The local checker runs it as test 4 of this task.

</details>

#### 04 · Unavoidable towns

There are `n` towns (`1 ≤ n ≤ 2 * 10^5`) and `m` two-way roads (`0 ≤ m ≤ 3 * 10^5`). A road joins two different towns and has a length `w` (`1 ≤ w ≤ 10^9`). Two towns may have several roads. A town is **unavoidable** if every cheapest route from town 1 to town `n` passes through it. Town 1 and town `n` are always unavoidable when a route exists. Print the number of unavoidable towns, or 0 if town `n` cannot be reached from town 1. For `n = 1` the answer is 1.

The first line holds `n` and `m`. Each of the next `m` lines holds `u v w`.

**Sample input**

```input
5 5
1 2 1
1 3 1
2 4 1
3 4 1
4 5 2

```

**Sample output**

```output
3
```

<details class="spoiler">
<summary>Hint for 04</summary>

Run Dijkstra from town 1 and from town `n`. A road `u - v` of length `w` lies on a cheapest route when `dist1[u] + w + distN[v]` equals `dist1[n]`, and a town lies on one when `dist1[v] + distN[v] = dist1[n]`. Two towns at the same distance from town 1 on cheapest routes cannot both be unavoidable. A town is also not unavoidable if some road of a cheapest route jumps over its distance, from a smaller distance to a larger one. It is enough to compare the distances of the towns, which are all different along a route because lengths are positive. Another way is to count the cheapest routes through each town and compare with the total, using two moduli.

</details>

<details class="spoiler">
<summary>More test cases for 04</summary>

**Test 1** — Town 3 cannot be reached from town 1, so the answer is 0

```input
3 1
1 2 4

```

```output
0
```

**Test 2** — One town

```input
1 0

```

```output
1
```

**Test 3** — Two cheapest routes of equal cost whose middle towns lie at different distances from town 1, so only towns 1 and 4 are unavoidable

```input
4 4
1 2 1
2 4 3
1 3 2
3 4 2

```

```output
2
```

**Test 4** — A big input: 60,000 blocks, each a pair of equal parallel routes through two middle towns, so only the 60,001 junctions count

This case is too long to print here. The local checker runs it as test 4 of this task.

</details>

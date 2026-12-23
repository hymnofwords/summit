## The 60-second version

A minimum spanning tree joins all towns with the least total cost and has no cycle. Three greedy methods build it, and all rest on the same two facts: the cheapest road across any cut is safe to take, and the dearest road on any cycle is safe to leave out.

- **Kruskal** sorts the roads and takes each one whose ends are in different groups of a union-find. It costs `O(m log m)` and suits a list of roads ([[GR-05.01]]).
- **Prim** grows one tree from a start town and always takes the cheapest road leaving it. With a heap it costs `O(m log n)`; on a dense graph a plain array of distances gives `O(n²)` ([[GR-05.02]]).
- **Borůvka** lets every group take its cheapest exit at the same time, so the number of groups at least halves each round ([[GR-05.03]]).
- The cut rule and the cycle rule explain why all three are right, and why equal costs can give several trees while distinct costs give exactly one ([[GR-05.04]]).
- Cut the sorted list into classes of equal cost to count the cheapest trees, or to find the fewest raises that make the tree unique ([[GR-05.05]]).
- Sorting from the dearest road gives the maximum tree; a forest stops at the first road that does not help ([[GR-05.06]]).
- The route whose worst road is as cheap as possible lies on the minimum tree, and equals the cost of the Kruskal merge that first joins its ends ([[GR-05.07]]).
- The runner-up tree is one swap away from the best one ([[GR-05.08]]).
- Stopping Kruskal after `n - k` merges gives `k` clusters, and the next merge cost is their spacing ([[GR-05.09]]).
- Keeping the whole merge history as a tree answers many "who is together at level `D`" questions in `O(log n)` each ([[GR-05.10]]).
- **Every pair is a road, with a cost formula** (XOR, taxi distance): prove that most roads cannot matter, then use Kruskal or Borůvka on the rest ([[GR-05.11]]).

## Use this when

**The task is to connect every town as cheaply as possible**, whether the costs come from a list of roads, a matrix or distances between points ([[GR-05.01]], [[GR-05.02]]).

**You must decide how many roads of each cost are needed**, or whether the answer is unique ([[GR-05.04]], [[GR-05.05]]).

**The goal is the largest total, or the largest profit with a choice to skip** ([[GR-05.06]]).

**The question is about the worst road on the best route between two towns**, or about the towns reachable at a given limit ([[GR-05.07]], [[GR-05.10]]).

**You need the next best network, or the effect of adding one road** ([[GR-05.08]]).

**Towns must fall into a given number of groups that are far apart**, or the count of groups at a limit is asked ([[GR-05.09]]).

**There are `n` points, every pair may be joined, and the cost is computed from the two ends** ([[GR-05.11]]).

**Not this article:**
- Shortest paths, where costs add along a route: [[GR-04]].
- Plain connectivity without costs, or merging groups with no order: [[DS-06]].
- Dynamic edge insertion and deletion at any time: [[DS-18]].
- Trees given as input and queries on them: [[TR-03]].

## When you're stuck on a problem like this

Walk down these seven checks in order. Stop at the first line that exposes the problem.

1. **Is it really a spanning tree problem?** The answer must be a set of roads with no cycle that connects what it must connect. If costs add along a route, it is a shortest-path problem ([[GR-05.01]]).
2. **Minimum or maximum?** For the maximum, sort the other way. If roads may be skipped, stop at the first road that does not help ([[GR-05.06]]).
3. **Is the graph connected?** Count the merges: a spanning tree has `n - 1`. A forest has `n` minus the number of components ([[GR-05.01]]).
4. **How dense is it?** A list of `m` roads with `m` near `n` suits Kruskal. A matrix with `n` up to a few thousand suits the `O(n²)` Prim ([[GR-05.02]]).
5. **Do ties matter?** If the question counts trees or asks for uniqueness, group the roads into classes of equal cost ([[GR-05.05]]).
6. **Is the question about one road on a route?** Reach for the bottleneck: the Kruskal merge cost, or the tree path maximum ([[GR-05.07]], [[GR-05.08]]).
7. **Are there many queries?** Build the reconstruction tree once and answer each in `O(log n)` ([[GR-05.10]]).

## Cheat card

**Write it like this.**

| You want | You write |
|---|---|
| Kruskal | sort roads by cost; `if (find(a) != find(b)) { unite(a, b); total += w; }` |
| Count of trees at the end | `components = n - merges`; a spanning tree needs `merges == n - 1` |
| Prim, dense | `dist[v] = INF`; pick the unused `v` with the smallest `dist`; relax all `u` in `O(n)` |
| Prim, heap | `priority_queue` of `(cost, town)`; skip an entry whose town is already used |
| Maximum tree | sort descending, or negate the costs; forest: `if (w <= 0) break;` |
| Bottleneck of two towns | the cost of the Kruskal merge that first puts them in one group |
| Pairs finished by a merge | `size_a * size_b` pairs get the merge cost |
| Swap for the runner-up | `L + w - M(u, v)`, where `M` is the largest cost on the tree path |
| `k` clusters | stop after `n - k` merges; the spacing is the next merge cost |
| Reconstruction tree | new node `x` per merge; `value[x] = w`; children are the two top nodes |

**Numbers to remember.** A spanning tree of `n` towns has `n - 1` roads. Borůvka needs at most `log2 n` rounds. The reconstruction tree has at most `2n - 1` nodes. A total of `2 * 10^5` roads of cost `10^9` needs `long long`.

**The three most common bugs.** Counting a road inside one group as a merge. Reading the candidates of a class after uniting some of them. Using a 32-bit integer for the total.

### Practice assignment · Four problems

These four tasks read their input from standard input and print the answer. They practise stopping Kruskal early (01), keeping only the roads that can still matter (02), climbing the reconstruction tree (03), and the effect of one new road (04).

**Run your code locally.** Open `learn/work/GR-05/Practice`, write your solution in `01.cpp` (through `04.cpp`), and run `node check.mjs 01` from that folder.

#### 01 · Separate regions

A country has `n` towns (`1 ≤ n ≤ 2 * 10^5`) and `m` possible roads (`0 ≤ m ≤ 5 * 10^5`). Road `a b w` joins towns `a` and `b` at cost `w` (`1 ≤ w ≤ 10^9`); a road may join a town to itself, and two towns may have several roads. The government wants the built roads to leave **exactly** `k` regions (`1 ≤ k ≤ n`), where a region is a set of towns that can reach each other along built roads. Print the least total cost of the roads to build, or `-1` if exactly `k` regions cannot be reached.

The first line holds `n`, `m` and `k`. Each of the next `m` lines holds `a b w`.

**Sample input**

```input
6 9 2
1 2 3
1 3 3
2 3 2
2 4 7
3 4 5
3 5 6
4 5 4
4 6 9
5 6 4

```

**Sample output**

```output
13
```

<details class="spoiler">
<summary>Hint for 01</summary>

Run Kruskal to the end and write down the cost of every successful merge, in order. If the graph has more components than `k`, no set of roads can give fewer regions than that, so print `-1`. Otherwise, each merge lowers the number of regions by one, so you need exactly `n - k` merges, and the cheapest choice is the first `n - k` of the list. Roads that join a town to itself or two towns that are already together are never merges. Add the costs in 64 bits.

</details>

<details class="spoiler">
<summary>More test cases for 01</summary>

**Test 1** — Two separate parts of the country, but only one region is asked for

```input
5 3 1
1 2 4
2 3 6
4 5 1

```

```output
-1
```

**Test 2** — A road from a town to itself and a dearer road parallel to a built one, with three regions

```input
5 5 3
1 2 4
2 3 6
4 5 1
1 1 1
1 2 9

```

```output
5
```

**Test 3** — As many regions as towns, so nothing is built

```input
3 2 3
1 2 8
2 3 9

```

```output
0
```

**Test 4** — A big input: 200,000 towns, 300,000 roads and 100,000 regions

This case is too long to print here. The local checker runs it as test 4 of this task.

</details>

#### 02 · Growing network

Towns appear one at a time, numbered 1 to `n` in the order of arrival (`1 ≤ n ≤ 2000`). When town `i` arrives it brings `d_i` possible roads to **earlier** towns (`d_1 = 0`); the total number of roads is at most `2 * 10^5`. A road is `j w`, a town `j < i` and a cost `w` (`1 ≤ w ≤ 10^9`); two roads may join the same pair of towns. After each arrival print the least total cost of roads that connect all towns present so far, or `-1` if that is not possible yet. For one town the answer is 0.

The first line holds `n`. The next `n` lines each begin with `d_i`, followed by `d_i` pairs `j w`.

**Sample input**

```input
4
0
1 1 5
2 1 3 2 4
2 3 2 1 1

```

**Sample output**

```output
0
5
7
7
```

<details class="spoiler">
<summary>Hint for 02</summary>

Do not keep every road. A road that closes a cycle among the cheaper roads is the dearest road of that cycle, so it is never part of a cheapest tree, however many towns arrive later. Keep only the roads of the current spanning forest, which has fewer than `n` roads. When town `i` arrives, sort the kept roads together with its new roads, run Kruskal over towns `1..i`, and keep the roads it accepts. Print the total when `i - 1` roads were accepted, and `-1` otherwise. Each step costs about `n log n`, which is fine for `n = 2000`.

</details>

<details class="spoiler">
<summary>More test cases for 02</summary>

**Test 1** — Several early arrivals bring no useful road, and one late town joins two parts

```input
7
0
0
1 1 4
0
2 4 7 2 3
1 1 6
2 1 8 2 9

```

```output
0
-1
-1
-1
-1
-1
37
```

**Test 2** — One arrival brings three roads to the same town

```input
3
0
3 1 5 1 2 1 9
2 2 4 1 4

```

```output
0
2
6
```

**Test 3** — A single town

```input
1
0

```

```output
0
```

**Test 4** — A big input: 1,500 towns, each bringing up to 120 random roads

This case is too long to print here. The local checker runs it as test 4 of this task.

</details>

#### 03 · Lake size

A map has `n` towns (`1 ≤ n ≤ 2 * 10^5`) and `m` roads (`0 ≤ m ≤ 5 * 10^5`), road `a b w` at height `w` (`1 ≤ w ≤ 10^9`). Water rises from level 0. At level `D` every road of height at most `D` is flooded and usable, so the *lake* of a town is the set of towns it can reach by flooded roads (itself included). There are `q` queries (`1 ≤ q ≤ 2 * 10^5`), each `s k` with `1 ≤ k ≤ n`. For each, print the lowest level at which the lake of town `s` holds at least `k` towns, or `-1` if it never does. If `k = 1` the answer is 0.

The first line holds `n`, `m` and `q`. Then come `m` lines `a b w`, then `q` lines `s k`.

**Sample input**

```input
6 9 6
1 2 3
1 3 3
2 3 2
2 4 7
3 4 5
3 5 6
4 5 4
4 6 9
5 6 4
1 1
1 3
1 4
6 2
4 6
2 2

```

**Sample output**

```output
0
3
5
4
5
2
```

<details class="spoiler">
<summary>Hint for 03</summary>

Build the Kruskal reconstruction tree: one new node for every successful merge, holding the cost of the road, with the two top nodes of the merged groups as its children, and a count of the leaves under every node. The leaves under a node are exactly the lake right after that merge. Values grow towards the root, and so do leaf counts. Start at leaf `s` and climb while the next ancestor still has fewer than `k` leaves; use a table of jumps so that this takes `O(log n)`. The answer is the value of the parent where you stop. If there is no parent, print `-1`. Handle `k = 1` first.

</details>

<details class="spoiler">
<summary>More test cases for 03</summary>

**Test 1** — Two separate parts, so some lakes can never be big enough

```input
5 3 4
1 2 4
2 3 6
4 5 1
1 3
1 4
4 2
5 5

```

```output
6
-1
1
-1
```

**Test 2** — All roads have the same height

```input
4 3 3
1 2 5
2 3 5
3 4 5
1 2
1 4
4 1

```

```output
5
5
0
```

**Test 3** — A road from a town to itself, and two towns

```input
2 2 3
1 1 3
1 2 8
1 2
2 2
2 1

```

```output
8
8
0
```

**Test 4** — A big input: 200,000 towns, 300,000 roads and 60,000 queries

This case is too long to print here. The local checker runs it as test 4 of this task.

</details>

#### 04 · Offers

A connected network has `n` towns (`1 ≤ n ≤ 2 * 10^5`) and `m` roads (`0 ≤ m ≤ 5 * 10^5`), road `a b w` at cost `w` (`1 ≤ w ≤ 10^9`). A builder makes `q` offers (`1 ≤ q ≤ 2 * 10^5`), each `a b w`: one extra road between `a` and `b` at cost `w`. The offers are independent: for each offer, print the least total cost of roads that connect all towns if that one extra road could also be used. An offer may join a town to itself.

The first line holds `n`, `m` and `q`. Then come `m` lines `a b w`, then `q` lines `a b w`.

**Sample input**

```input
6 9 6
1 2 3
1 3 3
2 3 2
2 4 7
3 4 5
3 5 6
4 5 4
4 6 9
5 6 4
1 6 1
1 3 3
2 5 2
4 4 1
3 6 9
1 2 2

```

**Sample output**

```output
14
18
15
18
18
17
```

<details class="spoiler">
<summary>Hint for 04</summary>

Find the minimum spanning tree once; let its total be `L`. Adding a road `(a, b, w)` creates one cycle along the tree path between `a` and `b`. The best tree uses the new road only if it is cheaper than the dearest road `M` on that path, and then it replaces that road. So the answer is `L + min(0, w - M)`. To get `M` quickly, build the Kruskal reconstruction tree: `M` is the value at the lowest common ancestor of the leaves `a` and `b`. For `a = b` the answer is `L`. The total can pass `2^31`, so use 64 bits.

</details>

<details class="spoiler">
<summary>More test cases for 04</summary>

**Test 1** — Two towns with one road, with one cheaper and one dearer offer

```input
2 1 2
1 2 5
1 2 3
2 1 7

```

```output
3
5
```

**Test 2** — A single town

```input
1 0 1
1 1 4

```

```output
0
```

**Test 3** — A chain of equal roads, with offers at, below and far below the path maximum

```input
4 3 3
1 2 5
2 3 5
3 4 5
1 4 5
1 4 4
2 3 1

```

```output
15
14
11
```

**Test 4** — A big input: 200,000 towns, 300,000 roads and 50,000 offers

This case is too long to print here. The local checker runs it as test 4 of this task.

</details>

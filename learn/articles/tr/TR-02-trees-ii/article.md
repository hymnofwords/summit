## The 60-second version

**A tree has no cycles, so any town splits it into separate pieces, and a few numbers per town are enough to answer questions about whole paths.** Root the tree, list the towns so every town comes after its parent, and walk that list backwards: every town is then handled after all of its children, with no recursion and no stack overflow.

- **Diameter (longest path).** Search from any town, take the farthest town `a`, search from `a`, and the farthest distance is the diameter. The farthest town from *any* town is `a` or `b`, the two ends, so three searches give the farthest distance of every town ([[TR-02.01]], [[TR-02.02]]).
- **Table version of the diameter.** Keep the two longest chains going down through different children. It works with negative scores too ([[TR-02.01]]).
- **Take or skip.** For independent sets and matchings keep two numbers per town: best total if the town is used, best if it is not. Lamps (dominating set) need three: lamp, lit from below, needs help from above ([[TR-02.03]]).
- **Pairs through a town.** Remove the town and look at the pieces. Pairs in different pieces use it: `((n - 1)^2 - sum of squares) / 2`, plus `n - 1` pairs with the town as an end. For a property of the distance, keep counters per remainder, shift, pair with the earlier children, then add ([[TR-02.04]]).
- **Deep trees.** A chain of 200 000 towns overflows recursion. Use the parents-first list walked backwards, a plain stack for top-down values, or a stack with a bookmark per town to mirror recursion exactly ([[TR-02.05]]).
- **Sizes.** Moving a warehouse from a parent to a child changes the total distance by `n - 2 * size[child]`. A tree knapsack keeps a table per town and cuts it at `k`, which makes the whole job `O(n k)` ([[TR-02.06]]).

## Use this when

**The question is about a longest path, a farthest town, or the middle of a network** ([[TR-02.01]], [[TR-02.02]]).

**You must choose towns or roads so that no two touch, or so that every town is covered** ([[TR-02.03]]).

**You must count pairs of towns, or paths, with a property: through a given town, with a length divisible by** `k`**, with an even number of marked towns** ([[TR-02.04]]).

**Your recursive solution is right on the samples and answers Runtime Error on a big test** ([[TR-02.05]]).

**The answer for one root must be moved to every other root, or you need the best connected group of exactly** `k` **towns** ([[TR-02.06]]).

**Not this article:**
- Plain depth-first and breadth-first search, rooting and subtree sizes: Trees I ([[TR-01]]) and [[GR-02]].
- Jumping to ancestors, lowest common ancestors and Euler tours: the next articles of the Trees track.
- Rerooting in general, small-to-large merging and centroid decomposition: later articles of the Trees track.
- Independent sets, matchings and covers on graphs with cycles: they are hard, and the tools here do not apply.

## When you're stuck on a problem like this

Walk down these questions in order. Stop at the first one that gives you something to do.

1. **Is it a tree?** `n - 1` roads and connected. If not, none of this applies ([[TR-01.01]]).
2. **Do you want one number about the whole tree, or one per town?** One number: look for a path or a choice with a recurrence. One per town: look for the two ends, or for a sweep down and a sweep up ([[TR-02.02]], [[TR-02.06]]).
3. **Is the question about a longest or farthest thing?** Think of the backbone and ribs, and test the answer on the two ends ([[TR-02.01]]).
4. **Can a town be used or not used, and does using it affect only its neighbours?** Then name the facts a parent needs to know about each child, and give each fact its own number ([[TR-02.03]]).
5. **Is the thing you count a pair or a path?** Find its highest town, then count by the pieces or by counters merged one child at a time ([[TR-02.04]]).
6. **Does a value change when the root moves?** Write the change along one road, using sizes ([[TR-02.06]]).
7. **How deep can the tree be?** If `n` is `2 * 10^5`, assume a chain and avoid recursion ([[TR-02.05]]).
8. **Does a table grow with the subtree?** Cut it at the number you need, or merge small into large ([[TR-02.06]]).
9. **Do the numbers fit?** Distances and counts of pairs need `long long` once `n` reaches about `10^5`.

## Cheat card

**Write it like this.**

| You want | You write |
|---|---|
| Parents-first list | `order = {1}; for (i = 0; i < order.size(); ++i) for v in g[order[i]]: if (v != parent[order[i]]) parent[v] = order[i], order.push_back(v);` |
| Diameter | search from 1, farthest `a`; search from `a`, farthest `b`; answer `dist(a, b)` |
| Farthest from every town | `far[v] = max(dist(v, a), dist(v, b))` |
| Centre | the middle town (or two) on the path from `a` to `b`; radius `ceil(D / 2)` |
| Two best chains | `if (c > best1[p]) best2[p] = best1[p], best1[p] = c; else if (c > best2[p]) best2[p] = c;` with `c = best1[child] + 1` |
| Independent set | `take[p] += skip[v]; skip[p] += max(take[v], skip[v]);` children first |
| Matching | walk from the bottom; match a free town with its free parent |
| Pairs through `v` | `((n - 1)^2 - sum of piece^2) / 2 + (n - 1)`; pieces are `size[c]` and `n - size[v]` |
| Counters per remainder | shift the child's counters by one road, pair with `reach[v]`, then add |
| Stack with bookmark | `top = stack.back(); if (next[top] < g[top].size()) push the neighbour; else pop` |
| Distance sums | `total[v] = total[parent] + n - 2 * size[v]`, with `total[1]` = sum of depths |
| Tree knapsack | tables cut at `k`; include "take nothing from this child"; answer over all towns |

**Numbers to remember.** A chain of `2 * 10^5` towns needs about 9 MB of call stack, more than many systems give. Pairs of `2 * 10^5` towns number about `2 * 10^10`, which does not fit in 32 bits. The cut at `k` makes the tree knapsack `O(n k)`, and at most `3 n k` steps.

**The three most common bugs.** Starting the second search from the town where the first began. Adding `take` of a child into `take` of its parent. Pairing a child's counters with the parent's after adding them, or without shifting by one road.

### Practice assignment · Four problems

These four tasks read their input from standard input and print the answer. They practise recognising a longest path in a disguise (01), a two-state DP with prizes on the roads (02), counters merged child by child with a parity state on a deep tree (03), and moving a weighted depot with sizes (04). Task 01 is open; tasks 02 to 04 are folded, one fold each.

**Run your code locally.** Open `learn/work/TR-02/Practice`, write your solution in `01.cpp` (through `04.cpp`), and run `node check.mjs 01` from that folder.

#### 01 · The big loop

A council has `n` towns (`1 ≤ n ≤ 2 * 10^5`) joined by `n - 1` roads so that every town can be reached from every other. It will build one new road between two towns that are not already joined by a road. The new road and the old roads on the route between its two towns form a ring. Print the largest possible number of roads on such a ring. If no new road is possible, print `-1`.

The first line holds `n`. Each of the next `n - 1` lines holds a road `a b`.

**Sample input**

```input
9
1 2
1 3
2 4
2 5
5 6
5 7
3 8
8 9

```

**Sample output**

```output
7
```

<details class="spoiler">
<summary>Hint for 01</summary>

A ring made by joining towns `a` and `b` has `dist(a, b) + 1` roads: the roads of the route plus the new one. So you want the largest distance between two towns that are not neighbours. Which two towns are the farthest apart, and how do you find them in `O(n)`? Then ask when the longest route is only one road long: then every pair at that distance is already joined, and nothing else is farther. Test `n = 1` and `n = 2`.

</details>

<details class="spoiler">
<summary>More test cases for 01</summary>

**Test 1** — A single town, so no road can be added

```input
1

```

```output
-1
```

**Test 2** — Two towns that are already joined

```input
2
1 2

```

```output
-1
```

**Test 3** — A line of three towns: the ends are not neighbours

```input
3
1 2
2 3

```

```output
3
```

**Test 4** — A star with four leaves

```input
5
1 2
1 3
1 4
1 5

```

```output
3
```

**Test 5** — A big input: a chain of 200,000 towns with shuffled numbers

This case is too long to print here. The local checker runs it as test 5 of this task.

</details>

<details class="spoiler">
<summary>Task 02 · Prize roads</summary>

A council has `n` towns (`1 ≤ n ≤ 2 * 10^5`) joined by `n - 1` roads so that every town can be reached from every other. Road `a b w` joins towns `a` and `b` and carries the prize `w` (`1 ≤ w ≤ 10^9`). You may choose some roads, but no town may be an end of two chosen roads. Print the largest possible total prize.

The first line holds `n`. Each of the next `n - 1` lines holds `a b w`.

**Sample input**

```input
9
1 2 4
1 3 6
2 4 5
2 5 3
5 6 8
5 7 2
3 8 7
8 9 9

```

**Sample output**

```output
28
```

<details class="spoiler">
<summary>Hint for 02</summary>

Root the tree and give every town two numbers for its subtree: the best total when the town is *not* matched with any child, and the best total either way. Think about which of the town's roads you could choose. If you do not choose a road to a child, that child does its best on its own. If you choose the road to a child, the child must not use any of its own child roads, so it contributes its "not matched with a child" number plus the prize of the road. At most one child road can be chosen at a town, so add the best gain over the children to the sum of the best totals. Walk the list of towns backwards. The answer can reach about `10^14`.

</details>

<details class="spoiler">
<summary>More test cases for 02</summary>

**Test 1** — A single town, so no road can be chosen

```input
1

```

```output
0
```

**Test 2** — A line of four towns where the middle road is worth more than the two outer roads together

```input
4
1 2 1
2 3 10
3 4 1

```

```output
10
```

**Test 3** — A star with four roads of `10^9` each: only one can be chosen

```input
5
1 2 1000000000
1 3 1000000000
1 4 1000000000
1 5 1000000000

```

```output
1000000000
```

**Test 4** — A line of five towns with equal prizes

```input
5
1 2 5
2 3 5
3 4 5
4 5 5

```

```output
10
```

**Test 5** — A big input: 200,000 towns and prizes up to `10^9`

This case is too long to print here. The local checker runs it as test 5 of this task.

</details>

</details>

<details class="spoiler">
<summary>Task 03 · Even routes</summary>

A council has `n` towns (`1 ≤ n ≤ 2 * 10^5`) joined by `n - 1` roads so that every town can be reached from every other. Every town is red or blue. The route between two different towns holds the towns on the way, both end towns included. Count the unordered pairs of different towns whose route holds an *even* number of red towns.

The first line holds `n`. The second line holds `n` numbers, `1` for a red town and `0` for a blue town, in the order of the towns. Each of the next `n - 1` lines holds a road `a b`.

**Sample input**

```input
9
1 0 1 1 0 1 0 0 1
1 2
1 3
2 4
2 5
5 6
5 7
3 8
8 9

```

**Sample output**

```output
17
```

<details class="spoiler">
<summary>Hint for 03</summary>

The route of a pair has a highest town `v` when the tree is rooted. For every town keep two counters: how many towns `t` of its subtree (itself included) have an even number of red towns on the route from the town down to `t`, and how many have an odd number. Merge the children one at a time. Take a pair whose route has `v` as its highest town. Say the first town `a` is in the part already merged, with `p` red towns on the route from `v` down to `a` (counting `v`). Say the second town `b` is in the new child `c`, with `q` red towns on the route from `c` down to `b`. The whole route holds `p + q` red towns, because `v` is counted only in the first part. So the route is even exactly when `p` and `q` have the same parity: multiply the matching counters. Do this *before* you add the child to `v`. To add it, remember that the route from `v` down to a town of the child has the child's count plus one if `v` is red. Use the list of towns walked backwards: the tree can be a chain of 200,000 towns. The answer can reach about `2 * 10^10`.

</details>

<details class="spoiler">
<summary>More test cases for 03</summary>

**Test 1** — A single red town: no pairs

```input
1
1

```

```output
0
```

**Test 2** — A line of three red towns

```input
3
1 1 1
1 2
2 3

```

```output
2
```

**Test 3** — A star of four blue towns: every pair has an even count

```input
4
0 0 0 0
1 2
1 3
1 4

```

```output
6
```

**Test 4** — A line of five towns, red, blue, red, blue, red

```input
5
1 0 1 0 1
1 2
2 3
3 4
4 5

```

```output
4
```

**Test 5** — A big input: a chain of 200,000 towns with random colours

This case is too long to print here. The local checker runs it as test 5 of this task.

</details>

</details>

<details class="spoiler">
<summary>Task 04 · Weighted depot</summary>

A council has `n` towns (`1 ≤ n ≤ 2 * 10^5`) joined by `n - 1` roads so that every town can be reached from every other. Town `i` sends `d_i` parcels a day (`0 ≤ d_i ≤ 10^4`). A depot built in town `x` costs the sum, over all towns `i`, of `d_i` times the number of roads between `x` and `i`. Print the smallest possible cost and, after a space, the smallest town number where it is reached.

The first line holds `n`. The second line holds `d_1 ... d_n`. Each of the next `n - 1` lines holds a road `a b`.

**Sample input**

```input
9
5 0 3 2 0 4 1 0 6
1 2
1 3
2 4
2 5
5 6
5 7
3 8
8 9

```

**Sample output**

```output
40 1
```

<details class="spoiler">
<summary>Hint for 04</summary>

Compute the cost for town 1 directly: the sum of `d_i * depth_i`. When the depot moves from a parent `p` to its child `v`, every parcel from the subtree of `v` travels one road less and every other parcel one road more. The change is the total demand minus twice the demand in the subtree of `v`. Get the demand of every subtree by walking the list of towns backwards, then go forwards to fill in the costs. Keep the smallest cost and the smallest town number among ties. The cost can reach about `4 * 10^14`, and the tree can be a chain.

</details>

<details class="spoiler">
<summary>More test cases for 04</summary>

**Test 1** — A single town with demand 7

```input
1
7

```

```output
0 1
```

**Test 2** — A line of four towns with equal demands: towns 2 and 3 tie

```input
4
1 1 1 1
1 2
2 3
3 4

```

```output
4 2
```

**Test 3** — A line of four towns with no demand at all

```input
4
0 0 0 0
1 2
2 3
3 4

```

```output
0 1
```

**Test 4** — A line of five towns where only town 3 has demand

```input
5
0 0 9 0 0
1 2
2 3
3 4
4 5

```

```output
0 3
```

**Test 5** — A big input: a chain of 200,000 towns with demands up to 10,000

This case is too long to print here. The local checker runs it as test 5 of this task.

</details>

</details>

### Where to return if you get stuck

- Task 01: the two searches and the proof that the farthest town is an end, in [[TR-02.01]]. The ring is the longest route plus the new road; the two smallest trees need their own check.
- Task 02: the two numbers per town and the way a child's numbers enter its parent, in [[TR-02.03]]. The three-state version for lamps shows how to add a third fact.
- Task 03: merging children one at a time, pairing before adding, in [[TR-02.04]]. The list walked backwards, in [[TR-02.05]].
- Task 04: the step `n - 2 * size[child]` in [[TR-02.06]]. Counters and sizes from [[TR-02.04]].
- If a solution passes the samples but fails the big test, check the type of every total and a chain of 200,000 towns, in [[TR-02.05]].

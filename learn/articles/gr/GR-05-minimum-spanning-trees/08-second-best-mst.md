---
id: GR-05.08
title: "Second-best MST"
level: L4
hard: false
prereqs: [GR-05.04, GR-05.05]
cues: ["second-best MST", "second best minimum spanning tree", "runner-up network", "next cheapest spanning tree", "swap one edge", "add a non-tree edge and remove the heaviest edge on the cycle", "maximum edge on a tree path", "path maximum table", "strictly larger total", "two largest distinct weights on a path", "replacement edge", "backup plan", "second smallest total among spanning trees", "spanning trees sorted by cost", "tie with the path maximum"]
---

> [!story] Plan B for the road crew
> The road crew has a best plan, a minimum spanning tree. The mayor asks for a backup plan: a different set of roads that still connects every town and costs as little extra as possible. The crew does not start from scratch. It looks at every road that is not in the plan, thinks "what if we built this one instead?", and finds which road of the plan it would replace. The cheapest swap is Plan B. This section shows that nothing better than the best single swap exists.

The **second-best** minimum spanning tree is the cheapest spanning tree among all spanning trees other than the best one. Here "other" needs care when costs tie, and that care is the second half of this section.

### The picture: one swap

> [!picture] Swap one road
> Take the cheapest tree. Pick a road that is not in it and add it. The tree now has exactly one cycle, which runs along the tree path between the new road's ends. To get a tree again, remove one road of that cycle. The cheapest result removes the dearest road of the cycle.
>
> | In the road crew's story | In the program |
> |---|---|
> | the best plan | the minimum spanning tree `T` |
> | a road not in the plan | a non-tree road `e = (u, v, w)` |
> | "what if we built this one" | add `e` to `T`: one cycle appears |
> | the road it would replace | the dearest road on the tree path from `u` to `v` |
> | the extra cost of the backup plan | `w - (cost of the replaced road)` |
> | the best backup | the smallest extra over all non-tree roads |

![The cheapest tree of the six towns with a dashed road three to five of cost six added. It closes the cycle three, four, five. The dearest tree road on that cycle is three to four of cost five. Swapping them raises the total from eighteen to nineteen.](img/swap.svg)

{{trace: GR-05/second.trace.md}}

### The idea in plain words

**The claim.** The second-best tree is the best tree with **one road replaced**. So there is no need to look at trees that differ in two or more roads.

**The recipe.**
1. Build a minimum spanning tree `T` and its total `L`.
2. For every road `e = (u, v, w)` that is not in `T` (and is not a self-loop), find the largest cost `M(u, v)` on the tree path between `u` and `v`.
3. The tree `T - (that road) + e` costs `L + w - M(u, v)`.
4. The second-best total is the smallest of these numbers over all non-tree roads. If there is no such road, there is no second tree.

**What "second" means when costs tie.** There are two natural readings, and they give different answers when the minimum spanning tree is not unique:
- **Runner-up (equal allowed).** The second smallest total among all spanning trees, counting different trees separately. If a second cheapest network of the same cost exists, the answer equals `L`. The recipe above gives this directly: a swap with `w = M(u, v)` costs `L`.
- **Strictly worse.** The smallest total that is strictly larger than `L`. A swap with `w = M(u, v)` does not help; you must remove a road cheaper than `w`. So for each non-tree road you need the largest cost on the path that is **strictly smaller** than `w`. That means keeping the two largest *distinct* costs on every tree path.

**Path maxima.** Every method needs, for a pair of towns, the largest road on the tree path. For `n` up to about 1000 you can fill a table `M[u][v]` by running one walk from every town, in `O(n²)`. For larger `n`, use a lowest-common-ancestor structure with binary lifting ([[TR-03]]) or the reconstruction tree of [[GR-05.10]], which answers each query in `O(log n)`.

**Why only one swap.** A second tree that differs from `T` in many roads is never cheaper than the best single swap. The proof is in "Why it works".

### A tiny example by hand

The four towns of the previous sections: `1-2` costs 4, `2-3` costs 1, `3-4` costs 3, `1-4` costs 2, `1-3` costs 5. The minimum spanning tree is `2-3`, `1-4`, `3-4`, total `L = 6`. The tree is the path `2 - 3 - 4 - 1`.

**Non-tree road** `1-2` **(4).** The tree path from 1 to 2 is `1-4`, `4-3`, `3-2` with costs 2, 3, 1. The largest is 3. New total: `6 + 4 - 3 = 7`.

**Non-tree road** `1-3` **(5).** The tree path from 1 to 3 is `1-4`, `4-3` with costs 2 and 3. The largest is 3. New total: `6 + 5 - 3 = 8`.

**The second-best total is 7.** The matching tree is `2-3`, `1-4`, `1-2` (costs 1 + 2 + 4). All other spanning trees of this graph cost at least 7.

**A tie.** In the six-town network of the traces, the non-tree road `1-3` (3) has path `1-2`, `2-3` with costs 3 and 2, whose largest is 3. The swap costs `18 + 3 - 3 = 18`: a second cheapest network. So the runner-up total is 18, but the strictly larger second total is 19: the same road with the next smaller cost on the path (2) gives `18 + 3 - 2 = 19`.

### The precise version

**Runner-up (equal allowed).**
1. Sort the roads, run Kruskal, record the tree roads and the total `L`.
2. For every start town, walk the tree and fill `M[start][v]`, the largest cost on the path from `start` to `v`.
3. For every non-tree road `(u, v, w)` that is not a self-loop, take `L + w - M[u][v]`.
4. Print the smallest, or `-1` if there was no candidate.

{{code: GR-05/snippets.cpp region=swap}}

**Strictly worse.** Keep for every pair a *top two* summary: the largest cost on the path `first`, and the largest cost that is strictly smaller than `first`, called `second` (or `-1` if none). Extending a path by a road of cost `c`:
- if `c > first`: new `first = c`, new `second = old first`;
- if `c == first`: unchanged;
- if `c < first`: `second = max(second, c)`.

For a non-tree road of cost `w`: if `w > first` remove the road of cost `first`; if `w == first` remove the road of cost `second` (skip this road if `second = -1`). The new total is `L + w - removed`.

Rules to remember:

1. **Self-loops are never candidates.** They are not on any tree path and cannot join two parts.
2. **A swap with** `w == M` **gives the same total.** For the runner-up it counts; for strictly worse it does not.
3. **The tree edge removed must lie on the path.** Removing any other road breaks connectivity.
4. **Costs along a tree path are computed once per start town.** Do not recompute per road.
5. **Check the no-candidate case.** A tree with no extra roads has no second tree: print `-1`.
6. **Use** `long long` **for totals.** `L` can reach `10^12` and more.

### Why it works

**In one breath.** For any spanning tree `S` other than the minimum tree `T`, some single swap from `T` costs no more than `S`.

**The exchange fact.** Between two spanning trees `S` and `T` there is a pairing of the roads of `S` not in `T` with the roads of `T` not in `S`, such that for every pair `(e, f)` the graph `T - f + e` is again a spanning tree. This is the *symmetric exchange* property of the cycle-free sets of a graph (a standard fact, proved in any text on matroids). In graph words: `f` always lies on the tree cycle that `e` closes.

**The argument.** Let `S ≠ T` be a spanning tree, and pair the roads as above: `e_1, ..., e_k` in `S - T` with `f_1, ..., f_k` in `T - S`. Because `f_i` lies on the tree path of `e_i`, we have `w(f_i) ≤ M(e_i)`, the largest cost on that path. Because `T` is a minimum spanning tree, `M(e_i) ≤ w(e_i)` (the cycle rule, [[GR-05.04]]). So each gain `g_i = w(e_i) - w(f_i)` satisfies
`g_i ≥ w(e_i) - M(e_i) ≥ 0`.
The total of `S` is `L + g_1 + ... + g_k`, with all terms at least 0. So `w(S) - L` is at least `w(e_1) - M(e_1)`, which is the gain of a single swap that uses the best road on the path. So the cheapest single swap is no dearer than any other tree `S ≠ T`.

**The strict version.** If `w(S) > L`, then some `g_i > 0`. For that `e_i`, the largest path cost strictly below `w(e_i)` is at least `w(f_i)` (since `w(f_i) < w(e_i)`), so the strict swap for `e_i` has gain at most `g_i`, which is at most `w(S) - L`. So the best strict swap is no dearer than any tree with a strictly larger total.

**Check on the tiny example.** Both swaps cost more than 6, and the cheaper one gives 7. Any tree with two changed roads would cost at least 7 as well.

### What it costs

Building the tree: `O(m log m)`. The table `M`: `n` walks of `O(n)` each, `O(n²)` time and memory (a million entries for `n = 1000`). Scanning the non-tree roads: `O(m)`. For `n = 2 * 10^5` use a lifting table, `O(n log n)` memory and `O(log n)` per road, as in [[TR-03]].

### Example problem E1: runner-up network

> **Problem.** A connected network of `n` towns and `m` roads `a b w` is given. Consider all spanning trees, and list their total costs in non-decreasing order (different trees count separately, even if their totals are equal). Print the second number in the list, or `-1` if there is only one spanning tree.
>
> Limits: `1 ≤ n ≤ 1000`, `0 ≤ m ≤ 3000`, `1 ≤ w ≤ 10^9`.
>
> Example: the six-town network from the traces prints `18`. The cheapest total is 18 and a second tree of the same total exists (swap `1-2` for `1-3`).

**Plan.**
1. **Kruskal**, keeping a flag for the tree roads and the total.
2. **Table of path maxima** by a walk from every town over the tree.
3. **For every non-tree road** compute `L + w - M[a][b]` and keep the minimum.
4. **If no candidate** exists, print `-1`.

{{code: GR-05/runnerup.teach.cpp region=solve}}

The program was compared with a brute force that lists the total of every spanning tree and takes the second smallest. The random inputs have 1 to 6 towns, a random tree plus up to four extra roads (self-loops and parallel roads included), shuffled, with costs from 1 to a bound between 1 and 6. The hand-made inputs include one town with no road (`-1`), one town with a self-loop (`-1`), two towns with one road (`-1`), two parallel roads of equal cost (the answer is that same cost), two parallel roads of costs 5 and 9 (9), a triangle of equal costs (the total again), a triangle with costs 1, 2, 7 (8), and a four-town graph where two roads of cost 3 tie.

**Cost.** `O(m log m + n²)`.

**Contest version.**

{{code: GR-05/runnerup.contest.cpp region=snippet}}

### Example problem E2: strictly worse network

> **Problem.** A connected network of `n` towns and `m` roads `a b w` is given. Print the smallest total cost of a spanning tree whose total is **strictly larger** than the cheapest total, or `-1` if every spanning tree has the same total.
>
> Limits: `1 ≤ n ≤ 1000`, `0 ≤ m ≤ 3000`, `1 ≤ w ≤ 10^9`.
>
> Example: the six-town network from the traces prints `19`. The road `1-3` (3) ties with the dearest road `1-2` (3) on its tree path, so the next smaller road `2-3` (2) is removed: `18 + 3 - 2 = 19`. The road `3-5` (6) replaces `3-4` (5): `18 + 6 - 5 = 19`.

**Plan.**
1. **Kruskal** for the tree and the total.
2. **For every start town walk the tree** and keep, for each other town, the pair (`first`, `second`) of the two largest distinct costs on the path.
3. **For every non-tree road** pick the removed cost by the rule above and compute the new total.
4. **Print the smallest, or** `-1`.

{{code: GR-05/strictly.teach.cpp region=solve}}

The program was compared with a brute force that lists the total of every spanning tree and finds the smallest one above the least total. The random inputs have 1 to 6 towns, a random tree plus up to four extra roads, shuffled, with costs from 1 to a bound between 1 and 4, so that ties on paths are common. The hand-made inputs include one town (`-1`), one town with a self-loop (`-1`), two towns with one road (`-1`), two parallel roads of equal cost (`-1`, every tree has the same total), two parallel roads of costs 5 and 9 (9), a triangle of equal costs (`-1`), a triangle with costs 1, 2, 2 (4), a four-town graph with a tie between two roads of cost 3 (7) and a ring of four equal roads (`-1`).

**Cost.** `O(m log m + n²)`.

**Contest version.**

{{code: GR-05/strictly.contest.cpp region=snippet}}

### Where the picture breaks

> [!picture] Where the swap picture stops helping
> One swap explains the second best. It leaves out some points.
>
> | The picture says | What to remember |
> |---|---|
> | the second-best plan is one swap away | true for the runner-up and for the strictly larger total; it is not true for the third best |
> | remove the dearest road of the cycle | for the strict version, remove the dearest road that is cheaper than the new one |
> | any non-tree road will do | the best one minimises `w - M`, not `w` |
> | tie means no second plan | a tie gives another plan of the same cost (runner-up) or none strictly dearer |
> | a table is fine | `n²` memory is fine for 1000 towns and impossible for `2 * 10^5` |
> | the second-best tree is unique | there can be many; only the total is asked |

### Mistakes and misconceptions

> [!watch] Removing the wrong road
> The road that leaves the tree must lie on the tree path of the new road's ends. Removing the globally dearest tree road disconnects the tree.

> [!watch] Mixing the two meanings of "second"
> With a tie on the path, the runner-up equals the best total and the strict answer is larger. Read the statement before choosing.

> [!watch] Using only the largest cost on a path
> The strict version needs the largest cost *below the new road's cost*, which can be the second largest distinct cost on the path.

> [!watch] Forgetting loops and double roads
> A road from 3 to 3 can never replace anything: on its "path" there is no road, and the maximum is undefined. A second road between 2 and 3 with cost 6, however, is an ordinary candidate that replaces the first. Skip the first kind only.

> [!watch] Expecting that a second network exists
> If the graph has 4 towns and 3 roads, there is only one way. The loop over the other roads finds nothing, and the program prints its start value, for example 10^18. Print what the statement asks for in this case.

> [!watch] A quadratic table for a large input
> Reading `n = 2 * 10^5` into an `n x n` table fails. Switch to lifting or the reconstruction tree.

> [!watch] Building a new tree for each road left out
> "Leave out one tree road, and run Kruskal again" gives the right answer. But with 200,000 towns that is 200,000 runs. Go through the roads **outside** the tree instead: for each, one question for the largest cost on the tree path is enough.

### Check yourself

**1. The new total.** The best tree costs 40. A non-tree road of cost 12 closes a cycle whose largest tree road costs 9. What is the swapped total?

<details class="answer">
<summary>Show answer</summary>

`40 + 12 - 9 = 43`.

</details>

**2. Is a swap ever cheaper?** Can `w - M(u, v)` be negative for a non-tree road?

<details class="answer">
<summary>Show answer</summary>

No. If it were, replacing the tree road of cost `M` by this road would give a cheaper spanning tree, contradicting the minimality of `T`.

</details>

**3. A tie.** A non-tree road has the same cost as the largest road on its tree path. What is the extra cost of the swap, and what does it mean?

<details class="answer">
<summary>Show answer</summary>

Zero. There is a second minimum spanning tree with the same total, so the runner-up equals the best total.

</details>

**4. Strict, tie case.** The path costs are `2, 5, 5` and the road costs 5. Which road is removed in the strict version?

<details class="answer">
<summary>Show answer</summary>

The road of cost 2, the largest cost strictly below 5. The new total is `L + 5 - 2`.

</details>

**5. Counting candidates.** The tree has `n - 1` roads and the graph has `m` roads, none of them a self-loop. How many swaps are examined?

<details class="answer">
<summary>Show answer</summary>

`m - (n - 1)`, one per non-tree road.

</details>

**6. Memory.** What is the memory of the path table for `n = 1000`, with 8-byte entries?

<details class="answer">
<summary>Show answer</summary>

About 8 megabytes, which is fine. For the strict version with two entries per cell it is about 16 megabytes.

</details>

### Variants and extensions

- **Third best and beyond.** Needs a search over combinations of swaps (a priority queue of trees); it is a known harder problem.
- **Second best with a forced road.** To get the best tree that contains a given road, add the road and remove the largest on its cycle.
- **Replacement cost per tree road.** For every tree road, find the cheapest non-tree road that can replace it; one pass with a union-find over the tree after sorting the non-tree roads.
- **Large** `n`. Replace the table by binary lifting that stores the maximum (and second maximum) on each jump ([[TR-03]]).
- **Reconstruction tree.** Path maxima become values at a lowest common ancestor ([[GR-05.10]]).
- **Second-best shortest path.** A different problem with a different method ([[GR-04.05]]).

### What to practise next

- Compute the second-best total of the six-town network by listing all non-tree roads and path maxima.
- Change one cost so that the tie disappears and see how the runner-up and the strict answer move.
- Continue with [[GR-05.09]]: stop Kruskal early.

### Quick recap

- The second-best spanning tree is the best tree with one road swapped.
- For each non-tree road, the new total is `L + w - M`, where `M` is the largest cost on the tree path between its ends.
- Runner-up: take the minimum over non-tree roads; a tie with the path maximum gives a second tree of the same total.
- Strictly larger total: keep the two largest distinct costs on every path and, on a tie, remove the next smaller road.
- For `n ≤ 1000` an `n x n` table of path maxima is enough; for larger `n` use lifting or the reconstruction tree.
- A graph with no extra roads has no second tree.

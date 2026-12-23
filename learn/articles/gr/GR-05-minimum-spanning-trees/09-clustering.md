---
id: GR-05.09
title: "Clustering"
level: L4
hard: false
prereqs: [GR-05.01, GR-05.07]
cues: ["clustering", "single linkage clustering", "k-clustering with maximum spacing", "stop Kruskal at k groups", "spacing between clusters", "dendrogram", "hierarchical clustering", "cut the heaviest edges of the minimum spanning tree", "number of components at a threshold", "split into k groups as far apart as possible", "remove the k minus 1 heaviest tree edges", "merge costs in order", "components after adding edges up to weight T", "cheapest way to build k separate networks", "distance between groups is the closest pair"]
---

> [!story] Albums for a thousand photos
> A photographer has a thousand photos and a number that says how different any two photos are. She wants to sort them into exactly `k` albums so that photos in different albums are as different as possible: the closest pair of photos taken from two different albums should still be far apart. She starts with one album per photo, and repeats one step: find the two albums that contain the most similar pair of photos, and merge them. When `k` albums remain, she stops. The step she repeats is exactly Kruskal's algorithm.

**Clustering** here means splitting the towns into `k` groups, or *clusters*, so that towns in different clusters are far apart. The distance between two clusters is the cost of the cheapest road between a town of one and a town of the other. The smallest such distance over all pairs of clusters is the **spacing** of the clustering. We want the largest possible spacing for exactly `k` clusters.

### The picture: a merge tree and a cutting line

> [!picture] The dendrogram
> Every merge of Kruskal is a joint in a tree. The towns are leaves. Two groups meet at a height equal to the cost of the road that merged them. Draw a horizontal line at some height: the pieces of the tree below the line are the clusters.
>
> | In the albums | In the program |
> |---|---|
> | an album | a group of the union-find |
> | merging the two closest albums | the next successful `unite` of Kruskal |
> | how different the closest pair is | the cost of the merging road |
> | stopping at `k` albums | stop when the number of groups equals `k` |
> | the gap between the final albums | the spacing: the cost of the next road that would merge two groups |
> | "how many albums if I allow photos to differ by at most `T`" | the number of groups after all merges of cost at most `T` |

![A merge tree over the six towns. Towns two and three merge at cost two, town one joins them at three, towns four and five merge at four, town six joins them at four, and the two groups merge at five. A dashed line only below the top cuts the tree into two clusters.](img/cluster.svg)

{{trace: GR-05/cluster.trace.md}}

### The idea in plain words

**Stop early.** Kruskal merges `n` singleton groups into one group in `n - 1` steps. After `n - k` merges there are `k` groups. These are the clusters.

**The spacing is the next merge.** The cheapest road between two different clusters is the cost of the next merge Kruskal would make. All cheaper roads were already used inside clusters. So the spacing of the Kruskal clustering is `w_{n-k+1}`, the cost of the `(n - k + 1)`-th merge. For `k = 1` there is no road between clusters, and the question has no answer.

**It is the best possible.** No other split into exactly `k` clusters has a larger spacing. The proof is short and is given below.

**Same thing, different cut.** The clusters are the pieces left when you delete the `k - 1` heaviest roads of a minimum spanning tree. The spacing is the cost of the lightest deleted road.

**Counting clusters at a threshold.** If two towns are in the same cluster whenever a road of cost at most `T` joins them (directly or through others), the number of clusters is `n` minus the number of Kruskal merges of cost at most `T`. Store the merge costs in a sorted list; each query is a binary search (E2).

**Cheapest way to build** `k` **separate networks.** If you only need `k` separate connected networks, you do not need the last `k - 1` merges. The minimum total cost is the minimum spanning tree's total minus its `k - 1` heaviest roads. It is the same stopping rule.

**Single linkage.** In statistics, this method is called *single-linkage hierarchical clustering*: the distance between two clusters is the distance of their closest pair.

### A tiny example by hand

Four towns: `1-2` costs 4, `2-3` costs 1, `3-4` costs 3, `1-4` costs 2, `1-3` costs 5. Kruskal's merges, in order: `2-3` (1), `1-4` (2), `3-4` (3). The other two roads never merge anything.

- `k = 4`. No merge. Spacing = the next merge cost = 1 (the cheapest road).
- `k = 3`. One merge: `{2,3} {1} {4}`. Spacing = 2 (next merge `1-4`).
- `k = 2`. Two merges: `{2,3} {1,4}`. Spacing = 3 (next merge `3-4`). The cheapest road between the two clusters is `3-4` with cost 3; the others, `1-2` (4) and `1-3` (5), are dearer.
- `k = 1`. All merged. No spacing.

**Thresholds.** The merge costs are `1, 2, 3`. With limit `T = 2` two merges have cost at most 2, so there are `4 - 2 = 2` clusters. With `T = 0` there are 4, and with `T = 3` there is 1.

**A second hand example: a chain.** Six towns lie on a line. The roads are `1-2` with cost 3, `2-3` with cost 1, `3-4` with cost 4, `4-5` with cost 1 and `5-6` with cost 5. Kruskal merges in this order: `2-3` (1), `4-5` (1), `1-2` (3), `3-4` (4), `5-6` (5). The merge costs form the sorted list `1, 1, 3, 4, 5`.

For `k = 3` you stop after `6 - 3 = 3` merges, which leaves `{1,2,3}`, `{4,5}` and `{6}`. The next merge costs 4, so the spacing is 4. You can check it by hand: the cheapest road between two of the three groups is `3-4`, with cost 4, and the road `5-6` costs 5.

For thresholds, count the stored costs at most `T`. The number of groups is 6 for `T = 0`, then 4 for `T = 1` and `T = 2`, then 3 for `T = 3`, 2 for `T = 4` and 1 for `T = 5`. Notice that two limits can give the same answer, because only the merge costs change the count.

### The precise version

**Largest spacing for** `k` **clusters.**
1. If `k = 1`, there is no spacing.
2. Sort the roads, start a union-find, and set `groups = n`.
3. For each road: if its ends are in the same group, skip it. If `groups == k`, this road would be the next merge: its cost is the spacing. Otherwise unite and decrease `groups`.

{{code: GR-05/snippets.cpp region=cluster}}

**Groups at a threshold.** Run Kruskal to the end, storing the cost of every successful merge in an array (it is already sorted). For a limit `T`, the number of clusters is `n - (number of stored costs ≤ T)`. Use `upper_bound`.

Rules to remember:

1. `n - k` **merges, then look at the next one.** The spacing is the cost of the first road that would merge two of the `k` groups.
2. **Skip roads inside groups before comparing the group count.** A skipped road is not the next merge.
3. `k = 1` **has no spacing.** Decide what to print before you look for a road.
4. **The merge costs are sorted already.** No second sort for threshold queries.
5. **Use** `upper_bound` **for "cost at most** `T`**".** `lower_bound` would count costs strictly below.
6. **The graph must connect.** If it does not, some counts and spacings are undefined; read the statement for the convention.

### Why it works

**In one breath.** Any other split into `k` clusters must cut some road that Kruskal used inside a cluster, and that road costs no more than the spacing.

**Spacing of Kruskal's clustering.** Kruskal's clusters are the `k` groups after `n - k` merges. Every road between two of them is not yet merged, so it was not read before the next merge, or it was read and skipped inside a group (and then does not connect two clusters). So every road between different clusters costs at least `d`, the cost of the next merge, and the next merge itself has cost `d`. So the spacing is exactly `d`.

**Optimality.** Let `C'` be any other split into exactly `k` non-empty clusters. Because `C'` is different from Kruskal's split `C`, there is a cluster `A` of `C` that contains two towns `p` and `q` that lie in different clusters of `C'`. The towns `p` and `q` are joined inside `A` by a path of roads that Kruskal used, all with cost at most `d` (they were merged before the next merge, whose cost is `d`, and merges come in non-decreasing cost). Walk along the path from `p` to `q`. The clusters of `C'` change at least once along the way, so some road `r` of the path joins two towns in different clusters of `C'`. It costs at most `d`, so the spacing of `C'` is at most `d`. So no clustering beats Kruskal's.

**Thresholds.** The groups at limit `T` are the components of the graph made of the roads with cost at most `T`. Kruskal reaches exactly these components after its last merge of cost at most `T`. Each merge reduces the number of components by one.

**Check on the tiny example.** For `k = 2`, any other split of four towns into two non-empty groups must separate some pair joined by a used road of cost at most 3. The split `{1}`, `{2,3,4}` has spacing `min(4, 2, 5) = 2`, the split `{2,3}`, `{1,4}` has spacing 3, and `{4}`, `{1,2,3}` has spacing `min(3, 2) = 2`. The best is 3, as found.

### What it costs

Sorting `O(m log m)`, union-find `O(m α(n))`. Threshold queries: `O(log n)` each after one pass. Memory `O(n + m)`.

### Example problem E1: the largest spacing

> **Problem.** A connected network of `n` towns and `m` roads `a b w` is given, and a number `k` with `1 ≤ k ≤ n`. Split the towns into exactly `k` non-empty groups so that the cheapest road between two towns of different groups is as dear as possible. Print the cost of that road, or `-1` if `k = 1`.
>
> Limits: `1 ≤ n ≤ 2 * 10^5`, `0 ≤ m ≤ 5 * 10^5`, `1 ≤ w ≤ 10^9`.
>
> Example: the six-town network from the traces with `k = 3` prints `4`. The merges `2-3` (2), `1-2` (3) and `4-5` (4, the first of two) give `{1,2,3} {4,5} {6}`, and the next merge costs 4 (`5-6`), so the cheapest road between two groups is 4.

**Plan.**
1. **If** `k = 1` print `-1`.
2. **Sort** the roads and start a union-find with `groups = n`.
3. **Scan the roads.** Skip roads inside a group. If `groups == k`, print the cost of this road and stop.
4. **Otherwise** unite and decrease `groups`.

{{code: GR-05/spacing.teach.cpp region=solve}}

The program was compared with a brute force that tries every way to split the towns into exactly `k` non-empty groups and keeps the best spacing. The random inputs have 1 to 7 towns, a random tree plus up to four extra roads, costs from 1 to a bound between 1 and 9, and a random `k` from 1 to `n`. The hand-made inputs include one town with `k = 1` (`-1`), two towns with `k = 1` (`-1`), two towns with `k = 2`, a triangle of equal costs with `k = 2` (1), a triangle with three towns each alone (the cheapest road), a chain with a dear middle road and `k = 2` (that dear road), a five-town graph with `k = 3`, and a graph with a self-loop and repeated costs.

**Cost.** `O(m log m)`.

**Contest version.**

{{code: GR-05/spacing.contest.cpp region=snippet}}

### Example problem E2: groups at a threshold

> **Problem.** A network of `n` towns and `m` roads `a b w` is given (it may be disconnected), followed by `q` limits `T`. For each limit, print the number of connected groups of towns when only roads of cost at most `T` exist.
>
> Limits: `1 ≤ n ≤ 2 * 10^5`, `0 ≤ m ≤ 5 * 10^5`, `1 ≤ q ≤ 2 * 10^5`, `0 ≤ T, w ≤ 10^9`.
>
> Example: the six-town network from the traces with limits `1 2 3 4 5` prints `6 5 4 2 1`. The merge costs are `2, 3, 4, 4, 5`, so the counts are `6 - 0`, `6 - 1`, `6 - 2`, `6 - 4` and `6 - 5`.

**Plan.**
1. **Run Kruskal** and store the cost of every successful merge in order.
2. **For each limit** `T` count the stored costs at most `T` with `upper_bound`.
3. **Print** `n` **minus that count.**

{{code: GR-05/thresholds.teach.cpp region=solve}}

The program was compared with a brute force that rebuilds the groups from scratch for every limit by repeated relabelling. The random inputs have 1 to 8 towns, 0 to 10 roads with costs from 1 to 9 and 0 to 5 limits between 0 and 10. The hand-made inputs include one town with no limits (an empty line), one town with two limits, two towns joined by one road next to two towns joined by nothing, a triangle with costs 2, 2, 1 and limits `0 1 2 3`, a graph with two roads and three limits, and a graph with a self-loop.

**Cost.** `O((m + q) log m)`.

**Contest version.**

{{code: GR-05/thresholds.contest.cpp region=snippet}}

### Where the picture breaks

> [!picture] Where the albums stop helping
> The album picture explains single linkage. It leaves out some points.
>
> | The picture says | What to remember |
> |---|---|
> | the closest pair decides | single linkage only looks at the closest pair; one stray photo can chain two albums together |
> | stop when `k` albums remain | the spacing is the cost of the next merge, which you must still find |
> | the clusters are well shaped | they can be long and thin, because chains of near neighbours merge |
> | any distance works | the guarantee needs the graph distances to be the roads given; missing roads count as infinite |
> | it is the only method | other methods (k-means, average linkage) optimise different goals |
> | the graph is complete | if some pairs have no road, a cluster boundary may have no road at all |

### Mistakes and misconceptions

> [!watch] Stopping after `k` merges
> With 10 towns and `k = 3`, three merges leave 7 groups. You need 3 groups, so 7 merges. Each merge lowers the number by one: stop after `n - k`, or when the counter of groups has reached `k`.

> [!watch] Returning the last merge instead of the next
> The spacing is the cost of the first road that would merge two of the final clusters, not the cost of the last road that was merged.

> [!watch] Taking a skipped road for the next merge
> After the merges with 1 and 2, the next road in the list may lie **inside** a group. Its cost says nothing about the distance between clusters. Go on until a road joins two different groups; only this one gives the spacing.

> [!watch] Forgetting `k = 1`
> All towns form one cluster, and there is no road between clusters. The code looks for the next merge after the last one, finds none, and prints an old value or infinity. Decide what the task wants here, and handle it before the loop.

> [!watch] `lower_bound` for "at most"
> The merge costs are 1, 2, 3. For the limit 2, two merges happen. `lower_bound(2)` returns 1, because it counts only smaller costs. `upper_bound(2)` returns 2. Always test with a limit that occurs in the list.

> [!watch] Expecting groups of similar size
> A long chain of towns, each close to the next, becomes a single cluster, while two lonely towns form the others. The method looks only at the nearest neighbour. If the task wants equal sizes, it is a different problem.

> [!watch] Measuring from centre to centre
> Two groups on a line: {0, 10} and {11}. Their centres 5 and 11 are 6 apart. The spacing is 1, from 10 to 11. It is defined by the **closest** pair of towns from two groups, and only this fits Kruskal's order.

### Check yourself

**1. How many merges?** `n = 10` and `k = 3`. How many merges has Kruskal made when it stops?

<details class="answer">
<summary>Show answer</summary>

Seven, `n - k`. Each merge removes one group, and `10 - 7 = 3`.

</details>

**2. The spacing.** Kruskal's merge costs are `1, 1, 2, 5, 5, 9`. With `n = 7`, what is the spacing for `k = 3`?

<details class="answer">
<summary>Show answer</summary>

`n - k = 4` merges are made (costs 1, 1, 2, 5). The next merge costs 5, so the spacing is 5.

</details>

**3. Threshold count.** Same merge costs. How many clusters at `T = 4`?

<details class="answer">
<summary>Show answer</summary>

Three merges have cost at most 4, so there are `7 - 3 = 4` clusters.

</details>

**4. Cheapest** `k` **networks.** The minimum spanning tree has roads of cost `1, 2, 3, 10, 20`. What is the cheapest way to have exactly 3 separate networks?

<details class="answer">
<summary>Show answer</summary>

Drop the two heaviest roads (10 and 20): the total is `1 + 2 + 3 = 6`.

</details>

**5. A chain effect.** Why can single linkage give one very large cluster?

<details class="answer">
<summary>Show answer</summary>

It merges groups as soon as one pair of their towns is close, so a chain of close neighbours joins many towns into one cluster even if the two ends are far apart.

</details>

**6. A disconnected graph.** Two components, `k = 1`. What can you say?

<details class="answer">
<summary>Show answer</summary>

The towns cannot be in one connected group, so a problem that needs "connected clusters" has no answer for `k = 1`. For the threshold count the number of clusters never drops below 2.

</details>

### Variants and extensions

- **Minimum total for** `k` **networks.** Sum of the first `n - k` merge costs.
- **Heaviest** `k - 1` **tree roads.** Equivalent view: cut the minimum spanning tree.
- **Largest spacing without fixing** `k`. The merge costs form a curve; large jumps suggest natural cluster counts.
- **Weights from points.** Distances between points in the plane: build the complete graph for small `n`, or use a geometric tree.
- **Queries on a dendrogram.** The reconstruction tree stores the whole merge tree ([[GR-05.10]]).
- **Other linkages.** Average, complete and Ward linkage are different algorithms and do not reduce to a minimum spanning tree.
- Clustering with a cost formula for every pair, and far too many pairs to list, is the subject of [[GR-05.11]].

### What to practise next

- List the merge costs of the six-town network and answer thresholds `T = 0..9` by hand.
- Modify E1 to print the clusters themselves, using the group names.
- Continue with [[GR-05.10]]: keep the whole merge tree and answer questions on it.

### Quick recap

- Stop Kruskal when `k` groups remain, after `n - k` merges: those groups are the clusters.
- The spacing is the cost of the next merge, and no other `k`-clustering has a larger spacing.
- The clusters are what remains after deleting the `k - 1` heaviest roads of a minimum spanning tree.
- Groups at limit `T`: `n` minus the number of merge costs at most `T`, by binary search.
- `k = 1` has no spacing; a skipped road is never the next merge.
- Single linkage can chain towns together and produce uneven clusters.

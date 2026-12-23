---
id: DS-06.02
title: "Union by size or rank"
level: L4
hard: false
prereqs: [DS-06.01]
cues: ["union by size or rank", "union by size", "union by rank", "weighted union", "link by size", "smaller under larger", "hang the smaller tree", "tree height log n", "log n depth", "rank of a tree", "rank upper bound for height", "without path compression", "first redundant edge", "redundant connection", "cycle in an undirected graph", "edge that closes a cycle", "Kruskal style sorting", "widest path", "maximum bottleneck", "bottleneck path with union find"]
---

> [!story] Two companies merge
> Two companies decide to merge. One has 400 employees, the other has 12. The new owner must choose which head will report to the other. If the big company's head reports to the small company's head, then 400 people each gain one extra level above them. If the small company's head reports to the big one's, only 12 people do. The owner always chooses the second way. After many mergers the tallest chain of command is still short, because anyone who ever got pushed one level down was in a company that, at that moment, doubled in size.

[[DS-06.01]] made `find` cheap by flattening paths after the fact. This section prevents the long paths in the first place. When two trees are joined, hang the **smaller** one under the **larger** one. The result is a guarantee that holds even with no path compression: no tree ever has height above `log2 n`.

### The picture: the small tree goes under the large one

> [!picture] The merger rule
> Joining two trees means choosing which root becomes the child. The rule decides how tall the new tree is.
>
> | In the merger | In the program |
> |---|---|
> | the number of employees of a company | `size[root]`, the number of items in the tree |
> | the head of the bigger company stays on top | the root with the larger size stays a root |
> | the smaller head reports to the bigger head | `parent[small] = large` |
> | everyone in the small company gets one level deeper | their depth grows by 1 |
> | the bigger company's levels do not change | the depth of the large tree's items is unchanged |
> | the total headcount of the new company | `size[large] += size[small]` |

![Two trees. The left tree has four cities with root A. The right tree has two cities with root B. B is hung under A, so the combined tree of six cities keeps A as its root.](img/union.svg)

The trace joins six cities in six steps. Step 4 joins two sets of the same size, so the tie keeps the first root. Step 6 finds nothing to do, because the two ends are already in one tree.

{{trace: DS-06/union.trace.md}}

### The idea in plain words

**The rule.** To unite `a` and `b`, first find their roots `ra` and `rb`. If they are equal, stop. Otherwise make the root of the **smaller** tree a child of the root of the **larger** tree, and add the sizes. On a tie either choice is fine.

**Size or rank.** There are two common bookkeeping schemes:
- **By size:** `size[root]` is the number of items in the tree. Hang the smaller under the larger.
- **By rank:** `rank[root]` is an upper bound for the height of the tree. Hang the lower rank under the higher. When the two ranks are equal, the new root's rank grows by one, because only then does the tree get taller.

Size is easier to explain and is also useful as data (for example, "how big is the group of `x`?"). Rank saves a few bytes and does not need to be exact once path compression changes the heights. Both give the same guarantee.

**The guarantee.** With union by size (or rank), and no compression at all, every tree has height at most `log2 n`. A find on `n = 10^6` items follows at most 19 links.

**Why the rule helps.** An item gets one level deeper only when its tree is hung under another tree that is at least as big. Then its tree has at least doubled in size. A set can double at most `log2 n` times before it holds all `n` items. So no item can be pushed down more than `log2 n` times.

**Combining with path compression.** Use both. Union by size bounds the worst case for any single `find`; compression flattens what has already been used. Together they give the nearly constant cost described in [[DS-06.07]]. In practice one of the two is often enough, but both together is the standard form and costs two extra lines.

**The return value of** `unite`. Return `true` when two different sets were joined and `false` when the items were already together. Problems about cycles and about counting groups use this value directly.

**A cheap variant.** Link by random coin flip: choose which root becomes the parent at random. It is simpler than counting, and with compression it has a similar bound on average, but the deterministic rule needs no luck.

### A tiny example by hand

Six cities, sizes all 1. Ties keep the first root.

1. **unite(1, 2).** Sizes 1 and 1: tie, so city 2 goes under city 1. `size[1] = 2`.
2. **unite(3, 4).** Tie: city 4 under city 3. `size[3] = 2`.
3. **unite(2, 4).** The roots are 1 and 3, both of size 2: tie, so root 3 goes under root 1. `size[1] = 4`. City 4 is now two links below city 1 (4 → 3 → 1).
4. **unite(5, 6).** City 6 under city 5. `size[5] = 2`.
5. **unite(6, 1).** The roots are 5 (size 2) and 1 (size 4). The smaller one goes under the larger: root 5 under root 1. `size[1] = 6`.

The deepest city is 4 or 6, two links below the root. Without the rule, joining root 1 under root 5 in step 5 would have pushed the four items of the big tree one level down instead of the two items of the small one.

**The rank bookkeeping on the same input.** Ranks start at 0. Steps 1, 2 and 4 join equal ranks, so the new roots 1, 3 and 5 have rank 1. Step 3 joins two roots of rank 1, so root 1 gets rank 2. In step 5 the ranks are 1 (root 5) and 2 (root 1): the lower rank goes under the higher one, and the rank of root 1 stays 2.

### The precise version

The size version. It also compresses, because the rule and the compression are used together:

{{code: DS-06/snippets.cpp region=unite-size}}

The rank version differs in two lines: the comparison and the rank update.

{{code: DS-06/snippets.cpp region=unite-rank}}

The run builds forests without any path compression, using three rules for joining, and measures the height of the tallest tree. The "chain" order is the worst case for the naive rule, and the "balanced pairing" is the worst case for the size rule:

{{code: DS-06/heights.run.md}}

Rules to remember:

1. **Compare the sizes of the roots, not of the items.** The sizes of non-roots are stale and must not be read.
2. **Add the sizes into the root that stays.** The root that becomes a child no longer needs its size.
3. **Return whether two sets were really joined.** Many problems count or test this.
4. **Union by rank needs the equal-rank case.** Only when both ranks are equal does the new root's rank grow.
5. **With union by size the height is at most** `log2 n`**, with or without compression.**
6. **Use** `long long` **only for data that can overflow.** Sizes are at most `n` and fit in an `int`.

### Why it works

**In one breath.** An item moves deeper only when its tree joins a tree at least as large, so the size of its tree at least doubles each time it moves; sizes are at most `n`, so there are at most `log2 n` moves.

**The claim.** Using only union by size (no compression), if an item `x` has depth `d`, then the tree that contains `x` has at least `2^d` items.

**Proof by induction on the number of unites.** At the start every depth is 0 and every tree has 1 item, and `2^0 = 1`. A unite hangs a root `s` under a root `t` with `size[s] ≤ size[t]`. Items of `t`'s tree keep their depth, and their tree only grew, so the claim still holds for them. An item `x` of `s`'s tree had depth `d` in a tree of at least `2^d` items. Now its depth is `d + 1` and the new tree has `size[s] + size[t] ≥ 2 * size[s] ≥ 2 * 2^d = 2^(d+1)` items. So the claim holds after the unite.

**The consequence.** The tree has at most `n` items, so `2^d ≤ n` and `d ≤ log2 n`.

**Union by rank.** By the same kind of induction, a root of rank `r` has a tree of at least `2^r` items, and the actual height is at most the rank. The rank grows only when two equal ranks meet, and then the new tree has at least twice as many items as each part. With compression the actual height may be smaller than the rank, which is why rank is called an upper bound.

**Check on the tiny example.** After the five unites, the six items are in one tree of height 2, and `log2 6` is about 2.58, so the height is below the bound. The run shows the bound in action. In the "chain" order the naive rule builds a path of `n - 1` links, while by size and by rank the height is 1. With random pairs the naive rule gives about 190 links for 1,024 towns and over 5,000 for 32,768, while the size and rank rules give 5 or 6. With the balanced pairing (join sets of equal size, round after round) the size and rank rules reach exactly `log2 n`, so the bound cannot be improved.

### What it costs

A `find` follows at most `log2 n` links, so `find`, `same` and `unite` cost `O(log n)`. With path compression added, the average cost over many operations is far smaller ([[DS-06.07]]). Memory is `n` integers for `parent` and `n` for `size`: 8 MB for `n = 10^6`.

### Example problem E1: the first redundant link

> **Problem.** There are `n` towns and `m` links, listed in the order they were built. A link is **redundant** if its two ends were already connected by earlier links when it was built. Print the number of the first redundant link, or 0 if every link joined two separate groups.
>
> Limits: `1 ≤ n, m ≤ 2 * 10^5`. A link may join a town to itself.
>
> Example: `n = 5` with the links (1,2), (3,4), (2,3), (1,4) gives 4. The first three links join separate groups. The fourth joins town 1 and town 4, which are already connected through 1-2-3-4.

**Plan.**
1. **Union-find** with union by size and path compression.
2. **For each link** `i`: call `unite`. If it returns `false`, the ends were already together: link `i` is redundant. Remember the first such `i`.
3. **Print** that number, or 0.

{{code: DS-06/redundant.teach.cpp region=solve}}

A link from a town to itself has equal roots, so it is redundant. This is the same test as cycle detection by traversal ([[GR-03.04]]), but it works while the links arrive one at a time.

The program was compared with a plain one that keeps a label for each town and relabels a whole group on every join. The random inputs have 2 to 8 towns and up to 9 links, with links that may repeat or join a town to itself. The hand-made inputs include two towns and no link (answer 0), one link, two identical links (answer 2), a triangle (answer 3), a path of three links with no redundant one (answer 0), a self-link as the third link (answer 3), and a square cycle (answer 4).

**Cost.** `O(m log n)` with the size rule alone, nearly `O(m)` with compression as well.

**Contest version.**

{{code: DS-06/redundant.contest.cpp region=snippet}}

### Example problem E2: the narrowest bridge

> **Problem.** There are `n` towns (`n ≥ 2`) and `m` two-way roads, and each road has a capacity `c` (the heaviest load it can carry). The capacity of a route is the smallest capacity on it. Print the largest capacity of a route from town 1 to town `n`, or `-1` if there is no route.
>
> Limits: `2 ≤ n ≤ 2 * 10^5`, `0 ≤ m ≤ 2 * 10^5`, `1 ≤ c ≤ 10^9`.
>
> Example: roads 1-2 (3), 2-4 (7), 1-3 (6), 3-4 (6) give 6. The route 1-2-4 has capacity 3, and the route 1-3-4 has capacity 6.

**Plan.**
1. **Sort the roads** from the largest capacity to the smallest.
2. **Add them one by one** to a union-find. After each road, ask whether towns 1 and `n` are in the same set.
3. **The first road that makes them meet** has the answer capacity: all roads added so far have capacity at least that value, and without the last road the two towns were apart.
4. **If they never meet,** print -1.

{{code: DS-06/widest.teach.cpp region=solve}}

This is the "widest path" problem. A shortest-path search ([[GR-04.06]]) can solve it too; the union-find does it with a sort and no heap.

The program was compared with a plain one that tries every capacity as a threshold and searches the graph with the roads at or above it. The random inputs have 2 to 7 towns and up to 10 roads, with capacities 1 to 9 or near `10^9`. The hand-made inputs include two towns with no road (answer −1), one road, a road from a town to itself (answer −1), a triangle where the direct road is the widest, a chain with capacities 7 and 3 (answer 3), the example above, two roads of `10^9`, two separate roads, and three roads where a parallel road of 9 beats one of 5 but a road of 2 limits the route to 2.

**Cost.** `O(m log m)` for the sort and nearly `O(m)` for the unions.

**Contest version.**

{{code: DS-06/widest.contest.cpp region=snippet}}

### Where the picture breaks

> [!picture] Where the merger story stops helping
> The merger story explains the rule. It leaves out some points.
>
> | The picture says | What to remember |
> |---|---|
> | the smaller company goes under | the size of the *tree*, not of the *group in the story*, decides. Only roots have meaningful sizes |
> | the owner counts employees | `size[]` is only valid at roots. After a merge the old root's size is never read again |
> | fewer levels means faster | the guarantee is on height. The cost of a single operation is still `O(log n)` in the worst case, not constant |
> | rank is the height | rank is only an upper bound once compression flattens a tree. Never use it as a depth |
> | the rule needs the tree sizes | a rough rule such as "join the root with the smaller index" gives no guarantee |
> | two big companies never merge | they do, and then both trees are large; the rule still hangs one under the other and the height grows by at most 1 |

### Mistakes and misconceptions

> [!watch] Reading the size of a non-root
> `size[x]` for an item that is not a root is stale. Always compare `size[find(a)]` with `size[find(b)]`, never `size[a]` with `size[b]`.

> [!watch] Adding the sizes to the wrong root
> After `parent[b] = a`, the size must be added to `a`, the root that stays. Writing `size[b] += size[a]` updates the child, and the next comparison is wrong.

> [!watch] Forgetting the equal-root test
> If `find(a) == find(b)`, joining them again does `size[a] += size[a]` and doubles the size, or hangs a root under itself. Return early when the roots are equal.

> [!watch] Treating rank as the exact height
> After path compression a tree may be shorter than its rank. Use rank only to decide the direction of a link, never as a depth.

> [!watch] Breaking ties in a way that matters
> On a tie either root may stay. If a problem needs a particular representative (for example the smallest label), keep that value as data at the root. Do not rely on the tie rule.

> [!watch] Sorting capacities in the wrong direction
> For the widest path the roads go from the largest capacity to the smallest. Sorting upwards finds the narrowest bridge that connects the towns, which is a different question.

> [!watch] Uniting the items instead of their roots
> `unite(5, 9)` compares `size[5]` with `size[9]` and hangs one under the other. If 5 already has a manager, it is torn away from its group, and the others stay behind. First `a = find(5)`, `b = find(9)`, and from then on use only `a` and `b`.

### Check yourself

**1. Which goes under?** The roots of two trees have sizes 3 and 5. Which root becomes the child?

<details class="answer">
<summary>Show answer</summary>

The root of the tree of size 3 becomes a child of the root of the tree of size 5. The new size is 8.

</details>

**2. The depth bound.** What is the greatest depth of any item in a union-by-size forest on `n = 1000` items?

<details class="answer">
<summary>Show answer</summary>

At most `floor(log2 1000) = 9`. A depth of `d` needs a tree of at least `2^d` items, and `2^10 = 1024` is more than 1000.

</details>

**3. Rank.** Two roots have ranks 2 and 2. What is the rank of the new root? What if the ranks are 2 and 1?

<details class="answer">
<summary>Show answer</summary>

For ranks 2 and 2 the new root has rank 3. For ranks 2 and 1 the root of rank 1 goes under the root of rank 2, which keeps rank 2.

</details>

**4. Redundant link.** The links are (1,2), (2,3), (3,1). Which link is the first redundant one?

<details class="answer">
<summary>Show answer</summary>

Link 3. After links 1 and 2, towns 1, 2 and 3 are in one group, so link 3 joins two towns that are already connected.

</details>

**5. Widest path by hand.** Roads 1-2 (4), 2-3 (9), 1-3 (2). What is the capacity from town 1 to town 3?

<details class="answer">
<summary>Show answer</summary>

4. Sorted from the widest: 2-3 (9), 1-2 (4), 1-3 (2). After 2-3 and 1-2, towns 1 and 3 are connected, and the last road added had capacity 4. The route 1-2-3 has capacity `min(4, 9) = 4`, better than the direct road of capacity 2.

</details>

**6. Spot the bug.** A student writes `parent[b] = a; size[b] += size[a];` after choosing the larger root `a`. What goes wrong?

<details class="answer">
<summary>Show answer</summary>

The size is added to `b`, the root that has become a child, so `size[a]` does not grow. Later comparisons use a size that is too small for `a`, trees are hung the wrong way, and the height bound is lost. The line should be `size[a] += size[b]`.

</details>

### Variants and extensions

- **Union by rank with compression.** The textbook form; its cost is described by the inverse Ackermann function ([[DS-06.07]]).
- **Data at the root.** The same merge step is the place to combine extra data such as sums or minimums ([[DS-06.03]]).
- **Kruskal's algorithm.** Sort edges by weight and add each one if it joins two different groups. The edge test is exactly `unite` ([[GR-05]]).
- **Minimum bottleneck path.** Sort from the smallest and stop when the towns meet to find the route whose largest road is smallest ([[GR-04.06]]).
- **Counting groups.** Start with `n` and subtract one for every `unite` that returns `true`.
- **Random linking.** Choose the parent by a coin flip when speed of writing matters more than a worst-case proof.

### What to practise next

- Go on to [[DS-06.03]] to keep a sum, a minimum or a count at each root.
- Build the worst case for union by size (balanced pairing) and measure the height with and without compression.
- Rewrite the first redundant link problem so that it also prints the two ends of the link.

### Quick recap

- Hang the smaller tree under the larger one and add the sizes into the root that stays.
- Union by rank is the same idea with an upper bound on the height instead of the size.
- An item gets deeper only when its tree at least doubles, so the height is at most `log2 n`.
- `unite` returns whether two sets were really joined; this finds the first link that closes a cycle.
- Sorting edges by capacity and joining them in order solves the widest path problem.
- Combine the size rule with path compression for the standard fast version.

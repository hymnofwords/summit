---
id: TR-02.02
title: "The farthest node from every node"
level: L4
hard: false
prereqs: [TR-02.01]
cues: ["farthest town from every town", "eccentricity of a vertex", "longest path starting at each node", "all longest paths", "maximum distance from each node", "distance to the farthest node", "the farthest node is an end of the diameter", "two ends of the diameter", "up and down sweeps", "longest path through the parent", "second best chain", "centre of a tree", "radius of a tree", "set diameter", "farthest marked node", "fire station placement", "towns within k roads of every other town"]
---

> [!story] The delivery van
> A parcel firm keeps a depot in one of the nine towns of the running example. A van leaves the depot, drives to a customer and comes back. The firm wants to know, for *each* town it could use as a depot, how far the most distant customer is. That number decides the van's tank size. It also decides which towns are candidates at all when a rule says "no customer may be more than 4 roads from the depot".
>
> The first attempt is the one from the last section: run a search from every town and take the largest distance. It costs `O(n)` per town, so `O(n^2)` in all. With `n = 200 000` that is `4 * 10^10` steps. The limit is two seconds.

The last section found the diameter with two searches. This section shows that the same two searches, plus one more, answer the question for *every* town at once. The farthest town from any town is always one of the two ends of a longest path. So three searches (the two from the last section and one more) replace `n` of them.

### The picture: the head and the tail of the fish

> [!picture] Two flags at the ends of the backbone
> Keep the fish skeleton from the last section. The backbone has a head and a tail, the two ends `a` and `b` of a longest path. Stand on any bone of the fish and ask: which fin tip is farthest from me? You will find it is always either the head or the tail. A rib tip never wins, because a rib is shorter than the distance from its joint to either end.
>
> | In the fish | In the tree |
> |---|---|
> | the head and the tail | the two ends `a` and `b` of a longest path |
> | you, standing on any bone | a town `v` |
> | the walk to the head, the walk to the tail | `dist(v, a)` and `dist(v, b)` |
> | "the farthest fin tip is at the head or the tail" | `farthest(v) = max(dist(v, a), dist(v, b))` |
> | the middle of the backbone | the centre, where the larger of the two walks is smallest |

![The nine towns with the distance to the farthest town written next to each. Town 1 has 3, towns 2 and 3 have 4, towns 4, 5 and 8 have 5, and towns 6, 7 and 9 have 6. Town 1 has the smallest number.](img/ecc.svg)

### The idea in plain words

**The farthest town from** `v` **is an end.** Find the two ends `a` and `b` of one longest path (two searches). Run a search from each, so every town knows `dist(v, a)` and `dist(v, b)`. The farthest *distance* from `v` is the larger of the two.

**A second way, with no extra searches.** Root the tree. For every town compute how far you can go by going *down* into its subtree, and how far you can go by first stepping *up* to the parent. The farthest distance from the town is the larger of the two. The down part is the table from the last section. The up part needs a second pass over the tree, from the root downwards, and one trick: when you take the best chain of the parent, you must not use the branch you came from.

**Where this leads.** The towns with the smallest farthest distance form the centre. The smallest number is the radius, and it equals `ceil(D / 2)`.

### A tiny example by hand

The running example again, with ends `a = 6` and `b = 9`. The trace shows both searches and the answer for every town.

> [!pause] Before the table: predict
> Town 8 hangs next to town 9. Its distance to 9 is 1. Its distance to 6 is 5. What do you expect its farthest distance to be? And town 1, which sits in the middle?

{{trace: TR-02/ecc.trace.md}}

The first table is the three-search method. Town 2 is 2 away from 6 and 4 away from 9, so its farthest distance is 4. The towns 6, 7 and 9 have 6, because each one sits at the far side of a longest path. Town 1 has the smallest value, 3, so it is the centre.

The last table is the two-sweep method on the same tree rooted at town 1. For town 4 the `down` value is 0 (it is a leaf), and the `up` value is 5: walk to town 2, and then take the best way from town 2 that does *not* go back down to town 4, which is 4 more roads (through 1, 3, 8 to town 9). The larger of the two is 5. It agrees with the first method for every town.

### The precise version

**Vocabulary.** The **farthest distance** of a town `v`, `far(v)`, is the largest `dist(v, t)` over all towns `t`. (Books call it the *eccentricity*.) The **radius** is the smallest `far(v)`, and the towns reaching it are the **centre**.

**Method A: three searches.**
1. Find the ends `a` and `b` of a longest path by the two searches of the last section.
2. Keep the distances `da[v] = dist(v, a)` from the second search, and run one more search from `b` to get `db[v] = dist(v, b)`.
3. For every town, `far(v) = max(da[v], db[v])`.

{{code: TR-02/snippets.cpp region=ecc-ends}}

**Method B: down and up sweeps.**
1. Root the tree at town 1 and list the towns so every town comes after its parent (the `parentsFirst` list from the last section).
2. **Down sweep, children before parents.** For every town keep `down1` and `down2`, the two longest chains going down through *different* children.
3. **Up sweep, parents before children.** Set `up[1] = 0`. For a town `v` with parent `p`, take the best chain at `p` that does not use the branch of `v`. That is `down2[p]` if `down1[p]` equals `down1[v] + 1` (the best chain of `p` runs through `v`), and `down1[p]` otherwise. Then `up[v] = 1 + max(up[p], thatChain)`.
4. `far(v) = max(down1[v], up[v])`.

{{code: TR-02/snippets.cpp region=ecc-updown}}

Rules to remember:

1. **Three searches, not** `n`**.** The ends come from the two searches of the last section. One more search gives the second table of distances.
2. **Always take the larger of the two.** The smaller one is never the answer. The minimum of the two distances has no meaning here.
3. **Take** `a` **from the first search and** `b` **from the second.** The distances from the first search's starting town are not used; that town is usually not an end.
4. **Method B avoids the branch you came from.** Without that, the up value can point straight back down into `v`'s own subtree.
5. `up[1] = 0`**.** The root has no parent, so nothing lies above it.
6. **The smallest value of** `far` **is the radius** `ceil(D / 2)`**.** For odd `D` two adjacent towns share the minimum.

### Why it works

**In one breath.** Every town hangs off the backbone on a rib that is no longer than the distance from its joint to either end, so going to the head or the tail is never worse than going to a rib tip.

**Method A.** Fix a longest path `P` with ends `a` and `b`, and length `D`. For any town `t`, call the nearest town on `P` its **foot** `f(t)`, and the distance to the foot its **drop** `h(t)`. The last section showed the one fact we need: `h(t) <= dist(f(t), a)` and `h(t) <= dist(f(t), b)`, because otherwise a path from `t` through its foot to the farther end would beat `P`.

Take any town `v`, with foot `x` and drop `h0`, and any town `t` with foot `z`.

- **Case 1:** `z` **is not** `x`**.** Say `z` lies on the `b` side of `x`. The path from `v` to `t` goes from `v` to `x`, along `P` to `z`, then down to `t`. Its length is `h0 + dist(x, z) + h(t)`. Using `h(t) <= dist(z, b)`, the length is at most `h0 + dist(x, z) + dist(z, b) = h0 + dist(x, b) = dist(v, b)`.
- **Case 2:** `z = x`**.** The path from `v` to `t` has length at most `h0 + h(t)`, since both reach `x`. Using `h(t) <= dist(x, a)`, this is at most `h0 + dist(x, a) = dist(v, a)`.

So no town is farther from `v` than `a` or `b`. Both `a` and `b` are towns, so the maximum over all towns is exactly `max(dist(v, a), dist(v, b))`.

**Radius.** For any town `v`, `dist(v, a) + dist(v, b) >= dist(a, b) = D`, so the larger of the two is at least `D / 2`, and since distances are whole numbers, at least `ceil(D / 2)`. The middle town of `P` reaches both ends in `ceil(D / 2)` or `floor(D / 2)` roads, so its larger distance is exactly `ceil(D / 2)`. That makes the radius `ceil(D / 2)`.

**Method B.** The farthest town from `v` is either in `v`'s own subtree or not. If it is, the best distance is `down1[v]`. If it is not, the path leaves the subtree through the parent `p`. After stepping to `p` you go on in one of two ways: further up (the longest of which is `up[p]`), or down into a *different* child of `p` (the longest of which is `down1[p]`, unless that chain goes through `v`, in which case it is `down2[p]`). So `up[v] = 1 + max(up[p], sibling chain)`. The root has no parent and `up[1] = 0`.

**Why** `down2` **is enough.** There is only one chain of `p` that goes through `v`. If it is the best, the next best is `down2[p]`. If two children tie for the best, then `down2[p]` equals `down1[p]`, so the formula still gives the right value.

**Check on the tiny example.** Town 4 has parent 2. At town 2 the two best chains go down through 5 (length 2: 2-5-6) and through 4 (length 1). The best chain of 2 does not go through 4, so the sibling chain is `down1[2] = 2`. And `up[2] = 1 + max(up[1], down chain of 1 that avoids 2) = 1 + max(0, 3) = 4`. So `up[4] = 1 + max(4, 2) = 5`, as in the table.

### What it costs

Method A costs three searches, `O(n)` in total, with three arrays of `n` integers. Method B costs one pass over the list in each direction, also `O(n)`, with four arrays. Distances fit in `int`. If the roads have lengths up to `10^9`, the sums fit in `long long`.

Compare with the first attempt: `3 * 2 * 10^5 = 6 * 10^5` steps against `4 * 10^10`.

### Example problem E1: safe towns

> **Problem.** A council has `n` towns joined by `n - 1` roads so that every town can be reached from every other. An emergency rule says that a town is *safe* if every other town can be reached from it in at most `k` roads. Print how many towns are safe.
>
> Limits: `1 ≤ n ≤ 2 * 10^5`, `0 ≤ k ≤ n`.
>
> Example: for the nine towns of the running example with `k = 4` the answer is `3` (towns 1, 2 and 3). With `k = 3` it is 1, and with `k = 6` it is 9.

**First attempt.** Search from every town and count those whose farthest distance is at most `k`. That is `O(n^2)`.

**Key observation.** A town is safe exactly when `far(v) <= k`, and `far(v) = max(dist(v, a), dist(v, b))`. So a town is safe when *both* distances are at most `k`.

**Plan.**
1. Find the ends `a` and `b` with two searches.
2. Compute `da` and `db`.
3. Count the towns with `max(da[v], db[v]) <= k`.

{{code: TR-02/safe.teach.cpp region=solve}}

The program was compared with a brute force that searches from every town. The random inputs have 1 to 9 towns, shuffled labels, three shapes and a random `k` from 0 to the number of towns. The hand-made inputs include one town with `k = 0` (1), two joined towns with `k = 0` (0) and with `k = 1` (2), a line of three towns with `k = 1` (1) and with `k = 2` (3), a line of five towns with `k = 2` (1) and with `k = 3` (3), and the nine towns of the running example with `k = 3` (1), `k = 4` (3) and `k = 6` (9).

**Cost.** `O(n)`.

**Contest version.**

{{code: TR-02/safe.contest.cpp region=snippet}}

### Example problem E2: the fire station

> **Problem.** A council has `n` towns joined by `n - 1` roads so that every town can be reached from every other. Some towns are *marked* as having a school (at least one is marked). The council will build one fire station in any town, marked or not. Print the smallest possible distance, in roads, from the station to the farthest marked town.
>
> Limits: `1 ≤ n ≤ 2 * 10^5`.
>
> Example: on the line of five towns `1-2-3-4-5` with towns 1 and 2 marked, the answer is 1. With towns 1 and 5 marked, it is 2.

**Key observation.** The proof of Method A only used the towns we measure *to*, not the town we measure *from*. So it works for marked towns only. Take a longest path `P` between two *marked* towns `a` and `b`, with length `D'`. Any other marked town `t` has a drop `h(t) <= dist(z, a)` and `<= dist(z, b)` (otherwise the path from `t` to the farther end would be a longer path between marked towns). The same two cases then show that the farthest marked town from any town `v` is `a` or `b`. The station's best place is the middle of `P`, and the farthest marked town is then `ceil(D' / 2)` roads away.

**Plan.**
1. Pick any marked town `s`.
2. Search from `s` and let `a` be the *marked* town with the largest distance.
3. Search from `a` and let `b` be the marked town with the largest distance. Call that distance `D'`.
4. Print `(D' + 1) / 2`, the ceiling of half.

{{code: TR-02/station.teach.cpp region=solve}}

The program was compared with a brute force that tries every town as the station and searches from it. The random inputs have 1 to 9 towns, shuffled labels, random marks (at least one), and three shapes. The hand-made inputs include one marked town (0), two joined towns both marked (1), two joined towns with only town 2 marked (0), a line of five with the two ends marked (2) and with every town marked (2), a line of four with the two ends marked (2), the nine towns of the running example with towns 4, 5 and 9 marked (3) and with towns 4, 6 and 7 marked (2), and a seven-town tree with towns 1, 4 and 7 marked (2).

**Cost.** `O(n)`.

**Contest version.**

{{code: TR-02/station.contest.cpp region=snippet}}

### Where the picture breaks

> [!picture] Where the head and the tail stop helping
> The two-flags picture says the answer is always at one of two places. It leaves out some details.
>
> | The picture says | What to remember |
> |---|---|
> | head and tail are unique | many longest paths may exist; any one pair of ends gives the right *distance*, but the farthest *town* may be a different one |
> | the farthest fin is far from me | for the town that is itself an end, the farthest town is the other end, at distance `D` |
> | the fish is a path with ribs | on a star the "backbone" is any two leaves, and the farthest distance is 2 for every leaf and 1 for the centre |
> | two flags are enough for all of the tree | they are enough for *all* towns, but only if the distances are not negative; with negative road scores use the sweeps |
> | the middle is a town | with an odd diameter the minimum is shared by two neighbours |

### Mistakes and misconceptions

> [!watch] Using only one end
> If you use only the distance to `a`, a town near `a` gets a tiny number. On the running example, town 9 gets 0 when you use only `dist(v, 9)`, but its farthest distance is 6. The answer needs both ends and the maximum.

> [!watch] Mixing in the first search
> The first search starts at an arbitrary town, which is usually not an end. Taking `max(d4, d9)` with the first search from town 4 gives town 3 the value 3, but its farthest distance is 4, and town 9 the value 5 instead of 6.

> [!watch] Taking the minimum
> `min(dist(v, a), dist(v, b))` is the distance to the *nearer* end. On town 8 it is 1, while the farthest distance is 5. Use the maximum.

> [!watch] Forgetting to exclude the branch you came from
> On the line of three towns `1-2-3` rooted at 1, the right `up` value for town 2 is 1. The wrong formula `up[v] = 1 + max(up[p], down1[p])` gives `1 + 2 = 3`, because `down1[1]` is the chain through town 2 itself. Use `down2[p]` when the best chain of `p` runs through `v`.

> [!watch] Measuring to the ends of the whole tree when only some towns count
> On the line `1-2-3-4-5` with towns 1 and 2 marked, using the ends of the whole tree (1 and 5, length 4) gives the answer 2. The marked towns are only 1 apart, so the answer is 1. Choose both ends *among the marked towns*.

> [!watch] Rounding down for an odd path
> For two marked towns 1 apart, `D' / 2` rounds down to 0, but a single station cannot be at distance 0 from both. The farthest marked town is `ceil(D' / 2) = (D' + 1) / 2` away. Floor division gives an answer that is too small for every odd `D'`.

> [!watch] Using "less than" for "at most"
> A town is safe when every other town is *at most* `k` roads away. On the running example with `k = 4`, the farthest distances are 3, 4, 4, 5, 5, 6, 6, 5, 6, so the safe towns are 1, 2 and 3. The test `far < k` finds only town 1.

### Check yourself

**1. Predict.** On the line `1-2-3-4-5`, what is `far(v)` for each town, and which town is the centre?

<details class="answer">
<summary>Use the two ends 1 and 5</summary>

The ends are towns 1 and 5. The values are 4, 3, 2, 3, 4 for towns 1 to 5. Town 3 has the smallest, 2, and it is the centre. The radius `ceil(4 / 2) = 2` matches.

</details>

**2. True or false.** The farthest town from town 7 is the same town for every choice of the two ends of a longest path.

<details class="answer">
<summary>Think about ties</summary>

False. The farthest *distance* is the same, but the farthest *town* may differ when several longest paths exist. In a star with four leaves, any leaf is a farthest town from any other leaf, at distance 2.

</details>

**3. Trace Method B by hand.** Take the line `1-2-3-4` rooted at town 1. Write `down1`, `up` and `far` for each town.

<details class="answer">
<summary>Start with the down sweep from town 4</summary>

`down1` is 3, 2, 1, 0 for towns 1 to 4, and every `down2` is 0. For `up`: `up[1] = 0`, `up[2] = 1 + max(0, 0) = 1`, `up[3] = 1 + max(1, 0) = 2`, `up[4] = 1 + max(2, 0) = 3`. The `far` values are `max(down1, up)` = 3, 2, 2, 3, the same as the distances to the two ends 1 and 4.

</details>

**4. What changes if...** you want the *sum* of the distances to the two ends instead of the maximum? What does the value mean?

<details class="answer">
<summary>Look at the path between the ends</summary>

For a town on the longest path it is exactly `D`, because the two walks together make the whole path. For a town on a rib it is `D + 2 * drop`. So the sum is `D` plus twice the distance to the backbone. It is *not* the farthest distance.

</details>

**5. Compute by hand.** Use the tree of the running example with town 10 added next to town 6. What are the new ends, the new diameter, and the new centre?

<details class="answer">
<summary>The longest path now starts at town 10</summary>

The ends are towns 10 and 9, the diameter is 7 (10-6-5-2-1-3-8-9), and with an odd diameter the centre is two towns, 1 and 2. The "Change one thing" run below checks it.

</details>

**6. Explain it back.** In three sentences, say why the farthest distance of any town is the larger of its distances to the two ends of one longest path.

<details class="answer">
<summary>Use the drop of a rib</summary>

Every other town hangs off the longest path on a rib that is never longer than the distance from its joint to either end. A walk to a rib tip joins the path at the joint, so replacing the tip by the farther end of the path never makes the walk shorter. So the farthest town can always be taken to be one of the two ends.

</details>

### Change one thing

Add town 10 to the running example, joined to town 6. Predict three things before you read on: the diameter, the centre, and the number of safe towns for `k = 4`.

The diameter grows from 6 to 7. The ends become towns 10 and 9. The centre changes from town 1 alone to the two towns 1 and 2, because the diameter is now odd. For `k = 4` the number of safe towns drops from 3 to 2: town 3 had a farthest distance of 4, and now has 5. Output, from `learn/work/TR-02/demos/variations-02.py`:

```text
ecc after adding 10 at 6: {1: 4, 2: 4, 3: 5, 4: 5, 5: 5, 6: 6, 7: 6, 8: 6, 9: 7, 10: 7}
diameter before 6 after 7
counts before [0, 1, 3, 6, 9, 9] after [0, 0, 2, 5, 8, 10, 10]
centres before [1] after [1, 2]
```

The two lists of counts are for `k = 2, 3, 4, ...`. Adding one town at the end of a longest path can change the farthest distance of *every* town, which is why the two ends have to be found again from scratch.

### Variants and extensions

- **Weighted roads.** Use the length of the road in both searches. The proof needs non-negative lengths.
- **Negative scores.** Use Method B, but combine chains with `max(0, ...)` if a chain may be dropped.
- **Farthest among a subset.** E2 shows that the ends are chosen among the subset.
- **Number of towns reaching the radius.** There is one centre for an even diameter and two for an odd one. Walking back along the second search finds them.
- **The farthest town itself, not just the distance.** Keep, for every town, whether the larger value came from `a` or from `b`. Ties may be broken any way you like.
- **Rerooting.** Method B is the simplest case of *rerooting*: compute a value with the tree rooted at one town, then move the root to each child with one cheap update. The later article on rerooting does this in general.

### What to practise next

- On a tree of ten towns of your own, find the ends, compute `far(v)` by three searches, and compute it again by two sweeps. Check that they agree.
- Change the `up` formula in Method B so it uses `down1[p]` always, and find the smallest tree where it gives a wrong answer.
- Continue with the next section: take-or-skip DP on a tree.

### Quick recap

- The farthest distance from any town is the larger of its distances to the two ends of one longest path.
- Three searches give it for every town, in `O(n)`.
- Two sweeps give it as well, by keeping the two best downward chains and a value for the way up.
- The minimum of `far` is the radius, `ceil(D / 2)`, and the towns reaching it are the centre.
- The same proof works for a subset of marked towns: choose the ends among the marked towns.
- When you extend a tree at an end, every value may change.

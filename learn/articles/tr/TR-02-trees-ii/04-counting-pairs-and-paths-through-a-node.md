---
id: TR-02.04
title: "Counting pairs and paths through a node"
level: L4
hard: false
prereqs: [TR-02.03, TR-01.05]
cues: ["count pairs of nodes in a tree", "paths through a node", "number of paths that pass through a vertex", "pieces after removing a vertex", "components after deleting a node", "pairs in different subtrees", "sum of squares trick", "square of the sum minus the sum of squares", "merge children one at a time", "count paths whose length is divisible by k", "distance modulo 3 in a tree", "counters per remainder", "busiest vertex", "betweenness of a node", "count before you add the child"]
---

> [!story] The parcel network
> A courier company serves nine towns joined by eight roads. Every pair of towns exchanges exactly one parcel, and the parcel travels along the one route between them. The company wants to put a sorting depot in the busiest town, the one that handles the most parcels. A town handles a parcel if the route passes through it, and that includes the two towns at the ends of the route.
>
> The first attempt is to walk every route. There are `n * (n - 1) / 2` pairs, and each route can have up to `n` towns. For `n = 200 000` that is `2 * 10^10` pairs, each with a long walk. Even with a smart way to list the towns of a route, the number of pairs alone is too much for two seconds.

This section teaches two counting tools for trees. The first counts all pairs whose route passes through a town, using the *pieces* left when the town is removed. The second counts pairs whose route has a special property, such as a length divisible by 3, by keeping a few counters per town and merging the children one at a time. Both take `O(n)` time.

### The picture: the ferry hub

> [!picture] A hub that splits the map into islands
> Imagine that one town is a ferry hub, and that you remove it from the map. The roads that touched it vanish, and the rest of the map falls into islands, one island for each road that was attached. Any two towns on *different* islands can reach each other only through the hub. Two towns on the *same* island do not need it at all.
>
> | On the map | In the tree |
> |---|---|
> | the hub | the town `v` |
> | one island per road at the hub | one piece per neighbour of `v` |
> | the size of an island | the number of towns in that piece |
> | a pair of towns on different islands | a pair whose route passes through `v` |
> | the hub itself, as one end of a parcel | a pair with `v` as an end |
> | the island above the hub (on the side of the root) | the piece of size `n - size[v]` |

![Town 2 of the running example is removed. Three pieces are left: town 4 alone, towns 5, 6 and 7, and towns 1, 3, 8 and 9. Pairs between different pieces are 1 times 3, plus 1 times 4, plus 3 times 4, which is 19, and 8 more pairs have town 2 as an end, for 27.](img/pieces.svg)

### The idea in plain words

**Count by pieces.** A pair of different towns uses `v` in exactly two ways: `v` is one of the two towns, or the two towns lie in different pieces after `v` is removed. There are `n - 1` pairs of the first kind (every other town can be the partner). The pairs of the second kind are all pairs of towns minus the pairs inside one piece.

**The squares trick.** If the pieces have sizes `s_1, s_2, ..., s_k` with total `n - 1`, then the number of pairs of towns in different pieces is `((n - 1)^2 - (s_1^2 + ... + s_k^2)) / 2`. The square of the total counts every ordered pair of towns. Taking away the squares of the pieces removes the ordered pairs inside one piece. What is left counts every pair twice, once in each order.

**Merge, then add.** For counting by a *property of the distance*, keep a few counters for every town, for example "how many towns in my subtree are at distance 0, 1 or 2 mod 3 from me". Go through the children one at a time. Before you add a child's counters to yours, pair them with what you already have: those are the pairs whose route joins at your town. Then add. The order matters, and it is the point of this section.

### A tiny example by hand

Take the line of three towns `1-2-3`, `n = 3`. Remove town 2: two pieces of size 1. Pairs in different pieces: `(2^2 - (1 + 1)) / 2 = 1`, namely the pair {1, 3}. Add the `n - 1 = 2` pairs that have town 2 as an end: {1, 2} and {2, 3}. In all, 3 pairs pass through town 2, which is every pair there is. Town 1 has one piece of size 2. The pieces give `(4 - 4) / 2 = 0` pairs, so only the `n - 1 = 2` pairs with town 1 as an end: {1, 2} and {1, 3}.

Here is the running example, with one row per town and the sizes of the pieces that appear when the town is removed.

> [!pause] Before the table: predict
> Leaves have a single piece of size `n - 1 = 8`. How many pairs pass through a leaf? Then guess which town is the busiest: town 1, which is the centre, or town 2, which has three pieces.

{{trace: TR-02/pairs.trace.md}}

A leaf has one piece of 8 towns, so no pair is split by it, and the only pairs through it are the 8 that have it as an end. Town 2 has the pieces 4, 1 and 3, and its count is 27, the most. Town 1, the centre, has pieces 5 and 3 and 23. The busiest town is the one whose pieces are as even as possible, and a very uneven split (a leaf) is the least busy. That is not the same as the centre of the last two sections.

The second part of the trace counts the pairs whose distance is a multiple of 3. Each row merges one child into its parent. For town 2 the step "4 into 2" (row 6) is the one to look at: before the merge, town 2 has counts 1, 1, 2 (itself, one town one road below it, two towns two roads below it). The child 4, seen from town 2, has counts 0, 1, 0, since town 4 is one road away. The pairs found are `1 * 0 + 1 * 0 + 2 * 1 = 2`, since a distance of 2 plus a distance of 1 makes 3. These are the pairs (4, 6) and (4, 7): 4-2-5-6 has 3 roads.

### The precise version

**Vocabulary.** A **pair** is an unordered pair of different towns. A pair **uses** `v` if `v` lies on the route between them, ends included. The **pieces** of `v` are the groups of towns left when `v` is removed. If the tree is rooted, `v` has one piece for each child `c`, of size `size[c]`, and, unless `v` is the root, one more piece above `v` of size `n - size[v]`.

**Method A: pairs through every town.**
1. Root the tree at town 1 and compute `size[v]`, the number of towns in the subtree of `v`. (This is the pass from the depth-and-size section of Trees I.)
2. For every town `v`, list its pieces: `size[c]` for each child `c`, and `n - size[v]` for the piece above if `v` is not the root.
3. Compute `squares = sum of piece^2` and `across = ((n - 1)^2 - squares) / 2`.
4. The number of pairs using `v` is `across + (n - 1)`.

{{code: TR-02/snippets.cpp region=sizes}}

{{code: TR-02/snippets.cpp region=pieces}}

**Method B: counters per remainder.** To count the pairs whose distance is a multiple of 3:
1. Let `reach[v][r]` be the number of towns in the subtree of `v` whose distance from `v` leaves remainder `r` when divided by 3. At the start every town counts itself: `reach[v] = {1, 0, 0}`.
2. Process the towns children first. When you merge a child `c` into its parent `v`, first compute the child's counters *as seen from `v`*: every distance grows by 1, so the counters shift: the old count at remainder 2 becomes remainder 0, remainder 0 becomes 1, and remainder 1 becomes 2.
3. **Pair, then add.** For each remainder `r`, the pairs that join at `v` are `reach[v][r] * shifted[(3 - r) % 3]`. Add them to the answer. Then add `shifted` to `reach[v]`.

{{code: TR-02/thirds.teach.cpp region=solve}}

Rules to remember:

1. **Count pairs with** `v` **as an end separately.** The pieces never contain `v` itself.
2. **Do not forget the piece above.** For a town that is not the root it has `n - size[v]` towns.
3. **The pieces add up to** `n - 1`**.** Check this when something looks wrong.
4. **Divide by 2 at the end, not before.** The numerator `(n - 1)^2 - squares` is always even. Dividing each term early loses information.
5. **Use** `long long`**.** A line of `2 * 10^5` towns has a middle town used by about `10^10` pairs.
6. **Shift before you pair.** A child's counters are measured from the child. From the parent every distance is one road longer.
7. **Pair before you add.** Otherwise a child is paired with itself.

### Why it works

**In one breath.** Every pair of towns is either inside one piece or split across two, and the route between two split towns must go through the town that was removed.

**The pieces.** Remove `v` from a tree. Every other town lies in exactly one piece, so the sizes add up to `n - 1`. Two towns `a` and `b` in the same piece are joined by a route that stays inside the piece, because the piece is connected and a tree has only one route between two towns, so that route cannot go through `v`. Two towns in different pieces are not connected after the removal, so the route between them in the original tree must go through `v`.

**The squares trick.** Count ordered pairs `(a, b)` of other towns, with `a` and `b` allowed to be the same. There are `(n - 1)^2` of them. Those with both towns in piece `i` number `s_i^2`. Subtract all of those, and what remains is the ordered pairs whose towns are in different pieces. Each unordered pair appears twice, so divide by 2. The pairs `(a, a)` are inside one piece and are removed with the squares.

**Merge, then add.** Consider the pairs whose route has `v` as its highest town. Its two towns lie in two different children's subtrees, or one of them is `v`. Take the children in some order. A pair has a later child `c` and an earlier child (or `v` itself). When we merge `c`, `reach[v]` holds exactly the towns of `v` and the earlier children, and `shifted` holds the towns of `c`. The pair found at that moment has distance `d1 + d2` where `d1` is the distance from `v` to the first town and `d2` is the distance from `v` to the second. So the sum of the remainders is the remainder of the distance, which is what the product `reach[v][r] * shifted[(3 - r) % 3]` counts. Every pair is counted exactly once, at the moment its later child is merged, and at the highest town of its route.

**Check on the tiny example.** On the line `1-2-3-4` rooted at 1, only the pair (1, 4) is 3 roads apart. Walk the list backwards.
- Merge 4 into 3. Town 4 has `{1, 0, 0}`, which is `{0, 1, 0}` seen from town 3. Town 3 has `{1, 0, 0}`. Pairs: 0. Now town 3 has `{1, 1, 0}`.
- Merge 3 into 2. Seen from town 2 the counters of town 3 are `{0, 1, 1}`. Town 2 has `{1, 0, 0}`. Pairs: `1 * 0 = 0`. Now town 2 has `{1, 1, 1}`.
- Merge 2 into 1. Seen from town 1 the counters of town 2 are `{1, 1, 1}`. Town 1 has `{1, 0, 0}`. Pairs: `1 * 1 = 1`. This is the pair (1, 4). ✓

### What it costs

Method A visits every town and every road once, for `O(n)` time and memory. Method B does `O(1)` work per child (three multiplications and three additions), so `O(n)` as well. The largest numbers are about `n^2 / 2`, which is `2 * 10^10` for `n = 2 * 10^5`. That needs `long long`.

If the question is about remainders modulo `k` instead of 3, each town keeps `k` counters and a merge costs `O(k)`, so the total is `O(n k)`.

Here is a table of how large the share of pairs with distance divisible by 3 is, for several shapes of tree with 2 000 towns.

{{code: TR-02/pairs.run.md}}

For a long chain it is about a third, which is what you expect if the remainder is equally likely to be 0, 1 or 2. A star has none: every pair is 1 or 2 apart. The count depends on the *shape*, which is why a formula in `n` alone cannot answer these questions.

### Example problem E1: the busiest town

> **Problem.** A courier company serves `n` towns joined by `n - 1` roads so that every town can be reached from every other. Every pair of different towns exchanges one parcel along the unique route. A town handles a parcel if it lies on the route, including the two end towns. Print the largest number of parcels handled by one town and the smallest town number that reaches it.
>
> Limits: `1 ≤ n ≤ 2 * 10^5`.
>
> Example: for the nine towns of the running example the answer is `27 2`. For a line of five towns it is `8 3`.

**First attempt.** For every pair, walk the route and add 1 to every town on it. That is `O(n^3)` for a path, or `O(n^2)` with a smart list. Too slow.

**Plan.**
1. Root the tree at town 1 and compute `size[v]`.
2. For every town, collect its pieces (children and, for a non-root, the piece above).
3. Compute `across + (n - 1)` with the squares trick.
4. Keep the largest value, and on a tie the smallest town number (strict `>` while scanning towns in increasing order).

{{code: TR-02/crowd.teach.cpp region=solve}}

The program was compared with a brute force that lists every route and counts the towns on it. The random inputs have 1 to 9 towns, three shapes and shuffled labels. The hand-made inputs include one town (`0 1`), two joined towns (`1 1`), a line of three towns in two labellings (`3 2`), a star with three leaves (`6 1`), a line of five (`8 3`), the nine towns of the running example (`27 2`), a seven-town tree with a hub of three leaves and a tail (`18 4`), and a six-town tree with two hubs (`12 3`).

**Cost.** `O(n)`.

**Contest version.**

{{code: TR-02/crowd.contest.cpp region=snippet}}

### Example problem E2: pairs in step

> **Problem.** A council has `n` towns joined by `n - 1` roads so that every town can be reached from every other. Two different towns are *in step* if the number of roads between them is a multiple of 3. Print how many unordered pairs of towns are in step.
>
> Limits: `1 ≤ n ≤ 2 * 10^5`.
>
> Example: for the nine towns of the running example the answer is 10. For a line of four towns it is 1 (the two ends).

**Key observation.** A pair's distance is `d1 + d2`, where `d1` and `d2` are the distances from the highest town of the route down to each end. So the remainder of the distance is the sum of two remainders, and it is enough to count the towns in a subtree by remainder.

**Plan.**
1. Root the tree and build the list of towns, parents first.
2. Give every town the counters `{1, 0, 0}`.
3. Walk the list backwards. For each town `c` with parent `v`, shift the counters of `c` by one road, add `reach[v][r] * shifted[(3 - r) % 3]` to the answer for each `r`, and then add `shifted` to `reach[v]`.
4. Print the total.

The teaching version is the program shown in Method B. It was compared with a brute force that measures the distance of every pair by a search. The random inputs have 1 to 9 towns, three shapes and shuffled labels. The hand-made inputs include one town (0), two towns (0), a line of four towns (1), a line of five (2), a star with three leaves (0), a line of seven (5), the nine towns of the running example (10), a line of ten (12) and an eight-town tree with a long arm (7).

**Cost.** `O(n)`.

**Contest version.**

{{code: TR-02/thirds.contest.cpp region=snippet}}

### Where the picture breaks

> [!picture] Where the islands stop helping
> The ferry hub picture explains the counting by pieces. It leaves out some details.
>
> | The picture says | What to remember |
> |---|---|
> | the hub splits the map | it does in a tree; in a graph with cycles the pieces can still be linked and the formula fails |
> | every route between islands passes the hub | true, and also routes that *end* at the hub, which the pieces do not contain |
> | busy means central | the busiest town has the most even pieces, which is not the same as the smallest farthest distance of the last two sections |
> | islands do not matter after counting | for distance questions, the islands carry counters (remainders, depths) that must be merged in the right order |
> | pairs are counted once | in the squares trick you count ordered pairs first and divide by 2 at the end |

### Mistakes and misconceptions

> [!watch] Forgetting the pairs with the town as an end
> On the line `1-2-3`, the middle town splits {1} and {3}, which gives 1 pair. But 3 parcels pass through it: the pair {1, 3} and also {1, 2} and {2, 3}. Add `n - 1` for the pairs that have `v` as one of their towns.

> [!watch] Leaving out the piece above
> For a town that is not the root, one piece lies on the side of the parent, with `n - size[v]` towns. On the running example, town 2 has pieces of 1, 3 and 4. If you leave out the 4, the count is `3 + 8 = 11` instead of 27.

> [!watch] Counting ordered pairs
> The squares trick gives each unordered pair twice. On the line of three towns, the middle town would show 6 instead of 3 if you forget to halve.

> [!watch] Overflow
> On a straight line of `2 * 10^5` towns, the middle town splits the rest into two pieces of about `10^5` towns each. About `10^10` pairs use it, and that does not fit in a 32-bit `int`.

> [!watch] Pairing without the shift
> If you pair `reach[v]` with the child's own counters instead of the shifted ones, the road between `v` and the child is forgotten. On the line `1-2-3-4` the program prints 6 where the right answer is 1.

> [!watch] Adding before pairing
> If you add the child's counters to `reach[v]` first and then pair, the child is paired with itself. On the running example the program prints 27 instead of 10.

> [!watch] Starting the counters at zero
> The town itself is at distance 0 from itself. If `reach[v]` starts as `{0, 0, 0}`, nothing ever becomes non-zero, and the program prints 0 for every tree.

### Check yourself

**1. Predict.** For the line `1-2-3-4-5`, how many pairs use each town?

<details class="answer">
<summary>Pieces for town 2 are 1 and 3</summary>

Town 1: one piece of 4, so `0 + 4 = 4`. Town 2: pieces 1 and 3, so `(16 - 10) / 2 + 4 = 3 + 4 = 7`. Town 3: pieces 2 and 2, so `(16 - 8) / 2 + 4 = 8`. Towns 4 and 5 mirror towns 2 and 1: 7 and 4. The busiest is town 3 with 8.

</details>

**2. True or false.** A leaf is used by exactly `n - 1` pairs.

<details class="answer">
<summary>How many pieces does a leaf have?</summary>

True. A leaf has one piece of size `n - 1`, so `((n - 1)^2 - (n - 1)^2) / 2 = 0` pairs are split, and only the `n - 1` pairs with the leaf as an end remain.

</details>

**3. Find the bug.** A program merges a child by pairing `reach[v][r]` with the child's *own* counters at remainder `(3 - r) % 3`, with no shift. What does it print for the line `1-2-3-4`, and what should it print?

<details class="answer">
<summary>Is the road between v and the child counted?</summary>

It prints 6, and the right answer is 1. Seen from the parent, every distance in the child's subtree is one road longer, because of the road between the two towns. Without the shift, the program forgets that road, so every pair looks one road shorter than it is and the wrong remainders are matched.

</details>

**4. What changes if...** you want pairs at a distance that is a multiple of 5?

<details class="answer">
<summary>How many counters, and how many partners?</summary>

Keep 5 counters per town. The shift moves remainder `r` to `r + 1` modulo 5. For each remainder `r` the partner is `(5 - r) % 5`, so a merge does 5 multiplications. The total is `O(5 n)`. In general, `O(k n)` for a multiple of `k`.

</details>

**5. Compute by hand.** A star has a centre and 4 leaves (`n = 5`). How many pairs use the centre, and how many use a leaf?

<details class="answer">
<summary>The centre has four pieces of size 1</summary>

The centre has four pieces of size 1: `across = (16 - 4) / 2 = 6`, and `6 + 4 = 10`, which is every pair there is (`5 * 4 / 2`). Each leaf has one piece of 4 towns, so 4 pairs.

</details>

**6. Explain it back.** In three sentences, say why `((n - 1)^2 - sum of squares) / 2` counts the pairs in different pieces.

<details class="answer">
<summary>Count ordered pairs first</summary>

`(n - 1)^2` counts every ordered pair of the other towns, including a town with itself. `s_i^2` counts the ordered pairs that stay inside piece `i`, again including a town with itself. The difference leaves only the ordered pairs in different pieces, and each unordered pair is counted in both orders, so divide by 2.

</details>

### Change one thing

Add town 10 to the running example, joined to town 9. Predict first: will the busiest town change? What happens to the number of pairs in step?

The busiest town stays town 2, and its count rises from 27 to 32. The number of pairs in step grows from 10 to 13, because the new town is in step with three towns: town 3 at distance 3, and towns 4 and 5 at distance 6. Output of the check, from `learn/work/TR-02/demos/variations-04.py`:

```text
added 10 at 9: busiest 32 [2] thirds 13
```

One more town changes every count that involves it, not just the counts near it. That is why the counters are recomputed from the leaves, not patched.

### Variants and extensions

- **Paths of an exact length** `k`**.** Keep, for every town, the number of towns at each depth below it. Merging costs the size of the shorter list, and a clever merge gives `O(n log n)` overall (the *small to large* article does this).
- **Paths that pass through the town with a given sum.** Instead of remainders of distance, keep counts of sums, for example the number of roads with a particular label.
- **Weighted counts.** Give every town a weight and replace the sizes of the pieces by the sums of the weights. The squares trick works the same way.
- **Pairs through a road.** Cut a road: the two sides have sizes `s` and `n - s`, and `s * (n - s)` pairs cross it. That is the idea behind the "sum of all distances" question, where each road is counted once for each pair that crosses it.
- **Counting triples.** Triples of towns that all lie on one route, or triples that form a "Y" at a town, follow the same pieces idea with a cubic trick.
- **Ordered pairs.** Many problems count ordered pairs. In that case do not halve.

### What to practise next

- On a tree you draw yourself with ten towns, list the pieces of every town, compute the number of pairs using each, and check that the sum over all towns of `pairs using v` equals the sum over all pairs of the number of towns on their route.
- Change E2 so that it counts pairs whose distance is *not* a multiple of 3.
- Continue with the next section: iterative DFS for very deep trees.

### Quick recap

- A pair uses `v` if `v` is an end of the route or the two towns lie in different pieces after `v` is removed.
- The pieces are one per child and one above; their sizes add up to `n - 1`.
- The number of pairs in different pieces is `((n - 1)^2 - sum of squares) / 2`. Add `n - 1` for pairs with `v` as an end.
- For pairs with a property of the distance, keep counters per remainder, shift them by one road when seen from the parent, pair them with the earlier children, and only then add them.
- All of it is `O(n)`, with `long long` for the counts.

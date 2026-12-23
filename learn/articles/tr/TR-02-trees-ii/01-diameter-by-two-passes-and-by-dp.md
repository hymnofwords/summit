---
id: TR-02.01
title: "Diameter by two passes and by DP"
level: L4
hard: false
prereqs: [TR-01.04]
cues: ["diameter of a tree", "longest path in a tree", "farthest pair of towns", "two breadth-first searches", "two passes find the diameter", "farthest town from any town is an end", "height of a subtree", "toLeaf and maxLength", "two longest chains through different children", "centre of a tree", "middle of the longest path", "radius of a tree", "join two trees with one road", "minimise the longest path after adding an edge", "ends of a longest path"]
---

> [!story] The longest walk
> A regional council keeps nine towns joined by eight roads. There is exactly one way to walk between any two towns, so the towns and roads form a tree. The council wants one number for the safety leaflet: the longest walk anyone can be forced to take between two towns, counted in roads. Call it the **diameter**.
>
> The natural first attempt is to try every pair. Walk out from town 1 and measure the distance to every other town, then do the same from town 2, and so on. For nine towns that is nine short walks. For a council with `n = 200 000` towns it is 200 000 searches of 200 000 towns each, which is `4 * 10^10` steps. At about `10^8` simple steps per second, that is roughly seven minutes. The limit is two seconds.

This section shows two ways to get the answer with a constant number of passes over the tree. One uses two breadth-first searches. The other fills in a table of heights, town by town. Both take `O(n)` time. You need both, because the first is shorter to write and the second keeps working in situations where the first breaks.

### The picture: a fish skeleton

> [!picture] The backbone and the ribs
> Think of a fish skeleton lying flat. The backbone is a longest path in the tree. Every other town hangs off the backbone on a rib, and a rib can have branches of its own. Here is the one rule that makes the whole section work. A rib cannot be longer than the distance from where it joins the backbone to the *nearer* end of the backbone. If it were, you could swap that rib in for the short part of the backbone and get a longer backbone, and the backbone was supposed to be a longest path already.
>
> | In the fish | In the tree |
> |---|---|
> | the backbone | a longest path, with `D` roads |
> | the two ends of the backbone | the two **ends** of the diameter, `u` and `v` |
> | a rib joining the backbone at point `z` | a branch whose first town on the path is `z` |
> | the length of the rib | the distance from a hanging town to `z`, called its **drop** |
> | "a rib is shorter than half the fish at its joint" | the drop is at most `min(dist(z, u), dist(z, v))` |
> | standing in the fish's mouth and looking for the farthest fin | the first search from any town |

![The nine towns of the running example. The longest walk, six roads long, runs from town 6 through 5, 2, 1, 3 and 8 to town 9 and is drawn thick. Town 1 sits in the middle of it. Towns 4 and 7 hang off as short ribs.](img/diameter.svg)

### The idea in plain words

**Two passes.** Stand in any town and find the town that is farthest from you. That town is always one end of some longest walk. Stand in *that* town and find the farthest town from there. The distance you find is the diameter.

**One table.** Pick a town as the root, so every other town has a parent above it. Every walk then has a highest town, the one closest to the root. A walk with highest town `v` goes down from `v` into at most two different children. So for every town keep the length of the longest chain going down (its *height*), and combine the two best chains from different children. The best combination over all towns is the diameter.

**Why bother with both.** The two-pass method needs distances that cannot be negative, because its proof compares distances. The table method adds up chains and so also works when the roads carry scores that can be negative, and it extends to "longest path through each town" questions you will meet in later sections.

### A tiny example by hand

The running example has towns 1 to 9 and roads `1-2, 1-3, 2-4, 2-5, 5-6, 5-7, 3-8, 8-9`. We start the first pass at town 4. Any town would do.

> [!pause] Before the table: predict
> Town 4 hangs off town 2. Which town do you expect to be farthest from town 4? Count roads: to town 9 you walk 4-2-1-3-8-9. To town 6 you walk 4-2-5-6. Decide before you read on, then check the table.

{{trace: TR-02/diameter.trace.md}}

Read the first table row by row. Pass 1 gives town 9 as the farthest from town 4, at distance 5. Pass 2 starts at town 9, and the farthest town from there is town 6 at distance 6. The answer 6 matches the thick path in the picture.

The second table is the same answer by dynamic programming with town 1 as the root. It is filled from the bottom up, so every child is finished before its parent. A leaf has height 0. Town 8 has one child, town 9, so its height is `0 + 1 = 1`. Town 5 has two children 6 and 7 with heights 0 and 0. Each chain gets one more road for the road up to town 5, so town 5's chains are 1 and 1. Its height is 1, and the longest walk with town 5 on top is `1 + 1 = 2`. At town 1 the two best chains are 3 (down through town 2: 1-2-5-6) and 3 (down through town 3: 1-3-8-9). Together they give 6.

### The precise version

**Vocabulary.** The **length** of a path is the number of roads on it. `dist(a, b)` is the length of the one path from `a` to `b`. The **diameter** `D` is the largest `dist(a, b)` over all pairs. It is measured in roads, so a tree of `n` towns that is a straight line has `D = n - 1`.

**Method A: two passes.**
1. Run a search from any town `s`, for example town 1, and record the distance to every town.
2. Let `a` be a town with the largest distance. If several tie, take any.
3. Run a search from `a`. Let `b` be a town with the largest distance from `a`.
4. The diameter is `dist(a, b)`, and `a` and `b` are the two ends of a longest walk.

{{code: TR-02/snippets.cpp region=diam-two}}

**Method B: heights and two best chains.**
1. Root the tree at town 1 and list the towns so every town comes after its parent. Walk the list backwards, so children are handled before parents. (This is the pass from the depth-and-size section of Trees I.)
2. For every town `v` keep `best1[v]` and `best2[v]`, the two longest chains going down from `v` that start with *different* children. A chain is counted in roads from `v`. Both start at 0, which means "no chain".
3. When you reach town `v`, its chains are final. The longest walk with `v` on top has length `best1[v] + best2[v]`. Keep the largest such value.
4. Offer `best1[v] + 1` to the parent `p`. If it beats `best1[p]`, push `best1[p]` down into `best2[p]` and store the new value. Otherwise, if it beats `best2[p]`, store it there.

{{code: TR-02/snippets.cpp region=order}}

{{code: TR-02/snippets.cpp region=diam-dp}}

Here are the rules to remember.

1. **A search finds distances; the largest distance is only a candidate.** After the first pass you have an end, not the answer.
2. **The second pass starts at the end the first pass found.** Starting it from `s` again repeats the first pass.
3. **The diameter counts roads.** The number of towns on the walk is one more.
4. **The two chains at a town come from different children.** One child cannot supply both.
5. **A town with fewer than two children still has a value.** A leaf gives 0. A town with one child gives that child's chain on its own.
6. **Ties are fine.** Many longest walks may exist, and the ends you get depend on where you start.

### Why it works

**In one breath.** Every town hangs off a longest walk like a rib off a backbone, and ribs are never long enough to beat the backbone. So the farthest town from anywhere must sit at the tip of a rib as long as it can be, which is the same length as one half of the backbone, and that makes it an end.

**The fish-bone facts.** Fix a longest walk `P` from `u` to `v`, with length `D`. For any town `t`, the nearest town on `P` is its **foot** `f(t)`, and the **drop** `h(t)` is `dist(t, f(t))`. A path from `t` to either end goes through its foot.

*Fact 1.* `h(t) <= dist(f(t), u)` and `h(t) <= dist(f(t), v)`. If the drop were longer than `dist(f, v)`, the walk `u ... f ... t` would be longer than the walk `u ... f ... v`, because both start with the same part from `u` to `f`. That contradicts the choice of `P`. The same argument works for `u`.

**Claim.** Let `a0` be any town and let `a` be a farthest town from `a0`. Then `a` is an end of some longest walk. Write `x = f(a0)`, `z = f(a)`, and `h0 = h(a0)`.

*Case 1: `z` is not `x`.* Say `z` lies on the `v` side of `x`. The walk from `a0` to `a` goes from `a0` to `x`, along `P` to `z`, and down the rib, so its length is `h0 + dist(x, z) + h(a)`. The town `v` is a candidate for "farthest", at distance `h0 + dist(x, z) + dist(z, v)`. Because `a` is farthest, `h(a) >= dist(z, v)`. Fact 1 says `h(a) <= dist(z, v)`. So `h(a) = dist(z, v)`. Now the walk from `a` to `u` has length `h(a) + dist(z, u) = dist(z, v) + dist(z, u) = D`. So `a` is an end of a longest walk, namely the walk `a ... u`. The case with `z` on the `u` side is the same with `u` and `v` swapped.

*Case 2: `z = x`.* Then `a` and `a0` both hang off `x`. The farthest candidates `u` and `v` give `d(a0, a) >= h0 + dist(x, u)` and `d(a0, a) >= h0 + dist(x, v)`. The walk from `a0` to `a` has length at most `h0 + h(a)`, since it passes through no more than both ribs. So `h(a) >= dist(x, u)` and `h(a) >= dist(x, v)`. Fact 1 gives the reverse, so `h(a) = dist(x, u) = dist(x, v)`, and `D = 2 h(a)`. The walk from `a` to `u` has length `h(a) + dist(x, u) = 2 h(a) = D`. Again `a` is an end.

**Second pass.** Now `a` is the end of a walk of length `D`, and no walk anywhere is longer. So the farthest distance from `a` is exactly `D`, and the second search finds it.

**Where the proof used "non-negative".** It compares lengths along walks and uses that making a walk longer by adding roads never shortens it. With negative road scores, a longer walk can be worth less.

**Method B.** Every path in a rooted tree has exactly one highest town, the town closest to the root. If that town is `v`, the path goes down from `v` into zero, one or two different children, and no further up. The best such path takes the two longest chains from different children, and that is `best1[v] + best2[v]`. The loop computes `best1` and `best2` correctly because a chain going down from `p` starts with a road to a child `c` and continues with a chain going down from `c`, so its best length is `1 + best1[c]`. Maximising over `v` covers every path, so the largest value is the diameter.

**Check on the tiny example.** The first search from town 4 reaches town 9 at distance 5. Town 4 sits on a rib that joins the backbone at town 2, and `dist(2, 6) = 2` is the shorter half on that side, so the longer half to town 9 gives the farthest town. The second search from town 9 reaches town 6 at 6, which equals the maximum in the DP table.

### What it costs

Each search visits every town and every road once: `O(n)` time and `O(n)` memory for the distances and the queue. Two searches double the constant. The DP makes one pass over the list of towns plus one pass over the parent links, also `O(n)`. Distances are at most `n - 1`, so `int` is enough for road counts. If roads carry scores up to `10^9`, the sums can reach `2 * 10^14` and need `long long`.

Compare the cost with the first attempt. For `n = 200 000` the two-pass method does about `8 * 10^5` steps in all, against `4 * 10^10` for trying every starting town. That is a gain of about 50 000 times.

The run below checks that two passes are needed. It builds random trees with 1 000 towns in four ways, and measures the share of trees where one pass from town 1 already gives the diameter.

{{code: TR-02/diameter.run.md}}

One pass from the first town almost never gives the diameter, since town 1 is rarely an end of a longest path. Two passes gave it in every tree.

### Example problem E1: where to put the hub

> **Problem.** A regional council has `n` towns joined by `n - 1` roads so that every town can be reached from every other. The council wants to put a radio hub in one town so that the farthest town from the hub is as near as possible. Print the town number. If two towns are equally good, print both in increasing order.
>
> Limits: `1 ≤ n ≤ 2 * 10^5`.
>
> Example: for the nine towns of the running example, the answer is `1`. Town 1 reaches the farthest towns (6 and 9) in 3 roads, and no other town does better.

**First attempt.** Try every town as the hub: run a search and take the farthest distance. That is `O(n^2)`, too slow.

**Key observation.** For any town `t`, at least one of `dist(t, u)` and `dist(t, v)` is at least `D / 2`, because the two add up to at least `D`. So no town can have a farthest distance below `ceil(D / 2)`. A town in the middle of the longest walk reaches both ends in about `D / 2`, and the next section shows that this is the farthest it ever has to go. So the hub belongs in the middle of a longest walk.

**Plan.**
1. Find the ends `a` and `b` of a longest walk by two searches, remembering for every town the parent in the second search.
2. Walk back from `b` to `a` along the parents and store the towns on the walk, in order.
3. If `D` is even, the walk has `D + 1` towns and a single middle town at position `D / 2`. If `D` is odd, there are two middle towns at positions `D / 2` and `D / 2 + 1` (integer division).
4. Print them in increasing order.

{{code: TR-02/centre.teach.cpp region=solve}}

The program was compared with a brute force that runs a search from every town and keeps the towns with the smallest farthest distance. The random inputs have 1 to 9 towns, shuffled labels and three shapes (each new town joins a random earlier town, one of the last two towns, or the first town half of the time). The hand-made inputs include one town (1), two towns (1 2), a line of three towns (2), the line 3-1-2-4 (1 2), a star with four leaves (1), the nine towns of the running example (1), a line of six (3 4) and a tree of seven towns with a hub of three leaves at the end of a tail (5).

**Cost.** `O(n)`.

**Contest version.**

{{code: TR-02/centre.contest.cpp region=snippet}}

### Example problem E2: joining two networks

> **Problem.** Two councils each run their own tree of roads, with `n` towns in all. No road joins the two networks. The councils will build exactly one new road between a town of the first network and a town of the second. Print the smallest possible diameter of the combined network.
>
> Limits: `2 ≤ n ≤ 2 * 10^5`. The input lists `n - 2` roads and they form exactly two trees.
>
> Example: two straight lines of four towns and five towns have diameters 3 and 4. The best new road joins their middles, and the combined diameter is 5.

**Key observation.** After the new road joins town `p` of the first tree to town `q` of the second, the longest walk is the largest of three things: the old diameter of the first tree, the old diameter of the second tree, and the longest walk that crosses the new road. A crossing walk has length `ecc(p) + 1 + ecc(q)`, where `ecc` is the farthest distance inside its own tree. That crossing term is smallest when both `p` and `q` are centres, and the smallest farthest distance in a tree with diameter `D` is `ceil(D / 2)`. The two old diameters do not depend on the new road at all.

**Plan.**
1. Find the diameter `dA` of the first tree and `dB` of the second by two searches each.
2. Print `max(dA, dB, ceil(dA / 2) + 1 + ceil(dB / 2))`.

{{code: TR-02/merge2.teach.cpp region=solve}}

The program was compared with a brute force that tries every pair `(p, q)`, builds the combined tree, finds its diameter by a search from every town, and keeps the smallest. The random inputs split 2 to 9 towns into two random trees with shuffled labels. The hand-made inputs include two single towns (1), a line of two and a single town (2), two lines of two (3), a line of three and a line of two (3), lines of four and three (4), lines of five and three (4), a star with three leaves and a line of two (3), and lines of seven and two (6).

**Cost.** `O(n)`.

**Contest version.**

{{code: TR-02/merge2.contest.cpp region=snippet}}

### Where the picture breaks

> [!picture] Where the fish stops helping
> The backbone-and-ribs picture shows why the first search lands on an end. It leaves out some details.
>
> | The picture says | What to remember |
> |---|---|
> | there is one backbone | there may be many longest walks, and the ends you find depend on where you start |
> | ribs are short | the longest rib can be as long as half the backbone, and then several towns tie for farthest |
> | the fish is a drawing | the proof needs distances that are never negative; with scores that can be negative a longer walk may be worth less |
> | the middle of the backbone is a town | with an odd number of roads the middle is a road, and two towns share the honour |
> | the backbone is straight | the longest walk is a path, and the rest of the tree can be bushy |

### Mistakes and misconceptions

> [!watch] Stopping after the first search
> On a line of three towns started from the middle, town 2, the farthest town is at distance 1, but the diameter is 2. Town 2 is not an end, and one search from a town that is not an end undercounts. Always run the second search from the town the first one found.

> [!watch] Starting the second search from the same town
> If the second search starts again at `s`, it repeats the first and returns the same number. The starting town of the second pass must be `a`, the farthest town found by the first.

> [!watch] Counting towns instead of roads
> A line of three towns has diameter 2, but three towns on the walk. Many problems ask for roads. Others ask for towns, so read the unit before you print.

> [!watch] Letting one child supply both chains
> A town with a single child has one chain only. If `best2` is set from the same child as `best1`, a tree of two towns gets diameter 2 instead of 1. Keep the two best chains from different children, and let a missing chain count as 0.

> [!watch] Looking at the root only
> The longest walk does not have to pass through the root. Take town 1 joined to town 2, and town 2 with two arms of two towns each: `2-3-4` and `2-5-6`. The best walk with town 1 on top has length 3, but the diameter is 4, from town 4 to town 6 through town 2. Take the maximum over *all* towns.

> [!watch] Using two passes when the road scores can be negative
> The proof needs non-negative lengths. Take roads `1-2` with score -4, `2-3` with score -2 and `1-4` with score -3, and ask for the path with the largest total score. The two-pass method finds town 4, then town 1, with total -3. The best path is the single road 2-3 with total -2. Use the table method.

> [!watch] Expecting the same ends every time
> The ends depend on the start. On the running example the first search ends at town 6 when it starts from towns 1, 3, 8 or 9, and at town 9 for the other starts. Both are valid ends of a longest walk. A checker that compares the printed ends instead of the length will reject a correct answer.

### Check yourself

**1. Predict the output.** The towns are on a straight line `1-2-3-4-5`. You start the first search at town 3. Which town does it report as farthest, what is the distance, and what does the second search report?

<details class="answer">
<summary>Think about the two ends</summary>

Towns 1 and 5 tie at distance 2 from town 3. Say the first search picks town 1. The second search starts at town 1 and finds town 5 at distance 4, which is the diameter. If the first search picks town 5, the second finds town 1. The answer is 4 either way.

</details>

**2. True or false.** The farthest town from any town is always an end of a longest walk, so the first search alone gives the diameter if you start at a leaf.

<details class="answer">
<summary>A leaf is not always an end</summary>

False for the second half. The farthest town is an end of some longest walk, but the *distance* from `s` to it is the diameter only when `s` is also an end. A leaf is not always an end: on the running example, town 4 is a leaf, and the first search from it finds distance 5, not 6.

</details>

**3. Find the bug.** A program computes `best1` and `best2` as the two largest values of `height[child]` over the children, and then uses `best1 + best2` as the longest walk at that town, without adding 1 for each road down to a child. Run it by hand on the line of five towns `1-2-3-4-5` rooted at town 3. What does it print, and what is the right answer?

<details class="answer">
<summary>Count the roads to the children</summary>

The chains must include the road from the town to the child, so the value offered to a town is `height[child] + 1`. Towns 2 and 4 have height 1 each. The buggy program adds `1 + 1 = 2`, while the right sum is `2 + 2 = 4`. On the line of three towns rooted at the middle the buggy sum is `0 + 0 = 0` and the right answer is 2.

</details>

**4. What changes if...** the roads have lengths such as 3, 1 and 4 (all positive) instead of 1. Does the two-pass method still work, and what do you change in the search?

<details class="answer">
<summary>What does breadth-first search assume?</summary>

The proof still works, because the lengths are non-negative. The only change in the search is `dist[v] = dist[u] + length` instead of `+ 1`. On a tree this is enough, because there is exactly one path between two towns, so any traversal that visits every town once (a queue or a stack) gives the right distance. The farthest town is now the one with the largest total length, which can be a town with fewer roads.

</details>

**5. Compute by hand.** A town tree is a star: town 1 in the middle, towns 2, 3, 4, 5 around it. What is the diameter, how many longest walks are there, and what centre does E1 print?

<details class="answer">
<summary>Pick two leaves</summary>

The diameter is 2 (leaf, middle, leaf). Every pair of leaves gives a longest walk: `4 * 3 / 2 = 6` of them. They all pass through town 1, and the hub goes there, so E1 prints 1.

</details>

**6. Explain it back.** In three sentences, say why the farthest town from any start is an end of a longest walk.

<details class="answer">
<summary>Use the backbone and the ribs</summary>

Draw a longest walk as a backbone. Every town hangs off it on a rib that is never longer than the distance to the nearer end of the backbone. The farthest town from the start must use up the whole allowance of its rib, because otherwise one of the two ends would be farther. A town at the tip of such a rib forms a walk of full length with one of the ends, so it is an end itself.

</details>

### Change one thing

Run the two-pass method on the running example, starting the first search from each of the nine towns in turn. Predict first: will the diameter change? Will the ends?

The diameter is 6 every time. The ends come out as 6 and 9 in some order: starting from towns 2, 4, 5, 6 or 7 the first search ends at town 9, and starting from towns 1, 3, 8 or 9 it ends at town 6. The starting town decides which end you meet first, and the pair of ends never changes here because this tree has exactly one longest walk. In the star of check 5, every pair of leaves is a valid pair of ends. Output of the check, from `learn/work/TR-02/demos/variations-01.py`:

```text
start -> ends, diameter
1 (6, 9, 6)
2 (9, 6, 6)
3 (6, 9, 6)
4 (9, 6, 6)
5 (9, 6, 6)
6 (9, 6, 6)
7 (9, 6, 6)
8 (6, 9, 6)
9 (6, 9, 6)
```

### Variants and extensions

- **The walk itself.** Keep a parent for every town in the second search and walk back from `b`. E1 does this.
- **Weighted roads.** Add the road length when you extend a distance. The two-pass proof holds when lengths are non-negative, and the DP version holds for any lengths.
- **Longest path with scores that can be negative.** Use the DP. Take the better of "chain continues" and "chain stops", so a negative chain is dropped. A town with all chains negative gives a path of one town, so the answer is the largest of all values.
- **Radius and centre.** The radius is `ceil(D / 2)`. The centre is the middle of any longest walk (E1).
- **Joining trees.** E2 shows that the new road should join two centres.
- **Several candidates.** For the farthest town from a *set* of towns, restrict the farthest-town search to the set. The next section does this for the marked towns.

### What to practise next

- Draw a tree of eight towns with two different longest walks. Run the two-pass method from three different towns and write the ends each time.
- Change the DP so that it also reports the two ends of the longest walk. Which values do you have to store?
- Continue with the next section: the farthest town from *every* town, which the two ends make cheap.

### Quick recap

- The diameter is the length of a longest walk in the tree. Trying every town costs `O(n^2)`.
- Two searches do it in `O(n)`. The first search from any town ends at an end of a longest walk, and the second search from that end measures the diameter.
- The proof draws a longest walk as a backbone: no rib hanging off it is longer than the shorter side of its joint.
- The DP version keeps the two best downward chains from different children at every town and takes the best sum.
- The centre is the middle of a longest walk. Joining two trees at their centres gives the best new diameter.
- Count in roads, not towns. The two-pass proof needs non-negative lengths; the DP does not.

---
id: GR-05.04
title: "The cut and cycle rules"
level: L4
hard: false
prereqs: [GR-05.01, GR-05.02, GR-05.03]
cues: ["the cut and cycle rules", "cut property", "cycle property", "safe edge", "lightest edge across a cut", "heaviest edge on a cycle", "exchange argument", "reverse delete algorithm", "is the minimum spanning tree unique", "unique MST", "all edge weights distinct", "a cut respects the chosen edges", "why Kruskal Prim and Boruvka are correct", "closing roads while staying connected", "heaviest edge of a cycle is never needed", "strict maximum on a cycle"]
---

> [!story] Rivers and ring roads
> A country is cut in two by a river. Every town on one bank must be able to reach every town on the other bank, so at least one bridge has to be built. Of all the possible bridges, the cheapest one is always a good choice: whatever else you build, you can swap some other bridge for this one without making the whole plan dearer. Now look at a ring road, a loop of roads through several towns. If all of its roads are built, one of them is a waste, because the other roads of the loop already connect its two ends. The best road to leave out is the dearest one of the loop. These two sentences, one about rivers and one about rings, explain every minimum spanning tree algorithm.

The three algorithms of the previous sections look different, but each step of each of them uses one of two facts. This section states the facts exactly, proves them with the same swap argument, and shows what they say about ties and about the uniqueness of the answer.

### The picture: a river and a ring

> [!picture] A cut and a cycle
> A **cut** splits the towns into two non-empty sets. The roads with one end on each side are the **crossing roads**, the "bridges over the river". A **cycle** is a closed loop of roads, a "ring road".
>
> | In the country | In the graph |
> |---|---|
> | a river with towns on both banks | a cut: the set `S` of towns on one bank and the rest |
> | a bridge | a crossing road: one end in `S`, one outside |
> | the cheapest bridge | a lightest crossing road: it is safe to build it |
> | a ring road | a cycle |
> | the dearest road of the ring | a heaviest road of the cycle: it may be left out |
> | bridges already decided | the picked roads; the river must not cut through a decided road |

![On the left, the six towns split by a dashed line into one two three and four five six. Three roads cross it, with costs seven, five and six, and the cheapest is thick. On the right, a triangle of towns three, four and five has roads costing five, four and six; the dearest, three to five, is dashed.](img/cut.svg)

{{trace: GR-05/cut.trace.md}}

### The idea in plain words

**The cut rule.** Suppose some set `A` of roads is already known to belong to a minimum spanning tree. Take any cut such that no road of `A` crosses it. A lightest road across that cut can be added to `A`, and the result still belongs to a minimum spanning tree. In one line: *the cheapest bridge is safe.*

**The cycle rule.** Take any cycle. A heaviest road of the cycle can be left out: some minimum spanning tree does not contain it. If the road is the *only* heaviest one on the cycle, no minimum spanning tree contains it. In one line: *the dearest road of a ring is useless.*

**Why these two are the whole story.** Every algorithm in this section is a way of making many safe decisions:
- Kruskal picks a road `e` when it connects two groups. The cut is "the group at one end of `e` against the rest". Any road that leaves this group and is cheaper than `e` was read earlier and would have been picked, so `e` is a lightest crossing road.
- Prim: the cut is "inside against outside". The next road is by definition the lightest crossing road.
- Borůvka: the cut is "one group against the rest", and the pick is its lightest exit.
- Kruskal skipping a road is the cycle rule: the road closes a cycle with picked roads, and all roads of that cycle cost no more.

**Reverse-delete.** The cycle rule gives a fourth algorithm that runs backwards. Go through the roads from the dearest to the cheapest. Close a road if the other roads still connect everything; that road is the dearest on some cycle. Keep it otherwise. What remains is a minimum spanning tree. E2 below does exactly this.

**Ties and uniqueness.** If all costs are different, there is exactly one minimum spanning tree. With equal costs there may be several. The rules say it precisely: if a road is the unique lightest crossing road of some cut, it is in every minimum spanning tree. If it is the unique heaviest road of some cycle, it is in none.

### A tiny example by hand

Take the usual four towns: `1-2` costs 4, `2-3` costs 1, `3-4` costs 3, `1-4` costs 2, `1-3` costs 5.

**A cut.** Let `S = {1, 4}`. The roads that cross are `1-2` (4), `1-3` (5) and `3-4` (3). The cheapest is `3-4`. The rule says `3-4` is in some minimum spanning tree. It is: the tree is `2-3`, `1-4`, `3-4`, with total 6.

**A cycle.** The roads `1-2`, `2-3`, `1-3` form a triangle with costs 4, 1, 5. The dearest is `1-3` (5), the unique maximum, so `1-3` is in no minimum spanning tree. The other cycle through `1-3` is `1-3`, `3-4`, `1-4` with costs 5, 3, 2; again `1-3` is the unique maximum. Both agree.

**Another cut.** `S = {2}` has two crossing roads, `1-2` (4) and `2-3` (1). The cheapest is `2-3`, safe. Notice that `1-2` is not in the tree although it crosses a cut: only the lightest crossing road of each cut is safe, not all of them.

### The precise version

**Definitions.** A *cut* is a pair `(S, V - S)` of non-empty sets of towns. A road *crosses* the cut if one end is in `S` and the other is not. A set of roads `A` *respects* the cut if no road of `A` crosses it.

**Cut rule.** Let `A` be a subset of the roads of some minimum spanning tree. Let `(S, V - S)` be a cut that `A` respects. Let `e` be a lightest road crossing the cut. Then `A + e` is a subset of the roads of some minimum spanning tree.

**Cycle rule.** Let `C` be a cycle and `e` a heaviest road on `C`. Then some minimum spanning tree does not contain `e`. If `e` is strictly heavier than every other road of `C`, no minimum spanning tree contains `e`.

**Corollary (uniqueness).** If all costs are different, the minimum spanning tree is unique. More generally, the tree is unique exactly when, in Kruskal's run, for every cost class the roads that could join two groups can all be taken together without a cycle (see [[GR-05.05]]).

The cut rule in code is a single scan over the roads:

{{code: GR-05/snippets.cpp region=cut-lightest}}

Rules to remember:

1. **The cut must respect the picks.** If a picked road crosses the cut, the rule says nothing.
2. **A lightest crossing road is safe; the others may or may not be.** Only the cheapest bridge is guaranteed.
3. **A cycle rule needs a cycle.** A road that is a bridge of the graph (in no cycle) is in every spanning tree.
4. **Strictness matters for "never".** A heaviest road can be left out. Only a strictly heaviest road can never be used.
5. **Each algorithm is a sequence of safe steps.** After each step, the picks are still part of some minimum spanning tree.
6. **Reverse-delete needs a connectivity test per road.** It is simple, but slow without a clever structure.

### Why it works

**In one breath.** In both proofs we take a cheapest tree that is missing the road we want, add the road to close one cycle, and remove another road of that cycle. The new tree costs no more and now has the road.

**Proof of the cut rule.** Let `T` be a minimum spanning tree with `A ⊆ T`. If `e` is in `T`, we are done. Otherwise adding `e` to `T` closes exactly one cycle. This cycle contains `e`, which crosses the cut, so it has to cross the cut a second time, at a road `f ≠ e`. Road `f` is in `T` and crosses the cut. Since `A` respects the cut, `f` is not in `A`. Since `e` is a lightest crossing road, `w(e) ≤ w(f)`. The graph `T' = T - f + e` is a spanning tree: it has `n - 1` roads and is connected, because the cycle gave an alternative route for `f`. Its cost is `w(T) - w(f) + w(e) ≤ w(T)`. So `T'` is also a minimum spanning tree, and it contains `A + e`.

**Proof of the cycle rule.** Let `e` be a heaviest road of the cycle `C`, and suppose a minimum spanning tree `T` contains `e`. Remove `e` from `T`: the tree falls into two parts, which is a cut. The rest of the cycle `C` is a path that connects the two ends of `e` and so must cross this cut, at a road `f ≠ e`. Then `T - e + f` is a spanning tree with cost `w(T) - w(e) + w(f) ≤ w(T)`, because `w(f) ≤ w(e)`. So it is a minimum spanning tree without `e`. If `e` is strictly heavier than `f`, then `T - e + f` is strictly cheaper than `T`. This contradicts that `T` is minimal, so no minimum spanning tree contains `e`.

**Why costs that are all different give one tree.** Suppose two different minimum spanning trees `T1` and `T2` exist. Among the roads that lie in exactly one of the two trees, take the cheapest, `e`. By symmetry say `e` is in `T1` and not in `T2`. Adding `e` to `T2` closes a cycle. That cycle cannot lie inside `T1`, which has no cycle, so it contains a road `f` that is not in `T1`. Road `f` is in `T2`, so it also lies in exactly one tree, and since all costs are different and `e` was the cheapest such road, `w(f) > w(e)`. Then `T2 - f + e` is a spanning tree that is strictly cheaper than `T2`. This contradicts the choice of `T2`, so there is only one tree.

**Check on the tiny example.** The cut `S = {1,4}` has crossing costs 4, 5 and 3, all different, so `3-4` is the unique lightest crossing road, and it is in every minimum spanning tree. Indeed the tree `{2-3, 1-4, 3-4}` is the only one with total 6.

### What it costs

The rules are proofs, not programs; they cost nothing to use at run time. Two programs built on them:

- **Find the lightest crossing road of one cut:** `O(m)`.
- **Reverse-delete:** sort the roads, then for each road test whether the rest is connected. With one graph search per road this costs `O(m (n + m))`. That is fine for a few thousand roads (E2) and far too slow for a million. For large inputs use Kruskal; the answer is the same.
- **Uniqueness test** (E1) with the cost classes of Kruskal: `O(m log m)`.

### Example problem E1: is the cheapest network unique?

> **Problem.** A connected network of `n` towns and `m` roads `a b w` is given. Print `YES` if there is exactly one set of `n - 1` roads of least total cost, and `NO` otherwise.
>
> Limits: `1 ≤ n ≤ 2 * 10^5`, `0 ≤ m ≤ 5 * 10^5`, `1 ≤ w ≤ 10^9`.
>
> Example: the six-town network from the traces prints `NO`, because the roads `1-2` and `1-3` both cost 3 and either can complete the group `{1,2,3}`. The four-town network with costs `1-2` 1, `2-3` 2, `3-4` 3, `1-4` 4, `1-3` 5 prints `YES`.

**Plan.**
1. **Sort the roads and cut them into classes of equal cost.** Process one class at a time with the union-find.
2. **Before changing anything in a class**, count the *candidates*: roads whose ends are in different groups at that moment.
3. **Then add the roads of the class** and count how many actually merged two groups (the *taken* ones).
4. **If candidates and taken differ**, some candidate was left out although it was equally cheap. By the cut rule it could have been used instead of another road. The tree is not unique, so print `NO`.
5. **If they are equal for every class**, print `YES`.

{{code: GR-05/unique.teach.cpp region=solve}}

The program was compared with a brute force that tries every set of `n - 1` roads, keeps the trees, and counts how many have the least total cost. The random inputs have 1 to 6 towns, a random tree plus up to four extra roads (self-loops and parallel roads included), shuffled, with costs from 1 to a bound between 1 and 4 so that ties are frequent. The hand-made inputs include a single town with no road, a single town with two roads to itself, two towns with one road, two parallel roads of equal cost (`NO`), two parallel roads of different cost (`YES`), a triangle of equal costs (`NO`), a triangle with costs 1, 1, 2 (`YES`), and a four-town graph where two roads of cost 3 compete for the last place.

**Cost.** `O(m log m)`.

**Contest version.**

{{code: GR-05/unique.contest.cpp region=snippet}}

### Example problem E2: dismantling roads

> **Problem.** A connected network of `n` towns and `m` roads `a b w` (upkeep `w`) is given. The council examines the roads from the dearest to the cheapest (equal upkeep: the road that appears later in the input first). It closes a road whenever the remaining roads still connect all towns. Print how many roads were closed and the total upkeep saved.
>
> Limits: `1 ≤ n ≤ 2000`, `0 ≤ m ≤ 5000`, `1 ≤ w ≤ 10^9`.
>
> Example: the six-town network from the traces prints `4 25`. The roads closed are `4-6` (9), `2-4` (7), `3-5` (6) and `1-3` (3), which total 25.

**Plan.**
1. **Order the roads** from the dearest to the cheapest, with the later road first among equals.
2. **For each road** in that order, mark it closed and test with a search from town 1 whether all `n` towns are still reachable over the open roads.
3. **If yes**, the road stays closed (it was the dearest road on a cycle of open roads: the cycle rule). Count it and add its upkeep.
4. **If no**, reopen it. It is the only way across some cut, so it must stay.

{{code: GR-05/dismantle.teach.cpp region=solve}}

The program was compared with a brute force that does not simulate the council at all: the number of closed roads must be `m - (n - 1)` and the upkeep saved must be the sum of all upkeeps minus the total of a minimum spanning tree found with Prim. The random inputs are the same shape as in E1 (1 to 6 towns, a random tree plus up to four extra roads, shuffled, costs from 1 to a bound between 1 and 4). The hand-made inputs include a single town with no road, a single town with two roads to itself (both are closed), two towns with one road (nothing is closed), two towns with three parallel roads of equal upkeep (two are closed), a triangle of equal upkeep, a triangle with an extra cheap road between two of its towns, a four-town graph with a heavy chord, and a ring of four equal roads.

**Cost.** `O(m (n + m))`, which is about 35 million steps for the limits.

**Contest version.**

{{code: GR-05/dismantle.contest.cpp region=snippet}}

### Where the picture breaks

> [!picture] Where the river and the ring stop helping
> The picture explains the two rules. It leaves out some points.
>
> | The picture says | What to remember |
> |---|---|
> | the cheapest bridge is safe | only if the cut respects the roads already chosen |
> | the dearest road of a ring is useless | only the strictly dearest is useless in every case; a tied one may or may not be used |
> | the cheapest bridge is the only safe one | a tied bridge of the same cost can be safe too ([[GR-05.05]]) |
> | any river will do | a "river" must leave both banks non-empty |
> | rules replace algorithms | they say a step is safe; you still need a method to find the step quickly |
> | there is one network | with equal costs there can be several |

### Mistakes and misconceptions

> [!watch] Taking every road that crosses the cut
> Between {1, 4} and {2, 3} lie the roads with the costs 4, 5 and 3. Only the 3 is safe. If you take all of them, the result has a cycle and costs more. The rule says nothing about the others.

> [!watch] Using a cut that a picked road crosses
> If a picked road crosses the cut, the exchange may remove it. The cut must respect the picks, otherwise the argument breaks.

> [!watch] "Never" instead of "may be left out"
> A tied heaviest road of a cycle can still be in some minimum spanning tree. Only a strict maximum is excluded from all of them.

> [!watch] Taking the `n − 1` cheapest roads
> Three towns close together are joined by roads with 1, 2 and 3, and the fourth town is reached for 10. The three cheapest roads form a triangle, and town 4 stays outside. Skip a road if it closes a cycle.

> [!watch] Testing uniqueness with one run
> A triangle with the costs 1, 1, 1 gives a network of cost 2, whatever order you sort in. One run cannot show that there are three such networks. Look at each class of equal costs: are there more candidates than roads taken?

> [!watch] Closing a road without testing connectivity
> In reverse-delete the test is the whole point. A road that is the only way across a cut has to stay even if it is the dearest.

> [!watch] Throwing out a road that is not the dearest of its cycle
> A triangle has the costs 1, 2 and 3. If you leave out the 2 "because it lies on a cycle", the network costs 4 instead of 3. The cycle rule speaks only about the **largest** cost of the cycle. Check the whole cycle before you remove anything.

### Check yourself

**1. A cut by hand.** Towns `{1,2}` against `{3,4}`; crossing roads cost 6, 2, 9. Which is safe?

<details class="answer">
<summary>Show answer</summary>

The road of cost 2: it is the lightest crossing road. The others may or may not be in a tree.

</details>

**2. A cycle by hand.** A cycle has roads of cost 3, 7, 7, 4. What does the cycle rule say?

<details class="answer">
<summary>Show answer</summary>

One of the two roads of cost 7 can be left out. They tie, so the rule does not say which, and it does not say that either one must be left out.

</details>

**3. Distinct costs.** A graph has distinct costs. How many minimum spanning trees does it have?

<details class="answer">
<summary>Show answer</summary>

Exactly one, because every swap strictly changes the total.

</details>

**4. A respected cut.** The picks are `1-2` and `3-4`. Is the cut `{1,3}` against `{2,4}` allowed for the cut rule?

<details class="answer">
<summary>Show answer</summary>

No. Both picks cross it, and the rule requires that no pick crosses the cut.

</details>

**5. Bridges.** A road is in no cycle. Can the cycle rule remove it?

<details class="answer">
<summary>Show answer</summary>

No. Without a cycle the rule does not apply, and a graph needs that road to stay connected. Every spanning tree contains it.

</details>

**6. Reverse-delete count.** A connected graph has 7 towns and 12 roads. How many roads does reverse-delete close?

<details class="answer">
<summary>Show answer</summary>

Six: it ends with a spanning tree, which has `7 - 1 = 6` roads, so `12 - 6 = 6` roads were closed.

</details>

### Variants and extensions

- **Distinct costs by perturbation.** Add a tiny number based on the index to each cost. The tree of the new costs is a minimum spanning tree of the old ones.
- **Bottleneck property.** The tree also minimises the dearest road ([[GR-05.07]]).
- **Reverse-delete with fast connectivity.** A structure for dynamic connectivity brings it to near `O(m log² n)`.
- **Checking a given tree.** A tree is minimal exactly when every non-tree road is a heaviest road of the cycle it closes.
- **Safe steps for other algorithms.** Any method that makes only safe steps and stops at `n - 1` roads is correct.
- **Matroids.** The cycle-free sets of roads form a matroid, which is why the greedy method is optimal here and fails for shortest paths.

### What to practise next

- Take the six-town network and, for three different cuts, list the crossing roads and find the lightest.
- Run the dismantle program on a graph with equal costs and compare the closed roads for two tie orders.
- Continue with [[GR-05.05]]: what the rules say about each road when costs tie.

### Quick recap

- Cut rule: a lightest road across a cut that respects the picks is safe.
- Cycle rule: a heaviest road of a cycle can be left out; a strict maximum is in no minimum spanning tree.
- Both are proved by swapping one road of a cycle in a cheapest tree.
- Kruskal, Prim and Borůvka are sequences of safe cut-rule steps; skipping a road is the cycle rule.
- With all costs distinct the tree is unique; with ties compare candidates with taken roads per cost class.
- Reverse-delete (close the dearest road if the rest stay connected) also finds a minimum spanning tree.

---
id: TR-02.03
title: "Take-or-skip tree DP (maximum matching, independent set)"
level: L4
hard: false
prereqs: [TR-02.01]
cues: ["take or skip tree DP", "tree dynamic programming", "independent set on a tree", "maximum weight independent set", "no two adjacent towns chosen", "vertex cover on a tree", "maximum matching on a tree", "greedy matching from the leaves", "dominating set on a tree", "fewest lamps so every town is lit", "two states per node", "three states per node", "a subtree touches the rest only through its root", "choose a node or its children", "Konig theorem on trees", "chosen or not chosen"]
---

> [!story] The festival towns
> A tourist board has nine towns joined by eight roads, and a value for each town: how many visitors a festival there would draw. Two towns joined by a road must not both hold a festival, because they would split the same crowd. The board wants the largest total of visitors.
>
> The first attempt is to try every choice. Each town is either chosen or not, so there are `2^n` choices. For `n = 9` that is 512, which is fine. For `n = 40` it is about `10^12`, and for `n = 2 * 10^5` it is a number with 60 000 digits. A cleverer first attempt is greedy: take the town with the largest value, throw away its neighbours, and repeat. That is quick, but it is wrong. On a line of three towns with values 3, 4, 3 it takes the 4 and stops with 4, while taking both ends gives 6.

This section teaches a way that is both fast and right. Every town gets *two* numbers instead of one, and the two numbers answer the two questions that the neighbours care about: "if I am chosen" and "if I am not". The same idea gives the largest matching, the fewest lamps that light every town, and more. The common trick is one sentence: *a subtree touches the rest of the tree only through its top town*.

### The picture: a manager with two clipboards

> [!picture] Two clipboards per manager
> Picture the tree as an org chart, with the root town at the top. Every manager has a team below them. A manager is asked to give their boss two numbers on two clipboards: the best total the team can reach **if the manager is chosen**, and the best total **if the manager is not chosen**. The boss only needs these two numbers from each team member who reports directly to them. What happens deeper in a team does not matter to anyone above.
>
> | On the org chart | In the tree DP |
> |---|---|
> | a manager and their team | a town `v` and its subtree |
> | clipboard "I am chosen" | `take[v]` |
> | clipboard "I am not chosen" | `skip[v]` |
> | "my direct reports must not be chosen if I am" | `take[v]` adds `skip[c]` for every child `c` |
> | "if I am not chosen, each report may go either way" | `skip[v]` adds `max(take[c], skip[c])` for every child |
> | the top boss reads both clipboards and keeps the larger | the answer is `max(take[root], skip[root])` |

![The nine towns with their values. Beside each town two numbers: the best total in its subtree if the town is taken and if it is skipped. At town 1 they are 25 and 23. The chosen towns 1, 4, 6, 7 and 9 are marked, and none of them shares a road with another.](img/take.svg)

### The idea in plain words

**Two numbers, because the neighbours care about exactly one thing.** A town's parent wants to know only one fact about the town: is it chosen or not? If the parent is chosen, the town must be skipped. If the parent is not chosen, the town can be anything. So the best the town's team can do, *given that one fact*, is all the parent needs. Two numbers cover both facts.

**Children first.** A town cannot fill in its clipboards until all its children have filled in theirs. So we work from the bottom of the tree up, using the list that puts every town after its parent and walking it backwards.

**The same trick, different clipboards.** For a matching you need to know whether a town is already used. For lamps you need three facts: "has a lamp", "lit from below" and "needs its parent's lamp". Choosing the right *facts* to record is the whole skill of tree DP.

### A tiny example by hand

Take the line of three towns `1-2-3`, rooted at town 1, with values 4, 5 and 4.

- Town 3 is a leaf. `take[3] = 4`, `skip[3] = 0`.
- Town 2 has the child 3. `take[2] = 5 + skip[3] = 5`. `skip[2] = max(take[3], skip[3]) = 4`.
- Town 1 has the child 2. `take[1] = 4 + skip[2] = 8`. `skip[1] = max(take[2], skip[2]) = 5`.
- The answer is `max(8, 5) = 8`: towns 1 and 3.

The running example has nine towns and values 5, 4, 3, 6, 2, 5, 3, 4, 6. Here is the full table, built by a program that prints every number.

> [!pause] Before the table: predict
> Town 2 has value 4. Its children are towns 4 (value 6) and 5 (value 2, with children 6 and 7 worth 5 and 3). Which clipboard of town 2 do you expect to be larger? Think about what happens if you take town 2: you lose its children 4 and 5 as chosen towns.

{{trace: TR-02/take.trace.md}}

Look at town 2. Taking it gives `4 + 0 + 8 = 12`, because the best total below town 5 when town 5 is skipped is 8 (towns 6 and 7). Skipping it gives `6 + 8 = 14`: town 4 is taken for 6, and town 5's team contributes its best, 8, again. So `skip[2] > take[2]`. The root's two numbers are 25 and 23, and the larger one is the answer. The set behind 25 is towns 1, 4, 6, 7 and 9, and no two of them share a road.

### The precise version

**Vocabulary.** A set of towns is **independent** if no road joins two towns of the set. Its **weight** is the sum of the values. The task is the **maximum weight independent set**. The words *take* and *skip* mean "in the set" and "not in the set".

**Method.**
1. Root the tree at town 1 and list the towns so every town comes after its parent.
2. Start with `take[v] = value[v]` and `skip[v] = 0` for every town.
3. Walk the list backwards. When you reach a town `v` with parent `p`, `v` is final. Add its contribution to the parent: `take[p] += skip[v]` and `skip[p] += max(take[v], skip[v])`.
4. Print `max(take[1], skip[1])`.

{{code: TR-02/snippets.cpp region=take-skip}}

The method fills in the clipboards by pushing each finished town's numbers into its parent. Nobody needs a list of children.

**Three companions, with no new machinery.**

- **Largest independent set without values.** Give every town the value 1. There is also a greedy way that needs no DP: a leaf can always be taken, because taking it blocks only its parent, while taking the parent blocks the leaf and every other child. Take a leaf, delete it and its parent, and repeat. The greedy rule fails with weights, as the mistakes below show.
- **Smallest vertex cover.** A **vertex cover** is a set of towns that touches every road. The towns *not* in an independent set form a vertex cover, and the other way round, so `smallest cover = n - largest independent set`.
- **Largest matching.** A **matching** is a set of roads with no town used twice. On a tree, walk the list backwards: when a town is still free and its parent is also free, match them. The program below does exactly that.

{{code: TR-02/snippets.cpp region=matching}}

**Three facts that tie them together.** On a tree, the size of the largest matching equals the size of the smallest vertex cover. This is a special case of a theorem about graphs that can be coloured with two colours, and every tree can. So the largest independent set and the largest matching together always account for all `n` towns. The run below checks this on 600 random trees of 2 000 towns each.

{{code: TR-02/indep.run.md}}

The first column is the share of towns in the largest independent set, the second is the fewest lamps (the next example), the third is the share used by the largest matching, and the last column confirms that independent set plus matching equals `n` in every tree.

Rules to remember:

1. **Fill** `take` **with the town's own value and** `skip` **with 0 before the children arrive.** The loop adds to them.
2. `take[p]` **adds** `skip[v]`**, never** `take[v]`**.** A chosen town cannot have a chosen neighbour.
3. `skip[p]` **adds** `max(take[v], skip[v])`**.** Every child chooses freely.
4. **Use** `long long`**.** A total of `2 * 10^5` towns worth up to `10^9` each does not fit in 32 bits.
5. **Process children before parents.** A parent's numbers are final only after every child has pushed its contribution.
6. **A forest is just several trees.** Run the same pass from each root and add the answers.

### Why it works

**In one breath.** After the pass, `take[v]` and `skip[v]` are the best totals inside the subtree of `v` under the two possible fates of `v`, because a child only has to know whether its parent is chosen.

**Proof, by induction from the leaves up.** We prove that for every town `v`, `take[v]` is the largest weight of an independent set inside the subtree of `v` that contains `v`, and `skip[v]` is the largest weight of one that does not contain `v`.

- *Base case.* A leaf has no children. The only set containing it is `{v}`, with weight `value[v]`, and the only set not containing it is empty, with weight 0.
- *Hypothesis.* For every child `c` of `v`, the two numbers are right.
- *Step for `take`.* An independent set that contains `v` cannot contain any child of `v`. The rest of it lies inside the subtrees of the children, and different child subtrees share no road. So the choices in different children are independent of each other. In the subtree of `c` the best set that does not contain `c` has weight `skip[c]`. Adding `value[v]` and the best for each child gives `take[v] = value[v] + sum of skip[c]`.
- *Step for `skip`.* An independent set that does not contain `v` is free to contain any child or not. Every child subtree can choose its better option independently, and the best is `max(take[c], skip[c])`. So `skip[v] = sum of max(take[c], skip[c])`.

At the root, the best independent set either contains the root or not, so the answer is `max(take[root], skip[root])`.

**Why one pass in the right order is enough.** The formulas for `v` use only numbers of its children. The backwards walk handles all children of `v` before `v`, because every child comes after its parent in the list.

**Why trees are easy and other graphs are not.** On a general graph, choosing a town affects every neighbour, and the neighbours can be connected to each other in many ways. On a tree the subtrees below different children never touch, so the choices below one child do not constrain the choices below another. That one sentence is the reason that many problems that are very hard on general graphs are easy on trees.

**The greedy leaf rule.** Let `v` be a leaf with parent `u`. *Claim:* some maximum independent set (without values) contains `v`. Take any maximum set `S`. If `v` is in `S`, done. If not, then `u` must be in `S`, or else we could add `v` and get a bigger set. In that case swap: remove `u` and add `v`. The new set is still independent, because `v`'s only neighbour was `u`, and it has the same size. This swap works only when every town counts 1. With values, the swap can lower the weight, because `u` may be worth far more than `v`.

**Why the matching walk is right.** Walk the list backwards and match a town with its parent when both are free. Suppose a town `v` is free when we reach it. Every child of `v` was handled before. A child that was still free at its turn would have been matched with `v`, which was free. So all children are already matched with their own children, and `v` is a leaf in what remains. By the same swap argument as above, some largest matching uses the road from the leaf `v` to its parent: if the parent is matched elsewhere, replace that road by this one, with the same size. So matching them is safe, and we can delete both and continue.

**Check on the tiny example.** On the line with values 4, 5, 4, the formula gives `take[2] = 5 + 0 = 5`. Direct check: if town 2 is taken, towns 1 and 3 are blocked, and the total is 5. ✓.

### What it costs

One pass over the towns, with `O(1)` work per road: `O(n)` time, `O(n)` memory for the order, parents and two arrays. The numbers can reach `n` times the largest value, so use `long long`. If you recurse instead of using the list, a chain of `n` towns needs `n` stack frames, which is a problem for `n = 2 * 10^5`; the next-but-one section shows how to avoid it.

Compare with the first attempt: `2 * 10^5` steps against `2^(2 * 10^5)`.

### Example problem E1: the best crowd

> **Problem.** A tourist board has `n` towns joined by `n - 1` roads so that every town can be reached from every other. Town `i` draws `a_i` visitors if it holds a festival. Two towns joined by a road must not both hold one. Print the largest total number of visitors.
>
> Limits: `1 ≤ n ≤ 2 * 10^5`, `1 ≤ a_i ≤ 10^9`.
>
> Example: for the nine towns with values 5, 4, 3, 6, 2, 5, 3, 4, 6 the answer is 25. For a line of three towns with values 1, 100, 1 it is 100.

**Plan.**
1. Root the tree at town 1 and build the list of towns, parents first.
2. Set `take[v] = a[v]` and `skip[v] = 0`.
3. Walk the list backwards and push each town's numbers into its parent.
4. Print `max(take[1], skip[1])`.

{{code: TR-02/indep.teach.cpp region=solve}}

The program was compared with a brute force that tries every subset of towns and keeps the best independent one. The random inputs have 1 to 10 towns, three shapes, shuffled labels and values from 1 to 20. The hand-made inputs include one town worth 7 (7), two joined towns worth 5 and 9 (9), two towns worth `10^9` each (`10^9`), a line of three worth 1, 100, 1 (100), a line of three worth 5 each (10), a line of four worth 3 each (6), the nine towns of the running example (25), a star with four leaves worth `10^9` each (`4 * 10^9`, which does not fit in 32 bits), and a line of six worth 1 each (3).

**Cost.** `O(n)`.

**Contest version.**

{{code: TR-02/indep.contest.cpp region=snippet}}

### Example problem E2: the fewest lamps

> **Problem.** A council has `n` towns joined by `n - 1` roads so that every town can be reached from every other. A town is **lit** if it has a lamp, or if a neighbouring town has one. The council wants every town lit, using as few lamps as possible. Print that number.
>
> Limits: `1 ≤ n ≤ 2 * 10^5`.
>
> Example: for the nine towns of the running example the answer is 3 (lamps at towns 2, 5 and 8). For a star with five leaves the answer is 1.

**The facts to record.** A town `v` is lit in one of three ways, and the parent cares which:

- `lit[v]`: `v` has a lamp.
- `below[v]`: `v` has no lamp, but a child has one, so `v` is lit from below and the parent need not do anything for it.
- `hungry[v]`: `v` has no lamp and no child has one. Then `v` is not lit yet, and its parent *must* have a lamp.

Each number is the fewest lamps inside the subtree of `v` in that situation, with every town of the subtree *other than `v`* already lit.

**Rules for combining the children** `c` **of** `v`**.**
- `lit[v] = 1 + sum over children of min(lit[c], below[c], hungry[c])`. A lamp at `v` lights every child, so each child may take any fate.
- `hungry[v] = sum over children of below[c]`. With no lamp at `v`, no child can count on `v` for light, so every child must light itself from below, which is `below[c]`. A child with a lamp would make `v` lit from below, which is a different situation (`below[v]`), not `hungry[v]`.
- `below[v] = sum over children of min(lit[c], below[c])`, plus the smallest extra cost to make *at least one* child hold a lamp. For each child that extra cost is `lit[c] - min(lit[c], below[c])`, which is 0 when a lamp is already the cheaper choice for that child. We add the smallest of these. A leaf has no child that could carry a lamp, so its `below` is impossible (a huge number).

At the root there is no parent to help, so the answer is `min(lit[root], below[root])`.

{{code: TR-02/lamps.teach.cpp region=solve}}

The trace table earlier in this section shows the three numbers for the running example. Town 5 has leaves 6 and 7 below it. Its `lit` value is 1 (the lamp at 5). Its `below` value is 2 (lamps at 6 and 7, so 5 is lit from below). Its `hungry` value is impossible, because both leaves would need a parent's lamp. The program was compared with a brute force that tries every subset of towns. The random inputs have 1 to 10 towns, three shapes and shuffled labels. The hand-made inputs include one town (1), two joined towns (1), lines of three (1), four (2) and five (2) towns, the nine towns of the running example (3), a full binary tree of seven towns (2), and a star with five leaves (1).

**Cost.** `O(n)`.

**Contest version.**

{{code: TR-02/lamps.contest.cpp region=snippet}}

### Where the picture breaks

> [!picture] Where the clipboards stop helping
> The picture of managers and clipboards explains the passes. It leaves out some details.
>
> | The picture says | What to remember |
> |---|---|
> | two clipboards are enough | for lamps you need three facts, and for harder problems more; the number of clipboards is the number of facts the parent needs |
> | the boss only reads the top | the answer is at the root only when the problem asks about the whole tree; counting problems may add something from every town |
> | managers report to one boss | trees have this shape; in a graph with cycles, two bosses can share a team and the clipboards no longer add up |
> | every team can be solved alone | true only because no road joins two different teams |
> | reading the clipboards is cheap | with a big number of facts per town (say `k`), the merge of two children can cost `k^2`, which the last section of this article controls |

### Mistakes and misconceptions

> [!watch] Choosing the town with the largest value first
> On a line of three towns with values 3, 4, 3, the greedy choice takes the 4 and blocks both neighbours, giving 4. The best is 6, from the two ends. The two clipboards find it: `take[1] = 3 + skip[2] = 3 + 3 = 6` when rooted at the end.

> [!watch] Adding the child's `skip` to the parent's `skip`
> With `skip[p] += skip[v]` the parent forgets that a child may be chosen when the parent is not. On two joined towns worth 5 and 9, rooted at the first, the answer comes out 5 instead of 9.

> [!watch] Adding the child's `take` to the parent's `take`
> With `take[p] += take[v]` the parent is chosen *together* with a child, which breaks the one rule of the problem. On the same two towns it prints 14 instead of 9.

> [!watch] Overflow
> With a star of four leaves, all worth `10^9`, the answer is `4 * 10^9`. A 32-bit `int` overflows at about `2.1 * 10^9`. Use `long long` for `take`, `skip` and the values.

> [!watch] Using the unweighted leaf rule on weighted towns
> On the line 1, 100, 1 the leaf rule takes both leaves for a total of 2. The best is 100 (the middle town). The rule works only when every town counts the same.

> [!watch] Matching roads in an arbitrary order
> On the line `1-2-3-4`, if you match the middle road `2-3` first, towns 1 and 4 are left alone and you end with 1 road. The best is 2. Matching from the bottom, where a free town is matched with its free parent, finds 2.

> [!watch] Confusing a vertex cover with a dominating set
> On a line of six towns the fewest towns that touch every road is 3, and the fewest lamps that light every town is 2 (towns 2 and 5). A cover must hold an end of *every* road. A lamp only has to be near every *town*. The two problems have different clipboards.

### Check yourself

**1. Predict.** The line `1-2-3-4-5` has all values 1. Rooted at town 1, what are `take` and `skip` for each town, and what is the answer?

<details class="answer">
<summary>Start from town 5 and work up</summary>

From the bottom: `take` is 1, 1, 2, 2, 3 for towns 5, 4, 3, 2, 1 and `skip` is 0, 1, 1, 2, 2. Check town 4: `take[4] = 1 + skip[5] = 1` and `skip[4] = max(1, 0) = 1`. At the root `max(3, 2) = 3`: towns 1, 3, 5.

</details>

**2. True or false.** On any tree, `size of the largest independent set + size of the largest matching = n`, where the independent set has no values (every town counts 1).

<details class="answer">
<summary>Think about covers</summary>

True. On a tree (and on every graph that can be coloured with two colours) the largest matching equals the smallest vertex cover, and the towns outside a cover form an independent set. So `independent + matching = n`. The run above shows it on 600 trees. On the running example: independent set 5 towns, matching 4 roads, `5 + 4 = 9`.

</details>

**3. Find the bug.** A program computes `skip[p] += skip[v]` and `take[p] += skip[v]`. What does it print for two joined towns worth 5 and 9, rooted at the first?

<details class="answer">
<summary>Track both numbers of town 1</summary>

At town 2, `take = 9`, `skip = 0`. At town 1, `take = 5 + 0 = 5` and `skip = 0 + 0 = 0`. The program prints `max(5, 0) = 5`. The right answer is 9: skip town 1 and take town 2. The bug is that `skip[p]` should add `max(take[v], skip[v])`.

</details>

**4. What changes if...** some values may be negative? Does the take/skip DP still work, and what does the answer mean?

<details class="answer">
<summary>Is the empty set allowed?</summary>

The DP still works. A town with a negative value is never worth taking, so `skip` wins at it. The answer is at least 0, because skipping everything is allowed. If the problem demands at least one chosen town, change the question: for an all-negative tree the answer is the largest single value, which the DP does not give directly.

</details>

**5. Compute by hand.** What is the fewest number of lamps for a line of five towns?

<details class="answer">
<summary>Put lamps on towns 2 and 4</summary>

Two. Town 2 lights 1, 2 and 3. Town 4 lights 3, 4 and 5. One lamp cannot light five towns on a line, since a lamp lights at most three. The brute force on the hand-made list agrees.

</details>

**6. Explain it back.** In three sentences, say why each town needs only two numbers for the independent-set problem, and why that is not enough for the lamp problem.

<details class="answer">
<summary>What does the parent need to know?</summary>

The parent needs to know only whether the child is chosen, because that is the only fact that affects the parent's choice. For lamps the parent also needs to know whether the child is already lit, because a lit child lets the parent have no lamp, and an unlit one forces a lamp at the parent. That is a third fact, so a third number.

</details>

### Change one thing

Raise the value of town 2 in the running example from 4 to 20. Predict first: will town 1 stay in the set? Which towns now sit in the best set, and what is the total?

The total jumps from 25 to 37. Town 1 and town 4 drop out, because town 2 blocks them. The new set is towns 2, 3, 6, 7 and 9: `20 + 3 + 5 + 3 + 6 = 37`. Town 4 is lost because it is a neighbour of the new favourite, and town 1 is lost for the same reason. Output of the check, from `learn/work/TR-02/demos/variations-03.py`:

```text
base (25, [1, 4, 6, 7, 9])
town2=20 (37, [2, 3, 6, 7, 9])
```

A single value can rearrange a whole set. A greedy rule that decides one town at a time cannot see this, and the two clipboards can.

### Variants and extensions

- **Forbid more than neighbours.** If towns at distance 2 may not both be chosen, record whether the *parent* and the *grandparent* are chosen. ERK's version of independent set does this with grandchildren.
- **Weighted matching.** Give every road a weight and keep two numbers: the best with the town free, and the best with it used.
- **Dominating set, weighted.** Use the same three numbers as the lamps, and add values instead of 1 for a lamp.
- **Count instead of maximise.** Replace `max` by a sum and `+` by a product to count independent sets, modulo a prime if the number is large. The structure stays the same.
- **Colourings and other constraints.** If each town takes one of `k` colours and neighbours must differ, keep `k` numbers per town, one per colour of the town.
- **Other hard problems on trees.** Choosing festival towns on a general map of roads, with cycles, is a hard problem. On a tree, many hard problems are easy for the same reason: a subtree touches the rest only through its top town. The tree knapsack of the last section shows what happens when the number of facts grows with the size of the subtree.

### What to practise next

- Write the take/skip DP without looking, for a tree you draw yourself, and compare it with a brute force on ten towns.
- Change the lamp problem so that a lamp lights only the town itself and its children, not its parent. Which numbers change?
- Continue with the next section: counting pairs of towns and paths that go through a given town.

### Quick recap

- Tree DP gives every town one number per *fact the parent needs*. For independent set that is two: taken or skipped.
- `take[p] += skip[v]` and `skip[p] += max(take[v], skip[v])`, processed children before parents.
- The proof is an induction from the leaves up, and it works because the subtrees of different children never touch.
- A vertex cover is the complement of an independent set. On a tree the smallest cover equals the largest matching, so independent set plus matching equals `n`.
- A maximum matching comes from a greedy walk from the bottom, matching a free town with its free parent.
- A dominating set needs three facts per town: lamp, lit from below, or hungry.

---
id: GR-05.06
title: "Maximum spanning tree"
level: L4
hard: false
prereqs: [GR-05.01, GR-05.04]
cues: ["maximum spanning tree", "maximum spanning forest", "largest total spanning tree", "sort descending Kruskal", "negate the weights", "stop at the first non-positive edge", "negative edges in a spanning tree", "difference between the largest and smallest spanning tree", "maximise a product of probabilities", "most reliable network", "widest path lies on the maximum spanning tree", "order of costs decides the tree", "monotone transformation of weights", "greedy on a matroid", "optional edges", "must span versus may skip"]
---

> [!story] The most profitable partnerships
> A firm can sign partnership deals between pairs of branches. Each deal has a profit, and some deals have a negative profit because of the fees. Two rules apply: the deals must not form a loop (a loop only creates a quarrel about who is in charge), and the firm wants the largest total profit. The usual wiring problem asked for the cheapest network; here the same skeleton asks for the best one. The answer comes from the same algorithm with the list turned upside down.

A **maximum spanning tree** is a spanning tree whose total is as large as possible. A **maximum spanning forest** is the largest total you can reach with any cycle-free set of roads, where some roads may be left out. Both use Kruskal with the sort reversed. The interesting part is what changes and what does not.

### The picture: the same list, read from the other end

> [!picture] A list read from the bottom
> The sorted shopping list of [[GR-05.01]] ran from the cheapest to the dearest. For the maximum tree read it from the dearest down.
>
> | In the partnership story | In the program |
> |---|---|
> | the best deal first | sort descending by the value |
> | sign a deal if it does not create a loop | `unite` succeeds: the ends are in different groups |
> | a deal with a loss | a road with a negative or zero value |
> | the firm may decline deals | forest version: stop at the first road that does not help |
> | the firm must connect every branch | tree version: keep going even through negative values |
> | the best deals are not the best total | the tree is the best cycle-free set, not only the best `n - 1` values |

![Two copies of the six-town graph. On the left the cheapest spanning tree, total eighteen. On the right the heaviest spanning tree, total thirty, with roads four to six, two to four, three to five, three to four and one to two.](img/maxtree.svg)

{{trace: GR-05/maxtree.trace.md}}

### The idea in plain words

**Negate the values.** The largest tree for values `w` is the smallest tree for values `-w`. The total of any tree under `-w` is the negative of its total under `w`, so the order of trees is exactly reversed. Anything you know about minimum trees carries over, with "cheapest" replaced by "dearest".

**The rules flip.** The cut rule becomes: the **heaviest** road across a cut is safe. The cycle rule becomes: the **lightest** road of a cycle can be left out. Kruskal with descending order is the cut rule, applied again and again.

**Spanning tree or forest?** If the problem says "connect all towns" and the graph is connected, the tree must have `n - 1` roads, even if the last ones have negative values: you pay the least loss that connects everything, and Kruskal in descending order does exactly that. If the problem says "choose any set of roads without a cycle", a road with a value that is zero or negative is never worth taking, so stop at the first one. The tree version has no `break`; the forest version has `if (w <= 0) break;`.

**The tree depends only on the order of the values.** Kruskal compares costs; it never adds them while choosing. So any change of the values that keeps their order (squaring positive values, taking a logarithm, adding the same number to all) gives the same tree. Only the total changes. This is why a "most reliable network" problem is a maximum spanning tree on the probabilities: the product of probabilities is largest when the sum of their logarithms is largest, and the logarithm keeps the order.

**Min and max together.** The difference between the best and the worst spanning tree is one run of each. E2 below asks exactly that.

**The widest path.** The best route between two towns, where "best" means the largest smallest capacity on the route, lies on the maximum spanning tree. That is the mirror of the minimax route on the minimum tree ([[GR-05.07]], and the narrowest bridge in [[DS-06.02]]).

### A tiny example by hand

Four towns: `1-2` has value 4, `2-3` has 1, `3-4` has 3, `1-4` has 2, `1-3` has 5.

**Maximum tree.** Sort descending: `1-3` (5), `1-2` (4), `3-4` (3), `1-4` (2), `2-3` (1).
1. `1-3`: different groups, take it. Total 5.
2. `1-2`: different groups, take it. Total 9.
3. `3-4`: town 4 is alone. Take it. Total 12. That is three roads.

The best tree has total 12. For comparison, the cheapest tree of the same graph had total 6, so the spread is 6.

**Forest with a negative road.** Now suppose road `2-3` has value `-1` and road `1-4` has value `0`, and the firm may skip deals. The three picks of 5, 4 and 3 still stand, and the total is 12. The roads with values 0 and `-1` are never needed here, because after three picks all four towns are already in one group.

**A second hand example: reliability.** Four links of a network each work with some probability. A message needs a connected backbone, and the backbone works only if every link in it works. For a triangle of towns with links of reliability 0.9, 0.5 and 0.99, which two links make the most reliable backbone? The product of two reliabilities is largest for the two largest values, 0.99 and 0.9, which gives 0.891. A third link would close a loop and add nothing. The tree came from comparing the numbers only. The product was never needed to choose, and it is needed only to report the final reliability, where adding logarithms is safer than multiplying.

### The precise version

**Tree version (graph connected, tree required).**
1. Sort the roads by value, largest first.
2. Run Kruskal: unite the ends of each road, add the value if the merge happened.
3. Stop at `n - 1` picks.

**Forest version (roads optional).** The same, but stop at the first road whose value is not positive.

{{code: GR-05/snippets.cpp region=max-forest}}

Rules to remember:

1. **Descending sort for the maximum.** Everything else is the same as Kruskal.
2. **Decide: tree or forest.** A required spanning tree uses negative roads if it must; a forest stops at zero.
3. **Zero is skipped in a forest.** A road with value 0 adds nothing; skipping it is safe and keeps the road count smaller.
4. **Use** `long long`. Totals of `10^9` values add up beyond 32 bits.
5. **Do not mix the order and the total.** The tree depends on the order only; compute the total from the original values.
6. **For a product, take logarithms or compare fractions.** Never multiply many probabilities in a `double` if the number of roads is large: the product underflows. The tree itself needs only the order.

### Why it works

**In one breath.** Negating all values turns a largest tree into a smallest tree, and for forests, taking a road with a positive value never hurts.

**Tree version.** For a spanning tree `T`, the total under `-w` is `-(total of T under w)`. So the tree that minimises the total under `-w` maximises it under `w`. Kruskal on `-w` reads the roads in increasing order of `-w`, which is decreasing order of `w`. So descending Kruskal is correct, by the proof of [[GR-05.01]].

**Forest version.** Keep only the roads with positive value; a forest that uses a road with a value of zero or less is not better than the same forest without it, because deleting the road keeps it a forest and does not lower the total. So the best forest lies inside the positive roads. Inside the positive roads, a larger forest is always better (every added road adds something positive), so the best forest is a spanning forest of the positive roads, and all spanning forests of a graph have the same number of roads. Among them, descending Kruskal picks the best, by the tree argument applied to each component.

**Check on the tiny example.** Three picks of `5`, `4`, `3` give 12. The forest rule would stop before values `2` and `1` anyway, because after three picks the four towns are one group.

### What it costs

The same as Kruskal: `O(m log m)` for the sort and `O(m α(n))` for the loop. For min and max together (E2) it is two passes over the same sorted array, one forward and one backward, so there is no second sort. Memory stays at `O(n + m)`, because the array is reused and only the union-find is reset between the two passes.

### Example problem E1: the best forest

> **Problem.** A list of `m` possible deals `a b w` between `n` branches is given. A deal has profit `w`, which may be negative or zero. Choose a set of deals that contains no cycle (a loop of deals is forbidden). Print the largest total profit you can get; choosing nothing is allowed and gives 0.
>
> Limits: `1 ≤ n ≤ 2 * 10^5`, `0 ≤ m ≤ 5 * 10^5`, `-10^9 ≤ w ≤ 10^9`.
>
> Example: `n = 5` with deals `1-2` (4), `2-3` (-2), `1-3` (3), `3-4` (5), `4-5` (-1), `3-5` (0) prints `12`. The deals `3-4` (5), `1-2` (4) and `1-3` (3) are acyclic and positive; every other deal is zero or negative.

**Plan.**
1. **Sort descending by profit.**
2. **Go down the list.** Stop at the first deal whose profit is zero or less.
3. **Take a deal** when its ends are in different groups; skip it when it would close a loop.
4. **Print the sum.** It is 0 if there is no positive deal.

{{code: GR-05/forest.teach.cpp region=solve}}

The program was compared with a brute force that tries every set of deals, keeps the sets without a cycle and takes the best total. The random inputs have 1 to 7 branches, 0 to 10 deals, and profits from a shifted range that is mostly positive in some cases and mostly negative in others (the shift is chosen at random from 0 to 7, applied to values 0 to 9). The hand-made inputs include one branch and no deals, two branches with a deal of negative profit (answer 0), two branches with a deal of profit 0, two parallel deals (the better one counts), one branch with a deal to itself (never taken), a triangle where one deal is negative, a triangle of equal deals plus a negative edge to a fourth branch, and a chain of three deals of profit `10^9` whose total needs 64 bits.

**Cost.** `O(m log m)`.

**Contest version.**

{{code: GR-05/forest.contest.cpp region=snippet}}

### Example problem E2: the spread of the spanning trees

> **Problem.** A connected network of `n` towns and `m` roads `a b w` is given. Among all spanning trees, let `H` be the largest total cost and `L` the smallest. Print `H - L`.
>
> Limits: `1 ≤ n ≤ 2 * 10^5`, `0 ≤ m ≤ 5 * 10^5`, `1 ≤ w ≤ 10^9`.
>
> Example: the six-town network from the traces prints `12`, since the cheapest tree costs 18 and the dearest costs 30.

**Plan.**
1. **Sort the roads ascending once.**
2. **Run Kruskal forwards** for the smallest total `L`.
3. **Run Kruskal backwards** over the same array (from the dearest road down) for `H`.
4. **Print** `H - L`.

{{code: GR-05/spread.teach.cpp region=solve}}

The program was compared with a brute force that tries every set of `n - 1` roads, keeps the spanning trees and records the largest and smallest totals. The random inputs have 1 to 6 towns, a random tree plus up to four extra roads, with costs from 1 to a bound between 1 and 9. The hand-made inputs include one town (0), two towns with one road (0), two towns with two parallel roads of costs 5 and 9 (4), a triangle of equal costs (0), a triangle with costs 1, 2, 3, a four-town ring with costs 9, 9, 9, 1 and a complete four-town graph with six different costs.

**Cost.** `O(m log m)`.

**Contest version.**

{{code: GR-05/spread.contest.cpp region=snippet}}

### Where the picture breaks

> [!picture] Where the upside-down list stops helping
> Reading the list from the other end explains the maximum tree. It leaves out some points.
>
> | The picture says | What to remember |
> |---|---|
> | the best deals first | in a forest, stop at the first non-positive deal; in a spanning tree, do not |
> | the best `n - 1` deals | the best set without loops, not the `n - 1` largest values |
> | negate and reuse | the negated values may be negative: the algorithm does not mind, but a Dijkstra-style algorithm would |
> | the maximum tree is the opposite of the minimum | the two trees can share roads, and often do |
> | any value works | for a product, the order of the values is enough to find the tree, but the total needs logarithms |
> | a longest path | a maximum spanning tree is not a longest-path tree; longest paths are hard on general graphs |

### Mistakes and misconceptions

> [!watch] Sorting in the usual direction
> For the values 4, 1, 3, 2, 5 the ascending order gives the smallest tree with 6 instead of the largest with 12. All else in the code is right, so the error is hard to see. Sort descending, or negate the values.

> [!watch] Taking roads with a negative value
> If the network need not be connected, a road of value −3 only lowers the total. A loop that takes every road between two groups adds it anyway. Stop at the first value of 0 or less. If all towns **must** be connected, you do have to take it.

> [!watch] Stopping early in a tree problem
> If the tree must span everything and some roads are negative, you may have to take negative roads to connect the last towns. A `break` on a non-positive value gives a forest, not a spanning tree.

> [!watch] Multiplying hundreds of probabilities
> `0.5` multiplied 1,100 times is 0 in a `double`. All trees then look equally good. For building the tree you only compare single probabilities. For the output, add logarithms.

> [!watch] Reading it as the longest path
> The largest tree has the total 12: the roads 5, 4 and 3. The way from 2 to 4 in it is only one of many. "Maximum" speaks about the sum of all roads, not about the length of a route. The longest simple path is a hard problem.

> [!watch] Sorting twice
> For "largest and smallest network" you sort ascending and later descending. That doubles the slowest step. One sorted list is enough: go through it from the front for the smallest, from the back for the largest, each time with a fresh union-find.

> [!watch] Printing the negated total
> You run the minimum method on `-w` and get -12. The answer is 12. In the sample somebody corrects this with `abs`, and then the program fails for negative values: a true total of -3 becomes 3. Turn the sign round exactly once, or add the original values.

### Check yourself

**1. The relation.** A graph has minimum spanning tree weight 20. All values are multiplied by `-1`. What is the weight of the new maximum spanning tree?

<details class="answer">
<summary>Show answer</summary>

`-20`. The maximum tree of the negated values is the same tree as the minimum tree of the originals, and its total is `-20`.

</details>

**2. Tree or forest?** Values are `5, 4, -3` and the graph is a triangle. What is the best spanning tree, and what is the best forest?

<details class="answer">
<summary>Show answer</summary>

Tree: it needs two roads, so `5 + 4 = 9`. Forest: also `5 + 4 = 9`, because the third road would close a cycle anyway.

</details>

**3. Forced negative.** Two towns are joined only by a road of value `-7`. Tree and forest answers?

<details class="answer">
<summary>Show answer</summary>

The spanning tree must use the road: `-7`. The forest may skip it: `0`.

</details>

**4. Same tree.** Two sets of values have the same order of the roads. Do they give the same maximum tree?

<details class="answer">
<summary>Show answer</summary>

Yes, for the same tie order. Kruskal only compares values; the totals differ.

</details>

**5. Probabilities.** Reliabilities 0.9, 0.5, 0.99 on a triangle. Which two roads form the most reliable tree?

<details class="answer">
<summary>Show answer</summary>

The roads with 0.99 and 0.9. The product 0.891 beats the other pairs (0.495 and 0.45).

</details>

**6. Spread.** When is the spread zero?

<details class="answer">
<summary>Show answer</summary>

When every spanning tree has the same total, for instance when all roads have equal costs, or when the graph is a tree already.

</details>

### Variants and extensions

- **Widest path.** The route whose smallest road is as large as possible lies on the maximum spanning tree ([[GR-05.07]]).
- **Minimise the maximum.** The minimum spanning tree also minimises its own largest road (the bottleneck tree).
- **Both bounds at once.** Compute `L` and `H`; the totals of other spanning trees can be anywhere between, not always every integer.
- **Products and logs.** Maximise the product of probabilities by sorting on the probability itself.
- **Two criteria.** If you maximise one value and break ties by another, sort by the pair.
- **The count of maximum trees.** Same as in [[GR-05.05]] with the order reversed.

### What to practise next

- Take the six-town network, negate the costs and verify that Kruskal returns the tree of the right-hand picture.
- Modify E1 so that the tree must span, and list what changes in the code.
- Continue with [[GR-05.07]]: the route with the smallest worst road.

### Quick recap

- A maximum spanning tree is the minimum spanning tree of the negated values: sort descending and run Kruskal.
- The cut rule flips to "heaviest across the cut"; the cycle rule flips to "lightest on the cycle".
- A required spanning tree uses negative roads if needed; an optional forest stops at the first road that is not positive.
- Only the order of the values decides the tree, so logs and powers of the values give the same tree.
- The spread between the largest and smallest tree is two Kruskal runs over one sorted array.
- Totals can exceed 32 bits; use `long long`.

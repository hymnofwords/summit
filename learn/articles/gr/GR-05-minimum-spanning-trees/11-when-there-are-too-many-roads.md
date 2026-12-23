---
id: GR-05.11
title: "Cheapest networks when there are too many roads"
level: L6
hard: false
prereqs: [GR-05.10, GR-05.03, BITS-03.03]
cues: ["XOR minimum spanning tree", "Manhattan minimum spanning tree", "complete graph with a cost formula", "cost of an edge is computed from the endpoints", "n up to 200000 and every pair is connected"]
---

> [!story] The network with 20 billion possible cables
> A company has 200,000 servers, each with a number. A cable between two servers costs the XOR of their numbers. All servers must be connected as cheaply as possible.
>
> Kruskal wants a sorted list of all cables. There are 20 billion of them, and you could not even store the list. But nobody gave you a list. You got a **formula**. That is far less information than 20 billion separate costs, and it means that most cables can be ruled out without looking at them.

### The picture

> [!picture] A town map with districts
> Sort the servers by the highest bit of their numbers. Those with a 0 form the west district, those with a 1 the east district. Every cable between the districts costs at least the value of this bit. Inside a district each cable is cheaper than that. So you build both districts first and then lay exactly one bridge.
>
> | On the map | In the program |
> |---|---|
> | the river between the districts | the current bit `b` |
> | building inside a district | the two recursive calls of `xorTree` |
> | the single bridge | `cheapest(…)`, the smallest XOR between the halves |
> | districts within districts | the next lower bit |

![Numbers split by their highest bit: one bridge joins the two halves](img/implicit.svg)

### The idea in plain words

In a graph with a cost formula you never look at all the edges. You look for a reason why most of them cannot matter. There are three such reasons, and each gives a method:

1. **Structure.** The costs fall into levels, and the tree must be built level by level. That is the XOR case.
2. **Few candidates.** Each vertex needs only its nearest neighbour in a few directions. That is the taxi distance.
3. **Borůvka with a data structure.** If you can answer "what is my cheapest edge to a vertex outside my group", you never need the list ([[GR-05.03]]).

All three rest on the cycle rule: in any cycle, the most expensive edge can be left out ([[GR-05.04]]).

### A tiny example by hand

The numbers 1, 2, 3, 4 and 5. In binary: `001 010 011 100 101`.

- Bit 2 splits them into {1, 2, 3} and {4, 5}.
- Inside {4, 5}: `4 ^ 5 = 1`. One cable with the cost 1.
- Inside {1, 2, 3}: bit 1 splits into {1} and {2, 3}. `2 ^ 3 = 1`. The bridge: `1 ^ 2 = 3`, `1 ^ 3 = 2`, so 2.
- The bridge over bit 2: the smallest XOR between {1, 2, 3} and {4, 5} is `1 ^ 5 = 4`.

Total: `1 + 1 + 2 + 4 = 8`.

> [!pause] Why is there only one bridge per split?
>
> <details class="answer">
> <summary>Answer</summary>
>
> Suppose there were two bridges. Remove one. The network falls into two parts, and at least one district is torn. Then you can join it again inside the district. That cable is cheaper, since it does not contain the bit `b`. So two bridges are never best.
>
> </details>

### The precise version

Sort the numbers. `xorTree(l, r, b)` handles a range of numbers that agree on all bits above `b`. In the sorted range, all numbers with bit `b = 0` come first. The function finds the border, solves both parts and adds the cheapest bridge, if both parts are non-empty.

`cheapest` gets two ranges and looks for the smallest XOR between them. For the current bit it tries to stay on the same side in both ranges: zeros with zeros, ones with ones. Only if neither is possible does it pay the bit.

{{code: GR-05/implicit.main.cpp region=xor}}

Equal numbers end with `b < 0`. Their cables cost 0, so nothing has to be added.

### Why it works

**The levels.** Kruskal processes cables in order of cost. All cables inside a district are cheaper than `2^b`, all bridges cost at least `2^b`. So Kruskal finishes the districts before it touches a bridge. When it reaches the bridges, there are two groups, and the first bridge joins them.

**The bridge search.** If some pair agrees on bit `b`, then any such pair is cheaper than every pair that differs on it. So the search never pays a bit if it can avoid it.

**In one breath.** Highest bit first: everything inside is cheaper than anything across.

### What it costs

`cheapest` walks down two sorted ranges like two tries at the same time. Its number of steps is at most a constant times the size of the smaller range times the remaining bits. Over all levels, each number belongs to a searched range at most 30 times. So the total is `O(n log² V)` in the worst case and far less in practice. Sorting is `O(n log n)`. The recursion is only 30 deep per function.

### Example problem E1: taxi distances

> **Problem.** `n` towns lie on a grid. A road between two towns costs `|dx| + |dy|`. Find the cost of the cheapest network.
>
> Limits: `n ≤ 2 · 10^5`.
>
> Example: `(0,0) (2,2) (3,10) (5,2) (7,0)` gives 20.

**From first reading to a plan.** Look at one town `P` and at the slice of 45 degrees to its upper right in which `dx ≥ dy ≥ 0`. Let `A` and `B` be two towns in the slice, `A` nearer to `P` than `B`. Then the taxi distance from `A` to `B` is smaller than the one from `P` to `B`. So in the triangle `P, A, B`, the road `PB` is the most expensive one, and the cycle rule removes it.

So `P` needs only **one** road per slice: to the nearest town in it. There are eight slices. A road seen from both ends is the same road, so four directions suffice. That leaves at most `4n` candidate roads. Kruskal does the rest.

**Finding the nearest town per slice.** Sort the towns by `x + y`. Keep the towns that are still waiting for a partner in a map ordered by `y`. When a new town arrives, it takes all waiting towns whose slice contains it and removes them, since the first partner in this order is the nearest. For the other slices, swap the axes and mirror, and run the same code.

{{code: GR-05/implicit.main.cpp region=taxi}}

> [!pause] Why does the first arrival win?
>
> <details class="answer">
> <summary>Answer</summary>
>
> Inside the slice, the taxi distance from `P` to a town is `(x + y)` of the town minus `(x + y)` of `P`. The towns arrive in order of `x + y`. So the first one in the slice is the nearest.
>
> </details>

### A second example: costs from a small formula

Some formulas give the tree away by themselves.

- **Cost `a[i] + a[j]`.** Every road should have the cheapest vertex as one end. The answer is a star around the minimum: `sum + (n - 2) · min`. If a few special roads have a discount, add them to the star's roads and run Kruskal over the small list.
- **Cost `|a[i] - a[j]|`.** Sort and join neighbours. The total is maximum minus minimum.
- **Cost `min(|dx|, |dy|)`.** Only neighbours in the order by `x` and neighbours in the order by `y` matter: `2n` candidates.
- **Cost `gcd(i, j)`, largest total.** Go through the possible values `g` from large to small, and join the multiples of `g`. Over all `g`, that is a harmonic sum of candidates.

Each time the argument is a triangle: if a third vertex lies "between" two others, the long side is not needed.

### Borůvka with a question

What if no simple argument exists? In each of the at most `log n` rounds, Borůvka asks for the cheapest edge of each group to the outside. If a data structure can answer "the best partner for `v`, but not from group `g`", you are done. For XOR costs, a trie with group marks does it. For costs of the form `a[i] + b[j]` it is enough to keep the best value and the best value from a **different** group.

This last trick, "the best and the best of another colour", is worth remembering on its own. It replaces a deletion by one more number.

### Where the picture breaks

> [!picture] Where the districts mislead
>
> | The picture suggests | What is true |
> |---|---|
> | any formula splits into districts | XOR does so because the highest bit outweighs all lower ones; for `a + b` there is no such split |
> | the nearest neighbour alone is enough | joining everybody to their nearest one leaves several groups; the taxi case needs one per slice |
> | the candidate list is the tree | it only contains a cheapest tree; Kruskal must still choose |

### Mistakes and misconceptions

> [!watch] Joining each town only to its nearest one
> Towns at 0, 1, 100 and 101: the nearest of 0 is 1, that of 100 is 101. Two pairs arise, and nothing joins them. The nearest neighbour gives **some** roads of the network, not all. Repeat the step with whole groups, as in [[GR-05.03]].

> [!watch] Not sorting before the XOR recursion
> The border between bit 0 and bit 1 is found by binary search. That needs sorted numbers.

> [!watch] Finding the bridge by comparing everything
> With 100,000 numbers on each side the first split needs 10^10 comparisons. Walk through the shorter half, and look up the best partner in a trie of the other half: about 30 steps for each number.

> [!watch] Forgetting ties in the taxi sweep
> Two towns at the same place have the distance 0 and must become candidates. The conditions in the sweep must allow `dx = dy = 0`.

> [!watch] Overflow in the total
> 200,000 roads with a cost of up to `10^9` add up to `2 · 10^14`.

> [!watch] Applying the slices to straight-line distance
> For Euclidean distance the slices must be 60 degrees at most, and the usual method is the Delaunay triangulation ([[GEO-04.05]]).

> [!watch] Rebuilding a trie in every round
> For Borůvka with a trie, keep one trie and mark each node with "all from one group" or "mixed". Rebuilding it per group costs a factor.

### Check yourself

**1. Compute by hand.** The XOR network of 0, 1, 2 and 3.

<details class="answer">
<summary>Answer</summary>

`0^1 = 1`, `2^3 = 1`, and the bridge costs 2, for example `0^2`. The total is 4.

</details>

**2. Predict.** All numbers are equal. What is the cost?

<details class="answer">
<summary>Answer</summary>

0. Equal numbers have the XOR 0, so all cables are free.

</details>

**3. True or false.** The bridge between two districts always joins the largest number of the west with the smallest number of the east.

<details class="answer">
<summary>Answer</summary>

False. For {1, 2, 3} and {4, 5} that would be `3 ^ 4 = 7`. The best is `1 ^ 5 = 4`. XOR does not follow the order of the numbers.

</details>

**4. Find the bug.** For the taxi network someone uses only the slice to the upper right and three rotations by 90 degrees.

<details class="answer">
<summary>Answer</summary>

Slices of 45 degrees have eight directions. Four rotations of one slice leave gaps. In half of all directions no candidate is found. The turns must also include the mirrored slice.

</details>

**5. Explain it back.** Which rule allows you to drop a road without ever computing its cost?

<details class="answer">
<summary>Answer</summary>

The cycle rule. If the road is the longest side of some triangle, a cheapest network without it exists.

</details>

**6. What changes if.** the most expensive XOR network is wanted?

<details class="answer">
<summary>Answer</summary>

Now bridges are wanted, and the levels turn round. Use Borůvka with a trie that looks for the largest XOR outside the own group.

</details>

**7. Estimate.** How many candidate roads does the taxi method hand to Kruskal for `n = 200,000`?

<details class="answer">
<summary>Answer</summary>

At most 800,000. Sorting them is the most expensive step.

</details>

### Change one thing

A cable costs `(a[i] ^ a[j]) + 5` now. Predict how the answer changes.

Every network has exactly `n - 1` cables, so each costs the same 5 more. The best network stays the same, and the total grows by `5(n - 1)`. A constant per edge never changes which tree is best.

### Quick recap

- A cost formula means: find a reason why most roads can be ignored.
- XOR: split by the highest bit, solve both halves, add the single cheapest bridge.
- Taxi distance: one nearest town per slice of 45 degrees, at most `4n` candidates, then Kruskal.
- Simple formulas often give a star or a chain.
- Without such a reason, use Borůvka and ask a data structure for the best partner outside the group.

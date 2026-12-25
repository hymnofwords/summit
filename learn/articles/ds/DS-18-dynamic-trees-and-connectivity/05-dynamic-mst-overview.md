---
id: DS-18.05
title: "Dynamic MST (overview)"
level: L7
hard: true
prereqs: [DS-18.04]
cues: ["dynamic minimum spanning tree", "edges added one by one, report MST weight", "incremental MST", "offline MST with weight changes", "contraction and reduction"]
---

> [!story] Offers keep arriving
> A council plans cable between 100,000 buildings. Contractors send offers one at a time. After each offer the mayor wants the new cheapest total.
>
> Sorting all offers again after each one is far too slow.

A **minimum spanning forest** is the cheapest set of edges that connects all it can. "Dynamic" means the edges change while you keep the answer. There are two cases. Edges only arrive, which is short. Or weights also rise and edges vanish, which needs more care. This lesson is an overview with tested code for both, the second one offline. No book source covers them here.

### The picture: one seat at each table

> [!picture] A club with a fixed number of seats
> The forest has one seat per needed connection. A newcomer who closes a loop competes with the members on that loop. The most expensive leaves.
>
> | In the club | In the graph |
> |---|---|
> | a member | a forest edge |
> | the fee a member asks | the weight |
> | a newcomer who fills a gap | an edge joining two trees |
> | a newcomer who doubles a role | an edge closing a loop |
> | the dearest on that loop leaves | cut the path maximum |

**Where the picture breaks.** A club may rehire. In the arriving-only case an edge that lost never returns, because later offers only add cheaper routes.

### A second picture: a ledger of certainties

> [!picture] Settled business
> Before solving a week of changes, the clerk files away what cannot change.
>
> | At the desk | In the offline method |
> |---|---|
> | lines that may be edited this week | edges that change in this time range |
> | lines certainly in the total | contract them and add their weight |
> | lines certainly out | delete them |
> | the short page left over | a graph of size about the number of changes |

**Where the picture breaks.** The clerk's certainties hold for one time range only. Each half of the range files more.

### Part 1: edges only arrive

The rule: if the new edge joins two trees, take it. Otherwise find the dearest edge on the path between its ends. If the new one is cheaper, swap. This is [[DS-18.04]] with weights in place of death times, and no removals.

![A four-cycle where a new road of cost 5 replaces the road of cost 9.](img/05.svg)

> [!pause] Predict
> Roads arrive: 1-2 cost 7, 2-3 cost 4, 3-4 cost 9, then 1-3 cost 8. Is the fourth road used?
>
> <details class="answer">
> <summary>Look at its loop only</summary>
>
> No. Its loop goes through costs 7 and 4. The dearest of those is 7, which is cheaper than 8.
>
> </details>

{{trace: DS-18/05.trace.md}}

The last two rows each throw out the dearest edge of their loop. The road of cost 7 leaves last.

{{code: DS-18/mst.hpp region=add}}

The function `bottleneck` comes free. The **bottleneck** between u and v is the smallest possible value of the largest edge on a route. A minimum spanning forest achieves it, so it is the path maximum.

#### Why the swap is right

**Cycle rule.** An edge that is a heaviest edge on some cycle can be left out of some minimum spanning forest. Swap it for another edge of that cycle which reconnects the two halves; the total cannot rise.

**Claim.** After each arrival the kept forest is a minimum spanning forest of all edges so far. **Base:** no edges. **Step:** an edge dropped earlier was the dearest on a cycle that still exists, so it stays dropped. Among the kept edges and the new one, there is at most one cycle. Removing its dearest edge leaves a minimum forest by the cycle rule. ∎

Each arrival is a fixed number of link-cut operations: O(log(n + m)) amortised. A release build handled 200,000 random offers on 100,000 buildings in about 1.23 seconds here.

### Part 2: weights change, offline

Now a change may make a forest edge dear, and the replacement could be any edge. The cycle rule alone does not find it. If all changes are known ahead, divide the time range in two and shrink the graph before each half.

For a range of changes, call an edge **moving** if it changes somewhere inside the range, and **still** otherwise.

1. **Contract.** Pretend every moving edge is free. Build the forest. A still edge that is chosen even so is in the answer for every moment of the range. Add its weight to a base total and merge its ends into one vertex.
2. **Reduce.** Pretend every moving edge is absent. Build the forest from the still edges. A still edge rejected even so is the dearest on a cycle of still edges. Delete it.
3. **Recurse** on each half of the range with the small graph. At a single change, run Kruskal.

{{code: DS-18/dynmst.hpp region=solve}}

#### One shrink by hand

Four vertices and five edges: 1-2 costs 3, 2-3 costs 5, 3-4 costs 4, 1-4 costs 9 and 1-3 costs 8. During some range only the edge 2-3 changes.

| Step | What Kruskal sees | Result |
|---|---|---|
| contract | 2-3 free, then 3, 4, 8, 9 | the edges of cost 3 and 4 are chosen anyway; base 7 |
| merge | vertices 1 and 2 become one, so do 3 and 4 | two vertices |
| reduce | still edges of cost 8 and 9, without 2-3 | 8 is kept, 9 is deleted |
| left | the edges 1-3 (8) and 2-3 (moving) | answer = 7 + min(weight of 2-3, 8) |

With weight 5 the total is 12. With weight 20 it is 15. The brute force agrees on both.

> [!pause] Why may the edge of cost 9 be deleted for good in this range?
>
> <details class="answer">
> <summary>Find its cheaper route</summary>
>
> The route 1, 2 then 3, 4 with the edge of cost 8 uses only still edges, all cheaper than 9. It exists at every moment of the range.
>
> </details>

#### Why the small graph is small

After step 1, the merged vertices are held together only by moving edges. With k moving edges, a connected graph has at most k + 1 of them left. Vertices with no edge are dropped. After step 2, the still edges form a forest, so there are fewer of them than vertices. Both counts are O(k), where k is the number of changes in the range. So deep levels are tiny.

#### Why it is safe

Each rule holds for **every** choice of moving weights. A still edge picked when moving edges cost nothing faces the hardest competition it can ever face. A still edge rejected when they are absent has a cheaper route through still edges alone, at all times in the range. A half of the range has no more moving edges than the whole, so it can apply the rules again.

A deletion is a change to a very large weight. An insertion is a change from that weight. So weight changes cover both.

### What it costs

The first call sorts all m edges. Deeper calls work on graphs whose size follows the number of changes. The total is about O(m log m + q log² q). A release build ran 50,000 changes on 20,000 vertices and 50,000 edges in well under a second here.

**Fully online** dynamic spanning forests exist. Holm, de Lichtenberg and Thorup give O(log⁴ n) amortised time per update. They are research-grade structures, outside contest practice.

### Worked example: three edges, one rises

Edges 1-2, 2-3 and 1-3 with weights 1, 2, 3. The total is 3. Raise edge 1-2 to 10. The other two now win and the total is 5. Lower it to 0 and the total is 2. In a range where only edge 1-2 moves, making it free still keeps 2-3. So 2-3 is contracted once and for all.

### Example problem E1: cheapest cable so far

> Offers arrive. After each, print the cheapest total for connecting everything connectable. Some lines ask for the smallest possible most-expensive cable between two buildings.

**First attempt.** Kruskal after each offer: q sorts of up to q edges.

**The observation.** Only one edge of the old answer can be pushed out by one new edge. So keep the answer and repair it.

The fifth practice task is this problem.

### Worked example: five offers

Offers arrive for four buildings. After each, the cheapest total:

| offer | what happens | total |
|:---|:---|:---:|
| 1-2 for 7 | joins two trees | 7 |
| 2-3 for 4 | joins two trees | 11 |
| 1-3 for 5 | loop with 7 and 4; the 7 leaves | 9 |
| 3-4 for 6 | joins two trees | 15 |
| 1-4 for 3 | loop with 5 and 6; the 6 leaves | 12 |

Check with Kruskal at the end: 3, 4 and 5 join everything, and that is 12. ✓ The most expensive cable on the way from 1 to 4 is 3, and from 2 to 4 it is 5.

### Worked example: how a large graph becomes tiny

A graph has 1,000 vertices and 50,000 edges. In a period 8 edges change their weights, and all the others are fixed. After each change the total is wanted. How much of the graph really matters?

**First question: what is certainly in?** Set the 8 edges to "minus infinity" and compute the forest. It contains at most these 8 and at least 991 others. Those 991 are chosen even in the worst case for them. So they are chosen always. Merge their ends. At most 9 vertices remain.

**Second question: what is certainly out?** Set the 8 edges to "plus infinity" and compute the forest on the 9 vertices. It has at most 8 fixed edges. All other fixed edges lose even in the best case for them. So delete them.

What remains are 9 vertices and at most 16 edges, in place of 1,000 and 50,000. The size depends only on the number of changes. Halve the period, do the same again, and after `log q` levels there is one change left with two vertices.

### Mistakes and misconceptions

> [!watch] Swapping without comparing
> Offer 5-1 cost -6, then 1-5 cost 4. Always swapping changes the total from -6 to 4.

> [!watch] Forgetting to subtract the removed weight
> Offer 2-1 cost 2, then cost -2. The total printed was 0 where -2 is right.

> [!watch] Counting a swap as a merge
> Two buildings are joined by a cable of cost 5: one group. Then an offer of cost 3 arrives and replaces it. If the code lowers the group count at each link, it now says 0 groups. The swap cut one edge and added one. Lower the count only if the ends were in **different** trees.

> [!watch] Storing values on vertices too
> All weights are negative, for example −5 for a paid offer, and the vertices have the value 0. The path maximum is then a **vertex**, and there is no edge to cut. With positive weights the mistake stays hidden. Give each vertex the lowest possible value, here `INT_MIN`.

> [!watch] Forgetting the base total offline
> Contracted edges vanish from the graph but not from the answer. One run printed 2 then 0 where 5 then 3 is right.

> [!watch] Contracting without making moving edges free
> Then an edge is called certain although a cheaper moving edge could replace it later. The same run printed 7 and 7.

> [!watch] Reducing with moving edges present
> A still edge can lose to a moving edge now and win later. On one three-vertex run the second total was 17 instead of -9.

### Check yourself

**1. Predict.** A new edge is a loop at one vertex. What happens?

<details class="answer">
<summary>It joins nothing</summary>

It is ignored, whatever its weight, when weights only arrive.

</details>

**2. True or false.** A negative new edge is always taken.

<details class="answer">
<summary>Compare with its loop</summary>

False. If all edges on the path between its ends are cheaper still, it is not used.

</details>

**3. Compute.** Path weights 3, 8, 5 and a new edge of 6. New total change?

<details class="answer">
<summary>Swap the dearest</summary>

Remove 8 and add 6, so the total drops by 2.

</details>

**4. What changes if** you want the maximum spanning forest?

<details class="answer">
<summary>Negate</summary>

Change the sign of every weight, run the same program, and change the sign of the total.

</details>

**5. Find the reason.** Why can a rejected offer be forgotten in Part 1 but not after a weight rise?

<details class="answer">
<summary>Does its cycle stay?</summary>

In Part 1 cycles only get cheaper. After a rise, the edges that beat it may no longer beat it.

</details>

**6. Which method?** Edges are deleted, and each query depends on the previous answer.

<details class="answer">
<summary>Not offline</summary>

The divide and conquer cannot be used. Check whether the limits allow recomputing, or whether only one direction of change occurs.

</details>

**7. Explain it back.** Why does the graph shrink with the time range?

<details class="answer">
<summary>Few moving edges</summary>

Few changes leave few undecided places. Everything else is settled by contraction or deletion.

</details>

**Change one thing.** Allow only weight **decreases**. Predict. Each decrease is an arriving edge with the new weight, so Part 1 handles it online.

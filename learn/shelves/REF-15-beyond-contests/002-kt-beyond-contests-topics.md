---
id: REF-15.002
title: "Kleinberg and Tardos beyond contests: near-best answers, local search, PSPACE, networks"
level: L8
book: KT
pages: [1, 1]
---

> [!pause] Not needed for contests
> This card explains what one does when an exact answer costs too much, and what lies beyond NP. A few ideas (rounding, random choice, proofs with averages) are useful in contests as well.

*Algorithm Design* asks an honest question again and again: "How good is a simple rule, compared with the best answer that I do not know?" The trick is always the same. You find a **bound** for the unknown best answer and compare your rule with the bound.

> [!picture] Judging a runner without knowing the world record
> You know the distance and how fast a human heart can work. That gives a limit for any runner.
>
> | Runner | Approximation |
> |---|---|
> | Your time | What your rule reaches |
> | The unknown record | The best answer |
> | A limit that no one can beat | The bound |
> | "At most twice the limit" | "So at most twice the best" |

### Sharing out jobs

Jobs with lengths go to `m` machines. The latest finish should be early. Rule: give the next job to the machine with the least load.

Two bounds for the best answer `T`: `T ≥ (sum of all jobs) / m`, and `T ≥ longest job`. Look at the machine that finishes last, and at its last job `j`. Before `j` it had the least load, so at most the average, so at most `T`. And `j` itself is at most `T`. Together at most `2T`.

**Worked example.** Three machines, jobs 1, 1, 1, 1, 1, 1, 3 in this order. After six jobs each machine has 2. The 3 comes on top: 5. The best answer is 3: the long job alone, three short ones on each other machine. If you sort first, longest job first, you get exactly 3. Sorting lowers the guarantee to 4/3. It is still not always the best: for 5, 5, 4, 4, 3, 3, 3 sorting gives 11, while 9 is possible (5 + 4, 5 + 4, 3 + 3 + 3).

### Choosing centres

Place `k` fire stations so that the longest way from any town to its station is short. Rule: start anywhere; then always choose the town **furthest** from all stations so far. The result is at most twice the best. Reason: if some town were further than `2r` from all stations, there would be `k + 1` towns, each more than `2r` apart. With the best radius `r`, two of them would share a station, and by the triangle inequality they would be at most `2r` apart. Contradiction.

On a line with towns 0, 1, 2, 10, 11, 12 and `k = 2`, starting at 0: the furthest is 12. Radius 2. The best is 1, with stations 1 and 11.

### Knapsack, rounded

The table over values takes about `n² · v_max` steps. If values are huge, round them: divide by `b = ε · v_max / n` and round up. Now the values are at most about `n/ε`, and the table is small. Each item loses at most `b`, all together at most `ε · v_max`, which is at most an `ε` part of the best answer. So you may choose your own accuracy: `ε = 0.01` costs ten times as much as `ε = 0.1`. Such a scheme is called an **FPTAS**.

### Tossing coins on purpose

**Contention.** `n` computers want one line. If two send at the same time, both fail. They cannot talk to each other. Rule: each sends with probability `1/n` in every round. One given computer succeeds in a round with probability `(1/n)(1 − 1/n)^(n − 1) ≥ 1/(e·n)`. After about `2e·n·ln n` rounds all have succeeded, with probability at least `1 − 1/n`. For 100 computers that is about 2,500 rounds.

**MAX 3-SAT.** A rule such as "`x` or not `y` or `z`" fails for only one of eight assignments. A random assignment satisfies it with probability 7/8. By linearity, ⅞ of all rules hold on average. So an assignment that reaches ⅞ **exists**. An average proves existence: you know this argument from [[PRB-02.01]].

**Random caching.** Mark each page when it is used. If space is needed, throw out a random unmarked page. When all are marked, remove all marks. This is `O(log k)`-competitive for `k` places. Every rule without chance can be forced to be `k` times worse.

**Packets in a network.** Many packets, each with a fixed path, share edges that carry one packet per step. If all start at once, they block each other at the same places. Let each wait a random time first. Then the traffic spreads out, and with high probability the total time stays close to (longest path + busiest edge), up to a logarithm.

### Local search: improve until nothing helps

Start with any answer. Change one small thing if it helps. Stop when no single change helps.

**Hopfield networks.** Each vertex shows +1 or −1. An edge with negative weight wants equal signs, one with positive weight wants different signs. Rule: flip any vertex whose neighbours pull more strongly for the other sign. Does it ever end? Take the total weight of the satisfied edges. Each flip raises it, and it cannot rise for ever. That is a **potential** ([[MTH-04.07]]).

**Largest cut.** The same rule with all weights positive: move a vertex to the other side if more than half of its edge weight stays inside its side. At the end, at least half of each vertex's weight crosses. So at least half of **all** weight crosses, and the best cannot be more than all of it. Guarantee: ½.

**Best answers of players.** Several drivers choose routes and share the cost of a road. Each changes the route if it gets cheaper. This also ends, by a potential, but the result can be worse than what a planner would have chosen.

### Beyond NP

NP: a "yes" has a short proof that is easy to check. **co-NP**: a "no" has one. "This formula is true for all assignments" lies in co-NP: a counterexample refutes it. Problems in both classes are usually easy in the end, such as flows: a flow proves "at least", a cut proves "at most".

**PSPACE** contains everything that needs little memory, no matter how long it takes. The typical problem is a game: "Is there a move for me, so that for every answer there is a move for me, so that …?" Such chains of "there is" and "for all" have, as far as anyone knows, no short proof: you would need an answer to every reply.

**Worked example.** `∃x ∀y ∃z: (x ∨ y ∨ z) ∧ (x ∨ y ∨ ¬z) ∧ (¬x ∨ ¬y ∨ z)`. Choose `x = 1`: the first two hold. For `y = 0` the third holds too. For `y = 1` choose `z = 1`. So the formula is true. The recursion needs only the current branch in memory: `n` levels deep, although it may visit `2ⁿ` leaves.

### Two classics about networks

**Distance vectors.** Each router knows only its neighbours' tables. It computes `d(v) = min over neighbours w of (cost to w + d(w))`: Bellman–Ford, spread over many machines ([[GR-04.03]]). If a line breaks, bad news travels slowly: two routers can each believe that the way leads through the other, and count up and up. So real systems send whole paths, not only lengths.

**Flow with scaling.** Look only for paths with at least `Δ` free, starting with a large power of two, and halve `Δ` when none are left. That needs `O(m · log C)` paths for capacities up to `C`, instead of up to `C` many.

**Cutting a picture.** Which pixels belong to the foreground? Each pixel has a value for "front" and one for "back", and neighbours with different labels cost a penalty. That is exactly a minimum cut ([[GR-13.04]]): source = front, sink = back, neighbours joined with the penalty.

**Circular arcs.** Colour arcs on a ring so that overlapping arcs differ. On a line, greedy does it. On a ring it is hard in general. For few colours `k`, cut the ring open and carry along all ways to colour the arcs at the cut: about `k!` states.

**1. Understanding.** Why does the proof for sharing jobs need two bounds?

<details class="answer">
<summary>Answer</summary>

Each alone is too weak. With one huge job the average is small. With many tiny jobs the longest job is small. The last machine's load splits into "before the last job" (first bound) and "the last job" (second bound).

</details>

> [!watch] Reading "at most twice the best" as "usually twice the best"
> The factor is the worst case. On typical data the simple rules are often within a few percent. The guarantee tells you what can never happen.

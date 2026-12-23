---
id: GR-13.03
title: "Flows with lower bounds and circulations with demands"
level: L7
hard: false
prereqs: [GR-13.02]
cues: ["lower bounds flow", "circulation with demands", "feasible circulation", "demand and supply", "supersource"]
---

> [!story] The water rota
> In a system of pipes, water goes round and round. Each pipe has a maximum. Some also have a **minimum**: if less flows through them, they freeze. The engineer must find amounts for all pipes so that every junction passes on exactly what it receives.
>
> A normal flow algorithm can keep to a maximum. It has no idea of a minimum; it may leave any pipe empty. The engineer's way out: on paper, send the minimum through every pipe at once. Now some junctions receive too much and others too little. Repair only that.

### The picture: pay the minimum first, then balance the books

> [!picture] Forced water first
> After the forced part is fixed, what remains is an ordinary flow problem.
>
> | In the water system | In the program |
> |---|---|
> | the minimum of a pipe | the lower bound `lo` |
> | the space above the minimum | the capacity `hi − lo` |
> | a junction with too much forced water | positive excess: the super source feeds it |
> | a junction with too little | negative excess: it drains into the super sink |
> | all books balanced | the extra flow fills every arc of the super source |

![The circulation is possible exactly when every arc from the super source is filled](img/bounds.svg)

### The idea in plain words

Split the flow on each edge into a forced part `lo` and an optional part between 0 and `hi − lo`. The forced part is known, so its effect on each vertex is known: some get a surplus, some a shortage. The optional part must carry each surplus to a shortage. Whether that is possible is a plain maximum flow question.

A **circulation** is a flow without a source or a sink: at every vertex, as much comes in as goes out.

### A tiny example by hand

Start with a single edge:

{{trace: GR-13/bounds.trace.md}}

One unit must flow from 0 to 1. So vertex 1 has one unit too many and vertex 0 one too few, and one optional unit is left on the edge.

Now a complete example with three junctions:

| edge | minimum | maximum |
|:---:|:---:|:---:|
| 0 to 1 | 1 | 3 |
| 1 to 2 | 2 | 4 |
| 2 to 0 | 0 | 3 |
| 0 to 2 | 1 | 1 |

> [!pause] Predict first
> Send every minimum. Which junctions have a surplus?
>
> <details class="answer">
> <summary>Answer</summary>
>
> Junction 0 receives 0 and sends `1 + 1 = 2`: shortage 2. Junction 1 receives 1 and sends 2: shortage 1. Junction 2 receives `2 + 1 = 3` and sends 0: surplus 3.
>
> </details>

The optional part must carry 3 units from junction 2 to junctions 0 (two units) and 1 (one unit). The free space is 2 on 0 to 1, 2 on 1 to 2, 3 on 2 to 0, and 0 on 0 to 2. Send 3 units from 2 to 0. Two stay there, and one goes on from 0 to 1.

Add the forced parts: 0 to 1 carries `1 + 1 = 2`, 1 to 2 carries 2, 2 to 0 carries 3, 0 to 2 carries 1. Check junction 0: 3 in, `2 + 1` out. Junction 1: 2 in, 2 out. Junction 2: `2 + 1` in, 3 out. ✓ The program returns the same numbers.

### The precise version

Given edges with bounds `lo ≤ hi`:

1. For each edge `u → v`, add an arc with capacity `hi − lo`. Set `excess[v] += lo` and `excess[u] −= lo`.
2. Add a super source `S` and a super sink `T`.
3. For each vertex with positive excess, add an arc from `S` with that capacity. For each one with negative excess, add an arc to `T` with the size of the shortage.
4. Compute a maximum flow from `S` to `T`.
5. If it fills all arcs out of `S`, a circulation exists. The flow on an edge is `lo` plus the flow on its arc. Otherwise there is none.

{{code: GR-13/bounds.teach.cpp region=solve}}

The `Dinic` structure is the one from [[GR-10]]. The new part is the function `circulation`. The flow on arc `id` is read as the capacity of its reverse arc, `a[id ^ 1].cap`, since that starts at 0 and grows with every unit sent.

Notice that all forced amounts at a vertex are added up **before** any arc to `S` or `T` is drawn. A surplus from one edge and a shortage from another cancel at the vertex.

### Why it works

**In one breath.** The forced parts are the same in every solution, so only the rest has to be found, and the rest is a flow that settles all debts.

**From a circulation to a full flow.** Suppose `f` is a circulation within the bounds. Put `g = f − lo` on each arc. Then `0 ≤ g ≤ hi − lo`. At a vertex, `f` is balanced, so `g` brings in less than it takes out by exactly the excess of the forced parts. The super source supplies this difference where it is positive, and the super sink takes it where it is negative. All arcs from `S` are full.

**From a full flow to a circulation.** Suppose all arcs from `S` are full. The surpluses and shortages have the same total, because every `lo` is added once and subtracted once. So all arcs into `T` are full too. Now add `lo` back on every edge. At each vertex the forced imbalance and the flow from `S` or to `T` cancel exactly. The result is balanced and lies between `lo` and `hi`.

**Whole numbers.** If all bounds are integers, the maximum flow can be chosen with integers, and so can the circulation.

**Check on the tiny example.** The surpluses total 3, the shortages `2 + 1 = 3`. ✓

### What it costs

One maximum flow on `n + 2` vertices and at most `m + n` arcs. The preparation is linear.

### Three common variations

**Demands at vertices.** A factory supplies 5 and a shop needs 5. That is an excess that is given and not forced: add it to `excess` before step 3. Kleinberg and Tardos start from demands and treat lower bounds as a second step [[book:KT:404|(p. 378 printed)]]. A necessary condition is that supplies and demands add up to the same number.

**A flow from `s` to `t` with lower bounds.** Add an edge from `t` to `s` with bounds 0 and infinity. It carries the flow back, and the flow turns into a circulation. The amount on this edge is the size of the flow.

**The largest flow from `s` to `t` with lower bounds.** First find a feasible one as above. Then remove the edge from `t` to `s` and, **in the same residual graph**, push as much as possible from `s` to `t`. The capacities there are `hi − lo`, so no edge can fall below its minimum. The answer is the feasible amount plus the extra. For the **smallest** flow, push from `t` to `s` instead and subtract.

> [!pause] Quick check
> Why must the second search use the residual graph and not start from zero?
>
> <details class="answer">
> <summary>Answer</summary>
>
> Starting from zero would forget the forced parts, and edges could end below their minimum. The residual graph only allows changes that keep every edge between its bounds.
>
> </details>

### Example problem E1: does a rota exist?

> **Problem.** Given directed edges with a minimum and a maximum, print `YES` if a circulation exists and `NO` if not.
>
> Limits in the local tests: up to 4 vertices, 6 edges and capacities up to 2.
>
> Example: the network above gives `YES`.

**From first reading to a plan.** "At least" on an edge is the signal for this method. There is no source and no sink, so it is a circulation already.

**Testing.** The brute force tries every whole number on every edge. For a `YES`, the program also checks its own flows: each within its bounds, each vertex balanced. The edge cases include all minimums 0, where the answer is always `YES`.

{{code: GR-13/bounds.contest.cpp region=snippet}}

### A model: staffing with minimums

Each of several doctors must work between 2 and 4 shifts. Each shift needs between 1 and 3 doctors. Each doctor lists the possible shifts.

Draw `s → doctor` with bounds [2, 4], `doctor → possible shift` with [0, 1], `shift → t` with [1, 3], and `t → s` with [0, ∞]. A circulation is a legal plan, and the edges from doctors to shifts with flow 1 are the plan. Without lower bounds, the maximum flow might give all work to a few doctors.

### Where the picture breaks

> [!picture] Where the water system differs
> The books are balanced in one calculation, not over time.
>
> | The picture suggests | What is true |
> |---|---|
> | forced water really flows first | it is only an accounting step |
> | the super source is a real pump | it disappears; its flow is part of the forced amounts |
> | a partly filled result is a partly good plan | if one arc from `S` is not full, no legal plan exists at all |
> | pipes with a minimum must be near a pump | any edge anywhere may have a lower bound |

### Mistakes and misconceptions

> [!watch] Keeping the capacity `hi` instead of `hi − lo`
> For an edge with bounds [1, 3], the program could send 3 optional units plus the forced one: 4 in total, over the limit. Only the space above the minimum is optional.

> [!watch] Swapping the signs of the excess
> The end `v` of the edge **receives** `lo`, so its excess grows. With the signs swapped, junctions with a shortage are fed into the sink. In the example, the surplus at junction 2 would be drawn as a shortage, and `NO` could come out where `YES` is right.

> [!watch] Comparing the flow with the wrong total
> The answer is `YES` only if the flow equals the sum of the **positive** excesses. Testing "flow > 0" accepts partial solutions.

> [!watch] Returning the optional part as the answer
> In the example, edge 1 to 2 has optional flow 0, but its real flow is 2. Add `lo` back.

> [!watch] Treating an empty result as an empty network
> The function returns an empty list for "impossible". A network without edges also gives an empty list, though a circulation exists. The main program must handle `m = 0` separately, or the function should return a flag.

> [!watch] Drawing separate arcs for each lower bound
> Giving every edge its own arc from `S` and to `T` is correct, but adds `2m` arcs. Adding up per vertex gives at most `n`, and the flow finishes faster.

> [!watch] Forgetting the return edge for a flow from `s` to `t`
> Without `t → s`, the source has only outgoing flow and cannot be balanced. The program answers `NO` for every network in which something must flow.

### Check yourself

**1. Compute by hand.** Edges 0 → 1 with [2, 3] and 1 → 0 with [0, 1]. Is there a circulation?

<details class="answer">
<summary>Answer</summary>

No. At least 2 must arrive at vertex 1, but at most 1 can leave it. In the reduction, `S → 1` has capacity 2, and only 1 unit can pass to vertex 0.

</details>

**2. Predict.** All lower bounds are 0. What does the algorithm return?

<details class="answer">
<summary>Answer</summary>

The zero circulation. All excesses are 0, so there is nothing to repair.

</details>

**3. True or false.** If the total supply equals the total demand, a solution exists.

<details class="answer">
<summary>Answer</summary>

False. Equality is necessary, but the capacities in between may be too small, as in the first question.

</details>

**4. Find the bug.** A program reads the flow of an edge as `a[id].cap`.

<details class="answer">
<summary>Answer</summary>

That is the unused capacity. The flow is the capacity of the reverse arc, `a[id ^ 1].cap`.

</details>

**5. What changes if.** an edge must carry exactly 3 units?

<details class="answer">
<summary>Answer</summary>

Set `lo = hi = 3`. The arc has optional capacity 0, and only the excess remains.

</details>

**6. Explain it back.** Why is a feasible flow found by a **maximum** flow?

<details class="answer">
<summary>Answer</summary>

The arcs from `S` hold exactly the amounts that must be moved. A maximum flow moves as much of them as possible. If even that is not everything, nothing can move everything.

</details>

### Change one thing

Each unit on an edge also has a cost, and you want the cheapest circulation within the bounds. Predict what to change.

Use min-cost flow from `S` to `T` instead of maximum flow, with the costs on the optional arcs. Add the fixed cost of the forced parts, `Σ lo·cost`. If some costs are negative, first check for negative cycles, as [[GR-13.01]] explains.

### Quick recap

- Send every lower bound first; only `hi − lo` stays optional.
- Add up the surplus or shortage at each vertex.
- A super source and a super sink settle the difference.
- A circulation exists exactly when all arcs from the super source are full.
- The real flow is `lo` plus the optional flow.

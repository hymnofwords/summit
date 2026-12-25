---
id: DS-18.04
title: "Offline dynamic connectivity revisited"
level: L7
hard: true
prereqs: [DS-18.02, DS-14.03]
cues: ["offline dynamic connectivity", "edges with expiry times", "keep the longest-living spanning forest", "maximum spanning forest by deletion time", "temporary edges"]
---

> [!story] Rented bridges
> A festival rents footbridges between islands. Each rental comes with its closing time printed on the slip. After every rental the organisers ask: "how many separate groups of islands are there now?"

In [[DS-14.03]] you solved this with a segment tree over time and a union-find that can undo. That needs the whole schedule before the first answer. The bridge slips give less: only each bridge's own closing time, when it opens. This lesson finds a method that answers at once.

No book source covers the link-cut version. The DS-14 lesson cites the book passage for the segment tree method.

### The picture: keep the contracts that last

> [!picture] A backup you do not need
> You want the islands joined, using as few bridges as possible. When two bridges would do the same job, you keep the one that stays open longer.
>
> | At the festival | In the program |
> |---|---|
> | a bridge with a closing time | an edge with a **death time** |
> | the bridges you rely on | the spanning forest |
> | a spare bridge | an edge left out |
> | a new bridge that closes a loop | compare with the soonest-closing bridge on the loop |
> | a relied-on bridge closing | one more group |

**Where the picture breaks.** A real organiser would keep spares in case. Here a spare can be forgotten forever, and the proof below says why.

### A second picture: the weakest link

> [!picture] A chain about to snap
> Each route is a chain of links with different lifetimes. The route lasts as long as its weakest link.
>
> | On the chain | In the program |
> |---|---|
> | a link's remaining life | the death time of an edge |
> | the weakest link | the minimum death on the path |
> | a second chain between the same ends | the new edge |
> | replacing the weak link | cut it and link the new edge |

**Where the picture breaks.** A chain weakens gradually. An edge is fully there until its death time.

### The idea in plain words

Keep a spanning forest in which every route lasts as long as possible. That is a **maximum spanning forest**, where the weight of an edge is its death time. A link-cut tree stores it. When an edge dies, either it was in the forest and a group splits, or it was not and nothing happens.

![A timeline of three edges; at time 2 the edge that dies first is left out of the forest.](img/04.svg)

### A tiny example by hand

Three islands. Each operation takes one time step.

> [!pause] Predict
> At time 2 the bridge 1-3 arrives. It closes a loop with 1-2 (closes at time 4) and 2-3 (closes at time 6). The new one never closes. Which is dropped?
>
> <details class="answer">
> <summary>Which closes soonest?</summary>
>
> The bridge 1-2.
>
> </details>

{{trace: DS-18/04.trace.md}}

At time 4 the bridge 1-2 closes and the number of groups stays 1. It was already a spare. At time 6 the bridge 2-3 closes, nothing can stand in, and there are two groups.

#### Reading the table

Edge 1-2 gets death time 4 and edge 2-3 gets death time 6, because those are the steps that remove them. Edge 1-3 is never removed, so its death is 8, the number of operations.

At time 2 the path from 1 to 3 holds the deaths 4 and 6. The smallest is 4, and 4 is less than 8. So 1-2 is cut out and 1-3 is linked. The forest is now 1-3 and 3-2. When time 4 arrives, the edge being removed is not in the forest, and nothing happens.

> [!pause] At time 6, why is there no replacement to look for?
>
> <details class="answer">
> <summary>Who else was alive?</summary>
>
> The only other edge, 1-2, died at time 4. Any spare dies before the forest edge it could replace.
>
> </details>

### The precise version

Each edge copy is its own node in the link-cut tree, linked to both ends. Its value is **minus** the death time, so that the path maximum of [[DS-18.02]] finds the edge that dies first.

```pseudo
add edge e (dies at d):
    if e is a loop: ignore it
    if the ends are apart: link e; groups -= 1
    else:
        f = the edge on the path that dies first
        if f dies before d: cut f; link e
remove edge e:
    if e is in the forest: cut e; groups += 1
```

If death times are not given, read all operations and match each removal with an earlier copy of the same pair.

{{code: DS-18/offline.hpp region=input}}

{{code: DS-18/offline.hpp region=solve}}

Which copy a removal takes does not matter. The graph that remains is the same.

#### Details that matter in code

The nodes for edges are numbered after the vertices: the addition at step i is node n + 1 + i. No node is ever reused, so memory is O(n + q). The array `used` records which additions are in the forest now. It is needed because a removal names a pair, while the forest holds one particular copy. The array `born` turns a removal step back into that copy.

A question costs two calls to `find_root`. The group count is kept in a variable, so reporting it is free. It changes in only two places: a link between two groups, and the removal of a forest edge.

### Why it works

> [!why] One sentence
> A spare always dies before the forest route that makes it spare.

**Claim.** After every operation, the forest connects exactly the pairs that the living edges connect. Also, for each spare edge (x, y), every edge on the forest path from x to y dies no earlier than the spare.

**Start.** No edges. Both statements hold.

**Adding e, ends apart.** It joins the forest. Old spares keep their old paths.

**Adding e, loop closed.** Let f die first on the path. If f dies no earlier than e, e is a spare and satisfies the second statement. If f dies before e, swap them. Now f is a spare, and every other edge on its new path dies no earlier than f: the old path edges because f was the soonest, and e because it dies later. A spare whose path used f now detours round the loop through e. All edges on the detour die no earlier than f, so no earlier than that spare.

**Removing a forest edge g.** Could a living spare join the two halves? Its forest path would contain g, so the spare dies no later than g. Every removal is one operation and deaths happen one at a time. So it died already. No living spare remains, and the group really splits.

**Removing a spare** changes no forest path. ∎

Edges that are never removed share the same death time. They never die, so ties among them are harmless.

### What it costs

| Method | Time for q operations | Needs ahead of time |
|---|---|---|
| rebuild for each question | O(q·(n + q)) | nothing |
| segment tree and undo ([[DS-14.03]]) | O(q log q log n) | everything |
| longest-living forest | O(q log(n + q)) amortised | each edge's death at birth |

A release build ran 200,000 random operations on 100,000 vertices in about 0.52 seconds here.

### When to use which

Use the segment tree method when you want to store extra facts that undo easily: group sizes, sums, or parity for two-colouring. It is short. Use the forest method when answers must come out at once and every edge states its lifetime, or when you also need facts about the forest paths.

If neither death times nor the full schedule is known, you need fully online connectivity, which [[DS-18.03]] mentions.

### Worked example: the spare matters

Islands 1 to 3. Bridge 1-2 rents for a long time, then 2-3 for a short time, then 1-3 for a middle time. The third bridge closes a loop. Bridge 2-3 dies first, so it is swapped out. When 2-3 closes, the count does not change. Had you kept the first two, you would report two groups, although 1-3 and 1-2 still join all three.

### Example problem E1: is it still connected?

> Edges are added and removed, all given in advance. Some lines ask whether u and v are connected at that moment.

**First attempt.** Union-find handles the additions and fails on the first removal.

**The observation.** Compute each edge's death by matching. Then run the forest method and ask the link-cut tree `connected(u, v)`. The code above answers both the group count and this question.

**Check.** On two vertices, add 1-2, add 2-1, remove 1-2, ask. One copy is left, so the answer is "connected".

### Worked example: a full run

Four islands, eight time steps. Bridges and their deaths are known from the start.

| time | event | forest afterwards | groups |
|:---:|:---|:---|:---:|
| 1 | 1-2 arrives, dies at 6 | 1-2 | 3 |
| 2 | 2-3 arrives, dies at 4 | 1-2, 2-3 | 2 |
| 3 | 1-3 arrives, dies at 8 | 1-2, 1-3 | 2 |
| 4 | 2-3 leaves | 1-2, 1-3 | 2 |
| 5 | 3-4 arrives, dies at 8 | 1-2, 1-3, 3-4 | 1 |
| 6 | 1-2 leaves | 1-3, 3-4 | 2 |

The interesting moment is time 3. The new bridge closes a loop with deaths 6, 4 and 8. The one that dies first, 2-3, is taken out of the forest. Nothing is lost, for as long as 2-3 stands, the other two stand as well and join the same islands.

At time 4 the bridge 2-3 is removed. It is no longer in the forest, so there is **nothing to do**. Without the exchange at time 3 you would now have to look for a replacement, and that is precisely the expensive search one wants to avoid.

At time 6 a forest edge dies. Is there a replacement? There cannot be one. If a bridge that lives longer had joined the two parts, it would have formed a loop with 1-2, and 1-2 would have been thrown out at that time as the earlier one to die. So the number of groups rises by one with certainty.

So the program never searches. It only compares deaths when a bridge **arrives**.

### Before you choose this method

Ask two questions. Do I know all removals in advance? If not, no deaths can be assigned. And do I need anything besides connectivity? A sum over a component is awkward for a link-cut tree, while it is easy with a rollback DSU.

### Mistakes and misconceptions

> [!watch] Keeping the edge that dies first
> Reversing the comparison. Add 4-3 twice, remove one, ask: the faulty program printed 4 groups where 3 is right.

> [!watch] Never swapping
> Add 3-4, 3-1, 1-4, remove 4-3, ask about 3 and 1. The faulty program printed 3 groups where 2 is right.

> [!watch] Splitting a group when a spare dies
> Only a forest edge can split a group. A removed loop 1-1 made the count 2 on a one-vertex graph.

> [!watch] Matching 1-2 only with 1-2
> A removal written 2-1 must find it. Sort the pair, or the edge lives forever.

> [!watch] One node for each pair of vertices
> The bridge 1-2 is rented twice: one copy closes at time 4, the other at time 9. With one node for the pair, the second rental overwrites the first death time, or the first closing removes the only edge. At time 5 the islands count as apart, though one copy is still open. Give each rental its own node.

> [!watch] Counting a loop as a merge
> The edge 3–3 connects nothing. `link` refuses it, but if your code has already lowered the number of groups, the answer is one too small, and it goes up wrongly when the edge dies. Skip loops when reading, before anything is counted.

> [!watch] Answering before processing the expiry
> Decide whether an edge dying at minute t is present at minute t. Then close bridges before or after opening, to match. An off-by-one here shows on the sample.

### Check yourself

**1. Predict.** Five islands, no bridges. How many groups?

<details class="answer">
<summary>Each alone</summary>

5. Without bridges, every island is a group of its own.

</details>

**2. True or false.** A spare edge can return to the forest later.

<details class="answer">
<summary>Use the proof</summary>

False. The forest edges on its route all live at least as long, so the spare is dead before it could be needed.

</details>

**3. Compute.** Path deaths are 9, 4, 7. A new edge dies at 6. What happens?

<details class="answer">
<summary>Compare with the soonest</summary>

The soonest is 4, which is before 6. Cut it and link the new edge.

</details>

**4. What changes if** the new edge dies at 3?

<details class="answer">
<summary>Now it is the weakest</summary>

It stays a spare edge, and nothing changes. All edges of the present tree live longer.

</details>

**5. Find the bug.** The edge node's value is the death time, and the code takes the path maximum.

<details class="answer">
<summary>Which end do you want?</summary>

That finds the longest-living edge. We want the one that dies first, so store **minus** the death time. Then the path maximum is the right one.

</details>

**6. Which method?** Deletions arrive without warning and each answer is needed at once.

<details class="answer">
<summary>Neither lesson</summary>

Fully online connectivity, such as the level structure on Euler tour trees.

</details>

**7. Explain it back.** Why can a spare be forgotten?

<details class="answer">
<summary>Its route outlives it</summary>

The forest path between its ends lasts at least as long as the spare would.

</details>

**Change one thing.** Ask for the latest time until which u and v will certainly stay connected, given the current bridges. Predict. It is the smallest death time on the forest path, which `path(u, v)` already finds.

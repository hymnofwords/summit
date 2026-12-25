---
id: GR-13.07
title: "Push–relabel: an overview"
level: L7
hard: false
prereqs: [GR-13.06]
cues: ["push-relabel", "preflow", "height function", "excess", "gap heuristic"]
---

> [!story] The hillside
> Rain falls on the top terrace of a hillside. Channels lead from terrace to terrace, each with a limited width. A terrace passes its water on to any terrace just below it. If a terrace is full and no neighbour is lower, a machine raises it a little, until the water can go somewhere. Water that cannot reach the valley ends up flowing back to the top.
>
> Nobody plans a complete route from the top to the valley. Each terrace makes a local decision. At the end, exactly as much water as possible has arrived below.

The methods in [[GR-10]] search for complete paths. **Push–relabel** works locally instead, and it is the method with the best practical speed on many dense networks.

### The picture: water runs downhill

> [!picture] Heights decide where the water goes
> Each vertex has a height. Water may only go one step down.
>
> | On the hillside | In the program |
> |---|---|
> | a terrace | a vertex |
> | the height of the terrace | the label `h[v]` |
> | water waiting on the terrace | the excess `e[v]` |
> | letting water run to a lower terrace | a **push** |
> | raising a terrace | a **relabel** |
> | the top terrace, higher than any detour | the source, with height `n` |

![The source starts at height n and the sink stays at height 0](img/pushrelabel.svg)

### The idea in plain words

Give up the balance rule for a while: a vertex may hold more than it passes on. Start by pouring as much as possible out of the source. Then repeat: take any vertex with excess. If a neighbour one step lower has room, push water there. If not, raise the vertex. When no vertex has any excess, the balance rule holds again, and the flow is a maximum flow.

### A tiny example by hand

The network is 0 → 1 with capacity 5 and 1 → 2 with capacity 3. The source is 0 and the sink 2, so `n = 3`.

{{trace: GR-13/pushrelabel.trace.md}}

Here are the heights as well:

| step | what happens | excess at 1 | height of 1 |
|:---:|---|:---:|:---:|
| start | the source sends 5 to vertex 1 | 5 | 0 |
| relabel | the neighbour 2 has height 0, so raise 1 to height 1 | 5 | 1 |
| push | send 3 to the sink; the arc is now full | 2 | 1 |
| relabel | the only free arc leads back to the source, height 3; raise 1 to 4 | 2 | 4 |
| push | send 2 back to the source | 0 | 4 |

> [!pause] Predict first
> Why was vertex 1 raised to 4 and not to some smaller number?
>
> <details class="answer">
> <summary>Answer</summary>
>
> Water may only go exactly one step down. The source has height 3, so vertex 1 must be at 4 to send water back to it.
>
> </details>

3 units have arrived at the sink: the maximum flow.

### The precise version

A **preflow** keeps to the capacities, but a vertex other than `s` may receive more than it sends. The difference is its **excess**.

The heights follow one rule for every arc `u → v` with free capacity: `h[u] ≤ h[v] + 1`. In words: free arcs are never steeper than one step downwards.

1. Set `h[s] = n` and all other heights to 0. Fill all arcs out of `s`.
2. While some vertex `u`, other than `s` and `t`, has excess:
   - **Push:** if there is a free arc `u → v` with `h[u] = h[v] + 1`, send the smaller of the excess and the free capacity.
   - **Relabel:** otherwise set `h[u]` to 1 + the smallest height among the ends of free arcs from `u`.
3. The answer is the excess of `t`.

{{code: GR-13/pushrelabel.teach.cpp region=solve}}

This teaching version uses a matrix `c` of free capacities and goes through all vertices again and again. It is short and easy to check, but not fast. The loop first pushes wherever it can and records the lowest neighbour that still has room. If excess remains, it raises the vertex.

### Why it works

**In one breath.** Free arcs drop by at most one step, the source is `n` steps up, so there is never a free path from the source to the sink.

**The height rule is never broken.** At the start only arcs out of `s` could break it, and those are full. A push along `u → v` can create the free arc `v → u`. It goes uphill from `h[v]` to `h[v] + 1`, which is allowed. A relabel raises `u` just far enough that the lowest neighbour is one step down. Arcs into `u` only become less steep.

**No free path from `s` to `t`.** Such a path would have at most `n − 1` arcs. Each goes down by at most 1. But the height falls from `n` to 0. That is impossible.

**At the end.** When no vertex has excess, the preflow is an ordinary flow. No free path from `s` to `t` means that it is a maximum flow, by the theorem from [[GR-10]]. Kleinberg and Tardos build the method on exactly these facts [[book:KT:383|(section 7.4)]].

**It ends.** Water on a vertex came from the source, so there is always a free path back to the source. That path has at most `n − 1` arcs, so the vertex is at most `n − 1` steps above `s`. So heights never exceed `2n − 1`, and there are fewer than `2n²` relabels. A counting argument for the pushes completes the proof.

**Check on the tiny example.** The final height of vertex 1 is 4, at most `2·3 − 1 = 5`. ✓

### A second run: water that has to go round

Take the network from the example problem below: 0 → 1 (3), 0 → 2 (2), 1 → 2 (1), 1 → 3 (2), 2 → 3 (3). The source is 0, the sink 3, and `n = 4`.

1. The source sends 3 to vertex 1 and 2 to vertex 2.
2. Vertex 1 rises to height 1. It pushes 2 to the sink, and that arc is full. Vertex 2 has height 0, one step down, so 1 unit goes there. Vertex 1 is empty.
3. Vertex 2 now holds 3 units. It rises to height 1 and pushes all 3 to the sink.

No water had to return. The sink holds 5, which is all that the source could send. Notice that vertex 2 received water twice, from two sides, before it acted once. Collecting water first and pushing it on in one go is what makes the method fast on dense networks.

### How it compares with path methods

The two families keep different promises:

| | augmenting paths | push–relabel |
|---|---|---|
| always true | the balance rule | no free path from `s` to `t` |
| reached at the end | no free path | the balance rule |
| each step looks at | a whole path | one vertex and its neighbours |

### What it costs

The general version needs `O(V²·E)` steps. The order in which vertices are chosen makes the difference:

- **First in, first out:** `O(V³)`.
- **Highest vertex first:** `O(V²·√E)`. It is the usual choice in practice.

Two extra tricks speed it up a lot:

- **Gap rule.** If no vertex has height `k` any more, no water from above `k` can reach the sink. Raise all those vertices above `n` at once, so that their water returns to the source quickly.
- **Global relabelling.** From time to time, set each height to the true distance to the sink with one breadth-first search.

Measured on a random dense network with 500 vertices and about 125,000 arcs: the teaching version took 0.83 s, Dinic took 0.01 s. Without a good order and the tricks, push–relabel is **not** faster.

> [!pause] Quick check
> When should you choose push–relabel in a contest?
>
> <details class="answer">
> <summary>Answer</summary>
>
> Rarely. If Dinic is fast enough, use Dinic. Consider a tested push–relabel from your library when the network is dense and an anti-Dinic test is likely.
>
> </details>

### Example problem E1: the size of the flow

> **Problem.** Print the maximum flow from `s` to `t`.
>
> Limits in the local tests: `n ≤ 6`.
>
> Example: the network 0 → 1 (3), 0 → 2 (2), 1 → 2 (1), 1 → 3 (2), 2 → 3 (3) gives `5`.

**Plan.** Use the general method. For small `n` the matrix version is enough. In the example, the source sends 3 and 2. Vertex 1 passes 2 to the sink and 1 to vertex 2. Vertex 2 then has 3 units and sends all to the sink.

**Testing.** The result is compared with the smallest cut over all subsets of vertices. This tests a different theorem and not the same code twice. Edge cases: no arcs, and several arcs between the same pair.

{{code: GR-13/pushrelabel.contest.cpp region=snippet}}

### Where the picture breaks

> [!picture] Where the hillside differs
> Real water needs no labels and never flows uphill.
>
> | The picture suggests | What is true |
> |---|---|
> | heights are part of the landscape | they are changed by the algorithm and mean "at least this far from the sink" |
> | water rushes down several steps at once | it moves exactly one step per push |
> | rising stops at the top's height | a vertex may rise above the source, to send water back |
> | the valley is full when the rain stops | the sink has its final amount early; the rest of the time returns water |

### Mistakes and misconceptions

> [!watch] Starting the source at height 0
> Then the first vertex sends its water back to the source as easily as onwards. The proof needs the drop from `n` to 0. With `h[s] = 0`, the program can stop with a flow that is too small.

> [!watch] Pushing along arcs that drop by more than one step
> If `h[u] = h[v] + 3` and the arc `u → v` is free, the height rule is already broken. It means that an earlier relabel was too large.

> [!watch] Relabelling although a push is possible
> In the example, raising vertex 1 again before pushing to the sink would make that arc steeper than one step. Then neither rule applies, and water that could reach the sink goes back.

> [!watch] Raising by 1 instead of to the lowest neighbour plus 1
> In the example, vertex 1 has the height 1, and the only free arc leads to height 3. It must get to 4. Raising by 1 needs three rounds, and each of them looks at all arcs again. The answer stays right, but the time grows. Find the lowest neighbour with a free arc, and jump to its height plus 1.

> [!watch] Reading the flow from the source at the wrong time
> The source sends out more than arrives, and gets some back. During the run its total is too large. The excess of the sink is the answer at the end.

> [!watch] Treating the sink as an active vertex
> If `t` takes part in the loop, it sends its water back. Exclude `s` and `t`.

> [!watch] Expecting speed from the plain version
> The teaching version was about 80 times slower than Dinic in the measurement. The good theoretical bounds belong to the versions with a chosen order.

### Check yourself

**1. Predict.** What are the heights of `s` and `t` during the whole run for `n = 6`?

<details class="answer">
<summary>Answer</summary>

6 and 0. The source starts at `n`, the sink at 0, and neither is ever raised.

</details>

**2. Compute by hand.** Vertex `u` has excess 4 and free arcs to neighbours of height 2 (room 1) and height 5 (room 9). What happens?

<details class="answer">
<summary>Answer</summary>

It rises to 3 and pushes 1 unit to the first neighbour. That arc is full now. It rises to 6 and pushes the remaining 3 to the second.

</details>

**3. True or false.** During the run, the preflow is always a legal flow.

<details class="answer">
<summary>Answer</summary>

False. Vertices may hold excess. Only at the end does the balance rule hold everywhere.

</details>

**4. Find the bug.** The program ends as soon as the sink's excess does not change for one round.

<details class="answer">
<summary>Answer</summary>

Water may still be on its way through a long chain. The right test is that no vertex except `s` and `t` has excess.

</details>

**5. What changes if.** you only need the **minimum cut**, not the flow?

<details class="answer">
<summary>Answer</summary>

You may stop as soon as every vertex with excess has height at least `n`. From there no water can reach the sink any more, so the sink's value is final.

</details>

**6. Explain it back.** Why can no vertex rise above `2n − 1`?

<details class="answer">
<summary>Answer</summary>

A vertex with excess has a free path back to the source with at most `n − 1` arcs. Each arc drops by at most 1. So the vertex is at most `n − 1` above the height `n` of the source.

</details>

### Change one thing

Two vertices have excess at the same time. Predict whether the order in which you treat them changes the result.

The flow on single arcs may be different, and so may the time. The final **value** is the same, because each complete run ends with a maximum flow.

### Quick recap

- Push–relabel moves excess locally and repairs the balance rule at the end.
- Heights: source `n`, sink 0, free arcs drop by at most 1.
- Push one step down; if that is impossible, raise the vertex.
- No free path from `s` to `t` can ever exist, so the end result is a maximum.
- The plain version is slow; a good order and the gap rule make it competitive.

---
id: DP-04.02
title: "Travelling salesman as dp[mask][last]"
level: L5
hard: false
prereqs: [DP-04.01]
cues: ["travelling salesman", "visit all cities once and return", "shortest route through all points", "dp[mask][last]", "Held-Karp", "n up to 18 cities", "order matters only through the last item"]
---

> [!story] The delivery round
> A driver starts at the depot, drops a parcel at each of the other towns and comes back. The roads have different lengths. Which order is shortest? With 4 towns there are 3 orders to try. With 18 towns there are about 355 thousand billion.
>
> Now the set of visited towns is not enough on its own: where the van **is** decides what the next leg costs. Remember both, and the problem shrinks to a few million states.

This is the travelling salesman problem. No fast exact method is known, but for `n` up to about 18 or 20 the DP below is exact. It was found by Bellman and by Held and Karp.

### The picture: a traveller's postcard

> [!picture] One postcard per situation
> The driver sends home a postcard: "I have been to these towns, I am in this one, and the best way here cost this much." Two different journeys can write the same first two lines. Only the cheaper postcard is kept.
>
> | On the postcard | In the program |
> |---|---|
> | towns visited | `mask` |
> | town where the van stands | `last` |
> | cheapest distance so far | `dp[mask][last]` |
> | driving to a new town `to` | `dp[mask + to][to]` |
> | driving home | add `d[last][0]` |

![Two routes visit the same towns and end at town 2, with costs 80 and 65. Only the cheaper is kept.](img/state.svg)

### The idea in plain words

**The past matters only through two facts:** which towns are done and where you are. Any route with the same two facts can be finished in the same ways at the same cost. So keep the cheapest, and build longer routes from shorter ones.

A tour is a loop, so any town can be called the start. Fix town 0.

### A tiny example by hand

Four towns with distances `0-1: 10`, `0-2: 15`, `0-3: 20`, `1-2: 35`, `1-3: 25`, `2-3: 30`.

> [!pause] Before the table: predict
> What is the cheapest way to visit towns 0, 1, 2 and stop at town 2? There are two candidates.

{{trace: DP-04/tsp.trace.md}}

The row for `{0, 1, 2}` at town 2 keeps `45`, from `0, 1, 2`. The other row, at town 1, keeps `50`, from `0, 2, 1`. Both are needed: they end in different places. Closing the loop gives `80`.

### The precise version

**State.** `dp[mask][v]`: the shortest path that starts at 0, visits exactly the towns in `mask` and ends at `v`, where `v` is in `mask`.

**Start.** `dp[{0}][0] = 0`.

**Transition.** For each town `to` not in `mask`:
`dp[mask + to][to] = min(dp[mask + to][to], dp[mask][v] + d[v][to])`.

**Answer.** `min over v != 0 of dp[all][v] + d[v][0]`.

{{code: DP-04/tsp.teach.cpp region=solve}}

Rules to remember:

1. **Skip unreachable states,** so that the sentinel is never added to.
2. **One town alone** has a tour of length `0`.
3. **Directed distances are fine:** the recurrence never assumes `d[a][b] = d[b][a]`.
4. **Only odd masks occur,** since town 0 is always visited.

### Why it works

**In one breath.** Cut an optimal tour after any number of towns; the first piece must be the shortest path with that set and that end.

**Proof.** Let an optimal tour start `0 = t0, t1, ..., tk, ...`. The prefix visits set `M` and ends at `tk`. Suppose a shorter path existed from 0 through exactly `M` ending at `tk`. Splicing it in keeps a valid tour, because the remaining part visits the other towns and starts from `tk`, and its length is unchanged. The total would be smaller, a contradiction. So the prefix has length `dp[M][tk]`. Induction on the size of `M` shows the recurrence computes these minima.

**Why** `last` **is required.** With `mask` alone, the next leg `d[last][to]` could not be computed. The state must contain everything the future depends on.

**Check on the tiny example.** The three distinct tours cost `95, 80, 95`. The DP finds `80`. ✓

### What it costs

`2^n * n` states, each with `n` transitions: `O(2^n * n^2)`. Memory is `2^n * n` numbers.

| `n` | states | transitions | memory with 8-byte cells |
|:---:|:---:|:---:|:---:|
| 16 | about 1 million | about 17 million | 8 MB |
| 18 | about 4.7 million | about 85 million | 38 MB |
| 20 | about 21 million | about 420 million | 168 MB |

Memory is usually the first thing to run out. Dropping town 0 from the mask halves both time and memory.

### Example problem E1: the delivery round

> **Problem.** Given a matrix of distances between `n` towns, find the length of the shortest round trip that starts at town 0, visits every town once and returns.
>
> Limits: `1 ≤ n ≤ 18`, distances up to `10^9`.

**Plan.** Held-Karp as above.

**Testing.** The program was compared with a brute force over all orders for `n <= 9`, with symmetric and asymmetric random matrices.

**Contest version,** with the start removed from the mask and a flat array:

{{code: DP-04/tsp.contest.cpp region=snippet}}

**The indexing.** Bit `i` of `s` stands for town `i + 1`, and `dp[s * m + last]` keeps one row per set in contiguous memory, which is kind to the cache.

### Variations of the question

| question | change |
|:---|:---|
| path, not a loop, from town 0 | answer is `min dp[all][v]` |
| path with any start | start with `dp[{v}][v] = 0` for every `v` |
| towns may be revisited | first run all-pairs shortest paths, then apply the DP |
| only some towns are required | put only those in the mask |
| count the optimal tours | keep a count next to each value |

The fourth row is very common. A grid has thousands of cells but only 15 parcels. Run a breadth-first search from each parcel to get the distances, then solve a tiny salesman problem on the parcels.

### Recovering the route

Store, for every state, the town you came from. Then walk back from the best ending.

```text
v = best ending, mask = full
while v is not the start:
    output v
    u    = parent[mask][v]
    mask = mask without v
    v    = u
output the start
reverse the list
```

In the example the best endings are town 1 and town 2, both giving 80. Take town 2. Its parent is town 3, the parent of that state is town 1, and the parent of that is town 0. The route is `0, 1, 3, 2` and back to 0: `10 + 25 + 30 + 15 = 80`. Ending at town 1 gives the same loop driven the other way.

The parent table has `2^n * n` entries of one byte, much smaller than the distances.

### Example problem E2: parcels on a grid

> **Problem.** A warehouse floor is a grid with walls. A robot starts at `S` and must pick up `k ≤ 15` parcels, in any order. Find the fewest steps.

The grid may have 10,000 cells, far too many for a mask. But only `k + 1` cells **matter**.

1. Run a breadth-first search from `S` and from every parcel. This gives the distance between any two of these `k + 1` points.
2. If some parcel is unreachable, report failure.
3. Run the DP of this section on the small distance matrix, without the return leg.

The cost is `O(k * cells)` for the searches and `O(2^k k^2)` for the DP, about 7 million steps for `k = 15`. The walls have disappeared into the distances.

This two-stage shape, **shortest paths first, then a DP over the few important points**, appears again and again. It works whenever passing through a point early does no harm.

### Saving memory

Masks can be processed by their number of bits. States with `s` towns depend only on states with `s - 1`. If only the length is needed, two layers suffice. The largest layer of 20 items holds 184,756 masks, about a fifth of a million, instead of the full million.

The price is that the masks of one size must be listed and indexed, which makes the code longer. For contest limits the plain table is usually fine, and it is easier to check.

### Worked example: two vans

The towns 1, 2, 3 are now served by **two** vans, both starting and ending at town 0. The day ends when the later van is back. How should the towns be divided?

First compute for every set the shortest round trip. The table `dp[mask][last]` already contains everything: `trip[mask]` is the smallest `dp[mask][v] + d[v][0]`.

| set | `{1}` | `{2}` | `{3}` | `{1,2}` | `{1,3}` | `{2,3}` | `{1,2,3}` |
|:---|:---:|:---:|:---:|:---:|:---:|:---:|:---:|
| trip | 20 | 30 | 40 | 60 | 55 | 65 | 80 |

Then try all divisions into two parts:

- `{1}` and `{2,3}`: the later van needs 65.
- `{2}` and `{1,3}`: 55.
- `{3}` and `{1,2}`: 60.
- Everything in one van: 80.

The best is 55. If the question were the **total** distance, one van alone would win with 80, against 85, 85 and 100.

So the travelling-salesman table is often only the first half of a solution. The second half is a DP over sets that puts groups together. With more vans, loop over submasks as in [[DP-04.06]].

### A bound that saves work

For `n` above 20 the table no longer fits. A search with cutting can still succeed: extend a route town by town, and give up as soon as it cannot beat the best one known. For that you need a **lower bound** for the rest. The unvisited towns together with the two ends must be connected, so the weight of a minimum spanning tree on them is a valid bound. The better the bound, the earlier you cut.

### Where the picture breaks

> [!picture] Where one postcard is not enough
> The postcard assumes the future depends on two facts only.
>
> | The picture says | What to remember |
> |---|---|
> | place and visited set | time windows also need the current time |
> | each leg has a fixed length | if lengths depend on the previous town, add it to the state |
> | you visit once | a battery or capacity adds a dimension |
> | exact answer | for hundreds of towns you need heuristics, which give good but not proven tours |

### Mistakes and misconceptions

> [!watch] Forgetting the return leg
> For the four towns, `min dp[all][v]` is 65, and it is easy to believe that you have found something better than 80. But 65 is the price of an open route that ends far from home. Add `d[v][0]` before you take the minimum.

> [!watch] Including town 0 as an ending
> `dp[all][0]` is never set, or it is wrong. The last town before returning is never 0 when `n > 1`.

> [!watch] Loop order with last outside
> The legs 0-2, 2-1, 1-3 and 3-0 cost 1, the two others 10. The best tour costs 4. With `last` outside, town 1 is finished before town 2 passes anything on to it, and the program prints 22. Every new mask is larger than the old one, so let the masks run outside.

> [!watch] Updating into a visited town
> Take three towns with `0-1: 9`, `0-2: 3` and `1-2: 4`. The only tour costs 16. Without the test `!(mask >> to & 1)`, the route 0, 2, 1, 2, 0 is allowed too, and it costs 14. The mask does not grow when a town is visited twice. Skip towns that are already in it.

> [!watch] Distances in `int`
> Eighteen legs of 10^9 add up to 1.8·10^10, and an `int` ends at 2·10^9. The total wraps and a long route looks short. Use `long long` for `dp`, and a sentinel above the largest possible total.

> [!watch] Always going to the nearest town
> Let 0-1, 1-2 and 2-3 have length 1, 0-2 and 1-3 length 2, and 0-3 length 100. The nearest-town rule walks 0, 1, 2, 3 and must return for 100: total 103. The tour 0, 1, 3, 2 costs 6. The rule never sees what it leaves for the end.

> [!watch] Trying 25 towns
> The table has `2^n · n` entries. For 20 towns that is 21 million, 168 MB with 8 bytes each. For 25 it is 839 million, and no usual limit allows it. Fixing town 0 as the start halves the masks. Beyond that you need another idea.

### Check yourself

**1. Predict.** How many states exist for `n = 4`, counting only valid ones?

<details class="answer">
<summary>Masks containing town 0</summary>

For each odd mask, count its towns other than 0, plus the start state: `1 + 3 + 6 + 3 = 13`.

</details>

**2. True or false.** The DP works when `d[a][b]` differs from `d[b][a]`.

<details class="answer">
<summary>Which direction is used?</summary>

True. Every step uses the distance in the direction of travel.

</details>

**3. Find the bug.** `best = min(best, dp[all][v])`.

<details class="answer">
<summary>Is that a loop?</summary>

It leaves out the way home. Write `min(best, dp[all][v] + d[v][0])`.

</details>

**4. What changes if...** the trip must end at town `n-1` and need not return?

<details class="answer">
<summary>Read one state</summary>

Read `dp[all][n-1]`: all towns visited, standing at the last one. No return leg is added.

</details>

**5. Compute by hand.** `dp[{0,3}][3]` in the example.

<details class="answer">
<summary>One leg</summary>

`20`, the direct leg from 0 to 3. The set contains no other town that could come in between.

</details>

**6. Explain it back.** Why can two routes with the same set and end be merged?

<details class="answer">
<summary>Their futures</summary>

Every way of finishing one is a way of finishing the other, with the same length.

</details>

### Change one thing

The driver must visit town 1 before town 2. Predict the change. Forbid the transition into town 2 while bit 1 of the mask is clear. Precedence rules are one `if` in the transition.

### Variants and extensions

- **Hamiltonian paths** count instead of minimise, see [[DP-04.05]].
- **Bitonic tours** on points sorted by `x` take `O(n^2)`, a different and famous DP.
- **Several vans** combine this with a partition DP over submasks.
- **Branch and bound** solves larger instances in practice.

### What to practise next

- Add route reconstruction.
- Solve a grid with parcels using BFS first.
- Continue with pair states.

### Quick recap

- State `dp[mask][last]`, start at town 0.
- Extend to an unvisited town.
- Close the loop at the end.
- `O(2^n n^2)` time, `O(2^n n)` memory.
